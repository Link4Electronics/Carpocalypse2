/* Sound effects on the AICA: every sample is converted to mono 4-bit ADPCM and
 * kept in sound RAM, so main RAM only holds a small handle per sound. */
#include "platform.h"

#include <s3/internal/audio.h>

#include <kos.h>
#include <dc/sound/aica_comm.h>
#include <dc/sound/sfxmgr.h>
#include <dc/sound/sound.h>

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define AICA_CHANNELS 64
#define AICA_MAX_SAMPLES 65534

typedef struct {
    sfxhnd_t sfx;
    int step; /* source samples per stored sample (long sounds are decimated) */
    int count; /* stored samples */
} tDC_sample;

/* handed out when a sound cannot be stored: S3 only frees the WAV buffer for a non-NULL handle */
static tDC_sample gSilent_sample = { SFXHND_INVALID, 1, 0 };

static uint64_t gVoice_end[AICA_CHANNELS]; /* ms; UINT64_MAX while looping */
static tS3_channel* gVoice_owner[AICA_CHANNELS];

/* Yamaha ADPCM, low nibble first. pCount must be even. */
static void EncodeADPCM(const int16_t* pSrc, int pCount, uint8_t* pDst) {
    static const int scale[8] = { 230, 230, 230, 230, 307, 409, 512, 614 };
    int history = 0;
    int step = 127;
    int i;

    for (i = 0; i < pCount; i++) {
        int delta = pSrc[i] - history;
        /* min(7, |delta| * 4 / step) without the division, which is a call here */
        int rest = abs(delta) * 4;
        int code = 0;
        int diff;

        if (rest >= step * 4) {
            code = 4;
            rest -= step * 4;
        }
        if (rest >= step * 2) {
            code |= 2;
            rest -= step * 2;
        }
        if (rest >= step) {
            code |= 1;
        }
        diff = (step * (code * 2 + 1)) / 8;
        history += delta < 0 ? -diff : diff;
        history = history > 32767 ? 32767 : history < -32768 ? -32768 : history;
        step = (step * scale[code]) >> 8;
        step = step < 127 ? 127 : step > 24576 ? 24576 : step;
        if (delta < 0) {
            code |= 8;
        }
        if (i & 1) {
            pDst[i / 2] |= code << 4;
        } else {
            pDst[i / 2] = code;
        }
    }
}

void DCMusicInit(void); /* dc_music.c */

int C2_HOOK_FASTCALL PDS3Init(void) {
    if (snd_init() < 0) {
        return 0;
    }
    strcpy(gS3_path_separator, "/");
    strcpy(gS3_sound_folder_name, "SOUND");
    S3Enable();
    DCMusicInit();
    return 1;
}

void C2_HOOK_FASTCALL PDS3Stop(void) {
    snd_sfx_stop_all();
    snd_sfx_unload_all();
}

int C2_HOOK_FASTCALL PDS3Return0_C(tS3_channel* pChannel) { (void)pChannel; return 0; }

const char* C2_HOOK_FASTCALL PDS3GetWorkingDirectory(void) { return "."; }

/* Uploads pCount ADPCM samples, each one of every pStep of a pRate sound. */
static tDC_sample* Store(const uint8_t* pADPCM, int pStep, int pCount, int pRate) {
    size_t size = (pCount / 2 + 31) & ~31;
    tDC_sample* sample = malloc(sizeof(*sample));
    uint8_t* buffer = memalign(32, size);

    if (sample != NULL && buffer != NULL && pStep > 0) {
        memset(buffer, 0, size);
        memcpy(buffer, pADPCM, pCount / 2);
        sample->sfx = snd_sfx_load_raw_buf((char*)buffer, size, pRate / pStep, 4, 1);
        sample->step = pStep;
        sample->count = pCount;
    }
    free(buffer);
    if (sample == NULL || buffer == NULL || pStep <= 0 || sample->sfx == SFXHND_INVALID) {
        printf("sound: could not store a %d sample sound\n", pCount);
        free(sample);
        return &gSilent_sample;
    }
    return sample;
}

void* C2_HOOK_FASTCALL PDS3CreateSoundBuffer(tS3_wav_info* pWav_info, void* pWav_buffer) {
    tDC_sample* sample;
    const uint8_t* src;
    int channels;
    int bytes;
    int frames;
    int step;
    int count;
    int16_t* pcm;
    uint8_t* adpcm;
    size_t size;
    int i;

    (void)pWav_buffer;
    if (pWav_info == NULL || pWav_info->samples == NULL || pWav_info->wav_info_header == NULL || pWav_info->sample_size <= 0) {
        return &gSilent_sample;
    }
    src = (const uint8_t*)pWav_info->samples;
    /* converted when the disc was built (adpcm.py): block align holds the decimation step */
    if (pWav_info->wav_info_header->bits_per_sample == 4) {
        return Store(src, pWav_info->wav_info_header->data_block_sizee, pWav_info->sample_size * 2,
            pWav_info->wav_info_header->sample_rate);
    }
    channels = pWav_info->wav_info_header->number_of_channels;
    bytes = pWav_info->wav_info_header->bits_per_sample / 8;
    if (channels < 1 || (bytes != 1 && bytes != 2)) {
        return &gSilent_sample;
    }
    frames = pWav_info->sample_size / (channels * bytes);
    /* shortcut: one AICA channel plays at most 65534 samples, so longer sounds
     * lose sample rate; stream them if that is audible */
    step = frames / AICA_MAX_SAMPLES + 1;
    count = (frames / step) & ~1;
    if (count == 0) {
        return &gSilent_sample;
    }
    size = (count / 2 + 31) & ~31;
    sample = malloc(sizeof(*sample));
    pcm = malloc(count * sizeof(*pcm));
    adpcm = memalign(32, size);
    if (sample != NULL && pcm != NULL && adpcm != NULL) {
        for (i = 0; i < count; i++) {
            /* first channel only */
            const uint8_t* p = src + (size_t)i * step * channels * bytes;
            pcm[i] = bytes == 1 ? (int16_t)((p[0] - 128) << 8) : (int16_t)(p[0] | (p[1] << 8));
        }
        memset(adpcm, 0, size);
        EncodeADPCM(pcm, count, adpcm);
        sample->sfx = snd_sfx_load_raw_buf((char*)adpcm, size, pWav_info->wav_info_header->sample_rate / step, 4, 1);
        sample->step = step;
        sample->count = count;
    }
    free(pcm);
    free(adpcm);
    if (sample == NULL || pcm == NULL || adpcm == NULL || sample->sfx == SFXHND_INVALID) {
        printf("sound: could not store a %d byte sample\n", pWav_info->sample_size);
        free(sample);
        return &gSilent_sample;
    }
    return sample;
}

void C2_HOOK_FASTCALL PDS3ReleaseSound(tS3_descriptor* pSound_descriptor) {
    tDC_sample* sample;

    if (pSound_descriptor == NULL || pSound_descriptor->pd_handle == NULL) {
        return;
    }
    sample = (tDC_sample*)pSound_descriptor->pd_handle;
    if (sample != &gSilent_sample) {
        snd_sfx_unload(sample->sfx);
        free(sample);
    }
    pSound_descriptor->pd_handle = NULL;
}

/* The AICA channel of a playing S3 channel is kept, plus one, in type_struct_sample. */
static int Voice(const tS3_channel* pChannel) {
    return (int)(intptr_t)pChannel->type_struct_sample - 1;
}

static tDC_sample* ChannelSample(const tS3_channel* pChannel) {
    if (pChannel->type != 0 || pChannel->descriptor == NULL || pChannel->descriptor->type != 0) {
        return NULL;
    }
    return (tDC_sample*)pChannel->descriptor->pd_handle;
}

static int Volume(const tS3_channel* pChannel) {
    int volume;

    if (pChannel->owner_outlet == NULL) {
        return 0;
    }
    volume = (int)(pChannel->owner_outlet->volume / 255.0f * pChannel->volume_multiplier);
    return volume < 0 ? 0 : volume > 255 ? 255 : volume;
}

static int Pan(const tS3_channel* pChannel) {
    int pan = 128 + (pChannel->spatial_sound ? (int)(pChannel->field_0x28 * 127.0f) : 0);
    return pan < 0 ? 0 : pan > 255 ? 255 : pan;
}

static int Frequency(const tS3_channel* pChannel, const tDC_sample* pSample) {
    int freq = pChannel->rate / pSample->step;
    return freq > 0 ? freq : 22050;
}

static void FreeVoice(tS3_channel* pChannel) {
    int voice = Voice(pChannel);

    if (voice >= 0 && voice < AICA_CHANNELS && gVoice_owner[voice] == pChannel) {
        snd_sfx_stop(voice);
        snd_sfx_chn_free(voice);
        gVoice_owner[voice] = NULL;
    }
    pChannel->type_struct_sample = NULL;
}

/* Voices whose one-shot sound has ended go back to the pool even if the game never
 * asked about them again: otherwise they stayed reserved and, after a few crashes,
 * only the sounds that already had a voice (engine, music) could be heard. */
static void ReclaimEndedVoices(void) {
    uint64_t now = timer_ms_gettime64();
    int voice;

    for (voice = 0; voice < AICA_CHANNELS; voice++) {
        tS3_channel* owner = gVoice_owner[voice];

        if (owner != NULL && now >= gVoice_end[voice]) {
            snd_sfx_chn_free(voice);
            gVoice_owner[voice] = NULL;
            if (Voice(owner) == voice) {
                owner->type_struct_sample = NULL;
            }
        }
    }
}

int C2_HOOK_FASTCALL PDS3PlaySample(tS3_channel* pChannel) {
    sfx_play_data_t play;
    tDC_sample* sample;
    int voice;

    if (pChannel == NULL || (sample = ChannelSample(pChannel)) == NULL || sample->count == 0) {
        return 1;
    }
    FreeVoice(pChannel);
    ReclaimEndedVoices();
    voice = snd_sfx_chn_alloc();
    if (voice < 0) {
        return 1;
    }
    memset(&play, 0, sizeof(play));
    play.chn = voice;
    play.idx = sample->sfx;
    play.vol = Volume(pChannel);
    play.pan = Pan(pChannel);
    play.loop = pChannel->repetitions == 0;
    play.freq = Frequency(pChannel, sample);
    if (snd_sfx_play_ex(&play) < 0) {
        snd_sfx_chn_free(voice);
        return 1;
    }
    pChannel->type_struct_sample = (char*)(intptr_t)(voice + 1);
    gVoice_owner[voice] = pChannel;
    gVoice_end[voice] = play.loop ? UINT64_MAX : timer_ms_gettime64() + (uint64_t)sample->count * 1000 / play.freq + 50;
    return 1;
}

int C2_HOOK_FASTCALL PDS3StopSampleChannel(tS3_channel* pChannel) {
    if (pChannel == NULL) {
        return 1;
    }
    FreeVoice(pChannel);
    if (pChannel->descriptor != NULL && pChannel->descriptor->type == pChannel->type && pChannel->descriptor->pd_handle != NULL) {
        if (gS3_callbacks.on_sample_channel_stop != NULL && pChannel->active) {
            gS3_callbacks.on_sample_channel_stop(pChannel);
        }
    }
    if (pChannel->active) {
        pChannel->needs_service = 1;
    }
    return 1;
}

int C2_HOOK_FASTCALL PDS3IsSamplePlaying(tS3_channel* pChannel) {
    int voice;

    if (pChannel == NULL) {
        return 0;
    }
    voice = Voice(pChannel);
    if (voice >= 0 && voice < AICA_CHANNELS && timer_ms_gettime64() < gVoice_end[voice]) {
        return 1;
    }
    PDS3StopSampleChannel(pChannel);
    return 0;
}

/* S3 only frees an outlet channel once something notices its sound ended: without
 * this poll (the SDL3 backend does the same) finished one-shots kept their channels,
 * and a new sound of equal or lower priority (countdown, explosions) was dropped. */
void DCServiceSampleChannels(void) {
    tS3_outlet* o;
    tS3_channel* c;

    for (o = gS3_state.outlets; o != NULL; o = o->next) {
        for (c = o->channel_list; c != NULL; c = c->next) {
            if (c->active && !c->needs_service && c->type == 0 && !c->spatial_sound) { /* 3D ones: S3Service3D */
                PDS3IsSamplePlaying(c);
            }
        }
    }
}

/* Changes volume, pan and pitch of a sound that is already playing. */
static void UpdateVoice(const tS3_channel* pChannel) {
    tDC_sample* sample = ChannelSample(pChannel);
    int voice = Voice(pChannel);

    if (sample == NULL || voice < 0 || voice >= AICA_CHANNELS) {
        return;
    }
    AICA_CMDSTR_CHANNEL(packet, cmd, chan);
    memset(packet, 0, sizeof(packet));
    cmd->cmd = AICA_CMD_CHAN;
    cmd->size = AICA_CMDSTR_CHANNEL_SIZE;
    cmd->cmd_id = voice;
    chan->cmd = AICA_CH_CMD_UPDATE | AICA_CH_UPDATE_SET_FREQ | AICA_CH_UPDATE_SET_VOL | AICA_CH_UPDATE_SET_PAN;
    chan->freq = Frequency(pChannel, sample);
    chan->vol = Volume(pChannel);
    chan->pan = Pan(pChannel);
    snd_sh4_to_aica(packet, cmd->size);
}

int C2_HOOK_FASTCALL PDS3UpdateChannelVolume(tS3_channel* pChannel) {
    if (pChannel != NULL) {
        UpdateVoice(pChannel);
    }
    return 1;
}

int C2_HOOK_FASTCALL PDS3UpdateChannelFrequency(tS3_channel* pChannel) {
    if (pChannel != NULL) {
        UpdateVoice(pChannel);
    }
    return 1;
}
