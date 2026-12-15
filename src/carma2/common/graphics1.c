#include "graphics1.h"

#include "init.h"
#include "displays.h"
#include "font.h"
#include "mainloop.h"
#include "utility.h"
#include "errors.h"
#include "loading3.h"
#include "brender/brender.h"
#include "globvars.h"
#include "globvrbm.h"
#include "globvrpb.h"
#include "platform.h"
#include "carpocalypse2_types.h"
#include "carpocalypse2_macros.h"

#include <limits.h>
// GLOBAL: CARMA2_HW 0x00703e24
int gWidth;

// GLOBAL: CARMA2_HW 0x00703e20
int gHeight;

// GLOBAL: CARMA2_HW 0x00705060
int gX_offset;

// GLOBAL: CARMA2_HW 0x006baa2c
int gY_offset;

// GLOBAL: CARMA2_HW 0x0068be30
int gBrZb_initialized;

// GLOBAL: CARMA2_HW 0x006a22bc
br_pixelmap* gRear_pixelmap;

// GLOBAL: CARMA2_HW 0x006a22b8
br_pixelmap* gEvalu;

// GLOBAL: CARMA2_HW 0x006a22f8
tWobble_spec gWobble_array[5];

// GLOBAL: CARMA2_HW 0x00705080
float gCosine_array[64];

// GLOBAL: CARMA2_HW 0x0065fdc8
tShadow_level gShadow_level = eShadow_us_only;

// GLOBAL: CARMA2_HW 0x0068be38
int gRender_indent;

// GLOBAL: CARMA2_HW 0x006baa40
#ifdef __DREAMCAST__
/* Only the physics workspace uses it here (the PVR driver needs no primitive heap).
 * shortcut: 80 KB less than retail; grow it if physics reports "out of memory". */
tU8 gTemporary_physics_render_buffer[220000];
#else
tU8 gTemporary_physics_render_buffer[300000];
#endif

// GLOBAL: CARMA2_HW 0x00705188
int gScreen_wobble_x;

// GLOBAL: CARMA2_HW 0x00705184
int gScreen_wobble_y;

#ifdef CARPOCALYPSE2_MATCHING
#endif
#ifdef CARPOCALYPSE2_MATCHING
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern br_pixelmap* C2_HOOK_CDECL BrMapAdd();
extern void C2_HOOK_CDECL BrPixelmapFree();
extern br_pixelmap* C2_HOOK_CDECL BrPixelmapMatch();
extern void C2_HOOK_CDECL BrZbsBegin();
extern br_pixelmap* C2_HOOK_FASTCALL DRPixelmapAllocate(br_uint_8 pType, br_uint_16 pW, br_uint_16 pH, void* pPixels, int pFlags);
extern br_pixelmap* C2_HOOK_FASTCALL DRPixelmapAllocateSub(br_pixelmap* pPm, br_uint_16 pX, br_uint_16 pY, br_uint_16 pW, br_uint_16 pH);
extern void C2_NORETURN C2_HOOK_CDECL FatalError();
extern void C2_HOOK_FASTCALL PDAllocateScreenAndBack(void);
extern br_pixelmap* gBack_screen;
extern int gGraf_spec_index;
extern tGraf_spec gGraf_specs[2];
extern br_pixelmap* gRender_screen;
extern br_pixelmap* gScreen;
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern br_actor* C2_HOOK_CDECL BrActorAdd();
extern br_actor* C2_HOOK_CDECL BrActorAllocate();
extern void C2_HOOK_CDECL BrClipPlaneDisable();
extern br_material* C2_HOOK_CDECL BrMaterialFind();
extern void C2_HOOK_CDECL BrMatrix34Identity();
extern br_model* C2_HOOK_CDECL BrModelAllocate();
extern br_pixelmap* C2_HOOK_FASTCALL LoadPixelmap(const char* pPath_name);
extern char gConst_kangeroo_force_factor[];
extern int gDisable_sound;
extern int gHud_tinted4;
extern float gPrevious_rear_yon;
extern br_actor* gUniverse_actor;
#endif
// FUNCTION: CARMA2_HW 0x004e4e20
void C2_HOOK_FASTCALL SetScreenWobble(int pWobble_x, int pWobble_y) {
    gScreen_wobble_x = pWobble_x;
    gScreen_wobble_y = pWobble_y;
}

// GLOBAL: CARMA2_HW 0x00703e28
int gHud_actor_storage_size;

// GLOBAL: CARMA2_HW 0x00704e60
br_actor* gHud_actor_storage[128];

// GLOBAL: CARMA2_HW 0x00655e54
int gHeadup_detail_level = 5;

// MungeClipPlane

// TryThisEdge

// ProcessShadow

// RenderShadows
// FUNCTION: CARMA2_HW 0x004e9940

void C2_HOOK_FASTCALL SetShadowLevel(tShadow_level pLevel) {
    gShadow_level = pLevel;
}

// FUNCTION: CARMA2_HW 0x004e9950
tShadow_level C2_HOOK_FASTCALL GetShadowLevel(void) {
    return gShadow_level;
}

// GetShadowLevel

// ToggleShadow

// GLOBAL: CARMA2_HW 0x006a2444
extern br_actor* gShadow_actor;

// GLOBAL: CARMA2_HW 0x006a27e4
extern br_model* gShadow_model;

// GLOBAL: CARMA2_HW 0x006a27e0
extern br_material* gShadow_material;

// GLOBAL: CARMA2_HW 0x006a27d0
extern br_vector3 gShadow_light_ray;

// GLOBAL: CARMA2_HW 0x006a27b0
extern br_vector3 gShadow_light_x;

// GLOBAL: CARMA2_HW 0x006a27c0
extern br_vector3 gShadow_light_z;

// GLOBAL: CARMA2_HW 0x006a2448
extern tClip_details gShadow_clip_planes[8];

// GLOBAL: CARMA2_HW 0x006a2488
extern tSaved_table gSaved_shade_tables[100];

// GLOBAL: CARMA2_HW 0x006a23d8
extern int gFancy_shadow;

// FUNCTION: CARMA2_HW 0x004e99d0
void C2_HOOK_FASTCALL InitShadow(void) {
    int i;

    for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(gShadow_clip_planes); i++) {
        gShadow_clip_planes[i].clip = BrActorAllocate(BR_ACTOR_CLIP_PLANE, NULL);
        BrActorAdd(gUniverse_actor, gShadow_clip_planes[i].clip);
        BrClipPlaneDisable(gShadow_clip_planes[i].clip);
        BrMatrix34Identity(&gShadow_clip_planes[i].clip->t.t.mat);
    }

    gFancy_shadow = 1;
    gShadow_material = BrMaterialFind("SHADOW.MAT");
#ifndef CARPOCALYPSE2_MATCHING
    if (gShadow_material == NULL) {
        /* SHADOW.MAT is not present in the retail data set; the fancy path
         * uses the track materials instead, but keep a material around for
         * the solid-shadow toggle. */
        gShadow_material = BrMaterialAllocate(NULL);
        gShadow_material->flags &= ~BR_MATF_LIGHT;
        gShadow_material->flags |= BR_MATF_ALWAYS_VISIBLE;
        BrMaterialAdd(gShadow_material);
    }
#endif
#ifdef __DREAMCAST__
    /* the fancy shadow redraws the track faces darkened by lighting, which
     * dcrend does not compute: draw a translucent black one instead */
    gFancy_shadow = 0;
    gShadow_material->colour_map = NULL;
    gShadow_material->colour = BR_COLOUR_RGB(0, 0, 0);
    gShadow_material->opacity = 110;
    gShadow_material->flags &= ~(BR_MATF_LIGHT | BR_MATF_PRELIT);
    gShadow_material->flags |= BR_MATF_ALWAYS_VISIBLE;
    BrMaterialUpdate(gShadow_material, BR_MATU_ALL);
#endif
    BrVector3Set(&gShadow_light_ray, 0.f, -1.f, 0.f);
    BrVector3Set(&gShadow_light_z, 0.f, 0.f, -1.f);
    BrVector3Set(&gShadow_light_x, 1.f, 0.f, 0.f);

    gShadow_model = BrModelAllocate("", 0, 0);
    gShadow_model->flags = 6;
    gShadow_actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);
    gShadow_actor->model = gShadow_model;
    BrActorAdd(gUniverse_actor, gShadow_actor);
}

// SaveShadeTable

// SaveShadeTables

// GLOBAL: CARMA2_HW 0x006a27a8
extern int gSaved_table_count;

// FUNCTION: CARMA2_HW 0x004e9b60
void C2_HOOK_FASTCALL DisposeSavedShadeTables(void) {
#ifndef CARPOCALYPSE2_MATCHING
    int i;

    for (i = 0; i < CARPOCALYPSE2_ASIZE(gSaved_shade_tables); i++) {
        if (gSaved_shade_tables[i].copy != NULL) {
            BrMemFree(gSaved_shade_tables[i].copy);
            gSaved_shade_tables[i].copy = NULL;
        }
    }
    gSaved_table_count = 0;
#else
    int i;

    for (i = 0; i < gSaved_table_count; i++) {
        BrMemFree(gSaved_shade_tables[i].copy);
    }
#endif
}

// ShadowMode

// LollipopizeActor

// ResetLollipopQueue

// RenderLollipops

// FUNCTION: CARMA2_HW 0x004e4940
void C2_HOOK_FASTCALL SetupDepthBuffer(void) {
    if (gDepth_buffer != NULL) {
        BrPixelmapFree(gDepth_buffer);
        gDepth_buffer = NULL;
    }
    gDepth_buffer = BrPixelmapMatch(gBack_screen, BR_PMMATCH_DEPTH_16);
    if (gDepth_buffer == NULL) {
        FatalError(kFatalError_AllocateZBuffer);
    }
}

// FUNCTION: CARMA2_HW 0x004e4980
void C2_NAKED C2_HOOK_FASTCALL SetBRenderScreenAndBuffers(int pX_offset, int pY_offset, int pWidth, int pHeight) {
#ifndef CARPOCALYPSE2_MATCHING

    PDAllocateScreenAndBack();
    if (pWidth == 0) {
        pWidth = gBack_screen->width;
    }
    if (pHeight == 0) {
        pHeight = gBack_screen->height;
    }
    gRender_screen = DRPixelmapAllocateSub(gBack_screen, pX_offset, pY_offset, pWidth, pHeight);
    gWidth = pWidth;
    gHeight = pHeight;
    gX_offset = pX_offset;
    gY_offset = pY_offset;
    if (gGraf_specs[gGraf_spec_index].doubled) {
        gScreen->base_x = (gGraf_specs[gGraf_spec_index].phys_width - 2 * gGraf_specs[gGraf_spec_index].total_width) / 2;
        gScreen->base_y = (gGraf_specs[gGraf_spec_index].phys_height - 2 * gGraf_specs[gGraf_spec_index].total_height) / 2;
    } else {
        gScreen->base_x = (gGraf_specs[gGraf_spec_index].phys_width - gGraf_specs[gGraf_spec_index].total_width) / 2;
        gScreen->base_y = (gGraf_specs[gGraf_spec_index].phys_height - gGraf_specs[gGraf_spec_index].total_height) / 2;
    }

    gScreen->origin_x = 0;
    gScreen->origin_y = 0;
    if (gBack_screen == NULL) {
        FatalError(kFatalError_AllocateOffScreenBuffer);
    }

    if (gDepth_buffer != NULL) {
        BrPixelmapFree(gDepth_buffer);
        gDepth_buffer = NULL;
    }
    gDepth_buffer = BrPixelmapMatch(gBack_screen, BR_PMMATCH_DEPTH_16);
    if (gDepth_buffer == NULL) {
        FatalError(kFatalError_AllocateZBuffer);
    }

    BrZbsBegin(gRender_screen->type, gDepth_buffer->type, gTemporary_physics_render_buffer, sizeof(gTemporary_physics_render_buffer));
    gBrZb_initialized = 1;
    gRear_pixelmap = DRPixelmapAllocate(gScreen->type, 64, 64, NULL, 0);
    BrMapAdd(gRear_pixelmap);
#else
    __asm {
            push ebx
            push ebp
            push esi
            push edi
            mov ebx, edx
            mov ebp, ecx
            call PDAllocateScreenAndBack
            mov esi, dword ptr [esp + 0x14]
            mov ecx, dword ptr [gBack_screen]
            test esi, esi
            jne L004e49a1
            xor esi, esi
            mov si, word ptr [ecx + 0x34]
    L004e49a1:
            mov edi, dword ptr [esp + 0x18]
            test edi, edi
            jne L004e49ad
            mov di, word ptr [ecx + 0x36]
    L004e49ad:
            push edi
            push esi
            push ebx
            mov edx, ebp
            call DRPixelmapAllocateSub
            mov dword ptr [gRender_screen], eax
            mov eax, dword ptr [gGraf_spec_index]
            mov dword ptr [gWidth], esi
            xor esi, esi
            lea ecx, [eax + eax*2]
            mov dword ptr [gX_offset], ebp
            mov dword ptr [gY_offset], ebx
            mov dword ptr [gHeight], edi
            lea ecx, [eax + ecx*4]
            shl ecx, 2
            cmp dword ptr [ecx + gGraf_specs+0x8], esi
            je L004e4a3a
            mov edx, dword ptr [ecx + gGraf_specs+0xc]
            mov eax, dword ptr [ecx + gGraf_specs+0x28]
            shl edx, 1
            mov ecx, dword ptr [gScreen]
            sub eax, edx
            cdq
            sub eax, edx
            sar eax, 1
            mov word ptr [ecx + 0x30], ax
            mov eax, dword ptr [gGraf_spec_index]
            lea edx, [eax + eax*2]
            lea eax, [eax + edx*4]
            shl eax, 2
            mov ecx, dword ptr [eax + gGraf_specs+0x10]
            mov eax, dword ptr [eax + gGraf_specs+0x2c]
            shl ecx, 1
            sub eax, ecx
            cdq
            sub eax, edx
            mov edx, dword ptr [gScreen]
            sar eax, 1
            mov word ptr [edx + 0x32], ax
            jmp L004e4a82
    L004e4a3a:
            mov eax, dword ptr [ecx + gGraf_specs+0x28]
            mov ebx, dword ptr [ecx + gGraf_specs+0xc]
            mov ecx, dword ptr [gScreen]
            sub eax, ebx
            cdq
            sub eax, edx
            sar eax, 1
            mov word ptr [ecx + 0x30], ax
            mov eax, dword ptr [gGraf_spec_index]
            lea edx, [eax + eax*2]
            lea ecx, [eax + edx*4]
            shl ecx, 2
            mov eax, dword ptr [ecx + gGraf_specs+0x2c]
            mov ebx, dword ptr [ecx + gGraf_specs+0x10]
            mov ecx, dword ptr [gScreen]
            sub eax, ebx
            cdq
            sub eax, edx
            sar eax, 1
            mov word ptr [ecx + 0x32], ax
    L004e4a82:
            mov edx, dword ptr [gScreen]
            mov word ptr [edx + 0x38], si
            mov eax, dword ptr [gScreen]
            mov word ptr [eax + 0x3a], si
            mov eax, dword ptr [gBack_screen]
            cmp eax, esi
            jne L004e4aa8
            push 1
            call FatalError
            add esp, 4
    L004e4aa8:
            mov eax, dword ptr [gDepth_buffer]
            cmp eax, esi
            je L004e4ac0
            push eax
            call BrPixelmapFree
            add esp, 4
            mov dword ptr [gDepth_buffer], esi
    L004e4ac0:
            mov ecx, dword ptr [gBack_screen]
            push 1
            push ecx
            call BrPixelmapMatch
            add esp, 8
            cmp eax, esi
            mov dword ptr [gDepth_buffer], eax
            jne L004e4ae9
            push 2
            call FatalError
            mov eax, dword ptr [gDepth_buffer]
            add esp, 4
    L004e4ae9:
            mov dl, byte ptr [eax + 0x2c]
            mov eax, dword ptr [gRender_screen]
            push 0x493e0
            push offset gTemporary_physics_render_buffer
            mov cl, byte ptr [eax + 0x2c]
            push edx
            push ecx
            call BrZbsBegin
            mov eax, dword ptr [gScreen]
            add esp, 0x10
            mov dword ptr [gBrZb_initialized], 1
            mov edx, 0x40
            mov cl, byte ptr [eax + 0x2c]
            push esi
            push esi
            push 0x40
            call DRPixelmapAllocate
            mov dword ptr [gRear_pixelmap], eax
            push eax
            call BrMapAdd
            add esp, 4
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 8
            nop
            nop
            nop
    }
#endif
}

// AdjustRenderScreenSize

// ScreenSmaller

// ScreenLarger

// FUNCTION: CARMA2_HW 0x004e4d30
void C2_HOOK_FASTCALL ClearWobbles(void) {
    int i;

    for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(gWobble_array); ++i) {
        gWobble_array[i].time_started = 0;
    }
}

// FUNCTION: CARMA2_HW 0x004e4d50
void C2_HOOK_FASTCALL InitWobbleStuff(void) {
    int i;

    ClearWobbles();
    for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(gCosine_array); i++) {
        gCosine_array[i] = (float)cos((double)i / 64.0 * 3.141592653589793 / 2.0);
    }

    gEvalu = LoadPixelmap("Evalu01.PIX");
}

// FUNCTION: CARMA2_HW 0x004e4db0
void C2_HOOK_STDCALL NewScreenWobble(double pAmplitude_x, double pAmplitude_y, double pPeriod) {
    int i;
    int index = -1;
    int oldest_time = INT_MAX;

    for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(gWobble_array); ++i) {
        if (gWobble_array[i].time_started == 0) {
            index = i;
            break;
        }
        if (gWobble_array[i].time_started < oldest_time) {
            oldest_time = gWobble_array[i].time_started;
            index = i;
        }
    }
    gWobble_array[index].time_started = (int)GetTotalTime();
    gWobble_array[index].amplitude_x = (float)pAmplitude_x;
    gWobble_array[index].amplitude_y = (float)pAmplitude_y;
    gWobble_array[index].period = (float)pPeriod;
}

// SetScreenWobble

// ResetScreenWobble

// CalculateWobblitude

// ProcessNonTrackActors

// ConditionallyFillWithSky

// FoxyStuff

// DoARenderPass

// DoACompleteRenderPass

// RenderAFrame

// FUNCTION: CARMA2_HW 0x004e5a70
void C2_HOOK_FASTCALL StartRenderingHeadups(void) {
    CleanPolyFontDanglers();
    gHud_actor_storage_size = 0;
    gRender_poly_text = 0;
}

// FUNCTION: CARMA2_HW 0x004e5ad0
void C2_HOOK_FASTCALL RenderThisHeadup(br_actor* pActor) {

    if (gHud_actor_storage_size >= (int)CARPOCALYPSE2_ASIZE(gHud_actor_storage)) {
        BrFailure("Not enough HUD actor storage");
    }
    gHud_actor_storage[gHud_actor_storage_size] = pActor;
    gHud_actor_storage_size += 1;
}

void C2_HOOK_FASTCALL CleanPolyFontDangler(void) {
    int i;
    br_actor* a;

    for (i = 0; i < gCount_polyfont_glyph_actors; i++) {
        a = gPolyfont_glyph_actors[i];
        if (a->parent != NULL) {
            BrActorRemove(a);
        }
    }
    gCount_polyfont_glyph_actors = 0;
}

// FUNCTION: CARMA2_HW 0x004e5b00
void C2_HOOK_FASTCALL StopRenderingHeadups(void) {
    int original_origin_x;
    int original_origin_y;
    int original_base_x;
    int original_base_Y;
    int i;
    br_actor* a;

    if (gCount_polyfont_glyph_actors != 0) {
        BrActorAdd(gHUD_root, gString_root_actor);
    }
    for (i = 0; i < gHud_actor_storage_size; i++) {
        a = gHud_actor_storage[i];
        if (a != NULL && a->prev == NULL) {
            BrActorAdd(gHUD_root, a);
        }
    }
    original_origin_x = gRender_screen->origin_x;
    original_origin_y = gRender_screen->origin_y;
    original_base_x = gRender_screen->base_x;
    original_base_Y = gRender_screen->base_y;
    gRender_screen->origin_x = 0;
    gRender_screen->origin_y = 0;
    gRender_screen->base_x = 0;
    gRender_screen->base_y = 0;
#ifdef __DREAMCAST__
    { /* the 3D HUD is drawn every other frame; the other frames send its polygons again (dcrend/video.c) */
        extern int DCHudSceneBegin(void);
        extern void DCHudSceneEnd(void);

        if (!DCHudSceneBegin()) {
            BrZbSceneRender(gHUD_root, gHUD_camera, gRender_screen, gDepth_buffer);
            DCHudSceneEnd();
        }
    }
#else
    BrZbSceneRender(gHUD_root, gHUD_camera, gRender_screen, gDepth_buffer);
#endif
    gRender_screen->origin_x = original_origin_x;
    gRender_screen->origin_y = original_origin_y;
    gRender_screen->base_x = original_base_x;
    gRender_screen->base_y = original_base_Y;
    if (gString_root_actor->parent != NULL) {
        BrActorRemove(gString_root_actor);
    }
    for (i = 0; i < gHud_actor_storage_size; i++) {
        a = gHud_actor_storage[i];
        if (a != NULL && a->parent != NULL) {
            BrActorRemove(a);
        }
    }
    gHud_actor_storage_size = 0;
    CleanPolyFontDangler();
    gRender_poly_text = 1;
/* Dreamcast: the 2D layer is composited above the 3D HUD, so nothing needs
 * drawing again (the second pass rendered every string's glyphs once more). */
#if !defined(CARPOCALYPSE2_MATCHING) && !defined(__DREAMCAST__)
    RedrawHeadupTexts(GetTotalTime());
#endif
}

// FUNCTION: CARMA2_HW 0x004e5c70
void C2_HOOK_FASTCALL CleanPolyFontDanglers(void) {
    int i;

    for (i = 0; i < gCount_polyfont_glyph_actors; i++) {
        br_actor* actor = gPolyfont_glyph_actors[i];
        if (actor->parent != NULL) {
            BrActorRemove(actor);
        }
    }
    gCount_polyfont_glyph_actors = 0;
}

#pragma inline_depth(0)
// FUNCTION: CARMA2_HW 0x0044b6a0
void C2_HOOK_FASTCALL DoTestHeadup(void) {
    // GLOBAL: CARMA2_HW 0x006815c0
    static int do_headup_material;

#ifdef __DREAMCAST__
    { /* a frame that repeats the last HUD (dcrend/video.c) does not need its textures loaded again */
        extern int gDCHudHidden;

        if (gDCHudHidden && gNet_mode == eNet_mode_none) {
            return;
        }
    }
#endif
    do_headup_material = !do_headup_material;
    if (do_headup_material) {
        BrMapUpdate(gCurrent_rev, BR_MAPU_ALL);
        gStatbarHUD1_material->colour_map = gCurrent_rev;
        BrMaterialUpdate(gStatbarHUD1_material, BR_MATU_COLOURMAP);
    }
    if (!do_headup_material) {
        BrMapUpdate(gDamage_hud, BR_MAPU_ALL);
        gStatbarHUD5_material->colour_map = gDamage_hud;
        BrMaterialUpdate(gStatbarHUD5_material, BR_MATU_COLOURMAP);
    }
    if (gNet_mode != eNet_mode_none) {
        if (gHeadup_detail_level % 3 > 0) {
            BrMatrix34Translate(&gStatbarHUD5_actor->t.t.mat, -448.f, 0.f, 0.f);
            RenderThisHeadup(gStatbarHUD5_actor);
            RenderThisHeadup(gStatbarHUD1_actor);
            if (gHeadup_detail_level % 3 > 1) {
                BrMatrix34Translate(&gArmour_actor->t.t.mat, 48.f, 35.f, 0.f);
                BrMatrix34Translate(&gPower_actor->t.t.mat, -102.f, 5.f, 0.f);
                BrMatrix34Translate(&gOffense_actor->t.t.mat, -252.f, -25.f, 0.f);
                RenderThisHeadup(gArmour_actor);
                RenderThisHeadup(gPower_actor);
                RenderThisHeadup(gOffense_actor);
            }
        }
        if (gHeadup_detail_level > 2) {
            RenderThisHeadup(gHeadup_actor);
        }
    } else {
        BrMatrix34Translate(&gArmour_actor->t.t.mat, 0.f, 0.f, 0.f);
        BrMatrix34Translate(&gPower_actor->t.t.mat, 0.f, 0.f, 0.f);
        BrMatrix34Translate(&gOffense_actor->t.t.mat, 0.f, 0.f, 0.f);
        if (gHeadup_detail_level % 3 > 0) {
            BrMatrix34Translate(&gStatbarHUD1_actor->t.t.mat, 142.f, 0.f, 0.f);
            BrMatrix34Translate(&gStatbarHUD5_actor->t.t.mat, -178.f, 0.f, 0.f);
            RenderThisHeadup(gStatbarHUD1_actor);
            RenderThisHeadup(gStatbarHUD5_actor);
            RenderThisHeadup(gTimerLeftHUD_actor);
            RenderThisHeadup(gTimerRightHUD_actor);
            if (gHeadup_detail_level % 3 > 1) {
                RenderThisHeadup(gArmour_actor);
                RenderThisHeadup(gPower_actor);
                RenderThisHeadup(gOffense_actor);
                RenderThisHeadup(gStatbarRightHUD_actor);
                RenderThisHeadup(gStatbarHUD3_actor);
                BrMatrix34Translate(&gStatbarHUD1_actor->t.t.mat, 0.f, 0.f, 0.f);
                BrMatrix34Translate(&gStatbarHUD5_actor->t.t.mat, 0.f, 0.f, 0.f);
            } else {
                PolyFontText(gHeadup_oppo_ped_text, 335, 50, kPolyfont_ingame_medium_blue, eJust_centre, 0);
            }
        }
        if (gHeadup_detail_level > 2) {
            RenderThisHeadup(gHeadup_actor);
        }
    }
}
#pragma inline_depth()

// GLOBAL: CARMA2_HW 0x0074cf90
br_pixelmap* gDAT_0074cf90;
// GLOBAL: CARMA2_HW 0x0074ca08
br_pixelmap* gDAT_0074ca08;
// GLOBAL: CARMA2_HW 0x0074cf7c
br_pixelmap* gDAT_0074cf7c;
// GLOBAL: CARMA2_HW 0x0074ca2c
br_pixelmap* gDAT_0074ca2c;
// GLOBAL: CARMA2_HW 0x0074ca48
br_pixelmap* gDAT_0074ca48;
// GLOBAL: CARMA2_HW 0x0074ca74
br_pixelmap* gDAT_0074ca74;

// FUNCTION: CARMA2_HW 0x0044b980
br_pixelmap* C2_HOOK_FASTCALL FUN_0044b980(int pIndex) {
    switch (pIndex) {
    case 0:
        return gBack_screen;
    case 1:
        return gCurrent_rev;
    case 3:
        return gDAT_0074cf90;
    case 5:
        return gDamage_hud;
    case 6:
        return gDAT_0074ca08;
    case 7:
        return gTimer_lhs;
    case 8:
        return gHud_timer_rhs;
    case 9:
        return gDAT_0074cf7c;
    case 10:
        return gDAT_0074ca2c;
    case 11:
        return gDAT_0074ca48;
    case 12:
        return gDAT_0074ca74;
    }
}

// FUNCTION: CARMA2_HW 0x0044ba10
void C2_HOOK_FASTCALL DisplayTimedMessage(char* pText) {
    LoadFont(1);
    ClearEntireScreen();
    DRPixelmapText(gBack_screen, 20, 50, &gFonts[1], pText, 600);
    PDScreenBufferSwap(0);
    WaitFor(500);
}
