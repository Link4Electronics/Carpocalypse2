#include "interface-options.h"

#include "interface.h"
#include "interface-graphics.h"
#include "interface-quit.h"
#include "interface-main.h"
#include "network.h"
#include "init.h"
#include "loading2.h"
#include "intrface.h"
#include "main.h"
#include "input.h"
#include "sound.h"
#include "globvars.h"
#include "globvrpb.h"
#include "joystick.h"

#include "platform.h"
extern int C2_HOOK_FASTCALL Generic_MenuHandler(tFrontend_spec* pFrontend);
extern int C2_HOOK_FASTCALL Options_Infunc(tFrontend_spec* pFrontend);
extern int C2_HOOK_FASTCALL Options_Outfunc(tFrontend_spec* pFrontend);
extern int C2_HOOK_FASTCALL Options_AbortRace(tFrontend_spec* pFrontend);
extern int C2_HOOK_FASTCALL Options_AbortGame(tFrontend_spec* pFrontend);
extern int C2_HOOK_FASTCALL Options_MusicOn(tFrontend_spec* pFrontend);
extern int C2_HOOK_FASTCALL Options_MusicOff(tFrontend_spec* pFrontend);
extern int C2_HOOK_FASTCALL Options_Ok(tFrontend_spec* pFrontend);
extern void C2_HOOK_FASTCALL InitJoysticks(void);
extern tFrontend_spec gFrontend_CONTROLS;
extern tFrontend_spec gFrontend_LOAD_GAME;
extern tFrontend_slider* gCurrent_frontend_scrollbars;
extern int gFrontend_scrollbars_updated;
extern tConnected_items* gConnected_items;
extern tStruct_00686508* gPTR_00686508;

// GLOBAL: CARMA2_HW 0x00632c60
tFrontend_spec gFrontend_OPTIONS = {
    "Options",
    0,
    22,
    Options_Infunc,
    Options_Outfunc,
    Generic_MenuHandler,
    &gFrontend_MAIN,
    0,
    0,
    0,
    6,
    0,
    0,
    {
        { 0x14,  Options_AbortRace,  NULL,                       0, 17, 18, 0, 0, 0, 0, 1, 1, },
        { 0x15,  Options_AbortGame,  NULL,                       0, 17, 18, 0, 0, 0, 0, 1, 1, },
        { 0x16,  temp,               &gFrontend_CONTROLS,   0, 17, 18, 0, 0, 0, 0, 1, 1, },
        { 0xed,  temp,               &gFrontend_GRAPHICS,   0, 17, 18, 0, 0, 0, 0, 1, 1, },
        { 0x18,  temp,               &gFrontend_LOAD_GAME,  0, 17, 18, 0, 0, 0, 0, 1, 1, },
        { 0x19,  temp,               NULL,                       0, 0,  0,  0, 0, 0, 0, 0, 1, },
        { 0x402, temp,               NULL,                       0, 0,  0,  0, 0, 0, 0, 0, 1, },
        { 0x402, temp,               NULL,                       0, 0,  0,  0, 0, 0, 0, 0, 1, },
        { 0x402, temp,               NULL,                       0, 0,  0,  0, 0, 0, 0, 0, 1, },
        { 0x1a,  temp,               NULL,                       0, 0,  0,  0, 0, 0, 0, 0, 1, },
        { 0x402, temp,               NULL,                       0, 0,  0,  0, 0, 0, 0, 1, 1, 0, 1, 1, },
        { 0x402, temp,               NULL,                       0, 0,  0,  0, 0, 0, 0, 1, 1, 1, 0, 0, },
        { 0x402, temp,               NULL,                       0, 0,  0,  0, 0, 0, 0, 1, 1, 1, 0, 0, },
        /* Dreamcast: music has a slider like the effects one (OPTIONS.TXT is patched to match) */
        { 0x402, temp,               NULL,                       0, 0,  0,  0, 0, 0, 0, 0, 1, },
        { 0x402, temp,               NULL,                       0, 0,  0,  0, 0, 0, 0, 0, 1, },
        { 0x402, temp,               NULL,                       0, 0,  0,  0, 0, 0, 0, 0, 1, },
        { 0x1b,  temp,               NULL,                       0, 0,  0,  0, 0, 0, 0, 0, 1, },
        { 0x402, temp,               NULL,                       0, 0,  0,  0, 0, 0, 0, 1, 1, 0, 1, 1, },
        { 0x402, temp,               NULL,                       0, 0,  0,  0, 0, 0, 0, 1, 1, 1, 0, 0, },
        { 0x402, temp,               NULL,                       0, 0,  0,  0, 0, 0, 0, 1, 1, 1, 0, 0, },
        { 0x7,   Options_Ok,         (void*)1,                   0, 17, 18, 0, 0, 0, 0, 1, 1, },
        { 0x1c,  temp,               &gFrontend_QUIT,       0, 17, 18, 0, 0, 0, 0, 1, 1, },
    },
};

extern int gFrontend_next_menu;

// GLOBAL: CARMA2_HW 0x00688ae4
int gValid_stashed_save_game;

// GLOBAL: CARMA2_HW 0x00763820
tFrontend_slider gOptions_sound_slider;
static tFrontend_slider gOptions_music_slider;

#ifdef CARPOCALYPSE2_MATCHING
extern void C2_HOOK_FASTCALL EdgeTriggerModeOff(void);
extern void C2_HOOK_FASTCALL EdgeTriggerModeOn(void);
extern void C2_HOOK_FASTCALL FuckWithWidths(tFrontend_spec* pFrontend);
extern void C2_HOOK_FASTCALL LoadMenuSettings(tFrontend_spec* pFrontend);
extern void C2_HOOK_FASTCALL SelectThisItemIn(tFrontend_spec* pFrontend, int pGroup, int pValue);
extern void C2_HOOK_FASTCALL WaitForNoKeys(void);
extern char gDouble_0058a068[];
extern tNet_mode gNet_mode;
extern tProgram_state gProgram_state;
#endif
static void C2_HOOK_FASTCALL Slider_MusicProc(tFrontend_slider* pSlider) {

    gProgram_state.music_volume = (int)(255.0 * pSlider->value);
    SetSoundVolumes(1);
}

// FUNCTION: CARMA2_HW 0x00474660
void C2_HOOK_FASTCALL Slider_EffectsProc(tFrontend_slider* pSlider) {

    gProgram_state.effects_volume = (int)(255.0 * pSlider->value);
    SetSoundVolumes(0);
    DRS3StartSound(gEffects_outlet, eSoundId_LeftButton);
}

void C2_HOOK_FASTCALL DisplayVolumeSettings(tFrontend_spec* pFrontend) {

    gOptions_sound_slider.value = gProgram_state.effects_volume / 255.0;
    gOptions_music_slider.value = gProgram_state.music_volume / 255.0;
}

// FUNCTION: CARMA2_HW 0x00474530
int C2_NAKED C2_HOOK_FASTCALL Options_Infunc(tFrontend_spec* pFrontend) {
#ifndef CARPOCALYPSE2_MATCHING

    if (!pFrontend->loaded) {
        LoadMenuSettings(pFrontend);
        FuckWithWidths(pFrontend);
        if (pFrontend->previous != NULL) {
            pFrontend->previous->isPreviousSomeOtherMenu = 1;
        }
    }
    gFrontend_scrollbars_updated = 0;
    EdgeTriggerModeOff();
    WaitForNoKeys();
    EdgeTriggerModeOn();
    gCurrent_frontend_scrollbars = NULL;
    gConnected_items = NULL;
    gPTR_00686508 = NULL;
    gOptions_sound_slider.flags = 0;
    gOptions_sound_slider.itemid_left_reference = 10;
    gOptions_sound_slider.itemid_start = 6;
    gOptions_sound_slider.width = 236;
    gOptions_sound_slider.callback = Slider_EffectsProc;
    gOptions_sound_slider.field_0x14 = 0.f;
    gOptions_sound_slider.field_0x18 = 1.f;
    gOptions_sound_slider.next = &gOptions_music_slider;
    gOptions_music_slider = gOptions_sound_slider;
    gOptions_music_slider.itemid_left_reference = 17;
    gOptions_music_slider.itemid_start = 13;
    gOptions_music_slider.callback = Slider_MusicProc;
    gOptions_music_slider.next = NULL;
    gCurrent_frontend_scrollbars = &gOptions_sound_slider;
    DisplayVolumeSettings(pFrontend);
    if (gProgram_state.racing) {
        pFrontend->items[0].enabled = kFrontendItemEnabled_enabled;
        pFrontend->items[1].enabled = kFrontendItemEnabled_enabled;
    } else {
        pFrontend->items[0].enabled = kFrontendItemEnabled_disabled;
        if (gProgram_state.field_0x2c) {
            pFrontend->items[1].enabled = kFrontendItemEnabled_enabled;
        } else {
            pFrontend->items[1].enabled = kFrontendItemEnabled_disabled;
        }
    }
    if (gNet_mode == eNet_mode_none) {
        pFrontend->items[4].enabled = kFrontendItemEnabled_enabled;
    } else {
        pFrontend->items[4].enabled = kFrontendItemEnabled_disabled;
    }
    return 1;
#else
    __asm {
            push ebx
            push esi
            mov esi, ecx
            xor ebx, ebx
            push edi
            mov edi, 1
            cmp dword ptr [esi + 0xad1c], ebx
            jne L00474560
            call LoadMenuSettings
            mov ecx, esi
            call FuckWithWidths
            mov eax, dword ptr [esi + 0x114]
            cmp eax, ebx
            je L00474560
            mov dword ptr [eax + 0xb8c0], edi
    L00474560:
            mov dword ptr [gFrontend_scrollbars_updated], ebx
            call EdgeTriggerModeOff
            call WaitForNoKeys
            call EdgeTriggerModeOn
            fild dword ptr [gProgram_state+0x74]
            mov eax, dword ptr [gProgram_state+0x70]
            mov dword ptr [gConnected_items], ebx
            cmp eax, 0x80
            mov dword ptr [gPTR_00686508], ebx
            _emit 0xdc
        _emit 0x0d
        _emit 0x08
        _emit 0xa1
        _emit 0x58
        _emit 0x00
            mov byte ptr [gOptions_sound_slider], bl
            mov dword ptr [gOptions_sound_slider+0x4], 0xa
            mov dword ptr [gOptions_sound_slider+0x8], 6
            mov dword ptr [gOptions_sound_slider+0xc], 0xec
            mov dword ptr [gOptions_sound_slider+0x1c], 0x474660
            mov dword ptr [gOptions_sound_slider+0x14], 0
            fstp dword ptr [gOptions_sound_slider+0x10]
            mov dword ptr [gOptions_sound_slider+0x18], 0x3f800000
            mov dword ptr [gOptions_sound_slider+0x20], ebx
            mov dword ptr [gCurrent_frontend_scrollbars], 0x763820
            jl L004745f5
            push 0xe
            jmp L004745f7
    L004745f5:
            push 0xf
    L004745f7:
            mov edx, edi
            mov ecx, esi
            call SelectThisItemIn
            mov ecx, dword ptr [gProgram_state+0x28]
            or eax, 0xffffffff
            cmp ecx, ebx
            je L0047461b
            mov dword ptr [esi + 0x158], edi
            mov dword ptr [esi + 0x2b0], edi
            jmp L00474639
    L0047461b:
            mov dword ptr [esi + 0x158], eax
            mov ecx, dword ptr [gProgram_state+0x2c]
            cmp ecx, ebx
            je L00474633
            mov dword ptr [esi + 0x2b0], edi
            jmp L00474639
    L00474633:
            mov dword ptr [esi + 0x2b0], eax
    L00474639:
            cmp dword ptr [gNet_mode], ebx
            jne L0047464d
            mov dword ptr [esi + 0x6b8], edi
            mov eax, edi
            pop edi
            pop esi
            pop ebx
            ret
    L0047464d:
            mov dword ptr [esi + 0x6b8], eax
            mov eax, edi
            pop edi
            pop esi
            pop ebx
            ret
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
#endif
}

// FUNCTION: CARMA2_HW 0x00474690
int C2_HOOK_FASTCALL Options_Outfunc(tFrontend_spec* pFrontend) {

    SaveOptions();
    return 1;
}

// FUNCTION: CARMA2_HW 0x00474730
int C2_HOOK_FASTCALL Options_AbortRace(tFrontend_spec* pFrontend) {
    if (gProgram_state.racing) {
        gAbandon_game = 1;
        if (gNet_mode != eNet_mode_host) {
            gProgram_state.prog_status = eProg_idling;
        }
    }
    return 1;
}

// FUNCTION: CARMA2_HW 0x00474760
int C2_HOOK_FASTCALL Options_AbortGame(tFrontend_spec* pFrontend) {

    if (gProgram_state.racing || gNet_mode != eNet_mode_none) {
        if (gProgram_state.racing) {
            gAbandon_game = 1;
        }
        gProgram_state.prog_status = eProg_idling;
        gNo_current_game = 1;
        return 1;
    } else {
        gValid_stashed_save_game = gProgram_state.racing;
        ShutdownNetIfRequired();
        LoadRaces(gRace_list, &gNumber_of_races, -1);
        InitGame(gDev_initial_race);
        gFrontend_next_menu = kFrontend_menu_main;
        return 3;
    }
}

// FUNCTION: CARMA2_HW 0x004746a0
int C2_HOOK_FASTCALL Options_MusicOn(tFrontend_spec* pFrontend) {

    gProgram_state.music_volume = 255;
    DisplayVolumeSettings(pFrontend);
    SetSoundVolumes(1);
    return 0;
}

// FUNCTION: CARMA2_HW 0x004746e0
int C2_HOOK_FASTCALL Options_MusicOff(tFrontend_spec* pFrontend) {

    gProgram_state.music_volume = 0;
    DisplayVolumeSettings(pFrontend);
    SetSoundVolumes(1);
    return 0;
}

// FUNCTION: CARMA2_HW 0x00474720
int C2_HOOK_FASTCALL Options_Ok(tFrontend_spec* pFrontend) {

    return 0;
}

// FUNCTION: CARMA2_HW 0x004747d0
int C2_HOOK_FASTCALL Options_Quit(tFrontend_spec* pFrontend) {

    PDInitJoysticks();
    QuitGame();
    return 2;
}