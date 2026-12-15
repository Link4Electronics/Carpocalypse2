#include "init.h"

#include "car.h"
#include "controls.h"
#include "crush.h"
#include "demo.h"
#include "depth.h"
#include "displays.h"
#include "drfile.h"
#include "drmem.h"
#include "errors.h"
#include "explosions.h"
#include "flicplay.h"
#include "font.h"
#include "globvars.h"
#include "globvrbm.h"
#include "globvrkm.h"
#include "globvrpb.h"
#include "grafdata.h"
#include "graphics.h"
#include "joystick.h"
#include "loading.h"
#include "netgame.h"
#include "network.h"
#include "oil.h"
#include "opponent.h"
#include "pedestrn.h"
#include "physics.h"
#include "piping.h"
#include "powerups.h"
#include "pratcam.h"
#include "platform.h"
#include "racemem.h"
#include "raycast.h"
#include "replay.h"
#include "skidmark.h"
#include "smashing.h"
#include "sound.h"
#include "spark.h"
#include "temp.h"
#include "tinted.h"
#include "trig.h"
#include "utility.h"
#include "video.h"
#include "world.h"

#include "brender/brender.h"

#include "carpocalypse2_macros.h"

#include "c2_stdlib.h"
#include "c2_string.h"
#include <time.h>
#include "init.h"

#include "network.h"
#include "netgame.h"
#include "drmem.h"
#include "structur.h"
#include "funks.h"
#include "loading2.h"
#include "crush1.h"
#include "drfile.h"
#include "displays.h"
#include "graphics1.h"
#include "graphics2.h"
#include "font.h"
#include "skidmark.h"
#include "grafdata.h"
#include "powerup.h"
#include "world3.h"
#include "raycast.h"
#include "spark.h"
#include "depth.h"
#include "brucetrk.h"
#include "flicplay.h"
#include "oil.h"
#include "utility.h"
#include "physics.h"
#include "movie.h"
#include "sound.h"
#include "packfile.h"
#include "fog.h"
#include "smash.h"
#include "errors.h"
#include "aiworld.h"
#include "pedestrn.h"
#include "graphics3.h"
#include "loading3.h"
#include "tintedpoly.h"
#include "lighting.h"
#include "globvars.h"
#include "globvrkm.h"
#include "globvrbm.h"
#include "globvrpb.h"
#include "platform.h"

#include "carpocalypse2_macros.h"

#include <string.h>
#include <time.h>
#include "init.h"

#include "funks.h"
#include "graphics1.h"
#include "utility.h"
#include "errors.h"
#include "packfile.h"
#include "globvars.h"
#include "globvrkm.h"

#include "carpocalypse2_macros.h"

#include <stdio.h>

#define Prepare2DModelAndMaterial(pModel, pMaterial, pConfigure_vertices, pColour, pPrims) \
    do { \
        if (pConfigure_vertices) { \
            (pModel)->faces[0].vertices[0] = 0; \
            (pModel)->faces[0].vertices[1] = 1; \
            (pModel)->faces[0].vertices[2] = 2; \
            (pModel)->faces[1].vertices[0] = 2; \
            (pModel)->faces[1].vertices[1] = 3; \
            (pModel)->faces[1].vertices[2] = 0; \
            BrVector3Set(&(pModel)->vertices[0].p, 150.0f, -20.0f, -2.0f); \
            BrVector3Set(&(pModel)->vertices[1].p, 150.0f, -100.0f, -2.0f); \
            BrVector3Set(&(pModel)->vertices[2].p, 200.0f, -100.0f, -2.0f); \
            BrVector3Set(&(pModel)->vertices[3].p, 200.0f, -20.0f, -2.0f); \
        } \
        (pMaterial)->colour = pColour; \
        (pMaterial)->flags = BR_MATF_ALWAYS_VISIBLE | BR_MATF_FORCE_FRONT; \
        if ((pPrims) != NULL) { \
            (pMaterial)->extra_prim = pPrims; \
        } \
        (pModel)->flags |= BR_MODF_KEEP_ORIGINAL; \
    } while (0)

#define Prepare2DModelToDim(pModel, pX, pY, pW, pH) \
    do { \
        (pModel)->vertices[0].p.v[0] = (pModel)->vertices[1].p.v[0] = (float)(pX); \
        (pModel)->vertices[0].p.v[1] = (pModel)->vertices[3].p.v[1] = (float)(-pY); \
        (pModel)->vertices[2].p.v[0] = (pModel)->vertices[3].p.v[0] = (pModel)->vertices[1].p.v[0] + (pW); \
        (pModel)->vertices[1].p.v[1] = (pModel)->vertices[2].p.v[1] = (pModel)->vertices[3].p.v[1] - (pH); \
    } while (0)
// GLOBAL: CARMA2_HW 0x0068be24
extern tU32 gAustere_time;
// GLOBAL: CARMA2_HW 0x0068be34
extern int gInitialisation_finished;
// GLOBAL: CARMA2_HW 0x00762130
int gInitial_powerup_slots[3];

// GLOBAL: CARMA2_HW 0x0074c6d0
undefined4 gDAT_0074c6d0;

extern br_actor* gPrat_actor;
extern br_actor* g2d_camera;
extern br_actor* gPowerupHUD_actor;
extern br_actor* gStatbarHUD1_actor;
extern br_actor* gHeadup2_actor;
extern br_actor* gHUDsquare_actor;
extern br_actor* gMapHUD_actor;
extern br_actor* gTimerRightHUD_actor;
extern br_actor* gOffense_actor;
extern br_actor* gTimerLeftHUD_actor;
extern br_actor* gPower_actor;
extern br_actor* gHUDcurve_actor;
extern br_actor* gStatbarRightHUD_actor;
extern br_actor* gHeadup_actor;
extern br_actor* gStatbarHUD5_actor;
extern br_actor* gDim_actor;
extern br_actor* gArmour_actor;
extern br_actor* gHUD_root_actor;
extern br_actor* gStatbarHUD3_actor;
extern br_actor* gTestFont_actor;

extern br_model* gPrat_model;
extern br_model* gMapHUD_model;
extern br_model* gStatbarRightHUD_model;
extern br_model* gTestFont_model;
extern br_model* gHeadup_model;
extern br_model* gHUDsquare_model;
extern br_model* gTimerRightHUD_model;
extern br_model* gOffence_model;
extern br_model* gTimerLeftHUD_model;
extern br_model* gPower_model;
extern br_model* gStatbarHUD5_model;
extern br_model* gStatbarHUD3_model;
extern br_model* gStatbarHUD1_model;
extern br_model* gPowerupHUD_model;
extern br_model* gHeadup2_model;
extern br_model* gDim_model;
extern br_model* gHUDcurve_model;
extern br_model* gArmour_model;

extern br_material* gPowerupHUD_material;
extern br_material* gTestFont_material;
extern br_material* gArmour_material;
extern br_material* gStatbarHUD1_material;
extern br_material* gStatbarHUD5_material;
extern br_material* gHeadup_material;
extern br_material* gStatbarHUD3_material;
extern br_material* gOffence_material;
extern br_material* gPower_material;
extern br_material* gStatbarRightHUD_material;
extern br_material* gPrat_material;
extern br_material* gHUDcurve_material;
extern br_material* gMapHUD_material;
extern br_material* gHeadup2_material;
extern br_material* gTimerRightHUD_material;
extern br_material* gDim_material;
extern br_material* gHUDsquare_material;
extern br_material* gTimerLeftHUD_material;

extern int gHeadup_dim_w;
extern int gHeadup_dim_h;
extern int gHeadup_dim_x;
extern int gHeadup_dim_y;

extern int gHeadup2_dim_w;
extern int gHeadup2_dim_h;
extern int gHeadup2_dim_x;
extern int gHeadup2_dim_y;

extern int gPowerupHUD_dim_w;
extern int gPowerupHUD_dim_h;
extern int gPowerupHUD_dim_x;
extern int gPowerupHUD_dim_y;

extern int gStatbarHUD1_dim_w;
extern int gStatbarHUD1_dim_h;
extern int gStatbarHUD1_dim_x;
extern int gStatbarHUD1_dim_y;

extern int gStatbarHUD3_dim_w;
extern int gStatbarHUD3_dim_h;
extern int gStatbarHUD3_dim_x;
extern int gStatbarHUD3_dim_y;

extern int gHUDsquare_dim_w;
extern int gHUDsquare_dim_h;
extern int gHUDsquare_dim_x;
extern int gHUDsquare_dim_y;

extern int gStatbarHUD5_dim_w;
extern int gStatbarHUD5_dim_h;
extern int gStatbarHUD5_dim_x;
extern int gStatbarHUD5_dim_y;

extern int gTimerRightHUD_dim_w;
extern int gTimerRightHUD_dim_h;
extern int gTimerRightHUD_dim_x;
extern int gTimerRightHUD_dim_y;

extern int gTimerLeftHUD_dim_w;
extern int gTimerLeftHUD_dim_h;
extern int gTimerLeftHUD_dim_x;
extern int gTimerLeftHUD_dim_y;

extern int gTimerRightHUD_dim_w;
extern int gTimerRightHUD_dim_h;
extern int gTimerRightHUD_dim_x;
extern int gTimerRightHUD_dim_y;

extern int gArmour_dim_w;
extern int gArmour_dim_h;
extern int gArmour_dim_x;
extern int gArmour_dim_y;

extern int gPower_dim_w;
extern int gPower_dim_h;
extern int gPower_dim_x;
extern int gPower_dim_y;

extern int gOffence_dim_w;
extern int gOffence_dim_h;
extern int gOffence_dim_x;
extern int gOffence_dim_y;

// GLOBAL: CARMA2_HW 0x0068be2c
int gBr_initialized;

// GLOBAL: CARMA2_HW 0x0068be34
int gInitialisation_finished;

// GLOBAL: CARMA2_HW 0x0068be24
tU32 gAustere_time;

// GLOBAL: CARMA2_HW 0x0074b760
int gCredits_per_rank[3];

// GLOBAL: CARMA2_HW 0x0074b76c
int gInitial_rank;

// GLOBAL: CARMA2_HW 0x00762110
int gStarting_money[3];

// GLOBAL: CARMA2_HW 0x00762160
int gNet_starting_money[8];

// GLOBAL: CARMA2_HW 0x0074d4c0
tSlot_info gInitial_APO[3];

// GLOBAL: CARMA2_HW 0x007622a0
tSlot_info gInitial_APO_potential[3];

// GLOBAL: CARMA2_HW 0x0074cfa0
tSlot_info gMax_APO[3];


// GLOBAL: CARMA2_HW 0x00762284
int gDemo;

// GLOBAL: CARMA2_HW 0x0074d354
float gCamera_angle;

void C2_HOOK_FASTCALL InitBRFonts(void) {

    gBig_font = LoadBRFont("BIGFONT.FNT");
    gFont_7 = LoadBRFont("FONT7.FNT");
    gHeadup_font = LoadBRFont("HEADUP.FNT");
}

#ifdef CARPOCALYPSE2_MATCHING
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern void C2_HOOK_FASTCALL AdjustRenderScreenSize(void);
extern void C2_HOOK_FASTCALL BRPM_convert(br_pixelmap* pMap, int pPixel_type);
extern void C2_HOOK_FASTCALL BuildColourTable(br_pixelmap* pPalette);
extern void C2_HOOK_FASTCALL ClearAllRuntimeVariables(void);
extern void C2_HOOK_FASTCALL ClearHeadups(void);
extern void C2_HOOK_FASTCALL ClearWobbles(void);
extern FILE* C2_HOOK_FASTCALL DRfopen(const char* pFilename, const char* pMode);
extern float Force_feedback_lower_limit;
extern char * C2_HOOK_FASTCALL GetALineAndDontArgue(FILE* pF, char* pS);
extern int C2_HOOK_FASTCALL GetDepthCueingOn(void);
extern int C2_HOOK_FASTCALL GetSkyTextureOn(void);
extern void C2_HOOK_FASTCALL HideSkids(void);
extern void C2_HOOK_FASTCALL InitFogificateMaterials(void);
extern void C2_HOOK_FASTCALL InitNetGameplayStuff(void);
extern void C2_HOOK_FASTCALL InitPedsForRace(void);
extern void C2_HOOK_FASTCALL InitPlayers(void);
extern void C2_HOOK_FASTCALL InitPratcam(void);
extern void C2_HOOK_FASTCALL InitRepairAnimations(void);
extern void C2_HOOK_FASTCALL InitSmashTargets(void);
extern void C2_HOOK_FASTCALL InitTargetLock(void);
extern void C2_HOOK_FASTCALL InstantDepthChange(tDepth_effect_type pType, br_pixelmap* pSky_texture, int pStart, int pEnd, int pRed, int pGreen, int pBlue, int pParam_8);
extern void C2_HOOK_FASTCALL LoadAIWorldForRace(tRace_info* pRace_info);
extern void C2_HOOK_FASTCALL LoadFont(int pFont_ID);
extern void C2_HOOK_FASTCALL LoadTrack(const char* pFile_name, tTrack_spec* pTrack_spec, tRace_info* pRace_info);
extern int C2_HOOK_FASTCALL NewTextHeadupSlot(int pSlot_index, int pFlash_rate, int pLifetime, int pFont_index, const char* pText);
extern int C2_HOOK_FASTCALL PFfclose(FILE* pFile);
extern int C2_HOOK_FASTCALL PHILInit(void);
extern void C2_HOOK_FASTCALL PathCat(char* pDestn_str, const char* pStr_1, const char* pStr_2);
extern void C2_HOOK_FASTCALL PossibleLock(int pValue);
extern void C2_HOOK_FASTCALL PossibleService(void);
extern int C2_HOOK_FASTCALL PossibleUnlock(int pValue);
extern void C2_HOOK_FASTCALL PrintMemoryDump(int pFlags, char* pTitle);
extern void C2_HOOK_FASTCALL ReinitSmashing(void);
extern void C2_HOOK_FASTCALL ResetCrushSystems(void);
extern void C2_HOOK_FASTCALL ResetExplosions(void);
extern void C2_HOOK_FASTCALL ResetOilSpills(void);
extern void C2_HOOK_FASTCALL ResetPedNearness(void);
extern void C2_HOOK_FASTCALL ResetPowerups(void);
extern void C2_HOOK_FASTCALL ResetRecoveryVouchers(void);
extern void C2_HOOK_FASTCALL ResetSparks(void);
extern void C2_HOOK_FASTCALL SaveShadeTables(void);
extern void C2_HOOK_FASTCALL SetCameraType(tActionReplayCameraMode pCamPos);
extern void C2_HOOK_FAKE_THISCALL SetCarSuspGiveAndHeight(tCar_spec* pCar, float pFront_give_factor, float pRear_give_factor, float pDamping_factor, float pExtra_front_height, float pExtra_rear_height);
extern void C2_HOOK_FASTCALL SetIntegerMapRenders(void);
extern void C2_HOOK_FASTCALL SetUpTestObjects(void);
extern void C2_HOOK_FASTCALL ToggleDepthCueingQuietly(void);
extern void C2_HOOK_FASTCALL ToggleSkyQuietly(void);
extern int C2_HOOK_FASTCALL TranslationMode(void);
extern tPath_name gApplication_path;
extern int gAuto_repair;
extern br_pixelmap* gBack_screen;
extern int gCar_kill_count_headup;
extern int gCheckpoint;
extern int gCheckpoint_count;
extern float gCop_speed_factor;
extern int gCountdown;
extern int gCredits_won_headup;
extern tRace_info gCurrent_race;
extern tSpecial_volume* gDAT_0079ec44;
extern float gDefault_gravity;
extern int gDisable_sound;
extern char gDouble_0058a068[];
extern tDR_font gFonts[28];
extern float gForce_feedback_upper_limit;
extern int gFree_repairs;
extern int gFreeze_timer;
extern float gGravity_multiplier;
extern int gINT_0074b780;
extern br_pixelmap* gIcons_pix;
extern int gInitialised_grid;
extern int gInstant_handbrake;
extern int gLap;
extern int gLaps_headup;
extern br_pixelmap* gLit_op_stat;
extern tU32 gMap_time;
extern int gMap_view;
extern const int gMini_map_glowing_line_animation_indices[5];
extern int gNet_cash_headup;
extern tNet_mode gNet_mode;
extern int gNet_ped_headup;
extern char gNext_crush_actor_id[];
extern int gNumber_of_races;
extern int gOn_drugs;
extern float gOpponent_speed_factor;
extern int gPed_676914;
extern char gPed_flags_0058f2e4[];
extern int gPed_kill_count_headup;
extern float gPinball_factor;
extern tProgram_state gProgram_state;
extern tU32 gRace_finished;
extern int gRace_head_ups[22];
extern int gShow_opponents;
extern int gShow_peds_on_map;
extern tDepth_effect_type gSwap_depth_effect_type;
extern br_pixelmap* gSwap_sky_texture;
extern br_pixelmap* gTexture_maps[1024];
extern int gTime_awarded_headup;
extern tU32 gTimer;
extern int gTimer_headup;
extern int gTotal_laps;
extern br_scalar gYon_multiplier;
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern br_actor* C2_HOOK_CDECL BrActorAllocate();
extern br_material* C2_HOOK_CDECL BrMaterialAdd();
extern br_material* C2_HOOK_CDECL BrMaterialAllocate();
extern void C2_HOOK_CDECL BrMatrix34Translate();
extern br_model* C2_HOOK_CDECL BrModelAdd();
extern br_model* C2_HOOK_CDECL BrModelAllocate();
extern br_model* C2_HOOK_CDECL BrModelLoad();
extern void C2_HOOK_CDECL BrModelUpdate();
extern void C2_NORETURN C2_HOOK_CDECL FatalError();
extern int C2_HOOK_FASTCALL HighResHeadupHeight(int pHeight);
extern int C2_HOOK_FASTCALL HighResHeadupWidth(int pWidth);
#endif
#ifdef CARPOCALYPSE2_MATCHING
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern tFrontend_spec gFrontend_QUIT;
extern br_pixelmap* gScreen;
extern int gStatbarRightHUD_dim_h;
extern int gStatbarRightHUD_dim_w;
extern int gStatbarRightHUD_dim_x;
extern int gStatbarRightHUD_dim_y;
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern char gData_00656f34[];
extern char gData_006570dc[];
extern char gData_006570f4[];
extern char gData_0074d098[];
extern char gData_0076213c[];
extern char gFloat_0058a21c[];
extern char gFloat_00656ecc[];
extern char gFloat_00656f10[];
extern char gFloat_00656f58[];
extern char gFloat_00656f7c[];
extern char gFloat_00656f98[];
extern char gFloat_00656fb0[];
extern char gFloat_00656fc8[];
extern char gFloat_00656fe0[];
extern char gFloat_00656ff8[];
extern char gFloat_0065700c[];
extern char gFloat_00657024[];
extern char gFloat_00657038[];
extern char gFloat_0065704c[];
extern char gFloat_00657060[];
extern char gFloat_00657078[];
extern char gFloat_0065708c[];
extern char gFloat_006570b0[];
extern char gFloat_006570c8[];
extern char gFloat_00657108[];
extern char gFloat_0065712c[];
extern char gFloat_00657198[];
extern char gFloat_006571b4[];
extern char gFloat_006571d4[];
extern char gString_00656ee0[];
extern char gString_00656ef0[];
extern char gString_00656f00[];
extern char gString_00656f24[];
extern char gString_00656f48[];
extern char gString_00656f6c[];
extern char gString_006570a0[];
extern char gString_0065711c[];
extern char gString_00657140[];
extern char gString_00657148[];
extern char gString_00657158[];
extern char gString_00657164[];
extern char gString_00657174[];
extern char gString_00657190[];
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern char gMatchData_00656f34[];
extern char gMatchData_006570dc[];
extern char gMatchData_006570f4[];
extern char gMatchData_0074d098[];
extern char gMatchData_0076213c[];
extern char gMatchFloat_0058a21c[];
extern char gMatchFloat_00656ecc[];
extern char gMatchFloat_00656f10[];
extern char gMatchFloat_00656f58[];
extern char gMatchFloat_00656f7c[];
extern char gMatchFloat_00656f98[];
extern char gMatchFloat_00656fb0[];
extern char gMatchFloat_00656fc8[];
extern char gMatchFloat_00656fe0[];
extern char gMatchFloat_00656ff8[];
extern char gMatchFloat_0065700c[];
extern char gMatchFloat_00657024[];
extern char gMatchFloat_00657038[];
extern char gMatchFloat_0065704c[];
extern char gMatchFloat_00657060[];
extern char gMatchFloat_00657078[];
extern char gMatchFloat_0065708c[];
extern char gMatchFloat_006570b0[];
extern char gMatchFloat_006570c8[];
extern char gMatchFloat_00657108[];
extern char gMatchFloat_0065712c[];
extern char gMatchFloat_00657198[];
extern char gMatchFloat_006571b4[];
extern char gMatchFloat_006571d4[];
extern char gMatchString_00656ee0[];
extern char gMatchString_00656ef0[];
extern char gMatchString_00656f00[];
extern char gMatchString_00656f24[];
extern char gMatchString_00656f48[];
extern char gMatchString_00656f6c[];
extern char gMatchString_006570a0[];
extern char gMatchString_0065711c[];
extern char gMatchString_00657140[];
extern char gMatchString_00657148[];
extern char gMatchString_00657158[];
extern char gMatchString_00657164[];
extern char gMatchString_00657174[];
extern char gMatchString_00657190[];
#endif
// FUNCTION: CARMA2_HW 0x0044c130
void C2_HOOK_FASTCALL DisposeGameIfNecessary(void) {
    int i;

    dr_dprintf("DisposeGameIfNecessary() - START");
    if (gNet_mode != eNet_mode_none) {
        NetLeaveGame(gCurrent_net_game);
    }
    dr_dprintf("DisposeGameIfNecessary() - Point 1");
    if (gGame_initialized) {
        gGame_initialized = 0;
        dr_dprintf("DisposeGameIfNecessary() - Point 2");
        if (gNet_mode_of_last_game != eNet_mode_none) {
            for (i = 0; i < gNumber_of_net_players; i++) {
                DisposeCar(gNet_players[i].car, gNet_players[i].car_index);
            }
            dr_dprintf("DisposeGameIfNecessary() - Point 3");
            PossibleService();
            LoadRaces(gRace_list, &gNumber_of_races, -1);
            DisposeStorageSpace(&gNet_cars_storage_space);
            gNo_current_game = 1;
            dr_dprintf("DisposeGameIfNecessary() - Point 4");
        }
        dr_dprintf("DisposeGameIfNecessary() - Point 5");
    }
    ShutdownNetIfRequired();
    dr_dprintf("DisposeGameIfNecessary() - END");
}

// FUNCTION: CARMA2_HW 0x0047dc30
void C2_HOOK_FASTCALL ReinitialiseRenderStuff(void) {
    int index;
    int x_diff;
    int y_diff;
    int width;
    int height;

    if (gProgram_state.cockpit_on) {
        index = gProgram_state.cockpit_image_index;
        gProgram_state.current_render_left = gProgram_state.current_car.render_left[index];
        gProgram_state.current_render_top = gProgram_state.current_car.render_top[index];
        gProgram_state.current_render_right = gProgram_state.current_car.render_right[index];
        gProgram_state.current_render_bottom = gProgram_state.current_car.render_bottom[index];
    } else {
        width = gGraf_specs[gGraf_spec_index].total_width;
        x_diff = width / 18 & ~0x3;
        height = gGraf_specs[gGraf_spec_index].total_height;
        y_diff = height / 18 & ~0x1;
        if (gNo_render_indent) {
            gProgram_state.current_render_left = 0;
            gProgram_state.current_render_top = 0;
            gProgram_state.current_render_right = width;
            gProgram_state.current_render_bottom = height;
        } else {
            gProgram_state.current_render_left = gRender_indent * x_diff;
            gProgram_state.current_render_right = width - gRender_indent * x_diff;
            gProgram_state.current_render_top = gRender_indent * y_diff;
            gProgram_state.current_render_bottom = height - gRender_indent * y_diff;
        }
    }
}

// FUNCTION: CARMA2_HW 0x0047d8d0
void C2_HOOK_FASTCALL ReinitialiseForwardCamera(void) {
    br_camera* camera_ptr;
    float the_angle;
    float d;
    float w;
    float height;

    camera_ptr = gCamera->type_data;
    if (gProgram_state.cockpit_on) {
        the_angle = gCamera_angle / 2.0f;
        d = (float)(atan(tandeg(the_angle) * gRender_screen->height
            / (gProgram_state.current_car.render_bottom[0] - gProgram_state.current_car.render_top[0]))
            * (2.0 * 180.0 / PI));
        camera_ptr->field_of_view = BrDegreeToAngle(d);
        BrMatrix34Identity(&gCamera->t.t.mat);
        BrVector3Set(&gCamera->t.t.translate.t,
            gProgram_state.current_car.driver_x_offset,
            gProgram_state.current_car.driver_y_offset,
            gProgram_state.current_car.driver_z_offset);
        w = (float)(gRender_screen->base_y + gRender_screen->height / 2 - (gProgram_state.current_car.render_bottom[0] + gProgram_state.current_car.render_top[0]) / 2);
        height = (float)gRender_screen->height;
        gCamera->t.t.mat.m[2][1] = tandeg(d / 2.0f) * w * 2.0f / height;
        d = (float)gWidth;
        height = (float)gHeight;
        camera_ptr->aspect = d / height;
        camera_ptr->yon_z = gCamera_yon * gYon_multiplier;
        switch (gProgram_state.which_view) {
        case eView_left:
            DRMatrix34PostRotateY(&gCamera->t.t.mat, BrDegreeToAngle(gProgram_state.current_car.head_left_angle));
            break;
        case eView_right:
            DRMatrix34PostRotateY(&gCamera->t.t.mat, BrDegreeToAngle(gProgram_state.current_car.head_right_angle));
            break;
        default:
            break;
        }
        BrVector3Set(&gCamera->t.t.translate.t,
            gProgram_state.current_car.driver_x_offset,
            gProgram_state.current_car.driver_y_offset,
            gProgram_state.current_car.driver_z_offset);
        SetSightDistance(camera_ptr->yon_z);
        MungeForwardSky();
    }
    AssertYons();
}

// FUNCTION: CARMA2_HW 0x0047dab0
void C2_HOOK_FASTCALL AllocateRearviewPixelmap(void) {
    if (gRearview_screen != NULL) {
        BrPixelmapFree(gRearview_screen);
        gRearview_screen = NULL;
    }
    if (gProgram_state.mirror_on) {
        gRearview_screen = BrPixelmapAllocateSub(
                gBack_screen,
                gProgram_state.current_car.mirror_left,
                gProgram_state.current_car.mirror_top,
                gProgram_state.current_car.mirror_right - gProgram_state.current_car.mirror_left,
                gProgram_state.current_car.mirror_bottom - gProgram_state.current_car.mirror_top);
        gRearview_depth_buffer = gDepth_buffer;
        gRearview_screen->origin_x = gRearview_screen->width / 2;
        gRearview_screen->origin_y = gRearview_screen->height / 2;
    }
}

// FUNCTION: CARMA2_HW 0x0047db30
void C2_HOOK_FASTCALL ReinitialiseRearviewCamera(void) {
    br_camera* camera_ptr;

    camera_ptr = gRearview_camera->type_data;
    camera_ptr->field_of_view = BrDegreeToAngle(gProgram_state.current_car.rearview_camera_angle);
    camera_ptr->aspect = (float)((double)(gProgram_state.current_car.mirror_right - gProgram_state.current_car.mirror_left) / (double)(gProgram_state.current_car.mirror_bottom - gProgram_state.current_car.mirror_top));
    BrVector3Set(&gRearview_camera->t.t.translate.t,
        gProgram_state.current_car.mirror_x_offset,
        gProgram_state.current_car.mirror_y_offset,
        gProgram_state.current_car.mirror_z_offset);
    AllocateRearviewPixelmap();
    MungeRearviewSky();
}

static void C2_HOOK_FASTCALL InitRaceHeadups(void) {
    int i;

    C2_HOOK_BUG_ON(CARPOCALYPSE2_ASIZE(gRace_head_ups) != 22);

    for (i = 0; i < CARPOCALYPSE2_ASIZE(gRace_head_ups); i++) {
        gRace_head_ups[i] = NewTextHeadupSlot(16 + i, 0, 0, -1, "");
    }
    if (gNet_mode == eNet_mode_none) {
        gCredits_won_headup = NewTextHeadupSlot(1, 0, 0, -6, "");
        gPed_kill_count_headup = NewTextHeadupSlot(2, 0, 0, -6, "");
        gCar_kill_count_headup = NewTextHeadupSlot(12, 0, 0, -6, "");
        gTimer_headup = NewTextHeadupSlot(7, 0, 0, -5, "");
        gTime_awarded_headup = NewTextHeadupSlot(11, 0, 0, -2, "");
        gLaps_headup = NewTextHeadupSlot(8, 0, 0, -6, "");

        C2_HOOK_BUG_ON(CARPOCALYPSE2_ASIZE(gInitial_powerup_slots) != 3);
        for (i = 0; i < CARPOCALYPSE2_ASIZE(gInitial_powerup_slots); i++) {
            int current, max;

            if (gNet_mode == eNet_mode_none) {
                max = gMax_APO[i].initial[gProgram_state.skill_level];
                current = gInitial_APO_potential[i].initial[gProgram_state.skill_level];
            } else {
                max = gMax_APO[i].initial_network[gCurrent_net_game->type];
                current = gInitial_APO_potential[i].initial_network[gCurrent_net_game->type];
            }
            gInitial_powerup_slots[i] = current + 1 + (max - current - 1) * gCurrent_race.index / (gNumber_of_races - 1);
        }
    } else {
        gNet_cash_headup = NewTextHeadupSlot(13, 0, 0, -6, "");
        gNet_ped_headup = NewTextHeadupSlot(14, 0, 0, -6, "");

        C2_HOOK_BUG_ON(CARPOCALYPSE2_ASIZE(gInitial_powerup_slots) != 3);
        for (i = 0; i < CARPOCALYPSE2_ASIZE(gInitial_powerup_slots); i++) {
            if (gNet_mode == eNet_mode_none) {
                gInitial_powerup_slots[i] = gMax_APO[i].initial[gProgram_state.skill_level];
            } else {
                gInitial_powerup_slots[i] = gMax_APO[i].initial_network[gCurrent_net_game->type];
            }
        }
    }
}

// FUNCTION: CARMA2_HW 0x0047d880
void C2_HOOK_FASTCALL Modify2DCopyPixelmaps(void) {
    int i;
    int pixel_type;

    pixel_type = gBack_screen->type;
    for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(gFonts); i++) {
        BRPM_convert(gFonts[i].images, pixel_type);
    }
    BRPM_convert(gIcons_pix, pixel_type);
    BRPM_convert(gLit_op_stat, pixel_type);
}

// FUNCTION: CARMA2_HW 0x00481830
void C2_NAKED C2_HOOK_FASTCALL InitRace(void) {
#ifndef CARPOCALYPSE2_MATCHING

    gMap_view = 1;
    InitFogificateMaterials();
    InitSmashTargets();
    ClearAllRuntimeVariables();
    PHILInit();
    SetUpTestObjects();
    InitTargetLock();
    ReinitSmashing();
    InitRepairAnimations();
    ResetExplosions();
    ClearWobbles();
    ClearHeadups();
    ResetOilSpills();
    HideSkids();
    ResetPedNearness();
    PossibleService();
    InitPedsForRace();
    BuildColourTable(gRender_palette);
    PossibleService();

    gDAT_0074c6d0 = 0;
    gINT_0074b780 = 0;
    gDAT_0079ec44 = NULL;
    if (!TranslationMode()) {
        LoadFont(1);
        LoadFont(2);
    }
    LoadFont(3);
    LoadFont(4);
    LoadFont(5);
    PossibleService();
    LoadFont(6);
    LoadFont(7);
    LoadFont(8);
    LoadFont(23);
    PossibleService();
    ResetRecoveryVouchers();
    gMap_time = 0;
    gProgram_state.cockpit_image_index = 0;
    PossibleService();
    gProgram_state.which_view = eView_forward;
    gProgram_state.new_view = eView_undefined;
    gProgram_state.pratcam_move_start = 0;
    gAction_replay_mode = 0;
    InitPratcam();
    gProgram_state.peds_killed = 0;
    gProgram_state.revs = 2000;
    gProgram_state.current_car.speed = 0.0f;
    gProgram_state.current_car.steering_angle = 0.0f;
    gProgram_state.current_car.lf_sus_position = 0.0f;
    gProgram_state.current_car.rf_sus_position = 0.0f;
    gProgram_state.current_car.lr_sus_position = 0.0f;
    gProgram_state.current_car.rr_sus_position = 0.0f;
    PossibleService();
    gAuto_repair = 0;
    SetIntegerMapRenders();
    AdjustRenderScreenSize();
    PrintMemoryDump(0, "DIRECTLY BEFORE LOADING IN TRACK");
#ifdef __DREAMCAST__
    DrawLoadingBar(10);
#endif
    LoadInTrack();
#ifdef __DREAMCAST__
    DrawLoadingBar(85);
#endif
    if (gYon_multiplier != 1.0f) {
        AdjustRenderScreenSize();
    }
    PrintMemoryDump(0, "DIRECTLY AFTER LOADING IN TRACK");
    ResetCrushSystems();
    LoadAIWorldForRace(&gCurrent_race);
#ifdef __DREAMCAST__
    DrawLoadingBar(90);
#endif

    InitRaceHeadups();

    InstantDepthChange(
        gProgram_state.default_depth_effect.type,
        gProgram_state.default_depth_effect.sky_texture,
        gProgram_state.default_depth_effect.start,
        gProgram_state.default_depth_effect.end,
        gProgram_state.default_depth_effect.colour.red,
        gProgram_state.default_depth_effect.colour.green,
        gProgram_state.default_depth_effect.colour.blue,
        1);
    gSwap_sky_texture = NULL;
    if (!GetSkyTextureOn()) {
        ToggleSkyQuietly();
    }
    gSwap_depth_effect_type = eDepth_effect_none;
    if (!GetDepthCueingOn()) {
        ToggleDepthCueingQuietly();
    }
    PrintMemoryDump(0, "AFTER LOADING IN AI STUFF");
    SaveShadeTables();
    gCountdown = 7;
    gLap = 1;
    gTimer = 1000 * gCurrent_race.initial_timer[gProgram_state.skill_level];
    gTotal_laps = gCurrent_race.total_laps;

    if (gNet_mode != eNet_mode_none && gCurrent_net_game->type == eNet_game_type_5) {
        gTotal_laps = gCurrent_net_game->options.starting_target;
    }
    gCheckpoint = 1;
    gCheckpoint_count = gCurrent_race.check_point_count;
    gFreeze_timer = 0;
    gFree_repairs = 0;
    if (gNet_mode == eNet_mode_none) {
        gShow_opponents = 1;
    } else {
        gShow_opponents = gCurrent_net_game->options.show_players_on_map;
    }
    gOn_drugs = 0;
    gRace_finished = 0;
    gOpponent_speed_factor = 1.f;
    gCop_speed_factor = 1.f;
    gGravity_multiplier = gDefault_gravity;
    gPinball_factor = 0.f;
    gInstant_handbrake = 0;
    gShow_peds_on_map = 0;

    PossibleService();
    SetCarSuspGiveAndHeight(&gProgram_state.current_car, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    ResetPowerups();
    PossibleService();
    ResetSparks();
    PossibleService();
    PossibleService();
    InitPlayers();
    if (gNet_mode != eNet_mode_none) {
        gProgram_state.credits = gCurrent_net_game->options.starting_credits;
        InitNetGameplayStuff();
    }
    gInitialised_grid = 0;
    SetCameraType(gAction_replay_camera_mode);
    Modify2DCopyPixelmaps();

    SetupFFBValues();
    PossibleLock(1);
    PossibleUnlock(1);
#else
    __asm {
            sub esp, 0x200
            mov dword ptr [gMap_view], 1
            push ebx
            push ebp
            push esi
            push edi
            call InitFogificateMaterials
            call InitSmashTargets
            call ClearAllRuntimeVariables
            call PHILInit
            call SetUpTestObjects
            call InitTargetLock
            call ReinitSmashing
            call InitRepairAnimations
            call ResetExplosions
            call ClearWobbles
            call ClearHeadups
            call ResetOilSpills
            call HideSkids
            call ResetPedNearness
            call PossibleService
            call InitPedsForRace
            mov ecx, dword ptr [gRender_palette]
            call BuildColourTable
            call PossibleService
            xor ebx, ebx
            mov dword ptr [gDAT_0074c6d0], ebx
            mov dword ptr [gINT_0074b780], ebx
            mov dword ptr [gDAT_0079ec44], ebx
            call TranslationMode
            test eax, eax
            jne L004818d5
            mov ecx, 1
            call LoadFont
            mov ecx, 2
            call LoadFont
    L004818d5:
            mov ecx, 3
            call LoadFont
            mov ecx, 4
            call LoadFont
            mov ecx, 5
            call LoadFont
            call PossibleService
            mov ecx, 6
            call LoadFont
            mov ecx, 7
            call LoadFont
            mov ecx, 8
            call LoadFont
            mov ecx, 0x17
            call LoadFont
            call PossibleService
            call ResetRecoveryVouchers
            mov dword ptr [gMap_time], ebx
            mov dword ptr [gProgram_state+0x50], ebx
            call PossibleService
            mov dword ptr [gProgram_state+0x90], 2
            mov dword ptr [gProgram_state+0x94], ebx
            mov dword ptr [gProgram_state+0x8], ebx
            mov dword ptr [gPed_676914], ebx
            call InitPratcam
            mov dword ptr [gProgram_state+0xc], ebx
            mov dword ptr [gProgram_state+0x6c], 0x7d0
            mov dword ptr [gProgram_state+0x128], 0
            mov dword ptr [gProgram_state+0x54c], 0
            mov dword ptr [gProgram_state+0x554], 0
            mov dword ptr [gProgram_state+0x558], 0
            mov dword ptr [gProgram_state+0x55c], 0
            mov dword ptr [gProgram_state+0x560], 0
            call PossibleService
            mov dword ptr [gAuto_repair], ebx
            call SetIntegerMapRenders
            call AdjustRenderScreenSize
            mov edx, offset gMatchFloat_006571d4
            xor ecx, ecx
            call PrintMemoryDump
            mov edx, offset gProgram_state+0x1ba0
            mov ecx, offset gProgram_state+0x1a1e
            push offset gCurrent_race
            call LoadTrack
            fld dword ptr [gYon_multiplier]
            fcomp dword ptr [gMatchFloat_0058a21c]
            fnstsw ax
            test ah, 0x40
            jne L004819f5
            call AdjustRenderScreenSize
    L004819f5:
            mov edx, offset gMatchFloat_006571b4
            xor ecx, ecx
            call PrintMemoryDump
            call ResetCrushSystems
            mov ecx, offset gCurrent_race
            call LoadAIWorldForRace
            xor edi, edi
            mov esi, offset gRace_head_ups
    L00481a17:
            push 0x676920
            push -1
            push ebx
            xor edx, edx
            lea ecx, [edi + 0x10]
            call NewTextHeadupSlot
            mov dword ptr [esi], eax
            add esi, 4
            inc edi
            cmp esi, offset gMatchData_0074d098
            jl L00481a17
            mov eax, dword ptr [gNet_mode]
            push 0x676920
            cmp eax, ebx
            push -6
            push ebx
            je L00481abd
            xor edx, edx
            mov ecx, 0xd
            call NewTextHeadupSlot
            xor edx, edx
            mov ecx, 0xe
            push 0x676920
            push -6
            push ebx
            mov dword ptr [gNet_cash_headup], eax
            call NewTextHeadupSlot
            mov ecx, dword ptr [gProgram_state+0x20]
            mov ebp, dword ptr [gNet_mode]
            mov edi, dword ptr [gCurrent_net_game]
            mov dword ptr [gNet_ped_headup], eax
            xor edx, edx
            mov eax, offset gInitial_powerup_slots
            lea esi, [ecx*4 + gMax_APO]
    L00481a92:
            cmp ebp, ebx
            je L00481aa4
            mov ecx, dword ptr [edi + 0x74]
            add ecx, edx
            mov ecx, dword ptr [ecx*4 + gMax_APO+0xc]
            jmp L00481aa6
    L00481aa4:
            mov ecx, dword ptr [esi]
    L00481aa6:
            mov dword ptr [eax], ecx
            add eax, 4
            add edx, 0xb
            add esi, 0x2c
            cmp eax, offset gMatchData_0076213c
            jl L00481a92
            jmp L00481bf5
    L00481abd:
            xor edx, edx
            mov ecx, 1
            call NewTextHeadupSlot
            xor edx, edx
            mov ecx, 2
            push 0x676920
            push -6
            push ebx
            mov dword ptr [gCredits_won_headup], eax
            call NewTextHeadupSlot
            xor edx, edx
            mov ecx, 0xc
            push 0x676920
            push -6
            push ebx
            mov dword ptr [gPed_kill_count_headup], eax
            call NewTextHeadupSlot
            xor edx, edx
            mov ecx, 7
            push 0x676920
            push -5
            push ebx
            mov dword ptr [gCar_kill_count_headup], eax
            call NewTextHeadupSlot
            xor edx, edx
            mov ecx, 0xb
            push 0x676920
            push -2
            push ebx
            mov dword ptr [gTimer_headup], eax
            call NewTextHeadupSlot
            xor edx, edx
            mov ecx, 8
            push 0x676920
            push -6
            push ebx
            mov dword ptr [gTime_awarded_headup], eax
            call NewTextHeadupSlot
            mov edx, dword ptr [gNumber_of_races]
            mov edi, dword ptr [gCurrent_net_game]
            mov dword ptr [gLaps_headup], eax
            mov eax, dword ptr [gProgram_state+0x20]
            lea ebp, [edx - 1]
            mov edx, dword ptr [gNet_mode]
            xor esi, esi
            mov ecx, offset gInitial_powerup_slots
            lea ebx, [eax*4]
            jmp L00481b81
    L00481b75:
            mov edi, dword ptr [gCurrent_net_game]
            mov edx, dword ptr [gNet_mode]
    L00481b81:
            test edx, edx
            je L00481b93
            mov eax, dword ptr [edi + 0x74]
            add eax, esi
            mov eax, dword ptr [eax*4 + gMax_APO+0xc]
            jmp L00481b99
    L00481b93:
            mov eax, dword ptr [ebx + gMax_APO]
    L00481b99:
            test edx, edx
            je L00481bab
            mov edx, dword ptr [edi + 0x74]
            add edx, esi
            mov edx, dword ptr [edx*4 + gInitial_APO_potential+0xc]
            jmp L00481bb1
    L00481bab:
            mov edx, dword ptr [ebx + gInitial_APO_potential]
    L00481bb1:
            cmp dword ptr [gNet_mode], 0
            je L00481bc8
            mov edi, dword ptr [edi + 0x74]
            add edi, esi
            mov edi, dword ptr [edi*4 + gInitial_APO_potential+0xc]
            jmp L00481bce
    L00481bc8:
            mov edi, dword ptr [ebx + gInitial_APO_potential]
    L00481bce:
            sub eax, edx
            add ecx, 4
            dec eax
            add esi, 0xb
            imul eax, dword ptr [gCurrent_race]
            cdq
            idiv ebp
            add ebx, 0x2c
            cmp ecx, offset gMatchData_0076213c
            lea eax, [eax + edi + 1]
            mov dword ptr [ecx - 4], eax
            jl L00481b75
            xor ebx, ebx
    L00481bf5:
            mov ecx, dword ptr [gProgram_state+0x1bd8]
            mov edx, dword ptr [gProgram_state+0x1bd4]
            mov eax, dword ptr [gProgram_state+0x1bd0]
            mov ebp, 1
            push ebp
            push ecx
            mov ecx, dword ptr [gProgram_state+0x1bcc]
            push edx
            mov edx, dword ptr [gProgram_state+0x1bc8]
            push eax
            push ecx
            mov ecx, dword ptr [gProgram_state+0x1bc4]
            push edx
            mov edx, dword ptr [gProgram_state+0x1bdc]
            call InstantDepthChange
            mov dword ptr [gSwap_sky_texture], ebx
            call GetSkyTextureOn
            test eax, eax
            jne L00481c42
            call ToggleSkyQuietly
    L00481c42:
            mov dword ptr [gSwap_depth_effect_type], 0xffffffff
            call GetDepthCueingOn
            test eax, eax
            jne L00481c5a
            call ToggleDepthCueingQuietly
    L00481c5a:
            mov edx, offset gMatchFloat_00657198
            xor ecx, ecx
            call PrintMemoryDump
            call SaveShadeTables
            mov eax, dword ptr [gProgram_state+0x20]
            mov dword ptr [gCountdown], 7
            mov dword ptr [gLap], ebp
            mov eax, dword ptr [eax*4 + gCurrent_race+0xc]
            lea eax, [eax + eax*4]
            lea eax, [eax + eax*4]
            lea ecx, [eax + eax*4]
            mov eax, dword ptr [gNet_mode]
            shl ecx, 3
            mov dword ptr [gTimer], ecx
            mov ecx, dword ptr [gCurrent_net_game]
            cmp eax, ebx
            je L00481cb3
            cmp dword ptr [ecx + 0x74], 5
            jne L00481cb3
            mov edx, dword ptr [ecx + 0x60]
            jmp L00481cb9
    L00481cb3:
            mov edx, dword ptr [gCurrent_race+0x4]
    L00481cb9:
            mov dword ptr [gTotal_laps], edx
            mov edx, dword ptr [gCurrent_race+0x8]
            cmp eax, ebx
            mov dword ptr [gCheckpoint], ebp
            mov dword ptr [gCheckpoint_count], edx
            mov dword ptr [gFreeze_timer], ebx
            mov dword ptr [gFree_repairs], ebx
            je L00481ceb
            mov eax, dword ptr [ecx + 0x44]
            mov dword ptr [gShow_opponents], eax
            jmp L00481cf1
    L00481ceb:
            mov dword ptr [gShow_opponents], ebp
    L00481cf1:
            mov ecx, dword ptr [gDefault_gravity]
            mov dword ptr [gOn_drugs], ebx
            mov dword ptr [gRace_finished], ebx
            mov dword ptr [gOpponent_speed_factor], 0x3f800000
            mov dword ptr [gCop_speed_factor], 0x3f800000
            mov dword ptr [gGravity_multiplier], ecx
            mov dword ptr [gPinball_factor], 0
            mov dword ptr [gInstant_handbrake], ebx
            mov dword ptr [gShow_peds_on_map], ebx
            call PossibleService
            mov ecx, offset gProgram_state+0xac
            push ebx
            push ebx
            push 0x3f800000
            push 0x3f800000
            push 0x3f800000
            call SetCarSuspGiveAndHeight
            call ResetPowerups
            call PossibleService
            call ResetSparks
            call PossibleService
            call PossibleService
            call InitPlayers
            cmp dword ptr [gNet_mode], ebx
            je L00481d8c
            mov edx, dword ptr [gCurrent_net_game]
            mov eax, dword ptr [edx + 0x58]
            mov dword ptr [gProgram_state], eax
            call InitNetGameplayStuff
    L00481d8c:
            mov ecx, dword ptr [gAction_replay_camera_mode]
            mov dword ptr [gInitialised_grid], ebx
            call SetCameraType
            mov edx, dword ptr [gBack_screen]
            xor ecx, ecx
            mov esi, offset gFonts
            mov cl, byte ptr [edx + 0x2c]
            mov edi, ecx
    L00481daf:
            mov ecx, dword ptr [esi]
            mov edx, edi
            call BRPM_convert
            add esi, 0x3a0
            cmp esi, offset gTexture_maps
            jl L00481daf
            mov ecx, dword ptr [gIcons_pix]
            mov edx, edi
            call BRPM_convert
            mov ecx, dword ptr [gLit_op_stat]
            mov edx, edi
            call BRPM_convert
            mov edx, offset gApplication_path
            lea ecx, [esp + 0x110]
            push offset gMatchString_00657190
            call PathCat
            mov edx, 0x58f9e0
            lea ecx, [esp + 0x110]
            call DRfopen
            mov esi, eax
            lea edx, [esp + 0x10]
            mov ecx, esi
            call GetALineAndDontArgue
            lea eax, [esp + 0x10]
            push 0x58f41c
            push eax
            call strtok
            add esp, 8
            push offset gForce_feedback_upper_limit
            push 0x65718c
            push eax
            call sscanf
            add esp, 0xc
            lea edx, [esp + 0x10]
            mov ecx, esi
            call GetALineAndDontArgue
            lea ecx, [esp + 0x10]
            push 0x58f41c
            push ecx
            call strtok
            add esp, 8
            push offset Force_feedback_lower_limit
            push 0x65718c
            push eax
            call sscanf
            add esp, 0xc
            mov ecx, esi
            call PFfclose
            mov ecx, ebp
            call PossibleLock
            mov ecx, ebp
            call PossibleUnlock
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x200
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

void C2_HOOK_FASTCALL LoadInTrack(void) {

    LoadTrack(
        gProgram_state.track_file_name,
        &gProgram_state.track_spec,
        &gCurrent_race);
}

// FUNCTION: CARMA2_HW 0x0044c220
void C2_HOOK_FASTCALL DisposeTrack(void) {
    FreeTrack(&gProgram_state.track_spec);
}
// Modify2DCopyPixelmaps

// SetupFFBValues

// AllocateActors (see 02b-init.c)

// AllocateCamera (see 02b-init.c)

// ReinitialiseForwardCamera

// AllocateRearviewPixelmap

// ReinitialiseRearviewCamera

// ReinitialiseRenderStuff

void C2_HOOK_FASTCALL InstallFindFailedHooks(void) {

}

// AllocateStandardLamp

#define InitializeBRenderEnvironment() \
    do { \
        gBr_initialized = 1; \
        SetBRenderScreenAndBuffers(0, 0, 0, 0); \
        gUniverse_actor = BrActorAllocate(BR_ACTOR_NONE, NULL); \
        if (gUniverse_actor == NULL) { \
            FatalError(kFatalError_CouldNotAllocateRootActor); \
        } \
        gUniverse_actor->identifier = BrResStrDup(gUniverse_actor, "Root"); \
        BrEnvironmentSet(gUniverse_actor); \
        gNon_track_actor = BrActorAllocate(BR_ACTOR_NONE, NULL); \
        if (gNon_track_actor == NULL) { \
            FatalError(kFatalError_CouldNotAllocateRootActor); \
        } \
        BrActorAdd(gUniverse_actor, gNon_track_actor); \
        gDont_render_actor = BrActorAllocate(BR_ACTOR_NONE, NULL); \
        if (gDont_render_actor == NULL) { \
            FatalError(kFatalError_CouldNotAllocateRootActor); \
        } \
        gDont_render_actor->render_style = BR_RSTYLE_NONE; \
        BrActorAdd(gUniverse_actor, gDont_render_actor); \
        AllocateActors(); \
        AllocateCamera(); \
    } while (0)

// InitBRFonts

// Init2DStuffForPolyFonts

// FUNCTION: CARMA2_HW 0x0047e610
void C2_HOOK_FASTCALL InitLineStuff(void) {

#ifdef __DREAMCAST__
    /* the PVR draws no lines: a line is a thin triangle (third vertex set by DrawLine3D) */
    gLine_model = BrModelAllocate("gLine_model", 3, 1);
#else
    gLine_model = BrModelAllocate("gLine_model", 2, 1);
#endif
    gLine_material = BrMaterialAllocate("gLine_material");
    gLine_actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);
    if (gLine_model == NULL || gLine_material == NULL || gLine_actor == NULL) {
        FatalError(kFatalError_OOM_S);
    }
    gLine_actor->identifier = "gLine_actor";
    gLine_actor->model = gLine_model;
    gLine_actor->material = gLine_material;
#ifdef __DREAMCAST__
    gLine_actor->render_style = BR_RSTYLE_FACES;
#else
    gLine_actor->render_style = BR_RSTYLE_EDGES;
#endif
    gLine_model->flags = BR_MODF_KEEP_ORIGINAL | BR_MODF_QUICK_UPDATE;
    gLine_model->faces->vertices[0] = 0;
#ifdef __DREAMCAST__
    gLine_model->faces->vertices[1] = 2;
#else
    gLine_model->faces->vertices[1] = 0;
#endif
    gLine_model->faces->vertices[2] = 1;
    gLine_material->flags = BR_MATF_LIGHT | BR_MATF_PRELIT | BR_MATF_SMOOTH | BR_MATF_TWO_SIDED;
    gLine_model->faces->flags = 5;
    BrModelAdd(gLine_model);
    BrMaterialAdd(gLine_material);
    BrActorAdd(gDont_render_actor, gLine_actor);
}
// FUNCTION: CARMA2_HW 0x0047e720
void C2_NAKED C2_HOOK_FASTCALL Init2DStuff(void) {
#ifndef CARPOCALYPSE2_MATCHING
    // GLOBAL: CARMA2_HW 0x006569c8
    static br_token_value fadealpha_opacity0x80[3] = {
        { BRT_BLEND_B , {1}},
        { BRT_OPACITY_X, {0x800000} },
        { 0 },
    };
    // GLOBAL: CARMA2_HW 0x006569e0
    static br_token_value fadealpha_opacity0x70[3] = {
        { BRT_BLEND_B , {1}},
        { BRT_OPACITY_X, {0x700000} },
        { 0 },
    };
    tPath_name the_path;
    br_camera* camera_data;
    float w, h, w_fixed, h_fixed;

    gHUD_root_actor = BrActorAllocate(BR_ACTOR_NONE, NULL);
    BrMatrix34Translate(&gHUD_root_actor->t.t.mat, 0.0f, 0.0f, 2.f);
    g2d_camera = BrActorAllocate(BR_ACTOR_CAMERA, NULL);
    gDim_model = BrModelAllocate("gDim_model", 4, 2);
    gDim_material = BrMaterialAllocate("gDim_material");
    gDim_actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);
    gPrat_model = BrModelAllocate("gPrat_model", 4, 2);
    gPrat_material = BrMaterialAllocate("gPrat_material");
    gPrat_actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);

    PathCat(the_path, gApplication_path, "INTRFACE");
    PathCat(the_path, the_path, "BOTHUP");
    strcat(the_path, ".DAT");

    gHeadup_model = BrModelLoad(the_path);
    gHeadup_material = BrMaterialAllocate("gHeadup_material");
    gHeadup_actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);

    gHeadup2_model = BrModelAllocate("gHeadup2_model", 4, 2);
    gHeadup2_material = BrMaterialAllocate("gHeadup2_material");
    gHeadup2_actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);

    gPowerupHUD_model = BrModelAllocate("gPowerupHUD_model", 4, 2);
    gPowerupHUD_material = BrMaterialAllocate("gPowerupHUD_material");
    gPowerupHUD_actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);

    gStatbarHUD1_model = BrModelAllocate("gStatbarHUD1_model", 4, 2);
    gStatbarHUD1_material = BrMaterialAllocate("gStatbarHUD1_material");
    gStatbarHUD1_actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);

    gHUDcurve_model = BrModelAllocate("gHUDcurve_model", 4, 2);
    gHUDcurve_material = BrMaterialAllocate("gHUDcurve_material");
    gHUDcurve_actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);

    gStatbarHUD3_model = BrModelAllocate("gStatbarHUD3_model", 4, 2);
    gStatbarHUD3_material = BrMaterialAllocate("gStatbarHUD3");
    gStatbarHUD3_actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);

    gHUDsquare_model = BrModelAllocate("gHUDsquare_model", 4, 2);
    gHUDsquare_material = BrMaterialAllocate("gHUDsquare_material");
    gHUDsquare_actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);

    gStatbarHUD5_model = BrModelAllocate("gStatbarHUD5_model", 4, 2);
    gStatbarHUD5_material = BrMaterialAllocate("gStatbarHUD5_material");
    gStatbarHUD5_actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);

    gTimerLeftHUD_model = BrModelAllocate("gTimerLeftHUD_model", 4, 2);
    gTimerLeftHUD_material = BrMaterialAllocate("gTimerLeftHUD_material");
    gTimerLeftHUD_actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);

    gTimerRightHUD_model = BrModelAllocate("gTimerRightHUD_model", 4, 2);
    gTimerRightHUD_material = BrMaterialAllocate("gTimerRightHUD_material");
    gTimerRightHUD_actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);

    gStatbarRightHUD_model = BrModelAllocate("gStatbarRightHUD_model", 4, 2);
    gStatbarRightHUD_material = BrMaterialAllocate("gStatbarRightHUD_material");
    gStatbarRightHUD_actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);

    gMapHUD_model = BrModelAllocate("gMapHUD_model", 4, 2);
    gMapHUD_material = BrMaterialAllocate("gMapHUD_material");
    gMapHUD_actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);

    gTestFont_model = BrModelAllocate("gTestFont_model", 4, 2);
    gTestFont_material = BrMaterialAllocate("gTestFont_material");
    gTestFont_actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);

    gArmour_model = BrModelAllocate("gArmour_model", 4, 2);
    gArmour_material = BrMaterialAllocate("gArmour_material");
    gArmour_actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);

    gPower_model = BrModelAllocate("gPower_model", 4, 2);
    gPower_material = BrMaterialAllocate("gPower_material");
    gPower_actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);

    gOffence_model = BrModelAllocate("gOffence_model", 4, 2);
    gOffence_material = BrMaterialAllocate("gOffence_material");
    gOffense_actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);
    if (gDim_model == NULL
            || gDim_material == NULL
            || gDim_actor == NULL
            || gPrat_model == NULL
            || gPrat_material == NULL
            || gPrat_actor == NULL
            || gHeadup_model == NULL
            || gHeadup_material == NULL
            || gHeadup_actor == NULL
            || gHeadup2_model == NULL
            || gHeadup2_material == NULL
            || gHeadup2_actor == NULL
            || gPowerupHUD_model == NULL
            || gPowerupHUD_material == NULL
            || gPowerupHUD_actor == NULL
            || gStatbarHUD1_model == NULL
            || gStatbarHUD1_material == NULL
            || gStatbarHUD1_actor == NULL
            || gHUDcurve_model == NULL
            || gHUDcurve_material == NULL
            || gHUDcurve_actor == NULL
            || gStatbarHUD3_model == NULL
            || gStatbarHUD3_material == NULL
            || gStatbarHUD3_actor == NULL
            || gHUDsquare_model == NULL
            || gHUDsquare_material == NULL
            || gHUDsquare_actor == NULL
            || gStatbarHUD5_model == NULL
            || gStatbarHUD5_material == NULL
            || gStatbarHUD5_actor == NULL
            || gTimerLeftHUD_model == NULL
            || gTimerLeftHUD_material == NULL
            || gTimerLeftHUD_actor == NULL
            || gTimerRightHUD_model == NULL
            || gTimerRightHUD_material == NULL
            || gTimerRightHUD_actor == NULL
            || gStatbarRightHUD_model == NULL
            || gStatbarRightHUD_material == NULL
            || gStatbarRightHUD_actor == NULL
            || gMapHUD_model == NULL
            || gMapHUD_material == NULL
            || gMapHUD_actor == NULL
            || gTestFont_model == NULL
            || gTestFont_material == NULL
            || gTestFont_actor == NULL
            || gArmour_model == NULL
            || gArmour_material == NULL
            || gArmour_actor == NULL
            || gPower_model == NULL
            || gPower_material == NULL
            || gPower_actor == NULL
            || gOffence_model == NULL
            || gOffence_material == NULL
            || gOffense_actor == NULL
            || g2d_camera == NULL
            || gHUD_root_actor == NULL) {
        FatalError(kFatalError_OOM_S);
    }

    g2d_camera->identifier = "A 2D camera, possibly even g2d_camera";
    camera_data = g2d_camera->type_data;
    camera_data->type = BR_CAMERA_PARALLEL;
    camera_data->hither_z = 1.0f;
    camera_data->yon_z = 3.0f;
    camera_data->width = (br_scalar)gScreen->width;
    camera_data->height = (br_scalar)gScreen->height;

    gDim_actor->identifier = "gDim_actor";
    gDim_actor->model = gDim_model;
    gDim_actor->material = gDim_material;
    Prepare2DModelAndMaterial(gDim_model, gDim_material, 1, BR_COLOUR_RGB(0, 0, 0), fadealpha_opacity0x80);
    BrModelAdd(gDim_model);
    BrMaterialAdd(gDim_material);

    gPrat_actor->identifier ="gPrat_actor";
    gPrat_actor->model = gPrat_model;
    gPrat_actor->material = gPrat_material;
    Prepare2DModelAndMaterial(gPrat_model, gPrat_material, 1, BR_COLOUR_RGB(0xff, 0xff, 0xff), NULL);
    BrVector2Set(&gPrat_model->vertices[0].map, 0.0f, 0.0f);
    BrVector2Set(&gPrat_model->vertices[1].map, 0.0f, 1.0f);
    BrVector2Set(&gPrat_model->vertices[2].map, 1.0f, 1.0f);
    BrVector2Set(&gPrat_model->vertices[3].map, 1.0f, 0.0f);
    BrModelAdd(gPrat_model);
    BrMaterialAdd(gPrat_material);

    gHeadup_actor->identifier = "gHeadup_actor";
    gHeadup_actor->model = gHeadup_model;
    gHeadup_actor->material = gHeadup_material;
    Prepare2DModelAndMaterial(gHeadup_model, gHeadup_material, 0, BR_COLOUR_RGB(0x04, 0x0e, 0x4a), fadealpha_opacity0x70);
    w = (float)gHeadup_dim_w;
    h = (float)gHeadup_dim_h;
    w_fixed = (float)HighResHeadupWidth(gHeadup_dim_w);
    h_fixed = (float)HighResHeadupHeight(gHeadup_dim_h);
    BrVector2Set(&gHeadup_model->vertices[0].map, 0.0f, 0.0f);
    BrVector2Set(&gHeadup_model->vertices[1].map, 0.0f, h / h_fixed);
    BrVector2Set(&gHeadup_model->vertices[2].map, w / w_fixed, h / h_fixed);
    BrVector2Set(&gHeadup_model->vertices[3].map, w / w_fixed, 0.0f);
    BrModelAdd(gHeadup_model);
    BrMaterialAdd(gHeadup_material);
    BrMatrix34Translate(&gHeadup_actor->t.t.mat,
            (float)(gHeadup_dim_x + 10 + gHeadup_dim_w),
            (float)(-gHeadup_dim_h / 2 - gHeadup_dim_y),
            -2.f);

    gHeadup2_actor->identifier = "gHeadup2_actor";
    gHeadup2_actor->model = gHeadup2_model;
    gHeadup2_actor->material = gHeadup2_material;
    Prepare2DModelAndMaterial(gHeadup2_model, gHeadup2_material, 1, BR_COLOUR_RGB(0x04, 0x0e, 0x4a), fadealpha_opacity0x70);
    w = (float)gHeadup2_dim_w;
    h = (float)gHeadup2_dim_h;
    w_fixed = (float)HighResHeadupWidth(gHeadup2_dim_w);
    h_fixed = (float)HighResHeadupHeight(gHeadup2_dim_h);
    BrVector2Set(&gHeadup2_model->vertices[0].map, 0.0f, 0.0f);
    BrVector2Set(&gHeadup2_model->vertices[1].map, 0.0f, h / h_fixed);
    BrVector2Set(&gHeadup2_model->vertices[2].map, w / w_fixed, h / h_fixed);
    BrVector2Set(&gHeadup2_model->vertices[3].map, w / w_fixed, 0.0f);
    BrModelAdd(gHeadup2_model);
    BrMaterialAdd(gHeadup2_material);

    gPowerupHUD_actor->identifier = "gPowerupHUD_actor";
    gPowerupHUD_actor->model = gPowerupHUD_model;
    gPowerupHUD_actor->material = gPowerupHUD_material;
    Prepare2DModelAndMaterial(gPowerupHUD_model, gPowerupHUD_material, 1, BR_COLOUR_RGB(0x96, 0x96, 0x96), NULL);
    w = (float)gPowerupHUD_dim_w;
    h = (float)gPowerupHUD_dim_h;
    w_fixed = (float)HighResHeadupWidth(gPowerupHUD_dim_w);
    h_fixed = (float)HighResHeadupHeight(gPowerupHUD_dim_h);
    BrVector2Set(&gPowerupHUD_model->vertices[0].map, 0.0f, 0.0f);
    BrVector2Set(&gPowerupHUD_model->vertices[1].map, 0.0f, h / h_fixed);
    BrVector2Set(&gPowerupHUD_model->vertices[2].map, w / w_fixed, h / h_fixed);
    BrVector2Set(&gPowerupHUD_model->vertices[3].map, w / w_fixed, 0.0f);
    BrModelAdd(gPowerupHUD_model);
    BrMaterialAdd(gPowerupHUD_material);

    gStatbarHUD1_actor->identifier = "gStatbarHUD1_actor";
    gStatbarHUD1_actor->model = gStatbarHUD1_model;
    gStatbarHUD1_actor->material = gStatbarHUD1_material;
    Prepare2DModelAndMaterial(gStatbarHUD1_model, gStatbarHUD1_material, 1, BR_COLOUR_RGB(0x96, 0x96, 0x96), NULL);
    w = (float)gStatbarHUD1_dim_w;
    h = (float)gStatbarHUD1_dim_h;
    w_fixed = (float)HighResHeadupWidth(gStatbarHUD1_dim_w);
    h_fixed = (float)HighResHeadupHeight(gStatbarHUD1_dim_h);
    BrVector2Set(&gStatbarHUD1_model->vertices[0].map, 0.0f, 0.0f);
    BrVector2Set(&gStatbarHUD1_model->vertices[1].map, 0.0f, h / h_fixed);
    BrVector2Set(&gStatbarHUD1_model->vertices[2].map, w / w_fixed, h / h_fixed);
    BrVector2Set(&gStatbarHUD1_model->vertices[3].map, w / w_fixed, 0.0f);
    BrModelAdd(gStatbarHUD1_model);
    BrMaterialAdd(gStatbarHUD1_material);

    gHUDcurve_actor->identifier = "gHUDcurve_actor";
    gHUDcurve_actor->model = gHUDcurve_model;
    gHUDcurve_actor->material = gHUDcurve_material;
    Prepare2DModelAndMaterial(gHUDcurve_model, gHUDcurve_material, 1, BR_COLOUR_RGB(0x96, 0x96, 0x96), NULL);
    BrVector2Set(&gPrat_model->vertices[0].map, 0.0f, 0.0f);
    BrVector2Set(&gPrat_model->vertices[1].map, 0.0f, 1.0f);
    BrVector2Set(&gPrat_model->vertices[2].map, 1.0f, 1.0f);
    BrVector2Set(&gPrat_model->vertices[3].map, 1.0f, 0.0f);
    BrModelAdd(gHUDcurve_model);
    BrMaterialAdd(gHUDcurve_material);

    gStatbarHUD3_actor->identifier = "gStatbarHUD3_actor";
    gStatbarHUD3_actor->model = gStatbarHUD3_model;
    gStatbarHUD3_actor->material = gStatbarHUD3_material;
    Prepare2DModelAndMaterial(gStatbarHUD3_model, gStatbarHUD3_material, 1, BR_COLOUR_RGB(0x04, 0x0e, 0x4a), fadealpha_opacity0x70);
    w = (float)gStatbarHUD3_dim_w;
    h = (float)gStatbarHUD3_dim_h;
    w_fixed = (float)HighResHeadupWidth(gStatbarHUD3_dim_w);
    h_fixed = (float)HighResHeadupHeight(gStatbarHUD3_dim_h);
    BrVector2Set(&gStatbarHUD3_model->vertices[0].map, 0.0f, 0.0f);
    BrVector2Set(&gStatbarHUD3_model->vertices[1].map, 0.0f, h / h_fixed);
    BrVector2Set(&gStatbarHUD3_model->vertices[2].map, w / w_fixed, h / h_fixed);
    BrVector2Set(&gStatbarHUD3_model->vertices[3].map, w / w_fixed, 0.0f);
    BrModelAdd(gStatbarHUD3_model);
    BrMaterialAdd(gStatbarHUD3_material);

    gHUDsquare_actor->identifier = "gHUDsquare_actor";
    gHUDsquare_actor->model = gHUDsquare_model;
    gHUDsquare_actor->material = gHUDsquare_material;
    Prepare2DModelAndMaterial(gHUDsquare_model, gHUDsquare_material, 1, BR_COLOUR_RGB(0x96, 0x96, 0x96), NULL);
    w = (float)gHUDsquare_dim_w;
    h = (float)gHUDsquare_dim_h;
    w_fixed = (float)HighResHeadupWidth(gHUDsquare_dim_w);
    h_fixed = (float)HighResHeadupHeight(gHUDsquare_dim_h);
    BrVector2Set(&gHUDsquare_model->vertices[0].map, 0.0f, 0.0f);
    BrVector2Set(&gHUDsquare_model->vertices[1].map, 0.0f, h / h_fixed);
    BrVector2Set(&gHUDsquare_model->vertices[2].map, w / w_fixed, h / h_fixed);
    BrVector2Set(&gHUDsquare_model->vertices[3].map, w / w_fixed, 0.0f);
    BrModelAdd(gHUDsquare_model);
    BrMaterialAdd(gHUDsquare_material);

    gStatbarHUD5_actor->identifier = "gStatbarHUD5_actor";
    gStatbarHUD5_actor->model = gStatbarHUD5_model;
    gStatbarHUD5_actor->material = gStatbarHUD5_material;
    Prepare2DModelAndMaterial(gStatbarHUD5_model, gStatbarHUD5_material, 1, BR_COLOUR_RGB(0x96, 0x96, 0x96), NULL);
    w = (float)gStatbarHUD5_dim_w;
    h = (float)gStatbarHUD5_dim_h;
    w_fixed = (float)HighResHeadupWidth(gStatbarHUD5_dim_w);
    h_fixed = (float)HighResHeadupHeight(gStatbarHUD5_dim_h);
    BrVector2Set(&gStatbarHUD5_model->vertices[0].map, 0.0f, 0.0f);
    BrVector2Set(&gStatbarHUD5_model->vertices[1].map, 0.0f, h / h_fixed);
    BrVector2Set(&gStatbarHUD5_model->vertices[2].map, w / w_fixed, h / h_fixed);
    BrVector2Set(&gStatbarHUD5_model->vertices[3].map, w / w_fixed, 0.0f);
    BrModelAdd(gStatbarHUD5_model);
    BrMaterialAdd(gStatbarHUD5_material);

    gTimerLeftHUD_actor->identifier = "gTimerLeftHUD_actor";
    gTimerLeftHUD_actor->model = gTimerLeftHUD_model;
    gTimerLeftHUD_actor->material = gTimerLeftHUD_material;
    Prepare2DModelAndMaterial(gTimerLeftHUD_model, gTimerLeftHUD_material, 1, BR_COLOUR_RGB(0x96, 0x96, 0x96), NULL);
    BrVector2Set(&gTimerLeftHUD_model->vertices[0].map, 0.0f, 0.0f);
    BrVector2Set(&gTimerLeftHUD_model->vertices[1].map, 0.0f, 1.0f);
    BrVector2Set(&gTimerLeftHUD_model->vertices[2].map, 1.0f, 1.0f);
    BrVector2Set(&gTimerLeftHUD_model->vertices[3].map, 1.0f, 0.0f);
    BrModelAdd(gTimerLeftHUD_model);
    BrMaterialAdd(gTimerLeftHUD_material);

    gTimerRightHUD_actor->identifier = "gTimerRightHUD_actor";
    gTimerRightHUD_actor->model = gTimerRightHUD_model;
    gTimerRightHUD_actor->material = gTimerRightHUD_material;
    Prepare2DModelAndMaterial(gTimerRightHUD_model, gTimerRightHUD_material, 1, BR_COLOUR_RGB(0x96, 0x96, 0x96), NULL);
    w = (float)gTimerRightHUD_dim_w;
    h = (float)gTimerRightHUD_dim_h;
    w_fixed = (float)HighResHeadupWidth(gTimerRightHUD_dim_w);
    h_fixed = (float)HighResHeadupHeight(gTimerRightHUD_dim_h);
    BrVector2Set(&gTimerRightHUD_model->vertices[0].map, 0.0f, 0.0f);
    BrVector2Set(&gTimerRightHUD_model->vertices[1].map, 0.0f, h / h_fixed);
    BrVector2Set(&gTimerRightHUD_model->vertices[2].map, w / w_fixed, h / h_fixed);
    BrVector2Set(&gTimerRightHUD_model->vertices[3].map, w / w_fixed, 0.0f);
    BrModelAdd(gTimerRightHUD_model);
    BrMaterialAdd(gTimerRightHUD_material);

    gStatbarRightHUD_actor->identifier = "gStatbarRightHUD_actor";
    gStatbarRightHUD_actor->model = gStatbarRightHUD_model;
    gStatbarRightHUD_actor->material = gStatbarRightHUD_material;
    Prepare2DModelAndMaterial(gStatbarRightHUD_model, gStatbarRightHUD_material, 1, BR_COLOUR_RGB(0x04, 0x0e, 0x4e), fadealpha_opacity0x70);
    BrModelAdd(gStatbarRightHUD_model);
    BrMaterialAdd(gStatbarRightHUD_material);

    gMapHUD_actor->identifier = "gMapHUD_actor";
    gMapHUD_actor->model = gMapHUD_model;
    gMapHUD_actor->material = gMapHUD_material;
    Prepare2DModelAndMaterial(gMapHUD_model, gMapHUD_material, 1, BR_COLOUR_RGB(0x96, 0x96, 0x96), NULL);
    BrModelAdd(gMapHUD_model);
    BrMaterialAdd(gMapHUD_material);

    gTestFont_actor->identifier = "gTestFont_actor";
    gTestFont_actor->model = gTestFont_model;
    gTestFont_actor->material = gTestFont_material;
    Prepare2DModelAndMaterial(gTestFont_model, gTestFont_material, 1, BR_COLOUR_RGB(0x22, 0x35, 0x51), NULL);
    BrModelAdd(gTestFont_model);
    BrMaterialAdd(gTestFont_material);

    gArmour_actor->identifier = "gArmour_actor";
    gArmour_actor->model = gArmour_model;
    gArmour_actor->material = gArmour_material;
    Prepare2DModelAndMaterial(gArmour_model, gArmour_material, 1, BR_COLOUR_RGB(0x96, 0x96, 0x96), NULL);
    BrVector2Set(&gArmour_model->vertices[0].map, 0.0f, 0.0f);
    BrVector2Set(&gArmour_model->vertices[1].map, 0.0f, 1.0f);
    BrVector2Set(&gArmour_model->vertices[2].map, 1.0f, 1.0f);
    BrVector2Set(&gArmour_model->vertices[3].map, 1.0f, 0.0f);
    BrModelAdd(gArmour_model);
    BrMaterialAdd(gArmour_material);

    gPower_actor->identifier = "gPower_actor";
    gPower_actor->model = gPower_model;
    gPower_actor->material = gPower_material;
    Prepare2DModelAndMaterial(gPower_model, gPower_material, 1, BR_COLOUR_RGB(0x22, 0x35, 0x51), NULL);
    BrVector2Set(&gPower_model->vertices[0].map, 0.0f, 0.0f);
    BrVector2Set(&gPower_model->vertices[1].map, 0.0f, 1.0f);
    BrVector2Set(&gPower_model->vertices[2].map, 1.0f, 1.0f);
    BrVector2Set(&gPower_model->vertices[3].map, 1.0f, 0.0f);
    BrModelAdd(gPower_model);
    BrMaterialAdd(gPower_material);

    gOffense_actor->identifier = "gOffense_actor";
    gOffense_actor->model = gOffence_model;
    gOffense_actor->material = gOffence_material;
    Prepare2DModelAndMaterial(gOffence_model, gOffence_material, 1, BR_COLOUR_RGB(0x22, 0x35, 0x51), NULL);
    BrVector2Set(&gOffence_model->vertices[0].map, 0.0f, 0.0f);
    BrVector2Set(&gOffence_model->vertices[1].map, 0.0f, 1.0f);
    BrVector2Set(&gOffence_model->vertices[2].map, 1.0f, 1.0f);
    BrVector2Set(&gOffence_model->vertices[3].map, 1.0f, 0.0f);
    BrModelAdd(gOffence_model);
    BrMaterialAdd(gOffence_material);

    Prepare2DModelToDim(gHeadup2_model, gHeadup2_dim_x, gHeadup2_dim_y, gHeadup2_dim_w, gHeadup2_dim_h);
    BrModelUpdate(gHeadup2_model, BR_MODU_VERTEX_POSITIONS);

    Prepare2DModelToDim(gPowerupHUD_model, gPowerupHUD_dim_x, gPowerupHUD_dim_y, gPowerupHUD_dim_w, gPowerupHUD_dim_h);
    BrModelUpdate(gPowerupHUD_model, BR_MODU_VERTEX_POSITIONS);

    Prepare2DModelToDim(gStatbarHUD1_model, gStatbarHUD1_dim_x, gStatbarHUD1_dim_y, gStatbarHUD1_dim_w, gStatbarHUD1_dim_h);
    BrModelUpdate(gStatbarHUD1_model, BR_MODU_VERTEX_POSITIONS);

    Prepare2DModelToDim(gStatbarHUD3_model, gStatbarHUD3_dim_x, gStatbarHUD3_dim_y, gStatbarHUD3_dim_w, gStatbarHUD3_dim_h);
    BrModelUpdate(gStatbarHUD3_model, BR_MODU_VERTEX_POSITIONS);

    Prepare2DModelToDim(gHUDsquare_model, gHUDsquare_dim_x, gHUDsquare_dim_y, gHUDsquare_dim_w, gHUDsquare_dim_h);
    BrModelUpdate(gHUDsquare_model, BR_MODU_VERTEX_POSITIONS);

    Prepare2DModelToDim(gStatbarHUD5_model, gStatbarHUD5_dim_x, gStatbarHUD5_dim_y, gStatbarHUD5_dim_w, gStatbarHUD5_dim_h);
    BrModelUpdate(gStatbarHUD5_model, BR_MODU_VERTEX_POSITIONS);

    Prepare2DModelToDim(gTimerLeftHUD_model, gTimerLeftHUD_dim_x, gTimerLeftHUD_dim_y, gTimerLeftHUD_dim_w, gTimerLeftHUD_dim_h);
    BrModelUpdate(gTimerLeftHUD_model, BR_MODU_VERTEX_POSITIONS);

    Prepare2DModelToDim(gTimerRightHUD_model, gTimerRightHUD_dim_x, gTimerRightHUD_dim_y, gTimerRightHUD_dim_w, gTimerRightHUD_dim_h);
    BrModelUpdate(gTimerRightHUD_model, BR_MODU_VERTEX_POSITIONS);

    Prepare2DModelToDim(gStatbarRightHUD_model, gStatbarRightHUD_dim_x, gStatbarRightHUD_dim_y, gStatbarRightHUD_dim_w, gStatbarRightHUD_dim_h);
    BrModelUpdate(gStatbarRightHUD_model, BR_MODU_VERTEX_POSITIONS);

    Prepare2DModelToDim(gArmour_model, gArmour_dim_x, gArmour_dim_y, gArmour_dim_w, gArmour_dim_h);
    BrModelUpdate(gArmour_model, BR_MODU_VERTEX_POSITIONS);

    Prepare2DModelToDim(gPower_model, gPower_dim_x, gPower_dim_y, gPower_dim_w, gPower_dim_h);
    BrModelUpdate(gPower_model, BR_MODU_VERTEX_POSITIONS);

    Prepare2DModelToDim(gOffence_model, gOffence_dim_x, gOffence_dim_y, gOffence_dim_w, gOffence_dim_h);
    BrModelUpdate(gOffence_model, BR_MODU_VERTEX_POSITIONS);
#else
    __asm {
            sub esp, 0x10c
            push ebx
            push ebp
            push esi
            xor ebx, ebx
            push edi
            push ebx
            push ebx
            call BrActorAllocate
            add esp, 8
            mov dword ptr [gHUD_root_actor], eax
            add eax, 0x2c
            push 0x40000000
            push ebx
            push ebx
            push eax
            call BrMatrix34Translate
            add esp, 0x10
            push ebx
            push 3
            call BrActorAllocate
            add esp, 8
            mov ebp, 2
            mov dword ptr [g2d_camera], eax
            push ebp
            push 4
            push offset gMatchString_00657174
            call BrModelAllocate
            add esp, 0xc
            mov dword ptr [gDim_model], eax
            push offset gMatchString_00657164
            call BrMaterialAllocate
            add esp, 4
            mov dword ptr [gDim_material], eax
            push ebx
            push 1
            call BrActorAllocate
            add esp, 8
            mov dword ptr [gDim_actor], eax
            push ebp
            push 4
            push offset gMatchString_00657158
            call BrModelAllocate
            add esp, 0xc
            mov dword ptr [gPrat_model], eax
            push offset gMatchString_00657148
            call BrMaterialAllocate
            add esp, 4
            mov dword ptr [gPrat_material], eax
            push ebx
            push 1
            call BrActorAllocate
            add esp, 8
            mov edx, offset gApplication_path
            lea ecx, [esp + 0x1c]
            mov dword ptr [gPrat_actor], eax
            push 0x6556f0
            call PathCat
            lea edx, [esp + 0x1c]
            lea ecx, [esp + 0x1c]
            push offset gMatchString_00657140
            call PathCat
            mov edi, 0x65596c
            or ecx, 0xffffffff
            xor eax, eax
            lea edx, [esp + 0x1c]
            repne scasb
            not ecx
            sub edi, ecx
            mov esi, edi
            mov edi, edx
            mov edx, ecx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, edx
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, edx
            and ecx, 3
            rep movsb
            lea eax, [esp + 0x1c]
            push eax
            call BrModelLoad
            add esp, 4
            mov dword ptr [gHeadup_model], eax
            push offset gMatchFloat_0065712c
            call BrMaterialAllocate
            add esp, 4
            mov dword ptr [gHeadup_material], eax
            push ebx
            push 1
            call BrActorAllocate
            add esp, 8
            mov dword ptr [gHeadup_actor], eax
            push ebp
            push 4
            push offset gMatchString_0065711c
            call BrModelAllocate
            add esp, 0xc
            mov dword ptr [gHeadup2_model], eax
            push offset gMatchFloat_00657108
            call BrMaterialAllocate
            add esp, 4
            mov dword ptr [gHeadup2_material], eax
            push ebx
            push 1
            call BrActorAllocate
            add esp, 8
            mov dword ptr [gHeadup2_actor], eax
            push ebp
            push 4
            push offset gMatchData_006570f4
            call BrModelAllocate
            add esp, 0xc
            mov dword ptr [gPowerupHUD_model], eax
            push offset gMatchData_006570dc
            call BrMaterialAllocate
            add esp, 4
            mov dword ptr [gPowerupHUD_material], eax
            push ebx
            push 1
            call BrActorAllocate
            add esp, 8
            mov dword ptr [gPowerupHUD_actor], eax
            push ebp
            push 4
            push offset gMatchFloat_006570c8
            call BrModelAllocate
            add esp, 0xc
            mov dword ptr [gStatbarHUD1_model], eax
            push offset gMatchFloat_006570b0
            call BrMaterialAllocate
            add esp, 4
            mov dword ptr [gStatbarHUD1_material], eax
            push ebx
            push 1
            call BrActorAllocate
            add esp, 8
            mov dword ptr [gStatbarHUD1_actor], eax
            push ebp
            push 4
            push offset gMatchString_006570a0
            call BrModelAllocate
            add esp, 0xc
            mov dword ptr [gHUDcurve_model], eax
            push offset gMatchFloat_0065708c
            call BrMaterialAllocate
            add esp, 4
            mov dword ptr [gHUDcurve_material], eax
            push ebx
            push 1
            call BrActorAllocate
            add esp, 8
            mov dword ptr [gHUDcurve_actor], eax
            push ebp
            push 4
            push offset gMatchFloat_00657078
            call BrModelAllocate
            add esp, 0xc
            mov dword ptr [gStatbarHUD3_model], eax
            push offset gMatchFloat_00657060
            call BrMaterialAllocate
            add esp, 4
            mov dword ptr [gStatbarHUD3_material], eax
            push ebx
            push 1
            call BrActorAllocate
            add esp, 8
            mov dword ptr [gStatbarHUD3_actor], eax
            push ebp
            push 4
            push offset gMatchFloat_0065704c
            call BrModelAllocate
            add esp, 0xc
            mov dword ptr [gHUDsquare_model], eax
            push offset gMatchFloat_00657038
            call BrMaterialAllocate
            add esp, 4
            mov dword ptr [gHUDsquare_material], eax
            push ebx
            push 1
            call BrActorAllocate
            add esp, 8
            mov dword ptr [gHUDsquare_actor], eax
            push ebp
            push 4
            push offset gMatchFloat_00657024
            call BrModelAllocate
            add esp, 0xc
            mov dword ptr [gStatbarHUD5_model], eax
            push offset gMatchFloat_0065700c
            call BrMaterialAllocate
            add esp, 4
            mov dword ptr [gStatbarHUD5_material], eax
            push ebx
            push 1
            call BrActorAllocate
            add esp, 8
            mov dword ptr [gStatbarHUD5_actor], eax
            push ebp
            push 4
            push offset gMatchFloat_00656ff8
            call BrModelAllocate
            add esp, 0xc
            mov dword ptr [gTimerLeftHUD_model], eax
            push offset gMatchFloat_00656fe0
            call BrMaterialAllocate
            add esp, 4
            mov dword ptr [gTimerLeftHUD_material], eax
            push ebx
            push 1
            call BrActorAllocate
            add esp, 8
            mov dword ptr [gTimerLeftHUD_actor], eax
            push ebp
            push 4
            push offset gMatchFloat_00656fc8
            call BrModelAllocate
            add esp, 0xc
            mov dword ptr [gTimerRightHUD_model], eax
            push offset gMatchFloat_00656fb0
            call BrMaterialAllocate
            add esp, 4
            mov dword ptr [gTimerRightHUD_material], eax
            push ebx
            push 1
            call BrActorAllocate
            add esp, 8
            mov dword ptr [gTimerRightHUD_actor], eax
            push ebp
            push 4
            push offset gMatchFloat_00656f98
            call BrModelAllocate
            add esp, 0xc
            mov dword ptr [gStatbarRightHUD_model], eax
            push offset gMatchFloat_00656f7c
            call BrMaterialAllocate
            add esp, 4
            mov dword ptr [gStatbarRightHUD_material], eax
            push ebx
            push 1
            call BrActorAllocate
            add esp, 8
            mov dword ptr [gStatbarRightHUD_actor], eax
            push ebp
            push 4
            push offset gMatchString_00656f6c
            call BrModelAllocate
            add esp, 0xc
            mov dword ptr [gMapHUD_model], eax
            push offset gMatchFloat_00656f58
            call BrMaterialAllocate
            add esp, 4
            mov dword ptr [gMapHUD_material], eax
            push ebx
            push 1
            call BrActorAllocate
            add esp, 8
            mov dword ptr [gMapHUD_actor], eax
            push ebp
            push 4
            push offset gMatchString_00656f48
            call BrModelAllocate
            add esp, 0xc
            mov dword ptr [gTestFont_model], eax
            push offset gMatchData_00656f34
            call BrMaterialAllocate
            add esp, 4
            mov dword ptr [gTestFont_material], eax
            push ebx
            push 1
            call BrActorAllocate
            add esp, 8
            mov dword ptr [gTestFont_actor], eax
            push ebp
            push 4
            push offset gMatchString_00656f24
            call BrModelAllocate
            add esp, 0xc
            mov dword ptr [gArmour_model], eax
            push offset gMatchFloat_00656f10
            call BrMaterialAllocate
            add esp, 4
            mov dword ptr [gArmour_material], eax
            push ebx
            push 1
            call BrActorAllocate
            add esp, 8
            mov dword ptr [gArmour_actor], eax
            push ebp
            push 4
            push offset gMatchString_00656f00
            call BrModelAllocate
            add esp, 0xc
            mov dword ptr [gPower_model], eax
            push offset gMatchString_00656ef0
            call BrMaterialAllocate
            add esp, 4
            mov dword ptr [gPower_material], eax
            push ebx
            push 1
            call BrActorAllocate
            add esp, 8
            mov dword ptr [gPower_actor], eax
            push ebp
            push 4
            push offset gMatchString_00656ee0
            call BrModelAllocate
            add esp, 0xc
            mov dword ptr [gOffence_model], eax
            push offset gMatchFloat_00656ecc
            call BrMaterialAllocate
            add esp, 4
            mov dword ptr [gOffence_material], eax
            push ebx
            push 1
            call BrActorAllocate
            mov ecx, dword ptr [gDim_model]
            add esp, 8
            cmp ecx, ebx
            mov dword ptr [gOffense_actor], eax
            je L0047edeb
            cmp dword ptr [gDim_material], ebx
            je L0047edeb
            cmp dword ptr [gDim_actor], ebx
            je L0047edeb
            cmp dword ptr [gPrat_model], ebx
            je L0047edeb
            cmp dword ptr [gPrat_material], ebx
            je L0047edeb
            cmp dword ptr [gPrat_actor], ebx
            je L0047edeb
            cmp dword ptr [gHeadup_model], ebx
            je L0047edeb
            cmp dword ptr [gHeadup_material], ebx
            je L0047edeb
            cmp dword ptr [gHeadup_actor], ebx
            je L0047edeb
            cmp dword ptr [gHeadup2_model], ebx
            je L0047edeb
            cmp dword ptr [gHeadup2_material], ebx
            je L0047edeb
            cmp dword ptr [gHeadup2_actor], ebx
            je L0047edeb
            cmp dword ptr [gPowerupHUD_model], ebx
            je L0047edeb
            cmp dword ptr [gPowerupHUD_material], ebx
            je L0047edeb
            cmp dword ptr [gPowerupHUD_actor], ebx
            je L0047edeb
            cmp dword ptr [gStatbarHUD1_model], ebx
            je L0047edeb
            cmp dword ptr [gStatbarHUD1_material], ebx
            je L0047edeb
            cmp dword ptr [gStatbarHUD1_actor], ebx
            je L0047edeb
            cmp dword ptr [gHUDcurve_model], ebx
            je L0047edeb
            cmp dword ptr [gHUDcurve_material], ebx
            je L0047edeb
            cmp dword ptr [gHUDcurve_actor], ebx
            je L0047edeb
            cmp dword ptr [gStatbarHUD3_model], ebx
            je L0047edeb
            cmp dword ptr [gStatbarHUD3_material], ebx
            je L0047edeb
            cmp dword ptr [gStatbarHUD3_actor], ebx
            je L0047edeb
            cmp dword ptr [gHUDsquare_model], ebx
            je L0047edeb
            cmp dword ptr [gHUDsquare_material], ebx
            je L0047edeb
            cmp dword ptr [gHUDsquare_actor], ebx
            je L0047edeb
            cmp dword ptr [gStatbarHUD5_model], ebx
            je L0047edeb
            cmp dword ptr [gStatbarHUD5_material], ebx
            je L0047edeb
            cmp dword ptr [gStatbarHUD5_actor], ebx
            je L0047edeb
            cmp dword ptr [gTimerLeftHUD_model], ebx
            je L0047edeb
            cmp dword ptr [gTimerLeftHUD_material], ebx
            je L0047edeb
            cmp dword ptr [gTimerLeftHUD_actor], ebx
            je L0047edeb
            cmp dword ptr [gTimerRightHUD_model], ebx
            je L0047edeb
            cmp dword ptr [gTimerRightHUD_material], ebx
            je L0047edeb
            cmp dword ptr [gTimerRightHUD_actor], ebx
            je L0047edeb
            cmp dword ptr [gStatbarRightHUD_model], ebx
            je L0047edeb
            cmp dword ptr [gStatbarRightHUD_material], ebx
            je L0047edeb
            cmp dword ptr [gStatbarRightHUD_actor], ebx
            je L0047edeb
            cmp dword ptr [gMapHUD_model], ebx
            je L0047edeb
            cmp dword ptr [gMapHUD_material], ebx
            je L0047edeb
            cmp dword ptr [gMapHUD_actor], ebx
            je L0047edeb
            cmp dword ptr [gTestFont_model], ebx
            je L0047edeb
            cmp dword ptr [gTestFont_material], ebx
            je L0047edeb
            cmp dword ptr [gTestFont_actor], ebx
            je L0047edeb
            cmp dword ptr [gArmour_model], ebx
            je L0047edeb
            cmp dword ptr [gArmour_material], ebx
            je L0047edeb
            cmp dword ptr [gArmour_actor], ebx
            je L0047edeb
            cmp dword ptr [gPower_model], ebx
            je L0047edeb
            cmp dword ptr [gPower_material], ebx
            je L0047edeb
            cmp dword ptr [gPower_actor], ebx
            je L0047edeb
            cmp dword ptr [gOffence_model], ebx
            je L0047edeb
            cmp dword ptr [gOffence_material], ebx
            je L0047edeb
            cmp eax, ebx
            je L0047edeb
            cmp dword ptr [g2d_camera], ebx
            je L0047edeb
            cmp dword ptr [gHUD_root_actor], ebx
            jne L0047edf5
    L0047edeb:
            push 0x5e
            call FatalError
            add esp, 4
    L0047edf5:
            mov ecx, dword ptr [g2d_camera]
            mov esi, 0xc0000000
            mov edi, 0x43480000
            mov dword ptr [ecx + 0x14], 0x656ea4
            mov edx, dword ptr [g2d_camera]
            xor ecx, ecx
            mov eax, dword ptr [edx + 0x5c]
            mov byte ptr [eax + 4], bl
            mov dword ptr [eax + 8], 0x3f800000
            mov dword ptr [eax + 0xc], 0x40400000
            mov edx, dword ptr [gScreen]
            mov cx, word ptr [edx + 0x34]
            mov dword ptr [esp + 0x18], ecx
            xor ecx, ecx
            fild dword ptr [esp + 0x18]
            fstp dword ptr [eax + 0x14]
            mov edx, dword ptr [gScreen]
            mov cx, word ptr [edx + 0x36]
            mov dword ptr [esp + 0x18], ecx
            fild dword ptr [esp + 0x18]
            fstp dword ptr [eax + 0x18]
            mov eax, dword ptr [gDim_actor]
            mov dword ptr [eax + 0x14], 0x656e98
            mov ecx, dword ptr [gDim_actor]
            mov edx, dword ptr [gDim_model]
            mov dword ptr [ecx + 0x18], edx
            mov ecx, dword ptr [gDim_actor]
            mov eax, dword ptr [gDim_material]
            mov dword ptr [ecx + 0x1c], eax
            mov edx, dword ptr [gDim_model]
            mov eax, dword ptr [edx + 0xc]
            mov word ptr [eax], bx
            mov ecx, dword ptr [gDim_model]
            mov edx, dword ptr [ecx + 0xc]
            mov word ptr [edx + 2], 1
            mov eax, dword ptr [gDim_model]
            mov ecx, dword ptr [eax + 0xc]
            mov word ptr [ecx + 4], bp
            mov edx, dword ptr [gDim_model]
            mov eax, dword ptr [edx + 0xc]
            mov word ptr [eax + 0x28], bp
            mov ecx, dword ptr [gDim_model]
            mov edx, dword ptr [ecx + 0xc]
            mov word ptr [edx + 0x2a], 3
            mov eax, dword ptr [gDim_model]
            mov ecx, dword ptr [eax + 0xc]
            mov word ptr [ecx + 0x2c], bx
            mov edx, dword ptr [gDim_model]
            mov eax, dword ptr [edx + 8]
            mov dword ptr [eax], 0x43160000
            mov ecx, dword ptr [gDim_model]
            mov edx, dword ptr [ecx + 8]
            mov ecx, 0xc1a00000
            mov dword ptr [edx + 4], ecx
            mov eax, dword ptr [gDim_model]
            mov edx, dword ptr [eax + 8]
            mov dword ptr [edx + 8], esi
            mov eax, dword ptr [gDim_model]
            mov edx, dword ptr [eax + 8]
            mov dword ptr [edx + 0x28], 0x43160000
            mov eax, dword ptr [gDim_model]
            mov edx, dword ptr [eax + 8]
            mov eax, 0xc2c80000
            mov dword ptr [edx + 0x2c], eax
            mov edx, dword ptr [gDim_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x30], esi
            mov edx, dword ptr [gDim_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x50], edi
            mov edx, dword ptr [gDim_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x54], eax
            mov eax, dword ptr [gDim_model]
            mov edx, dword ptr [eax + 8]
            mov dword ptr [edx + 0x58], esi
            mov eax, dword ptr [gDim_model]
            mov edx, dword ptr [eax + 8]
            mov dword ptr [edx + 0x78], edi
            mov eax, dword ptr [gDim_model]
            mov edx, dword ptr [eax + 8]
            mov dword ptr [edx + 0x7c], ecx
            mov eax, dword ptr [gDim_model]
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [ecx + 0x80], esi
            mov edx, dword ptr [gDim_material]
            mov dword ptr [edx + 8], ebx
            mov eax, dword ptr [gDim_material]
            mov dword ptr [eax + 0x20], 0x2800
            mov eax, dword ptr [gDim_model]
            or word ptr [eax + 0x20], bp
            mov ecx, dword ptr [gDim_material]
            mov dword ptr [ecx + 0x58], 0x6569c8
            mov edx, dword ptr [gDim_model]
            push edx
            call BrModelAdd
            mov eax, dword ptr [gDim_material]
            add esp, 4
            push eax
            call BrMaterialAdd
            mov ecx, dword ptr [gPrat_actor]
            add esp, 4
            mov dword ptr [ecx + 0x14], 0x656e8c
            mov edx, dword ptr [gPrat_actor]
            mov eax, dword ptr [gPrat_model]
            mov dword ptr [edx + 0x18], eax
            mov edx, dword ptr [gPrat_actor]
            mov ecx, dword ptr [gPrat_material]
            mov dword ptr [edx + 0x1c], ecx
            mov eax, dword ptr [gPrat_model]
            mov ecx, dword ptr [eax + 0xc]
            mov word ptr [ecx], bx
            mov edx, dword ptr [gPrat_model]
            mov eax, dword ptr [edx + 0xc]
            mov word ptr [eax + 2], 1
            mov ecx, dword ptr [gPrat_model]
            mov edx, dword ptr [ecx + 0xc]
            mov word ptr [edx + 4], bp
            mov eax, dword ptr [gPrat_model]
            mov ecx, dword ptr [eax + 0xc]
            mov word ptr [ecx + 0x28], bp
            mov edx, dword ptr [gPrat_model]
            mov eax, dword ptr [edx + 0xc]
            mov word ptr [eax + 0x2a], 3
            mov ecx, dword ptr [gPrat_model]
            mov edx, dword ptr [ecx + 0xc]
            mov word ptr [edx + 0x2c], bx
            mov eax, dword ptr [gPrat_model]
            mov ecx, dword ptr [eax + 8]
            mov eax, 0xc1a00000
            mov dword ptr [ecx], 0x43160000
            mov edx, dword ptr [gPrat_model]
            mov ecx, dword ptr [edx + 8]
            mov dword ptr [ecx + 4], eax
            mov edx, dword ptr [gPrat_model]
            mov ecx, dword ptr [edx + 8]
            mov dword ptr [ecx + 8], esi
            mov edx, dword ptr [gPrat_model]
            mov ecx, dword ptr [edx + 8]
            mov dword ptr [ecx + 0x28], 0x43160000
            mov edx, dword ptr [gPrat_model]
            mov ecx, 0xc2c80000
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x2c], ecx
            mov edx, dword ptr [gPrat_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x30], esi
            mov edx, dword ptr [gPrat_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x50], edi
            mov edx, dword ptr [gPrat_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x54], ecx
            mov ecx, dword ptr [gPrat_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x58], esi
            mov ecx, dword ptr [gPrat_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x78], edi
            mov ecx, dword ptr [gPrat_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x7c], eax
            mov eax, dword ptr [gPrat_model]
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [ecx + 0x80], esi
            mov edx, dword ptr [gPrat_material]
            mov dword ptr [edx + 8], 0xffffff
            mov eax, dword ptr [gPrat_material]
            mov dword ptr [eax + 0x20], 0x2800
            mov eax, dword ptr [gPrat_model]
            or word ptr [eax + 0x20], bp
            mov ecx, dword ptr [gPrat_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0xc], ebx
            mov eax, dword ptr [gPrat_model]
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [ecx + 0x10], ebx
            mov edx, dword ptr [gPrat_model]
            mov eax, dword ptr [edx + 8]
            mov dword ptr [eax + 0x34], ebx
            mov ecx, dword ptr [gPrat_model]
            mov eax, 0x3f800000
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x38], eax
            mov ecx, dword ptr [gPrat_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x5c], eax
            mov ecx, dword ptr [gPrat_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x60], eax
            mov ecx, dword ptr [gPrat_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x84], eax
            mov eax, dword ptr [gPrat_model]
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [ecx + 0x88], ebx
            mov edx, dword ptr [gPrat_model]
            push edx
            call BrModelAdd
            mov eax, dword ptr [gPrat_material]
            add esp, 4
            push eax
            call BrMaterialAdd
            mov ecx, dword ptr [gHeadup_actor]
            add esp, 4
            mov dword ptr [ecx + 0x14], 0x656e7c
            mov edx, dword ptr [gHeadup_actor]
            mov eax, dword ptr [gHeadup_model]
            mov dword ptr [edx + 0x18], eax
            mov edx, dword ptr [gHeadup_actor]
            mov ecx, dword ptr [gHeadup_material]
            mov dword ptr [edx + 0x1c], ecx
            mov eax, dword ptr [gHeadup_material]
            mov dword ptr [eax + 8], 0x40e4a
            mov ecx, dword ptr [gHeadup_material]
            mov dword ptr [ecx + 0x20], 0x2800
            mov edx, dword ptr [gHeadup_material]
            mov dword ptr [edx + 0x58], 0x6569e0
            mov eax, dword ptr [gHeadup_model]
            or word ptr [eax + 0x20], bp
            mov ecx, dword ptr [gHeadup_dim_w]
            fild dword ptr [gHeadup_dim_w]
            fstp dword ptr [esp + 0x14]
            call HighResHeadupWidth
            mov dword ptr [esp + 0x18], eax
            mov ecx, dword ptr [gHeadup_dim_h]
            fild dword ptr [esp + 0x18]
            fdivr dword ptr [esp + 0x14]
            fstp dword ptr [esp + 0x18]
            fild dword ptr [gHeadup_dim_h]
            fstp dword ptr [esp + 0x10]
            call HighResHeadupHeight
            mov dword ptr [esp + 0x14], eax
            mov eax, dword ptr [gHeadup_model]
            fild dword ptr [esp + 0x14]
            mov ecx, dword ptr [eax + 8]
            fdivr dword ptr [esp + 0x10]
            mov dword ptr [ecx + 0xc], ebx
            mov edx, dword ptr [gHeadup_model]
            mov eax, dword ptr [edx + 8]
            mov dword ptr [eax + 0x10], ebx
            mov ecx, dword ptr [gHeadup_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x34], ebx
            mov eax, dword ptr [gHeadup_model]
            mov ecx, dword ptr [eax + 8]
            fst dword ptr [ecx + 0x38]
            mov edx, dword ptr [gHeadup_model]
            mov ecx, dword ptr [esp + 0x18]
            mov eax, dword ptr [edx + 8]
            mov dword ptr [eax + 0x5c], ecx
            mov edx, dword ptr [gHeadup_model]
            mov eax, dword ptr [edx + 8]
            fstp dword ptr [eax + 0x60]
            mov ecx, dword ptr [gHeadup_model]
            mov eax, dword ptr [esp + 0x18]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x84], eax
            mov ecx, dword ptr [gHeadup_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x88], ebx
            mov eax, dword ptr [gHeadup_model]
            push eax
            call BrModelAdd
            mov ecx, dword ptr [gHeadup_material]
            add esp, 4
            push ecx
            call BrMaterialAdd
            mov eax, dword ptr [gHeadup_dim_h]
            add esp, 4
            cdq
            sub eax, edx
            mov edx, dword ptr [gHeadup_dim_y]
            sar eax, 1
            neg edx
            sub edx, eax
            mov eax, dword ptr [gHeadup_dim_x]
            push esi
            mov dword ptr [esp + 0x14], edx
            fild dword ptr [esp + 0x14]
            push ecx
            mov ecx, dword ptr [gHeadup_dim_w]
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            lea edx, [eax + ecx + 0xa]
            mov eax, dword ptr [gHeadup_actor]
            mov dword ptr [esp + 0x18], edx
            push ecx
            fild dword ptr [esp + 0x1c]
            add eax, 0x2c
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push eax
            call BrMatrix34Translate
            mov ecx, dword ptr [gHeadup2_actor]
            add esp, 0x10
            mov dword ptr [ecx + 0x14], 0x656e6c
            mov edx, dword ptr [gHeadup2_actor]
            mov eax, dword ptr [gHeadup2_model]
            mov dword ptr [edx + 0x18], eax
            mov edx, dword ptr [gHeadup2_actor]
            mov ecx, dword ptr [gHeadup2_material]
            mov dword ptr [edx + 0x1c], ecx
            mov eax, dword ptr [gHeadup2_model]
            mov ecx, dword ptr [eax + 0xc]
            mov word ptr [ecx], bx
            mov edx, dword ptr [gHeadup2_model]
            mov eax, dword ptr [edx + 0xc]
            mov word ptr [eax + 2], 1
            mov ecx, dword ptr [gHeadup2_model]
            mov edx, dword ptr [ecx + 0xc]
            mov word ptr [edx + 4], bp
            mov eax, dword ptr [gHeadup2_model]
            mov ecx, dword ptr [eax + 0xc]
            mov word ptr [ecx + 0x28], bp
            mov edx, dword ptr [gHeadup2_model]
            mov eax, dword ptr [edx + 0xc]
            mov word ptr [eax + 0x2a], 3
            mov ecx, dword ptr [gHeadup2_model]
            mov edx, dword ptr [ecx + 0xc]
            mov word ptr [edx + 0x2c], bx
            mov eax, dword ptr [gHeadup2_model]
            mov ecx, dword ptr [eax + 8]
            mov eax, 0xc1a00000
            mov dword ptr [ecx], 0x43160000
            mov edx, dword ptr [gHeadup2_model]
            mov ecx, dword ptr [edx + 8]
            mov dword ptr [ecx + 4], eax
            mov edx, dword ptr [gHeadup2_model]
            mov ecx, dword ptr [edx + 8]
            mov dword ptr [ecx + 8], esi
            mov edx, dword ptr [gHeadup2_model]
            mov ecx, dword ptr [edx + 8]
            mov dword ptr [ecx + 0x28], 0x43160000
            mov edx, dword ptr [gHeadup2_model]
            mov ecx, 0xc2c80000
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x2c], ecx
            mov edx, dword ptr [gHeadup2_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x30], esi
            mov edx, dword ptr [gHeadup2_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x50], edi
            mov edx, dword ptr [gHeadup2_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x54], ecx
            mov ecx, dword ptr [gHeadup2_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x58], esi
            mov ecx, dword ptr [gHeadup2_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x78], edi
            mov ecx, dword ptr [gHeadup2_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x7c], eax
            mov eax, dword ptr [gHeadup2_model]
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [ecx + 0x80], esi
            mov edx, dword ptr [gHeadup2_material]
            mov dword ptr [edx + 8], 0x40e4a
            mov eax, dword ptr [gHeadup2_material]
            mov dword ptr [eax + 0x20], 0x2800
            mov ecx, dword ptr [gHeadup2_material]
            mov dword ptr [ecx + 0x58], 0x6569e0
            mov eax, dword ptr [gHeadup2_model]
            or word ptr [eax + 0x20], bp
            mov ecx, dword ptr [gHeadup2_dim_w]
            fild dword ptr [gHeadup2_dim_w]
            fstp dword ptr [esp + 0x14]
            call HighResHeadupWidth
            mov dword ptr [esp + 0x10], eax
            mov ecx, dword ptr [gHeadup2_dim_h]
            fild dword ptr [esp + 0x10]
            fdivr dword ptr [esp + 0x14]
            fstp dword ptr [esp + 0x18]
            fild dword ptr [gHeadup2_dim_h]
            fstp dword ptr [esp + 0x14]
            call HighResHeadupHeight
            mov dword ptr [esp + 0x10], eax
            mov edx, dword ptr [gHeadup2_model]
            fild dword ptr [esp + 0x10]
            mov eax, dword ptr [edx + 8]
            fdivr dword ptr [esp + 0x14]
            mov dword ptr [eax + 0xc], ebx
            mov ecx, dword ptr [gHeadup2_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x10], ebx
            mov eax, dword ptr [gHeadup2_model]
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [ecx + 0x34], ebx
            mov edx, dword ptr [gHeadup2_model]
            mov eax, dword ptr [edx + 8]
            fst dword ptr [eax + 0x38]
            mov ecx, dword ptr [gHeadup2_model]
            mov eax, dword ptr [esp + 0x18]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x5c], eax
            mov ecx, dword ptr [gHeadup2_model]
            mov edx, dword ptr [ecx + 8]
            fstp dword ptr [edx + 0x60]
            mov eax, dword ptr [gHeadup2_model]
            mov edx, dword ptr [esp + 0x18]
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [ecx + 0x84], edx
            mov eax, dword ptr [gHeadup2_model]
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [ecx + 0x88], ebx
            mov edx, dword ptr [gHeadup2_model]
            push edx
            call BrModelAdd
            mov eax, dword ptr [gHeadup2_material]
            add esp, 4
            push eax
            call BrMaterialAdd
            mov ecx, dword ptr [gPowerupHUD_actor]
            add esp, 4
            mov dword ptr [ecx + 0x14], 0x656e58
            mov edx, dword ptr [gPowerupHUD_actor]
            mov eax, dword ptr [gPowerupHUD_model]
            mov dword ptr [edx + 0x18], eax
            mov edx, dword ptr [gPowerupHUD_actor]
            mov ecx, dword ptr [gPowerupHUD_material]
            mov dword ptr [edx + 0x1c], ecx
            mov eax, dword ptr [gPowerupHUD_model]
            mov ecx, dword ptr [eax + 0xc]
            mov word ptr [ecx], bx
            mov edx, dword ptr [gPowerupHUD_model]
            mov eax, dword ptr [edx + 0xc]
            mov word ptr [eax + 2], 1
            mov ecx, dword ptr [gPowerupHUD_model]
            mov edx, dword ptr [ecx + 0xc]
            mov word ptr [edx + 4], bp
            mov eax, dword ptr [gPowerupHUD_model]
            mov ecx, dword ptr [eax + 0xc]
            mov word ptr [ecx + 0x28], bp
            mov edx, dword ptr [gPowerupHUD_model]
            mov eax, dword ptr [edx + 0xc]
            mov word ptr [eax + 0x2a], 3
            mov ecx, dword ptr [gPowerupHUD_model]
            mov edx, dword ptr [ecx + 0xc]
            mov word ptr [edx + 0x2c], bx
            mov eax, dword ptr [gPowerupHUD_model]
            mov ecx, dword ptr [eax + 8]
            mov eax, 0xc1a00000
            mov dword ptr [ecx], 0x43160000
            mov edx, dword ptr [gPowerupHUD_model]
            mov ecx, dword ptr [edx + 8]
            mov dword ptr [ecx + 4], eax
            mov edx, dword ptr [gPowerupHUD_model]
            mov ecx, dword ptr [edx + 8]
            mov dword ptr [ecx + 8], esi
            mov edx, dword ptr [gPowerupHUD_model]
            mov ecx, dword ptr [edx + 8]
            mov dword ptr [ecx + 0x28], 0x43160000
            mov edx, dword ptr [gPowerupHUD_model]
            mov ecx, 0xc2c80000
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x2c], ecx
            mov edx, dword ptr [gPowerupHUD_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x30], esi
            mov edx, dword ptr [gPowerupHUD_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x50], edi
            mov edx, dword ptr [gPowerupHUD_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x54], ecx
            mov ecx, dword ptr [gPowerupHUD_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x58], esi
            mov ecx, dword ptr [gPowerupHUD_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x78], edi
            mov ecx, dword ptr [gPowerupHUD_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x7c], eax
            mov eax, dword ptr [gPowerupHUD_model]
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [ecx + 0x80], esi
            mov edx, dword ptr [gPowerupHUD_material]
            mov dword ptr [edx + 8], 0x969696
            mov eax, dword ptr [gPowerupHUD_material]
            mov dword ptr [eax + 0x20], 0x2800
            mov eax, dword ptr [gPowerupHUD_model]
            or word ptr [eax + 0x20], bp
            mov ecx, dword ptr [gPowerupHUD_dim_w]
            fild dword ptr [gPowerupHUD_dim_w]
            fstp dword ptr [esp + 0x14]
            call HighResHeadupWidth
            mov dword ptr [esp + 0x10], eax
            mov ecx, dword ptr [gPowerupHUD_dim_h]
            fild dword ptr [esp + 0x10]
            fdivr dword ptr [esp + 0x14]
            fstp dword ptr [esp + 0x18]
            fild dword ptr [gPowerupHUD_dim_h]
            fstp dword ptr [esp + 0x14]
            call HighResHeadupHeight
            mov dword ptr [esp + 0x10], eax
            mov ecx, dword ptr [gPowerupHUD_model]
            fild dword ptr [esp + 0x10]
            mov edx, dword ptr [ecx + 8]
            fdivr dword ptr [esp + 0x14]
            mov dword ptr [edx + 0xc], ebx
            mov eax, dword ptr [gPowerupHUD_model]
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [ecx + 0x10], ebx
            mov edx, dword ptr [gPowerupHUD_model]
            mov eax, dword ptr [edx + 8]
            mov dword ptr [eax + 0x34], ebx
            mov ecx, dword ptr [gPowerupHUD_model]
            mov edx, dword ptr [ecx + 8]
            fst dword ptr [edx + 0x38]
            mov eax, dword ptr [gPowerupHUD_model]
            mov edx, dword ptr [esp + 0x18]
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [ecx + 0x5c], edx
            mov eax, dword ptr [gPowerupHUD_model]
            mov ecx, dword ptr [eax + 8]
            fstp dword ptr [ecx + 0x60]
            mov edx, dword ptr [gPowerupHUD_model]
            mov ecx, dword ptr [esp + 0x18]
            mov eax, dword ptr [edx + 8]
            mov dword ptr [eax + 0x84], ecx
            mov edx, dword ptr [gPowerupHUD_model]
            mov eax, dword ptr [edx + 8]
            mov dword ptr [eax + 0x88], ebx
            mov ecx, dword ptr [gPowerupHUD_model]
            push ecx
            call BrModelAdd
            mov edx, dword ptr [gPowerupHUD_material]
            add esp, 4
            push edx
            call BrMaterialAdd
            mov eax, dword ptr [gStatbarHUD1_actor]
            add esp, 4
            mov dword ptr [eax + 0x14], 0x656e44
            mov ecx, dword ptr [gStatbarHUD1_actor]
            mov edx, dword ptr [gStatbarHUD1_model]
            mov dword ptr [ecx + 0x18], edx
            mov ecx, dword ptr [gStatbarHUD1_actor]
            mov eax, dword ptr [gStatbarHUD1_material]
            mov dword ptr [ecx + 0x1c], eax
            mov edx, dword ptr [gStatbarHUD1_model]
            mov eax, dword ptr [edx + 0xc]
            mov word ptr [eax], bx
            mov ecx, dword ptr [gStatbarHUD1_model]
            mov edx, dword ptr [ecx + 0xc]
            mov word ptr [edx + 2], 1
            mov eax, dword ptr [gStatbarHUD1_model]
            mov ecx, dword ptr [eax + 0xc]
            mov word ptr [ecx + 4], bp
            mov edx, dword ptr [gStatbarHUD1_model]
            mov eax, dword ptr [edx + 0xc]
            mov word ptr [eax + 0x28], bp
            mov ecx, dword ptr [gStatbarHUD1_model]
            mov edx, dword ptr [ecx + 0xc]
            mov word ptr [edx + 0x2a], 3
            mov eax, dword ptr [gStatbarHUD1_model]
            mov ecx, dword ptr [eax + 0xc]
            mov word ptr [ecx + 0x2c], bx
            mov edx, dword ptr [gStatbarHUD1_model]
            mov eax, dword ptr [edx + 8]
            mov dword ptr [eax], 0x43160000
            mov ecx, dword ptr [gStatbarHUD1_model]
            mov eax, 0xc1a00000
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 4], eax
            mov ecx, dword ptr [gStatbarHUD1_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 8], esi
            mov ecx, dword ptr [gStatbarHUD1_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x28], 0x43160000
            mov ecx, dword ptr [gStatbarHUD1_model]
            mov edx, dword ptr [ecx + 8]
            mov ecx, 0xc2c80000
            mov dword ptr [edx + 0x2c], ecx
            mov edx, dword ptr [gStatbarHUD1_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x30], esi
            mov edx, dword ptr [gStatbarHUD1_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x50], edi
            mov edx, dword ptr [gStatbarHUD1_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x54], ecx
            mov ecx, dword ptr [gStatbarHUD1_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x58], esi
            mov ecx, dword ptr [gStatbarHUD1_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x78], edi
            mov ecx, dword ptr [gStatbarHUD1_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x7c], eax
            mov eax, dword ptr [gStatbarHUD1_model]
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [ecx + 0x80], esi
            mov edx, dword ptr [gStatbarHUD1_material]
            mov dword ptr [edx + 8], 0x969696
            mov eax, dword ptr [gStatbarHUD1_material]
            mov dword ptr [eax + 0x20], 0x2800
            mov eax, dword ptr [gStatbarHUD1_model]
            or word ptr [eax + 0x20], bp
            mov ecx, dword ptr [gStatbarHUD1_dim_w]
            fild dword ptr [gStatbarHUD1_dim_w]
            fstp dword ptr [esp + 0x14]
            call HighResHeadupWidth
            mov dword ptr [esp + 0x10], eax
            mov ecx, dword ptr [gStatbarHUD1_dim_h]
            fild dword ptr [esp + 0x10]
            fdivr dword ptr [esp + 0x14]
            fstp dword ptr [esp + 0x18]
            fild dword ptr [gStatbarHUD1_dim_h]
            fstp dword ptr [esp + 0x14]
            call HighResHeadupHeight
            mov dword ptr [esp + 0x10], eax
            mov ecx, dword ptr [gStatbarHUD1_model]
            fild dword ptr [esp + 0x10]
            mov edx, dword ptr [ecx + 8]
            fdivr dword ptr [esp + 0x14]
            mov dword ptr [edx + 0xc], ebx
            mov eax, dword ptr [gStatbarHUD1_model]
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [ecx + 0x10], ebx
            mov edx, dword ptr [gStatbarHUD1_model]
            mov eax, dword ptr [edx + 8]
            mov dword ptr [eax + 0x34], ebx
            mov ecx, dword ptr [gStatbarHUD1_model]
            mov edx, dword ptr [ecx + 8]
            fst dword ptr [edx + 0x38]
            mov eax, dword ptr [gStatbarHUD1_model]
            mov edx, dword ptr [esp + 0x18]
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [ecx + 0x5c], edx
            mov eax, dword ptr [gStatbarHUD1_model]
            mov ecx, dword ptr [eax + 8]
            fstp dword ptr [ecx + 0x60]
            mov edx, dword ptr [gStatbarHUD1_model]
            mov eax, dword ptr [edx + 8]
            mov ecx, dword ptr [esp + 0x18]
            mov dword ptr [eax + 0x84], ecx
            mov edx, dword ptr [gStatbarHUD1_model]
            mov eax, dword ptr [edx + 8]
            mov dword ptr [eax + 0x88], ebx
            mov ecx, dword ptr [gStatbarHUD1_model]
            push ecx
            call BrModelAdd
            mov edx, dword ptr [gStatbarHUD1_material]
            add esp, 4
            push edx
            call BrMaterialAdd
            mov eax, dword ptr [gHUDcurve_actor]
            add esp, 4
            mov dword ptr [eax + 0x14], 0x656e34
            mov ecx, dword ptr [gHUDcurve_actor]
            mov edx, dword ptr [gHUDcurve_model]
            mov dword ptr [ecx + 0x18], edx
            mov ecx, dword ptr [gHUDcurve_actor]
            mov eax, dword ptr [gHUDcurve_material]
            mov dword ptr [ecx + 0x1c], eax
            mov edx, dword ptr [gHUDcurve_model]
            mov eax, dword ptr [edx + 0xc]
            mov word ptr [eax], bx
            mov ecx, dword ptr [gHUDcurve_model]
            mov edx, dword ptr [ecx + 0xc]
            mov word ptr [edx + 2], 1
            mov eax, dword ptr [gHUDcurve_model]
            mov ecx, dword ptr [eax + 0xc]
            mov word ptr [ecx + 4], bp
            mov edx, dword ptr [gHUDcurve_model]
            mov eax, dword ptr [edx + 0xc]
            mov word ptr [eax + 0x28], bp
            mov ecx, dword ptr [gHUDcurve_model]
            mov edx, dword ptr [ecx + 0xc]
            mov word ptr [edx + 0x2a], 3
            mov eax, dword ptr [gHUDcurve_model]
            mov ecx, dword ptr [eax + 0xc]
            mov word ptr [ecx + 0x2c], bx
            mov edx, dword ptr [gHUDcurve_model]
            mov eax, dword ptr [edx + 8]
            mov dword ptr [eax], 0x43160000
            mov ecx, dword ptr [gHUDcurve_model]
            mov eax, 0xc1a00000
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 4], eax
            mov ecx, dword ptr [gHUDcurve_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 8], esi
            mov ecx, dword ptr [gHUDcurve_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x28], 0x43160000
            mov ecx, dword ptr [gHUDcurve_model]
            mov edx, dword ptr [ecx + 8]
            mov ecx, 0xc2c80000
            mov dword ptr [edx + 0x2c], ecx
            mov edx, dword ptr [gHUDcurve_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x30], esi
            mov edx, dword ptr [gHUDcurve_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x50], edi
            mov edx, dword ptr [gHUDcurve_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x54], ecx
            mov ecx, dword ptr [gHUDcurve_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x58], esi
            mov ecx, dword ptr [gHUDcurve_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x78], edi
            mov ecx, dword ptr [gHUDcurve_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x7c], eax
            mov eax, dword ptr [gHUDcurve_model]
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [ecx + 0x80], esi
            mov edx, dword ptr [gHUDcurve_material]
            mov dword ptr [edx + 8], 0x969696
            mov eax, dword ptr [gHUDcurve_material]
            mov dword ptr [eax + 0x20], 0x2800
            mov eax, dword ptr [gHUDcurve_model]
            or word ptr [eax + 0x20], bp
            mov ecx, dword ptr [gHUDcurve_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0xc], ebx
            mov eax, dword ptr [gHUDcurve_model]
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [ecx + 0x10], ebx
            mov edx, dword ptr [gHUDcurve_model]
            mov eax, dword ptr [edx + 8]
            mov dword ptr [eax + 0x34], ebx
            mov ecx, dword ptr [gHUDcurve_model]
            mov eax, 0x3f800000
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x38], eax
            mov ecx, dword ptr [gHUDcurve_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x5c], eax
            mov ecx, dword ptr [gHUDcurve_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x60], eax
            mov ecx, dword ptr [gHUDcurve_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x84], eax
            mov eax, dword ptr [gHUDcurve_model]
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [ecx + 0x88], ebx
            mov edx, dword ptr [gHUDcurve_model]
            push edx
            call BrModelAdd
            mov eax, dword ptr [gHUDcurve_material]
            add esp, 4
            push eax
            call BrMaterialAdd
            mov ecx, dword ptr [gStatbarHUD3_actor]
            add esp, 4
            mov dword ptr [ecx + 0x14], 0x656e20
            mov edx, dword ptr [gStatbarHUD3_actor]
            mov eax, dword ptr [gStatbarHUD3_model]
            mov dword ptr [edx + 0x18], eax
            mov edx, dword ptr [gStatbarHUD3_actor]
            mov ecx, dword ptr [gStatbarHUD3_material]
            mov dword ptr [edx + 0x1c], ecx
            mov eax, dword ptr [gStatbarHUD3_model]
            mov ecx, dword ptr [eax + 0xc]
            mov word ptr [ecx], bx
            mov edx, dword ptr [gStatbarHUD3_model]
            mov eax, dword ptr [edx + 0xc]
            mov word ptr [eax + 2], 1
            mov ecx, dword ptr [gStatbarHUD3_model]
            mov edx, dword ptr [ecx + 0xc]
            mov word ptr [edx + 4], bp
            mov eax, dword ptr [gStatbarHUD3_model]
            mov ecx, dword ptr [eax + 0xc]
            mov word ptr [ecx + 0x28], bp
            mov edx, dword ptr [gStatbarHUD3_model]
            mov eax, dword ptr [edx + 0xc]
            mov word ptr [eax + 0x2a], 3
            mov ecx, dword ptr [gStatbarHUD3_model]
            mov edx, dword ptr [ecx + 0xc]
            mov word ptr [edx + 0x2c], bx
            mov eax, dword ptr [gStatbarHUD3_model]
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [ecx], 0x43160000
            mov edx, dword ptr [gStatbarHUD3_model]
            mov ecx, 0xc1a00000
            mov eax, dword ptr [edx + 8]
            mov dword ptr [eax + 4], ecx
            mov edx, dword ptr [gStatbarHUD3_model]
            mov eax, dword ptr [edx + 8]
            mov dword ptr [eax + 8], esi
            mov edx, dword ptr [gStatbarHUD3_model]
            mov eax, dword ptr [edx + 8]
            mov dword ptr [eax + 0x28], 0x43160000
            mov edx, dword ptr [gStatbarHUD3_model]
            mov eax, 0xc2c80000
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x2c], eax
            mov edx, dword ptr [gStatbarHUD3_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x30], esi
            mov edx, dword ptr [gStatbarHUD3_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x50], edi
            mov edx, dword ptr [gStatbarHUD3_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x54], eax
            mov eax, dword ptr [gStatbarHUD3_model]
            mov edx, dword ptr [eax + 8]
            mov dword ptr [edx + 0x58], esi
            mov eax, dword ptr [gStatbarHUD3_model]
            mov edx, dword ptr [eax + 8]
            mov dword ptr [edx + 0x78], edi
            mov eax, dword ptr [gStatbarHUD3_model]
            mov edx, dword ptr [eax + 8]
            mov dword ptr [edx + 0x7c], ecx
            mov eax, dword ptr [gStatbarHUD3_model]
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [ecx + 0x80], esi
            mov edx, dword ptr [gStatbarHUD3_material]
            mov dword ptr [edx + 8], 0x40e4a
            mov eax, dword ptr [gStatbarHUD3_material]
            mov dword ptr [eax + 0x20], 0x2800
            mov eax, dword ptr [gStatbarHUD3_model]
            or word ptr [eax + 0x20], bp
            mov ecx, dword ptr [gStatbarHUD3_dim_w]
            fild dword ptr [gStatbarHUD3_dim_w]
            fstp dword ptr [esp + 0x14]
            call HighResHeadupWidth
            mov dword ptr [esp + 0x10], eax
            mov ecx, dword ptr [gStatbarHUD3_dim_h]
            fild dword ptr [esp + 0x10]
            fdivr dword ptr [esp + 0x14]
            fstp dword ptr [esp + 0x18]
            fild dword ptr [gStatbarHUD3_dim_h]
            fstp dword ptr [esp + 0x14]
            call HighResHeadupHeight
            mov dword ptr [esp + 0x10], eax
            mov ecx, dword ptr [gStatbarHUD3_model]
            fild dword ptr [esp + 0x10]
            mov edx, dword ptr [ecx + 8]
            fdivr dword ptr [esp + 0x14]
            mov dword ptr [edx + 0xc], ebx
            mov eax, dword ptr [gStatbarHUD3_model]
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [ecx + 0x10], ebx
            mov edx, dword ptr [gStatbarHUD3_model]
            mov eax, dword ptr [edx + 8]
            mov dword ptr [eax + 0x34], ebx
            mov ecx, dword ptr [gStatbarHUD3_model]
            mov edx, dword ptr [ecx + 8]
            fst dword ptr [edx + 0x38]
            mov eax, dword ptr [gStatbarHUD3_model]
            mov edx, dword ptr [esp + 0x18]
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [ecx + 0x5c], edx
            mov eax, dword ptr [gStatbarHUD3_model]
            mov ecx, dword ptr [eax + 8]
            fstp dword ptr [ecx + 0x60]
            mov edx, dword ptr [gStatbarHUD3_model]
            mov ecx, dword ptr [esp + 0x18]
            mov eax, dword ptr [edx + 8]
            mov dword ptr [eax + 0x84], ecx
            mov edx, dword ptr [gStatbarHUD3_model]
            mov eax, dword ptr [edx + 8]
            mov dword ptr [eax + 0x88], ebx
            mov ecx, dword ptr [gStatbarHUD3_material]
            mov dword ptr [ecx + 0x58], 0x6569e0
            mov edx, dword ptr [gStatbarHUD3_model]
            push edx
            call BrModelAdd
            mov eax, dword ptr [gStatbarHUD3_material]
            add esp, 4
            push eax
            call BrMaterialAdd
            mov ecx, dword ptr [gHUDsquare_actor]
            add esp, 4
            mov dword ptr [ecx + 0x14], 0x656e0c
            mov edx, dword ptr [gHUDsquare_actor]
            mov eax, dword ptr [gHUDsquare_model]
            mov dword ptr [edx + 0x18], eax
            mov edx, dword ptr [gHUDsquare_actor]
            mov ecx, dword ptr [gHUDsquare_material]
            mov dword ptr [edx + 0x1c], ecx
            mov eax, dword ptr [gHUDsquare_model]
            mov ecx, dword ptr [eax + 0xc]
            mov word ptr [ecx], bx
            mov edx, dword ptr [gHUDsquare_model]
            mov eax, dword ptr [edx + 0xc]
            mov word ptr [eax + 2], 1
            mov ecx, dword ptr [gHUDsquare_model]
            mov edx, dword ptr [ecx + 0xc]
            mov word ptr [edx + 4], bp
            mov eax, dword ptr [gHUDsquare_model]
            mov ecx, dword ptr [eax + 0xc]
            mov word ptr [ecx + 0x28], bp
            mov edx, dword ptr [gHUDsquare_model]
            mov eax, dword ptr [edx + 0xc]
            mov word ptr [eax + 0x2a], 3
            mov ecx, dword ptr [gHUDsquare_model]
            mov edx, dword ptr [ecx + 0xc]
            mov word ptr [edx + 0x2c], bx
            mov eax, dword ptr [gHUDsquare_model]
            mov ecx, dword ptr [eax + 8]
            mov eax, 0xc1a00000
            mov dword ptr [ecx], 0x43160000
            mov edx, dword ptr [gHUDsquare_model]
            mov ecx, dword ptr [edx + 8]
            mov dword ptr [ecx + 4], eax
            mov edx, dword ptr [gHUDsquare_model]
            mov ecx, dword ptr [edx + 8]
            mov dword ptr [ecx + 8], esi
            mov edx, dword ptr [gHUDsquare_model]
            mov ecx, dword ptr [edx + 8]
            mov dword ptr [ecx + 0x28], 0x43160000
            mov edx, dword ptr [gHUDsquare_model]
            mov ecx, 0xc2c80000
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x2c], ecx
            mov edx, dword ptr [gHUDsquare_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x30], esi
            mov edx, dword ptr [gHUDsquare_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x50], edi
            mov edx, dword ptr [gHUDsquare_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x54], ecx
            mov ecx, dword ptr [gHUDsquare_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x58], esi
            mov ecx, dword ptr [gHUDsquare_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x78], edi
            mov ecx, dword ptr [gHUDsquare_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x7c], eax
            mov eax, dword ptr [gHUDsquare_model]
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [ecx + 0x80], esi
            mov edx, dword ptr [gHUDsquare_material]
            mov dword ptr [edx + 8], 0x969696
            mov eax, dword ptr [gHUDsquare_material]
            mov dword ptr [eax + 0x20], 0x2800
            mov eax, dword ptr [gHUDsquare_model]
            or word ptr [eax + 0x20], bp
            mov ecx, dword ptr [gHUDsquare_dim_w]
            fild dword ptr [gHUDsquare_dim_w]
            fstp dword ptr [esp + 0x14]
            call HighResHeadupWidth
            mov dword ptr [esp + 0x10], eax
            mov ecx, dword ptr [gHUDsquare_dim_h]
            fild dword ptr [esp + 0x10]
            fdivr dword ptr [esp + 0x14]
            fstp dword ptr [esp + 0x18]
            fild dword ptr [gHUDsquare_dim_h]
            fstp dword ptr [esp + 0x14]
            call HighResHeadupHeight
            mov dword ptr [esp + 0x10], eax
            mov ecx, dword ptr [gHUDsquare_model]
            fild dword ptr [esp + 0x10]
            mov edx, dword ptr [ecx + 8]
            fdivr dword ptr [esp + 0x14]
            mov dword ptr [edx + 0xc], ebx
            mov eax, dword ptr [gHUDsquare_model]
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [ecx + 0x10], ebx
            mov edx, dword ptr [gHUDsquare_model]
            mov eax, dword ptr [edx + 8]
            mov dword ptr [eax + 0x34], ebx
            mov ecx, dword ptr [gHUDsquare_model]
            mov edx, dword ptr [ecx + 8]
            fst dword ptr [edx + 0x38]
            mov eax, dword ptr [gHUDsquare_model]
            mov edx, dword ptr [esp + 0x18]
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [ecx + 0x5c], edx
            mov eax, dword ptr [gHUDsquare_model]
            mov ecx, dword ptr [eax + 8]
            fstp dword ptr [ecx + 0x60]
            mov edx, dword ptr [gHUDsquare_model]
            mov ecx, dword ptr [esp + 0x18]
            mov eax, dword ptr [edx + 8]
            mov dword ptr [eax + 0x84], ecx
            mov edx, dword ptr [gHUDsquare_model]
            mov eax, dword ptr [edx + 8]
            mov dword ptr [eax + 0x88], ebx
            mov ecx, dword ptr [gHUDsquare_model]
            push ecx
            call BrModelAdd
            mov edx, dword ptr [gHUDsquare_material]
            add esp, 4
            push edx
            call BrMaterialAdd
            mov eax, dword ptr [gStatbarHUD5_actor]
            add esp, 4
            mov dword ptr [eax + 0x14], 0x656df8
            mov ecx, dword ptr [gStatbarHUD5_actor]
            mov edx, dword ptr [gStatbarHUD5_model]
            mov dword ptr [ecx + 0x18], edx
            mov ecx, dword ptr [gStatbarHUD5_actor]
            mov eax, dword ptr [gStatbarHUD5_material]
            mov dword ptr [ecx + 0x1c], eax
            mov edx, dword ptr [gStatbarHUD5_model]
            mov eax, dword ptr [edx + 0xc]
            mov word ptr [eax], bx
            mov ecx, dword ptr [gStatbarHUD5_model]
            mov edx, dword ptr [ecx + 0xc]
            mov word ptr [edx + 2], 1
            mov eax, dword ptr [gStatbarHUD5_model]
            mov ecx, dword ptr [eax + 0xc]
            mov word ptr [ecx + 4], bp
            mov edx, dword ptr [gStatbarHUD5_model]
            mov eax, dword ptr [edx + 0xc]
            mov word ptr [eax + 0x28], bp
            mov ecx, dword ptr [gStatbarHUD5_model]
            mov edx, dword ptr [ecx + 0xc]
            mov word ptr [edx + 0x2a], 3
            mov eax, dword ptr [gStatbarHUD5_model]
            mov ecx, dword ptr [eax + 0xc]
            mov word ptr [ecx + 0x2c], bx
            mov edx, dword ptr [gStatbarHUD5_model]
            mov eax, dword ptr [edx + 8]
            mov dword ptr [eax], 0x43160000
            mov ecx, dword ptr [gStatbarHUD5_model]
            mov eax, 0xc1a00000
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 4], eax
            mov ecx, dword ptr [gStatbarHUD5_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 8], esi
            mov ecx, dword ptr [gStatbarHUD5_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x28], 0x43160000
            mov ecx, dword ptr [gStatbarHUD5_model]
            mov edx, dword ptr [ecx + 8]
            mov ecx, 0xc2c80000
            mov dword ptr [edx + 0x2c], ecx
            mov edx, dword ptr [gStatbarHUD5_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x30], esi
            mov edx, dword ptr [gStatbarHUD5_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x50], edi
            mov edx, dword ptr [gStatbarHUD5_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x54], ecx
            mov ecx, dword ptr [gStatbarHUD5_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x58], esi
            mov ecx, dword ptr [gStatbarHUD5_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x78], edi
            mov ecx, dword ptr [gStatbarHUD5_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x7c], eax
            mov eax, dword ptr [gStatbarHUD5_model]
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [ecx + 0x80], esi
            mov edx, dword ptr [gStatbarHUD5_material]
            mov dword ptr [edx + 8], 0x969696
            mov eax, dword ptr [gStatbarHUD5_material]
            mov dword ptr [eax + 0x20], 0x2800
            mov eax, dword ptr [gStatbarHUD5_model]
            or word ptr [eax + 0x20], bp
            mov ecx, dword ptr [gStatbarHUD5_dim_w]
            fild dword ptr [gStatbarHUD5_dim_w]
            fstp dword ptr [esp + 0x14]
            call HighResHeadupWidth
            mov dword ptr [esp + 0x10], eax
            mov ecx, dword ptr [gStatbarHUD5_dim_h]
            fild dword ptr [esp + 0x10]
            fdivr dword ptr [esp + 0x14]
            fstp dword ptr [esp + 0x18]
            fild dword ptr [gStatbarHUD5_dim_h]
            fstp dword ptr [esp + 0x14]
            call HighResHeadupHeight
            mov dword ptr [esp + 0x10], eax
            mov ecx, dword ptr [gStatbarHUD5_model]
            fild dword ptr [esp + 0x10]
            mov edx, dword ptr [ecx + 8]
            fdivr dword ptr [esp + 0x14]
            mov dword ptr [edx + 0xc], ebx
            mov eax, dword ptr [gStatbarHUD5_model]
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [ecx + 0x10], ebx
            mov edx, dword ptr [gStatbarHUD5_model]
            mov eax, dword ptr [edx + 8]
            mov dword ptr [eax + 0x34], ebx
            mov ecx, dword ptr [gStatbarHUD5_model]
            mov edx, dword ptr [ecx + 8]
            fst dword ptr [edx + 0x38]
            mov eax, dword ptr [gStatbarHUD5_model]
            mov edx, dword ptr [esp + 0x18]
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [ecx + 0x5c], edx
            mov eax, dword ptr [gStatbarHUD5_model]
            mov ecx, dword ptr [eax + 8]
            fstp dword ptr [ecx + 0x60]
            mov edx, dword ptr [gStatbarHUD5_model]
            mov ecx, dword ptr [esp + 0x18]
            mov eax, dword ptr [edx + 8]
            mov dword ptr [eax + 0x84], ecx
            mov edx, dword ptr [gStatbarHUD5_model]
            mov eax, dword ptr [edx + 8]
            mov dword ptr [eax + 0x88], ebx
            mov ecx, dword ptr [gStatbarHUD5_model]
            push ecx
            call BrModelAdd
            mov edx, dword ptr [gStatbarHUD5_material]
            add esp, 4
            push edx
            call BrMaterialAdd
            mov eax, dword ptr [gTimerLeftHUD_actor]
            add esp, 4
            mov dword ptr [eax + 0x14], 0x656de4
            mov ecx, dword ptr [gTimerLeftHUD_actor]
            mov edx, dword ptr [gTimerLeftHUD_model]
            mov dword ptr [ecx + 0x18], edx
            mov ecx, dword ptr [gTimerLeftHUD_actor]
            mov eax, dword ptr [gTimerLeftHUD_material]
            mov dword ptr [ecx + 0x1c], eax
            mov edx, dword ptr [gTimerLeftHUD_model]
            mov eax, dword ptr [edx + 0xc]
            mov word ptr [eax], bx
            mov ecx, dword ptr [gTimerLeftHUD_model]
            mov edx, dword ptr [ecx + 0xc]
            mov word ptr [edx + 2], 1
            mov eax, dword ptr [gTimerLeftHUD_model]
            mov ecx, dword ptr [eax + 0xc]
            mov word ptr [ecx + 4], bp
            mov edx, dword ptr [gTimerLeftHUD_model]
            mov eax, dword ptr [edx + 0xc]
            mov word ptr [eax + 0x28], bp
            mov ecx, dword ptr [gTimerLeftHUD_model]
            mov edx, dword ptr [ecx + 0xc]
            mov word ptr [edx + 0x2a], 3
            mov eax, dword ptr [gTimerLeftHUD_model]
            mov ecx, dword ptr [eax + 0xc]
            mov word ptr [ecx + 0x2c], bx
            mov edx, dword ptr [gTimerLeftHUD_model]
            mov eax, dword ptr [edx + 8]
            mov dword ptr [eax], 0x43160000
            mov ecx, dword ptr [gTimerLeftHUD_model]
            mov eax, 0xc1a00000
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 4], eax
            mov ecx, dword ptr [gTimerLeftHUD_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 8], esi
            mov ecx, dword ptr [gTimerLeftHUD_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x28], 0x43160000
            mov ecx, dword ptr [gTimerLeftHUD_model]
            mov edx, dword ptr [ecx + 8]
            mov ecx, 0xc2c80000
            mov dword ptr [edx + 0x2c], ecx
            mov edx, dword ptr [gTimerLeftHUD_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x30], esi
            mov edx, dword ptr [gTimerLeftHUD_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x50], edi
            mov edx, dword ptr [gTimerLeftHUD_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x54], ecx
            mov ecx, dword ptr [gTimerLeftHUD_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x58], esi
            mov ecx, dword ptr [gTimerLeftHUD_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x78], edi
            mov ecx, dword ptr [gTimerLeftHUD_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x7c], eax
            mov eax, dword ptr [gTimerLeftHUD_model]
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [ecx + 0x80], esi
            mov edx, dword ptr [gTimerLeftHUD_material]
            mov dword ptr [edx + 8], 0x969696
            mov eax, dword ptr [gTimerLeftHUD_material]
            mov dword ptr [eax + 0x20], 0x2800
            mov eax, dword ptr [gTimerLeftHUD_model]
            or word ptr [eax + 0x20], bp
            mov ecx, dword ptr [gTimerLeftHUD_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0xc], ebx
            mov eax, dword ptr [gTimerLeftHUD_model]
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [ecx + 0x10], ebx
            mov edx, dword ptr [gTimerLeftHUD_model]
            mov eax, dword ptr [edx + 8]
            mov dword ptr [eax + 0x34], ebx
            mov ecx, dword ptr [gTimerLeftHUD_model]
            mov eax, 0x3f800000
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x38], eax
            mov ecx, dword ptr [gTimerLeftHUD_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x5c], eax
            mov ecx, dword ptr [gTimerLeftHUD_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x60], eax
            mov ecx, dword ptr [gTimerLeftHUD_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x84], eax
            mov eax, dword ptr [gTimerLeftHUD_model]
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [ecx + 0x88], ebx
            mov edx, dword ptr [gTimerLeftHUD_model]
            push edx
            call BrModelAdd
            mov eax, dword ptr [gTimerLeftHUD_material]
            add esp, 4
            push eax
            call BrMaterialAdd
            mov ecx, dword ptr [gTimerRightHUD_actor]
            add esp, 4
            mov dword ptr [ecx + 0x14], 0x656dcc
            mov edx, dword ptr [gTimerRightHUD_actor]
            mov eax, dword ptr [gTimerRightHUD_model]
            mov dword ptr [edx + 0x18], eax
            mov edx, dword ptr [gTimerRightHUD_actor]
            mov ecx, dword ptr [gTimerRightHUD_material]
            mov dword ptr [edx + 0x1c], ecx
            mov eax, dword ptr [gTimerRightHUD_model]
            mov ecx, dword ptr [eax + 0xc]
            mov word ptr [ecx], bx
            mov edx, dword ptr [gTimerRightHUD_model]
            mov eax, dword ptr [edx + 0xc]
            mov word ptr [eax + 2], 1
            mov ecx, dword ptr [gTimerRightHUD_model]
            mov edx, dword ptr [ecx + 0xc]
            mov word ptr [edx + 4], bp
            mov eax, dword ptr [gTimerRightHUD_model]
            mov ecx, dword ptr [eax + 0xc]
            mov word ptr [ecx + 0x28], bp
            mov edx, dword ptr [gTimerRightHUD_model]
            mov eax, dword ptr [edx + 0xc]
            mov word ptr [eax + 0x2a], 3
            mov ecx, dword ptr [gTimerRightHUD_model]
            mov edx, dword ptr [ecx + 0xc]
            mov word ptr [edx + 0x2c], bx
            mov eax, dword ptr [gTimerRightHUD_model]
            mov ecx, dword ptr [eax + 8]
            mov eax, 0xc1a00000
            mov dword ptr [ecx], 0x43160000
            mov edx, dword ptr [gTimerRightHUD_model]
            mov ecx, dword ptr [edx + 8]
            mov dword ptr [ecx + 4], eax
            mov edx, dword ptr [gTimerRightHUD_model]
            mov ecx, dword ptr [edx + 8]
            mov dword ptr [ecx + 8], esi
            mov edx, dword ptr [gTimerRightHUD_model]
            mov ecx, dword ptr [edx + 8]
            mov dword ptr [ecx + 0x28], 0x43160000
            mov edx, dword ptr [gTimerRightHUD_model]
            mov ecx, 0xc2c80000
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x2c], ecx
            mov edx, dword ptr [gTimerRightHUD_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x30], esi
            mov edx, dword ptr [gTimerRightHUD_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x50], edi
            mov edx, dword ptr [gTimerRightHUD_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x54], ecx
            mov ecx, dword ptr [gTimerRightHUD_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x58], esi
            mov ecx, dword ptr [gTimerRightHUD_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x78], edi
            mov ecx, dword ptr [gTimerRightHUD_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x7c], eax
            mov eax, dword ptr [gTimerRightHUD_model]
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [ecx + 0x80], esi
            mov edx, dword ptr [gTimerRightHUD_material]
            mov dword ptr [edx + 8], 0x969696
            mov eax, dword ptr [gTimerRightHUD_material]
            mov dword ptr [eax + 0x20], 0x2800
            mov eax, dword ptr [gTimerRightHUD_model]
            or word ptr [eax + 0x20], bp
            mov ecx, dword ptr [gTimerRightHUD_dim_w]
            fild dword ptr [gTimerRightHUD_dim_w]
            fstp dword ptr [esp + 0x14]
            call HighResHeadupWidth
            mov dword ptr [esp + 0x10], eax
            mov ecx, dword ptr [gTimerRightHUD_dim_h]
            fild dword ptr [esp + 0x10]
            fdivr dword ptr [esp + 0x14]
            fstp dword ptr [esp + 0x18]
            fild dword ptr [gTimerRightHUD_dim_h]
            fstp dword ptr [esp + 0x14]
            call HighResHeadupHeight
            mov dword ptr [esp + 0x10], eax
            mov ecx, dword ptr [gTimerRightHUD_model]
            fild dword ptr [esp + 0x10]
            mov edx, dword ptr [ecx + 8]
            fdivr dword ptr [esp + 0x14]
            mov dword ptr [edx + 0xc], ebx
            mov eax, dword ptr [gTimerRightHUD_model]
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [ecx + 0x10], ebx
            mov edx, dword ptr [gTimerRightHUD_model]
            mov eax, dword ptr [edx + 8]
            mov dword ptr [eax + 0x34], ebx
            mov ecx, dword ptr [gTimerRightHUD_model]
            mov edx, dword ptr [ecx + 8]
            fst dword ptr [edx + 0x38]
            mov eax, dword ptr [gTimerRightHUD_model]
            mov edx, dword ptr [esp + 0x18]
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [ecx + 0x5c], edx
            mov eax, dword ptr [gTimerRightHUD_model]
            mov ecx, dword ptr [eax + 8]
            fstp dword ptr [ecx + 0x60]
            mov edx, dword ptr [gTimerRightHUD_model]
            mov ecx, dword ptr [esp + 0x18]
            mov eax, dword ptr [edx + 8]
            mov dword ptr [eax + 0x84], ecx
            mov edx, dword ptr [gTimerRightHUD_model]
            mov eax, dword ptr [edx + 8]
            mov dword ptr [eax + 0x88], ebx
            mov ecx, dword ptr [gTimerRightHUD_model]
            push ecx
            call BrModelAdd
            mov edx, dword ptr [gTimerRightHUD_material]
            add esp, 4
            push edx
            call BrMaterialAdd
            mov eax, dword ptr [gStatbarRightHUD_actor]
            add esp, 4
            mov dword ptr [eax + 0x14], 0x656db4
            mov ecx, dword ptr [gStatbarRightHUD_actor]
            mov edx, dword ptr [gStatbarRightHUD_model]
            mov dword ptr [ecx + 0x18], edx
            mov ecx, dword ptr [gStatbarRightHUD_actor]
            mov eax, dword ptr [gStatbarRightHUD_material]
            mov dword ptr [ecx + 0x1c], eax
            mov edx, dword ptr [gStatbarRightHUD_model]
            mov eax, dword ptr [edx + 0xc]
            mov word ptr [eax], bx
            mov ecx, dword ptr [gStatbarRightHUD_model]
            mov edx, dword ptr [ecx + 0xc]
            mov word ptr [edx + 2], 1
            mov eax, dword ptr [gStatbarRightHUD_model]
            mov ecx, dword ptr [eax + 0xc]
            mov word ptr [ecx + 4], bp
            mov edx, dword ptr [gStatbarRightHUD_model]
            mov eax, dword ptr [edx + 0xc]
            mov word ptr [eax + 0x28], bp
            mov ecx, dword ptr [gStatbarRightHUD_model]
            mov edx, dword ptr [ecx + 0xc]
            mov word ptr [edx + 0x2a], 3
            mov eax, dword ptr [gStatbarRightHUD_model]
            mov ecx, dword ptr [eax + 0xc]
            mov word ptr [ecx + 0x2c], bx
            mov edx, dword ptr [gStatbarRightHUD_model]
            mov eax, dword ptr [edx + 8]
            mov dword ptr [eax], 0x43160000
            mov ecx, dword ptr [gStatbarRightHUD_model]
            mov edx, dword ptr [ecx + 8]
            mov ecx, 0xc1a00000
            mov dword ptr [edx + 4], ecx
            mov eax, dword ptr [gStatbarRightHUD_model]
            mov edx, dword ptr [eax + 8]
            mov dword ptr [edx + 8], esi
            mov eax, dword ptr [gStatbarRightHUD_model]
            mov edx, dword ptr [eax + 8]
            mov dword ptr [edx + 0x28], 0x43160000
            mov eax, dword ptr [gStatbarRightHUD_model]
            mov edx, dword ptr [eax + 8]
            mov eax, 0xc2c80000
            mov dword ptr [edx + 0x2c], eax
            mov edx, dword ptr [gStatbarRightHUD_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x30], esi
            mov edx, dword ptr [gStatbarRightHUD_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x50], edi
            mov edx, dword ptr [gStatbarRightHUD_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x54], eax
            mov eax, dword ptr [gStatbarRightHUD_model]
            mov edx, dword ptr [eax + 8]
            mov dword ptr [edx + 0x58], esi
            mov eax, dword ptr [gStatbarRightHUD_model]
            mov edx, dword ptr [eax + 8]
            mov dword ptr [edx + 0x78], edi
            mov eax, dword ptr [gStatbarRightHUD_model]
            mov edx, dword ptr [eax + 8]
            mov dword ptr [edx + 0x7c], ecx
            mov eax, dword ptr [gStatbarRightHUD_model]
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [ecx + 0x80], esi
            mov edx, dword ptr [gStatbarRightHUD_material]
            mov dword ptr [edx + 8], 0x40e4a
            mov eax, dword ptr [gStatbarRightHUD_material]
            mov dword ptr [eax + 0x20], 0x2800
            mov eax, dword ptr [gStatbarRightHUD_model]
            or word ptr [eax + 0x20], bp
            mov ecx, dword ptr [gStatbarRightHUD_material]
            mov dword ptr [ecx + 0x58], 0x6569e0
            mov edx, dword ptr [gStatbarRightHUD_model]
            push edx
            call BrModelAdd
            mov eax, dword ptr [gStatbarRightHUD_material]
            add esp, 4
            push eax
            call BrMaterialAdd
            mov ecx, dword ptr [gMapHUD_actor]
            add esp, 4
            mov dword ptr [ecx + 0x14], 0x656da4
            mov edx, dword ptr [gMapHUD_actor]
            mov eax, dword ptr [gMapHUD_model]
            mov dword ptr [edx + 0x18], eax
            mov edx, dword ptr [gMapHUD_actor]
            mov ecx, dword ptr [gMapHUD_material]
            mov dword ptr [edx + 0x1c], ecx
            mov eax, dword ptr [gMapHUD_model]
            mov ecx, dword ptr [eax + 0xc]
            mov word ptr [ecx], bx
            mov edx, dword ptr [gMapHUD_model]
            mov eax, dword ptr [edx + 0xc]
            mov word ptr [eax + 2], 1
            mov ecx, dword ptr [gMapHUD_model]
            mov edx, dword ptr [ecx + 0xc]
            mov word ptr [edx + 4], bp
            mov eax, dword ptr [gMapHUD_model]
            mov ecx, dword ptr [eax + 0xc]
            mov word ptr [ecx + 0x28], bp
            mov edx, dword ptr [gMapHUD_model]
            mov eax, dword ptr [edx + 0xc]
            mov word ptr [eax + 0x2a], 3
            mov ecx, dword ptr [gMapHUD_model]
            mov edx, dword ptr [ecx + 0xc]
            mov word ptr [edx + 0x2c], bx
            mov eax, dword ptr [gMapHUD_model]
            mov ecx, dword ptr [eax + 8]
            mov eax, 0xc1a00000
            mov dword ptr [ecx], 0x43160000
            mov edx, dword ptr [gMapHUD_model]
            mov ecx, dword ptr [edx + 8]
            mov dword ptr [ecx + 4], eax
            mov edx, dword ptr [gMapHUD_model]
            mov ecx, dword ptr [edx + 8]
            mov dword ptr [ecx + 8], esi
            mov edx, dword ptr [gMapHUD_model]
            mov ecx, dword ptr [edx + 8]
            mov dword ptr [ecx + 0x28], 0x43160000
            mov edx, dword ptr [gMapHUD_model]
            mov ecx, 0xc2c80000
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x2c], ecx
            mov edx, dword ptr [gMapHUD_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x30], esi
            mov edx, dword ptr [gMapHUD_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x50], edi
            mov edx, dword ptr [gMapHUD_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x54], ecx
            mov ecx, dword ptr [gMapHUD_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x58], esi
            mov ecx, dword ptr [gMapHUD_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x78], edi
            mov ecx, dword ptr [gMapHUD_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x7c], eax
            mov eax, dword ptr [gMapHUD_model]
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [ecx + 0x80], esi
            mov edx, dword ptr [gMapHUD_material]
            mov dword ptr [edx + 8], 0x969696
            mov eax, dword ptr [gMapHUD_material]
            mov dword ptr [eax + 0x20], 0x2800
            mov eax, dword ptr [gMapHUD_model]
            or word ptr [eax + 0x20], bp
            mov ecx, dword ptr [gMapHUD_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0xc], ebx
            mov eax, dword ptr [gMapHUD_model]
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [ecx + 0x10], ebx
            mov edx, dword ptr [gMapHUD_model]
            mov eax, dword ptr [edx + 8]
            mov dword ptr [eax + 0x34], ebx
            mov ecx, dword ptr [gMapHUD_model]
            mov eax, 0x3f800000
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x38], eax
            mov ecx, dword ptr [gMapHUD_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x5c], eax
            mov ecx, dword ptr [gMapHUD_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x60], eax
            mov ecx, dword ptr [gMapHUD_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x84], eax
            mov eax, dword ptr [gMapHUD_model]
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [ecx + 0x88], ebx
            mov edx, dword ptr [gMapHUD_model]
            push edx
            call BrModelAdd
            mov eax, dword ptr [gMapHUD_material]
            add esp, 4
            push eax
            call BrMaterialAdd
            mov ecx, dword ptr [gTestFont_actor]
            add esp, 4
            mov dword ptr [ecx + 0x14], 0x656d94
            mov edx, dword ptr [gTestFont_actor]
            mov eax, dword ptr [gTestFont_model]
            mov dword ptr [edx + 0x18], eax
            mov edx, dword ptr [gTestFont_actor]
            mov ecx, dword ptr [gTestFont_material]
            mov dword ptr [edx + 0x1c], ecx
            mov eax, dword ptr [gTestFont_model]
            mov ecx, dword ptr [eax + 0xc]
            mov word ptr [ecx], bx
            mov edx, dword ptr [gTestFont_model]
            mov eax, dword ptr [edx + 0xc]
            mov word ptr [eax + 2], 1
            mov ecx, dword ptr [gTestFont_model]
            mov edx, dword ptr [ecx + 0xc]
            mov word ptr [edx + 4], bp
            mov eax, dword ptr [gTestFont_model]
            mov ecx, dword ptr [eax + 0xc]
            mov word ptr [ecx + 0x28], bp
            mov edx, dword ptr [gTestFont_model]
            mov eax, dword ptr [edx + 0xc]
            mov word ptr [eax + 0x2a], 3
            mov ecx, dword ptr [gTestFont_model]
            mov edx, dword ptr [ecx + 0xc]
            mov word ptr [edx + 0x2c], bx
            mov eax, dword ptr [gTestFont_model]
            mov ecx, dword ptr [eax + 8]
            mov eax, 0xc1a00000
            mov dword ptr [ecx], 0x43160000
            mov edx, dword ptr [gTestFont_model]
            mov ecx, dword ptr [edx + 8]
            mov dword ptr [ecx + 4], eax
            mov edx, dword ptr [gTestFont_model]
            mov ecx, dword ptr [edx + 8]
            mov dword ptr [ecx + 8], esi
            mov edx, dword ptr [gTestFont_model]
            mov ecx, dword ptr [edx + 8]
            mov dword ptr [ecx + 0x28], 0x43160000
            mov edx, dword ptr [gTestFont_model]
            mov ecx, 0xc2c80000
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x2c], ecx
            mov edx, dword ptr [gTestFont_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x30], esi
            mov edx, dword ptr [gTestFont_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x50], edi
            mov edx, dword ptr [gTestFont_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x54], ecx
            mov ecx, dword ptr [gTestFont_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x58], esi
            mov ecx, dword ptr [gTestFont_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x78], edi
            mov ecx, dword ptr [gTestFont_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x7c], eax
            mov eax, dword ptr [gTestFont_model]
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [ecx + 0x80], esi
            mov edx, dword ptr [gTestFont_material]
            mov dword ptr [edx + 8], 0x223551
            mov eax, dword ptr [gTestFont_material]
            mov dword ptr [eax + 0x20], 0x2800
            mov eax, dword ptr [gTestFont_model]
            or word ptr [eax + 0x20], bp
            mov ecx, dword ptr [gTestFont_model]
            push ecx
            call BrModelAdd
            mov edx, dword ptr [gTestFont_material]
            add esp, 4
            push edx
            call BrMaterialAdd
            mov eax, dword ptr [gArmour_actor]
            add esp, 4
            mov dword ptr [eax + 0x14], 0x656d84
            mov ecx, dword ptr [gArmour_actor]
            mov edx, dword ptr [gArmour_model]
            mov dword ptr [ecx + 0x18], edx
            mov ecx, dword ptr [gArmour_actor]
            mov eax, dword ptr [gArmour_material]
            mov dword ptr [ecx + 0x1c], eax
            mov edx, dword ptr [gArmour_model]
            mov eax, dword ptr [edx + 0xc]
            mov word ptr [eax], bx
            mov ecx, dword ptr [gArmour_model]
            mov edx, dword ptr [ecx + 0xc]
            mov word ptr [edx + 2], 1
            mov eax, dword ptr [gArmour_model]
            mov ecx, dword ptr [eax + 0xc]
            mov word ptr [ecx + 4], bp
            mov edx, dword ptr [gArmour_model]
            mov eax, dword ptr [edx + 0xc]
            mov word ptr [eax + 0x28], bp
            mov ecx, dword ptr [gArmour_model]
            mov edx, dword ptr [ecx + 0xc]
            mov word ptr [edx + 0x2a], 3
            mov eax, dword ptr [gArmour_model]
            mov ecx, dword ptr [eax + 0xc]
            mov word ptr [ecx + 0x2c], bx
            mov edx, dword ptr [gArmour_model]
            mov eax, dword ptr [edx + 8]
            mov dword ptr [eax], 0x43160000
            mov ecx, dword ptr [gArmour_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 4], 0xc1a00000
            mov eax, dword ptr [gArmour_model]
            mov ecx, dword ptr [eax + 8]
            mov eax, 0xbfc00000
            mov dword ptr [ecx + 8], eax
            mov edx, dword ptr [gArmour_model]
            mov ecx, dword ptr [edx + 8]
            mov dword ptr [ecx + 0x28], 0x43160000
            mov edx, dword ptr [gArmour_model]
            mov ecx, 0xc2c80000
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x2c], ecx
            mov edx, dword ptr [gArmour_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x30], eax
            mov edx, dword ptr [gArmour_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x50], edi
            mov edx, dword ptr [gArmour_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x54], ecx
            mov ecx, dword ptr [gArmour_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x58], eax
            mov ecx, dword ptr [gArmour_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x78], edi
            mov ecx, dword ptr [gArmour_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x7c], 0xc1a00000
            mov ecx, dword ptr [gArmour_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x80], eax
            mov eax, dword ptr [gArmour_material]
            mov dword ptr [eax + 8], 0x969696
            mov ecx, dword ptr [gArmour_material]
            mov dword ptr [ecx + 0x20], 0x2800
            mov eax, dword ptr [gArmour_model]
            or word ptr [eax + 0x20], bp
            mov edx, dword ptr [gArmour_model]
            mov eax, dword ptr [edx + 8]
            mov dword ptr [eax + 0xc], ebx
            mov ecx, dword ptr [gArmour_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x10], ebx
            mov eax, dword ptr [gArmour_model]
            mov ecx, dword ptr [eax + 8]
            mov eax, 0x3f800000
            mov dword ptr [ecx + 0x34], ebx
            mov edx, dword ptr [gArmour_model]
            mov ecx, dword ptr [edx + 8]
            mov dword ptr [ecx + 0x38], eax
            mov edx, dword ptr [gArmour_model]
            mov ecx, dword ptr [edx + 8]
            mov dword ptr [ecx + 0x5c], eax
            mov edx, dword ptr [gArmour_model]
            mov ecx, dword ptr [edx + 8]
            mov dword ptr [ecx + 0x60], eax
            mov edx, dword ptr [gArmour_model]
            mov ecx, dword ptr [edx + 8]
            mov dword ptr [ecx + 0x84], eax
            mov edx, dword ptr [gArmour_model]
            mov eax, dword ptr [edx + 8]
            mov dword ptr [eax + 0x88], ebx
            mov ecx, dword ptr [gArmour_model]
            push ecx
            call BrModelAdd
            mov edx, dword ptr [gArmour_material]
            add esp, 4
            push edx
            call BrMaterialAdd
            mov eax, dword ptr [gPower_actor]
            add esp, 4
            mov dword ptr [eax + 0x14], 0x656d74
            mov ecx, dword ptr [gPower_actor]
            mov edx, dword ptr [gPower_model]
            mov dword ptr [ecx + 0x18], edx
            mov ecx, dword ptr [gPower_actor]
            mov eax, dword ptr [gPower_material]
            mov dword ptr [ecx + 0x1c], eax
            mov edx, dword ptr [gPower_model]
            mov eax, dword ptr [edx + 0xc]
            mov word ptr [eax], bx
            mov ecx, dword ptr [gPower_model]
            mov edx, dword ptr [ecx + 0xc]
            mov word ptr [edx + 2], 1
            mov eax, dword ptr [gPower_model]
            mov ecx, dword ptr [eax + 0xc]
            mov word ptr [ecx + 4], bp
            mov edx, dword ptr [gPower_model]
            mov eax, dword ptr [edx + 0xc]
            mov word ptr [eax + 0x28], bp
            mov ecx, dword ptr [gPower_model]
            mov edx, dword ptr [ecx + 0xc]
            mov word ptr [edx + 0x2a], 3
            mov eax, dword ptr [gPower_model]
            mov ecx, dword ptr [eax + 0xc]
            mov word ptr [ecx + 0x2c], bx
            mov edx, dword ptr [gPower_model]
            mov eax, dword ptr [edx + 8]
            mov dword ptr [eax], 0x43160000
            mov ecx, dword ptr [gPower_model]
            mov edx, dword ptr [ecx + 8]
            mov ecx, 0xc1a00000
            mov dword ptr [edx + 4], ecx
            mov eax, dword ptr [gPower_model]
            mov edx, dword ptr [eax + 8]
            mov dword ptr [edx + 8], esi
            mov eax, dword ptr [gPower_model]
            mov edx, dword ptr [eax + 8]
            mov dword ptr [edx + 0x28], 0x43160000
            mov eax, dword ptr [gPower_model]
            mov edx, dword ptr [eax + 8]
            mov eax, 0xc2c80000
            mov dword ptr [edx + 0x2c], eax
            mov edx, dword ptr [gPower_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x30], esi
            mov edx, dword ptr [gPower_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x50], edi
            mov edx, dword ptr [gPower_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x54], eax
            mov eax, dword ptr [gPower_model]
            mov edx, dword ptr [eax + 8]
            mov dword ptr [edx + 0x58], esi
            mov eax, dword ptr [gPower_model]
            mov edx, dword ptr [eax + 8]
            mov dword ptr [edx + 0x78], edi
            mov eax, dword ptr [gPower_model]
            mov edx, dword ptr [eax + 8]
            mov dword ptr [edx + 0x7c], ecx
            mov eax, dword ptr [gPower_model]
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [ecx + 0x80], esi
            mov edx, dword ptr [gPower_material]
            mov dword ptr [edx + 8], 0x223551
            mov eax, dword ptr [gPower_material]
            mov dword ptr [eax + 0x20], 0x2800
            mov eax, dword ptr [gPower_model]
            or word ptr [eax + 0x20], bp
            mov ecx, dword ptr [gPower_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0xc], ebx
            mov eax, dword ptr [gPower_model]
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [ecx + 0x10], ebx
            mov edx, dword ptr [gPower_model]
            mov eax, dword ptr [edx + 8]
            mov dword ptr [eax + 0x34], ebx
            mov ecx, dword ptr [gPower_model]
            mov eax, 0x3f800000
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x38], eax
            mov ecx, dword ptr [gPower_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x5c], eax
            mov ecx, dword ptr [gPower_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x60], eax
            mov ecx, dword ptr [gPower_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x84], eax
            mov eax, dword ptr [gPower_model]
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [ecx + 0x88], ebx
            mov edx, dword ptr [gPower_model]
            push edx
            call BrModelAdd
            mov eax, dword ptr [gPower_material]
            add esp, 4
            push eax
            call BrMaterialAdd
            mov ecx, dword ptr [gOffense_actor]
            add esp, 4
            mov dword ptr [ecx + 0x14], 0x656d64
            mov edx, dword ptr [gOffense_actor]
            mov eax, dword ptr [gOffence_model]
            mov dword ptr [edx + 0x18], eax
            mov edx, dword ptr [gOffense_actor]
            mov ecx, dword ptr [gOffence_material]
            mov dword ptr [edx + 0x1c], ecx
            mov eax, dword ptr [gOffence_model]
            mov ecx, dword ptr [eax + 0xc]
            mov word ptr [ecx], bx
            mov edx, dword ptr [gOffence_model]
            mov eax, dword ptr [edx + 0xc]
            mov word ptr [eax + 2], 1
            mov ecx, dword ptr [gOffence_model]
            mov edx, dword ptr [ecx + 0xc]
            mov word ptr [edx + 4], bp
            mov eax, dword ptr [gOffence_model]
            mov ecx, dword ptr [eax + 0xc]
            mov word ptr [ecx + 0x28], bp
            mov edx, dword ptr [gOffence_model]
            mov eax, dword ptr [edx + 0xc]
            mov word ptr [eax + 0x2a], 3
            mov ecx, dword ptr [gOffence_model]
            mov edx, dword ptr [ecx + 0xc]
            mov word ptr [edx + 0x2c], bx
            mov eax, dword ptr [gOffence_model]
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [ecx], 0x43160000
            mov edx, dword ptr [gOffence_model]
            mov ecx, 0xc1a00000
            mov eax, dword ptr [edx + 8]
            mov dword ptr [eax + 4], ecx
            mov edx, dword ptr [gOffence_model]
            mov eax, dword ptr [edx + 8]
            mov dword ptr [eax + 8], esi
            mov edx, dword ptr [gOffence_model]
            mov eax, dword ptr [edx + 8]
            mov dword ptr [eax + 0x28], 0x43160000
            mov edx, dword ptr [gOffence_model]
            mov eax, 0xc2c80000
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x2c], eax
            mov edx, dword ptr [gOffence_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x30], esi
            mov edx, dword ptr [gOffence_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x50], edi
            mov edx, dword ptr [gOffence_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x54], eax
            mov eax, dword ptr [gOffence_model]
            mov edx, dword ptr [eax + 8]
            mov dword ptr [edx + 0x58], esi
            mov eax, dword ptr [gOffence_model]
            mov edx, dword ptr [eax + 8]
            mov dword ptr [edx + 0x78], edi
            mov eax, dword ptr [gOffence_model]
            mov edx, dword ptr [eax + 8]
            mov dword ptr [edx + 0x7c], ecx
            mov eax, dword ptr [gOffence_model]
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [ecx + 0x80], esi
            mov edx, dword ptr [gOffence_material]
            mov dword ptr [edx + 8], 0x223551
            mov eax, dword ptr [gOffence_material]
            mov dword ptr [eax + 0x20], 0x2800
            mov eax, dword ptr [gOffence_model]
            or word ptr [eax + 0x20], bp
            mov ecx, dword ptr [gOffence_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0xc], ebx
            mov eax, dword ptr [gOffence_model]
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [ecx + 0x10], ebx
            mov edx, dword ptr [gOffence_model]
            mov eax, dword ptr [edx + 8]
            mov dword ptr [eax + 0x34], ebx
            mov ecx, dword ptr [gOffence_model]
            mov eax, 0x3f800000
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x38], eax
            mov ecx, dword ptr [gOffence_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x5c], eax
            mov ecx, dword ptr [gOffence_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x60], eax
            mov ecx, dword ptr [gOffence_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x84], eax
            mov eax, dword ptr [gOffence_model]
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [ecx + 0x88], ebx
            mov edx, dword ptr [gOffence_model]
            push edx
            call BrModelAdd
            mov eax, dword ptr [gOffence_material]
            add esp, 4
            push eax
            call BrMaterialAdd
            mov ecx, dword ptr [gHeadup2_model]
            add esp, 4
            fild dword ptr [gHeadup2_dim_x]
            mov edx, dword ptr [ecx + 8]
            fstp dword ptr [edx + 0x28]
            mov eax, dword ptr [gHeadup2_model]
            mov eax, dword ptr [eax + 8]
            mov ecx, dword ptr [eax + 0x28]
            mov dword ptr [eax], ecx
            mov edx, dword ptr [gHeadup2_model]
            fild dword ptr [gHeadup2_dim_y]
            mov eax, dword ptr [edx + 8]
            fchs
            fstp dword ptr [eax + 0x7c]
            mov ecx, dword ptr [gHeadup2_model]
            mov eax, dword ptr [ecx + 8]
            mov edx, dword ptr [eax + 0x7c]
            mov dword ptr [eax + 4], edx
            mov eax, dword ptr [gHeadup2_model]
            fild dword ptr [gHeadup2_dim_w]
            mov eax, dword ptr [eax + 8]
            push 1
            fadd dword ptr [eax + 0x28]
            fstp dword ptr [eax + 0x78]
            mov ecx, dword ptr [gHeadup2_model]
            mov eax, dword ptr [ecx + 8]
            mov edx, dword ptr [eax + 0x78]
            mov dword ptr [eax + 0x50], edx
            mov eax, dword ptr [gHeadup2_model]
            fild dword ptr [gHeadup2_dim_h]
            mov eax, dword ptr [eax + 8]
            fsubr dword ptr [eax + 0x7c]
            fstp dword ptr [eax + 0x54]
            mov ecx, dword ptr [gHeadup2_model]
            mov eax, dword ptr [ecx + 8]
            mov edx, dword ptr [eax + 0x54]
            mov dword ptr [eax + 0x2c], edx
            mov eax, dword ptr [gHeadup2_model]
            push eax
            call BrModelUpdate
            mov ecx, dword ptr [gPowerupHUD_model]
            add esp, 8
            fild dword ptr [gPowerupHUD_dim_x]
            mov edx, dword ptr [ecx + 8]
            push 1
            fstp dword ptr [edx + 0x28]
            mov eax, dword ptr [gPowerupHUD_model]
            mov eax, dword ptr [eax + 8]
            mov ecx, dword ptr [eax + 0x28]
            mov dword ptr [eax], ecx
            mov edx, dword ptr [gPowerupHUD_model]
            fild dword ptr [gPowerupHUD_dim_y]
            mov eax, dword ptr [edx + 8]
            fchs
            fstp dword ptr [eax + 0x7c]
            mov ecx, dword ptr [gPowerupHUD_model]
            mov eax, dword ptr [ecx + 8]
            mov edx, dword ptr [eax + 0x7c]
            mov dword ptr [eax + 4], edx
            mov eax, dword ptr [gPowerupHUD_model]
            fild dword ptr [gPowerupHUD_dim_w]
            mov eax, dword ptr [eax + 8]
            fadd dword ptr [eax + 0x28]
            fstp dword ptr [eax + 0x78]
            mov ecx, dword ptr [gPowerupHUD_model]
            mov eax, dword ptr [ecx + 8]
            mov edx, dword ptr [eax + 0x78]
            mov dword ptr [eax + 0x50], edx
            mov eax, dword ptr [gPowerupHUD_model]
            fild dword ptr [gPowerupHUD_dim_h]
            mov eax, dword ptr [eax + 8]
            fsubr dword ptr [eax + 0x7c]
            fstp dword ptr [eax + 0x54]
            mov ecx, dword ptr [gPowerupHUD_model]
            mov eax, dword ptr [ecx + 8]
            mov edx, dword ptr [eax + 0x54]
            mov dword ptr [eax + 0x2c], edx
            mov eax, dword ptr [gPowerupHUD_model]
            push eax
            call BrModelUpdate
            mov ecx, dword ptr [gStatbarHUD1_model]
            add esp, 8
            fild dword ptr [gStatbarHUD1_dim_x]
            mov edx, dword ptr [ecx + 8]
            fstp dword ptr [edx + 0x28]
            mov eax, dword ptr [gStatbarHUD1_model]
            mov eax, dword ptr [eax + 8]
            mov ecx, dword ptr [eax + 0x28]
            mov dword ptr [eax], ecx
            mov edx, dword ptr [gStatbarHUD1_model]
            fild dword ptr [gStatbarHUD1_dim_y]
            mov eax, dword ptr [edx + 8]
            fchs
            fstp dword ptr [eax + 0x7c]
            mov ecx, dword ptr [gStatbarHUD1_model]
            mov eax, dword ptr [ecx + 8]
            mov edx, dword ptr [eax + 0x7c]
            push 1
            mov dword ptr [eax + 4], edx
            mov eax, dword ptr [gStatbarHUD1_model]
            fild dword ptr [gStatbarHUD1_dim_w]
            mov eax, dword ptr [eax + 8]
            fadd dword ptr [eax + 0x28]
            fstp dword ptr [eax + 0x78]
            mov ecx, dword ptr [gStatbarHUD1_model]
            mov eax, dword ptr [ecx + 8]
            mov edx, dword ptr [eax + 0x78]
            mov dword ptr [eax + 0x50], edx
            mov eax, dword ptr [gStatbarHUD1_model]
            fild dword ptr [gStatbarHUD1_dim_h]
            mov eax, dword ptr [eax + 8]
            fsubr dword ptr [eax + 0x7c]
            fstp dword ptr [eax + 0x54]
            mov ecx, dword ptr [gStatbarHUD1_model]
            mov eax, dword ptr [ecx + 8]
            mov edx, dword ptr [eax + 0x54]
            mov dword ptr [eax + 0x2c], edx
            mov eax, dword ptr [gStatbarHUD1_model]
            push eax
            call BrModelUpdate
            mov ecx, dword ptr [gStatbarHUD3_model]
            add esp, 8
            fild dword ptr [gStatbarHUD3_dim_x]
            mov edx, dword ptr [ecx + 8]
            push 1
            fstp dword ptr [edx + 0x28]
            mov eax, dword ptr [gStatbarHUD3_model]
            mov eax, dword ptr [eax + 8]
            mov ecx, dword ptr [eax + 0x28]
            mov dword ptr [eax], ecx
            mov edx, dword ptr [gStatbarHUD3_model]
            fild dword ptr [gStatbarHUD3_dim_y]
            mov eax, dword ptr [edx + 8]
            fchs
            fstp dword ptr [eax + 0x7c]
            mov ecx, dword ptr [gStatbarHUD3_model]
            mov eax, dword ptr [ecx + 8]
            mov edx, dword ptr [eax + 0x7c]
            mov dword ptr [eax + 4], edx
            mov eax, dword ptr [gStatbarHUD3_model]
            fild dword ptr [gStatbarHUD3_dim_w]
            mov eax, dword ptr [eax + 8]
            fadd dword ptr [eax + 0x28]
            fstp dword ptr [eax + 0x78]
            mov ecx, dword ptr [gStatbarHUD3_model]
            mov eax, dword ptr [ecx + 8]
            mov edx, dword ptr [eax + 0x78]
            mov dword ptr [eax + 0x50], edx
            mov eax, dword ptr [gStatbarHUD3_model]
            fild dword ptr [gStatbarHUD3_dim_h]
            mov eax, dword ptr [eax + 8]
            fsubr dword ptr [eax + 0x7c]
            fstp dword ptr [eax + 0x54]
            mov ecx, dword ptr [gStatbarHUD3_model]
            mov eax, dword ptr [ecx + 8]
            mov edx, dword ptr [eax + 0x54]
            mov dword ptr [eax + 0x2c], edx
            mov eax, dword ptr [gStatbarHUD3_model]
            push eax
            call BrModelUpdate
            mov ecx, dword ptr [gHUDsquare_model]
            add esp, 8
            fild dword ptr [gHUDsquare_dim_x]
            mov edx, dword ptr [ecx + 8]
            fstp dword ptr [edx + 0x28]
            mov eax, dword ptr [gHUDsquare_model]
            mov eax, dword ptr [eax + 8]
            mov ecx, dword ptr [eax + 0x28]
            mov dword ptr [eax], ecx
            mov edx, dword ptr [gHUDsquare_model]
            fild dword ptr [gHUDsquare_dim_y]
            mov eax, dword ptr [edx + 8]
            fchs
            fstp dword ptr [eax + 0x7c]
            mov ecx, dword ptr [gHUDsquare_model]
            push 1
            mov eax, dword ptr [ecx + 8]
            mov edx, dword ptr [eax + 0x7c]
            mov dword ptr [eax + 4], edx
            mov eax, dword ptr [gHUDsquare_model]
            fild dword ptr [gHUDsquare_dim_w]
            mov eax, dword ptr [eax + 8]
            fadd dword ptr [eax + 0x28]
            fstp dword ptr [eax + 0x78]
            mov ecx, dword ptr [gHUDsquare_model]
            mov eax, dword ptr [ecx + 8]
            mov edx, dword ptr [eax + 0x78]
            mov dword ptr [eax + 0x50], edx
            mov eax, dword ptr [gHUDsquare_model]
            fild dword ptr [gHUDsquare_dim_h]
            mov eax, dword ptr [eax + 8]
            fsubr dword ptr [eax + 0x7c]
            fstp dword ptr [eax + 0x54]
            mov ecx, dword ptr [gHUDsquare_model]
            mov eax, dword ptr [ecx + 8]
            mov edx, dword ptr [eax + 0x54]
            mov dword ptr [eax + 0x2c], edx
            mov eax, dword ptr [gHUDsquare_model]
            push eax
            call BrModelUpdate
            mov ecx, dword ptr [gStatbarHUD5_model]
            add esp, 8
            fild dword ptr [gStatbarHUD5_dim_x]
            mov edx, dword ptr [ecx + 8]
            push 1
            fstp dword ptr [edx + 0x28]
            mov eax, dword ptr [gStatbarHUD5_model]
            mov eax, dword ptr [eax + 8]
            mov ecx, dword ptr [eax + 0x28]
            mov dword ptr [eax], ecx
            mov edx, dword ptr [gStatbarHUD5_model]
            fild dword ptr [gStatbarHUD5_dim_y]
            mov eax, dword ptr [edx + 8]
            fchs
            fstp dword ptr [eax + 0x7c]
            mov ecx, dword ptr [gStatbarHUD5_model]
            mov eax, dword ptr [ecx + 8]
            mov edx, dword ptr [eax + 0x7c]
            mov dword ptr [eax + 4], edx
            mov eax, dword ptr [gStatbarHUD5_model]
            fild dword ptr [gStatbarHUD5_dim_w]
            mov eax, dword ptr [eax + 8]
            fadd dword ptr [eax + 0x28]
            fstp dword ptr [eax + 0x78]
            mov ecx, dword ptr [gStatbarHUD5_model]
            mov eax, dword ptr [ecx + 8]
            mov edx, dword ptr [eax + 0x78]
            mov dword ptr [eax + 0x50], edx
            mov eax, dword ptr [gStatbarHUD5_model]
            fild dword ptr [gStatbarHUD5_dim_h]
            mov eax, dword ptr [eax + 8]
            fsubr dword ptr [eax + 0x7c]
            fstp dword ptr [eax + 0x54]
            mov ecx, dword ptr [gStatbarHUD5_model]
            mov eax, dword ptr [ecx + 8]
            mov edx, dword ptr [eax + 0x54]
            mov dword ptr [eax + 0x2c], edx
            mov eax, dword ptr [gStatbarHUD5_model]
            push eax
            call BrModelUpdate
            mov ecx, dword ptr [gTimerLeftHUD_model]
            add esp, 8
            fild dword ptr [gTimerLeftHUD_dim_x]
            mov edx, dword ptr [ecx + 8]
            fstp dword ptr [edx + 0x28]
            mov eax, dword ptr [gTimerLeftHUD_model]
            mov eax, dword ptr [eax + 8]
            mov ecx, dword ptr [eax + 0x28]
            mov dword ptr [eax], ecx
            fild dword ptr [gTimerLeftHUD_dim_y]
            mov edx, dword ptr [gTimerLeftHUD_model]
            push 1
            fchs
            mov eax, dword ptr [edx + 8]
            fstp dword ptr [eax + 0x7c]
            mov ecx, dword ptr [gTimerLeftHUD_model]
            mov eax, dword ptr [ecx + 8]
            mov edx, dword ptr [eax + 0x7c]
            mov dword ptr [eax + 4], edx
            mov eax, dword ptr [gTimerLeftHUD_model]
            fild dword ptr [gTimerLeftHUD_dim_w]
            mov eax, dword ptr [eax + 8]
            fadd dword ptr [eax + 0x28]
            fstp dword ptr [eax + 0x78]
            mov ecx, dword ptr [gTimerLeftHUD_model]
            mov eax, dword ptr [ecx + 8]
            mov edx, dword ptr [eax + 0x78]
            mov dword ptr [eax + 0x50], edx
            mov eax, dword ptr [gTimerLeftHUD_model]
            fild dword ptr [gTimerLeftHUD_dim_h]
            mov eax, dword ptr [eax + 8]
            fsubr dword ptr [eax + 0x7c]
            fstp dword ptr [eax + 0x54]
            mov ecx, dword ptr [gTimerLeftHUD_model]
            mov eax, dword ptr [ecx + 8]
            mov edx, dword ptr [eax + 0x54]
            mov dword ptr [eax + 0x2c], edx
            mov eax, dword ptr [gTimerLeftHUD_model]
            push eax
            call BrModelUpdate
            mov ecx, dword ptr [gTimerRightHUD_model]
            add esp, 8
            fild dword ptr [gTimerRightHUD_dim_x]
            mov edx, dword ptr [ecx + 8]
            push 1
            fstp dword ptr [edx + 0x28]
            mov eax, dword ptr [gTimerRightHUD_model]
            mov eax, dword ptr [eax + 8]
            mov ecx, dword ptr [eax + 0x28]
            mov dword ptr [eax], ecx
            mov edx, dword ptr [gTimerRightHUD_model]
            fild dword ptr [gTimerRightHUD_dim_y]
            mov eax, dword ptr [edx + 8]
            fchs
            fstp dword ptr [eax + 0x7c]
            mov ecx, dword ptr [gTimerRightHUD_model]
            mov eax, dword ptr [ecx + 8]
            mov edx, dword ptr [eax + 0x7c]
            mov dword ptr [eax + 4], edx
            mov eax, dword ptr [gTimerRightHUD_model]
            fild dword ptr [gTimerRightHUD_dim_w]
            mov eax, dword ptr [eax + 8]
            fadd dword ptr [eax + 0x28]
            fstp dword ptr [eax + 0x78]
            mov ecx, dword ptr [gTimerRightHUD_model]
            mov eax, dword ptr [ecx + 8]
            mov edx, dword ptr [eax + 0x78]
            mov dword ptr [eax + 0x50], edx
            mov eax, dword ptr [gTimerRightHUD_model]
            fild dword ptr [gTimerRightHUD_dim_h]
            mov eax, dword ptr [eax + 8]
            fsubr dword ptr [eax + 0x7c]
            fstp dword ptr [eax + 0x54]
            mov ecx, dword ptr [gTimerRightHUD_model]
            mov eax, dword ptr [ecx + 8]
            mov edx, dword ptr [eax + 0x54]
            mov dword ptr [eax + 0x2c], edx
            mov eax, dword ptr [gTimerRightHUD_model]
            push eax
            call BrModelUpdate
            mov ecx, dword ptr [gStatbarRightHUD_model]
            add esp, 8
            fild dword ptr [gStatbarRightHUD_dim_x]
            mov edx, dword ptr [ecx + 8]
            fstp dword ptr [edx + 0x28]
            mov eax, dword ptr [gStatbarRightHUD_model]
            mov eax, dword ptr [eax + 8]
            mov ecx, dword ptr [eax + 0x28]
            mov dword ptr [eax], ecx
            mov edx, dword ptr [gStatbarRightHUD_model]
            fild dword ptr [gStatbarRightHUD_dim_y]
            mov eax, dword ptr [edx + 8]
            push 1
            fchs
            fstp dword ptr [eax + 0x7c]
            mov ecx, dword ptr [gStatbarRightHUD_model]
            mov eax, dword ptr [ecx + 8]
            mov edx, dword ptr [eax + 0x7c]
            mov dword ptr [eax + 4], edx
            mov eax, dword ptr [gStatbarRightHUD_model]
            fild dword ptr [gStatbarRightHUD_dim_w]
            mov eax, dword ptr [eax + 8]
            fadd dword ptr [eax + 0x28]
            fstp dword ptr [eax + 0x78]
            mov ecx, dword ptr [gStatbarRightHUD_model]
            mov eax, dword ptr [ecx + 8]
            mov edx, dword ptr [eax + 0x78]
            mov dword ptr [eax + 0x50], edx
            mov eax, dword ptr [gStatbarRightHUD_model]
            fild dword ptr [gStatbarRightHUD_dim_h]
            mov eax, dword ptr [eax + 8]
            fsubr dword ptr [eax + 0x7c]
            fstp dword ptr [eax + 0x54]
            mov ecx, dword ptr [gStatbarRightHUD_model]
            mov eax, dword ptr [ecx + 8]
            mov edx, dword ptr [eax + 0x54]
            mov dword ptr [eax + 0x2c], edx
            mov eax, dword ptr [gStatbarRightHUD_model]
            push eax
            call BrModelUpdate
            mov ecx, dword ptr [gArmour_model]
            add esp, 8
            fild dword ptr [gArmour_dim_x]
            mov edx, dword ptr [ecx + 8]
            push 1
            fstp dword ptr [edx + 0x28]
            mov eax, dword ptr [gArmour_model]
            mov eax, dword ptr [eax + 8]
            mov ecx, dword ptr [eax + 0x28]
            mov dword ptr [eax], ecx
            mov edx, dword ptr [gArmour_model]
            fild dword ptr [gArmour_dim_y]
            mov eax, dword ptr [edx + 8]
            fchs
            fstp dword ptr [eax + 0x7c]
            mov ecx, dword ptr [gArmour_model]
            mov eax, dword ptr [ecx + 8]
            mov edx, dword ptr [eax + 0x7c]
            mov dword ptr [eax + 4], edx
            mov eax, dword ptr [gArmour_model]
            fild dword ptr [gArmour_dim_w]
            mov eax, dword ptr [eax + 8]
            fadd dword ptr [eax + 0x28]
            fstp dword ptr [eax + 0x78]
            mov ecx, dword ptr [gArmour_model]
            mov eax, dword ptr [ecx + 8]
            mov edx, dword ptr [eax + 0x78]
            mov dword ptr [eax + 0x50], edx
            mov eax, dword ptr [gArmour_model]
            fild dword ptr [gArmour_dim_h]
            mov eax, dword ptr [eax + 8]
            fsubr dword ptr [eax + 0x7c]
            fstp dword ptr [eax + 0x54]
            mov ecx, dword ptr [gArmour_model]
            mov eax, dword ptr [ecx + 8]
            mov edx, dword ptr [eax + 0x54]
            mov dword ptr [eax + 0x2c], edx
            mov eax, dword ptr [gArmour_model]
            push eax
            call BrModelUpdate
            mov ecx, dword ptr [gPower_model]
            add esp, 8
            fild dword ptr [gPower_dim_x]
            mov edx, dword ptr [ecx + 8]
            fstp dword ptr [edx + 0x28]
            mov eax, dword ptr [gPower_model]
            push 1
            mov eax, dword ptr [eax + 8]
            mov ecx, dword ptr [eax + 0x28]
            mov dword ptr [eax], ecx
            mov edx, dword ptr [gPower_model]
            fild dword ptr [gPower_dim_y]
            mov eax, dword ptr [edx + 8]
            fchs
            fstp dword ptr [eax + 0x7c]
            mov ecx, dword ptr [gPower_model]
            mov eax, dword ptr [ecx + 8]
            mov edx, dword ptr [eax + 0x7c]
            mov dword ptr [eax + 4], edx
            mov eax, dword ptr [gPower_model]
            fild dword ptr [gPower_dim_w]
            mov eax, dword ptr [eax + 8]
            fadd dword ptr [eax + 0x28]
            fstp dword ptr [eax + 0x78]
            mov ecx, dword ptr [gPower_model]
            mov eax, dword ptr [ecx + 8]
            mov edx, dword ptr [eax + 0x78]
            mov dword ptr [eax + 0x50], edx
            mov eax, dword ptr [gPower_model]
            fild dword ptr [gPower_dim_h]
            mov eax, dword ptr [eax + 8]
            fsubr dword ptr [eax + 0x7c]
            fstp dword ptr [eax + 0x54]
            mov ecx, dword ptr [gPower_model]
            mov eax, dword ptr [ecx + 8]
            mov edx, dword ptr [eax + 0x54]
            mov dword ptr [eax + 0x2c], edx
            mov eax, dword ptr [gPower_model]
            push eax
            call BrModelUpdate
            mov ecx, dword ptr [gOffence_model]
            add esp, 8
            fild dword ptr [gOffence_dim_x]
            mov edx, dword ptr [ecx + 8]
            push 1
            fstp dword ptr [edx + 0x28]
            mov eax, dword ptr [gOffence_model]
            mov eax, dword ptr [eax + 8]
            mov ecx, dword ptr [eax + 0x28]
            mov dword ptr [eax], ecx
            mov edx, dword ptr [gOffence_model]
            fild dword ptr [gOffence_dim_y]
            mov eax, dword ptr [edx + 8]
            fchs
            fstp dword ptr [eax + 0x7c]
            mov ecx, dword ptr [gOffence_model]
            mov eax, dword ptr [ecx + 8]
            mov edx, dword ptr [eax + 0x7c]
            mov dword ptr [eax + 4], edx
            mov eax, dword ptr [gOffence_model]
            fild dword ptr [gOffence_dim_w]
            mov eax, dword ptr [eax + 8]
            fadd dword ptr [eax + 0x28]
            fstp dword ptr [eax + 0x78]
            mov ecx, dword ptr [gOffence_model]
            mov eax, dword ptr [ecx + 8]
            mov edx, dword ptr [eax + 0x78]
            mov dword ptr [eax + 0x50], edx
            mov eax, dword ptr [gOffence_model]
            fild dword ptr [gOffence_dim_h]
            mov eax, dword ptr [eax + 8]
            fsubr dword ptr [eax + 0x7c]
            fstp dword ptr [eax + 0x54]
            mov ecx, dword ptr [gOffence_model]
            mov eax, dword ptr [ecx + 8]
            mov edx, dword ptr [eax + 0x54]
            mov dword ptr [eax + 0x2c], edx
            mov eax, dword ptr [gOffence_model]
            push eax
            call BrModelUpdate
            add esp, 8
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x10c
            ret
            nop
            nop
            nop
            nop
    }
#endif
}

// CheckTimedDemo

#ifdef __DREAMCAST__
/* the start-up load takes several seconds on a black screen */
#define BOOT_PROGRESS(pPercent) DrawLoadingBar(pPercent)
/* the start selector needs only the screen and the race list: it comes before
 * the rest of the load, which waits for a choice */
#define BOOT_SELECT() \
    do { \
        extern void DCSelectStart(void); /* dc_select.c */ \
        extern void DCBootLoadBegin(void); /* dc_loading.c */ \
        LoadRaces(gRace_list, &gNumber_of_races, -1); \
        DCSelectStart(); \
        DCBootLoadBegin(); \
    } while (0)
#define BOOT_LOAD_RACES()
#define BOOT_DONE() \
    do { \
        extern void DCLoadingEnd(void); /* dc_loading.c */ \
        DCLoadingEnd(); \
    } while (0)
#else
#define BOOT_SELECT()
#define BOOT_PROGRESS(pPercent)
#define BOOT_DONE()
#define BOOT_LOAD_RACES() LoadRaces(gRace_list, &gNumber_of_races, -1)
#endif

// void InitialiseApplication(int argc, char **argv);
#define InitialiseApplication(pArgc, pArgv) \
    do { \
        tTWTVFS twt; \
        \
        gProgram_state.sausage_eater_mode = gSausage_override; \
        InitQuickTimeStuff(); \
        memset(gTexture_maps, 0, sizeof(gTexture_maps)); \
        InitPackFiles(); \
        MAMSInitMem(); \
        if (gAustere_override || PDDoWeLeadAnAustereExistance()) { \
            gAusterity_mode = 1; \
        } else { \
            gAusterity_mode = 0; \
        } \
        srand((unsigned int)time(NULL)); \
        BrV1dbBeginWrapper_Float(); \
        CreateStainlessClasses(); \
        PDInstallErrorHandlers(); \
        InstallDRMemCalls(); \
        InstallDRFileCalls(); \
        twt = OpenPackFileAndSetTiffLoading(gApplication_path); \
        gApplicationDataTwtMounted = 1; \
        InitFogificateMaterials(); \
        PDInitTimer(); \
        InitWobbleStuff(); \
        LoadGeneralParameters(); \
        PrintMemoryDump(0, "AFTER LOADING GENERAL PARAMETERS"); \
        DefaultNetName(); \
        strcpy(gProgram_state.player_name, "MAX DAMAGE"); \
        RestoreOptions(); \
        LoadKeyMapping(); \
        if (!PDInitScreenVars(pArgc, pArgv)) { \
            FatalError(0); \
        } \
        CalcGrafDataIndex(); \
        PDSaveOriginalPalette(); \
        PDInitScreen(); \
        InitializeBRenderEnvironment(); \
        BOOT_SELECT(); \
        PrintMemoryDump(0, "AFTER INITIALISING BRENDER"); \
        CheckTimedDemo(); \
        InitDRFonts(); \
        gBig_font = LoadBRFont("BIGFONT.FNT"); \
        gFont_7 = LoadBRFont("FONT7.FNT"); \
        gHeadup_font = LoadBRFont("HEADUP.FNT"); \
        PrintMemoryDump(0, "AFTER LOADING FONTS"); \
        BOOT_PROGRESS(15); \
        InitExplosions(); \
        PrintMemoryDump(0, "AFTER INITIALISING EXPLOSIONS"); \
        LoadMiscStrings(); \
        PrintMemoryDump(0, "AFTER LOADING MISC STRING"); \
        InitialiseStorageSpace(0, &gMisc_storage_space, 1000, 5, 1000, 1000, 10); \
        LoadInRegistees(); \
        InitMap(); \
        PrintMemoryDump(0, "AFTER INITIALISING GENERAL STORAGE AND LOADING IN REG"); \
        Init2DStuffForPolyFonts(); \
        InitLineStuff(); \
        InitSmokeStuff(); \
        BOOT_PROGRESS(25); \
        PrintMemoryDump(0, "AFTER INITING LINE AND SMOKE STUFF"); \
        Init2DStuff(); \
        BOOT_PROGRESS(35); \
        InitTintedPolyStuff(); \
        gHud_tinted1 = CreateTintedPoly(0, 0, 640, 480, 2, 0, 0, 0); \
        gHud_tinted2 = CreateTintedPoly(0, 0, 640, 480, 3, 2, 0, 0); \
        PrintMemoryDump(0, "AFTER INITING 2D STUFF"); \
        InitLightingEffects(); \
        LoadInterfaceStrings(); \
        PrintMemoryDump(0, "AFTER INITING INTERFACE STRINGS"); \
        PrintMemoryDump(0, "AFTER INITING ACTION REPLAY"); \
        InitPhysics(); \
        PrintMemoryDump(0, "AFTER INITING PHYSICS"); \
        InitCrushSystems(); \
        PrintMemoryDump(0, "AFTER INITING CRUSH SYSTEMS"); \
        InitTreeSurgery(); \
        FlicPaletteAllocate(); \
        InitInterfaceLoadState(); \
        InitTransientBitmaps(); \
        PrintMemoryDump(0, "AFTER INITING OTHER INTERFACE STUFF"); \
        InitSound(); \
        BOOT_PROGRESS(55); \
        PrintMemoryDump(0, "AFTER INITING SOUND"); \
        InitHeadups(); \
        BOOT_PROGRESS(70); \
        PrintMemoryDump(0, "AFTER INITING HEADUPS"); \
        gDefault_track_material = BrMaterialAllocate("gDefault_track_material"); \
        gDefault_track_material->index_base = 227; \
        gDefault_track_material->index_range = 1; \
        gDefault_track_material->colour = ((br_colour*)gRender_palette->pixels)[227]; \
        gDefault_track_material->ka = 1.0f; \
        gDefault_track_material->kd = 0.0f; \
        gDefault_track_material->ks = 0.0f; \
        BrMaterialAdd(gDefault_track_material); \
        InitPowerups(); \
        BOOT_PROGRESS(78); \
        PrintMemoryDump(0, "AFTER INITING POWERUPS"); \
        InitShadow(); \
        PrintMemoryDump(0, "AFTER INITING SHADOW"); \
        InitFlics(); \
        AllocateStandardLamp(); \
        InitPanGameAIWorld(); \
        PrintMemoryDump(0, "AFTER INITING AI WORLD"); \
        LoadPowerups(); \
        PrintMemoryDump(0, "AFTER LOADING POWERUPS"); \
        BOOT_LOAD_RACES(); \
        BOOT_PROGRESS(85); \
        PrintMemoryDump(0, "AFTER LOADING RACES"); \
        InitPaletteAnimate(); \
        InitRayCasting(); \
        InitDepthEffects(); \
        PrintMemoryDump(0, "AFTER INITING DEPTH EFFECTS"); \
        InitSmashing(); \
        PrintMemoryDump(0, "AFTER INITING SMASHING"); \
        InitialiseStorageSpace(0, &gOur_car_storage_space, 200, 2, 200, 200, 10); \
        InitialiseStorageSpace(0, &gTheir_cars_storage_space, 1500, 50, 1500, 1500, 50); \
        InitialiseStorageSpace(0, &gDroneStorage, 500, 50, 500, 228, 10); \
        InitialiseStorageSpace(0, &gPedStorage, 200, 10, 100, 500, 200); \
        InitialiseStorageSpace(0, &gTrack_storage_space, 1000, 50, 1000, 1000, 50); \
        FinishLoadGeneralParameters(); \
        PrintMemoryDump(0, "AFTER FINISHING LOADING GENERAL"); \
        InitOilSpills(); \
        for (;;) { \
            if (!gAustere_time) { \
                break; \
            } \
            if (PDGetTotalTime() - gAustere_time >= 2000) { \
                break; \
            } \
        } \
        ClearEntireScreen(); \
        InitSkids(); \
        PrintMemoryDump(0, "AFTER INITING SPILLS AND SKIDS"); \
        InitPolyPedSystem(); \
        BOOT_PROGRESS(92); \
        gProgram_state.track_spec.the_actor = NULL; \
        gCD_is_in_drive = TestForOriginalCarmaCDinDrive(); \
        LoadHeadupImages(); \
        BOOT_PROGRESS(100); \
        BOOT_DONE();        \
        InitGame(gDev_initial_race); \
        BrMatrix34Identity(&gCamera_to_world); \
        BrMatrix34Identity(&gRearview_camera_to_world); \
        PrintMemoryDump(0, "AFTER APPLICATION INITIALISATION (JUST INITED PED SYSTEM)"); \
        memset(gPickedup_powerups, 0, sizeof(gPickedup_powerups)); \
        memset(gUnknown_00705b80, 0, sizeof(gUnknown_00705b80)); \
        ClosePackFileAndSetTiffLoading(twt); \
        gApplicationDataTwtMounted = 0; \
    } while (0)

void C2_HOOK_FASTCALL DoDevelopmentThings(void) {

}

#pragma inline_depth(0)
// FUNCTION: CARMA2_HW 0x0047dd20
void C2_HOOK_FASTCALL InitialiseDeathRace(int pArgc, const char** pArgv) {

    PDInitialiseSystem();
    InitialiseApplication(pArgc, pArgv);
    gInitialisation_finished = 1;
}
#pragma inline_depth()

// FUNCTION: CARMA2_HW 0x00481620
void C2_HOOK_FASTCALL InitGameAccordingToSkillLevel(void) {
    int i;

    gProgram_state.rank = gInitial_rank;
    gProgram_state.credits = gStarting_money[gProgram_state.skill_level];
    gProgram_state.credits_per_rank = gCredits_per_rank[gProgram_state.skill_level];
    for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(gInitial_APO); i++) {
        gCurrent_APO_levels[i] = gNet_mode != eNet_mode_none ? gInitial_APO[i].initial_network[gCurrent_net_game->type] : gInitial_APO[i].initial[gProgram_state.skill_level];
        gCurrent_APO_potential_levels[i] = gNet_mode != eNet_mode_none ? gInitial_APO_potential[i].initial_network[gCurrent_net_game->type] : gInitial_APO_potential[i].initial[gProgram_state.skill_level];
    }
}

// FUNCTION: CARMA2_HW 0x004816b0
void C2_HOOK_FASTCALL InitGame(int pStart_race) {
    int i;

    gProgram_state.field_0x2c = 0;
    gNo_current_game = 0;
    gWaiting_for_unpause = 1;
    gWait_for_it = 0;
    gGame_to_load = -1;
    gCurrent_race.number_of_racers = 0;
    InitFogificateMaterials();
    DisableAutoFogification();
    gGame_initialized = 1;
    gNet_mode_of_last_game = gNet_mode;
    gNo_races_yet = 1;
    NetPlayerStatusChanged(ePlayer_status_loading);
    gCurrent_race_group = gRace_list[pStart_race].group;
    gIs_boundary_race = gRace_list[pStart_race].is_boundary;
    gProgram_state.current_race_index = pStart_race;
    for (i = 0; i < gNumber_of_races; i++) {
        gRace_list[i].count_opponents = 0;
    }
    for (i = 0; i < gNumber_of_racers; i++) {
        gOpponents[i].dead = 0;
    }
    gProgram_state.number_of_cars = 1;
    gProgram_state.cars_available[0] = 0;
    gProgram_state.current_car_index = 0;
    gProgram_state.game_completed = 0;
    gProgram_state.redo_race_index = -1;

    InitGameAccordingToSkillLevel();
}

// LoadInTrack

// InitRace

// FUNCTION: CARMA2_HW 0x00481e90
int C2_HOOK_FASTCALL GetScreenSize(void) {
    return gRender_indent;
}

// FUNCTION: CARMA2_HW 0x00481ea0
void C2_HOOK_FASTCALL SetScreenSize(int pNew_size) {
    gRender_indent = pNew_size;
}
// FUNCTION: CARMA2_HW 0x004815d0
void C2_HOOK_FASTCALL CheckTimedDemo(void) {
    FILE* f;
    tPath_name path;

    PathCat(path, gApplication_path, "DEMO.TXT");
    f = PFfopen(path, "rt");
    gDemo = f != NULL;
    if (gDemo) {
        PFfclose(f);
    }
}

// FUNCTION: CARMA2_HW 0x0047e560
void C2_HOOK_FASTCALL Init2DStuffForPolyFonts(void) {
    br_camera* camera_data;

    gHUD_root = BrActorAllocate(BR_ACTOR_NONE, NULL);
    gHUD_camera = BrActorAllocate(BR_ACTOR_CAMERA, NULL);
    if (gHUD_root == NULL || gHUD_camera == NULL) {
        FatalError(kFatalError_OOM_S);
    }
    gHUD_camera->identifier = "HUD Camera";
    camera_data = gHUD_camera->type_data;
    camera_data->type = BR_CAMERA_PARALLEL;
    camera_data->hither_z = 1.0f;
    camera_data->yon_z = 3.0f;
    camera_data->width = gBack_screen->width;
    camera_data->height = gBack_screen->height;
    BrActorAdd(gHUD_root, gHUD_camera);
}

// FUNCTION: CARMA2_HW 0x0047e500
void C2_HOOK_FASTCALL AllocateStandardLamp(void) {
    int i;

    for (i = 0; i < gNumber_of_lights; i++) {
        br_actor *light = gLight_array[i];
        BrActorAdd(gUniverse_actor, light);
        if (light->children != NULL) {
            br_actor *child = light->children;
            BrActorRemove(child);
            light->children = NULL;
            BrActorFree(child);
        }
        BrLightEnable(light);
    }
}

// FUNCTION: CARMA2_HW 0x0047e320
void C2_HOOK_FASTCALL AllocateActors(void) {
    int i;

    gSelf = BrActorAllocate(BR_ACTOR_NONE, NULL);
    if (gSelf == NULL) {
        FatalError(kFatalError_CannotAllocateSelf);
    }
    gSelf = BrActorAdd(gUniverse_actor, gSelf);
    if (gSelf == NULL) {
        FatalError(kFatalError_CannotAllocateSelf);
    }

    for (i = 0; i <= (int)CARPOCALYPSE2_ASIZE(gOther_selfs) - 1; i++) {
        gOther_selfs[i] = BrActorAllocate(BR_ACTOR_NONE, NULL);
        if (gOther_selfs[i] == NULL) {
            FatalError(kFatalError_CannotAllocateSelf);
        } else {
            BrActorAdd(gSelf, gOther_selfs[i]);
        }
    }
}

// FUNCTION: CARMA2_HW 0x0047e3b0
void C2_HOOK_FASTCALL AllocateCamera(void) {
    br_camera* camera_ptr;
    int i;
    br_scalar f;

    for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(gCamera_list); i++) {
        gCamera_list[i] = BrActorAllocate(BR_ACTOR_CAMERA, NULL);
        if (gCamera_list[i] == NULL) {
            FatalError(kFatalError_CannotAllocateCamera);
        }

        camera_ptr = gCamera_list[i]->type_data;
        camera_ptr->type = BR_CAMERA_PERSPECTIVE_FOV;
        camera_ptr->field_of_view = BrDegreeToAngle(gCamera_angle);
        camera_ptr->hither_z = gCamera_hither;
        camera_ptr->yon_z = gCamera_yon;

        f = (float)gWidth;
        camera_ptr->aspect = f / (float)gHeight;
    }

    if (gCamera_list[0] == NULL) {
        FatalError(kFatalError_CannotAllocateCamera);
    }
    gCamera_list[1] = BrActorAdd(gUniverse_actor, gCamera_list[1]);
    if (gCamera_list[1] == NULL) {
        FatalError(kFatalError_CannotAllocateCamera);
    }
    gCamera = gCamera_list[1];
    gRearview_camera = BrActorAllocate(BR_ACTOR_CAMERA, NULL);
    if (gRearview_camera == NULL) {
        FatalError(kFatalError_CannotAllocateCamera);
    }
#ifndef CARPOCALYPSE2_MATCHING
    BrActorAdd(gUniverse_actor, gRearview_camera);
#endif

    gRearview_camera->t.t.mat.m[2][2] = -1.0f;
    camera_ptr = (br_camera*)gRearview_camera->type_data;
    camera_ptr->type = BR_CAMERA_PERSPECTIVE_FOV;
    camera_ptr->field_of_view = BrDegreeToAngle(gCamera_angle);
    camera_ptr->hither_z = gCamera_hither;
    camera_ptr->yon_z = (br_scalar)((double)gCamera_yon / 2.0);
    f = (float)gWidth;
    camera_ptr->aspect = f / (float)gHeight;
    if (gRearview_camera == NULL) {
        FatalError(kFatalError_CannotAllocateCamera);
    }
    SetSightDistance(camera_ptr->yon_z);
}