/* Dreamcast: there is no network game. This replaces netgame.c, network.c,
 * win95net.c and the multiplayer menus (~150 KB of code, tables and buffers).
 * gNet_mode stays eNet_mode_none, so the empty functions are never asked for
 * anything the game reads. */
#include "car.h"
#include "globvars.h"
#include "opponent.h"
#include "netgame.h"
#include "network.h"
#include "win95net.h"

const br_scalar gFLOAT_0058a3f8 = 1.0f;
const br_scalar gFLOAT_0058a3fc = -1.0f;
const br_scalar gFLOAT_0058a400 = 0.5f;
const br_scalar gFLOAT_0058a404 = 65534.0f;
const br_scalar gFLOAT_0058a408 = -0.5f;
const br_scalar gFLOAT_0058a40c = 0.000015259254723787308f;
int gInitialised_grid;
int gIt_or_fox;
tPlayer_ID gLocal_net_ID;
int gReceived_game_scores;

/* the multiplayer menus: only their addresses are compared */
char gFrontend_NETSYNC[4], gFrontend_NETWORK[4], gFrontend_NETWORK_SUMMARY[4];

void C2_HOOK_FASTCALL CarInContactWithFox(tNet_game_player_info* pPlayer) {
}

void C2_HOOK_FASTCALL DeclareWinner(int pWinner_index) {
}

void C2_HOOK_FASTCALL DefaultNetName(void) {
    PDNetObtainSystemUserName(gProgram_state.player_name, 32);
}

void C2_HOOK_FASTCALL DisableNetService(void) {
}

void C2_HOOK_FASTCALL DoNetScores(void) {
}

void C2_HOOK_FASTCALL NetBroadcastContents(tNet_message_chunk* pMessage) {
}

tNet_message* C2_HOOK_FASTCALL NetBuildGuaranteedMessage(tU8 pNet_message_type, int pOption) {
    return 0;
}

tNet_message* C2_HOOK_FASTCALL NetBuildMessage(undefined pArg1, undefined4 pArg2) {
    return 0;
}

tCar_spec* C2_HOOK_FASTCALL NetCarFromPlayerID(tPlayer_ID pPlayer) {
    return 0;
}

void C2_HOOK_FASTCALL NetDisposeGameDetails(tNet_game_details* pDetails) {
}

tU32 C2_HOOK_FASTCALL NetExtractGameID(tNet_game_details* pDetails) {
    return 0;
}

void C2_HOOK_FASTCALL NetFinishRace(tNet_game_details* pDetails, tRace_over_reason pReason) {
}

void C2_HOOK_FASTCALL NetFullScreenMessage(int pStr_index, int pLeave_it_up_there) {
}

tPlayer_status C2_HOOK_FASTCALL NetGetPlayerStatus(void) {
    return 0;
}

tNet_message_chunk* C2_HOOK_FASTCALL NetGetToHostContents(tNet_message_type pType, tU32 pSize_decider) {
    return 0;
}

tNet_message_chunk* C2_HOOK_FASTCALL NetGetToPlayerContents(tNet_message_type pType, tU32 pSize_decider, tPlayer_ID pPlayer_id) {
    return 0;
}

int C2_HOOK_FASTCALL NetGuaranteedSendMessageToAllPlayers(tNet_game_details* pDetails, tNet_message* pMessage, void* pNotifyFail) {
    return 0;
}

int C2_HOOK_FASTCALL NetGuaranteedSendMessageToEverybody(tNet_game_details* pNet_game, tNet_message* pMessage, undefined4 pArg3) {
    return 0;
}

void C2_HOOK_FASTCALL NetGuaranteedSendMessageToHost(tNet_game_details* pDetails, tNet_message* pMessage, void* pNotifyFail) {
}

int C2_HOOK_FASTCALL NetGuaranteedSendMessageToPlayer(tNet_game_details* pNet_game, tNet_message* pMessage, undefined4 pPlayer, undefined4 pArg4) {
    return 0;
}

int C2_HOOK_FASTCALL NetInitialise(void) {
    return 0;
}

void C2_HOOK_FASTCALL NetLeaveGame(tNet_game_details* pNet_game) {
}

tNet_game_player_info* C2_HOOK_FASTCALL NetPlayerFromCar(tCar_spec *pCar) {
    return 0;
}

void C2_HOOK_FASTCALL NetPlayerStatusChanged(tPlayer_status pNew_status) {
}

void C2_HOOK_FASTCALL NetReceiveAndProcessMessages(void) {
}

void C2_HOOK_FASTCALL NetSendHeadupToAllPlayers(char* pMessage) {
}

void C2_HOOK_FASTCALL NetSendHeadupToEverybody(const char* pMessage) {
}

void C2_HOOK_FASTCALL NetSendMessageStacks(void) {
}

int C2_HOOK_FASTCALL NetSendMessageToPlayer(tNet_game_details* pNet_game, tNet_message* pMessage, tPlayer_ID pPlayer_id) {
    return 0;
}

void C2_HOOK_FASTCALL NetService(int pIn_race) {
}

tNet_message_chunk* C2_HOOK_FASTCALL NetStartBroadcastContents(tNet_message_type pType, tU32 pSize_decider) {
    return 0;
}

void C2_HOOK_FASTCALL ReenableNetService(void) {
}

void C2_HOOK_FASTCALL ShutdownNetIfRequired(void) {
}

void C2_HOOK_FASTCALL DisableCar(tCar_spec* pCar) {

    if (pCar->driver_name[0] != '\0') {
        if (!pCar->disabled) {
            pCar->disabled = 1;
            ForceRebuildActiveCarList();
        }
        if (pCar->car_master_actor->t.t.mat.m[3][0] < 500.0f) {
            BrVector3Accumulate(&pCar->car_master_actor->t.t.translate.t, &gInitial_position);
            BrVector3Copy((br_vector3*)pCar->old_frame_mat.m[3], &pCar->car_master_actor->t.t.translate.t);
        }
    }
}

void C2_HOOK_FASTCALL DoNetGameManagement(void) {
}

void C2_HOOK_FASTCALL DoNetworkHeadups(int pCredits) {
}

void C2_HOOK_FASTCALL EnableCar(tCar_spec* pCar) {

    if (pCar->driver_name[0] != '\0') {
        if (pCar->disabled) {
            pCar->disabled = 0;
            ForceRebuildActiveCarList();
        }
        if (pCar->car_master_actor->t.t.mat.m[3][0] > 500.0f) {
            BrVector3Sub(&pCar->car_master_actor->t.t.translate.t, &pCar->car_master_actor->t.t.translate.t, &gInitial_position);
            BrVector3Copy((br_vector3*)pCar->old_frame_mat.m[3], &pCar->car_master_actor->t.t.translate.t);
        }
    }
}

void C2_HOOK_FASTCALL InitNetGameplayStuff(void) {
}

void C2_HOOK_FASTCALL InitPlayers(void) {
    gIt_or_fox = -1;
}

void C2_HOOK_FASTCALL SendCarData(tU32 pNext_frame_time) {
}

void C2_HOOK_FASTCALL SendGameplay(tPlayer_ID pPlayer, tNet_gameplay_mess pMess, int pParam_1, int pParam_2, int pParam_3, int pParam_4) {
}

void C2_HOOK_FASTCALL SendGameplayToAllPlayers(tNet_gameplay_mess pMess, int pParam_1, int pParam_2, int pParam_3, int pParam_4) {
}

void C2_HOOK_FASTCALL SignalToStartRace(void) {
}
