/* Dreamcast platform: subsystems not implemented yet.
 * Sound (AICA) and network (modem/BBA) report "not available"; the game runs
 * silent and single-player until they are written. */
#include "platform.h"

#include <string.h>

tPD_S3_config gPD_S3_config;

/* ---- sound ---- */

int C2_HOOK_FASTCALL PDS3Init(void) { return 0; }
void C2_HOOK_FASTCALL PDS3Stop(void) {}
int C2_HOOK_FASTCALL PDS3Return0_C(tS3_channel* pChannel) { (void)pChannel; return 0; }
const char* C2_HOOK_FASTCALL PDS3GetWorkingDirectory(void) { return ""; }
void* C2_HOOK_FASTCALL PDS3CreateSoundBuffer(tS3_wav_info* pWav_info, void* pWav_buffer) { (void)pWav_info; (void)pWav_buffer; return NULL; }
void C2_HOOK_FASTCALL PDS3ReleaseSound(tS3_descriptor* pSound_descriptor) { (void)pSound_descriptor; }
int C2_HOOK_FASTCALL PDS3PlaySample(tS3_channel* pChannel) { (void)pChannel; return 0; }
int C2_HOOK_FASTCALL PDS3StopSampleChannel(tS3_channel* pChannel) { (void)pChannel; return 1; }
int C2_HOOK_FASTCALL PDS3IsSamplePlaying(tS3_channel* pChannel) { (void)pChannel; return 0; }
int C2_HOOK_FASTCALL PDS3UpdateChannelVolume(tS3_channel* pChannel) { (void)pChannel; return 1; }
int C2_HOOK_FASTCALL PDS3UpdateChannelFrequency(tS3_channel* pChannel) { (void)pChannel; return 1; }
tS3_error_codes C2_HOOK_FASTCALL PDS3StartMidiChannel(tS3_channel* pChannel) { (void)pChannel; return 0; }
int C2_HOOK_FASTCALL PDS3StopMidiChannel(tS3_channel* pChannel) { (void)pChannel; return 0; }
int C2_HOOK_FASTCALL PDS3IsMIDIStopped(tS3_channel* pChannel) { (void)pChannel; return 1; }
tS3_error_codes C2_HOOK_FASTCALL PDS3PlayCDAChannel(tS3_channel* pChannel) { (void)pChannel; return 0; }
int C2_HOOK_FASTCALL PDS3StopCDAChannel(tS3_channel* pChannel) { (void)pChannel; return 0; }
int C2_HOOK_FASTCALL PDS3IsCDAPlaying(void) { return 0; }
void C2_HOOK_FASTCALL PDS3UpdateCDAVolume(tS3_channel* pChannel, int pVolume) { (void)pChannel; (void)pVolume; }
void C2_HOOK_FASTCALL PDS3ServiceCDA(tS32 pDelta_time) { (void)pDelta_time; }

/* ---- network ---- */

void C2_HOOK_FASTCALL PDNetObtainSystemUserName(char* pName, int pMax_length) {
    strncpy(pName, "DREAMCAST", pMax_length);
    pName[pMax_length - 1] = 0;
}
int C2_HOOK_FASTCALL PDNetInitialise(void) { return -1; }
int C2_HOOK_FASTCALL PDNetShutdown(void) { return 0; }
int C2_HOOK_FASTCALL PDNetGetHeaderSize(void) { return 0; }
int C2_HOOK_FASTCALL PDNetGetNextJoinGame(tNet_game_details* pGame, int pIndex) { (void)pGame; (void)pIndex; return 0; }
int C2_HOOK_FASTCALL PDNetJoinGame(tNet_game_details* pGame_details, const char* pName) { (void)pGame_details; (void)pName; return -1; }
void C2_HOOK_FASTCALL PDNetHostFinishGame(void) {}
void C2_HOOK_FASTCALL PDNetLeaveGame(void) {}
tNet_message* C2_HOOK_FASTCALL PDNetGetNextMessage(tNet_game_details* pDetails, void** gRemote_addr) { (void)pDetails; (void)gRemote_addr; return NULL; }
int C2_HOOK_FASTCALL PDNetSendMessageToAddress(tNet_game_details* pDetails, tNet_message* pMessage, void* pAddress) { (void)pDetails; (void)pMessage; (void)pAddress; return -1; }
