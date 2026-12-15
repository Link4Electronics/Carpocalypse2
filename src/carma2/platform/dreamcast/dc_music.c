/* Music: the PC game's tracks, stored by make-cdi.ps1 as /cd/MUSIC/TRACKnn.ADP
 * (headerless AICA ADPCM, 32 kHz stereo) and streamed. The AICA decodes them,
 * and the disc stays free for loading in between, so the music goes on while
 * the game loads.
 *
 * Two threads, so that a long game read cannot starve the sound: one fills a
 * RAM ring from the disc (and may wait for the drive), the other hands the ring
 * to the AICA. */
#include "platform.h"

#include <s3/internal/audio.h>

#include <kos.h>
#include <dc/sound/stream.h>

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define RATE 32000 /* as converted by make-cdi.ps1; 32000 bytes a second */
#define RING (128 * 1024) /* 4 s */
#define CHUNK (RING / 2)
#define AICA_BUFFER SND_STREAM_BUFFER_MAX_ADPCM /* per channel, 1 s */
#define TAIL_MS 1100 /* what is still in the AICA buffer when the data ends */
#define STALL_MS 3000 /* a playing stream asks for data every half second or so */

static uint8_t gRing[RING] __attribute__((aligned(32)));
static uint8_t gFeed[AICA_BUFFER] __attribute__((aligned(32))); /* half of both channels */

/* all under gLock */
static mutex_t gLock = MUTEX_INITIALIZER;
static int gTrack;            /* the one that should be heard; 0: none */
static unsigned gRequest;     /* counts changes of gTrack */
static unsigned gLoaded;      /* the request whose data the ring holds */
static uint32_t gHead, gTail; /* bytes ever put into and taken from the ring */
static int gEnd_of_file;
static int gVolume = 255;

static snd_stream_hnd_t gStream = SND_STREAM_INVALID;
static int gLast_track;

static void TrackPath(char* pPath, size_t pSize, int pTrack) {
    snprintf(pPath, pSize, "/cd/MUSIC/TRACK%02d.ADP", pTrack);
}

static void* ReadThread(void* pArg) {
    file_t file = -1;
    unsigned open_request = 0;

    (void)pArg;
    for (;;) {
        unsigned request;
        int track;
        int room;

        mutex_lock(&gLock);
        request = gRequest;
        track = gTrack;
        room = request == open_request && !gEnd_of_file && RING - (gHead - gTail) >= CHUNK;
        mutex_unlock(&gLock);

        if (request != open_request) {
            char path[32];

            if (file >= 0) {
                fs_close(file);
                file = -1;
            }
            if (track != 0) {
                TrackPath(path, sizeof(path), track);
                file = fs_open(path, O_RDONLY);
            }
            open_request = request;
            mutex_lock(&gLock);
            gHead = gTail = 0;
            gEnd_of_file = file < 0;
            gLoaded = request;
            mutex_unlock(&gLock);
        } else if (room && file >= 0) {
            /* gHead only moves here and in whole chunks, so a chunk never wraps */
            ssize_t got = fs_read(file, gRing + gHead % RING, CHUNK);

            mutex_lock(&gLock);
            if (got > 0) {
                gHead += got;
            }
            gEnd_of_file = got >= 0 && got < CHUNK; /* a failed read is tried again */
            mutex_unlock(&gLock);
            if (got < 0) {
                printf("music: read error\n");
                thd_sleep(200);
            }
        } else {
            thd_sleep(50);
        }
    }
    return NULL;
}

/* Runs inside snd_stream_start/poll, which PlayThread calls with gLock held. */
static void* Feed(snd_stream_hnd_t pStream, int pWanted, int* pGiven) {
    uint32_t have = gHead - gTail;
    uint32_t n = pWanted < (int)sizeof(gFeed) ? (uint32_t)pWanted : sizeof(gFeed);
    uint32_t first;

    (void)pStream;
    if (have < n) {
        if (!gEnd_of_file) {
            printf("music: the disc is late\n");
        }
        n = have;
    }
    n &= ~63u; /* whole 32 byte blocks for each channel */
    *pGiven = n;
    if (n == 0) {
        return NULL;
    }
    first = RING - gTail % RING;
    if (first > n) {
        first = n;
    }
    memcpy(gFeed, gRing + gTail % RING, first);
    memcpy(gFeed + first, gRing, n - first);
    gTail += n;
    return gFeed;
}

static void* PlayThread(void* pArg) {
    unsigned playing = 0; /* the request being played; 0: stream stopped */
    uint64_t end_time = 0;
    uint64_t moved_at = 0;
    uint32_t moved_tail = 0;
    int volume = -1;

    (void)pArg;
    for (;;) {
        mutex_lock(&gLock);
        if (playing != 0 && playing != gRequest) {
            snd_stream_stop(gStream);
            playing = 0;
        }
        if (playing == 0) {
            if (gTrack != 0 && gLoaded == gRequest && (gHead != gTail || gEnd_of_file)) {
                snd_stream_start_adpcm(gStream, RATE, 1);
                playing = gRequest;
                end_time = 0;
                volume = -1;
                moved_at = timer_ms_gettime64();
                moved_tail = gTail;
                printf("music: track %d\n", gTrack);
            }
        } else {
            snd_stream_poll(gStream);
            if (gTail != moved_tail) {
                moved_tail = gTail;
                moved_at = timer_ms_gettime64();
            } else if (gHead - gTail >= CHUNK && timer_ms_gettime64() - moved_at > STALL_MS) {
                /* data waiting but the AICA takes none: start the stream again */
                printf("music: stream stalled, restarting\n");
                snd_stream_stop(gStream);
                playing = 0;
            }
            if (gEnd_of_file && gHead - gTail < 64) {
                if (end_time == 0) {
                    end_time = timer_ms_gettime64() + TAIL_MS;
                } else if (timer_ms_gettime64() >= end_time) {
                    snd_stream_stop(gStream);
                    playing = 0;
                    gTrack = 0; /* over: the game picks the next one */
                }
            }
        }
        if (playing != 0 && volume != gVolume) {
            volume = gVolume;
            snd_stream_volume(gStream, volume);
        }
        mutex_unlock(&gLock);
        thd_sleep(20);
    }
    return NULL;
}

static void StartThread(void* (*pRun)(void*), prio_t pPriority, const char* pLabel) {
    /* disc reads go deep: 8 K of stack is too little */
    const kthread_attr_t attr = { .stack_size = 32 * 1024, .prio = pPriority, .label = pLabel };

    thd_create_ex(&attr, pRun, NULL);
}

/* Called before any sound effect plays: the stream takes the first channels,
 * which KallistiOS needs to start both together. */
void DCMusicInit(void) {
    for (gLast_track = 1; gLast_track < 99; gLast_track++) {
        char path[32];
        file_t file;

        TrackPath(path, sizeof(path), gLast_track + 1);
        file = fs_open(path, O_RDONLY);
        if (file < 0) {
            break;
        }
        fs_close(file);
    }
    if (gLast_track < 2) {
        printf("music: no tracks on this disc\n");
        return;
    }
    if (snd_stream_init_ex(2, AICA_BUFFER) < 0
            || (gStream = snd_stream_alloc(Feed, AICA_BUFFER)) == SND_STREAM_INVALID) {
        printf("music: no AICA stream\n");
        return;
    }
    StartThread(PlayThread, PRIO_DEFAULT - 2, "music");
    StartThread(ReadThread, PRIO_DEFAULT - 1, "music disc");
    S3EnableCDA(); /* the game asks for its music as CD tracks */
}

static void Request(int pTrack) {
    mutex_lock(&gLock);
    gTrack = pTrack;
    gRequest++;
    mutex_unlock(&gLock);
}

void C2_HOOK_FASTCALL PDS3UpdateCDAVolume(tS3_channel* pChannel, int pVolume) {
    (void)pChannel;
    mutex_lock(&gLock);
    gVolume = pVolume < 0 ? 0 : pVolume > 255 ? 255 : pVolume;
    mutex_unlock(&gLock);
}

tS3_error_codes C2_HOOK_FASTCALL PDS3PlayCDAChannel(tS3_channel* pChannel) {
    int track;

    if (gStream == SND_STREAM_INVALID || pChannel == NULL || pChannel->descriptor == NULL
            || pChannel->descriptor->path == NULL) {
        return eS3_error_start_cda;
    }
    track = atoi(pChannel->descriptor->path);
    if (track < 2) {
        return eS3_error_start_cda;
    }
    /* SOUND.TXT also asks for a track 9, which the PC release does not ship:
     * another one plays instead of 10 s of silence */
    if (track > gLast_track) {
        track = 2 + (track - 2) % (gLast_track - 1);
    }
    /* the volume is the options' music level (SetSoundVolumes), not the outlet's */
    Request(track);
    return eS3_error_none;
}

int C2_HOOK_FASTCALL PDS3StopCDAChannel(tS3_channel* pChannel) {
    (void)pChannel;
    if (gTrack != 0) {
        Request(0);
    }
    return 0;
}

int C2_HOOK_FASTCALL PDS3IsCDAPlaying(void) { return gTrack != 0; }

/* For the on-screen meter: the track (0: none), the second of it being sent to
 * the AICA, and the volume. */
void DCMusicStatus(int* pTrack, unsigned* pSecond, int* pVolume) {
    *pTrack = gTrack;
    *pSecond = gTail / RATE;
    *pVolume = gVolume;
}

void DCServiceSampleChannels(void); /* dc_audio.c */

/* S3Service calls this every frame: the only per-frame hook the platform gets. */
void C2_HOOK_FASTCALL PDS3ServiceCDA(tS32 pDelta_time) {
    (void)pDelta_time;
    DCServiceSampleChannels();
}
