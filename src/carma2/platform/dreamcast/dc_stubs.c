/* Dreamcast platform: subsystems not implemented yet.
 * Network (modem/BBA), MIDI and CD music report "not available"; sound
 * effects are in dc_audio.c. */
#include "platform.h"

#include <string.h>

tPD_S3_config gPD_S3_config;

/* ---- sound ---- */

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

/* no CD-ROM install path: cutscenes are only looked for next to the data */
int C2_HOOK_FASTCALL PDReadSourceLocation(tPath_name pPath) { (void)pPath; return 0; }
