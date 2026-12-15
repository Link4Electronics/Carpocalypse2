#include <stdlib.h>

#include "car.h"
#ifndef CARPOCALYPSE2_MATCHING
#include "errors.h"
#endif

#include "brucetrk.h"
#include "compress.h"
#include "controls.h"
#include "crush.h"

extern int gUnknown_006b9c60[100];

#ifdef CARPOCALYPSE2_MATCHING
/* CRT x87 float-to-int helper, called by the naked asm bodies. */
extern void __cdecl _ftol(void);
#endif

#include "depth.h"
#include "displays.h"
#include "drone.h"
#include "finteray.h"
#include "flap.h"
#include "globvars.h"
#include "globvrkm.h"
#include "globvrpb.h"
#include "graphics.h"

#include "input.h"

#include "loading.h"
#include "netgame.h"
#include "network.h"
#include "oil.h"
#include "opponent.h"
#include "pedestrn.h"
#include "physics.h"
#include "piping.h"
#include "platform.h"
#include "powerup.h"
#include "powerups.h"
#include "pratcam.h"
#include "racemem.h"
#include "raycast.h"
#include "replay.h"
#include "skidmark.h"
#include "smashing.h"
#include "sound.h"
#include "spark.h"
#include "structur.h"
#include "trig.h"
#include "utility.h"
#include "world.h"

#include "brender/brender.h"
#include "brender/br_inline_funcs.h"
#include "carpocalypse2_macros.h"
#include "carpocalypse2_types.h"

#include "c2_stdlib.h"
#include "c2_string.h"

#include "c2_math.h"
#include "car.h"
#include "joystick.h"

extern tU8 gNon_car_spec_indices[100];

extern br_scalar gFLOAT_0058a768;

// GLOBAL: CARMA2_HW 0x005895f0
double gZero = 1.0;

// GLOBAL: CARMA2_HW 0x005895f8
float gOne = 1.0f;

// GLOBAL: CARMA2_HW 0x005896a8
float gF1000 = 1000.0f;

// GLOBAL: CARMA2_HW 0x00589694
float gFneg1000 = -1000.0f;

// GLOBAL: CARMA2_HW 0x0079ecc0
tPhysics_object* gDrivable_on_list[50];

// GLOBAL: CARMA2_HW 0x0079ed88
tU32 gDrivable_on_count;

typedef void (C2_HOOK_FAKE_THISCALL * tControl_car_fn)(tCar_spec* pCar_spec, undefined4 pArg2, float pT);

// GLOBAL: CARMA2_HW 0x0074a5f4
int gOver_shoot;

// GLOBAL: CARMA2_HW 0x0074c7c0
tCar_spec* gActive_car_list[139]; /* FIXME: uncertain about array length */

// GLOBAL: CARMA2_HW 0x0079ef2c
int gNum_cars_and_non_cars;

// GLOBAL: CARMA2_HW 0x0074c9ec
int gNum_active_cars;

// GLOBAL: CARMA2_HW 0x006793f4
static tU32 last_frame_start;

// GLOBAL: CARMA2_HW 0x006793a0
int gFreeze_mechanics;

// GLOBAL: CARMA2_HW 0x0079eda0
tNon_car_spec* gActive_non_car_list[99];

// GLOBAL: CARMA2_HW 0x006793dc
int gNum_active_non_cars;

// GLOBAL: CARMA2_HW 0x00679360
br_scalar gMin_world_y;

// GLOBAL: CARMA2_HW 0x006793e4
tPhysics_object* gUnknown_car_collision_info;

// GLOBAL: CARMA2_HW 0x00679268
br_vector3 gAverage_grid_position;


// GLOBAL: CARMA2_HW 0x0067939c
int gTesting_car_for_sensible_place;

// GLOBAL: CARMA2_HW 0x0065cf78
tWorld_callbacks gWorld_callbacks = {
    ProcessForcesCallback,
    ProcessJointForcesCallback,
    NewFacesListCallback,
    FindFacesInBox,
    PullActorFromWorld,
    StopGroovidelic,
    GetFrictionFromFace,
    NULL,
};


// GLOBAL: CARMA2_HW 0x0058f6e0
tPhysics_callbacks gCar_physics_callbacks = {
    &gWorld_callbacks,
    APTCPreCollision,
    APTCPostCollision,
    APTCChangedObjects,
    APTCActiveHalted,
    APTCPassiveActivated,
    NULL,
};

// GLOBAL: CARMA2_HW 0x006940b0
int gFace_count;

// GLOBAL: CARMA2_HW 0x00744820
tFace_ref gFace_list__car[300];

// GLOBAL: CARMA2_HW 0x00679294
int gCamera_mode;

// GLOBAL: CARMA2_HW 0x006792b8
int gCamera_frozen;

// GLOBAL: CARMA2_HW 0x006792bc
int gOpponent_viewing_mode;

// GLOBAL: CARMA2_HW 0x0058f5fc
int gNet_player_to_view_index = -1;

// GLOBAL: CARMA2_HW 0x00679304
br_angle gPanning_camera_angle;

// GLOBAL: CARMA2_HW 0x006792c8
tSave_camera gSave_camera[2];

// GLOBAL: CARMA2_HW 0x00655f40
br_scalar gCamera_zoom = 0.2f;

// GLOBAL: CARMA2_HW 0x0079efa4
tCamera_key_flags gCamera_key_flags;

// GLOBAL: CARMA2_HW 0x006792f4
undefined2 gUNK_006792f4;

// GLOBAL: CARMA2_HW 0x006792f8
int gUNK_006792f8;

// GLOBAL: CARMA2_HW 0x006792e8
br_vector3 gCamera_pos_before_collide;

// GLOBAL: CARMA2_HW 0x006792e0
br_angle gOld_yaw__car;

// GLOBAL: CARMA2_HW 0x006793e0
int gCamera_has_collided;

// GLOBAL: CARMA2_HW 0x006792e4
br_angle gOld_zoom;

// GLOBAL: CARMA2_HW 0x00679364
int gInTheSea;

// GLOBAL: CARMA2_HW 0x006793d4
int gDouble_pling_water;

// GLOBAL: CARMA2_HW 0x006793a8
tU32 gWild_start;

// GLOBAL: CARMA2_HW 0x006793ac
tU32 gQuite_wild_end;

// GLOBAL: CARMA2_HW 0x006793b0
tU32 gQuite_wild_start;

// GLOBAL: CARMA2_HW 0x006793b4
tU32 gOn_me_wheels_start;

// GLOBAL: CARMA2_HW 0x006793b8
tU32 gWoz_upside_down_at_all;

// GLOBAL: CARMA2_HW 0x00676854
int gStop_opponents_moving = 0;

// GLOBAL: CARMA2_HW 0x0058f680
int gMetal_crunch_sound_id[5] = { 5000, 5001, 5002, 5003, 5004 };

// GLOBAL: CARMA2_HW 0x0058f698
int gScrape_sound_id[3] = { 5010, 5011, 5012 };

// GLOBAL: CARMA2_HW 0x006793c0
int gSkid_tag[2];

// GLOBAL: CARMA2_HW 0x006793c8
tCar_spec* gLast_car_to_skid[2];

// GLOBAL: CARMA2_HW 0x00679390
br_vector3 gCar_to_view_original_v;

// GLOBAL: CARMA2_HW 0x006793a4
tU32 gLast_cunning_stunt;

// GLOBAL: CARMA2_HW 0x006792b4
br_actor* gPed_actor;

// GLOBAL: CARMA2_HW 0x0058f5e8
int gCamera_incident_flag = 1;

// GLOBAL: CARMA2_HW 0x0058f630
int gCamera_incident_mode = 3;

// GLOBAL: CARMA2_HW 0x0058f634
int gCamera_incident_direction = 1;

// GLOBAL: CARMA2_HW 0x0058f5e8
int gCamera_incident_flag;

// GLOBAL: CARMA2_HW 0x0058f630
int gCamera_incident_mode;

// GLOBAL: CARMA2_HW 0x0058f634
int gCamera_incident_direction;

// GLOBAL: CARMA2_HW 0x006792a0
tU32 gIncident_car_data[4];

// GLOBAL: CARMA2_HW 0x006792b0
br_scalar gIncident_towards;

// GLOBAL: CARMA2_HW 0x0067932c
tS32 gIncident_time;

// GLOBAL: CARMA2_HW 0x00679330
tS32 gIncident_camera_stack;

// GLOBAL: CARMA2_HW 0x006792c0
tU32 gSwitch_time;

// GLOBAL: CARMA2_HW 0x0058f6b0
const float gCar_simplification_factor[2][5] = {
    { 20.0f, 3.0f, 1.5f, 0.75f, 0.0f },
    { 50.0f, 5.0f, 2.5f, 1.50f, 0.0f }
};

// GLOBAL: CARMA2_HW 0x0058f660
tControl_car_fn ControlCar[6] = {
    ControlCar1,
    ControlCar2,
    ControlCar3,
    ControlCar4,
    ControlCar5,
    NULL,
};

// GLOBAL: CARMA2_HW 0x0058f678
int gControl__car = 3;

// GLOBAL: CARMA2_HW 0x00763500
int gCunning_stunt_bonus[3];

// GLOBAL: CARMA2_HW 0x0074d1c0
float gArmour_starting_value[100];

// GLOBAL: CARMA2_HW 0x00761f60
float gPower_starting_value[100];

// GLOBAL: CARMA2_HW 0x00761d40
float gOffensive_starting_value[100];

// GLOBAL: CARMA2_HW 0x0075ba20
tFloat_bunch_info gCar_softness;

// GLOBAL: CARMA2_HW 0x0074d600
tFloat_bunch_info gCar_car_damage_multiplier;

// GLOBAL: CARMA2_HW 0x0068b8d0
br_vector3 gZero_v__car;  // FIXME: make const?

// GLOBAL: CARMA2_HW 0x005897fc
const br_scalar gFloat_005897fc = 0.1725f;

// GLOBAL: CARMA2_HW 0x00589800
const br_scalar gFloat_00589800 = -0.1725f;

// GLOBAL: CARMA2_HW 0x0058989c
const br_scalar gFlyCarPitchRate = 3.0f;

// GLOBAL: CARMA2_HW 0x00589918
const br_scalar gFlyCarReversePitchRate = -3.0f;

// GLOBAL: CARMA2_HW 0x0058991c
const br_scalar gFlyCarAccelerationRate = -10.0f;

const double gFlyCarAngleDamping = 0.1449275362318841;

// GLOBAL: CARMA2_HW 0x005896b8
const br_scalar gFlyCarAccelerationRate2 = 10.0f;

// GLOBAL: CARMA2_HW 0x00589790
const double gDouble_00589790 = 1.4492753623188406;

// GLOBAL: CARMA2_HW 0x00589738
const double gDouble_00589738 = 0.05;

// GLOBAL: CARMA2_HW 0x005897a0
const double gDouble_005897a0 = -0.005;

// GLOBAL: CARMA2_HW 0x00589798
const double gDouble_00589798 = 0.057971014492753624;

// GLOBAL: CARMA2_HW 0x005897a8
const double gDouble_005897a8 = -0.05;

// GLOBAL: CARMA2_HW 0x005897b0
const double gDouble_005897b0 = 0.005;

// GLOBAL: CARMA2_HW 0x005895b0
const br_scalar gFloat_005895b0 = 500.0f;

// GLOBAL: CARMA2_HW 0x00589628
const double gDouble_00589628 = 6.9;

// GLOBAL: CARMA2_HW 0x00589638
const double gDouble_00589638 = 0.5;

// GLOBAL: CARMA2_HW 0x00589668
const br_scalar gFloat_00589668 = -1.0f;

// GLOBAL: CARMA2_HW 0x005896d8
const br_scalar gFloat_005896d8 = 7.0f;

// GLOBAL: CARMA2_HW 0x0058969c
const br_scalar gFloat_0058969c = 0.0005f;

// GLOBAL: CARMA2_HW 0x00589740
const double gDouble_00589740 = -0.01;

// GLOBAL: CARMA2_HW 0x00589808
const br_scalar gFloat_00589808 = 0.02f;

// GLOBAL: CARMA2_HW 0x00589810
const double gDouble_00589810 = 0.0000002384185791015625;

// GLOBAL: CARMA2_HW 0x00589818
const double gDouble_00589818 = 0.0001;

// GLOBAL: CARMA2_HW 0x00589820
const double gDouble_00589820 = 0.999;

// GLOBAL: CARMA2_HW 0x00589828
const double gDouble_00589828 = 0.98;

// GLOBAL: CARMA2_HW 0x00589830
const br_scalar gFloat_00589830 = 0.707107f;

// GLOBAL: CARMA2_HW 0x00589834
const br_scalar gFloat_00589834 = -0.707107f;

// GLOBAL: CARMA2_HW 0x00589838
const double gDouble_00589838 = 0.0009;

// GLOBAL: CARMA2_HW 0x00589840
const br_scalar gFloat_00589840 = -2.8985507f;

// GLOBAL: CARMA2_HW 0x00589844
const br_scalar gFloat_00589844 = 0.06f;

// GLOBAL: CARMA2_HW 0x00589848
const br_scalar gFloat_00589848 = 0.001f;

// GLOBAL: CARMA2_HW 0x0058984c
const br_scalar gFloat_0058984c = 0.0002f;

// GLOBAL: CARMA2_HW 0x005895c0
const br_scalar gFlyCarZero = 0.0f;

// GLOBAL: CARMA2_HW 0x00589920
const double gFlyCarRadiansToAngle = 10430.37835047045;

// GLOBAL: CARMA2_HW 0x00589928
const br_scalar gFlyCarCollisionStep = -0.05f;

// GLOBAL: CARMA2_HW 0x0058992c
const br_scalar gFlyCarCollisionStep2 = -0.05f;

// GLOBAL: CARMA2_HW 0x00589930
const double gFlyCarRadiansToAngleNeg = -10430.37835047045;

// GLOBAL: CARMA2_HW 0x0058f704
int gFlyCarMode = 2;

// GLOBAL: CARMA2_HW 0x00679414
br_scalar gFlyCarAngularVelocity;

extern br_scalar gFloat_005896d4;

// GLOBAL: CARMA2_HW 0x00679310
br_scalar gManual_camera_yaw;

// GLOBAL: CARMA2_HW 0x00679314
br_scalar gManual_camera_dolly;

// GLOBAL: CARMA2_HW 0x00679318
br_scalar gManual_camera_vertical;

// GLOBAL: CARMA2_HW 0x0067935c
int gCrash_noise_volume;

// GLOBAL: CARMA2_HW 0x00679410
int gCrash_noise_tag;

// GLOBAL: CARMA2_HW 0x00589410
const br_scalar gManual_camera_turn_step = 0.00025f;

// GLOBAL: CARMA2_HW 0x00589414
const br_scalar gManual_camera_reverse_step = -0.00025f;

// GLOBAL: CARMA2_HW 0x00589418
const br_scalar gFLOAT_00589418 = 0.0f;

// GLOBAL: CARMA2_HW 0x0058941c
const br_scalar gManual_camera_min_height = -10.0f;

// GLOBAL: CARMA2_HW 0x00589428
const double gHalf_00589428 = 0.5;

// GLOBAL: CARMA2_HW 0x00589430
const br_scalar gFLOAT_00589430 = 2.384185791015625e-7f;

// GLOBAL: CARMA2_HW 0x00589438
const double gOne_00589438 = 1.0;

// GLOBAL: CARMA2_HW 0x00589448
const double gRadiansToAngle_00589448 = 10430.378350470453;

// GLOBAL: CARMA2_HW 0x00589478
const double gDOUBLE_00589478 = 102.91955471539592;

// GLOBAL: CARMA2_HW 0x0058948c
const br_scalar gFLOAT_0058948c = 25.0f;

// GLOBAL: CARMA2_HW 0x005894a8
const double gDOUBLE_005894a8 = 205.83910943079184;

// GLOBAL: CARMA2_HW 0x00589400
const double gDegreesToAngle_00589400 = 182.04444444444445;

// GLOBAL: CARMA2_HW 0x00589460
const double gSwing_forward_speed_threshold = 0.0001;

// GLOBAL: CARMA2_HW 0x005894f0
const double gSwing_reverse_speed_threshold = 0.0006;

// GLOBAL: CARMA2_HW 0x00589510
const float gSwing_milliseconds_to_seconds = 0.001f;

// GLOBAL: CARMA2_HW 0x00589528
const double gSwing_fast_acceleration = 0.06;

// GLOBAL: CARMA2_HW 0x00589530
const double gSwing_slow_acceleration = 0.04;

// GLOBAL: CARMA2_HW 0x00589538
const double gSwing_reverse_acceleration_time = 200.0;

// GLOBAL: CARMA2_HW 0x00589540
const float gSwing_negative_min_angular_speed = -0.0872664600610733f;

// GLOBAL: CARMA2_HW 0x00589548
const double gSwing_initial_acceleration_time = 50.0;

// GLOBAL: CARMA2_HW 0x00589550
const double gSwing_turn_dot_threshold = -0.7;

// GLOBAL: CARMA2_HW 0x00589558
const double gSwing_turn_speed_threshold = 0.8;

// GLOBAL: CARMA2_HW 0x00589560
const double gSwing_fast_max_degrees = 40.0;

// GLOBAL: CARMA2_HW 0x00589568
const double gSwing_slow_max_degrees = 10.0;

// GLOBAL: CARMA2_HW 0x0058f680
const int gCrash_noise_sound_ids[5] = {
    5000,
    5001,
    5002,
    5003,
    5004,
};

// GLOBAL: CARMA2_HW 0x0058f698
const int gINT_0058f698[3] = {
    5010,
    5011,
    5012,
};

// GLOBAL: CARMA2_HW 0x0058f6a8
float gFloat_0058f6a8 = 0.2f;

// GLOBAL: CARMA2_HW 0x00679400
int gINT_00679400;

// GLOBAL: CARMA2_HW 0x00679404
int gINT_00679404;

// GLOBAL: CARMA2_HW 0x00589508
const double gBrAngleToRadiansScale = 0.00009587379924285257;

// GLOBAL: CARMA2_HW 0x005895a8
const double gManualCameraPickScreenScale = 0.004166666666666667;

// GLOBAL: CARMA2_HW 0x00589650
const br_scalar gFloat_00589650 = 0.5f;

// GLOBAL: CARMA2_HW 0x005896d0
const br_scalar gFloat_005896d0 = 200.0f;

// GLOBAL: CARMA2_HW 0x00589858
const double gDouble_00589858 = 1.2;

// GLOBAL: CARMA2_HW 0x00589860
const double gDouble_00589860 = 0.9;

// GLOBAL: CARMA2_HW 0x00589868
const br_scalar gFloat_00589868 = 0.2f;

// GLOBAL: CARMA2_HW 0x00589870
const double gDouble_00589870 = -0.7;

// GLOBAL: CARMA2_HW 0x00589878
const double gDouble_00589878 = 1.4285714285714286;

// GLOBAL: CARMA2_HW 0x00589880
const br_scalar gFloat_00589880 = 1.5f;

// GLOBAL: CARMA2_HW 0x00589888
const double gDouble_00589888 = 0.003;

// GLOBAL: CARMA2_HW 0x00661678
const br_vector3 gVector3_00661678 = { { 0.f, 1.f, 0.f } };

// GLOBAL: CARMA2_HW 0x00589a38
const double gDOUBLE_00589a38 = 0.14492753623188406;

// GLOBAL: CARMA2_HW 0x00589af8
const double gDOUBLE_00589af8 = 6.9;

// GLOBAL: CARMA2_HW 0x00589b00
const double gDOUBLE_00589b00 = 0.0054931640625;

// GLOBAL: CARMA2_HW 0x00589b08
const br_scalar gFLOAT_00589b08 = 180.0f;

// GLOBAL: CARMA2_HW 0x00589b0c
const br_scalar gFLOAT_00589b0c = 360.0f;

// GLOBAL: CARMA2_HW 0x00589b10
const br_scalar gFLOAT_00589b10 = 0.03f;

// GLOBAL: CARMA2_HW 0x00589440
const br_scalar gFLOAT_00589440 = 1.0f;

// GLOBAL: CARMA2_HW 0x005895c4
const br_scalar gFloat_005895c4 = 0.4f;

// GLOBAL: CARMA2_HW 0x005895d0
const br_scalar gFloat_005895d0 = -30000.0f;

// GLOBAL: CARMA2_HW 0x005895e8
const br_scalar gFloat_005895e8 = 2.384185791015625e-7f;

// GLOBAL: CARMA2_HW 0x00589618
const double gDouble_00589618 = 0.1;

// GLOBAL: CARMA2_HW 0x00589630
const double gDouble_00589630 = -0.5;

// GLOBAL: CARMA2_HW 0x00589640
const br_scalar gFloat_00589640 = -1.0e-8f;

// GLOBAL: CARMA2_HW 0x00589688
const double gDouble_00589688 = 0.14492753623188406;

// GLOBAL: CARMA2_HW 0x005896a0
const double gDouble_005896a0 = 0.6;

// GLOBAL: CARMA2_HW 0x005896ac
const br_scalar gFloat_005896ac = 0.0001f;

// GLOBAL: CARMA2_HW 0x005896b4
const br_scalar gFloat_005896b4 = 6.9f;

// GLOBAL: CARMA2_HW 0x005896f4
const br_scalar gFloat_005896f4 = -0.5f;

// GLOBAL: CARMA2_HW 0x00589728
const double gDouble_00589728 = -6.9;

// GLOBAL: CARMA2_HW 0x00589788
const br_scalar gFloat_00589788 = 0.1f;

// GLOBAL: CARMA2_HW 0x005897b8
const br_scalar gFloat_005897b8 = 512.0f;

// GLOBAL: CARMA2_HW 0x005897bc
const br_scalar gFloat_005897bc = 0.00002358490566037736f;

// GLOBAL: CARMA2_HW 0x005897c0
const br_scalar gFloat_005897c0 = -0.01f;

// GLOBAL: CARMA2_HW 0x005897c4
const br_scalar gFloat_005897c4 = 5.0f;

// GLOBAL: CARMA2_HW 0x005897c8
const br_scalar gFloat_005897c8 = 240000.0f;

// GLOBAL: CARMA2_HW 0x005897cc
const br_scalar gFloat_005897cc = 0.04f;

// GLOBAL: CARMA2_HW 0x005897d0
const br_scalar gFloat_005897d0 = 47.61f;

// GLOBAL: CARMA2_HW 0x005897d4
const br_scalar gFloat_005897d4 = 0.0125f;

// GLOBAL: CARMA2_HW 0x005897d8
const br_scalar gFloat_005897d8 = 0.1f;

// GLOBAL: CARMA2_HW 0x005897dc
const br_scalar gFloat_005897dc = 4.0f;

// GLOBAL: CARMA2_HW 0x005897e0
const br_scalar gFloat_005897e0 = 0.99f;

// GLOBAL: CARMA2_HW 0x005897e4
const br_scalar gFloat_005897e4 = 20.0f;

// GLOBAL: CARMA2_HW 0x005897e8
const br_scalar gFloat_005897e8 = 60.0f;

// GLOBAL: CARMA2_HW 0x005897ec
const br_scalar gFloat_005897ec = 0.01f;

// GLOBAL: CARMA2_HW 0x005897f0
const br_scalar gFloat_005897f0 = 225.0f;

// GLOBAL: CARMA2_HW 0x005897f4
const br_scalar gFloat_005897f4 = -750.0f;

// GLOBAL: CARMA2_HW 0x005897f8
const br_scalar gFloat_005897f8 = 100.0f;

// GLOBAL: CARMA2_HW 0x00589850
const double gDouble_00589850 = 60.0;

// GLOBAL: CARMA2_HW 0x006793f8
br_scalar gStop_timer;

// GLOBAL: CARMA2_HW 0x006793fc
br_scalar gSlide_dist;

static int CheckForWall(br_vector3* start, br_vector3* end) {
    br_vector3 dir;
    br_material* material;
    br_vector3 normal;
    br_scalar d;

    BrVector3Sub(&dir, end, start);
    FindFace(start, &dir, &normal, &d, &material);
    return d <= 1.f;
}

#ifdef CARPOCALYPSE2_MATCHING
#endif
#ifdef CARPOCALYPSE2_MATCHING
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern void C2_HOOK_FASTCALL APTCPostCollisionTree(tPhysics_object* pNode);
extern int C2_HOOK_FASTCALL ARReplayPlaying(void);
extern void C2_HOOK_FASTCALL ActorFindFace(br_vector3* pPosition, br_vector3* pDir, br_actor* pWorld, br_vector3* nor, br_scalar* t, br_material** material, br_actor** actor);
extern tGroovidelic_spec* C2_HOOK_FASTCALL ActorsGroove(br_actor* pActor);
extern void C2_HOOK_FASTCALL ApplyWaterOmegaBrake(tPhysics_object* pObject, const br_vector3* pV);
extern float C2_HOOK_FASTCALL BashObject(tPhysics_object* pObject, br_actor* pActor, float pArg3, br_vector3 *pArg4, br_vector3* pArg5, br_vector3* pArg6, int pArg7, int pArg8);
extern int C2_HOOK_FASTCALL BoundsOverlapTest__finteray(br_bounds* b1, br_bounds* b2);
extern void C2_HOOK_CDECL BrMatrix34ApplyV();
extern void C2_HOOK_CDECL BrMatrix34Copy();
extern void C2_HOOK_CDECL BrMatrix34PreRotateX();
extern void C2_HOOK_CDECL BrMatrix34TApplyV();
extern void C2_HOOK_CDECL BrVector3SetFloat();
extern void C2_HOOK_FASTCALL CalcForce(tCar_spec* pCar, br_scalar pDt);
extern void C2_HOOK_FASTCALL CarInContactWithFox(tNet_game_player_info* pPlayer);
extern void C2_HOOK_FASTCALL CollideShitMine(tPhysics_object* pObject1, tPhysics_object* pObject2, float pCollision_speed);
extern void C2_HOOK_FASTCALL CrashEarnings(tCar_spec* pCar1, tCar_spec* pCar2);
extern void C2_HOOK_FASTCALL CrashNoise(br_vector3* pForce, br_vector3* pPosition, int pMaterial);
extern int C2_HOOK_FASTCALL DRS3ChangeVolume(int pChannel_id, int pVolume);
extern int C2_HOOK_FASTCALL DRS3SoundStillPlaying(int pTag);
extern tS3_sound_tag C2_HOOK_FASTCALL DRS3StartSound(tS3_outlet* pOutlet, tS3_sound_id pSound);
extern int C2_HOOK_FASTCALL DRS3StartSound3D(tS3_outlet* pOutlet, int pSound_id, const br_vector3* pInitial_position, const br_vector3* pInitial_velocity, int pRepeats, int pVolume, int pPitch, int pSpeed);
extern int C2_HOOK_FASTCALL DRS3StopSound(tS3_sound_tag pSound_tag);
extern void C2_HOOK_FASTCALL DRVector3Diminish(br_vector3* pV1, const br_vector3* pV2);
extern void C2_HOOK_FASTCALL DamageCarInDirection(tCar_spec* pCar, float* pPosition, float* pImpulse, int pCollision_with_car);
extern float C2_HOOK_FASTCALL DistanceFromFaceND(const br_vector3* pP, const br_vector3* pN, br_scalar pF);
extern void C2_HOOK_FASTCALL DoPratcamHit(br_vector3* pVelocity);
extern void C2_HOOK_FASTCALL DrMatrix34ApplyLPInverse(br_vector3* pDest, const br_vector3* pOrigin, const br_matrix34* pMatrix);
extern void C2_HOOK_FASTCALL FUN_0040e530(br_actor* pActor);
extern void C2_HOOK_FASTCALL FUN_0042d1e0(tPhysics_object* pObject, int pCount, br_vector3* pArg3, br_vector3* pArg4);
extern void C2_HOOK_FASTCALL FUN_0042d400(tCar_spec* pCar, int pPoint_count, const br_vector3* pPoints, const br_vector3* pForce, undefined4 pArg5);
extern void C2_HOOK_FASTCALL FUN_00434f60(br_vector3* pVec, void* pArg2);
extern void C2_HOOK_FASTCALL FUN_004d2320(tPhysics_object* pObject1, tPhysics_object* pObject2, void* pCollision_data, float pImpact, br_vector3* pPosition);
extern void C2_HOOK_FASTCALL FindFace(br_vector3* pPosition, br_vector3* pDir, br_vector3* nor, br_scalar* t, br_material** material);
extern void C2_HOOK_FASTCALL FlushSmashQueue(int pFlush_powerups);
extern int C2_HOOK_FASTCALL FullyDetachSnappedBits(struct tCollision_contact* pContacts, float* pImpulses, int pCount);
extern int C2_HOOK_FASTCALL GetCarCount(tVehicle_type pCategory);
extern tCar_spec* C2_HOOK_FASTCALL GetCarSpec(tVehicle_type pCategory, int pIndex);
extern br_actor* C2_HOOK_FASTCALL GetCharacterActorPtr(tPed_character_instance* pCharacter);
extern void C2_HOOK_FASTCALL GetOilFrictionFactors(tCar_spec* pCar, br_scalar* pFl, br_scalar* pFr, br_scalar* pRl, br_scalar* pRr);
extern tU32 C2_HOOK_FASTCALL GetRaceTime(void);
extern tU32 C2_HOOK_FASTCALL GetTotalTime(void);
extern int C2_HOOK_FASTCALL IRandomBetween(int pA, int pB);
extern int C2_HOOK_FASTCALL LineBoxColl(br_vector3* pStart, br_vector3* pEnd, br_bounds* pBounds, br_vector3* pPoint, br_scalar* pT);
extern void C2_HOOK_FASTCALL MultiRayCheckSingleFace(int pNum_rays, tFace_ref* pFace, br_vector3* ray_pos, br_vector3* ray_dir, br_vector3* normal, br_scalar* rt);
extern tNet_game_player_info* C2_HOOK_FASTCALL NetPlayerFromCar(tCar_spec *pCar);
extern tU32 C2_HOOK_FASTCALL PDGetTotalTime(void);
extern int C2_HOOK_FASTCALL PHILRemoveObject(tPhysics_object* pObject);
extern void C2_HOOK_FASTCALL PhysicsObjectApplyTorque(tPhysics_object* pObject, const br_vector3* pTorque);
extern void C2_HOOK_FASTCALL PipeSingleCarIncident(tCar_spec* pCar, br_vector3* pPosition, float pForce);
extern void C2_HOOK_STDCALL PipeSingleLocalCarIncident(br_scalar pArg);
extern void C2_HOOK_FASTCALL PipeSingleVector3(br_vector3* pDest, br_vector3* pValue);
extern void C2_HOOK_FASTCALL PointCameraAtCar(br_vector3* pPos, br_matrix34* pMat, float pFov_factor);
extern void C2_HOOK_FASTCALL PositionChildren(tPhysics_object *pCollision_info);
extern void C2_HOOK_FASTCALL PushObject(tPhysics_object* pObject, br_vector3* pPos, br_vector3* pV, br_vector3* pUp);
extern int C2_HOOK_FASTCALL ScaleCollisionImpulses(tCollision_contact* pContacts, float* pImpulses, int pCount, int* pIndices, int pNum_impacts, float pThreshold);
extern void C2_HOOK_FASTCALL SetCollisionInfoChildsDoNothing(tPhysics_object *pCollision_info, tU32 pDisable);
extern void C2_HOOK_FASTCALL SetCollisionInfoDoNothingChain(tPhysics_object *pCollision_info, tU32 pDisable);
extern int C2_HOOK_FASTCALL SetJoystickFFBForce(int pMagnitude);
extern int C2_HOOK_FASTCALL SetJoystickFFBSteeringForce(int pMagnitude);
extern int C2_HOOK_FASTCALL ShapeRayCast(const br_vector3* p1, const br_vector3* p2, const tPhysics_shape* pShape, br_vector3* pPos, float* pFactor, br_vector3* pNormal);
extern void C2_HOOK_FASTCALL SkidNoise(tCar_spec* pCar, int pSide, br_scalar pV, int pMaterial_index);
extern float C2_HOOK_FASTCALL SmashEnvironment(tPhysics_object* pObject, undefined4* pArg2, float pArg3, br_vector3* pArg4, br_vector3* pArg5, br_vector3* pArg6, int pArg7, int pArg8);
extern int C2_HOOK_FASTCALL TrySplitCarOnVerticalForce(tPhysics_joint_data* pJoint_data, float* pForces, int pCount);
extern void C2_HOOK_FASTCALL TwoCarsHitEachOther(tCar_spec* pA_car, tCar_spec* pAnother_car);
extern void C2_HOOK_FASTCALL UpdateCrushPainList(void);
extern void C2_HOOK_FASTCALL UpdateCrushTimers(void);
extern br_uint_8 bl;
extern tActionReplayCameraMode gAction_replay_camera_mode;
extern tCar_spec* gAction_replay_manual_camera_target_car;
extern br_actor* gAction_replay_manual_camera_target_character_actor;
extern tPedestrian* gAction_replay_manual_camera_target_pedestrian;
extern br_vector3 gAction_replay_manual_camera_target_position;
extern int gAction_replay_manual_camera_target_type;
extern br_actor* gCamera;
extern br_matrix34 gCamera_to_world;
extern int gCar_flying;
extern tCar_spec* gCar_to_view;
extern tNet_game_details* gCurrent_net_game;
extern tRace_info gCurrent_race;
extern float gGravity_multiplier;
extern int gIt_or_fox;
extern int gKey_mapping[77];
extern tNet_mode gNet_mode;
extern tNet_game_player_info gNet_players[12];
extern int gPed_count;
extern tPedestrian* gPedestrian_array;
extern float gPinball_factor;
extern tProgram_state gProgram_state;
extern br_actor* gTrack_actor;
extern int gUNK_006793d0;
extern int gUNK_0074cf98;
extern tS3_outlet* gXXX_outlet;
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern void C2_HOOK_CDECL BrMatrix34ApplyP();
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern int C2_HOOK_FASTCALL ARGetReplayDirection(void);
extern int C2_HOOK_FASTCALL ARReplayForwards(void);
extern int C2_HOOK_FASTCALL ARReplayIsReallyPaused(void);
extern br_actor* C2_HOOK_CDECL BrActorAdd();
extern br_actor* C2_HOOK_CDECL BrActorRemove();
extern br_material* C2_HOOK_CDECL BrMaterialFind();
extern void C2_HOOK_CDECL BrMatrix34Identity();
extern void C2_HOOK_FASTCALL ChangeAmbientPratcam(int pIndex);
extern int C2_HOOK_FASTCALL CollideCamera2(br_vector3* car_pos, br_vector3* cam_pos, br_vector3* old_camera_pos, int manual_move, tPhysics_object *collision_info);
extern int C2_HOOK_FASTCALL CollideCameraWithOtherCars(br_vector3* pPos, br_vector3* pCamera_pos);
extern void C2_HOOK_FAKE_THISCALL ControlBoundFunkGroove(int pSlot_number, undefined4 pArg2, float pValue);
extern float C2_HOOK_FAKE_THISCALL ControlBoundFunkGroovePlus(int pSlot_number, undefined4 pArg2, float pValue);
extern intptr_t C2_HOOK_FASTCALL DRActorEnumRecurse(br_actor* pActor, br_actor_enum_cbfn* callback, void* arg);
extern void C2_HOOK_FASTCALL DRVector3SafeCross(br_vector3* pDest, const br_vector3* pA, const br_vector3* pB);
extern void C2_HOOK_FASTCALL DoFancyHeadup(int pIndex);
extern void C2_HOOK_FASTCALL EarnCredits(int pAmount);
extern float C2_HOOK_STDCALL FRandomBetween(float pA, float pB);
extern br_scalar C2_HOOK_FASTCALL FastScalarSin(int pAngle_in_degrees);
extern int C2_HOOK_FASTCALL FindFacesInBox(tBounds* bnds, tFace_ref* face_list, int max_face, tWorld_callbacks* pWorld_callbacks);
extern void C2_HOOK_FASTCALL ForEveryCarMaterial(tCar_spec* pCar_spec, tMaterialMaybeUpdate_cbfn* pCallback, int pGrooves);
extern void C2_HOOK_FASTCALL GenerateContinuousSmoke(tCar_spec* pCar, int pWheel, tU32 pTime);
extern int C2_HOOK_FASTCALL GetOilSpillCount(void);
extern void C2_HOOK_FASTCALL GetOilSpillDetails(int pIndex, br_actor** pActor, br_scalar* pSize);
extern int C2_HOOK_FASTCALL GetPipeCarStateAtTime(tS32 pOffset, tS32* pMode, br_scalar* pTowards, undefined4* pData, tS32* pTime);
extern int C2_HOOK_FASTCALL GetRuntimeVariable(int pAddress);
extern void C2_HOOK_FASTCALL MungeSpecialVolume(tPhysics_object* pObject);
extern void C2_HOOK_FASTCALL PipeSingleGraphicalWheelStuff(tCar_spec* pCar);
extern int C2_HOOK_FASTCALL PointOutOfSight(const br_vector3* pPoint, undefined4 pArg2, br_scalar pMax_distance);
extern br_scalar C2_HOOK_STDCALL SRandomBetween(br_scalar pA, br_scalar pB);
extern br_scalar C2_HOOK_STDCALL SRandomPosNeg(br_scalar pN);
extern void C2_HOOK_FASTCALL ScanCarsPositions(tCar_spec* pCar, br_vector3* pSource_pos, br_scalar pMax_distance_sqr, tU32 pOffset_time, tU32 pTime_period, br_vector3* pCar_pos, tU32* pTime_returned);
extern int C2_HOOK_FASTCALL SetPixelmap(br_material* pMaterial);
extern void C2_HOOK_FASTCALL SwingCamera(br_matrix34* pM1, br_matrix34* pM2, br_vector3* pVn, br_vector3* pOmega, float pSpeed, float pSpeedo_speed, tU32 pTime_difference, tCar_spec* pCar);
extern void C2_HOOK_FASTCALL XZToColumnXZ(tU8* pColumn_x, tU8* pColumn_z, br_scalar pX, br_scalar pZ, tTrack_spec* pTrack_spec);
extern float C2_HOOK_STDCALL frac(float pN);
extern br_scalar gCamera_height;
extern int gCamera_reset;
extern int gCamera_sign;
extern int gCamera_type;
extern br_angle gCamera_yaw;
extern int gCountdown;
extern br_token_value* gDAT_00660148;
extern tU32 gFrame_period;
extern int gMap_view;
extern br_scalar gMin_camera_car_distance;
extern tU32 gPHIL_last_physics_tick;
extern int gPed_676914;
extern tU32 gRace_finished;
extern int gThis_net_player_index;
extern br_vector3 gView_direction;
extern float gYon_squared;
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern void C2_HOOK_FASTCALL AREndPipingSession(void);
extern void C2_HOOK_FASTCALL ARStartPipingSession(tPipe_chunk_type pType);
extern void C2_HOOK_FASTCALL AddDrag(tCar_spec* pCar, tPhysics_object* pObject, br_scalar pDt);
extern void C2_HOOK_CDECL BrMatrix34Mul();
extern void C2_HOOK_CDECL BrMatrix34PreRotateY();
extern void C2_HOOK_CDECL BrMatrix34PreTranslate();
extern void C2_HOOK_CDECL BrMatrix34RotateY();
extern void C2_HOOK_FASTCALL CalcEngineForce(tCar_spec* pCar, br_scalar pDt);
extern void C2_HOOK_FASTCALL ClearSplashes(tPhysics_object* pObject);
extern void C2_HOOK_FASTCALL CompressMatrix34(tCompressed_matrix3* pCompressed_matrix3, int* pInactive, const br_matrix34* pMatrix);
extern void C2_HOOK_FASTCALL CreatePuffOfSmoke(br_vector3* pPos, br_vector3* pV, float pStrength, float pDecay_factor, int pType);
extern void C2_HOOK_FASTCALL DisableCar(tCar_spec* pCar);
extern void C2_HOOK_FASTCALL DragChildren(tCar_spec* pCar, tPhysics_object* pChild);
extern void C2_HOOK_FASTCALL DronePreCollisionStuff(void);
extern void C2_HOOK_FASTCALL ExpandMatrix34(br_matrix34* pMatrix, const tCompressed_matrix3* pCompressed, int pInactive);
extern void C2_HOOK_FASTCALL FindBestY(br_vector3* pPosition, br_actor* pWorld, br_scalar pStarting_height, br_scalar* pNearest_y_above, br_scalar* pNearest_y_below, br_model** pNearest_above_model, br_model** pNearest_below_model, int* pNearest_above_face_index, int* pNearest_below_face_index);
extern void C2_HOOK_FASTCALL FreezeCamera(void);
extern void C2_HOOK_FASTCALL GetFacesInBox(tPhysics_object* pCollision, tWorld_callbacks* pWorld_callbacks);
extern void C2_HOOK_FASTCALL GetNewBoundingBox(br_bounds* b2, br_bounds* b1, br_matrix34* m);
extern void C2_HOOK_FASTCALL MinePreCollisionStuff(void);
extern void C2_HOOK_FASTCALL MoveAndCollideCar(tCar_spec* pCar, br_scalar pDt);
extern void C2_HOOK_FASTCALL MoveAndCollideNonCar(tNon_car_spec* pNon_car, br_scalar pDt);
extern float C2_HOOK_FASTCALL PHILGetObjectProperty(tPhysics_object *pCollision_info, int pParam);
extern void C2_HOOK_FASTCALL PedPreCollisionStuff(void);
extern int C2_HOOK_FASTCALL PercentageChance(int pC);
extern void C2_HOOK_FASTCALL PhysicsObjectMoveVelocityList(tPhysics_object* pObject);
extern int C2_HOOK_FASTCALL PhysicsObjectRecurse(tPhysics_object* pCollision_info, tEnumCollision_cbfn* pCallback, void* pUser_data);
extern void C2_HOOK_FASTCALL PossibleService(void);
extern void C2_HOOK_FASTCALL SetCollisionFlagsAndStuff(tCar_spec* pCar);
extern void C2_HOOK_FASTCALL SkidMark(tCar_spec* pCar_spec, int pWheel_num);
extern void C2_HOOK_FASTCALL TestAutoSpecialVolume(tPhysics_object* pObject);
extern int C2_HOOK_FASTCALL TestForNan(const float* f);
#endif
#ifdef CARPOCALYPSE2_MATCHING
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern void C2_HOOK_FASTCALL ForceRebuildActiveCarList(void);
extern int C2_HOOK_FASTCALL PHILDoPhysics(tPhysics_callbacks* pCallbacks, tU32 pLast_tick_time, tU32 pFrame_period);
extern void C2_HOOK_FASTCALL RecordLastDamage(tCar_spec* pCar);
extern void C2_HOOK_FASTCALL SendCarData(tU32 pNext_frame_time);
extern void C2_HOOK_FASTCALL SendMines(tU32 pNext_frame_time);
extern void C2_HOOK_FASTCALL SetSmokeLastDamageLevel(tCar_spec* pCar);
extern int C2_HOOK_FASTCALL TimeToSendData(void);
extern int gAR_camera_type;
extern br_actor* gAdditional_actors;
extern int gFace_num__car;
extern br_vector3 gInitial_position;
extern tPhysics_object* gList_collision_infos;
extern int gNumber_of_net_players;
extern tU32 gPalette_fade_time;
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern void C2_HOOK_CDECL BrMatrix34PostRotateY();
extern void C2_HOOK_CDECL BrMatrix34PreRotateZ();
extern void C2_HOOK_FASTCALL InitialiseExternalCamera(void);
extern int C2_HOOK_FASTCALL PDKeyDown(int pKey_index);
extern void C2_HOOK_FASTCALL UpdateChildTransforms(tPhysics_object* pObject, br_matrix34* pParent_matrix);
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern char gData_006792fc[];
extern char gData_0067933c[];
extern char gData_00679340[];
extern char gDouble_00589468[];
extern char gDouble_005894a0[];
extern char gDouble_005894b0[];
extern char gDouble_005894b8[];
extern char gDouble_005894c8[];
extern char gDouble_005894d0[];
extern char gDouble_005894d8[];
extern char gDouble_005894e8[];
extern char gDouble_00589500[];
extern char gDouble_00589580[];
extern char gDouble_005895b8[];
extern char gDouble_005895d8[];
extern char gDouble_005895e0[];
extern char gDouble_00589600[];
extern char gDouble_00589608[];
extern char gDouble_00589610[];
extern char gDouble_00589648[];
extern char gDouble_00589658[];
extern char gDouble_00589670[];
extern char gDouble_00589678[];
extern char gDouble_00589680[];
extern char gDouble_005896c0[];
extern char gDouble_005896e0[];
extern char gDouble_005896f8[];
extern char gDouble_00589700[];
extern char gDouble_00589708[];
extern char gDouble_00589710[];
extern char gDouble_00589718[];
extern char gDouble_00589720[];
extern char gDouble_00589730[];
extern char gDouble_00589748[];
extern char gDouble_00589750[];
extern char gDouble_00589758[];
extern char gDouble_00589768[];
extern char gDouble_00589770[];
extern char gDouble_00589778[];
extern char gDouble_00589780[];
extern char gDouble_00589890[];
extern char gDouble_005898b0[];
extern char gDouble_005898b8[];
extern char gDouble_005898c0[];
extern char gDouble_005898c8[];
extern char gDouble_005898d8[];
extern char gDouble_005898e0[];
extern char gDouble_005898e8[];
extern char gFloat_00589420[];
extern char gFloat_00589470[];
extern char gFloat_00589480[];
extern char gFloat_00589484[];
extern char gFloat_00589488[];
extern char gFloat_00589494[];
extern char gFloat_00589498[];
extern char gFloat_0058949c[];
extern char gFloat_005894c0[];
extern char gFloat_005894e0[];
extern char gFloat_005894f8[];
extern char gFloat_005894fc[];
extern char gFloat_00589514[];
extern char gFloat_00589518[];
extern char gFloat_0058951c[];
extern char gFloat_00589520[];
extern char gFloat_00589524[];
extern char gFloat_00589570[];
extern char gFloat_00589574[];
extern char gFloat_00589578[];
extern char gFloat_0058957c[];
extern char gFloat_00589588[];
extern char gFloat_00589590[];
extern char gFloat_00589594[];
extern char gFloat_00589598[];
extern char gFloat_0058959c[];
extern char gFloat_005895a0[];
extern char gFloat_005895b4[];
extern char gFloat_005895c8[];
extern char gFloat_005895cc[];
extern char gFloat_005895d4[];
extern char gFloat_005895fc[];
extern char gFloat_00589620[];
extern char gFloat_00589624[];
extern char gFloat_00589654[];
extern char gFloat_00589660[];
extern char gFloat_00589664[];
extern char gFloat_00589690[];
extern char gFloat_005896b0[];
extern char gFloat_005896c8[];
extern char gFloat_005896cc[];
extern char gFloat_005896e8[];
extern char gFloat_005896ec[];
extern char gFloat_005896f0[];
extern char gFloat_00589764[];
extern char gFloat_0058978c[];
extern char gFloat_00589804[];
extern char gFloat_00589898[];
extern char gFloat_005898a0[];
extern char gFloat_005898a4[];
extern char gFloat_005898a8[];
extern char gFloat_005898ac[];
extern char gFloat_005898d0[];
extern char gFloat_005898f0[];
extern char gFloat_005898f4[];
extern char gFloat_005898f8[];
extern char gFloat_005898fc[];
extern char gFloat_00589900[];
extern char gFloat_00589904[];
extern char gFloat_00589938[];
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern char gMatchData_006792fc[];
extern char gMatchData_0067933c[];
extern char gMatchData_00679340[];
extern char gMatchDouble_00589468[];
extern char gMatchDouble_005894a0[];
extern char gMatchDouble_005894b0[];
extern char gMatchDouble_005894b8[];
extern char gMatchDouble_005894c8[];
extern char gMatchDouble_005894d0[];
extern char gMatchDouble_005894d8[];
extern char gMatchDouble_005894e8[];
extern char gMatchDouble_00589500[];
extern char gMatchDouble_00589580[];
extern char gMatchDouble_005895b8[];
extern char gMatchDouble_005895d8[];
extern char gMatchDouble_005895e0[];
extern char gMatchDouble_00589600[];
extern char gMatchDouble_00589608[];
extern char gMatchDouble_00589610[];
extern char gMatchDouble_00589648[];
extern char gMatchDouble_00589658[];
extern char gMatchDouble_00589670[];
extern char gMatchDouble_00589678[];
extern char gMatchDouble_00589680[];
extern char gMatchDouble_005896c0[];
extern char gMatchDouble_005896e0[];
extern char gMatchDouble_005896f8[];
extern char gMatchDouble_00589700[];
extern char gMatchDouble_00589708[];
extern char gMatchDouble_00589710[];
extern char gMatchDouble_00589718[];
extern char gMatchDouble_00589720[];
extern char gMatchDouble_00589730[];
extern char gMatchDouble_00589748[];
extern char gMatchDouble_00589750[];
extern char gMatchDouble_00589758[];
extern char gMatchDouble_00589768[];
extern char gMatchDouble_00589770[];
extern char gMatchDouble_00589778[];
extern char gMatchDouble_00589780[];
extern char gMatchDouble_00589890[];
extern char gMatchDouble_005898b0[];
extern char gMatchDouble_005898b8[];
extern char gMatchDouble_005898c0[];
extern char gMatchDouble_005898c8[];
extern char gMatchDouble_005898d8[];
extern char gMatchDouble_005898e0[];
extern char gMatchDouble_005898e8[];
extern char gMatchFloat_00589420[];
extern char gMatchFloat_00589470[];
extern char gMatchFloat_00589480[];
extern char gMatchFloat_00589484[];
extern char gMatchFloat_00589488[];
extern char gMatchFloat_00589494[];
extern char gMatchFloat_00589498[];
extern char gMatchFloat_0058949c[];
extern char gMatchFloat_005894c0[];
extern char gMatchFloat_005894e0[];
extern char gMatchFloat_005894f8[];
extern char gMatchFloat_005894fc[];
extern char gMatchFloat_00589514[];
extern char gMatchFloat_00589518[];
extern char gMatchFloat_0058951c[];
extern char gMatchFloat_00589520[];
extern char gMatchFloat_00589524[];
extern char gMatchFloat_00589570[];
extern char gMatchFloat_00589574[];
extern char gMatchFloat_00589578[];
extern char gMatchFloat_0058957c[];
extern char gMatchFloat_00589588[];
extern char gMatchFloat_00589590[];
extern char gMatchFloat_00589594[];
extern char gMatchFloat_00589598[];
extern char gMatchFloat_0058959c[];
extern char gMatchFloat_005895a0[];
extern char gMatchFloat_005895b4[];
extern char gMatchFloat_005895c8[];
extern char gMatchFloat_005895cc[];
extern char gMatchFloat_005895d4[];
extern char gMatchFloat_005895fc[];
extern char gMatchFloat_00589620[];
extern char gMatchFloat_00589624[];
extern char gMatchFloat_00589654[];
extern char gMatchFloat_00589660[];
extern char gMatchFloat_00589664[];
extern char gMatchFloat_00589690[];
extern char gMatchFloat_005896b0[];
extern char gMatchFloat_005896c8[];
extern char gMatchFloat_005896cc[];
extern char gMatchFloat_005896e8[];
extern char gMatchFloat_005896ec[];
extern char gMatchFloat_005896f0[];
extern char gMatchFloat_00589764[];
extern char gMatchFloat_0058978c[];
extern char gMatchFloat_00589804[];
extern char gMatchFloat_00589898[];
extern char gMatchFloat_005898a0[];
extern char gMatchFloat_005898a4[];
extern char gMatchFloat_005898a8[];
extern char gMatchFloat_005898ac[];
extern char gMatchFloat_005898d0[];
extern char gMatchFloat_005898f0[];
extern char gMatchFloat_005898f4[];
extern char gMatchFloat_005898f8[];
extern char gMatchFloat_005898fc[];
extern char gMatchFloat_00589900[];
extern char gMatchFloat_00589904[];
extern char gMatchFloat_00589938[];
#endif
// FUNCTION: CARMA2_HW 0x004105f0
void C2_NAKED C2_HOOK_FASTCALL SetUpPanningCamera(tCar_spec* c) {
#ifndef CARPOCALYPSE2_MATCHING
    br_vector3 pos;
    br_vector3 perp;
    br_vector3 dir;
    br_vector3 normal;
    br_scalar d;
    br_material* material;
    br_vector3 tv;
    br_vector3 tv2;
    br_vector3 left;
    br_vector3 right;
    br_vector3 car_centre;
    br_scalar ts;
    tU32 time;
    tU32 time_step;
    tU32 t;
    tU32 t2;
    br_matrix34* m1;

    m1 = &c->car_master_actor->t.t.mat;
    gCamera_incident_flag = 0;
    ScanCarsPositions(c, &c->pos, 411.678222f, -1, 5000, &pos, &time);
    BrVector3Sub(&dir, &pos, &c->pos);
    if (GetTotalTime() < time) {
        time_step = time - GetTotalTime();
    } else {
        time_step = GetTotalTime() - time;
    }
    time_step *= SRandomBetween(0.8f, 1.5f);
    if (BrVector3LengthSquared(&dir) < 0.01 || time == 0) {
        BrVector3Negate(&dir, (br_vector3*)&m1->m[2][0]);
        BrVector3Copy(&car_centre, &c->pos);
        time_step = 0;
    } else {
        ScanCarsPositions(c, &c->pos, 102.919556f, -1, time_step / 2, &car_centre, &t);
        if (t == 0) {
            BrVector3Copy(&car_centre, &c->pos);
        }
    }
    BrVector3SetFloat(&tv, 0.f, 1.f, 0.f);
    BrVector3Cross(&perp, &tv, &dir);
    ts = BrVector3Length(&perp);
    if (ts < 10.f) {
        return;
    }
    ts = 2.f / ts;
    ts *= SRandomBetween(0.33333334f, 1.f);
    BrVector3Scale(&perp, &perp, ts);
    ts = SRandomBetween(0.33333334f, 1.f) * 2.f;
    BrVector3Set(&tv, 0.f, ts, 0.f);
    BrVector3Add(&tv, &car_centre, &tv);
    BrVector3Add(&left, &tv, &perp);
    BrVector3Sub(&right, &tv, &perp);
    CollideCamera2(&car_centre, &left, NULL, 1, NULL);
    CollideCamera2(&car_centre, &right, NULL, 1, NULL);
    BrVector3Sub(&tv, &left, &car_centre);
    BrVector3Sub(&tv2, &right, &car_centre);
    if (BrVector3LengthSquared(&tv) + SRandomPosNeg(.01f) > BrVector3LengthSquared(&tv2)) {
        BrVector3Copy(&gCamera->t.t.translate.t, &left);
    } else {
        BrVector3Copy(&gCamera->t.t.translate.t, &right);
    }
    if (time != 0) {
        if (CheckForWall(&c->pos, &gCamera->t.t.translate.t)) {
            ScanCarsPositions(c, &c->pos, 10000.f, -1, 1000, &tv, &t2);
            CollideCamera2(&tv, &gCamera->t.t.translate.t, NULL, 1, NULL);
        }
    }
    if (time != 0) {
        if (CheckForWall(&pos, &gCamera->t.t.translate.t)) {
            time_step = time_step / 16;
            BrVector3Copy(&tv, &car_centre);
            do {
                ScanCarsPositions(c, &tv, 10000.f, abs((tS32)t - (tS32)GetTotalTime()), time_step, &tv2, &t2);
                t += (tS32)(ARGetReplayDirection() ? 1 : -1) * time_step;
                BrVector3Copy(&tv, &tv2);
            } while (!CheckForWall(&tv, &gCamera->t.t.translate.t) && t < GetTotalTime() + 5000);
            gSwitch_time = t;
            return;
        }
    }
    if (time == 0) {
        time = 5000;
    }
    gSwitch_time = time;
#else
    __asm {
            sub esp, 0x7c
            push ebx
            push ebp
            push esi
            mov esi, ecx
            lea eax, [esp + 0xc]
            push edi
            mov ebp, dword ptr [esi + 0x10]
            lea ecx, [esp + 0x74]
            push eax
            push ecx
            lea ebx, [esi + 0x4c]
            push 0x1388
            push -1
            push 0x43cdd6d0
            mov edx, ebx
            mov ecx, esi
            add ebp, 0x2c
            mov dword ptr [gCamera_incident_flag], 0
            call ScanCarsPositions
            fld dword ptr [esp + 0x74]
            _emit 0xd8
        _emit 0x23
            fstp dword ptr [esp + 0x44]
            fld dword ptr [esp + 0x78]
            fsub dword ptr [esi + 0x50]
            fstp dword ptr [esp + 0x48]
            fld dword ptr [esp + 0x7c]
            fsub dword ptr [esi + 0x54]
            fstp dword ptr [esp + 0x4c]
            call GetTotalTime
            cmp eax, dword ptr [esp + 0x10]
            jae L00410661
            call GetTotalTime
            mov edi, dword ptr [esp + 0x10]
            jmp L0041066c
    L00410661:
            call GetTotalTime
            mov edi, eax
            mov eax, dword ptr [esp + 0x10]
    L0041066c:
            push 0x3fc00000
            push 0x3f4ccccd
            sub edi, eax
            call SRandomBetween
            mov dword ptr [esp + 0x20], edi
            mov dword ptr [esp + 0x24], 0
            fimul dword ptr [esp + 0x20]
            call _ftol
            fld dword ptr [esp + 0x48]
            fld dword ptr [esp + 0x44]
            fmul dword ptr [esp + 0x44]
            fld dword ptr [esp + 0x4c]
            fxch st(2)
            fmul dword ptr [esp + 0x48]
            fxch st(2)
            fmul dword ptr [esp + 0x4c]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            mov edi, eax
            faddp st(1), st(0)
            fcomp qword ptr [gMatchDouble_005894b0]
            fnstsw ax
            test ah, 1
            jne L0041070a
            mov eax, dword ptr [esp + 0x10]
            test eax, eax
            je L0041070a
            lea edx, [esp + 0x14]
            mov ecx, edi
            lea eax, [esp + 0x38]
            push edx
            shr ecx, 1
            push eax
            push ecx
            push -1
            push 0x42cdd6d0
            mov edx, ebx
            mov ecx, esi
            call ScanCarsPositions
            mov eax, dword ptr [esp + 0x14]
            test eax, eax
            jne L0041073b
            mov edx, dword ptr [ebx]
            mov eax, dword ptr [esi + 0x50]
            mov ecx, dword ptr [esi + 0x54]
            mov dword ptr [esp + 0x38], edx
            mov dword ptr [esp + 0x3c], eax
            mov dword ptr [esp + 0x40], ecx
            jmp L0041073b
    L0041070a:
            fld dword ptr [ebp + 0x18]
            fchs
            fstp dword ptr [esp + 0x44]
            fld dword ptr [ebp + 0x1c]
            mov edx, dword ptr [ebx]
            mov eax, dword ptr [esi + 0x50]
            mov ecx, dword ptr [esi + 0x54]
            xor edi, edi
            fchs
            fstp dword ptr [esp + 0x48]
            fld dword ptr [ebp + 0x20]
            fchs
            fstp dword ptr [esp + 0x4c]
            mov dword ptr [esp + 0x38], edx
            mov dword ptr [esp + 0x3c], eax
            mov dword ptr [esp + 0x40], ecx
    L0041073b:
            push 0
            push 0x3f800000
            lea edx, [esp + 0x34]
            push 0
            push edx
            call BrVector3SetFloat
            fld dword ptr [esp + 0x40]
            fld dword ptr [esp + 0x44]
            fld dword ptr [esp + 0x44]
            fld dword ptr [esp + 0x3c]
            fxch st(3)
            fmul dword ptr [esp + 0x5c]
            fld dword ptr [esp + 0x3c]
            fxch st(3)
            fmul dword ptr [esp + 0x58]
            fld dword ptr [esp + 0x40]
            fxch st(1)
            fsubp st(2), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x54]
            fxch st(1)
            fstp dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x30]
            fmul dword ptr [esp + 0x30]
            fxch st(4)
            fmul dword ptr [esp + 0x5c]
            fxch st(3)
            fmul dword ptr [esp + 0x58]
            fxch st(2)
            fmul dword ptr [esp + 0x54]
            fxch st(3)
            fsubp st(1), st(0)
            add esp, 0x10
            fst dword ptr [esp + 0x24]
            fxch st(2)
            fsubp st(1), st(0)
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            fxch st(1)
            fst dword ptr [esp + 0x28]
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsqrt
            fst dword ptr [esp + 0x18]
            fcomp dword ptr [gMatchFloat_00589470]
            fnstsw ax
            test ah, 1
            jne L00410bcc
            push 0x3f800000
            push 0x3eaaaaab
            call SRandomBetween
            fld dword ptr [gMatchFloat_00589484]
            fdiv dword ptr [esp + 0x18]
            push 0x3f800000
            push 0x3eaaaaab
            fmulp st(1), st(0)
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            fmul dword ptr [esp + 0x2c]
            fxch st(2)
            fmul dword ptr [esp + 0x30]
            fxch st(1)
            fstp dword ptr [esp + 0x28]
            fxch st(1)
            fstp dword ptr [esp + 0x2c]
            fstp dword ptr [esp + 0x30]
            call SRandomBetween
            fadd st(0), st(0)
            fld dword ptr [esp + 0x3c]
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            mov eax, dword ptr [esp + 0x38]
            push 0
            fadd dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x44]
            fxch st(1)
            mov dword ptr [esp + 0x30], eax
            fld dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x30]
            fadd dword ptr [esp + 0x24]
            fxch st(1)
            fsub dword ptr [esp + 0x24]
            fxch st(2)
            fst dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x34]
            fxch st(1)
            fadd dword ptr [esp + 0x28]
            fxch st(1)
            fsub dword ptr [esp + 0x28]
            fxch st(4)
            fst dword ptr [esp + 0x38]
            fld dword ptr [esp + 0x38]
            fxch st(3)
            fstp dword ptr [esp + 0x60]
            push 1
            push 0
            fadd dword ptr [esp + 0x34]
            fxch st(2)
            fsub dword ptr [esp + 0x34]
            fxch st(1)
            fstp dword ptr [esp + 0x6c]
            fxch st(1)
            fstp dword ptr [esp + 0x70]
            fxch st(1)
            fstp dword ptr [esp + 0x74]
            fxch st(1)
            fstp dword ptr [esp + 0x78]
            lea edx, [esp + 0x68]
            lea ecx, [esp + 0x44]
            fstp dword ptr [esp + 0x7c]
            call CollideCamera2
            lea edx, [esp + 0x68]
            lea ecx, [esp + 0x38]
            push 0
            push 1
            push 0
            call CollideCamera2
            fld dword ptr [esp + 0x5c]
            fld dword ptr [esp + 0x60]
            fld dword ptr [esp + 0x64]
            fld dword ptr [esp + 0x68]
            fld dword ptr [esp + 0x6c]
            fxch st(4)
            fsub dword ptr [esp + 0x38]
            fxch st(3)
            fsub dword ptr [esp + 0x3c]
            fxch st(2)
            fsub dword ptr [esp + 0x40]
            fxch st(1)
            fsub dword ptr [esp + 0x38]
            fxch st(4)
            fsub dword ptr [esp + 0x3c]
            fxch st(3)
            fstp dword ptr [esp + 0x2c]
            fxch st(1)
            fstp dword ptr [esp + 0x30]
            push 0x3c23d70a
            fstp dword ptr [esp + 0x38]
            fxch st(1)
            fstp dword ptr [esp + 0x54]
            fstp dword ptr [esp + 0x58]
            fld dword ptr [esp + 0x74]
            fsub dword ptr [esp + 0x44]
            fstp dword ptr [esp + 0x5c]
            call SRandomPosNeg
            fld dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x2c]
            fmul dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x34]
            fxch st(2)
            fmul dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x50]
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [esp + 0x54]
            fxch st(3)
            fmul dword ptr [esp + 0x34]
            faddp st(2), st(0)
            fmul dword ptr [esp + 0x50]
            fld dword ptr [esp + 0x58]
            fxch st(2)
            faddp st(4), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x54]
            fxch st(1)
            fmul dword ptr [esp + 0x58]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fcompp
            fnstsw ax
            test ah, 1
            je L0041099d
            fld dword ptr [esp + 0x5c]
            mov ecx, dword ptr [gCamera]
            fstp dword ptr [ecx + 0x50]
            fld dword ptr [esp + 0x60]
            mov edx, dword ptr [gCamera]
            fstp dword ptr [edx + 0x54]
            fld dword ptr [esp + 0x64]
            jmp L004109bb
    L0041099d:
            fld dword ptr [esp + 0x68]
            mov ecx, dword ptr [gCamera]
            fstp dword ptr [ecx + 0x50]
            fld dword ptr [esp + 0x6c]
            mov edx, dword ptr [gCamera]
            fstp dword ptr [edx + 0x54]
            fld dword ptr [esp + 0x70]
    L004109bb:
            mov eax, dword ptr [gCamera]
            fstp dword ptr [eax + 0x58]
            mov eax, dword ptr [esp + 0x10]
            test eax, eax
            je L00410bc2
            mov eax, dword ptr [gCamera]
            lea ecx, [esp + 0x20]
            lea edx, [esp + 0x18]
            push ecx
            fld dword ptr [eax + 0x50]
            _emit 0xd8
        _emit 0x23
            push edx
            lea edx, [esp + 0x4c]
            mov ecx, ebx
            fstp dword ptr [esp + 0x4c]
            fld dword ptr [eax + 0x54]
            fsub dword ptr [ebx + 4]
            fstp dword ptr [esp + 0x50]
            fld dword ptr [eax + 0x58]
            fsub dword ptr [ebx + 8]
            lea eax, [esp + 0x88]
            push eax
            fstp dword ptr [esp + 0x58]
            call FindFace
            fld dword ptr [esp + 0x18]
            fcomp dword ptr [gFLOAT_00589440]
            fnstsw ax
            test ah, 0x41
            je L00410a55
            lea ecx, [esp + 0x1c]
            lea edx, [esp + 0x2c]
            push ecx
            push edx
            push 0x3e8
            push -1
            push 0x461c4000
            mov edx, ebx
            mov ecx, esi
            call ScanCarsPositions
            mov eax, dword ptr [gCamera]
            lea ecx, [esp + 0x2c]
            push 0
            push 1
            push 0
            lea edx, [eax + 0x50]
            call CollideCamera2
    L00410a55:
            mov eax, dword ptr [esp + 0x10]
            test eax, eax
            je L00410bc2
            mov eax, dword ptr [gCamera]
            lea ecx, [esp + 0x20]
            lea edx, [esp + 0x18]
            push ecx
            fld dword ptr [eax + 0x50]
            fsub dword ptr [esp + 0x78]
            push edx
            lea edx, [esp + 0x4c]
            lea ecx, [esp + 0x7c]
            fstp dword ptr [esp + 0x4c]
            fld dword ptr [eax + 0x54]
            fsub dword ptr [esp + 0x80]
            fstp dword ptr [esp + 0x50]
            fld dword ptr [eax + 0x58]
            fsub dword ptr [esp + 0x84]
            lea eax, [esp + 0x88]
            push eax
            fstp dword ptr [esp + 0x58]
            call FindFace
            fld dword ptr [esp + 0x18]
            fcomp dword ptr [gFLOAT_00589440]
            fnstsw ax
            test ah, 0x41
            je L00410bba
            mov ecx, dword ptr [esp + 0x38]
            mov edx, dword ptr [esp + 0x3c]
            mov eax, dword ptr [esp + 0x40]
            mov dword ptr [esp + 0x2c], ecx
            shr edi, 4
            mov dword ptr [esp + 0x30], edx
            mov dword ptr [esp + 0x34], eax
    L00410adc:
            lea ecx, [esp + 0x1c]
            lea edx, [esp + 0x50]
            push ecx
            push edx
            push edi
            call GetTotalTime
            mov ecx, dword ptr [esp + 0x20]
            sub ecx, eax
            mov eax, ecx
            mov ecx, esi
            cdq
            xor eax, edx
            sub eax, edx
            lea edx, [esp + 0x38]
            push eax
            push 0x461c4000
            call ScanCarsPositions
            call ARGetReplayDirection
            neg eax
            sbb eax, eax
            mov ebp, dword ptr [esp + 0x14]
            and eax, 2
            mov edx, dword ptr [esp + 0x50]
            dec eax
            mov ecx, dword ptr [esp + 0x58]
            imul eax, edi
            add ebp, eax
            mov eax, dword ptr [esp + 0x54]
            mov dword ptr [esp + 0x30], eax
            mov eax, dword ptr [gCamera]
            mov dword ptr [esp + 0x14], ebp
            mov dword ptr [esp + 0x2c], edx
            mov dword ptr [esp + 0x34], ecx
            lea edx, [esp + 0x20]
            fld dword ptr [eax + 0x50]
            fsub dword ptr [esp + 0x50]
            push edx
            lea ecx, [esp + 0x84]
            lea edx, [esp + 0x48]
            fstp dword ptr [esp + 0x48]
            fld dword ptr [eax + 0x54]
            fsub dword ptr [esp + 0x58]
            fstp dword ptr [esp + 0x4c]
            fld dword ptr [eax + 0x58]
            fsub dword ptr [esp + 0x5c]
            lea eax, [esp + 0x1c]
            push eax
            push ecx
            lea ecx, [esp + 0x38]
            fstp dword ptr [esp + 0x58]
            call FindFace
            fld dword ptr [esp + 0x18]
            fcomp dword ptr [gFLOAT_00589440]
            fnstsw ax
            test ah, 0x41
            jne L00410ba8
            call GetTotalTime
            mov ecx, dword ptr [esp + 0x14]
            add eax, 0x1388
            cmp ecx, eax
            jb L00410adc
    L00410ba8:
            mov edx, dword ptr [esp + 0x14]
            mov dword ptr [gSwitch_time], edx
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x7c
            ret
    L00410bba:
            mov eax, dword ptr [esp + 0x10]
            test eax, eax
            jne L00410bc7
    L00410bc2:
            mov eax, 0x1388
    L00410bc7:
            mov dword ptr [gSwitch_time], eax
    L00410bcc:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x7c
            ret
            nop
            nop
            nop
            nop
            nop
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

// FUNCTION: CARMA2_HW 0x004122b0
int C2_NAKED C2_HOOK_FASTCALL CollideCamera2(br_vector3* car_pos, br_vector3* cam_pos, br_vector3* old_camera_pos, int manual_move, tPhysics_object *collision_info) {
#ifndef CARPOCALYPSE2_MATCHING
    int i;
    int k;
    br_vector3 cam_hither_pos;
    br_vector3 car_coll_pos;
    br_vector3 dir;
    br_scalar ts;
    br_scalar dist;
    br_scalar hither;
    tBounds bnds;
    br_actor* actor;
    br_matrix34 mat;
    br_vector3 tv;
    tFace_ref face_list[6];
    br_scalar face_dots[6];
    int count_min_dots;
    int index_min_dots[3];
    int loop_done;
    int count;
    br_vector3 nor;
    br_vector3 delta;

    hither = ((br_camera*)gCamera->type_data)->hither_z * 3.0f;
    gCamera_has_collided = 0;
    loop_done = 0;
    for (;;) {
        br_vector3 new_cam_pos;
        br_vector3 tv2;
        br_vector3 p1;
        br_vector3 p2;
        br_vector3 nor_mod;
        br_material* material;
        br_scalar cos_coll;
        br_scalar delta_hither;
        br_scalar nor_factor;
        int i;

        BrVector3Sub(&delta, cam_pos, car_pos);
        dist = BrVector3Length(&delta);
        BrVector3Scale(&delta, &delta, 1.25f);
        ActorFindFace(car_pos, &delta, gTrack_actor, &nor, &ts, &material, &actor);
        if (ts >= 1.0) {
            BrVector3Copy(&new_cam_pos, cam_pos);
        } else {
            gCamera_has_collided = 1;
            BrVector3Scale(&tv, &delta, ts);
            BrVector3Add(&new_cam_pos, car_pos, &tv);
        }
        BrVector3Normalise(&dir, &delta);

        BrVector3Scale(&tv2, &dir, -hither);
        BrVector3Add(&cam_hither_pos, &new_cam_pos, &tv2);
        BrVector3Add(&car_coll_pos, car_pos, &delta);

        for (i = 0; i < gNum_active_non_cars; i++) {
            tNon_car_spec* non_car = gActive_non_car_list[i];

            if (non_car->flags & 0x80000) {
                br_scalar factor;
                br_vector3 temp_normal;

                DrMatrix34ApplyLPInverse(&p1, &cam_hither_pos, &non_car->collision_info->actor->t.t.mat);
                DrMatrix34ApplyLPInverse(&p2, &car_coll_pos, &non_car->collision_info->actor->t.t.mat);
                if (ShapeRayCast(&p1, &p2, non_car->collision_info->shape, &new_cam_pos, &factor, &temp_normal)) {
                    gCamera_has_collided = 1;
                    DrMatrix34ApplyLPInverse(&p1, car_pos, &non_car->collision_info->actor->t.t.mat);
                    DrMatrix34ApplyLPInverse(&p2, &car_coll_pos, &non_car->collision_info->actor->t.t.mat);
                    if (ShapeRayCast(&p1, &p2, non_car->collision_info->shape, &new_cam_pos, &factor, &temp_normal) && factor < ts) {
                        BrVector3Copy(&nor, &temp_normal);
                        actor = NULL;
                        BrMatrix34ApplyP(&tv, &new_cam_pos, &non_car->collision_info->actor->t.t.mat);
                        BrVector3Copy(&new_cam_pos, &tv);
                    }
                }
            }
        }
        if (ts > 1.f) {
            break;
        }
        cos_coll = BrVector3Dot(&nor, &delta);
        if (cos_coll <= 0.f) {
            cos_coll = -cos_coll;
        } else {
            BrVector3Negate(&nor, &nor);
        }
        if (loop_done) {
            break;
        }
        delta_hither = hither + cos_coll / 1.25f - ts * cos_coll;
        if (delta_hither <= 0.f) {
            break;
        }
        BrVector3Copy(&nor_mod, &nor);
        nor_mod.v[1] += nor.v[1] >= 0.7f ? 3.f : -3.f;
        nor_factor = fabsf(nor.v[1]) * delta_hither / BrVector3Length(&nor_mod);
        BrVector3Scale(&tv, &nor_mod, nor_factor);
        BrVector3Accumulate(cam_pos, &tv);

        BrVector3Sub(&delta, cam_pos, car_pos);
        BrVector3Normalise(&delta, &delta);
        BrVector3Scale(&delta, &delta, dist);
        BrVector3Add(cam_pos, car_pos, &delta);
        loop_done = 1;
    }
    if (ts <= 1.f) {
        br_scalar dt;
        br_scalar l;

        gCamera_has_collided = 1;
        if (actor != NULL && actor->identifier != NULL && actor->identifier[0] == '&') {
            br_vector3 tv;

            BrMatrix34ApplyV(&tv, &nor, &actor->t.t.mat);
            BrVector3Copy(&nor, &tv);
        }
        dt = -(hither / BrVector3Dot(&nor, &delta));
        ts -= dt;
        if (ts * dist < 1.f) {
            ts += dt - 0.001f;
            if (ts >= 1.f / dist) {
                ts = 1.f / dist;
            }
        }
        if (ts > .8f) {
            ts = .8f;
        }
        BrVector3Scale(&delta, &delta, ts);
        l = BrVector3LengthSquared(&delta);
        BrVector3Add(cam_pos, car_pos, &delta);
        if ((float)sqrt(l) < gMin_camera_car_distance && !loop_done) {
            br_scalar a;
            br_scalar b;
            br_scalar discr;

            BrVector3Scale(&tv, &nor, -nor.v[1]);
            tv.v[1] += 1.f;
            if (gProgram_state.current_car.car_master_actor->t.t.mat.m[1][1] < 0.f) {
                BrVector3Negate(&tv, &tv);
            }
            a = BrVector3LengthSquared(&tv);
            b = BrVector3Dot(&tv, &delta);
            discr = CARPOCALYPSE2_SQR(b) - 4.f * a * (l - CARPOCALYPSE2_SQR(gMin_camera_car_distance));
            if (discr >= 0.f && a != 0.f) {
                br_material* material;
                br_vector3 tv2;
                br_vector3 tv3;
                br_scalar f;
                br_scalar dot;

                f = (sqrtf(discr) - b) / (2 * a);
                BrVector3Scale(&tv, &tv, f);
                FindFace(cam_pos, &tv, &nor, &ts, &material);
                if (ts < 1.f) {
                    BrVector3Scale(&tv, &tv, ts);
                }
                BrVector3Copy(&tv2, &delta);
                tv2.v[1] = 0.f;
                BrVector3Normalise(&tv3, &tv2);
                BrVector3Accumulate(&delta, &tv);
                dot = BrVector3Dot(&tv3, &delta);
                if (dot < .03f && !gAction_replay_mode) {
                    br_scalar dot2;

                    BrVector3Normalise(&tv, &tv);
                    dot2 = BrVector3Dot(&tv3, &tv);
                    if (dot2 < -.03f) {
                        a = (.03f - dot) / dot2;
                        BrVector3Scale(&tv, &tv, a);
                        BrVector3Accumulate(&delta, &tv);
                    }
                }
            }
            BrVector3Add(cam_pos, car_pos, &delta);
        }
    }
    bnds.mat = &mat;
    BrMatrix34Identity(&mat);
    BrVector3Set(&tv, hither, hither, hither);
    BrVector3Sub(&bnds.original_bounds.min, cam_pos, &tv);
    BrVector3Add(&bnds.original_bounds.max, cam_pos, &tv);
    count = FindFacesInBox(&bnds, face_list, CARPOCALYPSE2_ASIZE(face_list), NULL);
    for (i = 0; i < count; i++) {
        tFace_ref* fr = &face_list[i];
        if ((fr->material->flags & BR_MATF_TWO_SIDED) && BrVector3Dot(&fr->normal, &delta) > 0.f) {
            BrVector3Negate(&fr->normal, &fr->normal);
        }
        BrVector3Sub(&tv, cam_pos, &fr->v[0]);
        face_dots[i] = BrVector3Dot(&tv, &fr->normal);
    }

    for (i = 0; i < CARPOCALYPSE2_ASIZE(index_min_dots); i++) {
        int j;
        float min_dot = 100.f;
        int index_min_dot;

        for (j = 0; j < count; j++) {
            if (face_dots[j] > 0.f && face_dots[j] < min_dot) {
                min_dot = face_dots[j];
                index_min_dot = j;
            }
        }
        if (min_dot == 100.f) {
            break;
        }
        index_min_dots[i] = index_min_dot;
        face_dots[index_min_dot] = -100.f;
    }
    count_min_dots = i;
    if (count_min_dots >= 1) {
        br_scalar d;

        BrVector3Sub(&tv, cam_pos, &face_list[index_min_dots[0]].v[0]);
        d = BrVector3Dot(&face_list[index_min_dots[0]].normal, &tv);
        if (d < hither) {
            d = hither - d;
            BrVector3Scale(&tv, &face_list[index_min_dots[0]].normal, d);
            BrVector3Accumulate(cam_pos, &tv);
        }
        if (count_min_dots >= 2) {
            int o_i = 1;

            d = BrVector3Dot(&face_list[index_min_dots[0]].normal, &face_list[index_min_dots[1]].normal);
            if (d > .95f && count_min_dots >= 3) {
                o_i = 2;
                d = BrVector3Dot(&face_list[index_min_dots[0]].normal, &face_list[index_min_dots[2]].normal);
            }
            if (d <= .95f) {
                br_vector3 tv;

                BrVector3Sub(&tv, cam_pos, &face_list[index_min_dots[o_i]].v[0]);
                d = BrVector3Dot(&face_list[index_min_dots[o_i]].normal, &tv);
                if (d < hither) {
                    br_scalar a;

                    a = BrVector3Dot(&face_list[index_min_dots[0]].normal, &face_list[index_min_dots[o_i]].normal);
                    BrVector3Scale(&tv, &face_list[index_min_dots[0]].normal, a);
                    BrVector3Sub(&face_list[index_min_dots[o_i]].normal, &face_list[index_min_dots[o_i]].normal, &tv);
                    BrVector3Scale(&tv, &face_list[index_min_dots[0]].normal, hither - d);
                    BrVector3Accumulate(cam_pos, &tv);
                }
            }
            if (count_min_dots >= 3) {
                br_vector3 tv;
                br_scalar d;

                BrVector3Sub(&tv, cam_pos, &face_list[index_min_dots[o_i]].v[0]);
                d = BrVector3Dot(&face_list[index_min_dots[o_i]].normal, &tv);
                if (d < hither && d >= 0.f) {
                    BrVector3Cross(&tv, &face_list[index_min_dots[0]].normal, &face_list[index_min_dots[o_i]].normal);
                    if (BrVector3Dot(&tv, &face_list[index_min_dots[2]].normal) < 0.f) {
                        BrVector3Negate(&tv, &tv);
                    }
                    if (d > .5f) {
                        br_scalar a;

                        a = (hither - d) / (BrVector3Dot(&face_list[index_min_dots[2]].normal, &tv));
                        BrVector3Scale(&tv, &tv, a);
                        BrVector3Accumulate(cam_pos, &tv);
                    }
                }
            }
        }
        if (collision_info != NULL && gAction_replay_camera_mode != kActionReplayCameraMode_Manual) {
            for (;;) {
                br_vector3 p1;
                br_vector3 p2;
                br_vector3 new_cam_pos;
                br_vector3 temp_normal;
                br_vector3 pos_screen;
                int num_collisions;

                BrVector3Sub(&delta, cam_pos, car_pos);
                BrVector3Normalise(&delta, &delta);
                BrVector3Scale(&delta, &delta, hither);
                BrVector3Sub(&pos_screen, cam_pos, &delta);
                DrMatrix34ApplyLPInverse(&p1, cam_pos, &collision_info->actor->t.t.mat);
                DrMatrix34ApplyLPInverse(&p2, &pos_screen, &collision_info->actor->t.t.mat);
                num_collisions = ShapeRayCast(&p1, &p2, collision_info->shape, &new_cam_pos, &ts, &temp_normal);
                if (num_collisions == 0) {
                    break;
                }
                if (num_collisions > 0) {
                    BrMatrix34ApplyP(cam_pos, &new_cam_pos, &collision_info->actor->t.t.mat);
                }
                BrVector3Accumulate(cam_pos, &delta);
                /* retail repeats only while the camera is still inside the shape (-1) */
                if (num_collisions > 0) {
                    break;
                }
            }
        }
    }
    return loop_done;
#else
    __asm {
            sub esp, 0x310
            mov eax, dword ptr [gCamera]
            push ebx
            mov ebx, ecx
            push ebp
            mov ecx, dword ptr [eax + 0x5c]
            push esi
            push edi
            xor edi, edi
            fld dword ptr [ecx + 8]
            fmul dword ptr [gMatchFloat_00589578]
            mov esi, edx
            mov dword ptr [esp + 0x98], ebx
            mov dword ptr [gCamera_has_collided], edi
            mov dword ptr [esp + 0x58], edi
            fstp dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x30]
            fchs
            fstp dword ptr [esp + 0x48]
    L004122f0:
            fld dword ptr [esi + 4]
            _emit 0xd9
        _emit 0x06
            _emit 0xd8
        _emit 0x23
            fxch st(1)
            fsub dword ptr [ebx + 4]
            fld dword ptr [esi + 8]
            fsub dword ptr [ebx + 8]
            fxch st(2)
            fst dword ptr [esp + 0x1c]
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fst dword ptr [esp + 0x20]
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            fld st(2)
            fmul st(0), st(3)
            fxch st(2)
            faddp st(1), st(0)
            fld dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x20]
            fxch st(3)
            faddp st(2), st(0)
            lea edx, [esp + 0x6c]
            lea eax, [esp + 0x94]
            push edx
            lea ecx, [esp + 0x2c]
            fmul dword ptr [gMatchFloat_0058957c]
            fxch st(1)
            fsqrt
            push eax
            mov eax, dword ptr [gTrack_actor]
            lea edx, [esp + 0x54]
            push ecx
            push edx
            push eax
            lea edx, [esp + 0x30]
            mov ecx, ebx
            fxch st(2)
            fmul dword ptr [gMatchFloat_0058957c]
            fxch st(2)
            fstp dword ptr [esp + 0x48]
            fxch st(2)
            fmul dword ptr [gMatchFloat_0058957c]
            fld dword ptr [esp + 0x48]
            fstp dword ptr [esp + 0x40]
            fxch st(2)
            fstp dword ptr [esp + 0x30]
            fstp dword ptr [esp + 0x34]
            fstp dword ptr [esp + 0x38]
            call ActorFindFace
            fld dword ptr [esp + 0x28]
            fcomp dword ptr [gFLOAT_00589440]
            fnstsw ax
            test ah, 1
            je L004123e9
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x28]
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fmul dword ptr [esp + 0x20]
            fxch st(2)
            fmul dword ptr [esp + 0x24]
            fxch st(1)
            mov dword ptr [gCamera_has_collided], 1
            _emit 0xd8
        _emit 0x03
            fxch st(2)
            fst dword ptr [esp + 0x14]
            fadd dword ptr [ebx + 4]
            fxch st(1)
            fst dword ptr [esp + 0x18]
            fadd dword ptr [ebx + 8]
            fxch st(2)
            fstp dword ptr [esp + 0x5c]
            fstp dword ptr [esp + 0x60]
            fstp dword ptr [esp + 0x64]
            jmp L004123fd
    L004123e9:
            mov ecx, dword ptr [esi]
            mov edx, dword ptr [esi + 4]
            mov eax, dword ptr [esi + 8]
            mov dword ptr [esp + 0x5c], ecx
            mov dword ptr [esp + 0x60], edx
            mov dword ptr [esp + 0x64], eax
    L004123fd:
            fld dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x1c]
            fmul dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x24]
            fxch st(2)
            fmul dword ptr [esp + 0x20]
            fxch st(2)
            fmul dword ptr [esp + 0x24]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gFLOAT_00589430]
            fnstsw ax
            test ah, 0x41
            jne L00412458
            fdivr qword ptr [gOne_00589438]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fmul dword ptr [esp + 0x20]
            fxch st(2)
            fmul dword ptr [esp + 0x24]
            fxch st(1)
            fxch st(2)
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            jmp L0041246e
    L00412458:
            fstp st(0)
            fld dword ptr [gFLOAT_00589440]
            fld dword ptr [gFLOAT_00589418]
            mov dword ptr [esp + 0x18], 0
    L0041246e:
            fld dword ptr [esp + 0x18]
            fxch st(2)
            fmul dword ptr [esp + 0x48]
            fld dword ptr [esp + 0x1c]
            fxch st(2)
            fmul dword ptr [esp + 0x48]
            fld dword ptr [esp + 0x20]
            fxch st(4)
            fmul dword ptr [esp + 0x48]
            fld dword ptr [esp + 0x24]
            fxch st(3)
            fadd dword ptr [esp + 0x5c]
            mov eax, dword ptr [gNum_active_non_cars]
            mov ebp, 0
            test eax, eax
            fstp dword ptr [esp + 0x10]
            fxch st(3)
            _emit 0xd8
        _emit 0x03
            fxch st(4)
            fadd dword ptr [ebx + 4]
            fxch st(2)
            fadd dword ptr [ebx + 8]
            fxch st(1)
            fadd dword ptr [esp + 0x60]
            fxch st(3)
            fadd dword ptr [esp + 0x64]
            fxch st(3)
            fstp dword ptr [esp + 0x14]
            fxch st(3)
            fstp dword ptr [esp + 0x9c]
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            fstp dword ptr [esp + 0xa0]
            fstp dword ptr [esp + 0xa4]
            jle L00412655
            mov edi, offset gActive_non_car_list
    L004124ee:
            mov eax, dword ptr [edi]
            test dword ptr [eax + 0x100], 0x80000
            je L00412640
            mov ecx, dword ptr [eax + 8]
            mov edx, dword ptr [ecx]
            lea ecx, [esp + 0x70]
            add edx, 0x2c
            push edx
            lea edx, [esp + 0x14]
            call DrMatrix34ApplyLPInverse
            mov eax, dword ptr [edi]
            mov ecx, dword ptr [eax + 8]
            mov edx, dword ptr [ecx]
            lea ecx, [esp + 0x88]
            add edx, 0x2c
            push edx
            lea edx, [esp + 0xa0]
            call DrMatrix34ApplyLPInverse
            lea eax, [esp + 0x7c]
            lea ecx, [esp + 0x68]
            push eax
            mov eax, dword ptr [edi]
            push ecx
            lea edx, [esp + 0x64]
            mov ecx, dword ptr [eax + 8]
            push edx
            mov edx, dword ptr [ecx + 0x20]
            lea ecx, [esp + 0x7c]
            push edx
            lea edx, [esp + 0x98]
            call ShapeRayCast
            test eax, eax
            je L00412640
            mov eax, dword ptr [edi]
            mov dword ptr [gCamera_has_collided], 1
            mov ecx, dword ptr [eax + 8]
            mov edx, dword ptr [ecx]
            lea ecx, [esp + 0x70]
            add edx, 0x2c
            push edx
            mov edx, ebx
            call DrMatrix34ApplyLPInverse
            mov eax, dword ptr [edi]
            mov ecx, dword ptr [eax + 8]
            mov edx, dword ptr [ecx]
            lea ecx, [esp + 0x88]
            add edx, 0x2c
            push edx
            lea edx, [esp + 0xa0]
            call DrMatrix34ApplyLPInverse
            lea eax, [esp + 0x7c]
            lea ecx, [esp + 0x68]
            push eax
            mov eax, dword ptr [edi]
            push ecx
            lea edx, [esp + 0x64]
            mov ecx, dword ptr [eax + 8]
            push edx
            mov edx, dword ptr [ecx + 0x20]
            lea ecx, [esp + 0x7c]
            push edx
            lea edx, [esp + 0x98]
            call ShapeRayCast
            test eax, eax
            je L00412640
            fld dword ptr [esp + 0x28]
            fcomp dword ptr [esp + 0x68]
            fnstsw ax
            test ah, 0x41
            jne L00412640
            mov eax, dword ptr [esp + 0x68]
            mov ecx, dword ptr [esp + 0x7c]
            mov edx, dword ptr [esp + 0x80]
            mov dword ptr [esp + 0x28], eax
            mov eax, dword ptr [esp + 0x84]
            mov dword ptr [esp + 0x4c], ecx
            mov ecx, dword ptr [edi]
            mov dword ptr [esp + 0x50], edx
            mov dword ptr [esp + 0x54], eax
            mov dword ptr [esp + 0x6c], 0
            mov edx, dword ptr [ecx + 8]
            lea ecx, [esp + 0x5c]
            mov eax, dword ptr [edx]
            lea edx, [esp + 0x38]
            add eax, 0x2c
            push eax
            push ecx
            push edx
            call BrMatrix34ApplyP
            mov eax, dword ptr [esp + 0x44]
            mov ecx, dword ptr [esp + 0x48]
            mov edx, dword ptr [esp + 0x4c]
            add esp, 0xc
            mov dword ptr [esp + 0x5c], eax
            mov dword ptr [esp + 0x60], ecx
            mov dword ptr [esp + 0x64], edx
    L00412640:
            mov eax, dword ptr [gNum_active_non_cars]
            inc ebp
            add edi, 4
            cmp ebp, eax
            jl L004124ee
            mov edi, dword ptr [esp + 0x58]
    L00412655:
            fld dword ptr [esp + 0x28]
            fcomp dword ptr [gFLOAT_00589440]
            fnstsw ax
            test ah, 0x41
            je L0041286e
            fld dword ptr [esp + 0x50]
            fld dword ptr [esp + 0x4c]
            fmul dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x54]
            fxch st(2)
            fmul dword ptr [esp + 0x20]
            fxch st(2)
            fmul dword ptr [esp + 0x24]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fcom dword ptr [gFLOAT_00589418]
            fnstsw ax
            test ah, 0x41
            jne L004126bb
            fld dword ptr [esp + 0x4c]
            fchs
            fstp dword ptr [esp + 0x4c]
            fld dword ptr [esp + 0x50]
            fchs
            fstp dword ptr [esp + 0x50]
            fld dword ptr [esp + 0x54]
            fchs
            fstp dword ptr [esp + 0x54]
            jmp L004126bd
    L004126bb:
            fchs
    L004126bd:
            test edi, edi
            jne L0041286c
            fld st(0)
            fmul qword ptr [gMatchDouble_00589580]
            fld dword ptr [esp + 0x30]
            fxch st(2)
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            fsubp st(2), st(0)
            fsubp st(1), st(0)
            fst dword ptr [esp + 0x44]
            fcomp dword ptr [gFLOAT_00589418]
            fnstsw ax
            test ah, 0x41
            jne L0041286e
            fld dword ptr [esp + 0x50]
            fcomp qword ptr [gSwing_turn_dot_threshold]
            fld dword ptr [esp + 0x50]
            fnstsw ax
            test ah, 1
            je L0041270f
            fsub dword ptr [gMatchFloat_00589578]
            jmp L00412715
    L0041270f:
            fsub dword ptr [gMatchFloat_00589588]
    L00412715:
            fld dword ptr [esp + 0x4c]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x4c]
            fld dword ptr [esp + 0x54]
            fxch st(2)
            fmul st(0), st(3)
            fld dword ptr [esp + 0x50]
            fxch st(3)
            fmul dword ptr [esp + 0x54]
            fxch st(1)
            faddp st(2), st(0)
            fxch st(2)
            fabs
            fxch st(2)
            faddp st(1), st(0)
            fsqrt
            fst dword ptr [esp + 0x34]
            fdivr dword ptr [esp + 0x44]
            fxch st(1)
            fmulp st(1), st(0)
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x4c]
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fmul dword ptr [esp + 0x54]
            fxch st(1)
            _emit 0xd8
        _emit 0x06
            fxch st(2)
            fadd dword ptr [esi + 4]
            fxch st(1)
            fadd dword ptr [esi + 8]
            fxch st(2)
            fst dword ptr [esp + 0x58]
            fxch st(1)
            fst dword ptr [esp + 0x44]
            fxch st(2)
            fst dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x58]
            fld dword ptr [esp + 0x44]
            fld dword ptr [esp + 0x34]
            fxch st(4)
            _emit 0xd9
        _emit 0x1e
            fxch st(4)
            fstp dword ptr [esi + 4]
            fxch st(1)
            fstp dword ptr [esi + 8]
            _emit 0xd8
        _emit 0x23
            fxch st(2)
            fsub dword ptr [ebx + 4]
            fxch st(1)
            fsub dword ptr [ebx + 8]
            fxch st(2)
            fst dword ptr [esp + 0x1c]
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fst dword ptr [esp + 0x20]
            fmul dword ptr [esp + 0x20]
            fxch st(2)
            fst dword ptr [esp + 0x24]
            fmul dword ptr [esp + 0x24]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fsqrt
            fstp dword ptr [esp + 0x34]
            fstp st(0)
            fld dword ptr [esp + 0x34]
            fcom dword ptr [gFLOAT_00589430]
            fnstsw ax
            test ah, 0x41
            jne L0041280e
            fdivr qword ptr [gOne_00589438]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fmul dword ptr [esp + 0x20]
            fxch st(2)
            fmul dword ptr [esp + 0x24]
            fxch st(1)
            fxch st(2)
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            jmp L00412824
    L0041280e:
            fstp st(0)
            fld dword ptr [gFLOAT_00589440]
            fld dword ptr [gFLOAT_00589418]
            mov dword ptr [esp + 0x24], 0
    L00412824:
            fld dword ptr [esp + 0x2c]
            fmulp st(2), st(0)
            fld dword ptr [esp + 0x2c]
            fmul st(0), st(1)
            fxch st(2)
            _emit 0xd8
        _emit 0x03
            fld dword ptr [esp + 0x2c]
            fmul dword ptr [esp + 0x24]
            fxch st(3)
            fst dword ptr [esp + 0x20]
            fxch st(1)
            _emit 0xd9
        _emit 0x1e
            mov edi, 1
            fadd dword ptr [ebx + 4]
            fxch st(2)
            fst dword ptr [esp + 0x24]
            fxch st(2)
            fstp dword ptr [esi + 4]
            fxch st(1)
            fadd dword ptr [ebx + 8]
            mov dword ptr [esp + 0x58], edi
            fstp dword ptr [esi + 8]
            fstp st(0)
            jmp L004122f0
    L0041286c:
            fstp st(0)
    L0041286e:
            fld dword ptr [esp + 0x28]
            fcomp dword ptr [gFLOAT_00589440]
            fnstsw ax
            test ah, 0x41
            je L00412d84
            mov ecx, dword ptr [esp + 0x6c]
            mov dword ptr [gCamera_has_collided], 1
            test ecx, ecx
            je L004128cf
            mov eax, dword ptr [ecx + 0x14]
            test eax, eax
            je L004128cf
            cmp byte ptr [eax], 0x26
            jne L004128cf
            add ecx, 0x2c
            lea eax, [esp + 0x4c]
            push ecx
            lea ecx, [esp + 0x14]
            push eax
            push ecx
            call BrMatrix34ApplyV
            mov edx, dword ptr [esp + 0x1c]
            mov eax, dword ptr [esp + 0x20]
            mov ecx, dword ptr [esp + 0x24]
            add esp, 0xc
            mov dword ptr [esp + 0x4c], edx
            mov dword ptr [esp + 0x50], eax
            mov dword ptr [esp + 0x54], ecx
    L004128cf:
            fld dword ptr [esp + 0x50]
            fld dword ptr [esp + 0x4c]
            fmul dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x54]
            fxch st(2)
            fmul dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x28]
            fxch st(3)
            fmul dword ptr [esp + 0x24]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fdivr dword ptr [esp + 0x30]
            fchs
            fxch st(1)
            fsub st(0), st(1)
            fst dword ptr [esp + 0x28]
            fmul dword ptr [esp + 0x2c]
            fcomp dword ptr [gFLOAT_00589440]
            fnstsw ax
            test ah, 1
            je L0041294b
            fld dword ptr [gFLOAT_00589440]
            fdiv dword ptr [esp + 0x2c]
            fxch st(1)
            fadd dword ptr [esp + 0x28]
            fxch st(1)
            fst dword ptr [esp + 0x34]
            fxch st(1)
            fsub qword ptr [gMatchDouble_005894c8]
            fxch st(1)
            fld st(1)
            fcompp
            fnstsw ax
            test ah, 1
            jne L00412945
            fstp st(0)
            fld dword ptr [esp + 0x34]
    L00412945:
            fstp dword ptr [esp + 0x28]
            jmp L0041294d
    L0041294b:
            fstp st(0)
    L0041294d:
            fld dword ptr [esp + 0x28]
            fcomp qword ptr [gSwing_turn_speed_threshold]
            fnstsw ax
            test ah, 0x41
            jne L00412966
            mov dword ptr [esp + 0x28], 0x3f4ccccd
    L00412966:
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x28]
            fmul dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x28]
            fxch st(2)
            fmul dword ptr [esp + 0x20]
            fxch st(2)
            fmul dword ptr [esp + 0x24]
            fxch st(1)
            fst dword ptr [esp + 0x1c]
            fmul dword ptr [esp + 0x1c]
            fxch st(2)
            fst dword ptr [esp + 0x20]
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            fst dword ptr [esp + 0x24]
            fmul dword ptr [esp + 0x24]
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [esp + 0x1c]
            _emit 0xd8
        _emit 0x03
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x24]
            fxch st(3)
            fst dword ptr [esp + 0x34]
            fsqrt
            fxch st(2)
            _emit 0xd9
        _emit 0x1e
            fadd dword ptr [ebx + 4]
            fstp dword ptr [esi + 4]
            fxch st(1)
            fadd dword ptr [ebx + 8]
            fstp dword ptr [esi + 8]
            fcomp dword ptr [gMin_camera_car_distance]
            fnstsw ax
            test ah, 1
            je L00412d84
            test edi, edi
            jne L00412d84
            fld dword ptr [esp + 0x50]
            fld dword ptr [esp + 0x50]
            fchs
            fxch st(1)
            fmul st(0), st(1)
            fld dword ptr [esp + 0x54]
            fld dword ptr [esp + 0x4c]
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fst dword ptr [esp + 0x14]
            _emit 0xd8
        _emit 0x25
        _emit 0x90
        _emit 0x94
        _emit 0x58
        _emit 0x00
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            mov edx, dword ptr [gProgram_state+0xbc]
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            fstp dword ptr [esp + 0x14]
            fstp st(0)
            fld dword ptr [edx + 0x3c]
            fcomp dword ptr [gFLOAT_00589418]
            fnstsw ax
            test ah, 1
            je L00412a57
            fld dword ptr [esp + 0x10]
            fchs
            fstp dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x14]
            fchs
            fstp dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x18]
            fchs
            fstp dword ptr [esp + 0x18]
    L00412a57:
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x10]
            fxch st(2)
            fmul dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x18]
            fxch st(4)
            fmul dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x18]
            fxch st(3)
            faddp st(4), st(0)
            fxch st(1)
            fmul dword ptr [esp + 0x20]
            fld dword ptr [gMin_camera_car_distance]
            fxch st(5)
            fmul dword ptr [esp + 0x18]
            faddp st(4), st(0)
            faddp st(1), st(0)
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            fxch st(2)
            fstp dword ptr [esp + 0x48]
            fxch st(1)
            faddp st(1), st(0)
            fxch st(1)
            fmul dword ptr [gMin_camera_car_distance]
            fsubr dword ptr [esp + 0x34]
            fxch st(1)
            fst dword ptr [esp + 0x44]
            fxch st(1)
            fmul dword ptr [esp + 0x48]
            fxch st(1)
            fmul dword ptr [esp + 0x44]
            fxch st(1)
            fmul dword ptr [gMatchFloat_00589590]
            fsubp st(1), st(0)
            fst dword ptr [esp + 0x2c]
            fcomp dword ptr [gFLOAT_00589418]
            fnstsw ax
            test ah, 1
            jne L00412d66
            fld dword ptr [esp + 0x48]
            fcomp dword ptr [gFLOAT_00589418]
            fnstsw ax
            test ah, 0x40
            jne L00412d66
            fld dword ptr [esp + 0x2c]
            fsqrt
            lea eax, [esp + 0x94]
            lea ecx, [esp + 0x28]
            push eax
            lea edx, [esp + 0x50]
            push ecx
            push edx
            lea edx, [esp + 0x1c]
            mov ecx, esi
            fld dword ptr [esp + 0x54]
            fadd st(0), st(0)
            fxch st(1)
            fsub dword ptr [esp + 0x50]
            fxch st(1)
            fdivp st(1), st(0)
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fmul dword ptr [esp + 0x20]
            fxch st(2)
            fmul dword ptr [esp + 0x24]
            fxch st(1)
            fstp dword ptr [esp + 0x1c]
            fxch st(1)
            fstp dword ptr [esp + 0x20]
            fstp dword ptr [esp + 0x24]
            call FindFace
            fld dword ptr [esp + 0x28]
            fcomp dword ptr [gFLOAT_00589440]
            fnstsw ax
            test ah, 1
            je L00412b93
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x28]
            fxch st(2)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            fxch st(1)
            fstp dword ptr [esp + 0x14]
            fstp dword ptr [esp + 0x18]
    L00412b93:
            fld dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x1c]
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gFLOAT_00589430]
            fnstsw ax
            test ah, 0x41
            jne L00412bdc
            fdivr qword ptr [gOne_00589438]
            mov dword ptr [esp + 0x3c], 0
            fld st(0)
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            fxch st(1)
            fstp dword ptr [esp + 0x38]
            fstp dword ptr [esp + 0x40]
            jmp L00412bf6
    L00412bdc:
            fstp st(0)
            mov dword ptr [esp + 0x38], 0x3f800000
            mov dword ptr [esp + 0x3c], 0
            mov dword ptr [esp + 0x40], 0
    L00412bf6:
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x10]
            fadd dword ptr [esp + 0x1c]
            fxch st(1)
            fadd dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x18]
            fadd dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x38]
            fld dword ptr [esp + 0x3c]
            fld dword ptr [esp + 0x40]
            fxch st(5)
            fstp dword ptr [esp + 0x1c]
            fxch st(1)
            fmul dword ptr [esp + 0x1c]
            fxch st(3)
            fstp dword ptr [esp + 0x20]
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fxch st(2)
            fmul dword ptr [esp + 0x24]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fst dword ptr [esp + 0x2c]
            fcomp dword ptr [gMatchFloat_00589594]
            fnstsw ax
            test ah, 1
            je L00412d66
            mov eax, dword ptr [gPed_676914]
            test eax, eax
            jne L00412d66
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x18]
            fxch st(2)
            fmul dword ptr [esp + 0x14]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gFLOAT_00589430]
            fnstsw ax
            test ah, 0x41
            jne L00412cc9
            fdivr qword ptr [gOne_00589438]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            fxch st(1)
            fstp dword ptr [esp + 0x14]
            fstp dword ptr [esp + 0x18]
            jmp L00412ce3
    L00412cc9:
            fstp st(0)
            mov dword ptr [esp + 0x10], 0x3f800000
            mov dword ptr [esp + 0x14], 0
            mov dword ptr [esp + 0x18], 0
    L00412ce3:
            fld dword ptr [esp + 0x3c]
            fld dword ptr [esp + 0x38]
            fmul dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x40]
            fxch st(2)
            fmul dword ptr [esp + 0x14]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fcom dword ptr [gMatchFloat_00589598]
            fnstsw ax
            test ah, 1
            je L00412d64
            fld dword ptr [gMatchFloat_00589594]
            fsub dword ptr [esp + 0x2c]
            fdivrp st(1), st(0)
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fst dword ptr [esp + 0x10]
            fadd dword ptr [esp + 0x1c]
            fxch st(2)
            fst dword ptr [esp + 0x14]
            fadd dword ptr [esp + 0x20]
            fxch st(1)
            fst dword ptr [esp + 0x18]
            fadd dword ptr [esp + 0x24]
            fxch st(2)
            fstp dword ptr [esp + 0x1c]
            fstp dword ptr [esp + 0x20]
            fstp dword ptr [esp + 0x24]
            jmp L00412d66
    L00412d64:
            fstp st(0)
    L00412d66:
            fld dword ptr [esp + 0x1c]
            _emit 0xd8
        _emit 0x03
            fld dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x24]
            fxch st(2)
            _emit 0xd9
        _emit 0x1e
            fadd dword ptr [ebx + 4]
            fstp dword ptr [esi + 4]
            fadd dword ptr [ebx + 8]
            fstp dword ptr [esi + 8]
    L00412d84:
            lea eax, [esp + 0x2f0]
            lea ecx, [esp + 0x2f0]
            push eax
            mov dword ptr [esp + 0xd0], ecx
            call BrMatrix34Identity
            _emit 0xd9
        _emit 0x06
            fld dword ptr [esi + 4]
            fld dword ptr [esi + 8]
            fld dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x34]
            fxch st(5)
            fsub dword ptr [esp + 0x34]
            mov eax, dword ptr [esp + 0x34]
            add esp, 4
            mov ecx, eax
            lea edx, [esp + 0x110]
            mov dword ptr [esp + 0x14], ecx
            push 0
            fstp dword ptr [esp + 0xd4]
            fxch st(3)
            fsub dword ptr [esp + 0x34]
            fxch st(2)
            fsub dword ptr [esp + 0x34]
            fxch st(1)
            _emit 0xd8
        _emit 0x06
            fxch st(3)
            fadd dword ptr [esi + 4]
            fxch st(4)
            fadd dword ptr [esi + 8]
            fxch st(2)
            fstp dword ptr [esp + 0xd8]
            push 6
            lea ecx, [esp + 0xd4]
            fstp dword ptr [esp + 0xe0]
            fxch st(1)
            fstp dword ptr [esp + 0xe4]
            fxch st(1)
            fstp dword ptr [esp + 0xe8]
            mov dword ptr [esp + 0x18], eax
            mov dword ptr [esp + 0x20], eax
            fstp dword ptr [esp + 0xec]
            call FindFacesInBox
            mov ebp, eax
            test ebp, ebp
            jle L00412ef0
            lea edx, [esp + 0xb4]
            lea ecx, [esp + 0x144]
            mov edi, ebp
            mov ebx, 0x1000
    L00412e4e:
            mov eax, dword ptr [ecx - 0x34]
            test dword ptr [eax + 0x20], ebx
            je L00412e9b
            _emit 0xd9
        _emit 0x01
            fld dword ptr [ecx + 8]
            fld dword ptr [ecx + 4]
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            fxch st(2)
            fmul dword ptr [esp + 0x20]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fcomp dword ptr [gFLOAT_00589418]
            fnstsw ax
            test ah, 0x41
            jne L00412e9b
            _emit 0xd9
        _emit 0x01
            fchs
            _emit 0xd9
        _emit 0x19
            fld dword ptr [ecx + 4]
            fchs
            fstp dword ptr [ecx + 4]
            fld dword ptr [ecx + 8]
            fchs
            fstp dword ptr [ecx + 8]
    L00412e9b:
            fld dword ptr [esi + 4]
            _emit 0xd9
        _emit 0x06
            fsub dword ptr [ecx - 0x30]
            fxch st(1)
            fsub dword ptr [ecx - 0x2c]
            fld dword ptr [esi + 8]
            _emit 0xd9
        _emit 0x01
            fld dword ptr [ecx + 4]
            fxch st(2)
            fsub dword ptr [ecx - 0x28]
            fld dword ptr [ecx + 8]
            fxch st(5)
            fstp dword ptr [esp + 0x10]
            fxch st(3)
            fstp dword ptr [esp + 0x14]
            add ecx, 0x50
            add edx, 4
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(2)
            fstp dword ptr [esp + 0x18]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            faddp st(2), st(0)
            dec edi
            faddp st(1), st(0)
            fstp dword ptr [edx - 4]
            jne L00412e4e
    L00412ef0:
            xor ebx, ebx
            lea edi, [esp + 0xa8]
            mov dword ptr [esp + 0x2c], ebx
    L00412efd:
            fld dword ptr [gMatchFloat_0058959c]
            xor ecx, ecx
            test ebp, ebp
            jle L00412f36
            lea edx, [esp + 0xb4]
    L00412f10:
            _emit 0xd9
        _emit 0x02
            fcomp dword ptr [gFLOAT_00589418]
            fnstsw ax
            test ah, 0x41
            jne L00412f2e
            _emit 0xd8
        _emit 0x12
            fnstsw ax
            test ah, 0x41
            jne L00412f2e
            fstp st(0)
            _emit 0xd9
        _emit 0x02
            mov dword ptr [edi], ecx
    L00412f2e:
            inc ecx
            add edx, 4
            cmp ecx, ebp
            jl L00412f10
    L00412f36:
            fcomp dword ptr [gMatchFloat_0058959c]
            fnstsw ax
            test ah, 0x40
            jne L00412f59
            mov ecx, dword ptr [edi]
            inc ebx
            add edi, 4
            cmp ebx, 3
            mov dword ptr [esp + ecx*4 + 0xb4], 0xc2c80000
            jl L00412efd
    L00412f59:
            test ebx, ebx
            mov dword ptr [esp + 0x2c], ebx
            mov dword ptr [esp + 0x34], ebx
            jle L004133e8
            mov eax, dword ptr [esp + 0xa8]
            _emit 0xd9
        _emit 0x06
            fld dword ptr [esi + 4]
            fxch st(1)
            lea eax, [eax + eax*4]
            shl eax, 4
            fsub dword ptr [esp + eax + 0x114]
            fxch st(1)
            fsub dword ptr [esp + eax + 0x118]
            fld dword ptr [esi + 8]
            fsub dword ptr [esp + eax + 0x11c]
            fld dword ptr [esp + eax + 0x144]
            fld dword ptr [esp + eax + 0x148]
            fxch st(4)
            fstp dword ptr [esp + 0x10]
            lea ebx, [esp + eax + 0x144]
            lea ebp, [esp + eax + 0x148]
            fld dword ptr [esp + eax + 0x14c]
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(4)
            fmul st(0), st(3)
            fxch st(2)
            fstp dword ptr [esp + 0x18]
            lea ecx, [esp + eax + 0x14c]
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            faddp st(3), st(0)
            fld dword ptr [esp + 0x30]
            fxch st(1)
            faddp st(3), st(0)
            fxch st(2)
            fstp st(1)
            fxch st(1)
            fcomp st(1)
            mov dword ptr [esp + 0x48], ecx
            fnstsw ax
            test ah, 0x41
            jne L00413039
            fsubr dword ptr [esp + 0x30]
            _emit 0xd9
        _emit 0x03
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            _emit 0xd9
        _emit 0x01
            fxch st(2)
            fxch st(1)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fst dword ptr [esp + 0x10]
            _emit 0xd8
        _emit 0x06
            fxch st(2)
            fst dword ptr [esp + 0x14]
            fadd dword ptr [esi + 4]
            fxch st(1)
            fst dword ptr [esp + 0x18]
            fadd dword ptr [esi + 8]
            fxch st(2)
            _emit 0xd9
        _emit 0x1e
            fstp dword ptr [esi + 4]
            fstp dword ptr [esi + 8]
    L00413039:
            cmp dword ptr [esp + 0x2c], 1
            fstp st(0)
            jle L004133e8
            mov eax, dword ptr [esp + 0xac]
            mov edi, dword ptr [esp + 0x48]
            _emit 0xd9
        _emit 0x03
            lea eax, [eax + eax*4]
            shl eax, 4
            mov dword ptr [esp + 0x44], eax
            fld dword ptr [esp + eax + 0x144]
            fld dword ptr [esp + eax + 0x148]
            _emit 0xd9
        _emit 0x07
            lea ecx, [esp + eax + 0x144]
            lea edx, [esp + eax + 0x148]
            fld dword ptr [esp + eax + 0x14c]
            fxch st(4)
            fmulp st(3), st(0)
            fxch st(1)
            _emit 0xd8
        _emit 0x4d
        _emit 0x00
            fxch st(1)
            fxch st(2)
            fxch st(1)
            faddp st(1), st(0)
            fxch st(1)
            fmulp st(2), st(0)
            fxch st(1)
            lea edi, [esp + eax + 0x14c]
            faddp st(1), st(0)
            fcom dword ptr [gMatchFloat_005895a0]
            fnstsw ax
            test ah, 0x41
            jne L0041311c
            cmp dword ptr [esp + 0x2c], 2
            jle L0041311c
            mov eax, dword ptr [esp + 0xb0]
            mov edx, dword ptr [esp + 0x48]
            fstp st(0)
            _emit 0xd9
        _emit 0x02
            lea eax, [eax + eax*4]
            mov dword ptr [esp + 0x34], 2
            shl eax, 4
            mov dword ptr [esp + 0x44], eax
            fld dword ptr [esp + eax + 0x14c]
            fld dword ptr [esp + eax + 0x148]
            _emit 0xd9
        _emit 0x03
            lea edi, [esp + eax + 0x14c]
            lea edx, [esp + eax + 0x148]
            fld dword ptr [esp + eax + 0x144]
            fxch st(4)
            fmulp st(3), st(0)
            fxch st(1)
            _emit 0xd8
        _emit 0x4d
        _emit 0x00
            fxch st(1)
            fxch st(2)
            fxch st(1)
            faddp st(1), st(0)
            fxch st(1)
            fmulp st(2), st(0)
            fxch st(1)
            lea ecx, [esp + eax + 0x144]
            faddp st(1), st(0)
    L0041311c:
            fcomp dword ptr [gMatchFloat_005895a0]
            fnstsw ax
            test ah, 0x41
            je L00413233
            fld dword ptr [esi + 8]
            mov eax, dword ptr [esp + 0x44]
            fld dword ptr [esi + 4]
            fsub dword ptr [esp + eax + 0x118]
            fxch st(1)
            fsub dword ptr [esp + eax + 0x11c]
            _emit 0xd9
        _emit 0x06
            _emit 0xd9
        _emit 0x02
            _emit 0xd9
        _emit 0x07
            fxch st(2)
            fsub dword ptr [esp + eax + 0x114]
            _emit 0xd9
        _emit 0x01
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            fxch st(4)
            fstp dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fmul dword ptr [esp + 0x10]
            fxch st(3)
            faddp st(1), st(0)
            fld dword ptr [esp + 0x30]
            fxch st(3)
            faddp st(1), st(0)
            fstp dword ptr [esp + 0x2c]
            fxch st(1)
            fcomp dword ptr [esp + 0x2c]
            fnstsw ax
            test ah, 0x41
            fstp st(0)
            jne L00413233
            mov eax, dword ptr [esp + 0x48]
            _emit 0xd9
        _emit 0x00
            _emit 0xd9
        _emit 0x07
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            _emit 0xd9
        _emit 0x02
            _emit 0xd9
        _emit 0x03
            fxch st(3)
            fmulp st(4), st(0)
            fmulp st(1), st(0)
            faddp st(2), st(0)
            _emit 0xd8
        _emit 0x09
            _emit 0xd9
        _emit 0x03
            fxch st(1)
            faddp st(2), st(0)
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            fxch st(1)
            fmul st(0), st(2)
            _emit 0xd9
        _emit 0x00
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp dword ptr [esp + 0x38]
            fstp dword ptr [esp + 0x3c]
            fmul st(0), st(1)
            _emit 0xd9
        _emit 0x01
            fsub dword ptr [esp + 0x38]
            fxch st(1)
            fstp dword ptr [esp + 0x40]
            fld dword ptr [esp + 0x30]
            fxch st(1)
            _emit 0xd9
        _emit 0x19
            _emit 0xd9
        _emit 0x02
            fsub dword ptr [esp + 0x3c]
            fxch st(1)
            fsub dword ptr [esp + 0x2c]
            fxch st(1)
            _emit 0xd9
        _emit 0x1a
            _emit 0xd9
        _emit 0x07
            fsub dword ptr [esp + 0x40]
            fxch st(1)
            fstp st(2)
            _emit 0xd9
        _emit 0x17
            _emit 0xd9
        _emit 0x01
            _emit 0xd9
        _emit 0x02
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(2)
            fstp st(3)
            fxch st(2)
            _emit 0xd8
        _emit 0x06
            fxch st(1)
            fst dword ptr [esp + 0x14]
            fadd dword ptr [esi + 4]
            fxch st(2)
            fst dword ptr [esp + 0x18]
            fadd dword ptr [esi + 8]
            fxch st(1)
            _emit 0xd9
        _emit 0x1e
            fxch st(1)
            fstp dword ptr [esi + 4]
            fstp dword ptr [esi + 8]
    L00413233:
            cmp dword ptr [esp + 0x34], 2
            jle L004133e8
            fld dword ptr [esi + 8]
            mov eax, dword ptr [esp + 0x44]
            fld dword ptr [esi + 4]
            fsub dword ptr [esp + eax + 0x118]
            fxch st(1)
            fsub dword ptr [esp + eax + 0x11c]
            _emit 0xd9
        _emit 0x06
            _emit 0xd9
        _emit 0x02
            _emit 0xd9
        _emit 0x07
            fxch st(2)
            fsub dword ptr [esp + eax + 0x114]
            _emit 0xd9
        _emit 0x01
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            fxch st(4)
            fstp dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fmul dword ptr [esp + 0x10]
            fxch st(3)
            faddp st(1), st(0)
            fld dword ptr [esp + 0x30]
            fxch st(3)
            faddp st(1), st(0)
            fstp dword ptr [esp + 0x2c]
            fxch st(1)
            fcomp dword ptr [esp + 0x2c]
            fnstsw ax
            test ah, 0x41
            fstp st(0)
            jne L004133e8
            fld dword ptr [esp + 0x2c]
            fcomp dword ptr [gFLOAT_00589418]
            fnstsw ax
            test ah, 1
            jne L004133e8
            mov eax, dword ptr [esp + 0x48]
            _emit 0xd9
        _emit 0x00
            _emit 0xd9
        _emit 0x01
            _emit 0xd9
        _emit 0x03
            _emit 0xd9
        _emit 0x07
            _emit 0xd9
        _emit 0x03
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            _emit 0xd8
        _emit 0x0f
            _emit 0xd9
        _emit 0x00
            _emit 0xd8
        _emit 0x0a
            fsubp st(1), st(0)
            mov eax, dword ptr [esp + 0xb0]
            fstp dword ptr [esp + 0x38]
            fxch st(3)
            fmulp st(4), st(0)
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            fxch st(1)
            fmulp st(2), st(0)
            fxch st(1)
            fsubp st(3), st(0)
            fxch st(1)
            _emit 0xd8
        _emit 0x0a
            fxch st(2)
            fstp dword ptr [esp + 0x3c]
            lea eax, [eax + eax*4]
            _emit 0xd8
        _emit 0x09
            shl eax, 4
            lea ecx, [esp + eax + 0x148]
            lea edx, [esp + eax + 0x14c]
            fsubp st(1), st(0)
            _emit 0xd9
        _emit 0x01
            _emit 0xd9
        _emit 0x02
            fxch st(2)
            fstp dword ptr [esp + 0x40]
            fld dword ptr [esp + eax + 0x144]
            fxch st(1)
            fmul dword ptr [esp + 0x3c]
            fxch st(2)
            fmul dword ptr [esp + 0x40]
            fxch st(1)
            fmul dword ptr [esp + 0x38]
            fxch st(1)
            faddp st(2), st(0)
            lea edi, [esp + eax + 0x144]
            faddp st(1), st(0)
            fcomp dword ptr [gFLOAT_00589418]
            fnstsw ax
            test ah, 1
            je L0041336b
            fld dword ptr [esp + 0x38]
            fchs
            fstp dword ptr [esp + 0x38]
            fld dword ptr [esp + 0x3c]
            fchs
            fstp dword ptr [esp + 0x3c]
            fld dword ptr [esp + 0x40]
            fchs
            fstp dword ptr [esp + 0x40]
    L0041336b:
            _emit 0xd9
        _emit 0x01
            _emit 0xd9
        _emit 0x02
            _emit 0xd9
        _emit 0x07
            fld dword ptr [esp + 0x2c]
            fxch st(3)
            fmul dword ptr [esp + 0x3c]
            fxch st(2)
            fmul dword ptr [esp + 0x40]
            fxch st(3)
            fcomp dword ptr [gMatchFloat_00589494]
            fmul dword ptr [esp + 0x38]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            fnstsw ax
            faddp st(1), st(0)
            test ah, 0x41
            jne L004133e6
            fld dword ptr [esp + 0x30]
            fsub dword ptr [esp + 0x2c]
            fdivrp st(1), st(0)
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x38]
            fxch st(1)
            fmul dword ptr [esp + 0x3c]
            fxch st(2)
            fmul dword ptr [esp + 0x40]
            fxch st(1)
            fxch st(2)
            fxch st(1)
            fxch st(2)
            _emit 0xd8
        _emit 0x06
            fxch st(1)
            fst dword ptr [esp + 0x14]
            fadd dword ptr [esi + 4]
            fxch st(2)
            fst dword ptr [esp + 0x18]
            fadd dword ptr [esi + 8]
            fxch st(1)
            _emit 0xd9
        _emit 0x1e
            fxch st(1)
            fstp dword ptr [esi + 4]
            fstp dword ptr [esi + 8]
            jmp L004133e8
    L004133e6:
            fstp st(0)
    L004133e8:
            mov edi, dword ptr [esp + 0x32c]
            test edi, edi
            je L0041355b
            cmp dword ptr [gAction_replay_camera_mode], 3
            je L0041355b
    L00413404:
            fld dword ptr [esi + 4]
            mov eax, dword ptr [esp + 0x98]
            _emit 0xd9
        _emit 0x06
            _emit 0xd8
        _emit 0x20
            fxch st(1)
            fsub dword ptr [eax + 4]
            fld dword ptr [esi + 8]
            fsub dword ptr [eax + 8]
            fld st(2)
            fmul st(0), st(3)
            fld st(2)
            fmul st(0), st(3)
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gFLOAT_00589430]
            fnstsw ax
            test ah, 0x41
            jne L00413462
            fdivr qword ptr [gOne_00589438]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmulp st(5), st(0)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(2)
            fxch st(1)
            fstp dword ptr [esp + 0x20]
            fstp dword ptr [esp + 0x24]
            fstp st(0)
            fstp st(0)
            jmp L00413480
    L00413462:
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fld dword ptr [gFLOAT_00589440]
            mov dword ptr [esp + 0x20], 0
            mov dword ptr [esp + 0x24], 0
    L00413480:
            fld dword ptr [esp + 0x30]
            fmul st(0), st(1)
            mov eax, dword ptr [edi]
            mov edx, esi
            add eax, 0x2c
            lea ecx, [esp + 0x70]
            fstp dword ptr [esp + 0x1c]
            push eax
            fstp st(0)
            fld dword ptr [esp + 0x34]
            fmul dword ptr [esp + 0x24]
            fstp dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x34]
            fmul dword ptr [esp + 0x28]
            fstp dword ptr [esp + 0x28]
            _emit 0xd9
        _emit 0x06
            fsub dword ptr [esp + 0x20]
            fstp dword ptr [esp + 0x14]
            fld dword ptr [esi + 4]
            fsub dword ptr [esp + 0x24]
            fstp dword ptr [esp + 0x18]
            fld dword ptr [esi + 8]
            fsub dword ptr [esp + 0x28]
            fstp dword ptr [esp + 0x1c]
            call DrMatrix34ApplyLPInverse
            mov ecx, dword ptr [edi]
            lea edx, [esp + 0x10]
            add ecx, 0x2c
            push ecx
            lea ecx, [esp + 0x8c]
            call DrMatrix34ApplyLPInverse
            lea edx, [esp + 0x7c]
            lea eax, [esp + 0x28]
            push edx
            mov edx, dword ptr [edi + 0x20]
            lea ecx, [esp + 0x60]
            push eax
            push ecx
            push edx
            lea edx, [esp + 0x98]
            lea ecx, [esp + 0x80]
            call ShapeRayCast
            mov ebx, eax
            test ebx, ebx
            je L0041355b
            jle L0041352d
            mov eax, dword ptr [edi]
            lea ecx, [esp + 0x5c]
            add eax, 0x2c
            push eax
            push ecx
            push esi
            call BrMatrix34ApplyP
            add esp, 0xc
    L0041352d:
            fld dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x24]
            fxch st(2)
            _emit 0xd8
        _emit 0x06
            fxch st(1)
            fadd dword ptr [esi + 4]
            fxch st(2)
            fadd dword ptr [esi + 8]
            fxch st(1)
            _emit 0xd9
        _emit 0x1e
            fxch st(1)
            fstp dword ptr [esi + 4]
            test ebx, ebx
            fstp dword ptr [esi + 8]
            jl L00413404
    L0041355b:
            mov eax, dword ptr [esp + 0x58]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x310
            ret 0xc
            nop
            nop
            nop
            nop
    }
#endif
}

// FUNCTION: CARMA2_HW 0x0041f360
void C2_HOOK_FASTCALL ToggleCarToCarCollisions(void) {

    gCar_to_car_collisions = !gCar_to_car_collisions;
    if (gCar_to_car_collisions) {
        NewTextHeadupSlot(4, 0, 3000, -4, "Car Car Collisions");
    } else {
        NewTextHeadupSlot(4, 0, 3000, -4, "Ghost Cars");
    }
}

// FUNCTION: CARMA2_HW 0x0041f3b0
void C2_HOOK_FASTCALL SwapCar(void) {
}

// FUNCTION: CARMA2_HW 0x0041f3c0
void C2_HOOK_FASTCALL AdjustDownForce(void) {
    char s[100];
    tCar_spec* c;

    c = gCar_to_view;
    c->downforce_to_weight += 50.f;
    if (c->downforce_to_weight > 2000.f) {
        c->downforce_to_weight = 50.f;
    }
    if (c->downforce_to_weight > 300.f) {
        c->downforce_to_weight = 2000.f;
    }
    sprintf(s, "DownForceSpeed %f", c->downforce_to_weight);
    NewTextHeadupSlot(4, 0, 1500, -4, s);
}

// FUNCTION: CARMA2_HW 0x0041f450
void C2_HOOK_FASTCALL FreezeMechanics(void) {

    gFreeze_mechanics = !gFreeze_mechanics;
    if (gFreeze_mechanics) {
        NewTextHeadupSlot(4, 0, 3000, -4, "Mechanics Frozen");
    } else {
        NewTextHeadupSlot(4, 0, 3000, -4, "Thawed Mechanics");
    }
}

#pragma auto_inline(off)
// FUNCTION: CARMA2_HW 0x0041f4f0
void C2_NAKED C2_HOOK_FAKE_THISCALL FlyCar(tCar_spec* c, undefined4 pArg2, br_scalar dt) {
#ifndef CARPOCALYPSE2_MATCHING

    CARPOCALYPSE2_THISCALL_UNUSED(pArg2);

    NOT_IMPLEMENTED();
#else
    __asm {
            sub esp, 0x40
            push ebx
            push ebp
            push esi
            push edi
            mov edi, ecx
            xor ecx, ecx
            mov eax, dword ptr [edi + 8]
            mov esi, dword ptr [eax]
            add esi, 0x2c
            call PDKeyDown
            test eax, eax
            mov dword ptr [esp + 0x14], eax
            jne L0041f525
            mov ecx, 1
            call PDKeyDown
            test eax, eax
            je L0041f525
            mov ebp, 1
            jmp L0041f527
    L0041f525:
            xor ebp, ebp
    L0041f527:
            mov edx, dword ptr [gProgram_state+0x137c]
            mov ecx, dword ptr [gFlyCarMode]
            test edx, 0x40000
            mov ebx, ecx
            jne L0041f66c
            mov eax, dword ptr [gProgram_state+0x1388]
            test eax, eax
            jg L0041f66c
            test edx, 0x80000
            jne L0041f660
            mov eax, dword ptr [gProgram_state+0x138c]
            test eax, eax
            jg L0041f660
            test edx, 0x200000
            je L0041f593
            mov eax, dword ptr [esp + 0x14]
            test eax, eax
            je L0041f593
            fld dword ptr [esp + 0x54]
            fmul dword ptr [gFlyCarPitchRate]
            fld dword ptr [gFlyCarAngularVelocity]
            fxch st(1)
            mov ecx, 1
            jmp L0041f683
    L0041f593:
            test edx, 0x400000
            je L0041f5bf
            mov eax, dword ptr [esp + 0x14]
            test eax, eax
            je L0041f5bf
            fld dword ptr [esp + 0x54]
            fmul dword ptr [gFlyCarReversePitchRate]
            fld dword ptr [gFlyCarAngularVelocity]
            fxch st(1)
            mov ecx, 1
            jmp L0041f683
    L0041f5bf:
            test edx, 0x10000
            je L0041f5e4
            test ebp, ebp
            je L0041f5e4
            fld dword ptr [esp + 0x54]
            fmul dword ptr [gFlyCarReversePitchRate]
            fld dword ptr [gFlyCarAngularVelocity]
            fxch st(1)
            xor ecx, ecx
            jmp L0041f683
    L0041f5e4:
            test edx, 0x20000
            je L0041f606
            test ebp, ebp
            je L0041f606
            fld dword ptr [esp + 0x54]
            fmul dword ptr [gFlyCarPitchRate]
            fld dword ptr [gFlyCarAngularVelocity]
            fxch st(1)
            xor ecx, ecx
            jmp L0041f683
    L0041f606:
            fld dword ptr [esp + 0x54]
            fmul dword ptr [gFlyCarPitchRate]
            fcomp dword ptr [gFlyCarAngularVelocity]
            fnstsw ax
            test ah, 0x41
            jne L0041f640
            fld dword ptr [esp + 0x54]
            fmul dword ptr [gFlyCarReversePitchRate]
            fcomp dword ptr [gFlyCarAngularVelocity]
            fnstsw ax
            test ah, 1
            je L0041f640
            mov dword ptr [gFlyCarAngularVelocity], 0
            jmp L0041f697
    L0041f640:
            fld dword ptr [gFlyCarAngularVelocity]
            fabs
            fdivr dword ptr [gFlyCarAngularVelocity]
            fmul dword ptr [esp + 0x54]
            fmul dword ptr [gFlyCarPitchRate]
            fsubr dword ptr [gFlyCarAngularVelocity]
            jmp L0041f691
    L0041f660:
            fld dword ptr [esp + 0x54]
            fmul dword ptr [gFlyCarAccelerationRate2]
            jmp L0041f676
    L0041f66c:
            fld dword ptr [esp + 0x54]
            fmul dword ptr [gFlyCarAccelerationRate]
    L0041f676:
            fld dword ptr [gFlyCarAngularVelocity]
            fxch st(1)
            mov ecx, 2
    L0041f683:
            fmul qword ptr [gDouble_00589688]
            mov dword ptr [gFlyCarMode], ecx
            fsubp st(1), st(0)
    L0041f691:
            fstp dword ptr [gFlyCarAngularVelocity]
    L0041f697:
            cmp ecx, ebx
            je L0041f6a5
            mov dword ptr [gFlyCarAngularVelocity], 0
    L0041f6a5:
            test edx, 0x100000
            je L0041f6b7
            mov dword ptr [gFlyCarAngularVelocity], 0
    L0041f6b7:
            mov eax, dword ptr [esp + 0x14]
            test eax, eax
            je L0041f6ce
            mov ecx, dword ptr [edi + 8]
            xor ebx, ebx
            mov eax, 2
            mov dword ptr [ecx + 0x78], ebx
            jmp L0041f6df
    L0041f6ce:
            mov edx, dword ptr [edi + 8]
            mov eax, 1
            xor ebx, ebx
            mov dword ptr [edx + 0x7c], 0
    L0041f6df:
            mov ecx, dword ptr [gProgram_state+0x137c]
            test ecx, 0x10000
            jne L0041f6f5
            cmp dword ptr [gProgram_state+0x1380], ebx
            jle L0041f70c
    L0041f6f5:
            cmp ebp, ebx
            jne L0041f70c
            mov ecx, dword ptr [edi + 8]
            fld dword ptr [esp + 0x54]
            fadd dword ptr [ecx + eax*4 + 0x74]
            lea eax, [ecx + eax*4 + 0x74]
            _emit 0xd9
        _emit 0x18
            jmp L0041f73a
    L0041f70c:
            test ecx, 0x20000
            jne L0041f71c
            cmp dword ptr [gProgram_state+0x1384], ebx
            jle L0041f733
    L0041f71c:
            cmp ebp, ebx
            jne L0041f733
            mov edx, dword ptr [edi + 8]
            fld dword ptr [edx + eax*4 + 0x74]
            fsub dword ptr [esp + 0x54]
            lea eax, [edx + eax*4 + 0x74]
            _emit 0xd9
        _emit 0x18
            jmp L0041f73a
    L0041f733:
            mov ecx, dword ptr [edi + 8]
            mov dword ptr [ecx + eax*4 + 0x74], ebx
    L0041f73a:
            mov eax, dword ptr [gProgram_state+0x137c]
            mov ebp, dword ptr [esp + 0x14]
            test eax, 0x200000
            je L0041f75d
            cmp ebp, ebx
            jne L0041f75d
            mov eax, dword ptr [edi + 8]
            fld dword ptr [esp + 0x54]
            fadd dword ptr [eax + 0x74]
            fstp dword ptr [eax + 0x74]
            jmp L0041f77d
    L0041f75d:
            test eax, 0x400000
            je L0041f777
            cmp ebp, ebx
            jne L0041f777
            mov eax, dword ptr [edi + 8]
            fld dword ptr [eax + 0x74]
            fsub dword ptr [esp + 0x54]
            fstp dword ptr [eax + 0x74]
            jmp L0041f77d
    L0041f777:
            mov edx, dword ptr [edi + 8]
            mov dword ptr [edx + 0x74], ebx
    L0041f77d:
            mov ecx, dword ptr [edi + 8]
            fld dword ptr [ecx + 0x74]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x40
            jne L0041f7ac
            fld dword ptr [ecx + 0x74]
            fmul dword ptr [esp + 0x54]
            fmul qword ptr [gFlyCarRadiansToAngle]
            call _ftol
            push eax
            push esi
            call BrMatrix34PreRotateX
            add esp, 8
    L0041f7ac:
            mov eax, dword ptr [edi + 8]
            fld dword ptr [eax + 0x78]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x40
            jne L0041f845
            fld dword ptr [esi + 0x28]
            fld dword ptr [esi + 0x2c]
            fld dword ptr [esi + 0x24]
            fld dword ptr [esi + 0x28]
            mov ecx, dword ptr [esi + 0x24]
            fld dword ptr [esi + 0x2c]
            fxch st(2)
            mov dword ptr [esp + 0x38], ecx
            fsub dword ptr [esp + 0x38]
            fxch st(4)
            fstp dword ptr [esp + 0x3c]
            fsub dword ptr [esp + 0x3c]
            fxch st(2)
            fstp dword ptr [esp + 0x40]
            fsub dword ptr [esp + 0x40]
            fxch st(2)
            fstp dword ptr [esi + 0x24]
            fstp dword ptr [esi + 0x28]
            fstp dword ptr [esi + 0x2c]
            mov edx, dword ptr [edi + 8]
            fld dword ptr [edx + 0x78]
            fmul dword ptr [esp + 0x54]
            fmul qword ptr [gFlyCarRadiansToAngle]
            call _ftol
            push eax
            push esi
            call BrMatrix34PostRotateY
            fld dword ptr [esp + 0x40]
            fld dword ptr [esp + 0x44]
            fld dword ptr [esp + 0x48]
            fxch st(2)
            fadd dword ptr [esi + 0x24]
            fxch st(1)
            fadd dword ptr [esi + 0x28]
            fxch st(2)
            fadd dword ptr [esi + 0x2c]
            fxch st(1)
            fstp dword ptr [esi + 0x24]
            fxch st(1)
            fstp dword ptr [esi + 0x28]
            add esp, 8
            fstp dword ptr [esi + 0x2c]
    L0041f845:
            mov ecx, dword ptr [edi + 8]
            fld dword ptr [ecx + 0x7c]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x40
            jne L0041f874
            fld dword ptr [ecx + 0x7c]
            fmul dword ptr [esp + 0x54]
            fmul qword ptr [gFlyCarRadiansToAngle]
            call _ftol
            push eax
            push esi
            call BrMatrix34PreRotateZ
            add esp, 8
    L0041f874:
            mov eax, dword ptr [gFlyCarMode]
            mov ecx, dword ptr [edi + 8]
            fld dword ptr [gFlyCarAngularVelocity]
            lea edx, [eax + eax*2]
            fchs
            fld dword ptr [esi + edx*4]
            fxch st(1)
            fmulp st(1), st(0)
            fstp dword ptr [ecx + 0x68]
            mov eax, dword ptr [gFlyCarMode]
            mov ecx, dword ptr [edi + 8]
            fld dword ptr [gFlyCarAngularVelocity]
            lea edx, [eax + eax*2]
            fchs
            fld dword ptr [esi + edx*4 + 4]
            fxch st(1)
            fmulp st(1), st(0)
            fstp dword ptr [ecx + 0x6c]
            mov eax, dword ptr [gFlyCarMode]
            mov ecx, dword ptr [edi + 8]
            fld dword ptr [gFlyCarAngularVelocity]
            lea edx, [eax + eax*2]
            fchs
            fld dword ptr [esi + edx*4 + 8]
            fxch st(1)
            fmulp st(1), st(0)
            fstp dword ptr [ecx + 0x70]
            mov eax, dword ptr [edi + 8]
            fld dword ptr [eax + 0x70]
            fld dword ptr [eax + 0x6c]
            fmul dword ptr [esp + 0x54]
            fxch st(1)
            fmul dword ptr [esp + 0x54]
            fld dword ptr [eax + 0x68]
            fxch st(1)
            fst dword ptr [esp + 0x4c]
            fxch st(2)
            fadd dword ptr [esi + 0x28]
            fxch st(2)
            fadd dword ptr [esi + 0x2c]
            fxch st(1)
            fmul dword ptr [esp + 0x54]
            fxch st(1)
            fld st(2)
            fxch st(2)
            fadd dword ptr [esi + 0x24]
            fxch st(1)
            fst dword ptr [esp + 0x54]
            fxch st(2)
            fstp dword ptr [esi + 0x28]
            fstp dword ptr [esi + 0x24]
            fstp dword ptr [esi + 0x2c]
            mov eax, dword ptr [gProgram_state+0x137c]
            and eax, 0x800000
            je L0041fb55
            cmp ebp, ebx
            jne L0041fb55
            fstp dword ptr [esp + 0x30]
            fld dword ptr [esi + 0x20]
            fld dword ptr [esi + 0x18]
            fpatan
            mov eax, dword ptr [esi + 0x24]
            mov ecx, dword ptr [esp + 0x54]
            mov dword ptr [esp + 0x2c], eax
            mov dword ptr [esp + 0x34], ecx
            fmul qword ptr [gFlyCarRadiansToAngle]
            call _ftol
            mov edx, 0x3ffc
            sub edx, eax
            push edx
            push esi
            call BrMatrix34RotateY
            mov eax, dword ptr [esp + 0x34]
            mov ecx, dword ptr [esp + 0x38]
            mov edx, dword ptr [esp + 0x3c]
            add esp, 8
            mov dword ptr [esi + 0x24], eax
            lea eax, [esp + 0x2c]
            push ebx
            push 0xc1200000
            push ebx
            push eax
            mov dword ptr [esi + 0x28], ecx
            mov dword ptr [esi + 0x2c], edx
            call BrVector3SetFloat
            mov ecx, dword ptr [esi + 0x24]
            mov edx, dword ptr [esi + 0x28]
            mov eax, dword ptr [esi + 0x2c]
            add esp, 0x10
            mov dword ptr [esp + 0x20], ecx
            mov dword ptr [esp + 0x24], edx
            lea ecx, [esp + 0x1c]
            mov dword ptr [esp + 0x28], eax
            push ebx
            lea edx, [esp + 0x1c]
            push ecx
            mov ecx, dword ptr [gTrack_actor]
            lea eax, [esp + 0x40]
            push edx
            push eax
            push ecx
            lea edx, [esp + 0x40]
            lea ecx, [esp + 0x34]
            call ActorFindFace
            fld dword ptr [esp + 0x24]
            fsub dword ptr [gFlyCarAccelerationRate]
            lea edx, [esp + 0x1c]
            push ebx
            lea eax, [esp + 0x14]
            push edx
            mov edx, dword ptr [gTrack_actor]
            lea ecx, [esp + 0x4c]
            fstp dword ptr [esp + 0x2c]
            push eax
            push ecx
            push edx
            lea edx, [esp + 0x40]
            lea ecx, [esp + 0x34]
            call ActorFindFace
            fld dword ptr [esp + 0x10]
            fcomp dword ptr [gOne]
            fnstsw ax
            test ah, 0x41
            je L0041fa9a
            push ebx
            push 0xbf004189
            lea eax, [esp + 0x34]
            push ebx
            push eax
            call BrVector3SetFloat
            fld dword ptr [esp + 0x34]
            fsub dword ptr [gFlyCarAccelerationRate2]
            add esp, 0x10
            fstp dword ptr [esp + 0x24]
    L0041fa2d:
            fld dword ptr [esp + 0x24]
            fsub dword ptr [gFloat_005896f4]
            lea ecx, [esp + 0x1c]
            push 0
            lea edx, [esp + 0x14]
            push ecx
            mov ecx, dword ptr [gTrack_actor]
            lea eax, [esp + 0x4c]
            fstp dword ptr [esp + 0x2c]
            push edx
            push eax
            push ecx
            lea edx, [esp + 0x40]
            lea ecx, [esp + 0x34]
            call ActorFindFace
            fld dword ptr [esp + 0x10]
            fcomp dword ptr [gOne]
            fnstsw ax
            test ah, 0x41
            jne L0041fa77
            inc ebx
            cmp ebx, 0x14
            jl L0041fa2d
    L0041fa77:
            fld dword ptr [esp + 0x10]
            inc ebx
            mov dword ptr [esp + 0x54], ebx
            fild dword ptr [esp + 0x54]
            fxch st(1)
            fmul dword ptr [gFlyCarCollisionStep]
            fxch st(1)
            fmul dword ptr [gFlyCarCollisionStep2]
            fsubp st(1), st(0)
            fstp dword ptr [esp + 0x10]
    L0041fa9a:
            fld dword ptr [esp + 0x10]
            fcomp dword ptr [esp + 0x18]
            fnstsw ax
            test ah, 1
            je L0041facb
            fld dword ptr [esp + 0x10]
            mov edx, dword ptr [esp + 0x44]
            mov eax, dword ptr [esp + 0x48]
            mov ecx, dword ptr [esp + 0x4c]
            mov dword ptr [esp + 0x38], edx
            fchs
            fstp dword ptr [esp + 0x18]
            mov dword ptr [esp + 0x3c], eax
            mov dword ptr [esp + 0x40], ecx
    L0041facb:
            fld dword ptr [esp + 0x18]
            fabs
            fcomp dword ptr [gOne]
            fnstsw ax
            test ah, 0x41
            je L0041fb95
            fld dword ptr [esi + 0x20]
            fld dword ptr [esi + 0x18]
            fld dword ptr [esi + 0x1c]
            fld dword ptr [esp + 0x18]
            fxch st(3)
            fmul dword ptr [esp + 0x40]
            fxch st(2)
            fmul dword ptr [esp + 0x38]
            fxch st(3)
            fmul dword ptr [gFlyCarAccelerationRate2]
            fxch st(3)
            faddp st(2), st(0)
            fmul dword ptr [esp + 0x3c]
            fxch st(2)
            fsubr dword ptr [esi + 0x28]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            fstp dword ptr [esi + 0x28]
            _emit 0xe8
        _emit 0xa2
        _emit 0x68
        _emit 0x15
        _emit 0x00
            fmul qword ptr [gFlyCarRadiansToAngle]
            call _ftol
            push eax
            push esi
            call BrMatrix34PreRotateX
            fld dword ptr [esi + 4]
            fld dword ptr [esp + 0x40]
            _emit 0xd8
        _emit 0x0e
            fld dword ptr [esi + 8]
            fxch st(2)
            fmul dword ptr [esp + 0x44]
            fxch st(2)
            fmul dword ptr [esp + 0x48]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            add esp, 8
            jmp L0041fb7b
    L0041fb55:
            cmp eax, ebx
            fstp st(0)
            je L0041fb95
            fld dword ptr [esi + 0x1c]
            _emit 0xe8
        _emit 0x5d
        _emit 0x68
        _emit 0x15
        _emit 0x00
            fmul qword ptr [gFlyCarRadiansToAngle]
            call _ftol
            push eax
            push esi
            call BrMatrix34PreRotateX
            fld dword ptr [esi + 4]
            add esp, 8
    L0041fb7b:
            _emit 0xe8
        _emit 0x40
        _emit 0x68
        _emit 0x15
        _emit 0x00
            fmul qword ptr [gFlyCarRadiansToAngleNeg]
            call _ftol
            push eax
            push esi
            call BrMatrix34PreRotateZ
            add esp, 8
    L0041fb95:
            fld dword ptr [esi + 0x18]
            fchs
            fstp dword ptr [edi + 0x70]
            fld dword ptr [esi + 0x1c]
            mov edx, dword ptr [edi + 8]
            push esi
            fchs
            fstp dword ptr [edi + 0x74]
            fld dword ptr [esi + 0x20]
            add edx, 0x14
            lea eax, [edi + 0x4c]
            fchs
            fstp dword ptr [edi + 0x78]
            push edx
            push eax
            call BrMatrix34ApplyP
            mov ecx, dword ptr [edi + 8]
            add esp, 0xc
            xor edx, edx
            call UpdateChildTransforms
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x40
            ret 4
            nop
            nop
            nop
            nop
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
#pragma auto_inline(on)

// FUNCTION: CARMA2_HW 0x0041fbe0
float C2_NAKED C2_HOOK_FASTCALL GetCarOverallBoundsMinY(tCar_spec* pCar) {
#ifndef CARPOCALYPSE2_MATCHING
    float rear_min;
    float front_min;
    float min_value;

    rear_min = (pCar->wpos[0].v[1] - pCar->susp_height[0]) * (1.0f / WORLD_SCALE);
    front_min = (pCar->wpos[2].v[1] - pCar->susp_height[1]) * (1.0f / WORLD_SCALE);
    min_value = pCar->collision_info->bb1.min.v[1];

    min_value = MIN(min_value, rear_min);
    min_value = MIN(min_value, front_min);
    return min_value;
#else
    __asm {
            sub esp, 8
            fld dword ptr [ecx + 0x1228]
            fld dword ptr [ecx + 0x1218]
            fld dword ptr [ecx + 0x1240]
            fxch st(1)
            fsubp st(2), st(0)
            mov eax, dword ptr [ecx + 8]
            fsub dword ptr [ecx + 0x121c]
            fxch st(1)
            fmul dword ptr [gFloat_005896d4]
            fxch st(1)
            fmul dword ptr [gFloat_005896d4]
            fld st(1)
            fxch st(1)
            _emit 0xd9
        _emit 0x5c
        _emit 0x24
        _emit 0x00
            _emit 0xd8
        _emit 0x5c
        _emit 0x24
        _emit 0x00
            mov ecx, dword ptr [eax + 0x28]
            mov dword ptr [esp + 4], ecx
            fnstsw ax
            test ah, 1
            je L0041fc37
            fcom dword ptr [esp + 4]
            fnstsw ax
            test ah, 1
            jne L0041fc54
    L0041fc37:
            fstp st(0)
            _emit 0xd9
        _emit 0x44
        _emit 0x24
        _emit 0x00
            fcomp dword ptr [esp + 4]
            fnstsw ax
            test ah, 1
            je L0041fc50
            _emit 0xd9
        _emit 0x44
        _emit 0x24
        _emit 0x00
            add esp, 8
            ret
    L0041fc50:
            fld dword ptr [esp + 4]
    L0041fc54:
            add esp, 8
            ret
            nop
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

#if defined(C2_ASM_ControlCar2) || defined(C2_ASM_ControlCar3) || defined(C2_ASM_SetCarSuspGiveAndHeight) \
    || defined(C2_ASM_ControlCar4) || defined(C2_ASM_ControlCar5)
#include <stddef.h>
_Static_assert(offsetof(tCar_spec, collision_info) == 8 && offsetof(tCar_spec, centre_of_mass_world_scale) == 88
        && offsetof(tCar_spec, damping) == 0x11fc && offsetof(tCar_spec, steerable_suspension_give) == 0x1210
        && offsetof(tCar_spec, susp_height) == 0x1218 && offsetof(tCar_spec, ride_height) == 0x1220
        && offsetof(tCar_spec, wpos) == 0x1224 && offsetof(tCar_spec, curvature) == 0x1254
        && offsetof(tCar_spec, maxcurve) == 0x1258 && offsetof(tCar_spec, turn_speed) == 0x125c
        && offsetof(tCar_spec, acc_force) == 0x12b8 && offsetof(tCar_spec, keys) == 0x12d0 && offsetof(tCar_spec, joystick) == 0x12d4
        && offsetof(tPhysics_object, velocity_car_space) == 424
        && offsetof(tPhysics_object, M) == 4 && offsetof(tPhysics_object, bb1) == 36 && offsetof(tPhysics_object, bb2) == 60
        && offsetof(tPhysics_object, v) == 104 && offsetof(tPhysics_object, omega) == 116, "sh4/car.S offsets");
#endif
#ifndef C2_ASM_SetCarSuspGiveAndHeight /* sh4/car.S */
// FUNCTION: CARMA2_HW 0x0041fc60
void C2_NAKED C2_HOOK_FAKE_THISCALL SetCarSuspGiveAndHeight(tCar_spec* pCar, float pFront_give_factor, float pRear_give_factor, float pDamping_factor, float pExtra_front_height, float pExtra_rear_height) {
#ifndef CARPOCALYPSE2_MATCHING
    float ratio;
    float front_give;
    float rear_give;
    float damping;
    float rear_min;
    float front_min;
    float min_value;

#define UNK_SUSPENION_FACTOR 5.0f

    front_give = pCar->susp_give * pFront_give_factor * WORLD_SCALE;
    rear_give = pCar->steerable_suspension_give * pRear_give_factor * WORLD_SCALE;
    damping = pCar->damping * pDamping_factor;
    ratio = fabsf((pCar->wpos[0].v[2] - pCar->centre_of_mass_world_scale.v[2]) / (pCar->wpos[2].v[2] - pCar->centre_of_mass_world_scale.v[2]));
    pCar->sk[0] = (pCar->collision_info->M / (ratio + 1.0f)) * UNK_SUSPENION_FACTOR / rear_give;
    pCar->sb[0] = (pCar->collision_info->M / (ratio + 1.0f)) * sqrtf(UNK_SUSPENION_FACTOR) / sqrtf(rear_give);
    ratio = 1.0f / ratio;
    pCar->sk[1] = (pCar->collision_info->M / (ratio + 1.0f)) * UNK_SUSPENION_FACTOR / front_give;
    pCar->sb[1] = (pCar->collision_info->M / (ratio + 1.0f)) * sqrtf(UNK_SUSPENION_FACTOR) / sqrtf(front_give);

    pCar->sb[0] *= damping;
    pCar->sb[1] *= damping;
    pCar->susp_height[0] = pCar->ride_height + rear_give + pExtra_rear_height;
    pCar->susp_height[1] = pCar->ride_height + front_give + pExtra_front_height;

    rear_min = (pCar->wpos[0].v[1] - pCar->susp_height[0]) / WORLD_SCALE;
    front_min = (pCar->wpos[2].v[1] - pCar->susp_height[1]) / WORLD_SCALE;
    min_value = pCar->collision_info->bb1.min.v[1];
    min_value = MIN(min_value, rear_min);
    min_value = MIN(min_value, front_min);
    pCar->collision_info->bb2.min.v[1] = min_value;

#undef UNK_SUSPENION_FACTOR
#else
    __asm {
            sub esp, 8
            fld dword ptr [ecx + 0x1244]
            fld dword ptr [ecx + 0x122c]
            fsub dword ptr [ecx + 0x60]
            fxch st(1)
            fsub dword ptr [ecx + 0x60]
            mov edx, dword ptr [ecx + 8]
            fdivp st(1), st(0)
            fabs
            fst dword ptr [esp + 4]
            fsub dword ptr [gFloat_00589668]
            fld dword ptr [edx + 4]
            fld dword ptr [ecx + 0x1210]
            fxch st(2)
            _emit 0xd9
        _emit 0x5c
        _emit 0x24
        _emit 0x00
            _emit 0xd8
        _emit 0x74
        _emit 0x24
        _emit 0x00
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [gFloat_005897c4]
            fxch st(1)
            fmul dword ptr [gFloat_005896b4]
            fstp dword ptr [esp + 0x10]
            fdiv dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x10]
            fld qword ptr [gMatchDouble_00589730]
            fsqrt
            fxch st(1)
            fsqrt
            fxch st(2)
            fstp dword ptr [ecx + 0x1200]
            fld dword ptr [edx + 4]
            _emit 0xd8
        _emit 0x74
        _emit 0x24
        _emit 0x00
            fld dword ptr [esp + 4]
            fdivr qword ptr [gZero]
            fxch st(2)
            fstp dword ptr [esp + 4]
            fmul dword ptr [esp + 4]
            fxch st(1)
            fxch st(2)
            fdivp st(1), st(0)
            fld dword ptr [ecx + 0x11fc]
            fld dword ptr [ecx + 0x1214]
            fmul dword ptr [esp + 0xc]
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fmul dword ptr [gFloat_005896b4]
            fxch st(3)
            fst dword ptr [esp + 0xc]
            fxch st(3)
            fstp dword ptr [esp + 0xc]
            _emit 0xd9
        _emit 0x5c
        _emit 0x24
        _emit 0x00
            fstp dword ptr [ecx + 0x1208]
            fsub dword ptr [gFloat_00589668]
            fld dword ptr [edx + 4]
            fld dword ptr [esp + 0xc]
            fxch st(1)
            fdiv st(0), st(2)
            fmul dword ptr [gFloat_005897c4]
            fxch st(1)
            fsqrt
            fxch st(1)
            fdiv dword ptr [esp + 0xc]
            fstp dword ptr [ecx + 0x1204]
            fld dword ptr [edx + 4]
            fdiv st(0), st(2)
            fmul dword ptr [esp + 4]
            fxch st(1)
            fst dword ptr [esp + 0x14]
            fdivp st(1), st(0)
            fld dword ptr [esp + 0x10]
            fadd dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0xc]
            fadd dword ptr [esp + 0x18]
            fxch st(1)
            fadd dword ptr [ecx + 0x1220]
            fld dword ptr [ecx + 0x1228]
            fxch st(2)
            fadd dword ptr [ecx + 0x1220]
            fld dword ptr [ecx + 0x1240]
            fxch st(2)
            fstp dword ptr [esp + 0xc]
            fxch st(2)
            fsub dword ptr [esp + 0xc]
            fxch st(2)
            fstp dword ptr [esp + 0x14]
            fsub dword ptr [esp + 0x14]
            fxch st(1)
            fmul dword ptr [gFloat_005896d4]
            fxch st(1)
            fmul dword ptr [gFloat_005896d4]
            fld dword ptr [ecx + 0x1208]
            fxch st(3)
            fstp dword ptr [ecx + 0x120c]
            fld dword ptr [ecx + 0x120c]
            fxch st(2)
            fstp st(4)
            fld st(3)
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            fcomp dword ptr [esp + 0x10]
            fld dword ptr [esp + 0xc]
            fld dword ptr [esp + 0x14]
            fxch st(3)
            _emit 0xd8
        _emit 0x4c
        _emit 0x24
        _emit 0x00
            fxch st(2)
            _emit 0xd8
        _emit 0x4c
        _emit 0x24
        _emit 0x00
            fxch st(2)
            fstp dword ptr [ecx + 0x1208]
            fxch st(1)
            fstp dword ptr [ecx + 0x120c]
            fstp dword ptr [ecx + 0x1218]
            fstp dword ptr [ecx + 0x121c]
            mov eax, dword ptr [edx + 0x28]
            mov dword ptr [esp + 0xc], eax
            fnstsw ax
            test ah, 1
            je L0041fe1d
            fcom dword ptr [esp + 0xc]
            fnstsw ax
            test ah, 1
            jne L0041fe3f
    L0041fe1d:
            fstp st(0)
            fld dword ptr [esp + 0x10]
            fcomp dword ptr [esp + 0xc]
            fnstsw ax
            test ah, 1
            je L0041fe3b
            fld dword ptr [esp + 0x10]
            fstp dword ptr [edx + 0x40]
            add esp, 8
            ret 0x14
    L0041fe3b:
            fld dword ptr [esp + 0xc]
    L0041fe3f:
            fstp dword ptr [edx + 0x40]
            add esp, 8
            ret 0x14
            nop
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
#endif

// FUNCTION: CARMA2_HW 0x0041fe50
int C2_HOOK_FASTCALL TestForCarInSensiblePlace(tCar_spec *pCar_spec, br_vector3 *pVec3) {
    int r;

    if (!gProgram_state.racing) {
        return 1;
    }
    gTesting_car_for_sensible_place = 1;
    r = TestForObjectInSensiblePlace(pCar_spec->collision_info,
        gList_collision_infos,
        pVec3,
        &gWorld_callbacks);
    gTesting_car_for_sensible_place = 0;
    return r;
}

// FUNCTION: CARMA2_HW 0x0041fe90
void C2_NAKED C2_HOOK_FASTCALL RemoveNonCarFromActiveList(br_actor* pActor) {
#ifndef CARPOCALYPSE2_MATCHING
    tNon_car_spec* non_car;
    tNon_car_spec** non_car_list;
    int active_count;
    int i;

    non_car = pActor->type_data;
    active_count = gNum_active_non_cars;
    i = 0;
    if (active_count <= 0) {
        return;
    }
    non_car_list = gActive_non_car_list;
search_for_non_car:
    if (*non_car_list == non_car) {
        goto found_non_car;
    }
    i++;
    non_car_list++;
    if (i < active_count) {
        goto search_for_non_car;
    }
    return;

found_non_car:
    gNum_active_non_cars--;
    PHILRemoveObject(non_car->collision_info);
    for (; i < gNum_active_non_cars; i++) {
        gActive_non_car_list[i] = gActive_non_car_list[i + 1];
    }
    non_car->driver = eDriver_non_car_unused_slot;
    if (gCar_to_view == (tCar_spec*)non_car) {
        FUN_0040e530(NULL);
    }
#else
    __asm {
            push esi
            push edi
            mov edi, dword ptr [ecx + 0x5c]
            mov ecx, dword ptr [gNum_active_non_cars]
            xor esi, esi
            test ecx, ecx
            jle L0041fef9
            mov eax, offset gActive_non_car_list
    L0041fea6:
            cmp dword ptr [eax], edi
            je L0041feb5
            inc esi
            add eax, 4
            cmp esi, ecx
            jl L0041fea6
            pop edi
            pop esi
            ret
    L0041feb5:
            dec ecx
            mov dword ptr [gNum_active_non_cars], ecx
            mov ecx, dword ptr [edi + 8]
            call PHILRemoveObject
            mov ecx, dword ptr [gNum_active_non_cars]
            cmp esi, ecx
            jge L0041fee2
            lea eax, [esi*4 + gActive_non_car_list]
            sub ecx, esi
    L0041fed7:
            mov edx, dword ptr [eax + 4]
            mov dword ptr [eax], edx
            add eax, 4
            dec ecx
            jne L0041fed7
    L0041fee2:
            mov dword ptr [edi + 0xc], 0
            mov eax, dword ptr [gCar_to_view]
            cmp eax, edi
            jne L0041fef9
            xor ecx, ecx
            call FUN_0040e530
    L0041fef9:
            pop edi
            pop esi
            ret
            nop
            nop
            nop
            nop
    }
#endif
}

// FUNCTION: CARMA2_HW 0x004104b0
void C2_NAKED C2_HOOK_FASTCALL PanningExternalCamera(tCar_spec* c, tU32 pTime) {
#ifndef CARPOCALYPSE2_MATCHING
    br_matrix34* mat;
    br_scalar d;

    mat = &gCamera->t.t.mat;
    d = Vector3DistanceSquared((br_vector3*)&mat->m[3][0], &c->pos);
    if (d <= 102.91955471539592) {
        if (gSwitch_time != 0
            && (ARReplayPlaying() ? GetTotalTime() >= gSwitch_time : GetTotalTime() <= gSwitch_time)) {
            goto check_camera;
        }
        gCamera_incident_flag = 1;
        goto point_camera;
    }
check_camera:
    if (gCamera_incident_flag == 0 && d <= 205.83910943079184) {
        PointCameraAtCar(&c->pos, mat, 1.f);
        return;
    }
    if (d > 25.f) {
        br_vector3 dir;
        br_vector3 normal;
        br_scalar t;
        br_material* material;

        BrVector3Sub(&dir, &gCamera->t.t.translate.t, &c->pos);
        FindFace(&c->pos, &dir, &normal, &t, &material);
        if (t <= 1.f) {
            SetUpPanningCamera(c);
        }
    }
point_camera:
    PointCameraAtCar(&c->pos, mat, 1.f);
#else
    __asm {
            sub esp, 0x20
            mov eax, dword ptr [gCamera]
            push esi
            add eax, 0x2c
            mov esi, ecx
            push edi
            fld dword ptr [eax + 0x28]
            fld dword ptr [eax + 0x24]
            fsub dword ptr [esi + 0x4c]
            fxch st(1)
            fsub dword ptr [esi + 0x50]
            lea edi, [esi + 0x4c]
            fld dword ptr [eax + 0x2c]
            fsub dword ptr [esi + 0x54]
            fxch st(2)
            fst dword ptr [esp + 0x10]
            fxch st(1)
            fst dword ptr [esp + 0x14]
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fstp dword ptr [esp + 8]
            fstp st(0)
            fld dword ptr [esp + 8]
            fcomp qword ptr [gDOUBLE_00589478]
            fnstsw ax
            test ah, 0x41
            je L0041054c
            mov eax, dword ptr [gSwitch_time]
            test eax, eax
            je L00410540
            call ARReplayPlaying
            test eax, eax
            je L0041052e
            call GetTotalTime
            cmp eax, dword ptr [gSwitch_time]
            jmp L00410539
    L0041052e:
            call GetTotalTime
            cmp dword ptr [gSwitch_time], eax
    L00410539:
            sbb eax, eax
            inc eax
            test eax, eax
            jne L0041054c
    L00410540:
            mov dword ptr [gCamera_incident_flag], 1
            jmp L004105cb
    L0041054c:
            mov eax, dword ptr [gCamera_incident_flag]
            test eax, eax
            jne L00410566
            fld dword ptr [esp + 8]
            fcomp qword ptr [gDOUBLE_005894a8]
            fnstsw ax
            test ah, 0x41
            jne L004105cb
    L00410566:
            fld dword ptr [esp + 8]
            fcomp dword ptr [gFLOAT_0058948c]
            fnstsw ax
            test ah, 0x41
            je L004105c4
            mov eax, dword ptr [gCamera]
            lea ecx, [esp + 0xc]
            lea edx, [esp + 8]
            push ecx
            fld dword ptr [eax + 0x50]
            fsub dword ptr [edi]
            push edx
            lea edx, [esp + 0x18]
            mov ecx, edi
            fstp dword ptr [esp + 0x18]
            fld dword ptr [eax + 0x54]
            fsub dword ptr [edi + 4]
            fstp dword ptr [esp + 0x1c]
            fld dword ptr [eax + 0x58]
            fsub dword ptr [edi + 8]
            lea eax, [esp + 0x24]
            push eax
            fstp dword ptr [esp + 0x24]
            call FindFace
            fld dword ptr [esp + 8]
            fcomp dword ptr [gFLOAT_00589440]
            fnstsw ax
            test ah, 0x41
            je L004105cb
    L004105c4:
            mov ecx, esi
            call SetUpPanningCamera
    L004105cb:
            mov ecx, dword ptr [gCamera]
            push 0x3f800000
            lea edx, [ecx + 0x2c]
            mov ecx, edi
            call PointCameraAtCar
            pop edi
            pop esi
            add esp, 0x20
            ret
            nop
            nop
            nop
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

// FUNCTION: CARMA2_HW 0x004121b0
void C2_NAKED C2_HOOK_FASTCALL PangToCamera(br_vector3* pPos, br_matrix34* pMat)
{
#ifndef CARPOCALYPSE2_MATCHING
    br_camera* camera;
    br_scalar dx, dz, d, nx, nz;
    br_angle pitch;

    camera = (br_camera*)gCamera->type_data;

    dx = pPos->v[0] - pMat->m[3][0];
    dz = pPos->v[2] - pMat->m[3][2];
    d = sqrt(dx * dx + dz * dz);

    if (d >= BR_SCALAR_EPSILON * 2)
    {
        nx = dx / d;
        nz = dz / d;
    }
    else
    {
        nx = 1.0f;
        nz = 0.0f;
    }

    pMat->m[0][0] = -nz;
    pMat->m[0][1] = 0.0f;
    pMat->m[0][2] = -nx;
    pMat->m[1][0] = 0.0f;
    pMat->m[1][1] = 1.0f;
    pMat->m[1][2] = 0.0f;
    pMat->m[2][0] = -nx;
    pMat->m[2][1] = 0.0f;
    pMat->m[2][2] = -nz;

    pitch = BR_ATAN2(pMat->m[3][1] - pPos->v[1],
        sqrt((pMat->m[3][0] - pPos->v[2]) * (pMat->m[3][0] - pPos->v[2]) +
             (pMat->m[3][2] - pPos->v[0]) * (pMat->m[3][2] - pPos->v[0])));

    BrMatrix34PostRotateY(pMat, (br_angle)(camera->field_of_view / 5) - pitch);
#else
    __asm {
            _emit 0xd9
        _emit 0x01
            sub esp, 8
            mov eax, dword ptr [gCamera]
            push esi
            mov esi, edx
            push edi
            mov edi, dword ptr [eax + 0x5c]
            fsub dword ptr [esi + 0x24]
            fld dword ptr [ecx + 8]
            fsub dword ptr [esi + 0x2c]
            fld st(1)
            fmul st(0), st(2)
            fld st(1)
            fmul st(0), st(2)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gFLOAT_00589430]
            fnstsw ax
            test ah, 0x41
            jne L004121f1
            fdivr qword ptr [gOne_00589438]
            fld st(0)
            fmulp st(3), st(0)
            fmulp st(1), st(0)
            jmp L00412203
    L004121f1:
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fld dword ptr [gFLOAT_00589440]
            fld dword ptr [gFLOAT_00589418]
    L00412203:
            fld st(1)
            fxch st(1)
            fchs
            fxch st(2)
            fld st(2)
            fld dword ptr [esi + 0x2c]
            fxch st(1)
            _emit 0xd9
        _emit 0x1e
            fld dword ptr [esi + 0x24]
            fxch st(3)
            fchs
            fxch st(2)
            fstp dword ptr [esi + 8]
            fxch st(1)
            fstp dword ptr [esi + 0x18]
            fxch st(2)
            fstp dword ptr [esi + 0x20]
            xor eax, eax
            mov dword ptr [esi + 0x10], 0x3f800000
            fxch st(1)
            mov dword ptr [esi + 4], eax
            mov dword ptr [esi + 0xc], eax
            mov dword ptr [esi + 0x14], eax
            mov dword ptr [esi + 0x1c], eax
            fsub dword ptr [ecx + 8]
            fxch st(1)
            _emit 0xd8
        _emit 0x21
            fld dword ptr [esi + 0x28]
            fxch st(2)
            fst dword ptr [esp + 8]
            fxch st(1)
            fst dword ptr [esp + 0xc]
            fxch st(1)
            fmul dword ptr [esp + 8]
            fxch st(2)
            fsub dword ptr [ecx + 4]
            fxch st(1)
            fmul dword ptr [esp + 0xc]
            faddp st(2), st(0)
            fxch st(1)
            fsqrt
            fst dword ptr [esp + 0xc]
            fpatan
            fmul qword ptr [gRadiansToAngle_00589448]
            call _ftol
            xor ecx, ecx
            mov cx, word ptr [edi + 6]
            mov di, ax
            mov eax, 0x66666667
            imul ecx
            sar edx, 1
            mov ecx, edx
            shr ecx, 0x1f
            add edx, ecx
            sub edx, edi
            push edx
            push esi
            call BrMatrix34PreRotateX
            add esp, 8
            pop edi
            pop esi
            add esp, 8
            ret
            nop
            nop
            nop
            nop
            nop
            nop
    }
#endif
}

// FUNCTION: CARMA2_HW 0x0040f790
int C2_NAKED C2_HOOK_FASTCALL IncidentCam(tCar_spec* c, tU32 pTime) {
#ifndef CARPOCALYPSE2_MATCHING
    br_matrix34* m2;
    br_vector3 old_cam_pos;
    br_vector3 cam1;
    br_vector3 camP;
    br_vector3 tv;
    br_vector3 perp;
    br_vector3 vertical;
    br_vector3 scan_pos;
    br_vector3 left;
    br_vector3 right;
    br_vector3 scaled;
    br_vector3 dir;
    br_vector3 nor;
    br_material* material;
    br_scalar d;
    br_scalar ts;
    tU32 time_returned;
    tU32 scan_data[4];
    tS32 mode2;
    br_scalar towards2;
    tS32 time2;
    int scan_index = 0;
    tS32 scan_time;
    tCar_spec* car2;
    br_actor* ped_actor;
    br_actor* murderer;
    tU8 col_x;
    tU8 col_z;
    int removed = 0;

    m2 = &gCamera->t.t.mat;
    gPed_actor = NULL;
    if (gCamera_incident_mode == 3) {
        if (!GetPipeCarStateAtTime(-1, &gCamera_incident_mode, &gIncident_towards, gIncident_car_data, &gIncident_time)) {
            gCamera_incident_mode = 3;
        } else {
            if (gIncident_time < 0 && ARGetReplayDirection() >= 0) {
                gCamera_incident_mode = 3;
            } else {
                scan_time = abs(gIncident_time);
                if (scan_time > 2500) {
                    gCamera_incident_mode = 3;
                } else {
                    if (GetPipeCarStateAtTime(scan_time, &mode2, &towards2, scan_data, &time2)) {
                        do {
                            scan_index++;
                            if (scan_index > 10) {
                                break;
                            }
                            if (abs(time2) > 3500) {
                                break;
                            }
                            if (mode2 < gCamera_incident_mode
                                || (mode2 == gCamera_incident_mode && gIncident_towards <= towards2)) {
                                gCamera_incident_mode = mode2;
                                gIncident_car_data[0] = scan_data[0];
                                gIncident_car_data[1] = scan_data[1];
                                gIncident_car_data[2] = scan_data[2];
                                gIncident_car_data[3] = scan_data[3];
                                gIncident_towards = towards2;
                                gIncident_time = time2;
                            }
                        } while (GetPipeCarStateAtTime(abs(time2), &mode2, &towards2, scan_data, &time2));
                    }
                    if (abs(gIncident_time) > 2500) {
                        gCamera_incident_mode = 3;
                    } else if (gCamera_incident_mode == 2 && gIncident_towards < 0.1f) {
                        gCamera_incident_mode = 3;
                    } else {
                        if (gCamera_incident_mode == 2) {
                            ScanCarsPositions(c, &c->pos, 100000.f, -1, abs(time2), &scan_pos, &time_returned);
                            if (time_returned != 0 && Vector3DistanceSquared(&scan_pos, &c->pos) <= 102.91955471539592) {
                                BrVector3Sub(&tv, &scan_pos, (br_vector3*)gIncident_car_data);
                                tv.v[1] = scan_pos.v[1] + 2.f - ((br_vector3*)gIncident_car_data)->v[1];
                                BrVector3Normalise(&tv, &tv);
                                BrVector3Scale(&tv, &tv, 2.f);
                                BrVector3Set(&vertical, 0.f, 1.f, 0.f);
                                BrVector3Cross(&perp, &vertical, &tv);
                                BrVector3Add(&left, &scan_pos, &tv);
                                BrVector3Add(&left, &left, &perp);
                                left.v[1] += 2.f;
                                BrVector3Add(&right, &scan_pos, &tv);
                                BrVector3Sub(&right, &right, &perp);
                                right.v[1] += 2.f;
                                CollideCamera2(&scan_pos, &left, NULL, 1, NULL);
                                CollideCamera2(&scan_pos, &right, NULL, 1, NULL);
                                if (Vector3DistanceSquared(&left, &scan_pos) > Vector3DistanceSquared(&right, &scan_pos)) {
                                    BrVector3Copy(&gCamera->t.t.translate.t, &left);
                                } else {
                                    BrVector3Copy(&gCamera->t.t.translate.t, &right);
                                }
                            } else {
                                gCamera_incident_mode = 3;
                            }
                        }
                        gIncident_time += (tS32)GetTotalTime();
                    }
                }
            }
        }
    } else {
        gCamera_incident_flag = 1;
    }
    switch (gCamera_incident_mode) {
        case 0:
            BrVector3Copy(&old_cam_pos, &gCamera->t.t.translate.t);
            ped_actor = (br_actor*)gIncident_car_data[0];
            murderer = (br_actor*)gIncident_car_data[1];
            gPed_actor = ped_actor;
            XZToColumnXZ(&col_x, &col_z, murderer->t.t.translate.t.v[0], murderer->t.t.translate.t.v[2], &gProgram_state.track_spec);
            if (gProgram_state.track_spec.columns[col_z][col_x].actor_0x0 == murderer->parent) {
                BrActorRemove(murderer);
                removed = 1;
            }
            BrVector3Copy(&cam1, &ped_actor->t.t.translate.t);
            gIncident_car_data[1] = (tU32)c->car_master_actor;
            if (c->car_master_actor != NULL) {
                BrVector3Copy(&camP, &c->pos);
            } else if (c->car_master_actor->model != NULL) {
                BrVector3Sub(&scaled, &c->car_master_actor->model->bounds.max, &c->car_master_actor->model->bounds.min);
                BrVector3Scale(&scaled, &scaled, 0.5f);
                BrMatrix34ApplyP(&camP, &scaled, &c->car_master_actor->t.t.mat);
            } else {
                BrVector3Copy(&camP, &c->car_master_actor->t.t.translate.t);
            }
            if ((tU32)GetTotalTime() < (tU32)gIncident_time || ARGetReplayDirection() != 1) {
                BrVector3Sub(&tv, &cam1, &camP);
                tv.v[1] = 0.f;
                BrVector3Normalise(&tv, &tv);
                BrVector3Set(&vertical, 0.f, 0.4f, 0.f);
                BrVector3Cross(&perp, &tv, &vertical);
                if (gCamera_incident_direction) {
                    BrVector3Negate(&perp, &perp);
                }
                if (ARReplayPlaying()) {
                    BrVector3Accumulate(&perp, &tv);
                }
                BrVector3Add(&gCamera->t.t.translate.t, &cam1, &perp);
                gCamera->t.t.translate.t.v[1] += 0.25f;
                CollideCamera2(&cam1, &gCamera->t.t.translate.t, NULL, 1, NULL);
            }
            PangToCamera(&cam1, m2);
            ts = Vector3DistanceSquared(&gCamera->t.t.translate.t, &((br_actor*)gIncident_car_data[1])->t.t.translate.t);
            if (abs((tS32)GetTotalTime() - gIncident_time) > 2500) {
                gCamera_incident_mode = 3;
            }
            if (ARReplayPlaying() ? (tU32)(gIncident_time + 300) < GetTotalTime() : (tU32)GetTotalTime() < (tU32)(gIncident_time - 600)) {
                if (ts > 25.f) {
                    gCamera_incident_mode = 3;
                } else {
                    BrVector3Sub(&dir, &gCamera->t.t.translate.t, &((br_actor*)gIncident_car_data[1])->t.t.translate.t);
                    FindFace(&((br_actor*)gIncident_car_data[1])->t.t.translate.t, &dir, &nor, &d, &material);
                    if (d <= 1.f) {
                        gCamera_incident_mode = 3;
                    }
                }
            }
            if (removed) {
                XZToColumnXZ(&col_x, &col_z, ((br_actor*)gIncident_car_data[1])->t.t.translate.t.v[0], ((br_actor*)gIncident_car_data[1])->t.t.translate.t.v[2], &gProgram_state.track_spec);
                BrActorAdd(&gProgram_state.track_spec.columns[col_z][col_x].actor_0x0, (br_actor*)gIncident_car_data[1]);
            }
            BrVector3Sub(&tv, &cam1, &gCamera->t.t.translate.t);
            if (tv.v[0] * tv.v[0] + tv.v[2] * tv.v[2] < 0.0225) {
                BrVector3Copy(&gCamera->t.t.translate.t, &old_cam_pos);
                gPed_actor = NULL;
                return 0;
            }
            break;
        case 1:
            car2 = (tCar_spec*)gIncident_car_data[0];
            BrVector3Sub(&tv, &car2->pos, &c->pos);
            tv.v[1] = 0.f;
            BrVector3Normalise(&tv, &tv);
            BrVector3Scale(&tv, &tv, 2.f);
            BrVector3Add(&gCamera->t.t.translate.t, &car2->pos, &tv);
            gCamera->t.t.translate.t.v[1] += 1.f;
            CollideCamera2(&car2->pos, &gCamera->t.t.translate.t, NULL, 1, NULL);
            PangToCamera(&car2->pos, m2);
            ts = Vector3DistanceSquared(&gCamera->t.t.translate.t, &c->pos);
            if (fabsf((float)((tS32)GetTotalTime() - gIncident_time)) > 2500.f) {
                gCamera_incident_mode = 3;
            }
            if (ARReplayPlaying() ? (tU32)gIncident_time < GetTotalTime() : GetTotalTime() < (tU32)gIncident_time) {
                if (ts > 25.f) {
                    gCamera_incident_mode = 3;
                } else {
                    BrVector3Sub(&dir, &gCamera->t.t.translate.t, &c->pos);
                    FindFace(&c->pos, &dir, &nor, &d, &material);
                    if (d <= 1.f) {
                        gCamera_incident_mode = 3;
                    }
                }
            }
            break;
        case 2:
            PangToCamera(&c->pos, m2);
            ts = Vector3DistanceSquared(&gCamera->t.t.translate.t, &c->pos);
            if (fabsf((float)((tS32)GetTotalTime() - gIncident_time)) > 2500.f) {
                gCamera_incident_mode = 3;
            }
            if (ARReplayPlaying() ? (tU32)gIncident_time < GetTotalTime() : GetTotalTime() < (tU32)gIncident_time) {
                if (ts > 25.f) {
                    gCamera_incident_mode = 3;
                } else {
                    BrVector3Sub(&dir, &gCamera->t.t.translate.t, &c->pos);
                    FindFace(&c->pos, &dir, &nor, &d, &material);
                    if (d <= 1.f) {
                        gCamera_incident_mode = 3;
                    }
                }
            }
            break;
        default:
            gCamera_incident_mode = 3;
            break;
        }
        if (gCamera_incident_mode != 3) {
            return 1;
        }
        if (gIncident_camera_stack > 1) {
            SetUpPanningCamera(c);
            return 0;
        }
        gIncident_camera_stack++;
        if (IncidentCam(c, pTime)) {
            gIncident_camera_stack--;
            return 1;
        }
        gIncident_camera_stack--;
        return 0;
#else
    __asm {
    L0040f790:
            sub esp, 0x94
            mov eax, dword ptr [gCamera]
            push ebx
            push ebp
            push esi
            lea esi, [eax + 0x2c]
            mov eax, dword ptr [gCamera_incident_mode]
            push edi
            mov edi, ecx
            xor ebp, ebp
            cmp eax, 3
            mov dword ptr [esp + 0x90], edx
            mov dword ptr [esp + 0x70], edi
            mov dword ptr [gPed_actor], ebp
            jne L0040fc6c
            push offset gIncident_time
            push offset gIncident_car_data
            push offset gIncident_towards
            mov edx, offset gCamera_incident_mode
            or ecx, 0xffffffff
            call GetPipeCarStateAtTime
            test eax, eax
            jne L0040f7f4
            mov eax, 3
            mov dword ptr [gCamera_incident_mode], eax
            jmp L0040fc76
    L0040f7f4:
            cmp dword ptr [gIncident_time], ebp
            jge L0040f814
            call ARGetReplayDirection
            test eax, eax
            jl L0040f814
            mov eax, 3
            mov dword ptr [gCamera_incident_mode], eax
            jmp L0040fc76
    L0040f814:
            mov eax, dword ptr [gIncident_time]
            cdq
            xor eax, edx
            sub eax, edx
            cmp eax, 0x9c4
            jle L0040f834
            mov eax, 3
            mov dword ptr [gCamera_incident_mode], eax
            jmp L0040fc76
    L0040f834:
            lea ecx, [esp + 0x2c]
            lea edx, [esp + 0x94]
            push ecx
            lea ecx, [esp + 0x78]
            push edx
            push ecx
            lea edx, [esp + 0x3c]
            mov ecx, eax
            call GetPipeCarStateAtTime
            test eax, eax
            je L0040f904
    L0040f859:
            inc ebp
            cmp ebp, 0xa
            jg L0040f904
            mov ebx, dword ptr [esp + 0x2c]
            mov eax, ebx
            cdq
            mov ecx, eax
            xor ecx, edx
            sub ecx, edx
            cmp ecx, 0xdac
            jg L0040f904
            mov edx, dword ptr [esp + 0x30]
            mov eax, dword ptr [gCamera_incident_mode]
            cmp edx, eax
            jl L0040f89c
            jne L0040f8e1
            fld dword ptr [esp + 0x74]
            fcomp dword ptr [gIncident_towards]
            fnstsw ax
            test ah, 1
            jne L0040f8e1
    L0040f89c:
            mov eax, dword ptr [esp + 0x94]
            mov dword ptr [gCamera_incident_mode], edx
            mov dword ptr [gIncident_car_data], eax
            mov eax, dword ptr [esp + 0x98]
            mov dword ptr [gIncident_car_data+0x4], eax
            mov eax, dword ptr [esp + 0x9c]
            mov dword ptr [gIncident_car_data+0x8], eax
            mov eax, dword ptr [esp + 0xa0]
            mov dword ptr [gIncident_car_data+0xc], eax
            mov eax, dword ptr [esp + 0x74]
            mov dword ptr [gIncident_towards], eax
            mov dword ptr [gIncident_time], ebx
    L0040f8e1:
            lea edx, [esp + 0x2c]
            lea eax, [esp + 0x94]
            push edx
            lea edx, [esp + 0x78]
            push eax
            push edx
            lea edx, [esp + 0x3c]
            call GetPipeCarStateAtTime
            test eax, eax
            jne L0040f859
    L0040f904:
            mov eax, dword ptr [gIncident_time]
            cdq
            mov ecx, eax
            xor ecx, edx
            sub ecx, edx
            cmp ecx, 0x9c4
            jle L0040f927
            mov eax, 3
            mov dword ptr [gCamera_incident_mode], eax
            jmp L0040fc76
    L0040f927:
            mov eax, dword ptr [gCamera_incident_mode]
            sub eax, 0
            je L0040fc52
            sub eax, 2
            jne L0040fc52
            fld dword ptr [gIncident_towards]
            fcomp dword ptr [gMatchFloat_00589470]
            fnstsw ax
            test ah, 1
            je L0040f960
            mov eax, 3
            mov dword ptr [gCamera_incident_mode], eax
            jmp L0040fc76
    L0040f960:
            lea eax, [esp + 0x2c]
            lea edx, [esp + 0x20]
            push eax
            push edx
            lea ebx, [edi + 0x4c]
            push ecx
            push -1
            push 0x47c35000
            mov edx, ebx
            mov ecx, edi
            call ScanCarsPositions
            mov eax, dword ptr [esp + 0x2c]
            test eax, eax
            je L0040fc48
            fld dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x20]
            _emit 0xd8
        _emit 0x23
            fxch st(1)
            fsub dword ptr [edi + 0x50]
            fld dword ptr [esp + 0x28]
            fsub dword ptr [edi + 0x54]
            fxch st(2)
            fst dword ptr [esp + 0x34]
            fxch st(1)
            fst dword ptr [esp + 0x38]
            fxch st(1)
            fmul dword ptr [esp + 0x34]
            fxch st(1)
            fmul dword ptr [esp + 0x38]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fcomp qword ptr [gDOUBLE_00589478]
            fnstsw ax
            test ah, 0x41
            fstp st(0)
            je L0040fc48
            fld dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x20]
            fsub dword ptr [gIncident_car_data]
            fxch st(1)
            fsub dword ptr [gIncident_car_data+0x4]
            fld dword ptr [esp + 0x28]
            fsub dword ptr [gIncident_car_data+0x8]
            fld st(2)
            fld st(2)
            fxch st(1)
            fmul st(0), st(4)
            fxch st(1)
            fmul st(0), st(3)
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [esp + 0x24]
            fsub dword ptr [gMatchFloat_00589480]
            fxch st(1)
            faddp st(2), st(0)
            fxch st(1)
            fsqrt
            fst dword ptr [esp + 0x10]
            fcom dword ptr [gFLOAT_00589430]
            fxch st(1)
            fstp dword ptr [esp + 0x50]
            fnstsw ax
            test ah, 0x41
            jne L0040fa4c
            fdivr qword ptr [gOne_00589438]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmulp st(5), st(0)
            fmulp st(3), st(0)
            fmul st(0), st(1)
            fstp dword ptr [esp + 0x3c]
            fstp st(0)
            jmp L0040fa68
    L0040fa4c:
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fld dword ptr [gFLOAT_00589440]
            fld dword ptr [gFLOAT_00589418]
            mov dword ptr [esp + 0x3c], 0
    L0040fa68:
            fld dword ptr [esp + 0x3c]
            fadd st(0), st(0)
            fxch st(2)
            fadd st(0), st(0)
            fld dword ptr [gFLOAT_00589418]
            fxch st(2)
            fadd st(0), st(0)
            fld dword ptr [esp + 0x50]
            fxch st(4)
            fst dword ptr [esp + 0x3c]
            fld dword ptr [esp + 0x3c]
            fxch st(3)
            fst dword ptr [esp + 0x34]
            fxch st(2)
            fstp dword ptr [esp + 0x38]
            fxch st(4)
            fadd dword ptr [esp + 0x38]
            fxch st(3)
            fstp dword ptr [esp + 0x10]
            fxch st(3)
            fsub dword ptr [esp + 0x10]
            fxch st(2)
            fst dword ptr [esp + 0x50]
            fxch st(2)
            fst dword ptr [esp + 0x40]
            mov dword ptr [esp + 0x44], 0
            push 0
            fld dword ptr [esp + 0x48]
            fadd dword ptr [esp + 0x54]
            fxch st(3)
            fsub dword ptr [esp + 0x48]
            fxch st(4)
            fsubr dword ptr [esp + 0x14]
            fxch st(3)
            fstp dword ptr [esp + 0x80]
            fxch st(3)
            fstp dword ptr [esp + 0x60]
            fxch st(1)
            fst dword ptr [esp + 0x4c]
            fld dword ptr [esp + 0x38]
            fadd dword ptr [esp + 0x24]
            fxch st(2)
            fadd dword ptr [esp + 0x2c]
            fxch st(2)
            fst dword ptr [esp + 0x50]
            fxch st(2)
            fst dword ptr [esp + 0x58]
            fxch st(3)
            fadd dword ptr [esp + 0x50]
            fxch st(1)
            fadd dword ptr [esp + 0x58]
            fxch st(2)
            fsub dword ptr [esp + 0x44]
            fxch st(3)
            fsub dword ptr [esp + 0x4c]
            fxch st(1)
            fstp dword ptr [esp + 0x7c]
            fxch st(1)
            fstp dword ptr [esp + 0x84]
            fxch st(1)
            fstp dword ptr [esp + 0x5c]
            push 1
            push 0
            fstp dword ptr [esp + 0x6c]
            lea edx, [esp + 0x84]
            lea ecx, [esp + 0x2c]
            call CollideCamera2
            lea edx, [esp + 0x58]
            lea ecx, [esp + 0x20]
            push 0
            push 1
            push 0
            call CollideCamera2
            fld dword ptr [esp + 0x78]
            fld dword ptr [esp + 0x7c]
            fld dword ptr [esp + 0x80]
            fld dword ptr [esp + 0x58]
            fld dword ptr [esp + 0x5c]
            fld dword ptr [esp + 0x60]
            fxch st(5)
            fsub dword ptr [esp + 0x20]
            fxch st(4)
            fsub dword ptr [esp + 0x24]
            fxch st(3)
            fsub dword ptr [esp + 0x28]
            fxch st(2)
            fsub dword ptr [esp + 0x20]
            fxch st(1)
            fsub dword ptr [esp + 0x24]
            fxch st(5)
            fsub dword ptr [esp + 0x28]
            fxch st(1)
            fstp dword ptr [esp + 0x4c]
            fxch st(4)
            fstp dword ptr [esp + 0x50]
            fxch st(3)
            fstp dword ptr [esp + 0x54]
            fld st(1)
            fld st(1)
            fld dword ptr [esp + 0x4c]
            fld dword ptr [esp + 0x50]
            fxch st(3)
            fmul st(0), st(5)
            fld st(6)
            fxch st(3)
            fmul st(0), st(5)
            faddp st(1), st(0)
            fxch st(1)
            fmul dword ptr [esp + 0x4c]
            fld dword ptr [esp + 0x54]
            fxch st(3)
            fmul st(0), st(7)
            faddp st(2), st(0)
            fxch st(3)
            fmul dword ptr [esp + 0x50]
            faddp st(3), st(0)
            fxch st(1)
            fmul dword ptr [esp + 0x54]
            faddp st(2), st(0)
            fxch st(1)
            fcompp
            fxch st(2)
            fstp st(0)
            fxch st(1)
            fstp st(0)
            fnstsw ax
            test ah, 1
            fstp st(0)
            je L0040fc10
            mov eax, dword ptr [esp + 0x7c]
            mov ecx, dword ptr [esp + 0x80]
            fld dword ptr [esp + 0x78]
            mov dword ptr [esp + 0x38], eax
            mov dword ptr [esp + 0x3c], ecx
            jmp L0040fc24
    L0040fc10:
            mov edx, dword ptr [esp + 0x5c]
            mov eax, dword ptr [esp + 0x60]
            fld dword ptr [esp + 0x58]
            mov dword ptr [esp + 0x38], edx
            mov dword ptr [esp + 0x3c], eax
    L0040fc24:
            mov ecx, dword ptr [gCamera]
            fstp dword ptr [ecx + 0x50]
            fld dword ptr [esp + 0x38]
            mov edx, dword ptr [gCamera]
            fstp dword ptr [edx + 0x54]
            fld dword ptr [esp + 0x3c]
            mov eax, dword ptr [gCamera]
            fstp dword ptr [eax + 0x58]
            jmp L0040fc52
    L0040fc48:
            mov dword ptr [gCamera_incident_mode], 3
    L0040fc52:
            call GetTotalTime
            mov ecx, dword ptr [gIncident_time]
            add ecx, eax
            mov eax, dword ptr [gCamera_incident_mode]
            mov dword ptr [gIncident_time], ecx
            jmp L0040fc76
    L0040fc6c:
            mov dword ptr [gCamera_incident_flag], 1
    L0040fc76:
            cmp eax, 3
            je L0040fd1a
            sub eax, 0
            je L00410009
            dec eax
            je L0040fe20
            dec eax
            je L0040fd27
            mov dword ptr [gCamera_incident_mode], 3
    L0040fca0:
            cmp dword ptr [gCamera_incident_mode], 3
            je L0040fcb9
            mov eax, 1
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x94
            ret
    L0040fcb9:
            cmp dword ptr [gIncident_camera_stack], 1
            jle L0040fcd8
            mov ecx, dword ptr [esp + 0x70]
            call SetUpPanningCamera
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x94
            ret
    L0040fcd8:
            mov edx, dword ptr [gIncident_camera_stack]
            mov ecx, dword ptr [esp + 0x70]
            inc edx
            mov dword ptr [gIncident_camera_stack], edx
            mov edx, dword ptr [esp + 0x90]
            call L0040f790
            test eax, eax
            mov eax, dword ptr [gIncident_camera_stack]
            je L0040fd14
            dec eax
            mov dword ptr [gIncident_camera_stack], eax
            mov eax, 1
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x94
            ret
    L0040fd14:
            dec eax
            mov dword ptr [gIncident_camera_stack], eax
    L0040fd1a:
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x94
            ret
    L0040fd27:
            lea ebx, [edi + 0x4c]
            mov edx, esi
            mov ecx, ebx
            call PangToCamera
            fld dword ptr [esi + 0x24]
            _emit 0xd8
        _emit 0x23
            fstp dword ptr [esp + 0x14]
            fld dword ptr [esi + 0x28]
            fsub dword ptr [edi + 0x50]
            fld dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            fld dword ptr [esi + 0x2c]
            fsub dword ptr [edi + 0x54]
            fld dword ptr [esp + 0x18]
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fst dword ptr [esp + 0x1c]
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fstp dword ptr [esp + 0x2c]
            call GetTotalTime
            sub eax, dword ptr [gIncident_time]
            mov dword ptr [esp + 0x10], eax
            fild dword ptr [esp + 0x10]
            fabs
            fcomp dword ptr [gMatchFloat_00589488]
            fnstsw ax
            test ah, 0x41
            jne L0040fd9e
            mov dword ptr [gCamera_incident_mode], 3
    L0040fd9e:
            call ARReplayPlaying
            test eax, eax
            je L0040fdb4
            call GetTotalTime
            cmp dword ptr [gIncident_time], eax
            jmp L0040fdbf
    L0040fdb4:
            call GetTotalTime
            cmp eax, dword ptr [gIncident_time]
    L0040fdbf:
            sbb eax, eax
            neg eax
            test eax, eax
            je L0040fca0
            fld dword ptr [esp + 0x2c]
            fcomp dword ptr [gFLOAT_0058948c]
            fnstsw ax
            test ah, 0x41
            je L0040fffa
            fld dword ptr [esi + 0x24]
            _emit 0xd8
        _emit 0x23
            lea ecx, [esp + 0x30]
            lea edx, [esp + 0x10]
            push ecx
            lea eax, [esp + 0x5c]
            push edx
            push eax
            fstp dword ptr [esp + 0x4c]
            fld dword ptr [esi + 0x28]
            fsub dword ptr [ebx + 4]
            lea edx, [esp + 0x4c]
            mov ecx, ebx
            fstp dword ptr [esp + 0x50]
            fld dword ptr [esi + 0x2c]
            fsub dword ptr [ebx + 8]
            fstp dword ptr [esp + 0x54]
            call FindFace
            fld dword ptr [esp + 0x10]
            jmp L0040ffe9
    L0040fe20:
            mov eax, dword ptr [gIncident_car_data]
            lea ebp, [edi + 0x4c]
            fld dword ptr [eax + 0x4c]
            _emit 0xd8
        _emit 0x65
        _emit 0x00
            lea ebx, [eax + 0x4c]
            lea ecx, [eax + 0x50]
            add eax, 0x54
            mov dword ptr [esp + 0x10], eax
            fstp dword ptr [esp + 0x14]
            _emit 0xd9
        _emit 0x01
            fsub dword ptr [edi + 0x50]
            fld dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            _emit 0xd9
        _emit 0x00
            fsub dword ptr [edi + 0x54]
            fxch st(1)
            fld st(1)
            fmul st(0), st(2)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gFLOAT_00589430]
            fnstsw ax
            test ah, 0x41
            jne L0040fe8a
            fdivr qword ptr [gOne_00589438]
            fld st(0)
            fmul dword ptr [esp + 0x14]
            fld dword ptr [gFLOAT_00589418]
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp st(3)
            jmp L0040fea0
    L0040fe8a:
            fstp st(0)
            fstp st(0)
            fld dword ptr [gFLOAT_00589440]
            fld dword ptr [gFLOAT_00589418]
            fld dword ptr [gFLOAT_00589418]
    L0040fea0:
            fxch st(2)
            fadd st(0), st(0)
            fxch st(1)
            fadd st(0), st(0)
            fxch st(2)
            fadd st(0), st(0)
            fxch st(1)
            fst dword ptr [esp + 0x14]
            fxch st(2)
            fstp dword ptr [esp + 0x18]
            lea edi, [esi + 0x24]
            mov eax, dword ptr [esp + 0x10]
            fstp dword ptr [esp + 0x1c]
            push 0
            push 1
            _emit 0xd8
        _emit 0x03
            push 0
            mov edx, edi
            _emit 0xd9
        _emit 0x1f
            fld dword ptr [esp + 0x24]
            _emit 0xd8
        _emit 0x01
            mov ecx, ebx
            fstp dword ptr [esi + 0x28]
            fld dword ptr [esi + 0x28]
            fld dword ptr [esp + 0x28]
            _emit 0xd8
        _emit 0x00
            fxch st(1)
            _emit 0xd8
        _emit 0x25
        _emit 0x90
        _emit 0x94
        _emit 0x58
        _emit 0x00
            fxch st(1)
            fstp dword ptr [esi + 0x2c]
            fstp dword ptr [esi + 0x28]
            call CollideCamera2
            mov edx, esi
            mov ecx, ebx
            call PangToCamera
            _emit 0xd9
        _emit 0x07
            _emit 0xd8
        _emit 0x65
        _emit 0x00
            mov eax, dword ptr [esp + 0x70]
            fstp dword ptr [esp + 0x14]
            fld dword ptr [esi + 0x28]
            fsub dword ptr [eax + 0x50]
            fld dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            fld dword ptr [esi + 0x2c]
            fsub dword ptr [eax + 0x54]
            fld dword ptr [esp + 0x18]
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fst dword ptr [esp + 0x1c]
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fstp dword ptr [esp + 0x2c]
            call GetTotalTime
            sub eax, dword ptr [gIncident_time]
            mov dword ptr [esp + 0x10], eax
            fild dword ptr [esp + 0x10]
            fabs
            fcomp dword ptr [gMatchFloat_00589488]
            fnstsw ax
            test ah, 0x41
            jne L0040ff70
            mov dword ptr [gCamera_incident_mode], 3
    L0040ff70:
            call ARReplayPlaying
            test eax, eax
            je L0040ff86
            call GetTotalTime
            cmp dword ptr [gIncident_time], eax
            jmp L0040ff91
    L0040ff86:
            call GetTotalTime
            cmp eax, dword ptr [gIncident_time]
    L0040ff91:
            sbb eax, eax
            neg eax
            test eax, eax
            je L0040fca0
            fld dword ptr [esp + 0x2c]
            fcomp dword ptr [gFLOAT_0058948c]
            fnstsw ax
            test ah, 0x41
            je L0040fffa
            _emit 0xd9
        _emit 0x07
            _emit 0xd8
        _emit 0x65
        _emit 0x00
            lea ecx, [esp + 0x30]
            lea edx, [esp + 0x10]
            push ecx
            lea eax, [esp + 0x5c]
            push edx
            push eax
            fstp dword ptr [esp + 0x4c]
            fld dword ptr [edi + 4]
            fsub dword ptr [ebp + 4]
            lea edx, [esp + 0x4c]
            mov ecx, ebp
            fstp dword ptr [esp + 0x50]
            fld dword ptr [edi + 8]
            fsub dword ptr [ebp + 8]
            fstp dword ptr [esp + 0x54]
            call FindFace
            fld dword ptr [esp + 0x10]
    L0040ffe9:
            fcomp dword ptr [gFLOAT_00589440]
            fnstsw ax
            test ah, 0x41
            je L0040fca0
    L0040fffa:
            mov dword ptr [gCamera_incident_mode], 3
            jmp L0040fca0
    L00410009:
            mov ecx, dword ptr [esi + 0x24]
            mov eax, dword ptr [esi + 0x2c]
            mov edx, dword ptr [esi + 0x28]
            lea ebx, [esi + 0x24]
            mov dword ptr [esp + 0x40], ecx
            mov ecx, dword ptr [gIncident_car_data]
            mov dword ptr [esp + 0x48], eax
            mov eax, dword ptr [gIncident_car_data+0x4]
            mov dword ptr [esp + 0x44], edx
            mov dword ptr [gPed_actor], ecx
            mov edx, dword ptr [eax + 0x58]
            mov ebp, eax
            mov eax, dword ptr [eax + 0x50]
            push offset gProgram_state+0x1ba0
            push edx
            push eax
            lea edx, [esp + 0x1c]
            lea ecx, [esp + 0x3c]
            call XZToColumnXZ
            mov eax, dword ptr [esp + 0x30]
            mov ecx, dword ptr [esp + 0x10]
            and eax, 0xff
            and ecx, 0xff
            lea edx, [eax + eax*2]
            mov eax, dword ptr [gProgram_state+0x1bb8]
            mov ecx, dword ptr [eax + ecx*4]
            mov eax, dword ptr [ebp + 0xc]
            mov edx, dword ptr [ecx + edx*4]
            cmp edx, eax
            jne L00410086
            push ebp
            call BrActorRemove
            add esp, 4
            mov ebp, 1
            jmp L00410088
    L00410086:
            xor ebp, ebp
    L00410088:
            mov eax, dword ptr [gIncident_car_data]
            mov ecx, dword ptr [eax + 0x50]
            mov dword ptr [esp + 0x64], ecx
            mov edx, dword ptr [eax + 0x54]
            mov dword ptr [esp + 0x68], edx
            mov eax, dword ptr [eax + 0x58]
            mov dword ptr [esp + 0x6c], eax
            mov eax, dword ptr [edi + 0x10]
            test eax, eax
            mov dword ptr [gIncident_car_data+0x4], eax
            je L004100d1
            mov ecx, dword ptr [edi + 0x4c]
            mov edx, dword ptr [edi + 0x50]
            mov eax, dword ptr [edi + 0x54]
            mov dword ptr [esp + 0x84], ecx
            mov dword ptr [esp + 0x88], edx
            mov dword ptr [esp + 0x8c], eax
            jmp L0041017b
    L004100d1:
            _emit 0xa1
        _emit 0x18
        _emit 0x00
        _emit 0x00
        _emit 0x00
            test eax, eax
            je L00410155
            mov ecx, eax
            mov edx, eax
            lea eax, [esp + 0x14]
            push 0x2c
            fld dword ptr [ecx + 0x40]
            fsub dword ptr [edx + 0x34]
            push eax
            lea ecx, [esp + 0x8c]
            push ecx
            fstp dword ptr [esp + 0x20]
            _emit 0x8b
        _emit 0x15
        _emit 0x18
        _emit 0x00
        _emit 0x00
        _emit 0x00
            fld dword ptr [esp + 0x20]
            fld dword ptr [edx + 0x44]
            mov eax, edx
            fsub dword ptr [eax + 0x38]
            fxch st(1)
            fmul dword ptr [gMatchFloat_00589494]
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            _emit 0x8b
        _emit 0x0d
        _emit 0x18
        _emit 0x00
        _emit 0x00
        _emit 0x00
            fld dword ptr [esp + 0x24]
            fld dword ptr [ecx + 0x48]
            mov edx, ecx
            fsub dword ptr [edx + 0x3c]
            fxch st(1)
            fmul dword ptr [gMatchFloat_00589494]
            fxch st(2)
            fstp dword ptr [esp + 0x20]
            fxch st(1)
            fxch st(1)
            fmul dword ptr [gMatchFloat_00589494]
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fstp dword ptr [esp + 0x28]
            call BrMatrix34ApplyP
            add esp, 0xc
            jmp L0041017b
    L00410155:
            _emit 0xa1
        _emit 0x50
        _emit 0x00
        _emit 0x00
        _emit 0x00
            mov dword ptr [esp + 0x84], eax
            _emit 0x8b
        _emit 0x0d
        _emit 0x54
        _emit 0x00
        _emit 0x00
        _emit 0x00
            mov dword ptr [esp + 0x88], ecx
            _emit 0x8b
        _emit 0x15
        _emit 0x58
        _emit 0x00
        _emit 0x00
        _emit 0x00
            mov dword ptr [esp + 0x8c], edx
    L0041017b:
            call GetTotalTime
            cmp eax, dword ptr [gIncident_time]
            jb L00410196
            call ARGetReplayDirection
            cmp eax, 1
            je L004102e4
    L00410196:
            fld dword ptr [esp + 0x6c]
            fld dword ptr [esp + 0x64]
            fsub dword ptr [esp + 0x84]
            fxch st(1)
            fsub dword ptr [esp + 0x8c]
            fld st(1)
            fmul st(0), st(2)
            fld st(1)
            fmul st(0), st(2)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gFLOAT_00589430]
            fnstsw ax
            test ah, 0x41
            jne L004101ed
            fdivr qword ptr [gOne_00589438]
            mov dword ptr [esp + 0x18], 0
            fld st(0)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(2)
            fxch st(1)
            fstp dword ptr [esp + 0x14]
            fstp dword ptr [esp + 0x1c]
            fstp st(0)
            fstp st(0)
            jmp L0041020b
    L004101ed:
            fstp st(0)
            fstp st(0)
            fstp st(0)
            mov dword ptr [esp + 0x14], 0x3f800000
            mov dword ptr [esp + 0x18], 0
            mov dword ptr [esp + 0x1c], 0
    L0041020b:
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x1c]
            fld dword ptr [gFLOAT_00589418]
            fxch st(2)
            fmul dword ptr [gMatchFloat_00589498]
            fxch st(1)
            fmul dword ptr [gMatchFloat_00589498]
            fld dword ptr [gFLOAT_00589418]
            fxch st(2)
            fsub st(0), st(3)
            fxch st(1)
            fsubr st(0), st(3)
            fxch st(2)
            fstp dword ptr [esp + 0x24]
            mov eax, dword ptr [gCamera_incident_direction]
            fxch st(1)
            fstp dword ptr [esp + 0x20]
            test eax, eax
            fstp dword ptr [esp + 0x28]
            fstp st(0)
            je L00410270
            fld dword ptr [esp + 0x20]
            fchs
            fstp dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x24]
            fchs
            fstp dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x28]
            fchs
            fstp dword ptr [esp + 0x28]
    L00410270:
            call ARReplayPlaying
            fld dword ptr [esp + 0x20]
            test eax, eax
            je L004102a3
            fld dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x28]
            fxch st(2)
            fadd dword ptr [esp + 0x14]
            fxch st(1)
            fadd dword ptr [esp + 0x18]
            fxch st(2)
            fadd dword ptr [esp + 0x1c]
            fxch st(2)
            fstp dword ptr [esp + 0x24]
            fxch st(1)
            fstp dword ptr [esp + 0x28]
    L004102a3:
            fld dword ptr [esp + 0x64]
            fadd st(0), st(1)
            push 0
            push 1
            push 0
            mov edx, ebx
            lea ecx, [esp + 0x70]
            _emit 0xd9
        _emit 0x1b
            fstp st(0)
            fld dword ptr [esp + 0x74]
            fadd dword ptr [esp + 0x30]
            fstp dword ptr [esi + 0x28]
            fld dword ptr [esi + 0x28]
            fld dword ptr [esp + 0x78]
            fadd dword ptr [esp + 0x34]
            fxch st(1)
            fsub dword ptr [gMatchFloat_0058949c]
            fxch st(1)
            fstp dword ptr [esi + 0x2c]
            fstp dword ptr [esi + 0x28]
            call CollideCamera2
    L004102e4:
            mov edx, esi
            lea ecx, [esp + 0x64]
            call PangToCamera
            mov eax, dword ptr [gIncident_car_data+0x4]
            _emit 0xd9
        _emit 0x03
            fsub dword ptr [eax + 0x50]
            fstp dword ptr [esp + 0x14]
            fld dword ptr [esi + 0x28]
            fsub dword ptr [eax + 0x54]
            fld dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            fld dword ptr [esi + 0x2c]
            fsub dword ptr [eax + 0x58]
            fld dword ptr [esp + 0x18]
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fst dword ptr [esp + 0x1c]
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fstp dword ptr [esp + 0x2c]
            call GetTotalTime
            sub eax, dword ptr [gIncident_time]
            cdq
            xor eax, edx
            sub eax, edx
            cmp eax, 0x9c4
            jle L00410354
            mov dword ptr [gCamera_incident_mode], 3
    L00410354:
            call ARReplayPlaying
            test eax, eax
            je L00410372
            call GetTotalTime
            mov ecx, dword ptr [gIncident_time]
            add ecx, 0x12c
            cmp ecx, eax
            jmp L00410385
    L00410372:
            call GetTotalTime
            mov edx, dword ptr [gIncident_time]
            add edx, 0xfffffda8
            cmp eax, edx
    L00410385:
            sbb eax, eax
            neg eax
            test eax, eax
            je L004103f6
            fld dword ptr [esp + 0x2c]
            fcomp dword ptr [gFLOAT_0058948c]
            fnstsw ax
            test ah, 0x41
            je L004103ec
            mov eax, dword ptr [gIncident_car_data+0x4]
            lea edx, [esp + 0x30]
            _emit 0xd9
        _emit 0x03
            fsub dword ptr [eax + 0x50]
            lea ecx, [eax + 0x50]
            push edx
            lea eax, [esp + 0x14]
            lea edx, [esp + 0x7c]
            push eax
            push edx
            fstp dword ptr [esp + 0x64]
            fld dword ptr [ebx + 4]
            fsub dword ptr [ecx + 4]
            lea edx, [esp + 0x64]
            fstp dword ptr [esp + 0x68]
            fld dword ptr [ebx + 8]
            fsub dword ptr [ecx + 8]
            fstp dword ptr [esp + 0x6c]
            call FindFace
            fld dword ptr [esp + 0x10]
            fcomp dword ptr [gFLOAT_00589440]
            fnstsw ax
            test ah, 0x41
            je L004103f6
    L004103ec:
            mov dword ptr [gCamera_incident_mode], 3
    L004103f6:
            test ebp, ebp
            je L00410446
            mov eax, dword ptr [gIncident_car_data+0x4]
            push offset gProgram_state+0x1ba0
            mov edi, eax
            mov ecx, dword ptr [eax + 0x58]
            mov edx, dword ptr [eax + 0x50]
            push ecx
            push edx
            lea edx, [esp + 0x1c]
            lea ecx, [esp + 0x3c]
            call XZToColumnXZ
            mov eax, dword ptr [esp + 0x30]
            mov ecx, dword ptr [esp + 0x10]
            and eax, 0xff
            and ecx, 0xff
            push edi
            lea edx, [eax + eax*2]
            mov eax, dword ptr [gProgram_state+0x1bb8]
            mov ecx, dword ptr [eax + ecx*4]
            mov edx, dword ptr [ecx + edx*4]
            push edx
            call BrActorAdd
            add esp, 8
    L00410446:
            fld dword ptr [esp + 0x6c]
            fld dword ptr [esp + 0x64]
            _emit 0xd8
        _emit 0x23
            fxch st(1)
            fsub dword ptr [esi + 0x2c]
            fxch st(1)
            fst dword ptr [esp + 0x10]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul st(0), st(2)
            faddp st(1), st(0)
            fcomp qword ptr [gMatchDouble_005894a0]
            fnstsw ax
            test ah, 1
            fstp st(0)
            je L0040fca0
            mov ecx, dword ptr [esp + 0x44]
            mov edx, dword ptr [esp + 0x48]
            mov eax, dword ptr [esp + 0x40]
            mov dword ptr [esi + 0x28], ecx
            mov dword ptr [esi + 0x2c], edx
            pop edi
            pop esi
            mov dword ptr [ebx], eax
            pop ebp
            mov dword ptr [gPed_actor], 0
            xor eax, eax
            pop ebx
            add esp, 0x94
            ret
            nop
            nop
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

// FUNCTION: CARMA2_HW 0x004ff530
void C2_HOOK_FASTCALL ResetCarSpecialVolume(tPhysics_object* pObject) {
    br_vector3 direction;
    br_vector3 normal;
    br_scalar distance;
    br_material* material;
    tSpecial_volume* volume;
    char* mat_id;

    volume = NULL;
    BrVector3Set(&direction, 0.f, 200.f, 0.f);
    DisablePlingMaterials();
    FindFace(&pObject->actor->t.t.translate.t, &direction, &normal, &distance, &material);
    EnablePlingMaterials();
    if (distance < 100.f && material != NULL) {
        mat_id = material->identifier;
        if (mat_id != NULL) {
            if (strlen(mat_id) != 0 && (mat_id[0] == '!' || mat_id[0] == '#')) {
                volume = gDefault_water_spec_vol_real;
            }
        }
    }
    pObject->auto_special_volume = volume;
    pObject->water_depth_factor = 1.f;
}

#ifndef C2_ASM_ControlCar4 /* sh4/car.S */
// FUNCTION: CARMA2_HW 0x004175e0
void C2_NAKED C2_HOOK_FAKE_THISCALL ControlCar4(tCar_spec* c, undefined4 pArg2, br_scalar dt) {
#ifndef CARPOCALYPSE2_MATCHING

    CARPOCALYPSE2_THISCALL_UNUSED(pArg2);

    if (c->keys.left) {
        if (c->turn_speed < 0.f) {
            c->turn_speed = 0.f;
        }
        if (c->collision_info->velocity_car_space.v[2] > 0.f) {
            c->turn_speed += .25f * dt;
        } else if ((c->curvature >= 0.f && c->collision_info->omega.v[1] >= -.001f) || c->turn_speed != 0.f) {
            c->turn_speed += 25.f * dt * (0.05f / (5.f + WORLD_SCALE * BrVector3Length(&c->collision_info->v))) * .25f;
        } else {
            c->turn_speed = 25.f * dt * (.05f / (5.f + WORLD_SCALE * BrVector3Length(&c->collision_info->v)));
            if (c->collision_info->omega.v[1] < -.01f) {
                c->turn_speed -= .25f * dt * c->collision_info->omega.v[1];
            }
        }
    }
    if (c->keys.right) {
        if (c->turn_speed > 0.f) {
            c->turn_speed = 0.f;
        }
        if (c->collision_info->velocity_car_space.v[2] > 0.f) {
            c->turn_speed -= .25f * dt;
        } else if ((c->curvature <= 0.f && c->collision_info->omega.v[1] <= .001f) || c->turn_speed != 0.f) {
            c->turn_speed -= 25.f * dt * (.05f / (5.f + WORLD_SCALE * BrVector3Length(&c->collision_info->v))) * .25f;
        } else {
            c->turn_speed = -25.f * dt * (.05f / (5.f + WORLD_SCALE * BrVector3Length(&c->collision_info->v)));
            if (c->collision_info->omega.v[1] < -.01f) {
                c->turn_speed -= .25f * dt * c->collision_info->omega.v[1];
            }
        }
    }
    if (!c->keys.left && !c->keys.right) {
        c->turn_speed = 0.f;
    } else if (fabsf(c->turn_speed) < fabsf(2.f * dt * c->curvature) && c->curvature * c->turn_speed < 0.f) {
        c->turn_speed = -(2.f * dt * c->curvature);
    }
    c->curvature += c->turn_speed;
    if (c->joystick.left > 0) {
        c->curvature = (float)c->joystick.left * (float)c->joystick.left / 4294967300.f * c->maxcurve;
    } else if (c->joystick.right >= 0) {
        c->curvature = -((float)c->joystick.right * (float)c->joystick.right / 4294967300.f) * c->maxcurve;
    }
    if (c->curvature > c->maxcurve) {
        c->curvature = c->maxcurve;
    }
    if (c->curvature < -c->maxcurve) {
        c->curvature = -c->maxcurve;
    }
#else
    __asm {
            push ecx
            push esi
            mov esi, dword ptr [ecx + 0x12d0]
            push edi
            mov edi, esi
            and edi, 0x10000
            je L0041777e
            fld dword ptr [ecx + 0x125c]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 1
            je L00417614
            mov dword ptr [ecx + 0x125c], 0
    L00417614:
            mov edx, dword ptr [ecx + 8]
            fld dword ptr [edx + 0x1b0]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x41
            jne L00417649
            fld dword ptr [esp + 0x10]
            fmul qword ptr [gMatchDouble_00589718]
            fld dword ptr [ecx + 0x125c]
            fxch st(1)
            fsubp st(1), st(0)
            fstp dword ptr [ecx + 0x125c]
            jmp L0041777e
    L00417649:
            fld dword ptr [ecx + 0x1254]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 1
            jne L00417670
            fld dword ptr [edx + 0x78]
            fcomp qword ptr [gMatchDouble_00589720]
            fnstsw ax
            test ah, 1
            je L0041770f
    L00417670:
            fld dword ptr [ecx + 0x125c]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x40
            je L0041770f
            fld dword ptr [edx + 0x68]
            fld dword ptr [edx + 0x6c]
            fld dword ptr [edx + 0x70]
            fxch st(2)
            fst dword ptr [esp + 8]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 8]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 8]
            fmul dword ptr [esp + 8]
            fxch st(3)
            faddp st(1), st(0)
            fld dword ptr [esp + 0x10]
            fmul dword ptr [gMatchFloat_005896f0]
            fxch st(3)
            faddp st(1), st(0)
            fsqrt
            fst dword ptr [esp + 8]
            fmul qword ptr [gDouble_00589728]
            fsubr qword ptr [gMatchDouble_00589730]
            fdivr qword ptr [gDouble_00589738]
            fxch st(2)
            fmulp st(2), st(0)
            fxch st(1)
            fstp st(1)
            fst dword ptr [ecx + 0x125c]
            fld dword ptr [edx + 0x78]
            fcomp qword ptr [gDouble_00589740]
            fnstsw ax
            test ah, 1
            je L0041777c
            fld dword ptr [esp + 0x10]
            fmul dword ptr [edx + 0x78]
            fmul qword ptr [gMatchDouble_00589748]
            fsubp st(1), st(0)
            fstp dword ptr [ecx + 0x125c]
            jmp L0041777e
    L0041770f:
            fld dword ptr [edx + 0x68]
            fld dword ptr [edx + 0x6c]
            fld dword ptr [edx + 0x70]
            fxch st(2)
            fst dword ptr [esp + 8]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 8]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 8]
            fmul dword ptr [esp + 8]
            fxch st(3)
            faddp st(1), st(0)
            fld dword ptr [esp + 0x10]
            fmul dword ptr [gMatchFloat_005896f0]
            fxch st(3)
            faddp st(1), st(0)
            fld dword ptr [ecx + 0x125c]
            fxch st(1)
            fsqrt
            fst dword ptr [esp + 8]
            fmul qword ptr [gDouble_00589728]
            fsubr qword ptr [gMatchDouble_00589730]
            fdivr qword ptr [gDouble_00589738]
            fxch st(3)
            fmulp st(3), st(0)
            fxch st(2)
            fmul qword ptr [gMatchDouble_00589718]
            fsubp st(2), st(0)
            fxch st(1)
            fstp dword ptr [ecx + 0x125c]
    L0041777c:
            fstp st(0)
    L0041777e:
            and esi, 0x20000
            je L00417917
            fld dword ptr [ecx + 0x125c]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x41
            jne L004177a7
            mov dword ptr [ecx + 0x125c], 0
    L004177a7:
            mov edx, dword ptr [ecx + 8]
            fld dword ptr [edx + 0x1b0]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x41
            jne L004177dc
            fld dword ptr [esp + 0x10]
            fmul qword ptr [gMatchDouble_00589748]
            fld dword ptr [ecx + 0x125c]
            fxch st(1)
            fsubp st(1), st(0)
            fstp dword ptr [ecx + 0x125c]
            jmp L00417917
    L004177dc:
            fld dword ptr [ecx + 0x1254]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x41
            je L00417803
            fld dword ptr [edx + 0x78]
            fcomp qword ptr [gMatchDouble_00589750]
            fnstsw ax
            test ah, 0x41
            jne L004178a8
    L00417803:
            fld dword ptr [ecx + 0x125c]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x40
            je L004178a8
            fld dword ptr [edx + 0x68]
            fld dword ptr [edx + 0x6c]
            fld dword ptr [edx + 0x70]
            fxch st(2)
            fst dword ptr [esp + 8]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 8]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 8]
            fmul dword ptr [esp + 8]
            fxch st(3)
            faddp st(1), st(0)
            fld dword ptr [esp + 0x10]
            fmul dword ptr [gMatchFloat_005896f0]
            fxch st(3)
            faddp st(1), st(0)
            fsqrt
            fst dword ptr [esp + 8]
            fmul qword ptr [gDouble_00589728]
            fsubr qword ptr [gMatchDouble_00589730]
            fdivr qword ptr [gDouble_00589738]
            fxch st(2)
            fmulp st(2), st(0)
            fxch st(1)
            fmul qword ptr [gMatchDouble_00589758]
            fstp st(1)
            fst dword ptr [ecx + 0x125c]
            fld dword ptr [edx + 0x78]
            fcomp qword ptr [gDouble_00589740]
            fnstsw ax
            test ah, 1
            je L00417915
            fld dword ptr [esp + 0x10]
            fmul dword ptr [edx + 0x78]
            fmul qword ptr [gMatchDouble_00589748]
            fsubp st(1), st(0)
            fstp dword ptr [ecx + 0x125c]
            jmp L00417917
    L004178a8:
            fld dword ptr [edx + 0x68]
            fld dword ptr [edx + 0x6c]
            fld dword ptr [edx + 0x70]
            fxch st(2)
            fst dword ptr [esp + 8]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 8]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 8]
            fmul dword ptr [esp + 8]
            fxch st(3)
            faddp st(1), st(0)
            fld dword ptr [esp + 0x10]
            fmul dword ptr [gMatchFloat_005896f0]
            fxch st(3)
            faddp st(1), st(0)
            fld dword ptr [ecx + 0x125c]
            fxch st(1)
            fsqrt
            fst dword ptr [esp + 8]
            fmul qword ptr [gDouble_00589728]
            fsubr qword ptr [gMatchDouble_00589730]
            fdivr qword ptr [gDouble_00589738]
            fxch st(3)
            fmulp st(3), st(0)
            fxch st(2)
            fmul qword ptr [gMatchDouble_00589748]
            fsubp st(2), st(0)
            fxch st(1)
            fstp dword ptr [ecx + 0x125c]
    L00417915:
            fstp st(0)
    L00417917:
            test edi, edi
            jne L00417927
            test esi, esi
            jne L00417927
            mov dword ptr [ecx + 0x125c], esi
            jmp L00417975
    L00417927:
            fld dword ptr [esp + 0x10]
            fadd st(0), st(0)
            fmul dword ptr [ecx + 0x1254]
            fld dword ptr [ecx + 0x125c]
            fabs
            fxch st(1)
            fst dword ptr [esp + 0x10]
            fabs
            fst dword ptr [esp + 8]
            fcompp
            fnstsw ax
            test ah, 0x41
            jne L00417975
            fld dword ptr [ecx + 0x125c]
            fmul dword ptr [ecx + 0x1254]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 1
            je L00417975
            fld dword ptr [esp + 0x10]
            fchs
            fstp dword ptr [ecx + 0x125c]
    L00417975:
            fld dword ptr [ecx + 0x1254]
            fadd dword ptr [ecx + 0x125c]
            mov eax, dword ptr [ecx + 0x12d4]
            test eax, eax
            mov dword ptr [esp + 0x10], eax
            fstp dword ptr [ecx + 0x1254]
            jle L004179a5
            fild dword ptr [esp + 0x10]
            fld st(0)
            fmul st(0), st(1)
            fmul dword ptr [gMatchFloat_00589764]
            jmp L004179c3
    L004179a5:
            mov eax, dword ptr [ecx + 0x12d8]
            test eax, eax
            mov dword ptr [esp + 0x10], eax
            jl L004179d1
            fild dword ptr [esp + 0x10]
            fld st(0)
            fmul st(0), st(1)
            fmul dword ptr [gMatchFloat_00589764]
            fchs
    L004179c3:
            fmul dword ptr [ecx + 0x1258]
            fstp dword ptr [ecx + 0x1254]
            fstp st(0)
    L004179d1:
            fld dword ptr [ecx + 0x1254]
            fcomp dword ptr [ecx + 0x1258]
            fnstsw ax
            test ah, 0x41
            jne L004179f0
            mov eax, dword ptr [ecx + 0x1258]
            mov dword ptr [ecx + 0x1254], eax
    L004179f0:
            fld dword ptr [ecx + 0x1254]
            fld dword ptr [ecx + 0x1258]
            fchs
            fxch st(1)
            fcomp st(1)
            fnstsw ax
            test ah, 1
            je L00417a15
            fstp dword ptr [ecx + 0x1254]
            pop edi
            pop esi
            pop ecx
            ret 4
    L00417a15:
            pop edi
            pop esi
            fstp st(0)
            pop ecx
            ret 4
            nop
            nop
            nop
    }
#endif
}
#endif

__inline void C2_HOOK_FASTCALL RememberSafePosition(tCar_spec* car, tU32 pTime_difference) {
    // GLOBAL: CARMA2_HW 0x006793ec
    static tU32 time_count = 0;
    int i;
    br_vector3 r;

    time_count += pTime_difference;
    if (time_count < 5000) {
        return;
    }
    time_count = 4000;
    if (car->disabled) {
        return;
    }
    if (car->car_crush_spec != NULL && car->car_crush_spec->field_0x4b8) {
        return;
    }

    CARPOCALYPSE2_BUG_ON(CARPOCALYPSE2_ASIZE(car->oldd) != 4);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tCar_spec, susp_height, 0x1218);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tCar_spec, oldd, 0x1264);

    for (i = 0; i < CARPOCALYPSE2_ASIZE(car->oldd); i++) {
        if (car->oldd[i] >= car->susp_height[i / 2]) {
            return;
        }
    }
    if ((car->collision_info->last_special_volume == NULL || car->collision_info->last_special_volume->gravity_multiplier == gZero)
        && gFriction_materials[car->material_index[0]].tyre_road_friction >= 0.1
        && gFriction_materials[car->material_index[1]].tyre_road_friction >= 0.1
        && gFriction_materials[car->material_index[2]].tyre_road_friction >= 0.1
        && gFriction_materials[car->material_index[3]].tyre_road_friction >= 0.1
        && !car->field_0x195c
        && car->car_master_actor->t.t.mat.m[1][1] >= 0.8f) {

        CARPOCALYPSE2_BUG_ON(CARPOCALYPSE2_ASIZE(car->last_safe_positions) != 20);
        /* Only check last 5 positions */
        for (i = 0; i < 4; i++) {
            BrVector3Sub(&r, &car->car_master_actor->t.t.translate.t, (br_vector3*)car->last_safe_positions[i].m[3]);

            if (BrVector3LengthSquared(&r) < 8.4015961f) {
                return;
            }
        }
        for (i = CARPOCALYPSE2_ASIZE(car->last_safe_positions) - 2; i > 0; i--) {
            BrMatrix34Copy(&car->last_safe_positions[i], &car->last_safe_positions[i - 1]);
        }
        BrMatrix34Copy(&car->last_safe_positions[0], &car->car_master_actor->t.t.mat);
        time_count = 0;
    }
}

// FUNCTION: CARMA2_HW 0x00414cb0
void C2_NAKED C2_HOOK_FASTCALL ControlOurCar(tU32 pTime_difference) {
#ifndef CARPOCALYPSE2_MATCHING
    // GLOBAL: CARMA2_HW 0x0058f6d8
    static int last_key_down = 1;
    tCar_spec* car;
    tU32 time;
    br_vector3 minus_k;
    br_vector3 tmp;
    br_vector3 delta_omega;

    car = &gProgram_state.current_car;

    if (car->keys.change_down) {
        if (!last_key_down) {
            last_key_down = 1;

            C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tCar_spec, number_of_wheels_on_ground, 0x12e8);
            C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tCar_spec, oldd, 0x1264);
            C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tCar_spec, susp_height, 0x1218);
            C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tCar_spec, frame_collision_flag, 0x64);
            C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPhysics_object, disable_move_rotate, 0xec);
            C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPhysics_object, omega, 0x74);

            if (car->number_of_wheels_on_ground <= 2
                    && BrVector3LengthSquared(&car->collision_info->v) < .04
                    && car->oldd[0] == car->susp_height[0]
                    && car->oldd[1] == car->susp_height[1]
                    && (car->frame_collision_flag || car->collision_info->disable_move_rotate)) {

                tmp.v[0] = -car->collision_info->transform_matrix.m[1][2];
                tmp.v[1] = 0.f;
                tmp.v[2] = car->collision_info->transform_matrix.m[1][0];
                BrVector3Normalise(&tmp, &tmp);
                BrMatrix34TApplyV(&delta_omega, &tmp, &car->collision_info->transform_matrix);
                BrVector3Accumulate(&car->collision_info->omega, &delta_omega);
                car->collision_info->disable_move_rotate = 0;
            }
        }
    } else {
        last_key_down = 0;
    }
    if (gNet_mode != eNet_mode_none) {
        int i;

        for (i = 0; i < gNumber_of_net_players; i++) {

            if (i != gThis_net_player_index) {
                ControlCar[gControl__car](gNet_players[i].car CARPOCALYPSE2_THISCALL_EDX, 0.001f * pTime_difference);
            }
        }
    }
    if (gCar_flying) {
        FlyCar(gCar_to_view CARPOCALYPSE2_THISCALL_EDX, pTime_difference / 1000.f);
        return;
    }

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tCar_spec, end_steering_damage_effect, 0x154c);

    time = GetTotalTime();
    if (car->damage_units[eDamage_steering].damage_level > 40) {
        if (car->end_steering_damage_effect != 0) {
            if (car->end_steering_damage_effect > time || car->damage_units[eDamage_steering].damage_level == 99) {
                car->keys.left = car->false_key_left;
                car->keys.right = car->false_key_right;
            } else {
                car->end_steering_damage_effect = 0;
            }
        } else {
            float ts;

            ts = pTime_difference * (car->damage_units[eDamage_steering].damage_level - 40) * 0.0045;
            if (PercentageChance((int)ts) && fabsf(car->collision_info->velocity_car_space.v[2]) > 1. / (10000. * WORLD_SCALE)) {
                if (car->keys.left || car->keys.right) {
                    car->false_key_left = !car->keys.left;
                    car->false_key_right = !car->keys.right;
                } else {
                    if (PercentageChance(50)) {
                        car->false_key_left = 1;
                    } else {
                        car->false_key_right = 1;
                    }
                }
                ts = (float)(25 * (car->damage_units[eDamage_steering].damage_level - 40));
                car->end_steering_damage_effect = (tU32)(time + FRandomBetween(0.0f, ts));
            }
        }
    }
    if (car->damage_units[eDamage_transmission].damage_level > 40) {
        if (car->end_trans_damage_effect != 0) {
            if (car->end_trans_damage_effect > time || car->damage_units[eDamage_transmission].damage_level == 99) {
                car->gear = 0;
                car->just_changed_gear = 1;
            } else {
                car->end_trans_damage_effect = 0;
            }
        } else {
            float ts;

            ts = pTime_difference * (car->damage_units[eDamage_transmission].damage_level - 40) * 0.006;
            if (PercentageChance((int)ts)) {
                ts = (float)(50 * (car->damage_units[eDamage_transmission].damage_level - 40));
                car->end_trans_damage_effect = (tU32)(time + FRandomBetween(0.f, ts));
            }
        }
    }
    ControlCar[gControl__car](car CARPOCALYPSE2_THISCALL_EDX, pTime_difference / 1000.0f);
    RememberSafePosition(car, pTime_difference);
    if (gCamera_reset) {
        BrVector3SetFloat(&minus_k, 0.0f, 0.0f, -1.0f);
        gCamera_sign = 0;
        BrMatrix34ApplyV(&car->direction, &minus_k, &car->car_master_actor->t.t.mat);
    }
#else
    __asm {
            mov eax, dword ptr [gProgram_state+0x137c]
            sub esp, 0x30
            test eax, 0x4000000
            push ebx
            push ebp
            push esi
            push edi
            mov ebp, ecx
            je L00414e5d
            _emit 0xa1
        _emit 0xd8
        _emit 0xf6
        _emit 0x58
        _emit 0x00
            xor ebx, ebx
            cmp eax, ebx
            jne L00414e65
            mov eax, dword ptr [gProgram_state+0x1394]
            _emit 0xc7
        _emit 0x05
        _emit 0xd8
        _emit 0xf6
        _emit 0x58
        _emit 0x00
        _emit 0x01
        _emit 0x00
        _emit 0x00
        _emit 0x00
            cmp eax, 2
            jg L00414e65
            mov ecx, dword ptr [gProgram_state+0xb4]
            fld dword ptr [ecx + 0x68]
            fld dword ptr [ecx + 0x6c]
            fld dword ptr [ecx + 0x70]
            fxch st(2)
            fst dword ptr [esp + 0x10]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            fcomp qword ptr [gMatchDouble_005895e0]
            fnstsw ax
            test ah, 1
            fstp st(0)
            je L00414e65
            fld dword ptr [gProgram_state+0x1310]
            fcomp dword ptr [gProgram_state+0x12c4]
            fnstsw ax
            test ah, 0x40
            je L00414e65
            fld dword ptr [gProgram_state+0x1314]
            fcomp dword ptr [gProgram_state+0x12c4]
            fnstsw ax
            test ah, 0x40
            je L00414e65
            cmp dword ptr [gProgram_state+0x110], ebx
            jne L00414d7a
            cmp byte ptr [ecx + 0xec], bl
            je L00414e65
    L00414d7a:
            fld dword ptr [ecx + 0xa0]
            fchs
            fst dword ptr [esp + 0x1c]
            mov dword ptr [esp + 0x20], 0
            fld dword ptr [ecx + 0x98]
            fld dword ptr [esp + 0x20]
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fxch st(2)
            fmul dword ptr [esp + 0x20]
            fld st(1)
            fmul st(0), st(2)
            fxch st(1)
            faddp st(3), st(0)
            faddp st(2), st(0)
            fxch st(1)
            fsqrt
            fcom dword ptr [gFloat_005895e8]
            fnstsw ax
            test ah, 0x41
            jne L00414ded
            fdivr qword ptr [gZero]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fmul dword ptr [esp + 0x20]
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp dword ptr [esp + 0x1c]
            fxch st(1)
            fstp dword ptr [esp + 0x20]
            fstp dword ptr [esp + 0x24]
            fstp st(0)
            jmp L00414e09
    L00414ded:
            fstp st(0)
            fstp st(0)
            mov dword ptr [esp + 0x1c], 0x3f800000
            mov dword ptr [esp + 0x20], 0
            mov dword ptr [esp + 0x24], 0
    L00414e09:
            add ecx, 0x8c
            lea eax, [esp + 0x1c]
            push ecx
            lea ecx, [esp + 0x2c]
            push eax
            push ecx
            call BrMatrix34TApplyV
            mov eax, dword ptr [gProgram_state+0xb4]
            add esp, 0xc
            fld dword ptr [esp + 0x28]
            fadd dword ptr [eax + 0x74]
            fstp dword ptr [eax + 0x74]
            mov eax, dword ptr [gProgram_state+0xb4]
            fld dword ptr [esp + 0x2c]
            fadd dword ptr [eax + 0x78]
            fstp dword ptr [eax + 0x78]
            mov eax, dword ptr [gProgram_state+0xb4]
            fld dword ptr [esp + 0x30]
            fadd dword ptr [eax + 0x7c]
            fstp dword ptr [eax + 0x7c]
            mov edx, dword ptr [gProgram_state+0xb4]
            mov byte ptr [edx + 0xec], bl
            jmp L00414e65
    L00414e5d:
            xor ebx, ebx
            _emit 0x89
        _emit 0x1d
        _emit 0xd8
        _emit 0xf6
        _emit 0x58
        _emit 0x00
    L00414e65:
            cmp dword ptr [gNet_mode], ebx
            je L00414eb9
            mov eax, dword ptr [gNumber_of_net_players]
            xor edi, edi
            cmp eax, ebx
            jle L00414eb9
            mov esi, offset gNet_players+0xc8
    L00414e7d:
            cmp edi, dword ptr [gThis_net_player_index]
            je L00414ea9
            mov dword ptr [esp + 0x10], ebp
            mov dword ptr [esp + 0x14], ebx
            fild qword ptr [esp + 0x10]
            mov eax, dword ptr [gControl__car]
            push ecx
            mov ecx, dword ptr [esi]
            fmul dword ptr [gMatchFloat_005895fc]
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            call dword ptr [eax*4 + ControlCar]
    L00414ea9:
            mov eax, dword ptr [gNumber_of_net_players]
            inc edi
            add esi, 0xd4
            cmp edi, eax
            jl L00414e7d
    L00414eb9:
            cmp dword ptr [gCar_flying], ebx
            je L00414eea
            mov dword ptr [esp + 0x10], ebp
            mov dword ptr [esp + 0x14], ebx
            fild qword ptr [esp + 0x10]
            push ecx
            mov ecx, dword ptr [gCar_to_view]
            fmul dword ptr [gMatchFloat_005895fc]
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            call FlyCar
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x30
            ret
    L00414eea:
            call GetTotalTime
            mov esi, eax
            mov eax, dword ptr [gProgram_state+0x610]
            cmp eax, 0x28
            jle L00415022
            mov ecx, dword ptr [gProgram_state+0x15f8]
            cmp ecx, ebx
            je L00414f54
            cmp ecx, esi
            ja L00414f1d
            cmp eax, 0x63
            je L00414f1d
            mov dword ptr [gProgram_state+0x15f8], ebx
            jmp L00415022
    L00414f1d:
            mov eax, dword ptr [gProgram_state+0x1600]
            mov ecx, dword ptr [gProgram_state+0x137c]
            mov edx, dword ptr [gProgram_state+0x1604]
            and eax, 1
            shl eax, 0x10
            and ecx, 0xfffeffff
            and edx, 1
            or eax, ecx
            shl edx, 0x11
            and eax, 0xfffdffff
            or edx, eax
            mov dword ptr [gProgram_state+0x137c], edx
            jmp L00415022
    L00414f54:
            add eax, -0x28
            mov dword ptr [esp + 0x14], ebx
            imul eax, ebp
            mov dword ptr [esp + 0x10], eax
            fild qword ptr [esp + 0x10]
            fmul qword ptr [gMatchDouble_00589600]
            call _ftol
            mov ecx, eax
            call PercentageChance
            test eax, eax
            je L00415022
            mov eax, dword ptr [gProgram_state+0xb4]
            fld dword ptr [eax + 0x1b0]
            fabs
            fcomp qword ptr [gMatchDouble_00589608]
            fnstsw ax
            test ah, 0x41
            jne L00415022
            mov eax, dword ptr [gProgram_state+0x137c]
            test eax, 0x30000
            jne L00414fd0
            mov ecx, 0x32
            call PercentageChance
            test eax, eax
            je L00414fc4
            mov dword ptr [gProgram_state+0x1600], 1
            jmp L00414feb
    L00414fc4:
            mov dword ptr [gProgram_state+0x1604], 1
            jmp L00414feb
    L00414fd0:
            not eax
            mov ecx, eax
            shr ecx, 0x10
            shr eax, 0x11
            and ecx, 1
            and eax, 1
            mov dword ptr [gProgram_state+0x1600], ecx
            mov dword ptr [gProgram_state+0x1604], eax
    L00414feb:
            mov edx, dword ptr [gProgram_state+0x610]
            push ecx
            lea eax, [edx - 0x28]
            lea eax, [eax + eax*4]
            lea eax, [eax + eax*4]
            mov dword ptr [esp + 0x14], eax
            fild dword ptr [esp + 0x14]
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push ebx
            call FRandomBetween
            mov dword ptr [esp + 0x10], esi
            mov dword ptr [esp + 0x14], ebx
            fiadd dword ptr [esp + 0x10]
            call _ftol
            mov dword ptr [gProgram_state+0x15f8], eax
    L00415022:
            mov eax, dword ptr [gProgram_state+0x5b8]
            cmp eax, 0x28
            jle L004150be
            mov ecx, dword ptr [gProgram_state+0x15fc]
            cmp ecx, ebx
            je L0041505d
            cmp ecx, esi
            ja L0041504b
            cmp eax, 0x63
            je L0041504b
            mov dword ptr [gProgram_state+0x15fc], ebx
            jmp L004150be
    L0041504b:
            mov dword ptr [gProgram_state+0x1408], ebx
            mov dword ptr [gProgram_state+0x140c], 1
            jmp L004150be
    L0041505d:
            add eax, -0x28
            mov dword ptr [esp + 0x14], ebx
            imul eax, ebp
            mov dword ptr [esp + 0x10], eax
            fild qword ptr [esp + 0x10]
            fmul qword ptr [gMatchDouble_00589610]
            call _ftol
            mov ecx, eax
            call PercentageChance
            test eax, eax
            je L004150be
            mov ecx, dword ptr [gProgram_state+0x5b8]
            push ecx
            lea eax, [ecx - 0x28]
            lea eax, [eax + eax*4]
            lea edx, [eax + eax*4]
            shl edx, 1
            mov dword ptr [esp + 0x14], edx
            fild dword ptr [esp + 0x14]
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push ebx
            call FRandomBetween
            mov dword ptr [esp + 0x10], esi
            mov dword ptr [esp + 0x14], ebx
            fiadd dword ptr [esp + 0x10]
            call _ftol
            mov dword ptr [gProgram_state+0x15fc], eax
    L004150be:
            mov dword ptr [esp + 0x10], ebp
            mov dword ptr [esp + 0x14], ebx
            fild qword ptr [esp + 0x10]
            mov eax, dword ptr [gControl__car]
            push ecx
            mov ecx, offset gProgram_state+0xac
            fmul dword ptr [gMatchFloat_005895fc]
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            call dword ptr [eax*4 + ControlCar]
            _emit 0xa1
        _emit 0xec
        _emit 0x93
        _emit 0x67
        _emit 0x00
            add eax, ebp
            cmp eax, 0x1388
            _emit 0xa3
        _emit 0xec
        _emit 0x93
        _emit 0x67
        _emit 0x00
            jb L004152ae
            mov eax, dword ptr [gProgram_state+0xb0]
            _emit 0xc7
        _emit 0x05
        _emit 0xec
        _emit 0x93
        _emit 0x67
        _emit 0x00
        _emit 0xa0
        _emit 0x0f
        _emit 0x00
        _emit 0x00
            cmp eax, ebx
            jne L004152ae
            mov eax, dword ptr [gProgram_state+0x1980]
            cmp eax, ebx
            je L00415128
            cmp byte ptr [eax + 0x4b8], bl
            jne L004152ae
    L00415128:
            xor edx, edx
            mov ecx, offset gProgram_state+0x1310
    L0041512f:
            _emit 0xd9
        _emit 0x01
            mov eax, edx
            sar eax, 1
            fcomp dword ptr [eax*4 + gProgram_state+0x12c4]
            fnstsw ax
            test ah, 1
            je L004152ae
            add ecx, 4
            inc edx
            cmp ecx, offset gProgram_state+0x1320
            jl L0041512f
            mov ecx, dword ptr [gProgram_state+0xb4]
            mov eax, dword ptr [ecx + 0x258]
            cmp eax, ebx
            je L0041517a
            fld dword ptr [eax + 0x88]
            fcomp qword ptr [gZero]
            fnstsw ax
            test ah, 0x40
            je L004152ae
    L0041517a:
            mov eax, dword ptr [gProgram_state+0x1320]
            lea edx, [eax + eax*4]
            fld dword ptr [edx*8 + gCurrent_race+0xf0c]
            fcomp qword ptr [gDouble_00589618]
            fnstsw ax
            test ah, 1
            jne L004152ae
            mov eax, dword ptr [gProgram_state+0x1324]
            lea eax, [eax + eax*4]
            fld dword ptr [eax*8 + gCurrent_race+0xf0c]
            fcomp qword ptr [gDouble_00589618]
            fnstsw ax
            test ah, 1
            jne L004152ae
            mov eax, dword ptr [gProgram_state+0x1328]
            lea ecx, [eax + eax*4]
            fld dword ptr [ecx*8 + gCurrent_race+0xf0c]
            fcomp qword ptr [gDouble_00589618]
            fnstsw ax
            test ah, 1
            jne L004152ae
            mov eax, dword ptr [gProgram_state+0x132c]
            lea edx, [eax + eax*4]
            fld dword ptr [edx*8 + gCurrent_race+0xf0c]
            fcomp qword ptr [gDouble_00589618]
            fnstsw ax
            test ah, 1
            jne L004152ae
            cmp dword ptr [gProgram_state+0x1a08], ebx
            jne L004152ae
            mov edx, dword ptr [gProgram_state+0xbc]
            fld dword ptr [edx + 0x3c]
            fcomp dword ptr [gMatchFloat_00589620]
            fnstsw ax
            test ah, 1
            jne L004152ae
            mov ecx, offset gProgram_state+0xf0c
    L00415225:
            fld dword ptr [edx + 0x54]
            fld dword ptr [edx + 0x50]
            fsub dword ptr [ecx - 4]
            fxch st(1)
            _emit 0xd8
        _emit 0x21
            fld dword ptr [edx + 0x58]
            fsub dword ptr [ecx + 4]
            fxch st(2)
            fst dword ptr [esp + 0x10]
            fxch st(1)
            fst dword ptr [esp + 0x14]
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fcomp dword ptr [gMatchFloat_00589624]
            fnstsw ax
            test ah, 1
            fstp st(0)
            jne L004152ae
            add ecx, 0x30
            cmp ecx, offset gProgram_state+0xfcc
            jl L00415225
            mov esi, offset gProgram_state+0x1244
    L00415279:
            lea eax, [esi - 0x30]
            push eax
            push esi
            call BrMatrix34Copy
            sub esi, 0x30
            add esp, 8
            cmp esi, offset gProgram_state+0xee4
            jg L00415279
            mov ecx, dword ptr [gProgram_state+0xbc]
            add ecx, 0x2c
            push ecx
            push offset gProgram_state+0xee4
            call BrMatrix34Copy
            add esp, 8
            _emit 0x89
        _emit 0x1d
        _emit 0xec
        _emit 0x93
        _emit 0x67
        _emit 0x00
    L004152ae:
            cmp dword ptr [gCamera_reset], ebx
            je L004152eb
            push 0xbf800000
            push ebx
            lea edx, [esp + 0x3c]
            push ebx
            push edx
            call BrVector3SetFloat
            mov eax, dword ptr [gProgram_state+0xbc]
            add esp, 0x10
            add eax, 0x2c
            lea ecx, [esp + 0x34]
            push eax
            push ecx
            push offset gProgram_state+0x11c
            mov dword ptr [gCamera_sign], ebx
            call BrMatrix34ApplyV
            add esp, 0xc
    L004152eb:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x30
            ret
            nop
            nop
            nop
            nop
            nop
            nop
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

// FUNCTION: CARMA2_HW 0x00414510
void C2_NAKED C2_HOOK_FASTCALL SetInitialPosition(tRace_info* pThe_race, int pCar_index, tU32 pGrid_index) {
#ifndef CARPOCALYPSE2_MATCHING
    int place_on_grid;
    int i;
    int start_i;
    int j;
    br_actor* car_actor;
    br_angle initial_yaw;
    br_scalar nearest_y_above;
    br_scalar nearest_y_below;
    int below_face_index;
    int above_face_index;
    br_model* below_model;
    br_model* above_model;
    tCar_spec* car;
    br_vector3 grid_offset;
    br_vector3 dist;
    br_vector3 real_pos;
    br_matrix34 initial_yaw_matrix;
    tCompressed_matrix3 compressed;
    int inactive;

    car = pThe_race->opponent_list[pCar_index].car_spec;
    car_actor = car->car_master_actor;
    BrMatrix34Identity(&car_actor->t.t.mat);
    place_on_grid = 1;
    if (gNet_mode != eNet_mode_none && !gCurrent_net_game->options.grid_start && pThe_race->count_network_start_points != 0) {
        start_i = i = IRandomBetween(0, pThe_race->count_network_start_points - 1);
        do {
            PossibleService();
            for (j = 0; j < gNumber_of_net_players; j++) {
                if (j != pCar_index) {
                    BrVector3Copy(&real_pos, &pThe_race->opponent_list[j].car_spec->car_master_actor->t.t.translate.t);
                    if (real_pos.v[0] > gFloat_005895b0) {
                        BrVector3Sub(&real_pos, &real_pos, &gInitial_position);
                    }
                    BrVector3Sub(&dist, &real_pos, &pThe_race->net_starts[i].pos);
                    if (BrVector3LengthSquared(&dist) < 16.0f) {
                        break;
                    }
                }
            }
            if (j == gNumber_of_net_players) {
                BrVector3Copy(&car_actor->t.t.translate.t, &pThe_race->net_starts[i].pos);
                initial_yaw = BrDegreeToAngle(pThe_race->net_starts[i].yaw);
                place_on_grid = 0;
                break;
            }
            i++;
            if (i == pThe_race->count_network_start_points) {
                i = 0;
            }
        } while (i != start_i);
    }
    if (gNet_mode == eNet_mode_none && (int)pGrid_index < 0) {
        BrVector3Copy(&car_actor->t.t.translate.t, &pThe_race->net_starts[-((int)pGrid_index + 1)].pos);
        initial_yaw = BrDegreeToAngle(pThe_race->net_starts[-((int)pGrid_index + 1)].yaw);
        place_on_grid = 0;
    }
    if (place_on_grid) {
        initial_yaw = BrDegreeToAngle(pThe_race->initial_yaw);
        BrMatrix34RotateY(&initial_yaw_matrix, initial_yaw);
        grid_offset.v[0] = -(br_scalar)((int)pGrid_index % 2);
        grid_offset.v[1] = 0.0f;
        grid_offset.v[2] = (br_scalar)((int)pGrid_index % 2) * 0.4f - (br_scalar)((int)pGrid_index / 2) * -2.0f;
        BrMatrix34ApplyV(&car_actor->t.t.translate.t, &grid_offset, &initial_yaw_matrix);
        BrVector3Accumulate(&car_actor->t.t.translate.t, &pThe_race->initial_position);
    }
    if (gTrack_actor != NULL) {
        FindBestY(&car_actor->t.t.translate.t, gTrack_actor, 10.0f, &nearest_y_above, &nearest_y_below, &above_model, &below_model, &above_face_index, &below_face_index);
        if (nearest_y_above != 30000.0f) {
            car_actor->t.t.translate.t.v[1] = nearest_y_above;
        } else if (nearest_y_below != -30000.0f) {
            car_actor->t.t.translate.t.v[1] = nearest_y_below;
        } else {
            car_actor->t.t.translate.t.v[1] = 0.0f;
        }
    }
    BrMatrix34PreRotateY(&car_actor->t.t.mat, initial_yaw);
    if (gNet_mode != eNet_mode_none) {
        CompressMatrix34(&compressed, &inactive, &car_actor->t.t.mat);
        ExpandMatrix34(&car_actor->t.t.mat, &compressed, inactive);
        BrMatrix34Copy(&gNet_players[pThe_race->opponent_list[pCar_index].net_player_index].initial_position, &car->car_master_actor->t.t.mat);
    }
    if (gNet_mode != eNet_mode_none && car->disabled && car_actor->t.t.translate.t.v[0] < gFloat_005895b0) {
        DisableCar(car);
    }
#else
    __asm {
            sub esp, 0x8c
            push ebx
            mov dword ptr [esp + 0x10], edx
            push ebp
            add edx, 0xcf
            push esi
            mov esi, ecx
            shl edx, 4
            push edi
            mov eax, dword ptr [edx + esi]
            mov dword ptr [esp + 0x20], eax
            mov ebp, dword ptr [eax + 0x10]
            mov dword ptr [esp + 0x24], ebp
            lea eax, [ebp + 0x2c]
            push eax
            call BrMatrix34Identity
            mov eax, dword ptr [gNet_mode]
            add esp, 4
            test eax, eax
            mov dword ptr [esp + 0x14], 1
            je L004146ac
            mov eax, dword ptr [gCurrent_net_game]
            mov ecx, dword ptr [eax + 0x5c]
            test ecx, ecx
            jne L004146ac
            mov eax, dword ptr [esi + 0x94]
            test eax, eax
            je L004146ac
            lea edx, [eax - 1]
            xor ecx, ecx
            call IRandomBetween
            mov edi, eax
            mov dword ptr [esp + 0x10], edi
    L00414586:
            call PossibleService
            mov ebx, dword ptr [gNumber_of_net_players]
            xor ecx, ecx
            test ebx, ebx
            jle L0041464c
            lea edx, [esi + 0xcf0]
    L004145a1:
            cmp ecx, dword ptr [esp + 0x1c]
            je L00414640
            mov eax, dword ptr [edx]
            mov eax, dword ptr [eax + 0x10]
            fld dword ptr [eax + 0x50]
            fld dword ptr [eax + 0x54]
            fld st(1)
            fcomp dword ptr [gFloat_005895b0]
            fld dword ptr [eax + 0x58]
            fnstsw ax
            test ah, 0x41
            jne L004145e6
            fxch st(2)
            fsub dword ptr [gInitial_position]
            fxch st(1)
            fsub dword ptr [gInitial_position+0x4]
            fxch st(2)
            fsub dword ptr [gInitial_position+0x8]
            fxch st(1)
            fxch st(2)
            fxch st(1)
    L004145e6:
            mov eax, edi
            lea ebp, [edi + 0xa]
            shl eax, 4
            add eax, esi
            fxch st(2)
            fsub dword ptr [eax + 0x9c]
            fxch st(1)
            shl ebp, 4
            fsub dword ptr [ebp + esi]
            fxch st(2)
            fsub dword ptr [eax + 0xa4]
            fxch st(1)
            fst dword ptr [esp + 0x30]
            fxch st(2)
            fst dword ptr [esp + 0x34]
            fxch st(2)
            fmul dword ptr [esp + 0x30]
            fxch st(2)
            fmul dword ptr [esp + 0x34]
            fld st(1)
            fmul st(0), st(2)
            fxch st(1)
            faddp st(3), st(0)
            mov ebp, dword ptr [esp + 0x24]
            faddp st(2), st(0)
            fxch st(1)
            fcomp dword ptr [gMatchFloat_005895b4]
            fnstsw ax
            test ah, 1
            fstp st(0)
            jne L0041464c
    L00414640:
            inc ecx
            add edx, 0x10
            cmp ecx, ebx
            jl L004145a1
    L0041464c:
            cmp ecx, ebx
            je L00414668
            mov eax, dword ptr [esi + 0x94]
            inc edi
            cmp edi, eax
            jne L0041465d
            xor edi, edi
    L0041465d:
            cmp edi, dword ptr [esp + 0x10]
            je L004146ac
            jmp L00414586
    L00414668:
            mov ecx, edi
            add edi, 0xa
            shl ecx, 4
            shl edi, 4
            mov edx, dword ptr [ecx + esi + 0x9c]
            lea eax, [ecx + esi]
            mov dword ptr [ebp + 0x50], edx
            mov ecx, dword ptr [edi + esi]
            mov dword ptr [ebp + 0x54], ecx
            mov edx, dword ptr [eax + 0xa4]
            mov dword ptr [ebp + 0x58], edx
            fld dword ptr [eax + 0xa8]
            fmul qword ptr [gMatchDouble_005895b8]
            call _ftol
            mov ebx, eax
            mov dword ptr [esp + 0x14], 0
            jmp L004146b0
    L004146ac:
            mov ebx, dword ptr [esp + 0x10]
    L004146b0:
            mov eax, dword ptr [gNet_mode]
            mov edi, dword ptr [esp + 0xa0]
            test eax, eax
            jne L0041470a
            test edi, edi
            jge L0041470a
            mov ecx, edi
            mov eax, esi
            shl ecx, 4
            sub eax, ecx
            mov ecx, 9
            sub ecx, edi
            mov edx, dword ptr [eax + 0x8c]
            shl ecx, 4
            mov dword ptr [ebp + 0x50], edx
            mov edx, dword ptr [ecx + esi]
            mov dword ptr [ebp + 0x54], edx
            mov ecx, dword ptr [eax + 0x94]
            mov dword ptr [ebp + 0x58], ecx
            fld dword ptr [eax + 0x98]
            fmul qword ptr [gMatchDouble_005895b8]
            call _ftol
            mov ebx, eax
            mov dword ptr [esp + 0x14], 0
    L0041470a:
            mov eax, dword ptr [esp + 0x14]
            test eax, eax
            je L004147b6
            fld dword ptr [esi + 0xed0]
            fmul qword ptr [gMatchDouble_005895b8]
            call _ftol
            mov ebx, eax
            lea edx, [esp + 0x6c]
            push ebx
            push edx
            call BrMatrix34RotateY
            mov eax, edi
            add esp, 8
            cdq
            xor eax, edx
            lea ecx, [esp + 0x3c]
            sub eax, edx
            mov dword ptr [esp + 0x40], 0
            and eax, 1
            xor eax, edx
            sub eax, edx
            mov dword ptr [esp + 0x10], eax
            mov eax, edi
            fild dword ptr [esp + 0x10]
            cdq
            fld st(0)
            fchs
            fstp dword ptr [esp + 0x3c]
            sub eax, edx
            lea edi, [ebp + 0x50]
            fmul dword ptr [gFloat_005895c4]
            sar eax, 1
            mov dword ptr [esp + 0x10], eax
            lea eax, [esp + 0x6c]
            fild dword ptr [esp + 0x10]
            push eax
            push ecx
            push edi
            fmul dword ptr [gMatchFloat_005895c8]
            fsubp st(1), st(0)
            fstp dword ptr [esp + 0x50]
            call BrMatrix34ApplyV
            fld dword ptr [esi + 0xec4]
            _emit 0xd8
        _emit 0x07
            add esp, 0xc
            _emit 0xd9
        _emit 0x1f
            fld dword ptr [esi + 0xec8]
            fadd dword ptr [ebp + 0x54]
            fstp dword ptr [ebp + 0x54]
            fld dword ptr [esi + 0xecc]
            fadd dword ptr [ebp + 0x58]
            fstp dword ptr [ebp + 0x58]
    L004147b6:
            mov edx, dword ptr [gTrack_actor]
            test edx, edx
            je L00414826
            lea eax, [esp + 0x50]
            lea ecx, [esp + 0x54]
            push eax
            push ecx
            lea eax, [esp + 0x54]
            lea ecx, [esp + 0x50]
            push eax
            push ecx
            lea eax, [esp + 0x28]
            lea ecx, [esp + 0x38]
            push eax
            push ecx
            push 0x41200000
            lea ecx, [ebp + 0x50]
            call FindBestY
            fld dword ptr [esp + 0x28]
            fcomp dword ptr [gMatchFloat_005895cc]
            fnstsw ax
            test ah, 0x40
            jne L00414805
            mov edx, dword ptr [esp + 0x28]
            mov dword ptr [ebp + 0x54], edx
            jmp L00414826
    L00414805:
            fld dword ptr [esp + 0x18]
            fcomp dword ptr [gFloat_005895d0]
            fnstsw ax
            test ah, 0x40
            jne L0041481f
            mov eax, dword ptr [esp + 0x18]
            mov dword ptr [ebp + 0x54], eax
            jmp L00414826
    L0041481f:
            mov dword ptr [ebp + 0x54], 0
    L00414826:
            lea edi, [ebp + 0x2c]
            push ebx
            push edi
            call BrMatrix34PreRotateY
            mov eax, dword ptr [gNet_mode]
            add esp, 8
            test eax, eax
            je L0041488f
            push edi
            lea edx, [esp + 0x30]
            lea ecx, [esp + 0x5c]
            call CompressMatrix34
            lea edx, [esp + 0x58]
            mov ecx, dword ptr [esp + 0x2c]
            push ecx
            mov ecx, edi
            call ExpandMatrix34
            mov eax, dword ptr [esp + 0x1c]
            mov edi, dword ptr [esp + 0x20]
            shl eax, 4
            mov edx, dword ptr [edi + 0x10]
            mov esi, dword ptr [eax + esi + 0xce8]
            add edx, 0x2c
            push edx
            lea eax, [esi + esi*2]
            lea eax, [eax + eax*8]
            shl eax, 1
            sub eax, esi
            lea ecx, [eax*4 + gNet_players+0x98]
            push ecx
            call BrMatrix34Copy
            add esp, 8
            jmp L00414893
    L0041488f:
            mov edi, dword ptr [esp + 0x20]
    L00414893:
            mov eax, dword ptr [gNet_mode]
            test eax, eax
            je L004148ba
            mov eax, dword ptr [edi + 4]
            test eax, eax
            je L004148ba
            fld dword ptr [ebp + 0x50]
            fcomp dword ptr [gFloat_005895b0]
            fnstsw ax
            test ah, 1
            je L004148ba
            mov ecx, edi
            call DisableCar
    L004148ba:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x8c
            ret 4
            nop
            nop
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

// FUNCTION: CARMA2_HW 0x00413f70
void C2_HOOK_FASTCALL InitialiseCar2(tCar_spec* pCar, int pClear_disabled_flag) {
    int index;
    int j;
    br_matrix34 safe_position;
    tNet_game_player_info* net_player;

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPhysics_object, field_0x261, 0x261);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPhysics_object, message_time, 0x268);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPhysics_object, field_0x49c, 0x49c);

    PossibleService();
    if (pCar->disabled && pClear_disabled_flag) {
        if (gNet_mode == eNet_mode_none) {
            EnableCar(pCar);
        } else {
            net_player = NetPlayerFromCar(pCar);
            if (net_player->player_status == ePlayer_status_ready || net_player->player_status == ePlayer_status_racing) {
                EnableCar(pCar);
            }
        }
    }
    InitCarSkidStuff(pCar);
    pCar->car_model_actor->render_style = BR_RSTYLE_DEFAULT;
    SwitchCarModels(pCar, 0);
    pCar->collision_info->last_special_volume = NULL;
    pCar->collision_info->auto_special_volume = NULL;
    pCar->field_0xc8 = NULL;
    if (pCar != NULL && pCar->driver == eDriver_local_human) {
        ResetRecoveryVouchers();
    }
    BrVector3SetFloat(&pCar->collision_info->v, 0.f, 0.f, 0.f);
    BrVector3SetFloat(&pCar->collision_info->omega, 0.f, 0.f, 0.f);
    pCar->curvature = 0.f;
    pCar->field_0x1260 = 0.f;
    BrMatrix34Copy(&safe_position, &pCar->car_master_actor->t.t.mat);
    if (safe_position.m[3][0] > gFloat_005895b0) {
        BrVector3Sub((br_vector3*)safe_position.m[3], (br_vector3*)safe_position.m[3], &gInitial_position);
    }
    BrMatrix34Copy(&pCar->old_frame_mat, &safe_position);
    BrMatrix34Copy(&pCar->collision_info->transform_matrix, &safe_position);
    BrMatrix34ApplyP(&pCar->pos, &pCar->collision_info->cmpos, &pCar->collision_info->transform_matrix);
    for (j = 0; j < CARPOCALYPSE2_ASIZE(pCar->oldd); j++) {
        pCar->oldd[j] = pCar->ride_height;
    }
    pCar->gear = 0;
    pCar->revs = 0.f;
    pCar->traction_control = 1;
    BrVector3Negate(&pCar->direction, (br_vector3*)pCar->car_master_actor->t.t.mat.m[2]);
    for (j = 0; j < CARPOCALYPSE2_ASIZE(pCar->last_safe_positions); j++) {
        BrMatrix34Copy(&pCar->last_safe_positions[j], &safe_position);
    }
    pCar->collision_info->field_0x261 = 0;
    pCar->collision_info->message_time = 0;
    pCar->dt = -1.f;
    pCar->collision_info->field_0x49c = 1;
    pCar->time_to_recover = 0;
    pCar->repair_time  = 0;
    pCar->collision_info->water_d  = 10000.f;

    switch (pCar->driver) {
    case eDriver_oppo:
        index = 0;
        for (j = 0; j < gCurrent_race.number_of_racers; j++) {
            if (gCurrent_race.opponent_list[j].car_spec != NULL
                    && gCurrent_race.opponent_list[j].car_spec->driver == eDriver_oppo) {
                if (pCar == gCurrent_race.opponent_list[j].car_spec) {
                    pCar->car_ID = 0x200 + index;
                }
                index++;
            }
        }
        break;
    case eDriver_net_human:
        index = 0;
        for (j = 0; j < gCurrent_race.number_of_racers; j++) {
            if (gCurrent_race.opponent_list[j].car_spec != NULL
                    && gCurrent_race.opponent_list[j].car_spec->driver == eDriver_net_human) {
                if (pCar == gCurrent_race.opponent_list[j].car_spec) {
                    pCar->car_ID = 0x100 + index;
                }
                index++;
            }
        }
        break;
    case eDriver_local_human:
        pCar->car_ID = 0;
        break;
#ifndef CARPOCALYPSE2_MATCHING
    default:
        break;
#endif
    }
    PossibleService();
    pCar->collision_info->box_face_ref = gFace_num__car - 2;
    pCar->collision_info->box_face_end = 0;
    pCar->collision_info->box_face_start = 0;
    pCar->collision_info->disable_move_rotate = 0;
    pCar->end_steering_damage_effect = 0;
    pCar->end_trans_damage_effect = 0;
    pCar->wheel_dam_offset[0] = 0.f;
    pCar->wheel_dam_offset[1] = 0.f;
    pCar->wheel_dam_offset[2] = 0.f;
    pCar->wheel_dam_offset[3] = 0.f;
    pCar->shadow_intersection_flags = 0;
    pCar->underwater_ability = 0;

    if (gNet_mode == eNet_mode_none) {
        net_player = NULL;
    } else {
        net_player = NetPlayerFromCar(pCar);
    }
    if (net_player != NULL && net_player->field_0x80) {
        pCar->invulnerable_no_crushage = 1;
        pCar->invulnerable_no_damage = 1;
        pCar->invulnerable_no_wastage = 1;
    } else {
        pCar->invulnerable_no_crushage = 0;
        pCar->invulnerable_no_damage = 0;
        pCar->invulnerable_no_wastage = 0;
    }
    pCar->wall_climber_mode = 0;
    pCar->grip_multiplier = 1.f;
    pCar->damage_multiplier = 1.f;
    pCar->field_0x4c8 = 1.f;
    pCar->field_0x4d4 = 1.f;
    pCar->bounce_rate = 0.f;
    pCar->bounce_amount = 0.f;
    pCar->knackered = 0;
    pCar->collision_info->last_special_volume = NULL;
    pCar->collision_info->auto_special_volume = NULL;
    RemoveFromCloakingList(pCar);
    TurnOffCloaking(NULL, pCar);
    if (pCar == NULL || pCar->driver != eDriver_local_human) {
        pCar->joystick.left = -1;
        pCar->joystick.right = -1;
    }
    TotallyRepairACar(pCar);
    SetCarSuspGiveAndHeight(pCar, 1.f, 1.f, 1.f, 0.f, 0.f);
    for (j = 0; j < CARPOCALYPSE2_ASIZE(pCar->powerups); j++) {
        pCar->powerups[j] = 0;
    }
    if (gNet_mode != eNet_mode_none && (net_player == NULL || !net_player->field_0x80)) {
        for (j = 0; j < (int)CARPOCALYPSE2_ASIZE(pCar->power_up_levels); j++) {
            pCar->power_up_levels[j] = gNet_mode != eNet_mode_none ? gInitial_APO[j].initial_network[gCurrent_net_game->type] : gInitial_APO[j].initial[gProgram_state.skill_level];
            pCar->power_up_slots[j] = gNet_mode != eNet_mode_none ? gInitial_APO_potential[j].initial_network[gCurrent_net_game->type] : gInitial_APO_potential[j].initial[gProgram_state.skill_level];
        }
    }
}

// FUNCTION: CARMA2_HW 0x00414400
void C2_HOOK_FASTCALL InitialiseCar(tCar_spec* pCar) {
    InitialiseCar2(pCar, 1);
}

// FUNCTION: CARMA2_HW 0x00414410
void C2_HOOK_FASTCALL InitialiseCarsEtc(tRace_info* pThe_race) {
    int i;
    int cat;
    int car_count;
    tCar_spec* car;
    br_bounds bnds;

    gProgram_state.initial_position = pThe_race->initial_position;
    gProgram_state.initial_yaw = pThe_race->initial_yaw;
    BrActorToBounds(&bnds, gProgram_state.track_spec.the_actor);
    gMin_world_y = bnds.min.v[1];
    gNum_active_non_cars = 0;
    for (cat = eVehicle_self; cat <= eVehicle_not_really; cat++) {
        if (cat == eVehicle_self) {
            car_count = 1;
        } else {
            car_count = GetCarCount(cat);
        }
        for (i = 0; i < car_count; i++) {
            PossibleService();
            if (cat == eVehicle_self) {
                car = &gProgram_state.current_car;
            } else {
                car = GetCarSpec(cat, i);
            }
            if (cat != eVehicle_not_really) {
                InitialiseCar2(car, 1);
            }
        }
    }
    gCamera_yaw = 0;
    if (gAction_replay_camera_mode == kActionReplayCameraMode_Manual) {
        gCamera_type = 0;
        gAction_replay_camera_mode = kActionReplayCameraMode_Standard;
    }
    InitialiseExternalCamera();
    if (gUnknown_car_collision_info != NULL && gProgram_state.current_car.collision_info != gUnknown_car_collision_info->parent) {
        AddCollisionInfoChild(gProgram_state.current_car.collision_info, gUnknown_car_collision_info);
    }
}

// FUNCTION: CARMA2_HW 0x004148d0
void C2_HOOK_FASTCALL SetInitialPositions(tRace_info* pThe_race) {
    int i;

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tRace_info, number_of_racers, 0x90);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tRace_info, opponent_list, 0xce4);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tOpp_spec, ranking, 0x8);
    C2_HOOK_BUG_ON(sizeof(tOpp_spec) != 16);

    for (i = 0; i < pThe_race->number_of_racers; i++) {
        int grid_index = pThe_race->opponent_list[i].ranking;

        if (grid_index >= 0) {
            grid_index = i;
        }
        SetInitialPosition(pThe_race, i, grid_index);
    }
}


// FUNCTION: CARMA2_HW 0x00413580
void C2_NAKED C2_HOOK_FASTCALL InitialiseExternalCamera(void) {
#ifndef CARPOCALYPSE2_MATCHING
    br_scalar ts;
    tCar_spec* c;
    br_angle yaw;

    c = gCar_to_view;
    if (!gProgram_state.racing) {
        c = &gProgram_state.current_car;
    }
    gCamera_height = c->pos.v[1];
    BrVector3Set(&gView_direction, c->direction.v[0], 0.0f, c->direction.v[2]);
    BrVector3Normalise(&gView_direction, &gView_direction);
    ts = -BrVector3Dot(&gView_direction, (br_vector3*)c->car_master_actor->t.t.mat.m[2]);
    gCamera_sign = ts < 0;
    gCamera_mode = 0;
    if (gCamera_sign) {
        yaw = -gCamera_yaw;
    } else {
        yaw = gCamera_yaw;
    }
    DrVector3RotateY(&gView_direction, yaw);
    gMin_camera_car_distance = 0.6f;
    gCamera_frozen = 0;
    gCamera_mode = -2;
    if (gCountdown && (gNet_mode == eNet_mode_none || gCurrent_net_game->options.grid_start) && gCountdown > 4) {
        gCamera_height += 10.f;
    }
#else
    __asm {
            mov eax, dword ptr [gProgram_state+0x28]
            mov ecx, dword ptr [gCar_to_view]
            sub esp, 8
            test eax, eax
            jne L00413597
            mov ecx, offset gProgram_state+0xac
    L00413597:
            mov eax, dword ptr [ecx + 0x50]
            fld dword ptr [gFLOAT_00589418]
            mov dword ptr [gCamera_height], eax
            mov edx, dword ptr [ecx + 0x70]
            fstp dword ptr [gView_direction+0x4]
            mov dword ptr [gView_direction], edx
            fld dword ptr [ecx + 0x78]
            fld dword ptr [gView_direction]
            fmul dword ptr [gView_direction]
            fld st(1)
            fmul st(0), st(2)
            mov dword ptr [gMatchData_006792fc], 0x3f800000
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gFLOAT_00589430]
            fnstsw ax
            test ah, 0x41
            jne L00413610
            fdivr qword ptr [gOne_00589438]
            mov dword ptr [gView_direction+0x4], 0
            fld st(0)
            fmul dword ptr [gView_direction]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(1)
            fstp dword ptr [gView_direction]
            fstp dword ptr [gView_direction+0x8]
            fstp st(0)
            jmp L00413632
    L00413610:
            fstp st(0)
            fstp st(0)
            mov dword ptr [gView_direction], 0x3f800000
            mov dword ptr [gView_direction+0x4], 0
            mov dword ptr [gView_direction+0x8], 0
    L00413632:
            mov eax, dword ptr [ecx + 0x10]
            fld dword ptr [eax + 0x48]
            fld dword ptr [eax + 0x4c]
            fld dword ptr [eax + 0x44]
            fxch st(2)
            fmul dword ptr [gView_direction+0x4]
            fxch st(1)
            fmul dword ptr [gView_direction+0x8]
            fxch st(2)
            fmul dword ptr [gView_direction]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fchs
            fcomp dword ptr [gFLOAT_00589418]
            fnstsw ax
            test ah, 1
            je L00413674
            mov eax, 1
            jmp L00413676
    L00413674:
            xor eax, eax
    L00413676:
            mov dword ptr [gCamera_sign], eax
            test eax, eax
            mov ax, word ptr [gCamera_yaw]
            je L0041368a
            neg ax
            jmp L00413693
    L0041368a:
            mov word ptr [esp + 4], ax
            mov eax, dword ptr [esp + 4]
    L00413693:
            and eax, 0xffff
            mov ecx, dword ptr [gCountdown]
            mov dword ptr [esp + 4], eax
            mov dword ptr [gCamera_frozen], 0
            fild dword ptr [esp + 4]
            fld dword ptr [gView_direction+0x8]
            fld dword ptr [gView_direction+0x8]
            fxch st(2)
            fmul qword ptr [gBrAngleToRadiansScale]
            test ecx, ecx
            mov dword ptr [gCamera_mode], 0xfffffffe
            mov dword ptr [gMin_camera_car_distance], 0x3f19999a
            fld st(0)
            fld st(1)
            fxch st(1)
            fcos
            fxch st(1)
            fsin
            fxch st(1)
            fst dword ptr [esp + 4]
            fxch st(1)
            fst dword ptr [esp + 4]
            fxch st(1)
            fst dword ptr [esp + 4]
            fmul dword ptr [gView_direction]
            fxch st(1)
            _emit 0xd9
        _emit 0x5c
        _emit 0x24
        _emit 0x00
            fxch st(2)
            _emit 0xd8
        _emit 0x4c
        _emit 0x24
        _emit 0x00
            _emit 0xd9
        _emit 0x44
        _emit 0x24
        _emit 0x00
            fxch st(4)
            fmul dword ptr [esp + 4]
            fxch st(4)
            fmul dword ptr [gView_direction]
            fxch st(1)
            faddp st(3), st(0)
            fxch st(2)
            fstp dword ptr [esp + 4]
            mov edx, dword ptr [esp + 4]
            fxch st(1)
            fsubp st(2), st(0)
            fxch st(1)
            fstp dword ptr [gView_direction+0x8]
            mov dword ptr [gView_direction], edx
            fstp st(0)
            je L0041376c
            mov eax, dword ptr [gNet_mode]
            test eax, eax
            je L00413755
            mov eax, dword ptr [gCurrent_net_game]
            mov edx, dword ptr [eax + 0x5c]
            test edx, edx
            je L0041376c
    L00413755:
            cmp ecx, 4
            jle L0041376c
            fld dword ptr [gCamera_height]
            fsub dword ptr [gManual_camera_min_height]
            fstp dword ptr [gCamera_height]
    L0041376c:
            add esp, 8
            ret
    }
#endif
}

void C2_HOOK_FASTCALL SetAmbientPratCam(tCar_spec* pCar) {
    br_scalar vcs_x;
    br_scalar vcs_y;
    br_scalar vcs_z;
    br_scalar abs_vcs_x;
    br_scalar abs_vcs_y;
    br_scalar abs_vcs_z;
    br_scalar abs_omega_x;
    br_scalar abs_omega_y;
    br_scalar abs_omega_z;
    tU32 the_time;
    // GLOBAL: CARMA2_HW 0x00679370
    static tU32 last_time_on_ground;

    if (gRace_finished) {
        return;
    }
    the_time = GetTotalTime();
    if (pCar->number_of_wheels_on_ground != 0) {
        last_time_on_ground = the_time;
    }
    vcs_x = pCar->collision_info->velocity_car_space.v[0] / 1000.f;
    vcs_y = pCar->collision_info->velocity_car_space.v[1] / 1000.f;
    vcs_z = pCar->collision_info->velocity_car_space.v[2] / 1000.f;
    abs_vcs_x = fabsf(vcs_x);
    abs_vcs_y = fabsf(vcs_y);
    abs_vcs_z = fabsf(vcs_z);
    abs_omega_x = fabsf(pCar->collision_info->omega.v[0]);
    abs_omega_y = fabsf(pCar->collision_info->omega.v[1]);
    abs_omega_z = fabsf(pCar->collision_info->omega.v[2]);

    if (abs_omega_x > 4.5f || abs_omega_z > 4.5f) {
        ChangeAmbientPratcam(9);
    } else if (abs_omega_y > 4.5f) {
        ChangeAmbientPratcam(12);
    } else if (abs_omega_x > 3.f || abs_omega_z > 3.f) {
        ChangeAmbientPratcam(8);
    } else if (abs_omega_y > 3.f) {
        ChangeAmbientPratcam(11);
    } else if (pCar->car_master_actor->t.t.mat.m[1][1] < 0.1f) {
        ChangeAmbientPratcam(44);
    } else if (abs_vcs_y > abs_vcs_z && abs_vcs_y > abs_vcs_x && vcs_y < -.004f) {
        ChangeAmbientPratcam(6);
    } else if (the_time - last_time_on_ground > 500) {
        ChangeAmbientPratcam(5);
    } else if (abs_vcs_x > abs_vcs_z && vcs_x > .001f) {
        ChangeAmbientPratcam(26);
    } else if (abs_vcs_x > abs_vcs_z && vcs_x < -.001f) {
        ChangeAmbientPratcam(25);
    } else if (abs_omega_x > 1.5f || abs_omega_z > 1.5f) {
        ChangeAmbientPratcam(7);
    } else if (abs_omega_y > 1.5f) {
        ChangeAmbientPratcam(10);
    } else if (abs_vcs_z > .01f) {
        ChangeAmbientPratcam(3);
    } else if (abs_vcs_z > .004f) {
        ChangeAmbientPratcam(2);
    } else if (abs_vcs_z > .0015f) {
        ChangeAmbientPratcam(1);
    } else {
        ChangeAmbientPratcam(0);
    }
}

// FUNCTION: CARMA2_HW 0x0041e660
void C2_NAKED C2_HOOK_FASTCALL MungeCarGraphics(tU32 pFrame_period) {
#ifndef CARPOCALYPSE2_MATCHING
    tU32 the_time;
    int car;
    int cat;

    if (gNet_mode != eNet_mode_none
            && gCurrent_net_game->type == eNet_game_type_foxy
            && gThis_net_player_index == gIt_or_fox) {
        gProgram_state.current_car.power_up_levels[1] = 0;
    }
    SetAmbientPratCam(&gProgram_state.current_car);

    the_time = PDGetTotalTime();
    for (cat = eVehicle_self; cat <= eVehicle_net_player; cat++) {
        int car_count;

        if (cat == eVehicle_self) {
            car_count = 1;
        } else {
            car_count = GetCarCount(cat);
        }
        for (car = 0; car < car_count; car++) {
            tCar_spec* the_car;

            if (cat == eVehicle_self) {
                the_car = &gProgram_state.current_car;
            } else {
                the_car = GetCarSpec(cat, car);
            }
            if (!(the_car != NULL && the_car->driver == eDriver_local_human) && PointOutOfSight(&the_car->pos CARPOCALYPSE2_THISCALL_EDX, gYon_squared)) {
                the_car->car_master_actor->render_style = BR_RSTYLE_NONE;
            } else {
                the_car->car_master_actor->render_style = BR_RSTYLE_DEFAULT;
            }
        }
    }
    if (!(gCar_to_view != NULL && gCar_to_view->driver == eDriver_oppo)) {
        gCar_to_view->car_master_actor->render_style = BR_RSTYLE_DEFAULT;
    }

    for (car = 0; car < gNum_active_cars; car++) {
        tCar_spec* the_car;

        the_car = gActive_car_list[car];
        if (the_car->car_master_actor->render_style != BR_RSTYLE_NONE && the_car != NULL && the_car->driver >= eDriver_oppo) {
            br_scalar car_x;
            br_scalar car_z;
            int oily_count;
            int i;

            the_car->shadow_intersection_flags = 0;
            car_x = the_car->car_master_actor->t.t.translate.t.v[0];
            car_z = the_car->car_master_actor->t.t.translate.t.v[2];
            oily_count = GetOilSpillCount();

            for (i = 0; i < oily_count; i++) {
                br_actor* oily_actor;
                br_scalar oily_size;

                GetOilSpillDetails(i, &oily_actor, &oily_size);
                if (oily_actor != NULL) {
                    br_scalar car_radius;

                    car_radius = the_car->collision_info->shape->common.bb.max.v[2] / WORLD_SCALE * 1.5f;
                    if (oily_actor->t.t.translate.t.v[0] - oily_size < car_x + car_radius
                            && oily_actor->t.t.translate.t.v[0] + oily_size > car_x - car_radius
                            && oily_actor->t.t.translate.t.v[2] - oily_size < car_z + car_radius
                            && oily_actor->t.t.translate.t.v[2] + oily_size > car_z - car_radius) {
                        the_car->shadow_intersection_flags |= 1 << i;
                    }
                }
            }
            if (the_car->driver < eDriver_net_human && (!gAction_replay_mode || !ARReplayIsReallyPaused())) {
                if (gCountdown) {
                    float sine_angle;
                    float raw_revs;
                    float rev_reducer;

                    sine_angle = FRandomBetween(.4f, 1.6f) * ((float)GetTotalTime() / ((float)gCountdown * 100.f));
                    sine_angle = frac(sine_angle) * 360.0f;
                    sine_angle = FastScalarSin((int)sine_angle);
                    raw_revs = the_car->red_line * fabsf(sine_angle);
                    rev_reducer = (11.f - (float)(gCountdown)) / 10.f;
                    the_car->revs = rev_reducer * raw_revs;
                } else {
                    the_car->revs = (the_car->speedo_speed / 0.003f - (float)(int)(the_car->speedo_speed / 0.003))
                                    * (float)(the_car->red_line - 800)
                                    + 800.f;
                }
            }
            for (i = 0; i < the_car->number_of_steerable_wheels; i++) {
                ControlBoundFunkGroove(the_car->steering_ref[i] CARPOCALYPSE2_THISCALL_EDX, the_car->steering_angle);
            }
            for (i = 0; i < CARPOCALYPSE2_ASIZE(the_car->rf_sus_ref); i++) {
                ControlBoundFunkGroove(the_car->rf_sus_ref[i] CARPOCALYPSE2_THISCALL_EDX, the_car->rf_sus_position);
                if ((i & 1) != 0) {
                    ControlBoundFunkGroove(the_car->lf_sus_ref[i] CARPOCALYPSE2_THISCALL_EDX, -the_car->lf_sus_position);
                } else {
                    ControlBoundFunkGroove(the_car->lf_sus_ref[i] CARPOCALYPSE2_THISCALL_EDX, the_car->lf_sus_position);
                }
            }
            for (i = 0; i < CARPOCALYPSE2_ASIZE(the_car->rr_sus_ref); i++) {
                ControlBoundFunkGroove(the_car->rr_sus_ref[i] CARPOCALYPSE2_THISCALL_EDX, the_car->rr_sus_position);
                if ((i & 1) != 0) {
                    ControlBoundFunkGroove(the_car->lr_sus_ref[i] CARPOCALYPSE2_THISCALL_EDX, -the_car->lr_sus_position);
                } else {
                    ControlBoundFunkGroove(the_car->lr_sus_ref[i] CARPOCALYPSE2_THISCALL_EDX, the_car->lr_sus_position);
                }
            }
            if (!gAction_replay_mode || !ARReplayIsReallyPaused()) {
                float wheel_speed;

                wheel_speed = -(the_car->speedo_speed / the_car->non_driven_wheels_circum * (float)gFrame_period);
                if (gAction_replay_mode && ARGetReplayDirection() < 0) {
                    wheel_speed = -wheel_speed;
                }
                ControlBoundFunkGroovePlus(the_car->non_driven_wheels_spin_ref_1 CARPOCALYPSE2_THISCALL_EDX, wheel_speed);
                ControlBoundFunkGroovePlus(the_car->non_driven_wheels_spin_ref_2 CARPOCALYPSE2_THISCALL_EDX, wheel_speed);
                ControlBoundFunkGroovePlus(the_car->non_driven_wheels_spin_ref_3 CARPOCALYPSE2_THISCALL_EDX, wheel_speed);
                ControlBoundFunkGroovePlus(the_car->non_driven_wheels_spin_ref_4 CARPOCALYPSE2_THISCALL_EDX, wheel_speed);
                if (the_car->driver >= eDriver_net_human) {
                    if (the_car->gear != 0) {
                        wheel_speed = -(the_car->revs
                                        * the_car->speed_revs_ratio
                                        * (float)the_car->gear
                                        * (float)gFrame_period
                                        / (1000.f * WORLD_SCALE))
                                        / the_car->driven_wheels_circum;
                    } else if (the_car->keys.brake) {
                        wheel_speed = 0.0;
                    } else {
                        wheel_speed = -(the_car->speedo_speed / the_car->driven_wheels_circum * (float)gFrame_period);
                    }
                    if (gAction_replay_mode && ARGetReplayDirection() < 0) {
                        wheel_speed = -wheel_speed;
                    }
                }
                ControlBoundFunkGroovePlus(the_car->driven_wheels_spin_ref_1 CARPOCALYPSE2_THISCALL_EDX, wheel_speed);
                ControlBoundFunkGroovePlus(the_car->driven_wheels_spin_ref_2 CARPOCALYPSE2_THISCALL_EDX, wheel_speed);
                ControlBoundFunkGroovePlus(the_car->driven_wheels_spin_ref_3 CARPOCALYPSE2_THISCALL_EDX, wheel_speed);
                ControlBoundFunkGroovePlus(the_car->driven_wheels_spin_ref_4 CARPOCALYPSE2_THISCALL_EDX, wheel_speed);
            }
            if (gAction_replay_mode) {
                MungeSpecialVolume(the_car->collision_info);
            } else if (the_car->driver == eDriver_local_human && the_car->collision_info->M < 5.f) {
                br_scalar abs_omega_x;
                br_scalar abs_omega_y;
                br_scalar abs_omega_z;
                int spinning_wildly;

                abs_omega_x = (WORLD_SCALE * WORLD_SCALE * the_car->collision_info->I.v[0] + 3.30f) / 2.f * fabsf(the_car->collision_info->omega.v[0]);
                abs_omega_y = (WORLD_SCALE * WORLD_SCALE * the_car->collision_info->I.v[1] + 3.57f) / 2.f * fabsf(the_car->collision_info->omega.v[1]);
                abs_omega_z = (WORLD_SCALE * WORLD_SCALE * the_car->collision_info->I.v[2] + 0.44f) / 2.f * fabsf(the_car->collision_info->omega.v[2]);
                spinning_wildly = abs_omega_x > 26.4f || abs_omega_y > 49.98f || abs_omega_z > 3.52f;
                if (spinning_wildly && the_time - gLast_cunning_stunt > 10000) {
                    if (gWild_start == 0
                            || (the_car->collision_info->last_special_volume != NULL && the_car->collision_info->last_special_volume->gravity_multiplier != 1.f)) {
                        gWild_start = the_time;
                    } else if (the_time - gWild_start >= 500) {
                        DoFancyHeadup(18);
                        EarnCredits(gCunning_stunt_bonus[gProgram_state.skill_level]);
                        gLast_cunning_stunt = the_time;
                        gOn_me_wheels_start = 0;
                        gQuite_wild_end = 0;
                        gQuite_wild_start = 0;
                        gWoz_upside_down_at_all = 0;
                    }
                } else {
                    int spinning_mildly;

                    gWild_start = 0;
                    spinning_mildly = abs_omega_x > 1.65f || abs_omega_z > .22f;
                    if (the_car->number_of_wheels_on_ground < 4) {
                        gOn_me_wheels_start = 0;
                        if (the_car->number_of_wheels_on_ground == 0 && spinning_mildly) {
                            if (gQuite_wild_start == 0) {
                                gQuite_wild_start = the_time;
                            }
                            if (the_car->car_master_actor->t.t.mat.m[1][1] < -.8f) {
                                gWoz_upside_down_at_all = the_time;
                            }
                        } else {
                            gQuite_wild_end = the_time;
                        }
                    } else {
                        if (gQuite_wild_end == 0) {
                            gQuite_wild_end = the_time;
                        }
                        if (gQuite_wild_start == 0
                                || the_time - gLast_cunning_stunt <= 10000) {
                            gWild_start = 0;
                        } else if (gQuite_wild_end - gQuite_wild_start >= 2000
                                && gQuite_wild_start <= gWoz_upside_down_at_all
                                && gWoz_upside_down_at_all <= gQuite_wild_end) {

                            if (gOn_me_wheels_start != 0) {
                                if (the_time - gOn_me_wheels_start > 500
                                        && !(the_car->collision_info->last_special_volume != NULL && the_car->collision_info->last_special_volume->gravity_multiplier != 1.f)) {
                                    DoFancyHeadup(18);
                                    EarnCredits(gCunning_stunt_bonus[gProgram_state.skill_level]);
                                    gLast_cunning_stunt = PDGetTotalTime();
                                    gQuite_wild_start = 0;
                                    gQuite_wild_end = 0;
                                    gOn_me_wheels_start = 0;
                                    gWoz_upside_down_at_all = 0;
                                } else {
                                    gWild_start = 0;
                                }
                            } else if (the_time - gQuite_wild_end < 300) {
                                gOn_me_wheels_start = the_time;
                                gWild_start = 0;
                            }
                        }
                    }
                }
            }
        }
    }
#else
    __asm {
            mov eax, dword ptr [gNet_mode]
            sub esp, 0x38
            push ebx
            xor ebx, ebx
            push ebp
            push esi
            cmp eax, ebx
            push edi
            je L0041e692
            mov eax, dword ptr [gCurrent_net_game]
            cmp dword ptr [eax + 0x74], 7
            jne L0041e692
            mov ecx, dword ptr [gThis_net_player_index]
            mov eax, dword ptr [gIt_or_fox]
            cmp ecx, eax
            jne L0041e692
            mov dword ptr [gProgram_state+0x1958], ebx
    L0041e692:
            cmp dword ptr [gRace_finished], ebx
            jne L0041e939
            call GetTotalTime
            mov ecx, eax
            mov eax, dword ptr [gProgram_state+0x1394]
            cmp eax, ebx
            je L0041e6b4
            _emit 0x89
        _emit 0x0d
        _emit 0x70
        _emit 0x93
        _emit 0x67
        _emit 0x00
    L0041e6b4:
            mov eax, dword ptr [gProgram_state+0xb4]
            fld dword ptr [eax + 0x74]
            fld dword ptr [eax + 0x1ac]
            fld dword ptr [eax + 0x1a8]
            fmul dword ptr [gMatchFloat_005895fc]
            fxch st(2)
            fabs
            fxch st(1)
            fmul dword ptr [gMatchFloat_005895fc]
            fld st(1)
            fld dword ptr [eax + 0x1b0]
            fmul dword ptr [gMatchFloat_005895fc]
            fxch st(1)
            fst dword ptr [esp + 0x28]
            fld dword ptr [eax + 0x78]
            fld dword ptr [eax + 0x7c]
            fxch st(6)
            fst dword ptr [esp + 0x20]
            fxch st(4)
            fst dword ptr [esp + 0x40]
            fxch st(4)
            fabs
            fst dword ptr [esp + 0x3c]
            fstp dword ptr [esp + 0x18]
            fxch st(1)
            fcomp dword ptr [gMatchFloat_00589898]
            fxch st(2)
            fabs
            fxch st(1)
            fabs
            fxch st(2)
            fabs
            fxch st(4)
            fabs
            fxch st(1)
            fst dword ptr [esp + 0x3c]
            fxch st(2)
            fst dword ptr [esp + 0x3c]
            fxch st(4)
            fst dword ptr [esp + 0x3c]
            fxch st(1)
            fst dword ptr [esp + 0x3c]
            fxch st(2)
            fstp dword ptr [esp + 0x3c]
            fxch st(3)
            fstp dword ptr [esp + 0x10]
            fxch st(2)
            fstp dword ptr [esp + 0x38]
            fxch st(1)
            fstp dword ptr [esp + 0x30]
            fnstsw ax
            test ah, 0x41
            fstp st(0)
            je L0041e92f
            fld dword ptr [esp + 0x30]
            fcomp dword ptr [gMatchFloat_00589898]
            fnstsw ax
            test ah, 0x41
            je L0041e92f
            fld dword ptr [esp + 0x38]
            fcomp dword ptr [gMatchFloat_00589898]
            fnstsw ax
            test ah, 0x41
            jne L0041e791
            mov ecx, 0xc
            jmp L0041e934
    L0041e791:
            fld dword ptr [esp + 0x28]
            fcomp dword ptr [gFlyCarPitchRate]
            fnstsw ax
            test ah, 0x41
            je L0041e928
            fld dword ptr [esp + 0x30]
            fcomp dword ptr [gFlyCarPitchRate]
            fnstsw ax
            test ah, 0x41
            je L0041e928
            fld dword ptr [esp + 0x38]
            fcomp dword ptr [gFlyCarPitchRate]
            fnstsw ax
            test ah, 0x41
            jne L0041e7d6
            mov ecx, 0xb
            jmp L0041e934
    L0041e7d6:
            mov edx, dword ptr [gProgram_state+0xbc]
            fld dword ptr [edx + 0x3c]
            fcomp dword ptr [gFloat_00589788]
            fnstsw ax
            test ah, 1
            je L0041e7f6
            mov ecx, 0x2c
            jmp L0041e934
    L0041e7f6:
            fld dword ptr [esp + 0x3c]
            fcomp dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 0x41
            jne L0041e82f
            fld dword ptr [esp + 0x3c]
            fcomp dword ptr [esp + 0x18]
            fnstsw ax
            test ah, 0x41
            jne L0041e82f
            fld dword ptr [esp + 0x40]
            fcomp dword ptr [gMatchFloat_005898a0]
            fnstsw ax
            test ah, 1
            je L0041e82f
            mov ecx, 6
            jmp L0041e934
    L0041e82f:
            _emit 0x2b
        _emit 0x0d
        _emit 0x70
        _emit 0x93
        _emit 0x67
        _emit 0x00
            cmp ecx, 0x1f4
            jbe L0041e847
            mov ecx, 5
            jmp L0041e934
    L0041e847:
            fld dword ptr [esp + 0x18]
            fcomp dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 0x41
            jne L0041e871
            fld dword ptr [esp + 0x20]
            fcomp dword ptr [gFloat_00589848]
            fnstsw ax
            test ah, 0x41
            jne L0041e871
            mov ecx, 0x1a
            jmp L0041e934
    L0041e871:
            fld dword ptr [esp + 0x18]
            fcomp dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 0x41
            jne L0041e89b
            fld dword ptr [esp + 0x20]
            fcomp dword ptr [gMatchFloat_005898a4]
            fnstsw ax
            test ah, 1
            je L0041e89b
            mov ecx, 0x19
            jmp L0041e934
    L0041e89b:
            fld dword ptr [esp + 0x28]
            fcomp dword ptr [gFloat_00589880]
            fnstsw ax
            test ah, 0x41
            je L0041e921
            fld dword ptr [esp + 0x30]
            fcomp dword ptr [gFloat_00589880]
            fnstsw ax
            test ah, 0x41
            je L0041e921
            fld dword ptr [esp + 0x38]
            fcomp dword ptr [gFloat_00589880]
            fnstsw ax
            test ah, 0x41
            jne L0041e8d5
            mov ecx, 0xa
            jmp L0041e934
    L0041e8d5:
            fld dword ptr [esp + 0x10]
            fcomp dword ptr [gFloat_005897ec]
            fnstsw ax
            test ah, 0x41
            jne L0041e8ed
            mov ecx, 3
            jmp L0041e934
    L0041e8ed:
            fld dword ptr [esp + 0x10]
            fcomp dword ptr [gMatchFloat_005898a8]
            fnstsw ax
            test ah, 0x41
            jne L0041e905
            mov ecx, 2
            jmp L0041e934
    L0041e905:
            fld dword ptr [esp + 0x10]
            fcomp dword ptr [gMatchFloat_005898ac]
            fnstsw ax
            test ah, 0x41
            jne L0041e91d
            mov ecx, 1
            jmp L0041e934
    L0041e91d:
            xor ecx, ecx
            jmp L0041e934
    L0041e921:
            mov ecx, 7
            jmp L0041e934
    L0041e928:
            mov ecx, 8
            jmp L0041e934
    L0041e92f:
            mov ecx, 9
    L0041e934:
            call ChangeAmbientPratcam
    L0041e939:
            call PDGetTotalTime
            mov dword ptr [esp + 0x40], eax
    L0041e942:
            test ebx, ebx
            jne L0041e94d
            mov ebp, 1
            jmp L0041e956
    L0041e94d:
            mov ecx, ebx
            call GetCarCount
            mov ebp, eax
    L0041e956:
            xor edi, edi
            test ebp, ebp
            jle L0041e9a3
    L0041e95c:
            test ebx, ebx
            jne L0041e967
            mov esi, offset gProgram_state+0xac
            jmp L0041e972
    L0041e967:
            mov edx, edi
            mov ecx, ebx
            call GetCarSpec
            mov esi, eax
    L0041e972:
            test esi, esi
            je L0041e97c
            cmp dword ptr [esi + 0xc], 8
            je L0041e98e
    L0041e97c:
            mov eax, dword ptr [gYon_squared]
            lea ecx, [esi + 0x4c]
            push eax
            call PointOutOfSight
            test eax, eax
            jne L0041e997
    L0041e98e:
            mov ecx, dword ptr [esi + 0x10]
            mov byte ptr [ecx + 0x20], 0
            jmp L0041e99e
    L0041e997:
            mov edx, dword ptr [esi + 0x10]
            mov byte ptr [edx + 0x20], 1
    L0041e99e:
            inc edi
            cmp edi, ebp
            jl L0041e95c
    L0041e9a3:
            inc ebx
            cmp ebx, 1
            jle L0041e942
            mov eax, dword ptr [gCar_to_view]
            test eax, eax
            je L0041e9b8
            cmp dword ptr [eax + 0xc], 6
            je L0041e9bf
    L0041e9b8:
            mov eax, dword ptr [eax + 0x10]
            mov byte ptr [eax + 0x20], 0
    L0041e9bf:
            mov eax, dword ptr [gNum_active_cars]
            mov dword ptr [esp + 0x38], 0
            test eax, eax
            jle L0041f0fe
            xor ebp, ebp
    L0041e9d6:
            mov ecx, dword ptr [esp + 0x38]
            mov esi, dword ptr [ecx*4 + gActive_car_list]
            mov edx, dword ptr [esi + 0x10]
            cmp byte ptr [edx + 0x20], 1
            je L0041f0e7
            cmp esi, ebp
            je L0041f0e7
            cmp dword ptr [esi + 0xc], 5
            jle L0041f0e7
            mov dword ptr [esi + 0x1594], ebp
            call GetOilSpillCount
            mov ebx, eax
            xor edi, edi
            cmp ebx, ebp
            jle L0041ead1
    L0041ea17:
            lea eax, [esp + 0x14]
            lea edx, [esp + 0x44]
            push eax
            mov ecx, edi
            call GetOilSpillDetails
            mov edx, dword ptr [esp + 0x44]
            cmp edx, ebp
            je L0041eac8
            mov eax, dword ptr [esi + 8]
            mov ecx, dword ptr [esi + 0x10]
            fld dword ptr [edx + 0x50]
            mov eax, dword ptr [eax + 0x20]
            fld dword ptr [eax + 0x18]
            fmul dword ptr [gFloat_005896d4]
            fxch st(1)
            fsub dword ptr [esp + 0x14]
            fxch st(1)
            fmul dword ptr [gFloat_00589880]
            fst dword ptr [esp + 0x10]
            fadd dword ptr [ecx + 0x50]
            fcompp
            fnstsw ax
            test ah, 0x41
            jne L0041eac8
            fld dword ptr [ecx + 0x50]
            fld dword ptr [esp + 0x14]
            fadd dword ptr [edx + 0x50]
            fxch st(1)
            fsub dword ptr [esp + 0x10]
            fcompp
            fnstsw ax
            test ah, 1
            je L0041eac8
            fld dword ptr [esp + 0x10]
            fld dword ptr [edx + 0x58]
            fsub dword ptr [esp + 0x14]
            fxch st(1)
            fadd dword ptr [ecx + 0x58]
            fcompp
            fnstsw ax
            test ah, 0x41
            jne L0041eac8
            fld dword ptr [ecx + 0x58]
            fld dword ptr [esp + 0x14]
            fadd dword ptr [edx + 0x58]
            fxch st(1)
            fsub dword ptr [esp + 0x10]
            fcompp
            fnstsw ax
            test ah, 1
            je L0041eac8
            mov eax, dword ptr [esi + 0x1594]
            mov edx, 1
            mov ecx, edi
            shl edx, cl
            or eax, edx
            mov dword ptr [esi + 0x1594], eax
    L0041eac8:
            inc edi
            cmp edi, ebx
            jl L0041ea17
    L0041ead1:
            cmp dword ptr [esi + 0xc], 7
            jge L0041ebce
            cmp dword ptr [gPed_676914], ebp
            je L0041eaf0
            call ARReplayIsReallyPaused
            test eax, eax
            jne L0041ebce
    L0041eaf0:
            cmp dword ptr [gCountdown], ebp
            je L0041eb8d
            call GetTotalTime
            fild dword ptr [gCountdown]
            mov dword ptr [esp + 0x30], eax
            mov dword ptr [esp + 0x34], ebp
            fild qword ptr [esp + 0x30]
            fxch st(1)
            fmul dword ptr [gFloat_005897f8]
            push 0x3fcccccd
            push 0x3ecccccd
            fdivp st(1), st(0)
            fstp dword ptr [esp + 0x44]
            call FRandomBetween
            fmul dword ptr [esp + 0x3c]
            push ecx
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            call frac
            fmul qword ptr [gMatchDouble_005898b0]
            call _ftol
            mov ecx, eax
            call FastScalarSin
            fild dword ptr [gCountdown]
            fild dword ptr [esi + 0x2ec]
            fxch st(2)
            fstp dword ptr [esp + 0x3c]
            fsubr qword ptr [gMatchDouble_005898b8]
            fld dword ptr [esp + 0x3c]
            fabs
            fxch st(1)
            fmul qword ptr [gDouble_00589618]
            fxch st(2)
            fmulp st(1), st(0)
            fst dword ptr [esp + 0x3c]
            fxch st(1)
            fst dword ptr [esp + 0x3c]
            fmulp st(1), st(0)
            fstp dword ptr [esi + 0x1340]
            jmp L0041ebce
    L0041eb8d:
            fld dword ptr [esi + 0x4a4]
            fmul qword ptr [gMatchDouble_005898c0]
            fld st(0)
            call _ftol
            mov ecx, dword ptr [esi + 0x2ec]
            mov dword ptr [esp + 0x3c], eax
            fild dword ptr [esp + 0x3c]
            sub ecx, 0x320
            mov dword ptr [esp + 0x3c], ecx
            fsubr st(0), st(1)
            fild dword ptr [esp + 0x3c]
            fmulp st(1), st(0)
            fsub qword ptr [gMatchDouble_005898c8]
            fstp dword ptr [esi + 0x1340]
            fstp st(0)
    L0041ebce:
            mov eax, dword ptr [esi + 0x404]
            xor edi, edi
            cmp eax, ebp
            jle L0041ebfc
            lea ebx, [esi + 0x408]
    L0041ebe0:
            mov edx, dword ptr [esi + 0x4a0]
            mov ecx, dword ptr [ebx]
            push edx
            call ControlBoundFunkGroove
            mov eax, dword ptr [esi + 0x404]
            inc edi
            add ebx, 4
            cmp edi, eax
            jl L0041ebe0
    L0041ebfc:
            xor ebx, ebx
            lea edi, [esi + 0x420]
    L0041ec04:
            mov eax, dword ptr [esi + 0x4ac]
            mov ecx, dword ptr [edi + 0x10]
            push eax
            call ControlBoundFunkGroove
            test bl, 1
            je L0041ec26
            fld dword ptr [esi + 0x4a8]
            push ecx
            fchs
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            jmp L0041ec2d
    L0041ec26:
            mov ecx, dword ptr [esi + 0x4a8]
            push ecx
    L0041ec2d:
            mov ecx, dword ptr [edi]
            call ControlBoundFunkGroove
            inc ebx
            add edi, 4
            cmp ebx, 4
            jl L0041ec04
            xor ebx, ebx
            lea edi, [esi + 0x440]
    L0041ec45:
            mov edx, dword ptr [esi + 0x4b4]
            mov ecx, dword ptr [edi + 8]
            push edx
            call ControlBoundFunkGroove
            test bl, 1
            je L0041ec67
            fld dword ptr [esi + 0x4b0]
            push ecx
            fchs
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            jmp L0041ec6e
    L0041ec67:
            mov eax, dword ptr [esi + 0x4b0]
            push eax
    L0041ec6e:
            mov ecx, dword ptr [edi]
            call ControlBoundFunkGroove
            inc ebx
            add edi, 4
            cmp ebx, 2
            jl L0041ec45
            cmp dword ptr [gPed_676914], ebp
            je L0041ec93
            call ARReplayIsReallyPaused
            test eax, eax
            jne L0041edf1
    L0041ec93:
            fld dword ptr [esi + 0x4a4]
            fdiv dword ptr [esi + 0x4bc]
            mov ecx, dword ptr [gFrame_period]
            mov dword ptr [esp + 0x2c], ebp
            mov dword ptr [esp + 0x28], ecx
            mov eax, dword ptr [gPed_676914]
            cmp eax, ebp
            fimul dword ptr [esp + 0x28]
            fchs
            fstp dword ptr [esp + 0x10]
            je L0041ecd3
            call ARGetReplayDirection
            test eax, eax
            jge L0041ecd3
            fld dword ptr [esp + 0x10]
            fchs
            fstp dword ptr [esp + 0x10]
    L0041ecd3:
            mov edi, dword ptr [esp + 0x10]
            mov ecx, dword ptr [esi + 0x460]
            push edi
            call ControlBoundFunkGroovePlus
            mov ecx, dword ptr [esi + 0x464]
            fstp st(0)
            push edi
            call ControlBoundFunkGroovePlus
            mov ecx, dword ptr [esi + 0x468]
            fstp st(0)
            push edi
            call ControlBoundFunkGroovePlus
            mov ecx, dword ptr [esi + 0x46c]
            fstp st(0)
            push edi
            call ControlBoundFunkGroovePlus
            cmp dword ptr [esi + 0xc], 7
            fstp st(0)
            jl L0041edb9
            mov eax, dword ptr [esi + 0x135c]
            cmp eax, ebp
            mov dword ptr [esp + 0x3c], eax
            je L0041ed61
            fld dword ptr [esi + 0x1368]
            fmul dword ptr [esi + 0x1340]
            fild dword ptr [esp + 0x3c]
            mov edx, dword ptr [gFrame_period]
            mov dword ptr [esp + 0x24], ebp
            fxch st(1)
            fmul dword ptr [gMatchFloat_005898d0]
            mov dword ptr [esp + 0x20], edx
            fild qword ptr [esp + 0x20]
            fxch st(2)
            fmulp st(1), st(0)
            fdiv dword ptr [esi + 0x4b8]
            fxch st(1)
            fmulp st(1), st(0)
            jmp L0041ed94
    L0041ed61:
            test dword ptr [esi + 0x12d0], 0x100000
            je L0041ed77
            mov dword ptr [esp + 0x10], 0
            jmp L0041ed9a
    L0041ed77:
            fld dword ptr [esi + 0x4a4]
            fdiv dword ptr [esi + 0x4b8]
            mov eax, dword ptr [gFrame_period]
            mov dword ptr [esp + 0x1c], ebp
            mov dword ptr [esp + 0x18], eax
            fimul dword ptr [esp + 0x18]
    L0041ed94:
            fchs
            fstp dword ptr [esp + 0x10]
    L0041ed9a:
            cmp dword ptr [gPed_676914], ebp
            je L0041edb5
            call ARGetReplayDirection
            test eax, eax
            jge L0041edb5
            fld dword ptr [esp + 0x10]
            fchs
            fstp dword ptr [esp + 0x10]
    L0041edb5:
            mov edi, dword ptr [esp + 0x10]
    L0041edb9:
            mov ecx, dword ptr [esi + 0x450]
            push edi
            call ControlBoundFunkGroovePlus
            mov ecx, dword ptr [esi + 0x454]
            fstp st(0)
            push edi
            call ControlBoundFunkGroovePlus
            mov ecx, dword ptr [esi + 0x458]
            fstp st(0)
            push edi
            call ControlBoundFunkGroovePlus
            mov ecx, dword ptr [esi + 0x45c]
            fstp st(0)
            push edi
            call ControlBoundFunkGroovePlus
            fstp st(0)
    L0041edf1:
            cmp dword ptr [gPed_676914], ebp
            jne L0041f0df
            cmp dword ptr [esi + 0xc], 8
            jne L0041f0e7
            mov ecx, dword ptr [esi + 8]
            fld dword ptr [ecx + 4]
            fcomp dword ptr [gFloat_005897c4]
            fnstsw ax
            test ah, 1
            je L0041f0e7
            fld dword ptr [ecx + 8]
            fmul dword ptr [gFloat_005897d0]
            fld dword ptr [ecx + 0x74]
            fld dword ptr [ecx + 0xc]
            fxch st(2)
            fsub qword ptr [gMatchDouble_005898d8]
            fld dword ptr [ecx + 0x10]
            fxch st(2)
            fabs
            fxch st(1)
            fmul qword ptr [gDouble_00589638]
            fld st(1)
            fxch st(4)
            fmul dword ptr [gFloat_005897d0]
            fxch st(3)
            fmul dword ptr [gFloat_005897d0]
            fld dword ptr [ecx + 0x78]
            fld dword ptr [ecx + 0x7c]
            fxch st(3)
            fmulp st(6), st(0)
            mov edx, dword ptr [gLast_cunning_stunt]
            fabs
            fstp dword ptr [esp + 0x3c]
            fxch st(4)
            fstp st(2)
            fld st(1)
            fld dword ptr [esp + 0x3c]
            fxch st(1)
            fcomp dword ptr [gMatchFloat_005898f0]
            fxch st(3)
            fsub qword ptr [gMatchDouble_005898e0]
            fxch st(4)
            fsub qword ptr [gMatchDouble_005898e8]
            fxch st(4)
            fmul qword ptr [gDouble_00589638]
            fxch st(4)
            fmul qword ptr [gDouble_00589638]
            fxch st(4)
            fmulp st(3), st(0)
            fnstsw ax
            fabs
            fst dword ptr [esp + 0x3c]
            fxch st(3)
            fmulp st(3), st(0)
            fxch st(2)
            fstp dword ptr [esp + 0x3c]
            test ah, 0x41
            je L0041eedd
            fcomp dword ptr [gMatchFloat_005898f4]
            fnstsw ax
            test ah, 0x41
            je L0041eedf
            fld dword ptr [esp + 0x3c]
            fcomp dword ptr [gMatchFloat_005898f8]
            fnstsw ax
            test ah, 0x41
            jne L0041ef75
            jmp L0041eedf
    L0041eedd:
            fstp st(0)
    L0041eedf:
            mov edi, dword ptr [esp + 0x40]
            mov eax, edi
            sub eax, edx
            cmp eax, 0x2710
            jbe L0041ef79
            mov edx, dword ptr [gWild_start]
            cmp edx, ebp
            fstp st(0)
            je L0041ef6a
            mov ecx, dword ptr [ecx + 0x258]
            cmp ecx, ebp
            je L0041ef1b
            fld dword ptr [ecx + 0x88]
            fcomp qword ptr [gZero]
            fnstsw ax
            test ah, 0x40
            je L0041ef6a
    L0041ef1b:
            mov ecx, edi
            sub ecx, edx
            cmp ecx, 0x1f4
            jb L0041f0e7
            mov ecx, 0x12
            call DoFancyHeadup
            mov edx, dword ptr [gProgram_state+0x20]
            mov ecx, dword ptr [edx*4 + gCunning_stunt_bonus]
            call EarnCredits
            mov dword ptr [gLast_cunning_stunt], edi
            mov dword ptr [gOn_me_wheels_start], ebp
            mov dword ptr [gQuite_wild_start], ebp
            mov dword ptr [gQuite_wild_end], ebp
            mov dword ptr [gWoz_upside_down_at_all], ebp
            jmp L0041f0e7
    L0041ef6a:
            mov dword ptr [gWild_start], edi
            jmp L0041f0e7
    L0041ef75:
            mov edi, dword ptr [esp + 0x40]
    L0041ef79:
            fcomp dword ptr [gMatchFloat_005898fc]
            mov dword ptr [gWild_start], ebp
            fnstsw ax
            test ah, 0x41
            je L0041efa1
            fld dword ptr [esp + 0x3c]
            fcomp dword ptr [gMatchFloat_00589900]
            fnstsw ax
            test ah, 0x41
            je L0041efa1
            xor eax, eax
            jmp L0041efa6
    L0041efa1:
            mov eax, 1
    L0041efa6:
            cmp dword ptr [esi + 0x12e8], 3
            jle L0041f09a
            mov eax, dword ptr [gQuite_wild_start]
            cmp eax, ebp
            jne L0041efc3
            mov eax, edi
            mov dword ptr [gQuite_wild_start], eax
    L0041efc3:
            mov ecx, dword ptr [gQuite_wild_end]
            cmp ecx, ebp
            je L0041f080
            mov ebx, edi
            sub ebx, edx
            cmp ebx, 0x2710
            jbe L0041f080
            mov edx, eax
            sub edx, ecx
            cmp edx, 0x7d0
            jb L0041f080
            mov edx, dword ptr [gWoz_upside_down_at_all]
            cmp edx, ecx
            jb L0041f080
            cmp edx, eax
            ja L0041f080
            mov ecx, dword ptr [gOn_me_wheels_start]
            cmp ecx, ebp
            jne L0041f028
            mov edx, edi
            sub edx, eax
            cmp edx, 0x12c
            jae L0041f080
            cmp ecx, ebp
            jne L0041f028
            mov dword ptr [gOn_me_wheels_start], edi
            jmp L0041f0e7
    L0041f028:
            sub edi, ecx
            cmp edi, 0x1f4
            jbe L0041f0e7
            mov eax, dword ptr [esi + 8]
            mov eax, dword ptr [eax + 0x258]
            cmp eax, ebp
            je L0041f05a
            fld dword ptr [eax + 0x88]
            fcomp qword ptr [gZero]
            fnstsw ax
            test ah, 0x40
            je L0041f0e7
    L0041f05a:
            mov ecx, 0x12
            call DoFancyHeadup
            mov ecx, dword ptr [gProgram_state+0x20]
            mov ecx, dword ptr [ecx*4 + gCunning_stunt_bonus]
            call EarnCredits
            call PDGetTotalTime
            mov dword ptr [gLast_cunning_stunt], eax
    L0041f080:
            mov dword ptr [gQuite_wild_start], ebp
            mov dword ptr [gQuite_wild_end], ebp
            mov dword ptr [gOn_me_wheels_start], ebp
            mov dword ptr [gWoz_upside_down_at_all], ebp
            jmp L0041f0e7
    L0041f09a:
            mov dword ptr [gOn_me_wheels_start], ebp
            mov ecx, dword ptr [esi + 0x12e8]
            cmp ecx, ebp
            jne L0041f0d7
            cmp eax, ebp
            je L0041f0d7
            cmp dword ptr [gQuite_wild_end], ebp
            jne L0041f0bc
            mov dword ptr [gQuite_wild_end], edi
    L0041f0bc:
            mov edx, dword ptr [esi + 0x10]
            fld dword ptr [edx + 0x3c]
            fcomp dword ptr [gMatchFloat_00589904]
            fnstsw ax
            test ah, 1
            je L0041f0e7
            mov dword ptr [gWoz_upside_down_at_all], edi
            jmp L0041f0e7
    L0041f0d7:
            mov dword ptr [gQuite_wild_start], edi
            jmp L0041f0e7
    L0041f0df:
            mov ecx, dword ptr [esi + 8]
            call MungeSpecialVolume
    L0041f0e7:
            mov eax, dword ptr [esp + 0x38]
            mov ecx, dword ptr [gNum_active_cars]
            inc eax
            cmp eax, ecx
            mov dword ptr [esp + 0x38], eax
            jl L0041e9d6
    L0041f0fe:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x38
            ret
            nop
            nop
            nop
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

// FUNCTION: CARMA2_HW 0x0041f280
intptr_t C2_HOOK_CDECL TurnOffNonGroovers(br_actor* pActor, void* pData) {
    tUser_crush_data *crush_data = pActor->user;

    if (crush_data != NULL && crush_data->groove == NULL) {
        pActor->type = BR_ACTOR_NONE;
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x0041f110
#ifdef __DREAMCAST__
/* Rivals in front of the camera nearer than pCar (pD2: its squared distance). With the
 * whole grid in view every rival was within the full-detail distance. */
static int DCRivalsNearer(const tCar_spec* pCar, float pD2) {
    const br_vector3* cam = (const br_vector3*)gCamera_to_world.m[3];
    int k, n = 0;

    for (k = 0; k < gNum_active_cars; k++) {
        const tCar_spec* o = gActive_car_list[k];
        const br_vector3* p;

        if (o == NULL || o == pCar || o == &gProgram_state.current_car || o->driver <= eDriver_oppo - 1
            || o->car_master_actor->render_style == BR_RSTYLE_NONE) {
            continue;
        }
        p = &o->car_master_actor->t.t.translate.t;
        /* the camera looks down its -z */
        if ((p->v[0] - cam->v[0]) * gCamera_to_world.m[2][0] + (p->v[1] - cam->v[1]) * gCamera_to_world.m[2][1]
                + (p->v[2] - cam->v[2]) * gCamera_to_world.m[2][2] < 0.0f
            && Vector3DistanceSquared(p, cam) < pD2) {
            n++;
        }
    }
    return n;
}
#endif

void C2_HOOK_FASTCALL DoLODCarModels(void) {
    int i;
    int j;
    tCar_spec* car;
    float level;
    float factor;

    C2_HOOK_BUG_ON(CARPOCALYPSE2_ASIZE(gCar_simplification_factor) != 2);
    C2_HOOK_BUG_ON(CARPOCALYPSE2_ASIZE(gCar_simplification_factor[0]) != 5);

    for (i = 0; i < gNum_active_cars; i++) {
        car = gActive_car_list[i];
        if (car != NULL && car->driver > eDriver_oppo - 1 && car->car_master_actor->render_style != BR_RSTYLE_NONE) {
            level = Vector3DistanceSquared(&car->car_master_actor->t.t.translate.t, (br_vector3*)gCamera_to_world.m[3]);
#ifdef __DREAMCAST__
            {
                extern float gDCAutoMult; /* graphics.c: 2 with CPU to spare, down to 1 when over budget */

                factor = gCar_simplification_factor[gGraf_spec_index][gCar_simplification_level];
                if (car != &gProgram_state.current_car) {
                    /* rivals take their simpler model nearer than the original (~20 units): ~14 with CPU
                     * to spare, ~10 when over budget; nearer than that looked bad */
                    factor *= gDCAutoMult > 1.0f ? 0.25f * gDCAutoMult : 0.25f;
                    if (DCRivalsNearer(car, level) >= (gDCAutoMult > 1.5f ? 5 : gDCAutoMult > 1.1f ? 4 : 3)) {
                        factor = 0.0f; /* simpler model (44-164 faces against 600-870): only the nearest rivals in view keep full detail */
                    }
                }
            }
#else
            factor = gCar_simplification_factor[gGraf_spec_index][gCar_simplification_level];
#endif
            if (!(factor >= gFloat_00589848)) {
                level = BR_SCALAR_MAX;
            } else {
                level /= factor;
            }
            for (j = car->count_detail_levels - 1; j > 0; j--) {
                if (level > car->detail_levels[j]) {
                    break;
                }
            }
            if (j > 0) {
                int variant;

                variant = j;
                DRActorEnumRecurse(car->car_model_actor, SwitchCarModel, &variant);
                car->field_0xe18 = variant;
            } else if (!gAction_replay_mode && car->use_shell_model && car->shell_model != NULL) {
                DRActorEnumRecurse(car->car_model_actor, TurnOffNonGroovers, NULL);
                car->car_model_actor->type = BR_ACTOR_MODEL;
                car->car_model_actor->model = car->shell_model;
            }
        }
    }
}

// FUNCTION: CARMA2_HW 0x0041f2a0
void C2_HOOK_FASTCALL DoComplexCarModels(void) {
    int i;
    tCar_spec* car;

    for (i = 0; i < gNum_active_cars; i++) {
        car = gActive_car_list[i];
        if (car != NULL && car->driver > 5) {
            SwitchCarModels(car, 0);
        }
    }
}

// FUNCTION: CARMA2_HW 0x0041f300
void C2_HOOK_FASTCALL ResetCarScreens(void) {
    int i;
    int j;

    for (i = 0; i <= 3; i++) {
        int count = (i == 0) ? 1 : GetCarCount(i);
        for (j = 0; j < count; j++) {
            tCar_spec* spec = (i == 0) ? &gProgram_state.current_car : GetCarSpec(i, j);
            spec->collision_info->last_special_volume = NULL;
        }
    }
    MungeCarGraphics(gFrame_period);
}

// FUNCTION: CARMA2_HW 0x0040f760
void C2_HOOK_FASTCALL CameraBugFix(tCar_spec* c, tU32 pTime) {
    if (gAction_replay_mode
            && (gAction_replay_camera_mode == kActionReplayCameraMode_ActionTracking || gAction_replay_camera_mode == kActionReplayCameraMode_Panning)
            && gPed_actor != NULL
            && !gProgram_state.cockpit_on) {
        IncidentCam(c, pTime);
    }
}

void C2_HOOK_FASTCALL SetTextureBits(tCar_spec* pCar) {

    pCar->field_0x18cc = 0;
    if (pCar->keys.brake || (pCar->brake_force != gFlyCarZero && fabs(pCar->collision_info->velocity_car_space.v[2]) > 7.2463765e-05)) {
        pCar->field_0x18cc |= 0x4;
    }
    if (pCar->gear < 0 || (!(pCar != NULL && pCar->driver == eDriver_local_human) && pCar->collision_info->velocity_car_space.v[2] > gFlyCarZero)) {
        pCar->field_0x18cc |= 0x8;
    }
}

// FUNCTION: CARMA2_HW 0x0041e5a0
void C2_NAKED C2_HOOK_FASTCALL MungeSomeOtherCarGraphics(void) {
#ifndef CARPOCALYPSE2_MATCHING
    int i;

    for (i = 0; i < gNum_active_cars; i++) {
        tCar_spec* car;

        car = gActive_car_list[i];
        if (car->car_master_actor->render_style != BR_RSTYLE_NONE && !gAction_replay_mode) {
            SetTextureBits(car);
        }
    }
#else
    __asm {
            mov eax, dword ptr [gNum_active_cars]
            push ebp
            push esi
            xor ebp, ebp
            xor esi, esi
            cmp eax, ebp
            jle L0041e65a
            push edi
            push ebx
            mov edx, offset gActive_car_list
            mov ebx, 4
            mov edi, 8
    L0041e5c4:
            mov ecx, dword ptr [edx]
            mov eax, dword ptr [ecx + 0x10]
            cmp byte ptr [eax + 0x20], 1
            je L0041e648
            cmp dword ptr [gPed_676914], ebp
            jne L0041e648
            mov eax, dword ptr [ecx + 0x12d0]
            mov dword ptr [ecx + 0x18cc], ebp
            test eax, 0x100000
            jne L0041e615
            fld dword ptr [ecx + 0x12c0]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x40
            jne L0041e61b
            mov eax, dword ptr [ecx + 8]
            fld dword ptr [eax + 0x1b0]
            fabs
            fcomp qword ptr [gMatchDouble_00589890]
            fnstsw ax
            test ah, 0x41
            jne L0041e61b
    L0041e615:
            mov dword ptr [ecx + 0x18cc], ebx
    L0041e61b:
            cmp dword ptr [ecx + 0x135c], ebp
            jl L0041e642
            cmp ecx, ebp
            je L0041e62c
            cmp dword ptr [ecx + 0xc], edi
            je L0041e648
    L0041e62c:
            mov eax, dword ptr [ecx + 8]
            fld dword ptr [eax + 0x1b0]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x41
            jne L0041e648
    L0041e642:
            or dword ptr [ecx + 0x18cc], edi
    L0041e648:
            mov eax, dword ptr [gNum_active_cars]
            inc esi
            add edx, ebx
            cmp esi, eax
            jl L0041e5c4
            pop ebx
            pop edi
    L0041e65a:
            pop esi
            pop ebp
            ret
            nop
            nop
            nop
    }
#endif
}

// FUNCTION: CARMA2_HW 0x00413780
void C2_HOOK_FASTCALL GetAverageGridPosition(tRace_info* pThe_race) {
    int i;
    br_scalar total_cars;
    tCar_spec* car;

    total_cars = 0.0f;
    BrVector3SetFloat(&gAverage_grid_position, 0.0f, 0.0f, 0.0f);
    if (pThe_race->number_of_racers <= 2) {
        BrVector3Copy(&gAverage_grid_position, &gProgram_state.current_car.pos);
    } else {
        for (i = 0; i < pThe_race->number_of_racers; i++) {
            car = pThe_race->opponent_list[i].car_spec;
            BrVector3Accumulate(&gAverage_grid_position, &car->pos);
            total_cars += 1.0f;
        }
        gAverage_grid_position.v[0] /= total_cars;
        gAverage_grid_position.v[1] /= total_cars;
        gAverage_grid_position.v[2] /= total_cars;
    }
}

// FUNCTION: CARMA2_HW 0x00413860
void C2_NAKED C2_HOOK_FASTCALL PickActionReplayManualCameraTarget(int pCursor_x, int pCursor_y, float pArg3) {
#ifndef CARPOCALYPSE2_MATCHING
    br_actor* camera_actor;
    br_camera* camera_data;
    br_vector3 ray_direction;
    br_vector3 face_normal;
    br_material* face_material;
    br_actor* face_actor;
    float horizontal_offset;
    float vertical_offset;
    br_vector3* camera_position;
    tCar_spec* nearest_car;
    tPedestrian* nearest_pedestrian;
    br_actor* nearest_character_actor;
    tPedestrian* pedestrian;
    int category;
    int car_count;
    int car_index;
    int pedestrian_index;

    camera_actor = gCamera;
    camera_data = (br_camera*)camera_actor->type_data;
    if (gAction_replay_camera_mode != kActionReplayCameraMode_Manual || pArg3 != 0.0f) {
        return;
    }
    ray_direction.v[0] = -camera_actor->t.t.mat.m[2][0] * camera_data->yon_z;
    ray_direction.v[1] = -camera_actor->t.t.mat.m[2][1] * camera_data->yon_z;
    ray_direction.v[2] = -camera_actor->t.t.mat.m[2][2] * camera_data->yon_z;
    vertical_offset = (float)((240 - pCursor_y) * gManualCameraPickScreenScale
        * tan((camera_data->field_of_view >> 1) * gBrAngleToRadiansScale) * camera_data->yon_z);
    pArg3 = (float)(tan((camera_data->field_of_view >> 1) * gBrAngleToRadiansScale) * camera_data->yon_z);
    horizontal_offset = (float)((pCursor_x - 320) * gManualCameraPickScreenScale * pArg3);
    ray_direction.v[0] = camera_actor->t.t.mat.m[0][0] * horizontal_offset
        + (camera_actor->t.t.mat.m[1][0] * vertical_offset + ray_direction.v[0]);
    ray_direction.v[1] = camera_actor->t.t.mat.m[0][1] * horizontal_offset
        + (camera_actor->t.t.mat.m[1][1] * vertical_offset + ray_direction.v[1]);
    ray_direction.v[2] = camera_actor->t.t.mat.m[0][2] * horizontal_offset
        + (camera_actor->t.t.mat.m[1][2] * vertical_offset + ray_direction.v[2]);

    ActorFindFace(&camera_actor->t.t.translate.t, &ray_direction, gTrack_actor, &face_normal, &pArg3, &face_material, &face_actor);
    if (pArg3 < gFLOAT_00589440) {
        ray_direction.v[0] *= pArg3;
        ray_direction.v[1] *= pArg3;
        ray_direction.v[2] *= pArg3;
    }
    camera_position = &gCamera->t.t.translate.t;
    gAction_replay_manual_camera_target_position.v[0] = gCamera->t.t.translate.t.v[0] + ray_direction.v[0];
    gAction_replay_manual_camera_target_position.v[1] = gCamera->t.t.translate.t.v[1] + ray_direction.v[1];
    gAction_replay_manual_camera_target_position.v[2] = gCamera->t.t.translate.t.v[2] + ray_direction.v[2];
    gAction_replay_manual_camera_target_type = 1;
    pArg3 = gFLOAT_00589440;
    nearest_car = NULL;
    category = 0;
    do {
        car_count = category == eVehicle_self ? 1 : GetCarCount(category);
        car_index = 0;
        if (car_count > 0) {
            do {
                tCar_spec* car;
                br_vector3 local_origin;
                br_vector3 local_direction;
                br_vector3 local_end;
                br_vector3 hit_point;

                car = category == eVehicle_self ? &gProgram_state.current_car : GetCarSpec(category, car_index);
                DrMatrix34ApplyLPInverse(&local_origin, camera_position, &car->car_master_actor->t.t.mat);
                BrMatrix34TApplyV(&local_direction, &ray_direction, &car->car_master_actor->t.t.mat);
                BrVector3Add(&local_end, &local_origin, &local_direction);
                LineBoxColl(&local_origin, &local_end, &car->collision_info->bb2, &hit_point, &pArg3);
                if (pArg3 < gFLOAT_00589440) {
                    ray_direction.v[0] *= pArg3;
                    ray_direction.v[1] *= pArg3;
                    ray_direction.v[2] *= pArg3;
                    pArg3 = gFLOAT_00589440;
                    nearest_car = car;
                }
                car_index++;
            } while (car_index < car_count);
        }
        category++;
    } while (category < 5);
    gAction_replay_manual_camera_target_car = nearest_car;
    if (nearest_car != NULL) {
        gAction_replay_manual_camera_target_type = 2;
    }

    nearest_pedestrian = NULL;
    nearest_character_actor = NULL;
    pedestrian = gPedestrian_array;
    pedestrian_index = 0;
    if (gPed_count > 0) {
        do {
            if ((pedestrian->flags & 1) != 0) {
                br_actor* character_actor;
                br_vector3 local_origin;
                br_vector3 local_direction;
                br_vector3 local_end;
                br_vector3 hit_point;

                character_actor = GetCharacterActorPtr(pedestrian->character);
                DrMatrix34ApplyLPInverse(&local_origin, camera_position, &character_actor->t.t.mat);
                BrMatrix34TApplyV(&local_direction, &ray_direction, &character_actor->t.t.mat);
                BrVector3Add(&local_end, &local_origin, &local_direction);
                LineBoxColl(&local_origin, &local_end, &pedestrian->character->personality->bb, &hit_point, &pArg3);
                if (pArg3 < gFLOAT_00589440) {
                    ray_direction.v[0] *= pArg3;
                    ray_direction.v[1] *= pArg3;
                    ray_direction.v[2] *= pArg3;
                    pArg3 = gFLOAT_00589440;
                    nearest_pedestrian = pedestrian;
                    nearest_character_actor = character_actor;
                }
            }
            pedestrian_index++;
            pedestrian++;
        } while (pedestrian_index < gPed_count);
    }
    gAction_replay_manual_camera_target_pedestrian = nearest_pedestrian;
    if (nearest_pedestrian != NULL) {
        gAction_replay_manual_camera_target_type = 3;
        gAction_replay_manual_camera_target_character_actor = nearest_character_actor;
    }
#else
    __asm {
            mov eax, dword ptr [gCamera]
            sub esp, 0x5c
            push ebx
            push ebp
            push esi
            mov esi, dword ptr [eax + 0x5c]
            push edi
            mov edi, dword ptr [gAction_replay_camera_mode]
            cmp edi, 3
            jne L00413cb4
            mov ebx, dword ptr [esp + 0x70]
            xor edi, edi
            cmp ebx, edi
            jne L00413cb4
            fld dword ptr [eax + 0x44]
            fld dword ptr [esi + 0xc]
            fchs
            fmulp st(1), st(0)
            mov ebx, 0xf0
            sub ebx, edx
            fstp dword ptr [esp + 0x24]
            fld dword ptr [eax + 0x48]
            fld dword ptr [esi + 0xc]
            fchs
            fmulp st(1), st(0)
            mov dword ptr [esp + 0x70], ebx
            fild dword ptr [esp + 0x70]
            fxch st(1)
            fstp dword ptr [esp + 0x28]
            fld dword ptr [eax + 0x4c]
            fld dword ptr [esi + 0xc]
            fchs
            fmulp st(1), st(0)
            fxch st(1)
            fmul qword ptr [gManualCameraPickScreenScale]
            fxch st(1)
            fstp dword ptr [esp + 0x2c]
            mov dx, word ptr [esi + 6]
            shr dx, 1
            and edx, 0xffff
            mov dword ptr [esp + 0x70], edx
            fild dword ptr [esp + 0x70]
            fmul qword ptr [gBrAngleToRadiansScale]
            fld dword ptr [eax + 0x38]
            fld st(1)
            fptan
            fxch st(1)
            fmul dword ptr [esi + 0xc]
            fxch st(1)
            fxch st(3)
            fxch st(2)
            fxch st(1)
            fxch st(3)
            fstp st(0)
            fxch st(2)
            fst dword ptr [esp + 0x70]
            fxch st(3)
            fmulp st(3), st(0)
            fxch st(2)
            fstp st(2)
            fmul st(0), st(1)
            fadd dword ptr [esp + 0x24]
            fstp dword ptr [esp + 0x24]
            fld dword ptr [eax + 0x3c]
            fmul st(0), st(1)
            fadd dword ptr [esp + 0x28]
            fstp dword ptr [esp + 0x28]
            fld dword ptr [eax + 0x40]
            fmul st(0), st(1)
            fadd dword ptr [esp + 0x2c]
            add ecx, 0xfffffec0
            fstp dword ptr [esp + 0x2c]
            mov dx, word ptr [esi + 6]
            shr dx, 1
            and edx, 0xffff
            fstp st(0)
            mov dword ptr [esp + 0x70], edx
            lea edx, [esp + 0x18]
            fld dword ptr [esi + 0xc]
            fild dword ptr [esp + 0x70]
            mov dword ptr [esp + 0x70], ecx
            lea ecx, [esp + 0x20]
            push edx
            lea edx, [esp + 0x74]
            fmul qword ptr [gBrAngleToRadiansScale]
            push ecx
            lea esi, [esp + 0x5c]
            push edx
            mov edx, dword ptr [gTrack_actor]
            fld st(0)
            fptan
            push esi
            push edx
            lea ecx, [eax + 0x50]
            lea edx, [esp + 0x38]
            fild dword ptr [esp + 0x84]
            fxch st(4)
            fmulp st(2), st(0)
            fxch st(3)
            fmul qword ptr [gManualCameraPickScreenScale]
            fld dword ptr [eax + 0x2c]
            fxch st(2)
            fst dword ptr [esp + 0x84]
            fxch st(1)
            fmulp st(1), st(0)
            fxch st(3)
            fstp st(0)
            fxch st(2)
            fstp st(1)
            fxch st(1)
            fmul st(0), st(1)
            fadd dword ptr [esp + 0x38]
            fstp dword ptr [esp + 0x38]
            fld dword ptr [eax + 0x30]
            fmul st(0), st(1)
            fadd dword ptr [esp + 0x3c]
            fstp dword ptr [esp + 0x3c]
            fld dword ptr [eax + 0x34]
            fmul st(0), st(1)
            fadd dword ptr [esp + 0x40]
            fstp dword ptr [esp + 0x40]
            fstp st(0)
            call ActorFindFace
            fld dword ptr [esp + 0x70]
            fcomp dword ptr [gFLOAT_00589440]
            fnstsw ax
            test ah, 1
            je L00413a1d
            fld dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x2c]
            fxch st(2)
            fmul dword ptr [esp + 0x70]
            fxch st(1)
            fmul dword ptr [esp + 0x70]
            fxch st(2)
            fmul dword ptr [esp + 0x70]
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fxch st(1)
            fstp dword ptr [esp + 0x28]
            fstp dword ptr [esp + 0x2c]
    L00413a1d:
            mov ecx, dword ptr [gCamera]
            mov dword ptr [esp + 0x10], edi
            fld dword ptr [esp + 0x24]
            fadd dword ptr [ecx + 0x50]
            fld dword ptr [gFLOAT_00589440]
            fxch st(1)
            lea eax, [ecx + 0x50]
            mov dword ptr [esp + 0x14], eax
            fstp dword ptr [gAction_replay_manual_camera_target_position]
            fld dword ptr [ecx + 0x54]
            fadd dword ptr [esp + 0x28]
            fstp dword ptr [gAction_replay_manual_camera_target_position+0x4]
            fld dword ptr [ecx + 0x58]
            fadd dword ptr [esp + 0x2c]
            fxch st(1)
            fstp dword ptr [esp + 0x70]
            mov dword ptr [gAction_replay_manual_camera_target_type], 1
            fstp dword ptr [gAction_replay_manual_camera_target_position+0x8]
    L00413a6d:
            test edi, edi
            jne L00413a78
            mov ebp, 1
            jmp L00413a81
    L00413a78:
            mov ecx, edi
            call GetCarCount
            mov ebp, eax
    L00413a81:
            xor ebx, ebx
            test ebp, ebp
            jle L00413b64
    L00413a8b:
            test edi, edi
            jne L00413a96
            mov esi, offset gProgram_state+0xac
            jmp L00413aa1
    L00413a96:
            mov edx, ebx
            mov ecx, edi
            call GetCarSpec
            mov esi, eax
    L00413aa1:
            mov eax, dword ptr [esi + 0x10]
            mov edx, dword ptr [esp + 0x14]
            add eax, 0x2c
            lea ecx, [esp + 0x30]
            push eax
            call DrMatrix34ApplyLPInverse
            mov ecx, dword ptr [esi + 0x10]
            lea edx, [esp + 0x24]
            add ecx, 0x2c
            lea eax, [esp + 0x3c]
            push ecx
            push edx
            push eax
            call BrMatrix34TApplyV
            fld dword ptr [esp + 0x48]
            fadd dword ptr [esp + 0x3c]
            add esp, 0xc
            lea ecx, [esp + 0x70]
            lea edx, [esp + 0x60]
            push ecx
            push edx
            fstp dword ptr [esp + 0x50]
            fld dword ptr [esp + 0x48]
            fadd dword ptr [esp + 0x3c]
            lea edx, [esp + 0x50]
            lea ecx, [esp + 0x38]
            fstp dword ptr [esp + 0x54]
            fld dword ptr [esp + 0x4c]
            fadd dword ptr [esp + 0x40]
            fstp dword ptr [esp + 0x58]
            mov eax, dword ptr [esi + 8]
            add eax, 0x3c
            push eax
            call LineBoxColl
            fld dword ptr [esp + 0x70]
            fcomp dword ptr [gFLOAT_00589440]
            fnstsw ax
            test ah, 1
            je L00413b5b
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x24]
            fmul dword ptr [esp + 0x70]
            fld dword ptr [gFLOAT_00589440]
            fxch st(3)
            fmul dword ptr [esp + 0x70]
            fxch st(2)
            fmul dword ptr [esp + 0x70]
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fxch st(1)
            fstp dword ptr [esp + 0x28]
            fstp dword ptr [esp + 0x2c]
            fstp dword ptr [esp + 0x70]
            mov dword ptr [esp + 0x10], esi
    L00413b5b:
            inc ebx
            cmp ebx, ebp
            jl L00413a8b
    L00413b64:
            inc edi
            cmp edi, 5
            jl L00413a6d
            mov eax, dword ptr [esp + 0x10]
            test eax, eax
            mov dword ptr [gAction_replay_manual_camera_target_car], eax
            je L00413b85
            mov dword ptr [gAction_replay_manual_camera_target_type], 2
    L00413b85:
            mov ecx, dword ptr [gCamera]
            mov ebp, dword ptr [gPedestrian_array]
            add ecx, 0x50
            xor eax, eax
            mov dword ptr [esp + 0x1c], ecx
            mov ecx, dword ptr [gPed_count]
            test ecx, ecx
            mov dword ptr [esp + 0x14], eax
            mov dword ptr [esp + 0x10], eax
            jle L00413c98
    L00413bb0:
            test byte ptr [ebp + 8], 1
            je L00413c7a
            mov esi, dword ptr [ebp]
            mov ecx, esi
            call GetCharacterActorPtr
            mov edx, dword ptr [esp + 0x1c]
            mov esi, dword ptr [esi]
            mov ebx, eax
            lea ecx, [esp + 0x30]
            lea edi, [ebx + 0x2c]
            push edi
            call DrMatrix34ApplyLPInverse
            lea edx, [esp + 0x24]
            lea eax, [esp + 0x48]
            push edi
            push edx
            push eax
            call BrMatrix34TApplyV
            fld dword ptr [esp + 0x54]
            fadd dword ptr [esp + 0x3c]
            add esp, 0xc
            lea ecx, [esp + 0x70]
            lea edx, [esp + 0x60]
            add esi, 0x34
            push ecx
            push edx
            fstp dword ptr [esp + 0x44]
            fld dword ptr [esp + 0x54]
            fadd dword ptr [esp + 0x3c]
            push esi
            lea edx, [esp + 0x48]
            lea ecx, [esp + 0x3c]
            fstp dword ptr [esp + 0x4c]
            fld dword ptr [esp + 0x5c]
            fadd dword ptr [esp + 0x44]
            fstp dword ptr [esp + 0x50]
            call LineBoxColl
            fld dword ptr [esp + 0x70]
            fcomp dword ptr [gFLOAT_00589440]
            fnstsw ax
            test ah, 1
            je L00413c7a
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x24]
            fmul dword ptr [esp + 0x70]
            fld dword ptr [gFLOAT_00589440]
            fxch st(3)
            fmul dword ptr [esp + 0x70]
            fxch st(2)
            fmul dword ptr [esp + 0x70]
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fxch st(1)
            fstp dword ptr [esp + 0x28]
            fstp dword ptr [esp + 0x2c]
            fstp dword ptr [esp + 0x70]
            mov dword ptr [esp + 0x14], ebp
            mov dword ptr [esp + 0x18], ebx
    L00413c7a:
            mov eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [gPed_count]
            inc eax
            add ebp, 0x54
            cmp eax, ecx
            mov dword ptr [esp + 0x10], eax
            jl L00413bb0
            mov eax, dword ptr [esp + 0x14]
    L00413c98:
            test eax, eax
            mov dword ptr [gAction_replay_manual_camera_target_pedestrian], eax
            je L00413cb4
            mov eax, dword ptr [esp + 0x18]
            mov dword ptr [gAction_replay_manual_camera_target_type], 3
            mov dword ptr [gAction_replay_manual_camera_target_character_actor], eax
    L00413cb4:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x5c
            ret 4
            nop
            nop
    }
#endif
}

// FUNCTION: CARMA2_HW 0x00420880
int C2_HOOK_FASTCALL GetPrecalculatedFacesUnderCar(tCar_spec* pCar, tFace_ref** pFace_refs) {
    if (pCar->collision_info->box_face_ref != gFace_num__car) {
        if (pCar->collision_info->box_face_ref != gFace_num__car - 1 || pCar->collision_info->box_face_start <= gFace_count) {
            return 0;
        }
    }
    *pFace_refs = &gFace_list__car[pCar->collision_info->box_face_start];
    return pCar->collision_info->box_face_end - pCar->collision_info->box_face_start;
}

void C2_HOOK_FASTCALL FUN_0041deb0(tCar_spec* pCar, const br_vector3* pPosition, const br_vector3* pImpulse, tCar_spec* pOtherCar, undefined4 pArg5, const br_vector3* pPoints, undefined4 pArg7);
void C2_HOOK_FASTCALL FUN_0045c910(tCar_spec* pCar, const br_vector3* pPoint, br_vector3* pForce, float pImpulse);
void C2_HOOK_FASTCALL CreateSparks(const br_vector3* pPosition, br_vector3* pVelocity, const br_vector3* pForce, br_scalar pStrength, tCar_spec* pCar);
void C2_HOOK_FASTCALL CreateSparkShower(br_vector3* pPosition, br_vector3* pVelocity, br_vector3* pForce, tNon_car_spec* pOwner1, tNon_car_spec* pOwner2);

// Bashable-track-object table indexed by the two digits of a "&NN" actor
// identifier; a non-NULL entry marks the actor as a bashable object.
// GLOBAL: CARMA2_HW 0x006b9c60
tSmashable_item_spec* gSmashable_triggers_by_identifier[100];

#pragma inline_depth(0)

// FUNCTION: CARMA2_HW 0x0041c1b0
int C2_NAKED C2_HOOK_FASTCALL ProcessForcesCallback(tCollision_contact* pContacts, float* pImpulses, int pCount) {
#ifndef CARPOCALYPSE2_MATCHING
    int i;
    int k;
    int num_impacts;
    int* smash_index;
    union {
        int smash_indices[20];
        unsigned char flags[80];
    } smash_buffer;
    br_scalar max_impulse;
    tFace_ref* face;
    tPhysics_object* object1;
    tPhysics_object* object2;
    tPhysics_object* object;
    br_actor* actor;
    br_vector3 scaled_normal;
    br_vector3 contact_offset;
    br_vector3 pair_point;
    br_vector3 pair_world_velocity;
    br_scalar pair_impulse;
    br_scalar pair_result;
    br_vector3 point;
    br_vector3 world_normal;
    br_scalar result;
    br_vector3 point1;
    br_vector3 point2;
    br_vector3 force1;
    br_vector3 force2;
    br_vector3 chain1[4];
    br_vector3 chain2[4];
    br_vector3 world_force;
    br_vector3 world_point;
    br_vector3 zero_velocity;
    br_vector3 recoil;
    float impulse;
    int j;
    br_scalar sparkiness;
    int chain_count;
    int effects;
    int material;
    int volume;
    br_vector3 velocity;
    br_vector3 world_velocity;
    // GLOBAL: CARMA2_HW 0x00679400
    static tS3_sound_tag scrape_tag;
    // GLOBAL: CARMA2_HW 0x00679404
    static tS3_volume last_scrape_vol;

    num_impacts = 0;
    max_impulse = -1.f;
    smash_index = smash_buffer.smash_indices;
    for (i = 0; i < pCount; i++) {
        if (pImpulses[i] <= 0.02f) {
            continue;
        }
        if (pContacts[i].object2 != NULL) {
            goto pair_path;
        }
        face = (tFace_ref*)pContacts[i].field_0xc;
        if (face == NULL) {
            goto pair_path;
        }
        if (face->material != NULL
                && face->material->identifier != NULL
                && strlen(face->material->identifier) == 0xb
                && face->material->identifier[5] == '|') {
            goto track_path;
        }
        if (face->a == NULL
                || face->a->identifier == NULL) {
            goto pair_path;
        }
        if (strlen(face->a->identifier) == 0xb
                && face->a->identifier[5] == '|') {
            goto track_path;
        }
        if (((unsigned char*)face->a->identifier)[1] == 0xa3) {
            goto track_path;
        }
        goto pair_path;

track_path:
        object1 = pContacts[i].object1;
        BrVector3Scale(&scaled_normal, &pContacts[i].normal, pImpulses[i]);
        BrVector3Add(&contact_offset, &object1->cmpos, &pContacts[i].r1);
        if (pContacts[i].type != 0) {
            BrMatrix34ApplyP(&point, &contact_offset, &object1->transform_matrix);
            object = object1;
            goto smash_path;
        }
        BrVector3Copy(&point, &pContacts[i].r2);
        {
            br_scalar d;

            d = DistanceFromFaceND(&point, &face->normal, face->d);
            if (fabs(d) > 0.5) {
                goto nearest_vertex;
            }
            {
                br_vector3 projection;
                int dominant;
                int axis_a;
                int axis_b;
                br_scalar e1s, e1l, e2s, e2l, ps, pl;
                br_scalar bary_a, bary_b;
                br_vector3 abs_normal;
                br_vector3 normal;

                normal = face->normal;
                abs_normal.v[0] = fabsf(normal.v[0]);
                abs_normal.v[1] = fabsf(normal.v[1]);
                abs_normal.v[2] = fabsf(normal.v[2]);
                BrVector3Scale(&projection, &normal, -d);
                BrVector3Add(&projection, &projection, &point);
                dominant = 0;
                if (abs_normal.v[0] < abs_normal.v[1]) {
                    dominant = 1;
                }
                if (abs_normal.v[dominant] < abs_normal.v[2]) {
                    dominant = 2;
                }
                if (dominant == 0) {
                    axis_b = 2;
                    axis_a = 1;
                } else if (dominant == 1) {
                    axis_b = 2;
                    axis_a = 0;
                } else {
                    axis_b = 1;
                    axis_a = 0;
                }
                e1s = face->v[1].v[axis_a] - face->v[0].v[axis_a];
                e1l = face->v[1].v[axis_b] - face->v[0].v[axis_b];
                e2s = face->v[2].v[axis_a] - face->v[0].v[axis_a];
                e2l = face->v[2].v[axis_b] - face->v[0].v[axis_b];
                ps = projection.v[axis_a] - face->v[0].v[axis_a];
                pl = projection.v[axis_b] - face->v[0].v[axis_b];
                if (fabsf(e1l) <= 2.384185791015625e-07) {
                    bary_b = pl / e2l;
                    bary_a = (ps - bary_b * e2s) / e1s;
                } else {
                    br_scalar det;

                    det = e2s * e1l - e1s * e2l;
                    if (det == 0.0f) {
                        goto nearest_vertex;
                    }
                    bary_b = (pl * e1s - ps * e1l) / det;
                    bary_a = (pl - bary_b * e2l) / e1l;
                }
                if (bary_a >= 0.0001 && bary_b >= 0.0001 && bary_a + bary_b <= 0.999) {
                    object = object1;
                    goto smash_path;
                }
            }
nearest_vertex:
            {
                br_vector3 delta;
                br_scalar dist[3];
                int closest;
                int other1;
                int other2;

                BrVector3Sub(&delta, &point, &face->v[0]);
                dist[0] = BrVector3LengthSquared(&delta);
                BrVector3Sub(&delta, &point, &face->v[1]);
                dist[1] = BrVector3LengthSquared(&delta);
                BrVector3Sub(&delta, &point, &face->v[2]);
                dist[2] = BrVector3LengthSquared(&delta);
                if (dist[0] < dist[1] && dist[0] < dist[2]) {
                    closest = 0;
                    other1 = 1;
                    other2 = 2;
                } else if (dist[1] < dist[2]) {
                    closest = 1;
                    other1 = 0;
                    other2 = 2;
                } else {
                    closest = 2;
                    other1 = 1;
                    other2 = 0;
                }
                point.v[0] = face->v[closest].v[0] * 0.98 - (face->v[other1].v[0] + face->v[other2].v[0]) * -0.01;
                point.v[1] = face->v[closest].v[1] * 0.98 - (face->v[other1].v[1] + face->v[other2].v[1]) * -0.01;
                point.v[2] = face->v[closest].v[2] * 0.98 - (face->v[other1].v[2] + face->v[other2].v[2]) * -0.01;
            }
        }
        object = object1;
        goto smash_path;

pair_path:
        object2 = pContacts[i].object2;
        if (object2 == NULL) {
            continue;
        }
        object1 = pContacts[i].object1;
        object = NULL;
        actor = object1->actor;
        if (actor != NULL
                && actor->identifier != NULL
                && actor->identifier[0] == '&'
                && actor->identifier[1] >= '0' && actor->identifier[1] <= '9' && actor->identifier[2] >= '0' && actor->identifier[2] <= '9' /* two digits, or it indexes outside */
                && gSmashable_track_indexable_triggers[10 * (actor->identifier[1] - '0') + (actor->identifier[2] - '0')] != NULL) {
            BrVector3Scale(&scaled_normal, &pContacts[i].normal, pImpulses[i]);
            BrVector3Add(&contact_offset, &object1->cmpos, &pContacts[i].r1);
            object = object1;
        } else {
            actor = object2->actor;
            if (actor != NULL
                    && actor->identifier != NULL
                    && actor->identifier[0] == '&'
                    && actor->identifier[1] >= '0' && actor->identifier[1] <= '9' && actor->identifier[2] >= '0' && actor->identifier[2] <= '9'
                    && gSmashable_track_indexable_triggers[10 * (actor->identifier[1] - '0') + (actor->identifier[2] - '0')] != NULL) {
                BrVector3Scale(&scaled_normal, &pContacts[i].field_0x38, pImpulses[i]);
                BrVector3Add(&contact_offset, &object2->cmpos, &pContacts[i].r2);
                object = object2;
            }
        }
        if (object == NULL) {
            continue;
        }
        pair_impulse = pImpulses[i];
        velocity.v[0] = object->omega.v[1] * contact_offset.v[2] - object->omega.v[2] * contact_offset.v[1];
        velocity.v[1] = object->omega.v[2] * contact_offset.v[0] - object->omega.v[0] * contact_offset.v[2];
        velocity.v[2] = object->omega.v[0] * contact_offset.v[1] - object->omega.v[1] * contact_offset.v[0];
        BrVector3Add(&velocity, &velocity, &object->velocity_car_space);
        BrMatrix34ApplyV(&pair_world_velocity, &velocity, &object->transform_matrix);
        BrMatrix34ApplyV(&world_normal, &scaled_normal, &object->transform_matrix);
        BrMatrix34ApplyP(&pair_point, &contact_offset, &object->transform_matrix);
        world_normal.v[0] *= 6.9;
        world_normal.v[1] *= 6.9;
        world_normal.v[2] *= 6.9;
        pair_result = BashObject(object, object->actor, pair_impulse, &pair_point, &pair_world_velocity, &world_normal, 0, 0);
        if (pair_result != -1.f && max_impulse == -1.f) {
            max_impulse = pair_result;
        }
        if (max_impulse != -1.f && num_impacts < 20) {
            *smash_index++ = i;
            num_impacts++;
        }
        continue;

smash_path:
        velocity.v[0] = object->omega.v[1] * contact_offset.v[2] - object->omega.v[2] * contact_offset.v[1];
        velocity.v[1] = object->omega.v[2] * contact_offset.v[0] - object->omega.v[0] * contact_offset.v[2];
        velocity.v[2] = object->omega.v[0] * contact_offset.v[1] - object->omega.v[1] * contact_offset.v[0];
        BrVector3Add(&velocity, &velocity, &object->velocity_car_space);
        BrMatrix34ApplyV(&world_velocity, &velocity, &object->transform_matrix);
        BrMatrix34ApplyV(&world_normal, &scaled_normal, &object->transform_matrix);
        result = SmashEnvironment(object, (undefined4*)face, pImpulses[i], &point, &world_velocity, &world_normal, 1, 0);
        if (result != -1.f && max_impulse == -1.f) {
            max_impulse = result;
        }
        if (max_impulse != -1.f && num_impacts < 20) {
            *smash_index++ = i;
            num_impacts++;
        }
        continue;
    }
tail:
    FlushSmashQueue(1);
    if (num_impacts != 0) {
        ScaleCollisionImpulses(pContacts, pImpulses, pCount, smash_buffer.smash_indices, num_impacts, max_impulse);
        return 0;
    }
    if (TrySplitCarOnVerticalForce((tPhysics_joint_data*)pContacts, pImpulses, pCount) != 0) {
        return 0;
    }
    if (FullyDetachSnappedBits(pContacts, pImpulses, pCount) != 0) {
        return 0;
    }
    for (k = 0; k < pCount; k++) {
        smash_buffer.flags[k] = 0;
    }
    for (k = 0; k < pCount; k++) {
        if (smash_buffer.flags[k] != 0) {
            continue;
        }
        effects = 0;
        BrVector3Scale(&point1, &pContacts[k].r1, pImpulses[k]);
        BrVector3Scale(&force1, &pContacts[k].normal, pImpulses[k]);
        object1 = pContacts[k].object1;
        object2 = pContacts[k].object2;
        BrVector3Add(&chain1[0], &object1->cmpos, &pContacts[k].r1);
        if (object2 != NULL) {
            BrVector3Scale(&point2, &pContacts[k].r2, pImpulses[k]);
            BrVector3Scale(&force2, &pContacts[k].field_0x38, -pImpulses[k]);
            BrVector3Add(&chain2[0], &object2->cmpos, &pContacts[k].r2);
        }
        smash_buffer.flags[k] = 1;
        impulse = pImpulses[k];
        chain_count = 1;
        j = k + 1;
        if (j >= pCount) {
            goto merge_done;
        }
        while (chain_count != 4) {
            if (smash_buffer.flags[j] != 0) {
                goto next_j;
            }
            if (pContacts[j].object1 == object1 && pContacts[j].object2 == object2) {
                if (BrVector3Dot(&pContacts[j].normal, &pContacts[k].normal) > 0.707107f) {
                    if (pImpulses[j] != 0.f) {
                        point1.v[0] += pContacts[j].r1.v[0] * pImpulses[j];
                        point1.v[1] += pContacts[j].r1.v[1] * pImpulses[j];
                        point1.v[2] += pContacts[j].r1.v[2] * pImpulses[j];
                        force1.v[0] += pContacts[j].normal.v[0] * pImpulses[j];
                        force1.v[1] += pContacts[j].normal.v[1] * pImpulses[j];
                        force1.v[2] += pContacts[j].normal.v[2] * pImpulses[j];
                        impulse += pImpulses[j];
                    }
                    BrVector3Add(&chain1[chain_count], &pContacts[j].object1->cmpos, &pContacts[j].r1);
                    if (pContacts[j].object2 != NULL) {
                        if (pImpulses[j] != 0.f) {
                            point2.v[0] += pContacts[j].r2.v[0] * pImpulses[j];
                            point2.v[1] += pContacts[j].r2.v[1] * pImpulses[j];
                            point2.v[2] += pContacts[j].r2.v[2] * pImpulses[j];
                            force2.v[0] += pContacts[j].field_0x38.v[0] * -pImpulses[j];
                            force2.v[1] += pContacts[j].field_0x38.v[1] * -pImpulses[j];
                            force2.v[2] += pContacts[j].field_0x38.v[2] * -pImpulses[j];
                        }
                        BrVector3Add(&chain2[chain_count], &pContacts[j].object2->cmpos, &pContacts[j].r2);
                    }
                    chain_count++;
                    smash_buffer.flags[j] = 1;
                }
            } else if (pContacts[j].object2 == object1 && pContacts[j].object1 == object2) {
                if ((pContacts[j].field_0x38.v[2] * pContacts[k].normal.v[2]
                        + pContacts[j].field_0x38.v[0] * pContacts[k].normal.v[0])
                        + pContacts[j].field_0x38.v[1] * pContacts[k].normal.v[1] < -0.707107f) {
                    if (pImpulses[j] != 0.f) {
                        point1.v[0] += pContacts[j].r2.v[0] * pImpulses[j];
                        point1.v[1] += pContacts[j].r2.v[1] * pImpulses[j];
                        point1.v[2] += pContacts[j].r2.v[2] * pImpulses[j];
                        force1.v[0] += pContacts[j].field_0x38.v[0] * -pImpulses[j];
                        force1.v[1] += pContacts[j].field_0x38.v[1] * -pImpulses[j];
                        force1.v[2] += pContacts[j].field_0x38.v[2] * -pImpulses[j];
                        point2.v[0] += pContacts[j].r1.v[0] * pImpulses[j];
                        point2.v[1] += pContacts[j].r1.v[1] * pImpulses[j];
                        point2.v[2] += pContacts[j].r1.v[2] * pImpulses[j];
                        force2.v[0] += pContacts[j].normal.v[0] * pImpulses[j];
                        force2.v[1] += pContacts[j].normal.v[1] * pImpulses[j];
                        force2.v[2] += pContacts[j].normal.v[2] * pImpulses[j];
                        impulse += pImpulses[j];
                    }
                    chain1[chain_count].v[0] = pContacts[j].object2->cmpos.v[0] + pContacts[j].r2.v[0];
                    chain1[chain_count].v[1] = pContacts[j].object2->cmpos.v[1] + pContacts[j].r2.v[1];
                    chain1[chain_count].v[2] = pContacts[j].object2->cmpos.v[2] + pContacts[j].r2.v[2];
                    chain2[chain_count].v[0] = pContacts[j].object1->cmpos.v[0] + pContacts[j].r1.v[0];
                    chain2[chain_count].v[1] = pContacts[j].object1->cmpos.v[1] + pContacts[j].r1.v[1];
                    chain2[chain_count].v[2] = pContacts[j].object1->cmpos.v[2] + pContacts[j].r1.v[2];
                    chain_count++;
                    smash_buffer.flags[j] = 1;
                }
            }
next_j:
            j++;
            if (j >= pCount) {
                break;
            }
        }
merge_done:
        point1.v[0] = point1.v[0] / impulse;
        point1.v[1] = point1.v[1] / impulse;
        point1.v[2] = point1.v[2] / impulse;
        BrVector3Add(&point1, &point1, &object1->cmpos);
        if (object2 != NULL) {
            point2.v[0] = point2.v[0] / impulse;
            point2.v[1] = point2.v[1] / impulse;
            point2.v[2] = point2.v[2] / impulse;
            BrVector3Add(&point2, &object2->cmpos, &point2);
        }
        if (object1 != NULL && object1->owner != NULL && object1->flags_0x238 == 1
                && ((tCar_spec*)object1->owner)->driver == eDriver_local_human) {
            if (impulse > 0.02f) {
                FUN_0045c910((tCar_spec*)object1->owner, &point1, &force1, impulse);
            }
        } else if (object2 != NULL && object2->owner != NULL && object2->flags_0x238 == 1
                && ((tCar_spec*)object2->owner)->driver == eDriver_local_human) {
            if (impulse > 0.02f) {
                FUN_0045c910((tCar_spec*)object2->owner, &point2, &force2, impulse);
            }
        }
        if (object1 != NULL && object1->owner != NULL && object1->flags_0x238 == 1
                && impulse > 0.02f) {
            if (object2 != NULL && object2->owner != NULL && object2->flags_0x238 == 1) {
                FUN_0041deb0((tCar_spec*)object1->owner, &point1, &force1, (tCar_spec*)object2->owner, chain_count, chain1, object1->actor);
                FUN_0041deb0((tCar_spec*)object2->owner, &point2, &force2, (tCar_spec*)object1->owner, chain_count, chain2, object2->actor);
                CrashEarnings((tCar_spec*)object1->owner, (tCar_spec*)object2->owner);
                if (BrVector3LengthSquared(&object1->v) > 0.0009 || BrVector3LengthSquared(&object2->v) > 0.0009) {
                    BrVector3Scale(&world_velocity, &object2->v, 2.f);
                    BrVector3Scale(&world_velocity, &world_velocity, 0.5f);
                    BrMatrix34ApplyV(&world_force, &force1, &object1->transform_matrix);
                    BrMatrix34ApplyP(&world_point, &point1, &object1->transform_matrix);
                    world_force.v[0] *= 6.9;
                    world_force.v[1] *= 6.9;
                    world_force.v[2] *= 6.9;
                    effects = 1;
                    CreateSparkShower(&world_point, &world_velocity, &world_force, (tCar_spec*)object1->owner, (tCar_spec*)object2->owner);
                    CrashNoise(&world_force, &world_point, 0);
                }
            } else {
                FUN_0041deb0((tCar_spec*)object1->owner, &point1, &force1, NULL, chain_count, chain1, object1->actor);
                if (pContacts[k].object2 == NULL && pContacts[k].field_0xc != NULL) {
                    if (object1->v.v[1] < -2.89855f) {
                        force1.v[0] *= 2.f;
                        force1.v[1] *= 2.f;
                        force1.v[2] *= 2.f;
                    }
                    CrashEarnings((tCar_spec*)object1->owner, NULL);
                    if (BrVector3LengthSquared(&object1->v) > 0.0009) {
                        BrVector3Cross(&velocity, &object1->omega, &point1);
                        BrVector3Accumulate(&velocity, &object1->velocity_car_space);
                        BrMatrix34ApplyV(&world_velocity, &velocity, &object1->transform_matrix);
                        BrMatrix34ApplyV(&world_force, &force1, &object1->transform_matrix);
                        BrMatrix34ApplyP(&world_point, &point1, &object1->transform_matrix);
                        world_force.v[0] *= 6.9;
                        world_force.v[1] *= 6.9;
                        world_force.v[2] *= 6.9;
                        material = (signed char)((tFace_ref*)pContacts[k].field_0xc)->material->identifier[0] - 0x2f;
                        if (material < 0 || material > 9) {
                            material = 0;
                        }
                        effects = 1;
                        sparkiness = gFriction_materials[material].sparkiness;
                        if ((object1->owner != NULL && ((tCar_spec*)object1->owner)->driver > 5)
                                || (((tNon_car_spec*)object1->owner)->flags & 0x200000) != 0) {
                            CreateSparks(&world_point, &world_velocity, &world_force, sparkiness, (tCar_spec*)object1->owner);
                        }
                        CrashNoise(&world_force, &world_point, material);
                        volume = (int)((int)(BrVector3Length(&world_velocity) * 7.0f) * 6.9);
                        if (gFriction_materials[material].scrape_noise_index != -1) {
                            if (!(scrape_tag != 0 && DRS3SoundStillPlaying(scrape_tag)) && volume > 30) {
                                last_scrape_vol = volume;
                                BrVector3Set(&zero_velocity, 0.f, 0.f, 0.f);
                                scrape_tag = DRS3StartSound3D(gXXX_outlet,
                                    gScrape_sound_id[IRandomBetween(0, 2)],
                                    &world_point, &zero_velocity, 1, volume,
                                    IRandomBetween(0xc000, 0x14000), 0x10000);
                            } else if (volume > last_scrape_vol) {
                                DRS3ChangeVolume(scrape_tag, volume);
                                last_scrape_vol = volume;
                            }
                        }
                    }
                }
            }
        }
        if (impulse > 0.0005f) {
            if (pContacts[k].object1 != NULL && pContacts[k].object1->owner != NULL && pContacts[k].object1->flags_0x238 >= 2
                    && pContacts[k].object1->flags_0x238 <= 4) {
                if (pContacts[k].object2 == NULL || pContacts[k].object2->owner == NULL || pContacts[k].object2->flags_0x238 < 2
                        || pContacts[k].object2->flags_0x238 > 4) {
                    BrMatrix34ApplyP(&world_point, &point1, &pContacts[k].object1->transform_matrix);
                    FUN_004d2320(pContacts[k].object1, pContacts[k].object2, (tFace_ref*)pContacts[k].field_0xc, pImpulses[k], &world_point);
                }
            }
            if (pContacts[k].object2 != NULL && pContacts[k].object2->owner != NULL && pContacts[k].object2->flags_0x238 >= 2
                    && pContacts[k].object2->flags_0x238 <= 4) {
                if (pContacts[k].object1 == NULL || pContacts[k].object1->owner == NULL || pContacts[k].object1->flags_0x238 < 2
                        || pContacts[k].object1->flags_0x238 > 4) {
                    BrMatrix34ApplyP(&world_point, &point2, &pContacts[k].object2->transform_matrix);
                    FUN_004d2320(pContacts[k].object2, pContacts[k].object1, (tFace_ref*)pContacts[k].field_0xc, pImpulses[k], &world_point);
                }
            }
        }
        if (impulse > 0.06f) {
            if (object1 != NULL && object1->flags_0x238 == 0x10) {
                FUN_0042d1e0(object1, chain_count, chain1, &force1);
                BrMatrix34ApplyV(&world_force, &force1, &object1->transform_matrix);
                BrMatrix34ApplyP(&world_point, &point1, &object1->transform_matrix);
                world_force.v[0] *= 6.9;
                world_force.v[1] *= 6.9;
                world_force.v[2] *= 6.9;
                effects = 1;
                CrashNoise(&world_force, &world_point, 0);
            } else if (object2 != NULL && object2->flags_0x238 == 0x10) {
                FUN_0042d1e0(object2, chain_count, chain2, &force2);
                BrMatrix34ApplyV(&world_force, &force2, &object2->transform_matrix);
                BrMatrix34ApplyP(&world_point, &point2, &object2->transform_matrix);
                effects = 1;
                world_force.v[2] *= 6.9;
                world_force.v[1] *= 6.9;
                world_force.v[0] *= 6.9;
                CrashNoise(&world_force, &world_point, 0);
            }
        }
        if (impulse > 0.001f) {
            if ((object1 != NULL && object1->flags_0x238 == 0x40)
                    || (object2 != NULL && object2->flags_0x238 == 0x40)) {
                CollideShitMine(object1, object2, impulse);
            }
        }
        if (gPinball_factor != 0.f && pContacts[k].object2 == NULL && impulse > 0.0002f) {
            if (!effects) {
                BrMatrix34ApplyV(&world_force, &force1, &object1->transform_matrix);
                world_force.v[0] *= 6.9;
                world_force.v[1] *= 6.9;
                world_force.v[2] *= 6.9;
            }
            recoil.v[0] = world_force.v[0] * gPinball_factor / object1->M * 0.2f;
            recoil.v[1] = world_force.v[1] * gPinball_factor / object1->M * 0.2f;
            recoil.v[2] = world_force.v[2] * gPinball_factor / object1->M * 0.2f;
            {
                br_scalar recoil_dot = BrVector3LengthSquared(&recoil);

                if (recoil_dot > 500.f) {
                    BrVector3Scale(&recoil, &recoil, 500.f / recoil_dot);
                }
                object1->v.v[0] += recoil.v[0];
                object1->v.v[1] += recoil.v[1];
                object1->v.v[2] += recoil.v[2];
                if (recoil_dot > 1.f) {
                    if (object1 != NULL && object1->owner != NULL && object1->flags_0x238 == 1
                            && ((tCar_spec*)object1->owner)->driver == eDriver_local_human) {
                        DRS3StartSound(gXXX_outlet, 0x2333);
                    } else {
                        DRS3StartSound3D(gXXX_outlet, 0x2333, &object1->actor->t.t.translate.t, &gZero_v__car, 1, 255, 0x10000, 0x10000);
                    }
                }
            }
        }
    }
    return 0;
#else
    __asm {
            sub esp, 0x1a0
            push ebx
            push ebp
            push esi
            push edi
            mov edi, dword ptr [esp + 0x1b4]
            xor ebp, ebp
            mov ebx, edx
            mov esi, ecx
            cmp edi, ebp
            mov dword ptr [esp + 0xb0], ebx
            mov dword ptr [esp + 0xcc], esi
            mov dword ptr [esp + 0x14], 0xbf800000
            mov dword ptr [esp + 0x1c], ebp
            mov dword ptr [esp + 0x40], ebp
            jle L0041cb63
            lea eax, [esp + 0x160]
            mov dword ptr [esp + 0x94], ebx
            mov dword ptr [esp + 0x44], eax
            add esi, 0xc
    L0041c202:
            _emit 0xd9
        _emit 0x03
            fcomp dword ptr [gFloat_00589808]
            fnstsw ax
            test ah, 0x41
            jne L0041cb2a
            mov eax, dword ptr [esi - 4]
            test eax, eax
            jne L0041c87c
            mov edx, dword ptr [esi]
            test edx, edx
            je L0041c87c
            mov eax, dword ptr [edx]
            test eax, eax
            je L0041c24e
            mov ebp, dword ptr [eax + 4]
            test ebp, ebp
            je L0041c24e
            mov edi, ebp
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            dec ecx
            cmp ecx, 0xb
            jne L0041c24e
            cmp byte ptr [ebp + 5], 0x7c
            je L0041c285
    L0041c24e:
            mov eax, dword ptr [edx + 0x48]
            test eax, eax
            je L0041c87c
            mov ebp, dword ptr [eax + 0x14]
            test ebp, ebp
            je L0041c87c
            mov edi, ebp
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            dec ecx
            cmp ecx, 0xb
            jne L0041c27b
            cmp byte ptr [ebp + 5], 0x7c
            je L0041c285
    L0041c27b:
            cmp byte ptr [ebp + 1], 0xa3
            jne L0041c87c
    L0041c285:
            _emit 0xd9
        _emit 0x03
            _emit 0xd9
        _emit 0x03
            fld dword ptr [esi + 0x20]
            fld dword ptr [esi + 0x24]
            fld dword ptr [esi + 0x28]
            fxch st(4)
            fmulp st(2), st(0)
            fxch st(2)
            fmulp st(2), st(0)
            mov eax, dword ptr [esi + 0x50]
            test eax, eax
            fstp dword ptr [esp + 0xd0]
            mov eax, dword ptr [esi - 8]
            fstp dword ptr [esp + 0xd4]
            _emit 0xd8
        _emit 0x0b
            fstp dword ptr [esp + 0xd8]
            fld dword ptr [eax + 0x14]
            fadd dword ptr [esi + 8]
            fstp dword ptr [esp + 0x78]
            fld dword ptr [eax + 0x18]
            fadd dword ptr [esi + 0xc]
            fstp dword ptr [esp + 0x7c]
            fld dword ptr [eax + 0x1c]
            fadd dword ptr [esi + 0x10]
            fstp dword ptr [esp + 0x80]
            jne L0041dd9e
            mov ecx, dword ptr [esi + 0x14]
            mov eax, dword ptr [esi + 0x18]
            mov dword ptr [esp + 0x84], ecx
            mov ecx, dword ptr [esi + 0x1c]
            mov dword ptr [esp + 0x88], eax
            mov dword ptr [esp + 0x8c], ecx
            fld dword ptr [edx + 0x44]
            lea edi, [edx + 0x34]
            lea ebp, [edx + 0x1c]
            lea ebx, [edx + 0x10]
            push ecx
            add edx, 4
            lea ecx, [esp + 0x88]
            mov dword ptr [esp + 0x1c], edx
            mov edx, edi
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            call DistanceFromFaceND
            fld st(0)
            fabs
            fcomp qword ptr [gDouble_00589638]
            fnstsw ax
            test ah, 0x41
            je L0041c548
            _emit 0xd9
        _emit 0x07
            fld dword ptr [edi + 4]
            fld dword ptr [edi + 4]
            fld dword ptr [edi + 8]
            fxch st(4)
            fchs
            fxch st(2)
            fabs
            fxch st(3)
            fabs
            fxch st(2)
            fst dword ptr [esp + 0x20]
            fxch st(3)
            fxch st(4)
            fxch st(3)
            fxch st(2)
            fxch st(1)
            fxch st(1)
            fst dword ptr [esp + 0x10]
            fxch st(2)
            _emit 0xd8
        _emit 0x0f
            fxch st(1)
            fmul dword ptr [esp + 0x20]
            fxch st(3)
            fmul dword ptr [esp + 0x20]
            fxch st(4)
            fxch st(1)
            fxch st(2)
            fcompp
            xor edx, edx
            xor ecx, ecx
            fadd dword ptr [esp + 0x84]
            fxch st(1)
            fadd dword ptr [esp + 0x88]
            fxch st(2)
            fadd dword ptr [esp + 0x8c]
            fxch st(1)
            fstp dword ptr [esp + 0xf4]
            fxch st(1)
            fstp dword ptr [esp + 0xf8]
            fnstsw ax
            fstp dword ptr [esp + 0xfc]
            test ah, 1
            je L0041c3bf
            mov ecx, 1
    L0041c3bf:
            fld dword ptr [edi + ecx*4]
            fld dword ptr [edi + 8]
            fabs
            fxch st(1)
            fabs
            fst dword ptr [esp + 0x10]
            fcompp
            fnstsw ax
            test ah, 1
            je L0041c3dd
            mov ecx, 2
    L0041c3dd:
            sub ecx, edx
            je L0041c3fb
            dec ecx
            je L0041c3f5
            dec ecx
            jne L0041c40b
            mov dword ptr [esp + 0x5c], edx
            mov dword ptr [esp + 0x58], 1
            jmp L0041c40b
    L0041c3f5:
            mov dword ptr [esp + 0x5c], edx
            jmp L0041c403
    L0041c3fb:
            mov dword ptr [esp + 0x5c], 1
    L0041c403:
            mov dword ptr [esp + 0x58], 2
    L0041c40b:
            mov edx, dword ptr [esp + 0x5c]
            mov eax, dword ptr [esp + 0x58]
            lea ecx, [edx*4]
            lea edx, [eax*4]
            mov eax, dword ptr [esp + 0x18]
            fld dword ptr [ecx + ebx]
            fld dword ptr [ecx + eax]
            fstp dword ptr [esp + 0x20]
            fsub dword ptr [esp + 0x20]
            fld dword ptr [edx + eax]
            fld dword ptr [edx + ebx]
            fxch st(2)
            fst dword ptr [esp + 0x48]
            fld dword ptr [ecx + ebp]
            fld dword ptr [edx + ebp]
            fld dword ptr [esp + ecx + 0xf4]
            fxch st(4)
            fstp dword ptr [esp + 0x30]
            fxch st(4)
            fsub dword ptr [esp + 0x30]
            fxch st(4)
            fsub dword ptr [esp + 0x30]
            fxch st(1)
            fsub dword ptr [esp + 0x20]
            fxch st(4)
            fstp dword ptr [esp + 0x90]
            fxch st(3)
            fstp dword ptr [esp + 0x18]
            fxch st(2)
            fstp dword ptr [esp + 0x10]
            fld dword ptr [esp + edx + 0xf4]
            fxch st(2)
            fabs
            fcomp qword ptr [gDouble_00589810]
            fsub dword ptr [esp + 0x20]
            fxch st(1)
            fsub dword ptr [esp + 0x30]
            fxch st(1)
            fstp dword ptr [esp + 0x20]
            fnstsw ax
            fstp dword ptr [esp + 0x30]
            test ah, 0x41
            je L0041c4c0
            fld dword ptr [esp + 0x20]
            fdiv dword ptr [esp + 0x18]
            fld st(0)
            fmul dword ptr [esp + 0x10]
            fsubr dword ptr [esp + 0x30]
            fdiv dword ptr [esp + 0x90]
            jmp L0041c513
    L0041c4c0:
            fld dword ptr [esp + 0x90]
            fld dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x48]
            fld dword ptr [esp + 0x30]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x20]
            fxch st(3)
            fmul dword ptr [esp + 0x48]
            fxch st(1)
            fsubp st(2), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x90]
            fld st(1)
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            fsubp st(2), st(0)
            fxch st(1)
            test ah, 0x40
            jne L0041c546
            fdivrp st(1), st(0)
            fld st(0)
            fmul dword ptr [esp + 0x18]
            fsubr dword ptr [esp + 0x20]
            fdiv dword ptr [esp + 0x48]
    L0041c513:
            fcom qword ptr [gDouble_00589818]
            fnstsw ax
            test ah, 1
            jne L0041c546
            fld st(1)
            fcomp qword ptr [gDouble_00589818]
            fnstsw ax
            test ah, 1
            jne L0041c546
            fadd st(0), st(1)
            fcomp qword ptr [gDouble_00589820]
            fnstsw ax
            test ah, 0x41
            fstp st(0)
            jne L0041c727
            jmp L0041c54a
    L0041c546:
            fstp st(0)
    L0041c548:
            fstp st(0)
    L0041c54a:
            fld dword ptr [esp + 0x88]
            mov ecx, dword ptr [esi]
            fld dword ptr [esp + 0x84]
            fsub dword ptr [ecx + 4]
            fxch st(1)
            fsub dword ptr [ecx + 8]
            fld dword ptr [esp + 0x84]
            fld dword ptr [esp + 0x88]
            fld dword ptr [esp + 0x8c]
            fxch st(2)
            fsub dword ptr [ecx + 0x10]
            fxch st(1)
            fsub dword ptr [ecx + 0x14]
            fxch st(2)
            fsub dword ptr [ecx + 0xc]
            fld dword ptr [esp + 0x8c]
            fxch st(5)
            fst dword ptr [esp + 0x10]
            fxch st(4)
            fst dword ptr [esp + 0x18]
            fxch st(1)
            fst dword ptr [esp + 0x90]
            fxch st(4)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            faddp st(1), st(0)
            fxch st(4)
            fsub dword ptr [ecx + 0x18]
            fxch st(1)
            fst dword ptr [esp + 0x10]
            fxch st(2)
            fst dword ptr [esp + 0x18]
            fxch st(2)
            fmul dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x84]
            fxch st(4)
            fmul dword ptr [esp + 0x90]
            faddp st(5), st(0)
            fld st(1)
            fmul st(0), st(2)
            fxch st(5)
            fstp st(2)
            fld st(1)
            fxch st(3)
            fmul dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x88]
            fxch st(1)
            faddp st(2), st(0)
            fxch st(4)
            fsub dword ptr [ecx + 0x1c]
            fxch st(4)
            fsub dword ptr [ecx + 0x20]
            fxch st(5)
            faddp st(1), st(0)
            fxch st(3)
            fst dword ptr [esp + 0x10]
            fxch st(4)
            fst dword ptr [esp + 0x18]
            fxch st(4)
            fmul dword ptr [esp + 0x10]
            fxch st(4)
            fmul dword ptr [esp + 0x18]
            fxch st(3)
            fstp dword ptr [esp + 0x18]
            fxch st(1)
            fcomp dword ptr [esp + 0x18]
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [esp + 0x8c]
            fsub dword ptr [ecx + 0x24]
            fst dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fnstsw ax
            faddp st(2), st(0)
            fxch st(1)
            test ah, 1
            fstp dword ptr [esp + 0x10]
            je L0041c666
            fcom dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 1
            je L0041c666
            fstp st(0)
            xor eax, eax
            mov edx, 1
            mov edi, 2
            jmp L0041c69e
    L0041c666:
            fld dword ptr [esp + 0x18]
            fcomp st(1)
            fnstsw ax
            test ah, 1
            fstp st(0)
            je L0041c692
            fld dword ptr [esp + 0x18]
            fcomp dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 1
            je L0041c692
            mov eax, 1
            xor edx, edx
            mov edi, 2
            jmp L0041c69e
    L0041c692:
            mov eax, 2
            mov edx, 1
            xor edi, edi
    L0041c69e:
            lea ebx, [eax + eax*2]
            inc eax
            lea ebp, [ecx + ebx*4]
            lea ebx, [edi + edi*2]
            lea eax, [eax + eax*2]
            inc edi
            fld dword ptr [ebp + 4]
            fmul qword ptr [gDouble_00589828]
            lea ebx, [ecx + ebx*4]
            mov dword ptr [esp + 0x10], ebx
            lea ebx, [edx + edx*2]
            inc edx
            fld dword ptr [ecx + ebx*4 + 4]
            lea ebx, [ecx + ebx*4]
            lea edx, [edx + edx*2]
            mov dword ptr [esp + 0x18], ebx
            mov ebx, dword ptr [esp + 0x10]
            fadd dword ptr [ebx + 4]
            fmul qword ptr [gDouble_00589740]
            fsubp st(1), st(0)
            fstp dword ptr [esp + 0x84]
            fld dword ptr [ebp + 8]
            fmul qword ptr [gDouble_00589828]
            fld dword ptr [ebx + 8]
            mov ebx, dword ptr [esp + 0x18]
            fadd dword ptr [ebx + 8]
            fmul qword ptr [gDouble_00589740]
            fsubp st(1), st(0)
            fstp dword ptr [esp + 0x88]
            fld dword ptr [ecx + eax*4]
            fmul qword ptr [gDouble_00589828]
            lea eax, [edi + edi*2]
            fld dword ptr [ecx + eax*4]
            fadd dword ptr [ecx + edx*4]
            fmul qword ptr [gDouble_00589740]
            fsubp st(1), st(0)
            fstp dword ptr [esp + 0x8c]
    L0041c727:
            mov ebx, dword ptr [esp + 0x94]
    L0041c72e:
            mov eax, dword ptr [esi - 8]
            lea edx, [esp + 0x98]
            fld dword ptr [eax + 0x7c]
            fld dword ptr [eax + 0x78]
            fmul dword ptr [esp + 0x80]
            fxch st(1)
            fmul dword ptr [esp + 0x7c]
            lea ecx, [eax + 0x8c]
            fsubp st(1), st(0)
            push ecx
            lea ecx, [esp + 0xec]
            push edx
            push ecx
            fstp dword ptr [esp + 0xa4]
            fld dword ptr [eax + 0x74]
            fld dword ptr [eax + 0x7c]
            fmul dword ptr [esp + 0x84]
            fxch st(1)
            fmul dword ptr [esp + 0x8c]
            fsubp st(1), st(0)
            fstp dword ptr [esp + 0xa8]
            fld dword ptr [eax + 0x78]
            fld dword ptr [eax + 0x74]
            fmul dword ptr [esp + 0x88]
            fxch st(1)
            fmul dword ptr [esp + 0x84]
            fsubp st(1), st(0)
            fstp dword ptr [esp + 0xac]
            fld dword ptr [eax + 0x1a8]
            fadd dword ptr [esp + 0xa4]
            fstp dword ptr [esp + 0xa4]
            fld dword ptr [eax + 0x1ac]
            fadd dword ptr [esp + 0xa8]
            fstp dword ptr [esp + 0xa8]
            fld dword ptr [eax + 0x1b0]
            fadd dword ptr [esp + 0xac]
            fstp dword ptr [esp + 0xac]
            call BrMatrix34ApplyV
            mov edx, dword ptr [esi - 8]
            add esp, 0xc
            add edx, 0x8c
            lea eax, [esp + 0xd0]
            push edx
            lea ecx, [esp + 0xe0]
            push eax
            push ecx
            call BrMatrix34ApplyV
            mov eax, dword ptr [ebx]
            add esp, 0xc
            mov edx, dword ptr [esi]
            mov ecx, dword ptr [esi - 8]
            lea edi, [esp + 0xdc]
            push 0
            push 1
            lea ebp, [esp + 0xf0]
            push edi
            lea edi, [esp + 0x90]
            push ebp
            push edi
            push eax
            call SmashEnvironment
            fcom dword ptr [gFloat_00589668]
            fnstsw ax
            test ah, 0x40
            jne L0041c855
            fld dword ptr [esp + 0x14]
            fcomp dword ptr [gFloat_00589668]
            fnstsw ax
            test ah, 0x40
            je L0041c855
            fstp dword ptr [esp + 0x14]
            jmp L0041c857
    L0041c855:
            fstp st(0)
    L0041c857:
            fld dword ptr [esp + 0x14]
            fcomp dword ptr [gFloat_00589668]
            fnstsw ax
            test ah, 0x40
            jne L0041cb2a
            cmp dword ptr [esp + 0x1c], 0x14
            jge L0041cb2a
            jmp L0041cb10
    L0041c87c:
            mov eax, dword ptr [esi - 4]
            test eax, eax
            je L0041cb2a
            mov ecx, dword ptr [esi - 8]
            xor edi, edi
            mov eax, dword ptr [ecx]
            test eax, eax
            je L0041c8f5
            mov eax, dword ptr [eax + 0x14]
            test eax, eax
            je L0041c8f5
            cmp byte ptr [eax], 0x26
            jne L0041c8f5
            movsx edx, byte ptr [eax + 1]
            movsx eax, byte ptr [eax + 2]
            lea edx, [edx + edx*4]
            lea edx, [eax + edx*2]
            mov eax, dword ptr [edx*4 + gSmashable_triggers_by_identifier]
            test eax, eax
            je L0041c8f5
            _emit 0xd9
        _emit 0x03
            _emit 0xd9
        _emit 0x03
            fld dword ptr [esi + 0x20]
            fld dword ptr [esi + 0x24]
            fld dword ptr [esi + 0x28]
            fxch st(4)
            fmulp st(2), st(0)
            fxch st(2)
            fmulp st(2), st(0)
            mov edi, ecx
            fstp dword ptr [esp + 0xd0]
            fstp dword ptr [esp + 0xd4]
            _emit 0xd8
        _emit 0x0b
            fld dword ptr [esi + 8]
            fld dword ptr [esi + 0xc]
            fxch st(2)
            fstp dword ptr [esp + 0xd8]
            fadd dword ptr [edi + 0x14]
            fld dword ptr [esi + 0x10]
            jmp L0041c95f
    L0041c8f5:
            mov edx, dword ptr [esi - 4]
            mov eax, dword ptr [edx]
            test eax, eax
            je L0041c978
            mov eax, dword ptr [eax + 0x14]
            test eax, eax
            je L0041c978
            cmp byte ptr [eax], 0x26
            jne L0041c978
            movsx ecx, byte ptr [eax + 1]
            movsx eax, byte ptr [eax + 2]
            lea ecx, [ecx + ecx*4]
            lea ecx, [eax + ecx*2]
            mov eax, dword ptr [ecx*4 + gSmashable_triggers_by_identifier]
            test eax, eax
            je L0041c978
            _emit 0xd9
        _emit 0x03
            _emit 0xd9
        _emit 0x03
            fld dword ptr [esi + 0x2c]
            fld dword ptr [esi + 0x30]
            fld dword ptr [esi + 0x34]
            fxch st(4)
            fmulp st(2), st(0)
            fxch st(2)
            fmulp st(2), st(0)
            mov edi, edx
            fstp dword ptr [esp + 0xd0]
            fstp dword ptr [esp + 0xd4]
            _emit 0xd8
        _emit 0x0b
            fld dword ptr [esi + 0x14]
            fld dword ptr [esi + 0x18]
            fxch st(2)
            fstp dword ptr [esp + 0xd8]
            fadd dword ptr [edi + 0x14]
            fld dword ptr [esi + 0x1c]
    L0041c95f:
            fxch st(1)
            fstp dword ptr [esp + 0x78]
            fxch st(1)
            fadd dword ptr [edi + 0x18]
            fstp dword ptr [esp + 0x7c]
            fadd dword ptr [edi + 0x1c]
            fstp dword ptr [esp + 0x80]
    L0041c978:
            test edi, edi
            je L0041cb2a
            fld dword ptr [edi + 0x7c]
            fld dword ptr [edi + 0x78]
            fmul dword ptr [esp + 0x80]
            fxch st(1)
            fmul dword ptr [esp + 0x7c]
            lea ebp, [edi + 0x8c]
            lea edx, [esp + 0x98]
            fsubp st(1), st(0)
            push ebp
            lea eax, [esp + 0xec]
            push edx
            push eax
            fstp dword ptr [esp + 0xa4]
            fld dword ptr [edi + 0x74]
            fld dword ptr [edi + 0x7c]
            fmul dword ptr [esp + 0x84]
            fxch st(1)
            fmul dword ptr [esp + 0x8c]
            fsubp st(1), st(0)
            fstp dword ptr [esp + 0xa8]
            fld dword ptr [edi + 0x78]
            fld dword ptr [edi + 0x74]
            fmul dword ptr [esp + 0x88]
            fxch st(1)
            fmul dword ptr [esp + 0x84]
            fsubp st(1), st(0)
            fstp dword ptr [esp + 0xac]
            fld dword ptr [edi + 0x1a8]
            fadd dword ptr [esp + 0xa4]
            fstp dword ptr [esp + 0xa4]
            fld dword ptr [edi + 0x1ac]
            fadd dword ptr [esp + 0xa8]
            fstp dword ptr [esp + 0xa8]
            fld dword ptr [edi + 0x1b0]
            fadd dword ptr [esp + 0xac]
            fstp dword ptr [esp + 0xac]
            call BrMatrix34ApplyV
            add esp, 0xc
            lea ecx, [esp + 0xd0]
            lea edx, [esp + 0xdc]
            push ebp
            push ecx
            push edx
            call BrMatrix34ApplyV
            add esp, 0xc
            lea eax, [esp + 0x78]
            lea ecx, [esp + 0x84]
            push ebp
            push eax
            push ecx
            call BrMatrix34ApplyP
            fld dword ptr [esp + 0xe8]
            fld dword ptr [esp + 0xec]
            fld dword ptr [esp + 0xf0]
            fxch st(2)
            fmul qword ptr [gDouble_00589628]
            fxch st(1)
            fmul qword ptr [gDouble_00589628]
            fxch st(2)
            fmul qword ptr [gDouble_00589628]
            fxch st(1)
            fstp dword ptr [esp + 0xe8]
            add esp, 0xc
            lea edx, [esp + 0xdc]
            push 0
            push 0
            fxch st(1)
            fstp dword ptr [esp + 0xe8]
            lea eax, [esp + 0xf0]
            push edx
            mov edx, dword ptr [ebx]
            lea ecx, [esp + 0x90]
            fstp dword ptr [esp + 0xf0]
            push eax
            push ecx
            push edx
            mov edx, dword ptr [edi]
            mov ecx, edi
            call BashObject
            fcom dword ptr [gFloat_00589668]
            fnstsw ax
            test ah, 0x40
            jne L0041caf6
            fld dword ptr [esp + 0x14]
            fcomp dword ptr [gFloat_00589668]
            fnstsw ax
            test ah, 0x40
            je L0041caf6
            fstp dword ptr [esp + 0x14]
            jmp L0041caf8
    L0041caf6:
            fstp st(0)
    L0041caf8:
            fld dword ptr [esp + 0x14]
            fcomp dword ptr [gFloat_00589668]
            fnstsw ax
            test ah, 0x40
            jne L0041cb2a
            cmp dword ptr [esp + 0x1c], 0x14
            jge L0041cb2a
    L0041cb10:
            mov eax, dword ptr [esp + 0x44]
            mov ecx, dword ptr [esp + 0x40]
            mov edx, dword ptr [esp + 0x1c]
            mov dword ptr [eax], ecx
            inc edx
            add eax, 4
            mov dword ptr [esp + 0x1c], edx
            mov dword ptr [esp + 0x44], eax
    L0041cb2a:
            mov eax, dword ptr [esp + 0x40]
            mov ecx, dword ptr [esp + 0x1b4]
            inc eax
            add esi, 0x60
            add ebx, 4
            cmp eax, ecx
            mov dword ptr [esp + 0x40], eax
            mov dword ptr [esp + 0x94], ebx
            jl L0041c202
            mov ebp, dword ptr [esp + 0x1c]
            mov ebx, dword ptr [esp + 0xb0]
            mov esi, dword ptr [esp + 0xcc]
            mov edi, ecx
    L0041cb63:
            mov ecx, 1
            call FlushSmashQueue
            test ebp, ebp
            je L0041cb98
            mov edx, dword ptr [esp + 0x14]
            lea eax, [esp + 0x160]
            push edx
            push ebp
            push eax
            push edi
            mov edx, ebx
            mov ecx, esi
            call ScaleCollisionImpulses
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x1a0
            ret 4
    L0041cb98:
            push edi
            mov edx, ebx
            mov ecx, esi
            call TrySplitCarOnVerticalForce
            test eax, eax
            jne L0041dd8f
            push edi
            mov edx, ebx
            mov ecx, esi
            call FullyDetachSnappedBits
            test eax, eax
            jne L0041dd8f
            test edi, edi
            jle L0041cbdc
            mov ecx, dword ptr [esp + 0x1b4]
            lea edi, [esp + 0x160]
            mov edx, ecx
            shr ecx, 2
            rep stosd
            mov ecx, edx
            and ecx, 3
            rep stosb
    L0041cbdc:
            mov eax, dword ptr [esp + 0x1b4]
            xor edi, edi
            test eax, eax
            mov dword ptr [esp + 0x20], edi
            jle L0041dd8f
    L0041cbf1:
            mov al, byte ptr [esp + edi + 0x160]
            test al, al
            jne L0041dd7b
            mov edx, dword ptr [esp + 0xb0]
            mov ecx, dword ptr [esp + 0xcc]
            lea eax, [edi + edi*2]
            mov dword ptr [esp + 0x94], 0
            fld dword ptr [edx + edi*4]
            fld dword ptr [edx + edi*4]
            fld dword ptr [edx + edi*4]
            fld dword ptr [edx + edi*4]
            shl eax, 5
            fld dword ptr [eax + ecx + 0x14]
            fxch st(4)
            fmulp st(4), st(0)
            fxch st(3)
            lea esi, [eax + ecx]
            fstp dword ptr [esp + 0x34]
            fld dword ptr [esi + 0x18]
            fxch st(2)
            fmulp st(2), st(0)
            fld dword ptr [esi + 0x1c]
            fxch st(2)
            fstp dword ptr [esp + 0x38]
            fld dword ptr [esi + 0x2c]
            fxch st(1)
            fmulp st(2), st(0)
            fxch st(2)
            fmulp st(2), st(0)
            mov eax, dword ptr [esi + 4]
            mov ecx, dword ptr [esi + 8]
            test ecx, ecx
            fstp dword ptr [esp + 0x3c]
            fstp dword ptr [esp + 0x60]
            fld dword ptr [esi + 0x30]
            fld dword ptr [esi + 0x34]
            fxch st(1)
            fmul dword ptr [edx + edi*4]
            fxch st(1)
            fmul dword ptr [edx + edi*4]
            fld dword ptr [esi + 0x14]
            fxch st(2)
            fstp dword ptr [esp + 0x64]
            fstp dword ptr [esp + 0x68]
            fadd dword ptr [eax + 0x14]
            fld dword ptr [esi + 0x18]
            fxch st(1)
            fstp dword ptr [esp + 0x100]
            fadd dword ptr [eax + 0x18]
            fstp dword ptr [esp + 0x104]
            fld dword ptr [eax + 0x1c]
            fadd dword ptr [esi + 0x1c]
            fstp dword ptr [esp + 0x108]
            je L0041cd3e
            fld dword ptr [edx + edi*4]
            fld dword ptr [edx + edi*4]
            fld dword ptr [edx + edi*4]
            fld dword ptr [edx + edi*4]
            fld dword ptr [esi + 0x38]
            fld dword ptr [esi + 0x3c]
            fld dword ptr [esi + 0x20]
            fxch st(5)
            fmulp st(5), st(0)
            fxch st(4)
            fstp dword ptr [esp + 0x4c]
            fld dword ptr [esi + 0x24]
            fxch st(3)
            fmulp st(3), st(0)
            fld dword ptr [esi + 0x28]
            fxch st(3)
            fstp dword ptr [esp + 0x50]
            fld dword ptr [esi + 0x40]
            fxch st(2)
            fmulp st(3), st(0)
            fxch st(4)
            fchs
            fxch st(2)
            fstp dword ptr [esp + 0x54]
            fxch st(3)
            fmul st(0), st(1)
            fxch st(2)
            fmul st(0), st(1)
            fxch st(3)
            fmul st(0), st(1)
            fxch st(2)
            fstp dword ptr [esp + 0xa4]
            fxch st(2)
            fstp dword ptr [esp + 0xa8]
            fstp dword ptr [esp + 0xac]
            fstp st(0)
            fld dword ptr [ecx + 0x14]
            fadd dword ptr [esi + 0x20]
            fstp dword ptr [esp + 0x130]
            fld dword ptr [ecx + 0x18]
            fadd dword ptr [esi + 0x24]
            fstp dword ptr [esp + 0x134]
            fld dword ptr [ecx + 0x1c]
            fadd dword ptr [esi + 0x28]
            fstp dword ptr [esp + 0x138]
    L0041cd3e:
            fld dword ptr [edx + edi*4]
            mov eax, dword ptr [esp + 0x1b4]
            mov byte ptr [esp + edi + 0x160], 1
            fstp dword ptr [esp + 0x14]
            inc edi
            mov dword ptr [esp + 0x1c], 1
            cmp edi, eax
            mov dword ptr [esp + 0x30], edi
            jge L0041d234
            lea eax, [esp + 0x140]
            lea edx, [esp + 0x144]
            mov dword ptr [esp + 0x44], eax
            lea eax, [esp + 0x110]
            lea ecx, [esp + 0x13c]
            mov dword ptr [esp + 0x48], edx
            mov dword ptr [esp + 0x58], eax
            mov dword ptr [esp + 0x40], ecx
            mov ecx, dword ptr [esp + 0xb0]
            lea edx, [esp + 0x114]
            mov eax, edi
            mov dword ptr [esp + 0x5c], edx
            lea ebx, [esp + 0x10c]
            lea edx, [eax + eax*2]
            lea ebp, [ecx + eax*4]
            mov eax, dword ptr [esp + 0xcc]
            shl edx, 5
            lea ecx, [edx + eax + 0x3c]
    L0041cdc4:
            cmp dword ptr [esp + 0x1c], 4
            je L0041d234
            mov edx, dword ptr [esp + 0x30]
            mov al, byte ptr [esp + edx + 0x160]
            test al, al
            jne L0041d216
            mov edx, dword ptr [ecx - 0x38]
            mov eax, dword ptr [esi + 4]
            cmp edx, eax
            jne L0041d00c
            mov edi, dword ptr [ecx - 0x34]
            mov eax, dword ptr [esi + 8]
            cmp edi, eax
            jne L0041d00c
            fld dword ptr [esi + 0x2c]
            fld dword ptr [ecx - 0x10]
            fld dword ptr [ecx - 0xc]
            fld dword ptr [esi + 0x34]
            fld dword ptr [ecx - 8]
            fxch st(4)
            fmulp st(3), st(0)
            fxch st(1)
            fmul dword ptr [esi + 0x30]
            fxch st(1)
            fxch st(2)
            fxch st(1)
            faddp st(1), st(0)
            fxch st(1)
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fcomp dword ptr [gFloat_00589830]
            fnstsw ax
            test ah, 0x41
            jne L0041d00c
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x40
            jne L0041cec4
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            fld dword ptr [ecx - 0x10]
            fld dword ptr [ecx - 0xc]
            fld dword ptr [ecx - 8]
            fld dword ptr [ecx - 0x28]
            _emit 0xd8
        _emit 0x4d
        _emit 0x00
            fadd dword ptr [esp + 0x34]
            fstp dword ptr [esp + 0x34]
            fld dword ptr [ecx - 0x24]
            _emit 0xd8
        _emit 0x4d
        _emit 0x00
            fadd dword ptr [esp + 0x38]
            fstp dword ptr [esp + 0x38]
            fld dword ptr [ecx - 0x20]
            _emit 0xd8
        _emit 0x4d
        _emit 0x00
            fadd dword ptr [esp + 0x3c]
            fstp dword ptr [esp + 0x3c]
            fxch st(5)
            fmulp st(2), st(0)
            fxch st(3)
            fmulp st(3), st(0)
            fst dword ptr [esp + 0x6c]
            fadd dword ptr [esp + 0x60]
            fxch st(2)
            fst dword ptr [esp + 0x70]
            fadd dword ptr [esp + 0x64]
            fxch st(2)
            fstp dword ptr [esp + 0x60]
            fmulp st(2), st(0)
            fstp dword ptr [esp + 0x64]
            fld dword ptr [esp + 0x14]
            _emit 0xd8
        _emit 0x45
        _emit 0x00
            fxch st(1)
            fst dword ptr [esp + 0x74]
            fadd dword ptr [esp + 0x68]
            fxch st(1)
            fstp dword ptr [esp + 0x14]
            fstp dword ptr [esp + 0x68]
    L0041cec4:
            fld dword ptr [edx + 0x14]
            fadd dword ptr [ecx - 0x28]
            mov eax, dword ptr [esp + 0x58]
            test edi, edi
            _emit 0xd9
        _emit 0x1b
            fld dword ptr [edx + 0x18]
            fadd dword ptr [ecx - 0x24]
            _emit 0xd9
        _emit 0x18
            fld dword ptr [edx + 0x1c]
            fadd dword ptr [ecx - 0x20]
            mov edx, dword ptr [esp + 0x5c]
            _emit 0xd9
        _emit 0x1a
            je L0041cfb9
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x40
            jne L0041cf95
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            fld dword ptr [ecx - 4]
            _emit 0xd9
        _emit 0x01
            fld dword ptr [ecx + 4]
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            fld dword ptr [ecx - 0x1c]
            fxch st(2)
            fmulp st(2), st(0)
            fxch st(1)
            fadd dword ptr [esp + 0x4c]
            fstp dword ptr [esp + 0x4c]
            fld dword ptr [ecx - 0x18]
            fxch st(1)
            fmulp st(1), st(0)
            fadd dword ptr [esp + 0x50]
            fstp dword ptr [esp + 0x50]
            fld dword ptr [ecx - 0x14]
            _emit 0xd8
        _emit 0x4d
        _emit 0x00
            fxch st(4)
            fchs
            fxch st(4)
            fadd dword ptr [esp + 0x54]
            fxch st(3)
            fmul st(0), st(4)
            fxch st(2)
            fmul st(0), st(4)
            fxch st(2)
            fst dword ptr [esp + 0x6c]
            fadd dword ptr [esp + 0xa4]
            fxch st(2)
            fst dword ptr [esp + 0x70]
            fadd dword ptr [esp + 0xa8]
            fxch st(3)
            fstp dword ptr [esp + 0x54]
            fxch st(1)
            fstp dword ptr [esp + 0xa4]
            fmul st(0), st(2)
            fxch st(1)
            fstp dword ptr [esp + 0xa8]
            fstp dword ptr [esp + 0x74]
            fstp st(0)
            fld dword ptr [esp + 0x74]
            fadd dword ptr [esp + 0xac]
            fstp dword ptr [esp + 0xac]
    L0041cf95:
            fld dword ptr [edi + 0x14]
            fadd dword ptr [ecx - 0x1c]
            mov eax, dword ptr [esp + 0x40]
            mov edx, dword ptr [esp + 0x44]
            _emit 0xd9
        _emit 0x18
            fld dword ptr [edi + 0x18]
            fadd dword ptr [ecx - 0x18]
            mov eax, dword ptr [esp + 0x48]
            _emit 0xd9
        _emit 0x1a
            fld dword ptr [edi + 0x1c]
            fadd dword ptr [ecx - 0x14]
            _emit 0xd9
        _emit 0x18
    L0041cfb9:
            mov eax, dword ptr [esp + 0x1c]
            mov edx, dword ptr [esp + 0x58]
            mov edi, dword ptr [esp + 0x5c]
            inc eax
            mov dword ptr [esp + 0x1c], eax
            mov eax, 0xc
            add edx, eax
            add edi, eax
            mov dword ptr [esp + 0x58], edx
            mov edx, dword ptr [esp + 0x40]
            add edx, eax
            mov dword ptr [esp + 0x5c], edi
            mov edi, dword ptr [esp + 0x44]
            mov dword ptr [esp + 0x40], edx
            mov edx, dword ptr [esp + 0x48]
            add ebx, eax
            add edi, eax
            add edx, eax
            mov dword ptr [esp + 0x48], edx
            mov edx, dword ptr [esp + 0x30]
            mov dword ptr [esp + 0x44], edi
            mov byte ptr [esp + edx + 0x160], 1
            jmp L0041d216
    L0041d00c:
            mov edi, dword ptr [ecx - 0x34]
            mov eax, dword ptr [esi + 4]
            cmp edi, eax
            jne L0041d216
            cmp edx, dword ptr [esi + 8]
            jne L0041d216
            fld dword ptr [esi + 0x34]
            fld dword ptr [ecx + 4]
            fld dword ptr [ecx - 4]
            _emit 0xd9
        _emit 0x01
            fxch st(3)
            fmulp st(2), st(0)
            fmul dword ptr [esi + 0x2c]
            faddp st(1), st(0)
            fxch st(1)
            fmul dword ptr [esi + 0x30]
            faddp st(1), st(0)
            fcomp dword ptr [gFloat_00589834]
            fnstsw ax
            test ah, 1
            je L0041d216
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x40
            jne L0041d191
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            fld dword ptr [ecx - 0x1c]
            fxch st(3)
            fmulp st(3), st(0)
            fxch st(2)
            fadd dword ptr [esp + 0x34]
            fstp dword ptr [esp + 0x34]
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            fld dword ptr [ecx - 0x18]
            fxch st(2)
            fmulp st(2), st(0)
            fxch st(1)
            fadd dword ptr [esp + 0x38]
            fstp dword ptr [esp + 0x38]
            fld dword ptr [ecx - 0x14]
            fxch st(2)
            fmulp st(2), st(0)
            fxch st(2)
            fchs
            fxch st(1)
            fadd dword ptr [esp + 0x3c]
            fld dword ptr [ecx - 4]
            fmul st(0), st(2)
            fxch st(1)
            fstp dword ptr [esp + 0x3c]
            _emit 0xd9
        _emit 0x01
            fmul st(0), st(2)
            fxch st(1)
            fadd dword ptr [esp + 0x60]
            fxch st(1)
            fadd dword ptr [esp + 0x64]
            fld dword ptr [ecx + 4]
            fxch st(2)
            fstp dword ptr [esp + 0x60]
            fld dword ptr [ecx - 0x28]
            fxch st(1)
            fstp dword ptr [esp + 0x64]
            fld dword ptr [ecx - 0x24]
            fxch st(2)
            fmul st(0), st(3)
            fadd dword ptr [esp + 0x68]
            fstp dword ptr [esp + 0x68]
            fld dword ptr [ecx - 0x20]
            fxch st(1)
            _emit 0xd8
        _emit 0x4d
        _emit 0x00
            fxch st(2)
            _emit 0xd8
        _emit 0x4d
        _emit 0x00
            fxch st(1)
            fxch st(4)
            fxch st(2)
            fxch st(3)
            fxch st(1)
            fxch st(3)
            fadd dword ptr [esp + 0x4c]
            fxch st(3)
            fadd dword ptr [esp + 0x50]
            fxch st(3)
            fstp dword ptr [esp + 0x4c]
            fxch st(1)
            fmulp st(3), st(0)
            fxch st(1)
            fstp dword ptr [esp + 0x50]
            fld dword ptr [ecx - 0x10]
            fxch st(2)
            fadd dword ptr [esp + 0x54]
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            fmulp st(3), st(0)
            fstp dword ptr [esp + 0x54]
            fxch st(1)
            fstp dword ptr [esp + 0x6c]
            fstp st(0)
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            fld dword ptr [ecx - 0xc]
            fld dword ptr [ecx - 8]
            fxch st(1)
            _emit 0xd8
        _emit 0x4d
        _emit 0x00
            fxch st(1)
            fxch st(2)
            fxch st(1)
            fxch st(1)
            fmulp st(2), st(0)
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x6c]
            fadd dword ptr [esp + 0xa4]
            fxch st(1)
            _emit 0xd8
        _emit 0x45
        _emit 0x00
            fxch st(2)
            fst dword ptr [esp + 0x70]
            fadd dword ptr [esp + 0xa8]
            fxch st(3)
            fst dword ptr [esp + 0x74]
            fadd dword ptr [esp + 0xac]
            fxch st(1)
            fstp dword ptr [esp + 0xa4]
            fxch st(2)
            fstp dword ptr [esp + 0xa8]
            fstp dword ptr [esp + 0x14]
            fstp dword ptr [esp + 0xac]
    L0041d191:
            fld dword ptr [edi + 0x14]
            fadd dword ptr [ecx - 0x1c]
            mov eax, dword ptr [esp + 0x1c]
            add ebx, 0xc
            inc eax
            mov dword ptr [esp + 0x1c], eax
            mov eax, dword ptr [esp + 0x30]
            fstp dword ptr [ebx - 0xc]
            fld dword ptr [edi + 0x18]
            fadd dword ptr [ecx - 0x18]
            mov byte ptr [esp + eax + 0x160], 1
            mov eax, dword ptr [esp + 0x58]
            add eax, 0xc
            mov dword ptr [esp + 0x58], eax
            fstp dword ptr [eax - 0xc]
            fld dword ptr [edi + 0x1c]
            fadd dword ptr [ecx - 0x14]
            mov eax, dword ptr [esp + 0x5c]
            add eax, 0xc
            mov dword ptr [esp + 0x5c], eax
            fstp dword ptr [eax - 0xc]
            fld dword ptr [edx + 0x14]
            fadd dword ptr [ecx - 0x28]
            mov eax, dword ptr [esp + 0x40]
            add eax, 0xc
            mov dword ptr [esp + 0x40], eax
            fstp dword ptr [eax - 0xc]
            fld dword ptr [edx + 0x18]
            fadd dword ptr [ecx - 0x24]
            mov eax, dword ptr [esp + 0x44]
            add eax, 0xc
            mov dword ptr [esp + 0x44], eax
            fstp dword ptr [eax - 0xc]
            fld dword ptr [edx + 0x1c]
            fadd dword ptr [ecx - 0x20]
            mov eax, dword ptr [esp + 0x48]
            add eax, 0xc
            mov dword ptr [esp + 0x48], eax
            fstp dword ptr [eax - 0xc]
    L0041d216:
            mov eax, dword ptr [esp + 0x30]
            mov edx, dword ptr [esp + 0x1b4]
            inc eax
            add ebp, 4
            add ecx, 0x60
            cmp eax, edx
            mov dword ptr [esp + 0x30], eax
            jl L0041cdc4
    L0041d234:
            fld dword ptr [esp + 0x34]
            fdiv dword ptr [esp + 0x14]
            mov eax, dword ptr [esi + 4]
            mov edx, dword ptr [esi + 8]
            test edx, edx
            fld dword ptr [esp + 0x3c]
            fld dword ptr [esp + 0x38]
            fdiv dword ptr [esp + 0x14]
            fxch st(1)
            fdiv dword ptr [esp + 0x14]
            fxch st(2)
            fst dword ptr [esp + 0x34]
            fxch st(1)
            fstp dword ptr [esp + 0x38]
            fxch st(1)
            fstp dword ptr [esp + 0x3c]
            fadd dword ptr [eax + 0x14]
            fld dword ptr [esp + 0x38]
            fld dword ptr [esp + 0x3c]
            fxch st(2)
            fstp dword ptr [esp + 0x34]
            fadd dword ptr [eax + 0x18]
            fstp dword ptr [esp + 0x38]
            fadd dword ptr [eax + 0x1c]
            fstp dword ptr [esp + 0x3c]
            je L0041d2d8
            fld dword ptr [esp + 0x4c]
            fld dword ptr [esp + 0x50]
            fld dword ptr [esp + 0x54]
            fxch st(2)
            fdiv dword ptr [esp + 0x14]
            fxch st(1)
            fdiv dword ptr [esp + 0x14]
            fxch st(2)
            fdiv dword ptr [esp + 0x14]
            fxch st(1)
            fstp dword ptr [esp + 0x4c]
            fxch st(1)
            fstp dword ptr [esp + 0x50]
            fstp dword ptr [esp + 0x54]
            fld dword ptr [edx + 0x14]
            fadd dword ptr [esp + 0x4c]
            fstp dword ptr [esp + 0x4c]
            fld dword ptr [edx + 0x18]
            fadd dword ptr [esp + 0x50]
            fstp dword ptr [esp + 0x50]
            fld dword ptr [edx + 0x1c]
            fadd dword ptr [esp + 0x54]
            fstp dword ptr [esp + 0x54]
    L0041d2d8:
            mov edi, dword ptr [esp + 0x14]
            test eax, eax
            je L0041d316
            mov ecx, dword ptr [eax + 0x23c]
            test ecx, ecx
            je L0041d316
            cmp byte ptr [eax + 0x238], 1
            jne L0041d316
            cmp dword ptr [ecx + 0xc], 8
            jne L0041d316
            fld dword ptr [esp + 0x14]
            fcomp dword ptr [gFloat_00589808]
            fnstsw ax
            test ah, 0x41
            jne L0041d356
            lea edx, [esp + 0x60]
            push edi
            push edx
            lea edx, [esp + 0x3c]
            jmp L0041d351
    L0041d316:
            test edx, edx
            je L0041d356
            mov ecx, dword ptr [edx + 0x23c]
            test ecx, ecx
            je L0041d356
            cmp byte ptr [edx + 0x238], 1
            jne L0041d356
            cmp dword ptr [ecx + 0xc], 8
            jne L0041d356
            fld dword ptr [esp + 0x14]
            fcomp dword ptr [gFloat_00589808]
            fnstsw ax
            test ah, 0x41
            jne L0041d356
            lea eax, [esp + 0xa4]
            push edi
            push eax
            lea edx, [esp + 0x54]
    L0041d351:
            call FUN_0045c910
    L0041d356:
            mov edx, dword ptr [esi + 4]
            test edx, edx
            je L0041d8da
            mov ecx, dword ptr [edx + 0x23c]
            test ecx, ecx
            je L0041d8da
            cmp byte ptr [edx + 0x238], 1
            jne L0041d8da
            fld dword ptr [esp + 0x14]
            fcomp dword ptr [gFloat_00589808]
            fnstsw ax
            test ah, 0x41
            jne L0041d8da
            mov edi, dword ptr [esi + 8]
            test edi, edi
            je L0041d58f
            mov eax, dword ptr [edi + 0x23c]
            test eax, eax
            je L0041d58f
            cmp byte ptr [edi + 0x238], 1
            jne L0041d58f
            mov edx, dword ptr [edx]
            mov edi, dword ptr [esp + 0x1c]
            push edx
            lea edx, [esp + 0x104]
            push edx
            push edi
            push eax
            lea eax, [esp + 0x70]
            push eax
            lea edx, [esp + 0x48]
            call FUN_0041deb0
            mov eax, dword ptr [esi + 8]
            lea edx, [esp + 0x130]
            mov ecx, dword ptr [eax]
            push ecx
            mov ecx, dword ptr [esi + 4]
            push edx
            push edi
            mov edx, dword ptr [ecx + 0x23c]
            lea ecx, [esp + 0xb0]
            push edx
            push ecx
            mov ecx, dword ptr [eax + 0x23c]
            lea edx, [esp + 0x60]
            call FUN_0041deb0
            mov edx, dword ptr [esi + 8]
            mov eax, dword ptr [esi + 4]
            mov edx, dword ptr [edx + 0x23c]
            mov ecx, dword ptr [eax + 0x23c]
            call CrashEarnings
            mov ecx, dword ptr [esi + 4]
            fld dword ptr [ecx + 0x68]
            fld dword ptr [ecx + 0x6c]
            fld dword ptr [ecx + 0x70]
            fld st(2)
            fmul st(0), st(3)
            fld st(2)
            fmul st(0), st(3)
            faddp st(1), st(0)
            fld st(1)
            fmul st(0), st(2)
            faddp st(1), st(0)
            fcomp qword ptr [gDouble_00589838]
            fstp st(0)
            fnstsw ax
            fstp st(0)
            test ah, 0x41
            fstp st(0)
            je L0041d491
            mov eax, dword ptr [esi + 8]
            fld dword ptr [eax + 0x68]
            fld dword ptr [eax + 0x6c]
            fld dword ptr [eax + 0x70]
            fxch st(2)
            fst dword ptr [esp + 0x10]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            fcomp qword ptr [gDouble_00589838]
            fnstsw ax
            test ah, 0x41
            fstp st(0)
            jne L0041d8da
    L0041d491:
            mov eax, dword ptr [esi + 8]
            add ecx, 0x8c
            push ecx
            lea ecx, [esp + 0x64]
            fld dword ptr [eax + 0x68]
            fadd st(0), st(0)
            lea edx, [esp + 0x28]
            push ecx
            push edx
            fstp dword ptr [esp + 0xc0]
            fld dword ptr [eax + 0x6c]
            fadd st(0), st(0)
            fstp dword ptr [esp + 0xc4]
            fld dword ptr [eax + 0x70]
            fadd st(0), st(0)
            fld dword ptr [esp + 0xc0]
            fmul dword ptr [gFloat_00589650]
            fstp dword ptr [esp + 0xc0]
            fld dword ptr [esp + 0xc4]
            fmul dword ptr [gFloat_00589650]
            fstp dword ptr [esp + 0xc4]
            fmul dword ptr [gFloat_00589650]
            fstp dword ptr [esp + 0xc8]
            call BrMatrix34ApplyV
            mov eax, dword ptr [esi + 4]
            add esp, 0xc
            add eax, 0x8c
            lea ecx, [esp + 0x34]
            push eax
            lea edx, [esp + 0xc4]
            push ecx
            push edx
            call BrMatrix34ApplyP
            fld dword ptr [esp + 0x30]
            fmul qword ptr [gDouble_00589628]
            fstp dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x34]
            fmul qword ptr [gDouble_00589628]
            fstp dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x38]
            mov eax, dword ptr [esi + 8]
            mov edx, dword ptr [esi + 4]
            fmul qword ptr [gDouble_00589628]
            fstp dword ptr [esp + 0x38]
            mov ecx, dword ptr [eax + 0x23c]
            mov eax, dword ptr [edx + 0x23c]
            add esp, 0xc
            lea edx, [esp + 0xb4]
            mov ebp, 1
            push ecx
            lea ecx, [esp + 0x28]
            push eax
            push ecx
            lea ecx, [esp + 0xcc]
            call CreateSparkShower
            lea edx, [esp + 0xc0]
            lea ecx, [esp + 0x24]
            push 0
            call CrashNoise
            jmp L0041d8e1
    L0041d58f:
            mov edx, dword ptr [edx]
            lea eax, [esp + 0x100]
            push edx
            mov edx, dword ptr [esp + 0x20]
            push eax
            push edx
            lea eax, [esp + 0x6c]
            push 0
            push eax
            lea edx, [esp + 0x48]
            call FUN_0041deb0
            mov eax, dword ptr [esi + 8]
            test eax, eax
            jne L0041d8da
            mov eax, dword ptr [esi + 0xc]
            test eax, eax
            je L0041d8da
            mov ecx, dword ptr [esi + 4]
            fld dword ptr [ecx + 0x6c]
            fcomp dword ptr [gFloat_00589840]
            fnstsw ax
            test ah, 1
            je L0041d600
            fld dword ptr [esp + 0x60]
            fld dword ptr [esp + 0x64]
            fld dword ptr [esp + 0x68]
            fxch st(2)
            fadd st(0), st(0)
            fxch st(1)
            fadd st(0), st(0)
            fxch st(2)
            fadd st(0), st(0)
            fxch st(1)
            fstp dword ptr [esp + 0x60]
            fxch st(1)
            fstp dword ptr [esp + 0x64]
            fstp dword ptr [esp + 0x68]
    L0041d600:
            mov ecx, dword ptr [ecx + 0x23c]
            xor edx, edx
            call CrashEarnings
            mov ecx, dword ptr [esi + 4]
            fld dword ptr [ecx + 0x68]
            fld dword ptr [ecx + 0x6c]
            fld dword ptr [ecx + 0x70]
            fxch st(2)
            fst dword ptr [esp + 0x10]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            fcomp qword ptr [gDouble_00589838]
            fnstsw ax
            test ah, 0x41
            fstp st(0)
            jne L0041d8da
            fld dword ptr [ecx + 0x7c]
            fld dword ptr [ecx + 0x78]
            fmul dword ptr [esp + 0x3c]
            fxch st(1)
            fmul dword ptr [esp + 0x38]
            lea edx, [ecx + 0x8c]
            lea eax, [esp + 0x6c]
            fsubp st(1), st(0)
            push edx
            lea edx, [esp + 0xb8]
            push eax
            push edx
            fstp dword ptr [esp + 0x78]
            fld dword ptr [ecx + 0x74]
            fld dword ptr [ecx + 0x7c]
            fmul dword ptr [esp + 0x40]
            fxch st(1)
            fmul dword ptr [esp + 0x48]
            fsubp st(1), st(0)
            fstp dword ptr [esp + 0x7c]
            fld dword ptr [ecx + 0x78]
            fld dword ptr [ecx + 0x74]
            fmul dword ptr [esp + 0x44]
            fxch st(1)
            fmul dword ptr [esp + 0x40]
            fsubp st(1), st(0)
            fstp dword ptr [esp + 0x80]
            fld dword ptr [ecx + 0x1a8]
            fadd dword ptr [esp + 0x78]
            fstp dword ptr [esp + 0x78]
            fld dword ptr [ecx + 0x1ac]
            fadd dword ptr [esp + 0x7c]
            fstp dword ptr [esp + 0x7c]
            fld dword ptr [ecx + 0x1b0]
            fadd dword ptr [esp + 0x80]
            fstp dword ptr [esp + 0x80]
            call BrMatrix34ApplyV
            mov eax, dword ptr [esi + 4]
            add esp, 0xc
            add eax, 0x8c
            lea ecx, [esp + 0x60]
            push eax
            lea edx, [esp + 0x28]
            push ecx
            push edx
            call BrMatrix34ApplyV
            mov eax, dword ptr [esi + 4]
            add esp, 0xc
            add eax, 0x8c
            lea ecx, [esp + 0x34]
            push eax
            lea edx, [esp + 0xc4]
            push ecx
            push edx
            call BrMatrix34ApplyP
            fld dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x38]
            fxch st(2)
            fmul qword ptr [gDouble_00589628]
            fxch st(1)
            fmul qword ptr [gDouble_00589628]
            fxch st(2)
            fmul qword ptr [gDouble_00589628]
            fxch st(1)
            fstp dword ptr [esp + 0x30]
            add esp, 0xc
            mov eax, dword ptr [esi + 0xc]
            fxch st(1)
            fstp dword ptr [esp + 0x28]
            fstp dword ptr [esp + 0x2c]
            mov ecx, dword ptr [eax]
            mov edx, dword ptr [ecx + 4]
            movsx edi, byte ptr [edx]
            sub edi, 0x2f
            js L0041d765
            cmp edi, 9
            jle L0041d767
    L0041d765:
            xor edi, edi
    L0041d767:
            mov ecx, dword ptr [esi + 4]
            lea ebx, [edi + edi*4]
            shl ebx, 3
            mov ebp, 1
            mov eax, dword ptr [ebx + gCurrent_race+0xf24]
            mov dword ptr [esp + 0x18], eax
            mov eax, dword ptr [ecx + 0x23c]
            test eax, eax
            je L0041d78f
            cmp dword ptr [eax + 0xc], 5
            jg L0041d79b
    L0041d78f:
            test dword ptr [eax + 0x100], 0x200000
            je L0041d7b9
    L0041d79b:
            mov edx, dword ptr [esp + 0x18]
            push eax
            lea eax, [esp + 0x28]
            push edx
            push eax
            lea edx, [esp + 0xc0]
            lea ecx, [esp + 0xcc]
            call CreateSparks
    L0041d7b9:
            push edi
            lea edx, [esp + 0xc4]
            lea ecx, [esp + 0x28]
            call CrashNoise
            fld dword ptr [esp + 0xb8]
            fld dword ptr [esp + 0xb4]
            fmul dword ptr [esp + 0xb4]
            fld dword ptr [esp + 0xbc]
            fxch st(2)
            fmul dword ptr [esp + 0xb8]
            fxch st(2)
            fmul dword ptr [esp + 0xbc]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fsqrt
            fmul dword ptr [gFloat_005896d8]
            call _ftol
            mov dword ptr [esp + 0x10], eax
            fild dword ptr [esp + 0x10]
            fmul qword ptr [gDouble_00589628]
            call _ftol
            mov ecx, dword ptr [ebx + gCurrent_race+0xf20]
            mov edi, eax
            cmp ecx, -1
            je L0041d8e1
            mov ecx, dword ptr [gINT_00679400]
            test ecx, ecx
            je L0041d844
            call DRS3SoundStillPlaying
            test eax, eax
            jne L0041d8bd
    L0041d844:
            cmp edi, 0x1e
            jle L0041d8bd
            push 0x10000
            mov edx, 0x14000
            mov ecx, 0xc000
            mov dword ptr [esp + 0xec], 0
            mov dword ptr [esp + 0xf0], 0
            mov dword ptr [esp + 0xf4], 0
            call IRandomBetween
            lea ecx, [esp + 0xec]
            lea edx, [esp + 0xc4]
            push eax
            push edi
            push 1
            push ecx
            push edx
            mov edx, 2
            xor ecx, ecx
            call IRandomBetween
            mov edx, dword ptr [eax*4 + gScrape_sound_id]
            mov ecx, dword ptr [gXXX_outlet]
            call DRS3StartSound3D
            mov dword ptr [gINT_00679400], eax
            mov dword ptr [gINT_00679404], edi
            jmp L0041d8e1
    L0041d8bd:
            cmp edi, dword ptr [gINT_00679404]
            jle L0041d8e1
            mov ecx, dword ptr [gINT_00679400]
            mov edx, edi
            call DRS3ChangeVolume
            mov dword ptr [gINT_00679404], edi
            jmp L0041d8e1
    L0041d8da:
            mov ebp, dword ptr [esp + 0x94]
    L0041d8e1:
            fld dword ptr [esp + 0x14]
            fcomp dword ptr [gFloat_0058969c]
            fnstsw ax
            test ah, 0x41
            jne L0041d9fd
            mov ecx, dword ptr [esi + 4]
            test ecx, ecx
            je L0041d97b
            mov eax, dword ptr [ecx + 0x23c]
            test eax, eax
            je L0041d97b
            mov al, byte ptr [ecx + 0x238]
            cmp al, 2
            jb L0041d97b
            cmp al, 4
            ja L0041d97b
            mov eax, dword ptr [esi + 8]
            test eax, eax
            je L0041d934
            mov edx, dword ptr [eax + 0x23c]
            test edx, edx
            je L0041d934
            mov al, byte ptr [eax + 0x238]
            cmp al, 2
            jb L0041d934
            cmp al, 4
            jbe L0041d97b
    L0041d934:
            add ecx, 0x8c
            lea eax, [esp + 0x34]
            push ecx
            lea ecx, [esp + 0xc4]
            push eax
            push ecx
            call BrMatrix34ApplyP
            mov edi, dword ptr [esp + 0x2c]
            mov eax, dword ptr [esp + 0xbc]
            add esp, 0xc
            lea edx, [esp + 0xc0]
            mov ecx, dword ptr [eax + edi*4]
            push edx
            mov edx, dword ptr [esi + 0xc]
            push ecx
            mov ecx, dword ptr [esi + 4]
            push edx
            mov edx, dword ptr [esi + 8]
            call FUN_004d2320
            jmp L0041da01
    L0041d97b:
            mov eax, dword ptr [esi + 8]
            test eax, eax
            je L0041d9fd
            mov edx, dword ptr [eax + 0x23c]
            test edx, edx
            je L0041d9fd
            mov dl, byte ptr [eax + 0x238]
            cmp dl, 2
            jb L0041d9fd
            cmp dl, 4
            ja L0041d9fd
            test ecx, ecx
            je L0041d9ba
            mov edx, dword ptr [ecx + 0x23c]
            test edx, edx
            je L0041d9ba
            mov cl, byte ptr [ecx + 0x238]
            cmp cl, 2
            jb L0041d9ba
            cmp cl, 4
            jbe L0041d9fd
    L0041d9ba:
            add eax, 0x8c
            lea ecx, [esp + 0xc0]
            push eax
            lea eax, [esp + 0x50]
            push eax
            push ecx
            call BrMatrix34ApplyP
            mov edi, dword ptr [esp + 0x2c]
            mov eax, dword ptr [esp + 0xbc]
            add esp, 0xc
            lea edx, [esp + 0xc0]
            mov ecx, dword ptr [eax + edi*4]
            push edx
            mov edx, dword ptr [esi + 0xc]
            push ecx
            mov ecx, dword ptr [esi + 8]
            push edx
            mov edx, dword ptr [esi + 4]
            call FUN_004d2320
            jmp L0041da01
    L0041d9fd:
            mov edi, dword ptr [esp + 0x20]
    L0041da01:
            fld dword ptr [esp + 0x14]
            fcomp dword ptr [gFloat_00589844]
            fnstsw ax
            test ah, 0x41
            jne L0041db6c
            mov ecx, dword ptr [esi + 4]
            test ecx, ecx
            je L0041dabe
            cmp byte ptr [ecx + 0x238], 0x10
            jne L0041dabe
            lea eax, [esp + 0x60]
            lea edx, [esp + 0x100]
            push eax
            push edx
            mov edx, dword ptr [esp + 0x24]
            call FUN_0042d1e0
            mov eax, dword ptr [esi + 4]
            lea ecx, [esp + 0x60]
            add eax, 0x8c
            lea edx, [esp + 0x24]
            push eax
            push ecx
            push edx
            call BrMatrix34ApplyV
            mov eax, dword ptr [esi + 4]
            add esp, 0xc
            add eax, 0x8c
            lea ecx, [esp + 0x34]
            push eax
            lea edx, [esp + 0xc4]
            push ecx
            push edx
            call BrMatrix34ApplyP
            fld dword ptr [esp + 0x30]
            fmul qword ptr [gDouble_00589628]
            fstp dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x34]
            fmul qword ptr [gDouble_00589628]
            fstp dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x38]
            fmul qword ptr [gDouble_00589628]
            fstp dword ptr [esp + 0x38]
            add esp, 0xc
            lea edx, [esp + 0xc0]
            lea ecx, [esp + 0x24]
            mov ebp, 1
            push 0
            call CrashNoise
    L0041dabe:
            mov ecx, dword ptr [esi + 8]
            test ecx, ecx
            je L0041db6c
            cmp byte ptr [ecx + 0x238], 0x10
            jne L0041db6c
            lea eax, [esp + 0xa4]
            lea edx, [esp + 0x130]
            push eax
            push edx
            mov edx, dword ptr [esp + 0x24]
            call FUN_0042d1e0
            mov eax, dword ptr [esi + 8]
            lea ecx, [esp + 0xa4]
            add eax, 0x8c
            lea edx, [esp + 0x24]
            push eax
            push ecx
            push edx
            call BrMatrix34ApplyV
            mov eax, dword ptr [esi + 8]
            add esp, 0xc
            add eax, 0x8c
            lea ecx, [esp + 0x4c]
            push eax
            lea edx, [esp + 0xc4]
            push ecx
            push edx
            call BrMatrix34ApplyP
            fld dword ptr [esp + 0x30]
            fmul qword ptr [gDouble_00589628]
            fstp dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x34]
            fmul qword ptr [gDouble_00589628]
            fstp dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x38]
            fmul qword ptr [gDouble_00589628]
            fstp dword ptr [esp + 0x38]
            add esp, 0xc
            lea edx, [esp + 0xc0]
            lea ecx, [esp + 0x24]
            mov ebp, 1
            push 0
            call CrashNoise
    L0041db6c:
            fld dword ptr [esp + 0x14]
            fcomp dword ptr [gFloat_00589848]
            fnstsw ax
            test ah, 0x41
            jne L0041dbaa
            mov ecx, dword ptr [esi + 4]
            test ecx, ecx
            je L0041db8d
            cmp byte ptr [ecx + 0x238], 0x40
            je L0041db9d
    L0041db8d:
            mov eax, dword ptr [esi + 8]
            test eax, eax
            je L0041dbaa
            cmp byte ptr [eax + 0x238], 0x40
            jne L0041dbaa
    L0041db9d:
            mov eax, dword ptr [esp + 0x14]
            mov edx, dword ptr [esi + 8]
            push eax
            call CollideShitMine
    L0041dbaa:
            fld dword ptr [gPinball_factor]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x40
            jne L0041dd7b
            mov eax, dword ptr [esi + 8]
            test eax, eax
            jne L0041dd7b
            fld dword ptr [esp + 0x14]
            fcomp dword ptr [gFloat_0058984c]
            fnstsw ax
            test ah, 0x41
            jne L0041dd7b
            test ebp, ebp
            jne L0041dc35
            mov ecx, dword ptr [esi + 4]
            lea edx, [esp + 0x60]
            add ecx, 0x8c
            lea eax, [esp + 0x24]
            push ecx
            push edx
            push eax
            call BrMatrix34ApplyV
            fld dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x38]
            fxch st(2)
            fmul qword ptr [gDouble_00589628]
            fxch st(1)
            fmul qword ptr [gDouble_00589628]
            fxch st(2)
            fmul qword ptr [gDouble_00589628]
            fxch st(1)
            fstp dword ptr [esp + 0x30]
            fxch st(1)
            fstp dword ptr [esp + 0x34]
            add esp, 0xc
            fstp dword ptr [esp + 0x2c]
    L0041dc35:
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x24]
            fmul dword ptr [gPinball_factor]
            fld dword ptr [esp + 0x2c]
            fxch st(2)
            fmul dword ptr [gPinball_factor]
            mov ecx, dword ptr [esi + 4]
            fld dword ptr [ecx + 4]
            fld dword ptr [ecx + 4]
            fxch st(4)
            fmul dword ptr [gPinball_factor]
            fld dword ptr [ecx + 4]
            fxch st(2)
            fdivp st(4), st(0)
            fxch st(4)
            fdivp st(2), st(0)
            fdivp st(3), st(0)
            fxch st(1)
            fmul dword ptr [gFloat_0058f6a8]
            fxch st(1)
            fmul dword ptr [gFloat_0058f6a8]
            fxch st(2)
            fmul dword ptr [gFloat_0058f6a8]
            fld st(1)
            fld st(3)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(4)
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fld st(0)
            fcomp dword ptr [gFloat_005895b0]
            fxch st(2)
            fxch st(3)
            fxch st(2)
            fnstsw ax
            test ah, 0x41
            jne L0041dccc
            fdivr dword ptr [gFloat_005895b0]
            fld st(1)
            fxch st(4)
            fmul st(0), st(1)
            fxch st(3)
            fmul st(0), st(1)
            fxch st(4)
            fmul st(0), st(1)
            fxch st(3)
            fxch st(4)
            fxch st(3)
            fstp st(2)
    L0041dccc:
            fstp st(0)
            fld st(2)
            fadd dword ptr [ecx + 0x68]
            fld st(3)
            fld st(3)
            fxch st(1)
            fmul st(0), st(5)
            fld st(3)
            fxch st(2)
            fmul st(0), st(5)
            fxch st(3)
            fstp dword ptr [ecx + 0x68]
            mov eax, dword ptr [esi + 4]
            fxch st(1)
            fmul st(0), st(3)
            fxch st(4)
            fadd dword ptr [eax + 0x6c]
            fxch st(2)
            faddp st(1), st(0)
            fld st(2)
            fxch st(4)
            faddp st(1), st(0)
            fxch st(1)
            fstp dword ptr [eax + 0x6c]
            mov ecx, dword ptr [esi + 4]
            fcomp dword ptr [gOne]
            fxch st(1)
            fadd dword ptr [ecx + 0x70]
            fnstsw ax
            fstp dword ptr [ecx + 0x70]
            test ah, 0x41
            fstp st(0)
            fstp st(0)
            jne L0041dd7b
            mov esi, dword ptr [esi + 4]
            test esi, esi
            je L0041dd4f
            mov eax, dword ptr [esi + 0x23c]
            test eax, eax
            je L0041dd4f
            cmp byte ptr [esi + 0x238], 1
            jne L0041dd4f
            cmp dword ptr [eax + 0xc], 8
            jne L0041dd4f
            mov ecx, dword ptr [gXXX_outlet]
            mov edx, 0x2333
            call DRS3StartSound
            jmp L0041dd7b
    L0041dd4f:
            mov ecx, dword ptr [esi]
            push 0x10000
            push 0x10000
            push 0xff
            push 1
            add ecx, 0x50
            push offset gZero_v__car
            push ecx
            mov ecx, dword ptr [gXXX_outlet]
            mov edx, 0x2333
            call DRS3StartSound3D
    L0041dd7b:
            mov eax, dword ptr [esp + 0x1b4]
            inc edi
            cmp edi, eax
            mov dword ptr [esp + 0x20], edi
            jl L0041cbf1
    L0041dd8f:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            add esp, 0x1a0
            ret 4
    L0041dd9e:
            add eax, 0x8c
            lea ecx, [esp + 0x84]
            push eax
            lea eax, [esp + 0x7c]
            push eax
            push ecx
            call BrMatrix34ApplyP
            add esp, 0xc
            jmp L0041c72e
            nop
            nop
    }
#endif
}

#pragma inline_depth()

// FUNCTION: CARMA2_HW 0x0041e310
int C2_HOOK_FASTCALL ProcessJointForcesCallback(undefined4 param_1, undefined4 param_2, undefined4 param_3) {
    return 0;
}

static br_scalar Dot3(const br_vector3* a, const br_vector3* b) {
    return a->v[0] * b->v[0] + a->v[1] * b->v[1] + a->v[2] * b->v[2];
}

/* declared locally so the shared headers stay unmodified (codegen stability) */
void C2_HOOK_FASTCALL FreezeCamera(void);
void C2_HOOK_FASTCALL AddSplashToPipingSession(tPhysics_object* pCollision);
void C2_HOOK_FASTCALL AddExtendedSplashToPipingSession(tPhysics_object* pCollision, void* pArg2);
void C2_HOOK_FASTCALL PedPreCollisionStuff(void);
#define ePipe_chunk_splash 20
#define ePipe_chunk_extended_splash 59

// FUNCTION: CARMA2_HW 0x00414910
void C2_NAKED C2_HOOK_FASTCALL NewFacesListCallback(tPhysics_object* pCollision, undefined4* arg2) {
#ifndef CARPOCALYPSE2_MATCHING
    tFace_ref* pFace;
    br_bounds3 current_bounds;
    br_scalar old_d;
    float prop7;

    pFace = (tFace_ref*)arg2;
    old_d = pCollision->water_d;
    if (pCollision->owner == NULL) {
        return;
    }
    prop7 = PHILGetObjectProperty(pCollision, 7);
    if (pCollision->flags_0x238 != 1 && prop7 == gFlyCarZero) {
        return;
    }
    if (pCollision != NULL
        && pCollision->owner != NULL
        && pCollision->flags_0x238 == 1
        && ((tCar_spec*)pCollision->owner)->driver == eDriver_local_human
        && pCollision->water_d != 10000.f
        && gDouble_pling_water
        && BrVector3Dot(&pCollision->water_normal, &pCollision->field_0xf4.max) - pCollision->water_d <= gFlyCarZero) {
        gInTheSea = 1;
        FreezeCamera();
    }
    if (pFace != NULL && fabsf(pFace->normal.v[1]) > 0.9f) {
        BrVector3Copy(&pCollision->water_normal, &pFace->normal);
        if (pCollision->water_normal.v[1] < gFlyCarZero) {
            BrVector3Negate(&pCollision->water_normal, &pCollision->water_normal);
        }
        pCollision->water_d = (((pFace->v[0].v[2]) * (pCollision->water_normal.v[2])) + ((pFace->v[0].v[1]) * (pCollision->water_normal.v[1]))) + ((pFace->v[0].v[0]) * (pCollision->water_normal.v[0]));
        if (pCollision != NULL
            && pCollision->owner != NULL
            && pCollision->flags_0x238 == 1
            && ((tCar_spec*)pCollision->owner)->driver == eDriver_local_human) {
            if (pFace->material->identifier[1] == '!') {
                if (BrVector3Dot(&pCollision->field_0xf4.min, &pCollision->water_normal) - pCollision->water_d < gFlyCarZero) {
                    GetNewBoundingBox(&current_bounds, &pCollision->bb1, &pCollision->actor->t.t.mat);
                    if ((((pCollision->water_normal.v[0]) * (current_bounds.min.v[0])) + ((pCollision->water_normal.v[1]) * (current_bounds.min.v[1]))) + ((pCollision->water_normal.v[2]) * (current_bounds.min.v[2])) - pCollision->water_d < 0.f) {
                        gInTheSea = 1;
                        FreezeCamera();
                    }
                }
                gDouble_pling_water = 1;
            } else {
                gDouble_pling_water = 0;
            }
        }
    } else {
        pCollision->water_d = 10000.f;
        if (pCollision != NULL
            && pCollision->owner != NULL
            && pCollision->flags_0x238 == 1
            && ((tCar_spec*)pCollision->owner)->driver == eDriver_local_human) {
            gInTheSea = gInTheSea == 1 ? 2 : 0;
        }
    }
    if (fabs(old_d - pCollision->water_d) > 1e-05) {
        if (PHILGetObjectProperty(pCollision, 6) != gFlyCarZero) {
            ARStartPipingSession(ePipe_chunk_extended_splash);
            AddExtendedSplashToPipingSession(pCollision, pCollision);
            AREndPipingSession();
        }
        if (pCollision != NULL && pCollision->owner != NULL && pCollision->flags_0x238 == 1) {
            tCar_spec* owner = (tCar_spec*)pCollision->owner;
            if (owner != NULL && owner->driver > 5) {
                ARStartPipingSession(ePipe_chunk_splash);
                AddSplashToPipingSession(pCollision);
                AREndPipingSession();
                return;
            }
            ARStartPipingSession(ePipe_chunk_extended_splash);
            AddExtendedSplashToPipingSession(pCollision, pCollision->actor);
            AREndPipingSession();
            return;
        }
        if (pCollision != NULL && pCollision->owner != NULL && pCollision->flags_0x238 >= 2 && pCollision->flags_0x238 <= 4) {
            ARStartPipingSession(ePipe_chunk_extended_splash);
            AddExtendedSplashToPipingSession(pCollision, pCollision->owner);
            AREndPipingSession();
        }
    }
#else
    __asm {
            sub esp, 0x20
            push esi
            mov esi, ecx
            push edi
            mov edi, edx
            mov eax, dword ptr [esi + 0x250]
            mov dword ptr [esp + 0xc], eax
            mov eax, dword ptr [esi + 0x23c]
            test eax, eax
            je L00414c98
            mov edx, 7
            call PHILGetObjectProperty
            mov cl, byte ptr [esi + 0x238]
            cmp cl, 1
            je L00414959
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x40
            jne L00414c98
            jmp L0041495b
    L00414959:
            fstp st(0)
    L0041495b:
            test esi, esi
            je L004149d9
            mov eax, dword ptr [esi + 0x23c]
            test eax, eax
            je L004149d9
            cmp cl, 1
            jne L004149d9
            cmp dword ptr [eax + 0xc], 8
            jne L004149d9
            cmp dword ptr [esi + 0x250], 0x461c4000
            je L004149d9
            mov eax, dword ptr [gDouble_pling_water]
            test eax, eax
            je L004149d9
            fld dword ptr [esi + 0x248]
            fld dword ptr [esi + 0x104]
            fld dword ptr [esi + 0x244]
            fld dword ptr [esi + 0x100]
            fld dword ptr [esi + 0x24c]
            fxch st(3)
            fmulp st(4), st(0)
            fmulp st(1), st(0)
            faddp st(2), st(0)
            fmul dword ptr [esi + 0x108]
            faddp st(1), st(0)
            fsub dword ptr [esi + 0x250]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x41
            je L004149d9
            mov dword ptr [gInTheSea], 1
            call FreezeCamera
    L004149d9:
            test edi, edi
            je L00414b75
            fld dword ptr [edi + 0x38]
            fabs
            fcomp dword ptr [gMatchFloat_005895d4]
            fnstsw ax
            test ah, 0x41
            jne L00414b75
            mov ecx, dword ptr [edi + 0x34]
            mov dword ptr [esi + 0x244], ecx
            mov edx, dword ptr [edi + 0x38]
            mov dword ptr [esi + 0x248], edx
            mov eax, dword ptr [edi + 0x3c]
            fld dword ptr [esi + 0x248]
            fcomp dword ptr [gFlyCarZero]
            mov dword ptr [esi + 0x24c], eax
            fnstsw ax
            test ah, 1
            je L00414a4f
            fld dword ptr [esi + 0x244]
            fchs
            fstp dword ptr [esi + 0x244]
            fld dword ptr [esi + 0x248]
            fchs
            fstp dword ptr [esi + 0x248]
            fld dword ptr [esi + 0x24c]
            fchs
            fstp dword ptr [esi + 0x24c]
    L00414a4f:
            fld dword ptr [edi + 0xc]
            fld dword ptr [esi + 0x24c]
            fld dword ptr [edi + 8]
            fld dword ptr [esi + 0x248]
            fld dword ptr [edi + 4]
            fxch st(3)
            fmulp st(4), st(0)
            test esi, esi
            fmulp st(1), st(0)
            faddp st(2), st(0)
            fmul dword ptr [esi + 0x244]
            faddp st(1), st(0)
            fstp dword ptr [esp + 8]
            mov ecx, dword ptr [esp + 8]
            mov dword ptr [esi + 0x250], ecx
            je L00414bb3
            mov eax, dword ptr [esi + 0x23c]
            test eax, eax
            je L00414bb3
            cmp byte ptr [esi + 0x238], 1
            jne L00414bb3
            cmp dword ptr [eax + 0xc], 8
            jne L00414bb3
            mov edx, dword ptr [edi]
            mov eax, dword ptr [edx + 4]
            cmp byte ptr [eax + 1], 0x21
            jne L00414b69
            fld dword ptr [esi + 0xf8]
            fld dword ptr [esi + 0x248]
            fld dword ptr [esi + 0xf4]
            fld dword ptr [esi + 0x244]
            fld dword ptr [esi + 0xfc]
            fxch st(3)
            fmulp st(4), st(0)
            fmulp st(1), st(0)
            faddp st(2), st(0)
            fmul dword ptr [esi + 0x24c]
            faddp st(1), st(0)
            fsub dword ptr [esp + 8]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 1
            je L00414b5d
            mov ecx, dword ptr [esi]
            lea edx, [esi + 0x24]
            add ecx, 0x2c
            push ecx
            lea ecx, [esp + 0x14]
            call GetNewBoundingBox
            fld dword ptr [esi + 0x248]
            fld dword ptr [esi + 0x244]
            fld dword ptr [esi + 0x24c]
            fxch st(2)
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fsub dword ptr [esi + 0x250]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 1
            je L00414b5d
            mov dword ptr [gInTheSea], 1
            call FreezeCamera
    L00414b5d:
            mov dword ptr [gDouble_pling_water], 1
            jmp L00414bb3
    L00414b69:
            mov dword ptr [gDouble_pling_water], 0
            jmp L00414bb3
    L00414b75:
            test esi, esi
            mov dword ptr [esi + 0x250], 0x461c4000
            je L00414bb3
            mov eax, dword ptr [esi + 0x23c]
            test eax, eax
            je L00414bb3
            cmp byte ptr [esi + 0x238], 1
            jne L00414bb3
            cmp dword ptr [eax + 0xc], 8
            jne L00414bb3
            mov edx, dword ptr [gInTheSea]
            dec edx
            neg edx
            sbb edx, edx
            and edx, 0xfffffffe
            add edx, 2
            mov dword ptr [gInTheSea], edx
    L00414bb3:
            fld dword ptr [esp + 0xc]
            fsub dword ptr [esi + 0x250]
            fabs
            fcomp qword ptr [gMatchDouble_005895d8]
            fnstsw ax
            test ah, 0x41
            jne L00414c98
            mov edx, 6
            mov ecx, esi
            call PHILGetObjectProperty
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x40
            jne L00414c01
            mov ecx, 0x3b
            call ARStartPipingSession
            mov edx, esi
            mov ecx, esi
            call AddExtendedSplashToPipingSession
            call AREndPipingSession
    L00414c01:
            test esi, esi
            je L00414c98
            mov eax, dword ptr [esi + 0x23c]
            test eax, eax
            je L00414c60
            cmp byte ptr [esi + 0x238], 1
            jne L00414c60
            test eax, eax
            je L00414c42
            cmp dword ptr [eax + 0xc], 5
            jle L00414c42
            mov ecx, 0x14
            call ARStartPipingSession
            mov ecx, esi
            call AddSplashToPipingSession
            call AREndPipingSession
            pop edi
            pop esi
            add esp, 0x20
            ret
    L00414c42:
            mov ecx, 0x3b
            call ARStartPipingSession
            mov edx, dword ptr [esi]
            mov ecx, esi
            call AddExtendedSplashToPipingSession
            call AREndPipingSession
            pop edi
            pop esi
            add esp, 0x20
            ret
    L00414c60:
            test esi, esi
            je L00414c98
            mov eax, dword ptr [esi + 0x23c]
            test eax, eax
            je L00414c98
            mov al, byte ptr [esi + 0x238]
            cmp al, 2
            jb L00414c98
            cmp al, 4
            ja L00414c98
            mov ecx, 0x3b
            call ARStartPipingSession
            mov edx, dword ptr [esi + 0x23c]
            mov ecx, esi
            call AddExtendedSplashToPipingSession
            call AREndPipingSession
    L00414c98:
            pop edi
            pop esi
            add esp, 0x20
            ret
            nop
            nop
    }
#endif
}

#pragma auto_inline(off)
extern br_actor* gNon_track_actor;
extern void C2_HOOK_FASTCALL PHILSendDetachBit(int pFlags, void* pBit);
extern int C2_HOOK_FASTCALL PHILQueueDetachBit(tPhysics_object* pObject, void* pA, const br_vector3* pB, const br_vector3* pC);
extern void C2_HOOK_FASTCALL ResetCarSpecialVolume(tPhysics_object* pObject);
int C2_HOOK_FASTCALL FUN_00420310(tPhysics_object* pObject);
int C2_HOOK_FASTCALL FUN_00420360(tPhysics_object* pObject);

// FUNCTION: CARMA2_HW 0x0041ff20
tNon_car_spec* C2_HOOK_FASTCALL DoPullActorFromWorld(br_actor* actor) {
    /* translated from the retail executable: turns a piece of scenery into a physics object */
    tNon_car_spec* non_car = NULL;
    tNon_car_spec* spec;
    tPhysics_object* object;
    const char* name;
    int index;
    int i;

    if (actor->type_data != NULL) {
        return NULL;
    }
    name = actor->identifier;
    index = gNon_car_spec_indices[10 * (name[1] - '0') + (name[2] - '0')];
    if (index != 0) {
        spec = &gProgram_state.non_cars[40 + index - 1];
        if (spec->driver != 4) {
            non_car = spec;
        } else {
            /* the type's own slot is already loose: clone it into one of the 40 spares */
            for (i = 0; i < 40; i++) {
                if (gProgram_state.non_cars[i].driver == 0) {
                    non_car = &gProgram_state.non_cars[i];
                    object = non_car->collision_info;
                    memcpy(object, spec->collision_info, sizeof(*object));
                    memcpy(non_car, spec, sizeof(*non_car));
                    non_car->collision_info = object;
                    break;
                }
            }
        }
    }
    if (non_car == NULL) {
        actor->identifier[1] = 'x'; /* do not try again */
        return NULL;
    }

    actor->type_data = non_car;
    non_car->driver = 4;
    object = non_car->collision_info;
    object->disable_move_rotate = 1;
    if (actor->parent == gAdditional_actors) {
        non_car->car_ID = -1;
    } else {
        non_car->car_ID = 100 * (name[5] - '0') + 10 * (name[6] - '0') + (name[7] - '0');
    }
    BrActorRemove(actor);
    BrActorAdd(gNon_track_actor, actor);
    non_car->actor = actor;
    gActive_non_car_list[gNum_active_non_cars++] = non_car;
    gActive_car_list[gNum_cars_and_non_cars++] = (tCar_spec*)non_car;
    if (gTesting_car_for_sensible_place) {
        GetNewBoundingBox(&object->field_0xf4, &object->bb2, &actor->t.t.mat);
        object->field_0x10c = object->field_0xf4;
    }
    BrMatrix34Copy(&object->transform_matrix, &actor->t.t.mat);
    object->box_face_ref = gFace_num__car - 2;
    object->disable_move_rotate = 1;
    object->actor = actor;
    memset((tU8*)non_car + 0x4, 0, 4);
    BrVector3Set(&object->v, 0.f, 0.f, 0.f);
    BrVector3Set(&object->omega, 0.f, 0.f, 0.f);
    BrVector3Set(&object->rotate_omega, 0.f, 0.f, 0.f);
    *(int*)((tU8*)non_car + 0x68) = 0;
    *(int*)((tU8*)non_car + 0xc8) = 0;

    if (actor->identifier[3] != '!' && non_car->snap_off_cosine < gOne) {
        /* still attached by its joint until hit hard enough */
        object->M = non_car->attached_mass;
        *(float*)((tU8*)non_car + 0x14) = non_car->min_torque_squared;
        object->field_0xed = 0;
        object->physics_joint2 = non_car->field_0xf0;
        object->field_0x194 = (uintptr_t)FUN_00420360;
        object->field_0x198 = (uintptr_t)FUN_00420310;
    } else {
        actor->identifier[3] = '!';
        object->field_0xed = 1;
        object->M = non_car->free_mass;
        *(int*)((tU8*)non_car + 0x14) = 0;
        if (non_car->snap_off_cosine < gOne) {
            object->physics_joint2 = NULL;
        }
        object->field_0x194 = 0;
        object->field_0x198 = 0;
    }
    if (object->physics_joint2 != NULL) {
        BrMatrix34ApplyP(&object->field_0x17c, (br_vector3*)((tU8*)object->physics_joint2 + 8), &object->transform_matrix);
    }
    BrVector3Scale(&object->I, &non_car->I_over_M, object->M);
    object->water_d = 10000.f;
    object->field_0x261 = 0;
    object->message_time = 0;
    non_car->dt = -1.f;
    *(int*)((tU8*)object + 0x49c) = 1;
    non_car->flags &= 0xffef0000;
    non_car->field_0xf8 = 0;
    BrVector3Set(&object->field_0x54, 0.f, -0.057971f, 0.f);
    ResetCarSpecialVolume(object);
    BrMatrix34Copy(&object->transform_matrix, &actor->t.t.mat);
    if ((tU16)non_car->car_ID != 0xffff) {
        PHILSendDetachBit((tU16)non_car->car_ID, non_car->actor);
    }
    PHILQueueDetachBit(object, NULL, NULL, NULL);
    return non_car;
}
#pragma auto_inline(on)

// FUNCTION: CARMA2_HW 0x0041ff00
tNon_car_spec* C2_HOOK_FASTCALL PullActorFromWorld(br_actor* actor) {
    if (!gCrush_deferred && !gTesting_car_for_sensible_place) {
        return NULL;
    } else {
        return DoPullActorFromWorld(actor);
    }
}

// FUNCTION: CARMA2_HW 0x004b5970
float C2_HOOK_FASTCALL GetFrictionFromFace(void *arg1) {
    tFace_ref* face = (tFace_ref*)arg1;
    char code = face->material->identifier[0];
    int idx = code - 0x2f;
    if (idx < 0 || idx >= 11) {
        idx = 0;
    }
    return gFriction_materials[idx].car_wall_friction;
}

// FUNCTION: CARMA2_HW 0x00417de0
void C2_NAKED C2_HOOK_FAKE_THISCALL ControlCar1(tCar_spec* c, undefined4 arg2, br_scalar dt) {
#ifndef CARPOCALYPSE2_MATCHING
    br_scalar mag;

    CARPOCALYPSE2_THISCALL_UNUSED(arg2);

    c->acc_force = 0.0f;

    if (c->keys.acc) {
        c->acc_force = c->collision_info->M * 7.0f;
    }
    if (c->keys.dec) {
        c->acc_force = -(c->collision_info->M * 7.0f);
    }

    if (c->keys.left) {
        if (c->curvature < 0.0f) {
            c->curvature -= dt * -0.25;
        } else {
            mag = BrVector3Length(&c->collision_info->v);
            c->curvature += 25.f * dt * (0.05f / (mag + 5.0f));
        }
    }

    if (c->keys.right) {
        if (c->curvature > 0.0f) {
            c->curvature -= dt * 0.25;
        } else {
            mag = BrVector3Length(&c->collision_info->v);
            c->curvature -= 25.f * dt * (0.05f / (mag + 5.0f));
        }
    }

    if (c->curvature > c->maxcurve) {
        c->curvature = c->maxcurve;
    }
    if (c->curvature < -c->maxcurve) {
        c->curvature = -c->maxcurve;
    }
#else
    __asm {
            push ecx
            mov edx, dword ptr [ecx + 0x12d0]
            mov dword ptr [ecx + 0x12b8], 0
            test edx, 0x40000
            je L00417e0b
            mov eax, dword ptr [ecx + 8]
            fld dword ptr [eax + 4]
            fmul dword ptr [gFloat_005896d8]
            fstp dword ptr [ecx + 0x12b8]
    L00417e0b:
            test edx, 0x80000
            je L00417e27
            mov eax, dword ptr [ecx + 8]
            fld dword ptr [eax + 4]
            fmul dword ptr [gFloat_005896d8]
            fchs
            fstp dword ptr [ecx + 0x12b8]
    L00417e27:
            test edx, 0x10000
            je L00417ec2
            fld dword ptr [ecx + 0x1254]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 1
            je L00417e62
            fld dword ptr [esp + 8]
            fmul qword ptr [gMatchDouble_00589718]
            fld dword ptr [ecx + 0x1254]
            fxch st(1)
            fsubp st(1), st(0)
            fstp dword ptr [ecx + 0x1254]
            jmp L00417ec2
    L00417e62:
            mov eax, dword ptr [ecx + 8]
            fld dword ptr [eax + 0x68]
            fld dword ptr [eax + 0x6c]
            fld dword ptr [eax + 0x70]
            fxch st(2)
            _emit 0xd9
        _emit 0x54
        _emit 0x24
        _emit 0x00
            fld st(1)
            fxch st(1)
            _emit 0xd8
        _emit 0x4c
        _emit 0x24
        _emit 0x00
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            _emit 0xd9
        _emit 0x54
        _emit 0x24
        _emit 0x00
            _emit 0xd8
        _emit 0x4c
        _emit 0x24
        _emit 0x00
            fxch st(3)
            faddp st(1), st(0)
            fld dword ptr [esp + 8]
            fmul dword ptr [gMatchFloat_005896f0]
            fxch st(3)
            faddp st(1), st(0)
            fsqrt
            _emit 0xd9
        _emit 0x54
        _emit 0x24
        _emit 0x00
            fsub dword ptr [gMatchFloat_005896e8]
            fdivr dword ptr [gMatchFloat_005896ec]
            fxch st(2)
            fmulp st(2), st(0)
            fxch st(1)
            fadd dword ptr [ecx + 0x1254]
            fstp dword ptr [ecx + 0x1254]
            fstp st(0)
    L00417ec2:
            test edx, 0x20000
            je L00417f5d
            fld dword ptr [ecx + 0x1254]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x41
            jne L00417efd
            fld dword ptr [esp + 8]
            fmul qword ptr [gMatchDouble_00589748]
            fld dword ptr [ecx + 0x1254]
            fxch st(1)
            fsubp st(1), st(0)
            fstp dword ptr [ecx + 0x1254]
            jmp L00417f5d
    L00417efd:
            mov eax, dword ptr [ecx + 8]
            fld dword ptr [eax + 0x68]
            fld dword ptr [eax + 0x6c]
            fld dword ptr [eax + 0x70]
            fxch st(2)
            _emit 0xd9
        _emit 0x54
        _emit 0x24
        _emit 0x00
            fld st(1)
            fxch st(1)
            _emit 0xd8
        _emit 0x4c
        _emit 0x24
        _emit 0x00
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            _emit 0xd9
        _emit 0x54
        _emit 0x24
        _emit 0x00
            _emit 0xd8
        _emit 0x4c
        _emit 0x24
        _emit 0x00
            fxch st(3)
            faddp st(1), st(0)
            fld dword ptr [esp + 8]
            fmul dword ptr [gMatchFloat_005896f0]
            fxch st(3)
            faddp st(1), st(0)
            fsqrt
            fst dword ptr [esp + 8]
            fsub dword ptr [gMatchFloat_005896e8]
            fdivr dword ptr [gMatchFloat_005896ec]
            fxch st(2)
            fmulp st(2), st(0)
            fxch st(1)
            fsubr dword ptr [ecx + 0x1254]
            fstp dword ptr [ecx + 0x1254]
            fstp st(0)
    L00417f5d:
            fld dword ptr [ecx + 0x1254]
            fcomp dword ptr [ecx + 0x1258]
            fnstsw ax
            test ah, 0x41
            jne L00417f7c
            mov edx, dword ptr [ecx + 0x1258]
            mov dword ptr [ecx + 0x1254], edx
    L00417f7c:
            fld dword ptr [ecx + 0x1254]
            fld dword ptr [ecx + 0x1258]
            fchs
            fxch st(1)
            fcomp st(1)
            fnstsw ax
            test ah, 1
            je L00417f9f
            fstp dword ptr [ecx + 0x1254]
            pop ecx
            ret 4
    L00417f9f:
            fstp st(0)
            pop ecx
            ret 4
            nop
            nop
            nop
            nop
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

#ifndef C2_ASM_ControlCar2 /* sh4/car.S */
// FUNCTION: CARMA2_HW 0x00417180
void C2_NAKED C2_HOOK_FAKE_THISCALL ControlCar2(tCar_spec* c, undefined4 arg2, br_scalar dt) {
#ifndef CARPOCALYPSE2_MATCHING
    br_scalar time_steps;

    CARPOCALYPSE2_THISCALL_UNUSED(arg2);

    c->acc_force = 0.0f;
    if (c->keys.acc) {
        c->acc_force = gFloat_005896d8 * c->collision_info->M;
    }
    if (c->keys.dec) {
        c->acc_force = -(gFloat_005896d8 * c->collision_info->M);
    }
    if (c->keys.left) {
        if (c->turn_speed < gFlyCarZero) {
            c->turn_speed = 0.0f;
        }
        if (c->curvature < gFlyCarZero) {
            c->turn_speed = (float)(c->turn_speed + 0.01 * dt / 0.04f / 2.0);
        } else {
            time_steps = dt / 0.04f;
            c->turn_speed += time_steps * (0.05f / (5.0f + BrVector3Length(&c->collision_info->v))) / 2.0f;
        }
    }
    if (c->keys.right) {
        if (c->turn_speed > gFlyCarZero) {
            c->turn_speed = 0.0f;
        }
        if (c->curvature > gFlyCarZero) {
            c->turn_speed = (float)(c->turn_speed - 0.01 * dt / 0.04f / 2.0);
        } else {
            time_steps = dt / 0.04f;
            c->turn_speed -= time_steps * (0.05f / (5.0f + BrVector3Length(&c->collision_info->v))) * gFloat_00589650;
        }
    }
    if (!c->keys.left && !c->keys.right) {
        c->turn_speed = 0.0f;
    }
    c->curvature += c->turn_speed;
    if (c->curvature > c->maxcurve) {
        c->curvature = c->maxcurve;
    }
    if (c->curvature < -c->maxcurve) {
        c->curvature = -c->maxcurve;
    }
#else
    __asm {
            push ecx
            mov edx, dword ptr [ecx + 0x12d0]
            push esi
            push edi
            xor edi, edi
            test edx, 0x40000
            mov dword ptr [ecx + 0x12b8], edi
            je L004171ab
            mov eax, dword ptr [ecx + 8]
            fld dword ptr [eax + 4]
            fmul dword ptr [gFloat_005896d8]
            fstp dword ptr [ecx + 0x12b8]
    L004171ab:
            test edx, 0x80000
            je L004171c7
            mov eax, dword ptr [ecx + 8]
            fld dword ptr [eax + 4]
            fmul dword ptr [gFloat_005896d8]
            fchs
            fstp dword ptr [ecx + 0x12b8]
    L004171c7:
            mov esi, edx
            and esi, 0x10000
            je L00417283
            fld dword ptr [ecx + 0x125c]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 1
            je L004171ee
            mov dword ptr [ecx + 0x125c], edi
    L004171ee:
            fld dword ptr [ecx + 0x1254]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 1
            je L0041721d
            fld dword ptr [esp + 0x10]
            fmul qword ptr [gMatchDouble_005896e0]
            fld dword ptr [ecx + 0x125c]
            fxch st(1)
            fsubp st(1), st(0)
            fstp dword ptr [ecx + 0x125c]
            jmp L00417283
    L0041721d:
            mov eax, dword ptr [ecx + 8]
            fld dword ptr [eax + 0x68]
            fld dword ptr [eax + 0x6c]
            fld dword ptr [eax + 0x70]
            fxch st(2)
            fst dword ptr [esp + 8]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 8]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 8]
            fmul dword ptr [esp + 8]
            fxch st(3)
            faddp st(1), st(0)
            fld dword ptr [esp + 0x10]
            fmul dword ptr [gMatchFloat_005896f0]
            fxch st(3)
            faddp st(1), st(0)
            fsqrt
            fst dword ptr [esp + 8]
            fsub dword ptr [gMatchFloat_005896e8]
            fdivr dword ptr [gMatchFloat_005896ec]
            fxch st(2)
            fmulp st(2), st(0)
            fxch st(1)
            fmul dword ptr [gFloat_005896f4]
            fsubr dword ptr [ecx + 0x125c]
            fstp dword ptr [ecx + 0x125c]
            fstp st(0)
    L00417283:
            and edx, 0x20000
            je L0041733d
            fld dword ptr [ecx + 0x125c]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x41
            jne L004172a8
            mov dword ptr [ecx + 0x125c], edi
    L004172a8:
            fld dword ptr [ecx + 0x1254]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x41
            jne L004172d7
            fld dword ptr [esp + 0x10]
            fmul qword ptr [gMatchDouble_005896f8]
            fld dword ptr [ecx + 0x125c]
            fxch st(1)
            fsubp st(1), st(0)
            fstp dword ptr [ecx + 0x125c]
            jmp L0041733d
    L004172d7:
            mov eax, dword ptr [ecx + 8]
            fld dword ptr [eax + 0x68]
            fld dword ptr [eax + 0x6c]
            fld dword ptr [eax + 0x70]
            fxch st(2)
            fst dword ptr [esp + 8]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 8]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 8]
            fmul dword ptr [esp + 8]
            fxch st(3)
            faddp st(1), st(0)
            fld dword ptr [esp + 0x10]
            fmul dword ptr [gMatchFloat_005896f0]
            fxch st(3)
            faddp st(1), st(0)
            fsqrt
            fst dword ptr [esp + 0x10]
            fsub dword ptr [gMatchFloat_005896e8]
            fdivr dword ptr [gMatchFloat_005896ec]
            fxch st(2)
            fmulp st(2), st(0)
            fxch st(1)
            fmul dword ptr [gFloat_00589650]
            fsubr dword ptr [ecx + 0x125c]
            fstp dword ptr [ecx + 0x125c]
            fstp st(0)
    L0041733d:
            cmp esi, edi
            jne L0041734b
            cmp edx, edi
            jne L0041734b
            mov dword ptr [ecx + 0x125c], edi
    L0041734b:
            fld dword ptr [ecx + 0x125c]
            fadd dword ptr [ecx + 0x1254]
            fcom dword ptr [ecx + 0x1258]
            fstp dword ptr [ecx + 0x1254]
            fnstsw ax
            test ah, 0x41
            jne L00417376
            mov edx, dword ptr [ecx + 0x1258]
            mov dword ptr [ecx + 0x1254], edx
    L00417376:
            fld dword ptr [ecx + 0x1254]
            fld dword ptr [ecx + 0x1258]
            fchs
            fxch st(1)
            fcomp st(1)
            fnstsw ax
            test ah, 1
            je L0041739b
            fstp dword ptr [ecx + 0x1254]
            pop edi
            pop esi
            pop ecx
            ret 4
    L0041739b:
            pop edi
            pop esi
            fstp st(0)
            pop ecx
            ret 4
            nop
            nop
            nop
            nop
            nop
            nop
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
#endif

#ifndef C2_ASM_ControlCar3 /* sh4/car.S */
// FUNCTION: CARMA2_HW 0x004173b0
void C2_NAKED C2_HOOK_FAKE_THISCALL ControlCar3(tCar_spec* c, undefined4 arg2, br_scalar dt) {
#ifndef CARPOCALYPSE2_MATCHING
    br_scalar time_steps;

    CARPOCALYPSE2_THISCALL_UNUSED(arg2);

    if (c->keys.left) {
        if (c->turn_speed < gFlyCarZero) {
            c->turn_speed = 0.0f;
        }
        if (c->curvature < gFlyCarZero || c->collision_info->omega.v[1] < gFlyCarZero) {
            c->turn_speed = (float)(c->turn_speed + 0.01 * dt / 0.04f / 2.0 * 3.0);
        } else {
            time_steps = dt / 0.04f;
            c->turn_speed = (float)(c->turn_speed + time_steps * (0.05f / (5.0f + BrVector3Length(&c->collision_info->v))) / 2.0f * 0.75);
        }
    }
    if (c->keys.right) {
        if (c->turn_speed > gFlyCarZero) {
            c->turn_speed = 0.0f;
        }
        if (c->curvature > gFlyCarZero || c->collision_info->omega.v[1] > gFlyCarZero) {
            c->turn_speed = (float)(c->turn_speed - 0.01 * dt / 0.04f / 2.0 * 3.0);
        } else {
            time_steps = dt / 0.04f;
            c->turn_speed = (float)(c->turn_speed - time_steps * (0.05f / (5.0f + BrVector3Length(&c->collision_info->v))) * gFloat_00589650 * 0.75);
        }
    }
    if (!c->keys.left && !c->keys.right) {
        c->turn_speed = 0.0f;
    }
    c->curvature += c->turn_speed;
    if (c->curvature > c->maxcurve) {
        c->curvature = c->maxcurve;
    }
    if (c->curvature < -c->maxcurve) {
        c->curvature = -c->maxcurve;
    }
#else
    __asm {
            push ecx
            push esi
            mov esi, dword ptr [ecx + 0x12d0]
            push edi
            mov edi, esi
            and edi, 0x10000
            je L00417499
            fld dword ptr [ecx + 0x125c]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 1
            je L004173e4
            mov dword ptr [ecx + 0x125c], 0
    L004173e4:
            fld dword ptr [ecx + 0x1254]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 1
            jne L0041747f
            mov edx, dword ptr [ecx + 8]
            fld dword ptr [edx + 0x78]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 1
            jne L0041747f
            fld dword ptr [edx + 0x68]
            fld dword ptr [edx + 0x6c]
            fld dword ptr [edx + 0x70]
            fxch st(2)
            fst dword ptr [esp + 8]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 8]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 8]
            fmul dword ptr [esp + 8]
            fxch st(3)
            faddp st(1), st(0)
            fld dword ptr [esp + 0x10]
            fmul dword ptr [gMatchFloat_005896f0]
            fxch st(3)
            faddp st(1), st(0)
            fld dword ptr [ecx + 0x125c]
            fxch st(1)
            fsqrt
            fst dword ptr [esp + 8]
            fsub dword ptr [gMatchFloat_005896e8]
            fdivr dword ptr [gMatchFloat_005896ec]
            fxch st(3)
            fmulp st(3), st(0)
            fxch st(2)
            fmul dword ptr [gFloat_005896f4]
            fmul qword ptr [gMatchDouble_00589700]
            fsubp st(2), st(0)
            fxch st(1)
            fstp dword ptr [ecx + 0x125c]
            fstp st(0)
            jmp L00417499
    L0041747f:
            fld dword ptr [esp + 0x10]
            fmul qword ptr [gMatchDouble_00589708]
            fld dword ptr [ecx + 0x125c]
            fxch st(1)
            fsubp st(1), st(0)
            fstp dword ptr [ecx + 0x125c]
    L00417499:
            and esi, 0x20000
            je L00417577
            fld dword ptr [ecx + 0x125c]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x41
            jne L004174c2
            mov dword ptr [ecx + 0x125c], 0
    L004174c2:
            fld dword ptr [ecx + 0x1254]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x41
            je L0041755d
            mov edx, dword ptr [ecx + 8]
            fld dword ptr [edx + 0x78]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x41
            je L0041755d
            fld dword ptr [edx + 0x68]
            fld dword ptr [edx + 0x6c]
            fld dword ptr [edx + 0x70]
            fxch st(2)
            fst dword ptr [esp + 8]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 8]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 8]
            fmul dword ptr [esp + 8]
            fxch st(3)
            faddp st(1), st(0)
            fld dword ptr [esp + 0x10]
            fmul dword ptr [gMatchFloat_005896f0]
            fxch st(3)
            faddp st(1), st(0)
            fld dword ptr [ecx + 0x125c]
            fxch st(1)
            fsqrt
            fst dword ptr [esp + 0x10]
            fsub dword ptr [gMatchFloat_005896e8]
            fdivr dword ptr [gMatchFloat_005896ec]
            fxch st(3)
            fmulp st(3), st(0)
            fxch st(2)
            fmul dword ptr [gFloat_00589650]
            fmul qword ptr [gMatchDouble_00589700]
            fsubp st(2), st(0)
            fxch st(1)
            fstp dword ptr [ecx + 0x125c]
            fstp st(0)
            jmp L00417577
    L0041755d:
            fld dword ptr [esp + 0x10]
            fmul qword ptr [gMatchDouble_00589710]
            fld dword ptr [ecx + 0x125c]
            fxch st(1)
            fsubp st(1), st(0)
            fstp dword ptr [ecx + 0x125c]
    L00417577:
            test edi, edi
            jne L00417585
            test esi, esi
            jne L00417585
            mov dword ptr [ecx + 0x125c], esi
    L00417585:
            fld dword ptr [ecx + 0x125c]
            fadd dword ptr [ecx + 0x1254]
            fcom dword ptr [ecx + 0x1258]
            fstp dword ptr [ecx + 0x1254]
            fnstsw ax
            test ah, 0x41
            jne L004175b0
            mov eax, dword ptr [ecx + 0x1258]
            mov dword ptr [ecx + 0x1254], eax
    L004175b0:
            fld dword ptr [ecx + 0x1254]
            fld dword ptr [ecx + 0x1258]
            fchs
            fxch st(1)
            fcomp st(1)
            fnstsw ax
            test ah, 1
            je L004175d5
            fstp dword ptr [ecx + 0x1254]
            pop edi
            pop esi
            pop ecx
            ret 4
    L004175d5:
            pop edi
            pop esi
            fstp st(0)
            pop ecx
            ret 4
            nop
            nop
            nop
    }
#endif
}
#endif

#ifndef C2_ASM_ControlCar5 /* sh4/car.S */
// FUNCTION: CARMA2_HW 0x00417a20
void C2_NAKED C2_HOOK_FAKE_THISCALL ControlCar5(tCar_spec* c, undefined4 arg2, br_scalar dt) {
#ifndef CARPOCALYPSE2_MATCHING
    br_scalar time_steps;

    CARPOCALYPSE2_THISCALL_UNUSED(arg2);

    c->acc_force = 0.0f;
    if (c->keys.acc) {
        c->acc_force = gFloat_005896d8 * c->collision_info->M;
    }
    if (c->keys.dec) {
        c->acc_force = -(gFloat_005896d8 * c->collision_info->M);
    }
    if (c->keys.left) {
        if (c->turn_speed < gFlyCarZero) {
            c->turn_speed = 0.0f;
        }
        if (c->curvature < gFlyCarZero) {
            c->turn_speed = (float)(c->turn_speed + 0.01 * dt / 0.04f / 2.0 * 0.5);
        } else {
            time_steps = dt / 0.04f;
            c->turn_speed = (float)(c->turn_speed + time_steps * (0.05f / (5.0f + BrVector3Length(&c->collision_info->v))) / 2.0f * gDouble_00589638);
        }
    }
    if (c->keys.right) {
        if (c->turn_speed > gFlyCarZero) {
            c->turn_speed = 0.0f;
        }
        if (c->curvature > gFlyCarZero) {
            c->turn_speed = (float)(c->turn_speed - 0.01 * dt / 0.04f / 2.0 * 0.5);
        } else {
            time_steps = dt / 0.04f;
            c->turn_speed = (float)(c->turn_speed - time_steps * (0.05f / (5.0f + BrVector3Length(&c->collision_info->v))) * gFloat_00589650 * gDouble_00589638);
        }
    }
    if (!c->keys.left && !c->keys.right) {
        c->turn_speed = 0.0f;
        if (c->curvature < gFlyCarZero && !c->keys.holdw) {
            time_steps = dt / 0.04f;
            c->curvature = (float)(c->curvature + (0.05f / (5.0f + BrVector3Length(&c->collision_info->v))) * time_steps / 2.0f * 4.0);
            if (c->curvature > gFlyCarZero) {
                c->curvature = 0.0f;
            }
        } else if (c->curvature > gFlyCarZero && !c->keys.holdw) {
            time_steps = dt / 0.04f;
            c->curvature = (float)(c->curvature - (0.05f / (5.0f + BrVector3Length(&c->collision_info->v))) * time_steps * gFloat_00589650 * 4.0);
            if (c->curvature < gFlyCarZero) {
                c->curvature = 0.0f;
            }
        }
    }
    c->curvature += c->turn_speed;
    if (c->curvature > c->maxcurve) {
        c->curvature = c->maxcurve;
    }
    if (c->curvature < -c->maxcurve) {
        c->curvature = -c->maxcurve;
    }
    c->keys.left = 1;
#else
    __asm {
            push ecx
            mov edx, dword ptr [ecx + 0x12d0]
            push ebx
            xor ebx, ebx
            push esi
            test edx, 0x40000
            push edi
            mov dword ptr [ecx + 0x12b8], ebx
            je L00417a4c
            mov eax, dword ptr [ecx + 8]
            fld dword ptr [eax + 4]
            fmul dword ptr [gFloat_005896d8]
            fstp dword ptr [ecx + 0x12b8]
    L00417a4c:
            test edx, 0x80000
            je L00417a68
            mov eax, dword ptr [ecx + 8]
            fld dword ptr [eax + 4]
            fmul dword ptr [gFloat_005896d8]
            fchs
            fstp dword ptr [ecx + 0x12b8]
    L00417a68:
            mov edi, edx
            and edi, 0x10000
            je L00417b30
            fld dword ptr [ecx + 0x125c]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 1
            je L00417a8f
            mov dword ptr [ecx + 0x125c], ebx
    L00417a8f:
            fld dword ptr [ecx + 0x1254]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 1
            je L00417abe
            fld dword ptr [esp + 0x14]
            fmul qword ptr [gMatchDouble_00589768]
            fld dword ptr [ecx + 0x125c]
            fxch st(1)
            fsubp st(1), st(0)
            fstp dword ptr [ecx + 0x125c]
            jmp L00417b30
    L00417abe:
            mov eax, dword ptr [ecx + 8]
            fld dword ptr [eax + 0x68]
            fld dword ptr [eax + 0x6c]
            fld dword ptr [eax + 0x70]
            fxch st(2)
            fst dword ptr [esp + 0xc]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0xc]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0xc]
            fmul dword ptr [esp + 0xc]
            fxch st(3)
            faddp st(1), st(0)
            fld dword ptr [esp + 0x14]
            fmul dword ptr [gMatchFloat_005896f0]
            fxch st(3)
            faddp st(1), st(0)
            fld dword ptr [ecx + 0x125c]
            fxch st(1)
            fsqrt
            fst dword ptr [esp + 0xc]
            fsub dword ptr [gMatchFloat_005896e8]
            fdivr dword ptr [gMatchFloat_005896ec]
            fxch st(3)
            fmulp st(3), st(0)
            fxch st(2)
            fmul dword ptr [gFloat_005896f4]
            fmul qword ptr [gDouble_00589638]
            fsubp st(2), st(0)
            fxch st(1)
            fstp dword ptr [ecx + 0x125c]
            fstp st(0)
    L00417b30:
            mov esi, edx
            and esi, 0x20000
            je L00417bf8
            fld dword ptr [ecx + 0x125c]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x41
            jne L00417b57
            mov dword ptr [ecx + 0x125c], ebx
    L00417b57:
            fld dword ptr [ecx + 0x1254]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x41
            jne L00417b86
            fld dword ptr [esp + 0x14]
            fmul qword ptr [gMatchDouble_00589770]
            fld dword ptr [ecx + 0x125c]
            fxch st(1)
            fsubp st(1), st(0)
            fstp dword ptr [ecx + 0x125c]
            jmp L00417bf8
    L00417b86:
            mov eax, dword ptr [ecx + 8]
            fld dword ptr [eax + 0x68]
            fld dword ptr [eax + 0x6c]
            fld dword ptr [eax + 0x70]
            fxch st(2)
            fst dword ptr [esp + 0xc]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0xc]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0xc]
            fmul dword ptr [esp + 0xc]
            fxch st(3)
            faddp st(1), st(0)
            fld dword ptr [esp + 0x14]
            fmul dword ptr [gMatchFloat_005896f0]
            fxch st(3)
            faddp st(1), st(0)
            fld dword ptr [ecx + 0x125c]
            fxch st(1)
            fsqrt
            fst dword ptr [esp + 0xc]
            fsub dword ptr [gMatchFloat_005896e8]
            fdivr dword ptr [gMatchFloat_005896ec]
            fxch st(3)
            fmulp st(3), st(0)
            fxch st(2)
            fmul dword ptr [gFloat_00589650]
            fmul qword ptr [gDouble_00589638]
            fsubp st(2), st(0)
            fxch st(1)
            fstp dword ptr [ecx + 0x125c]
            fstp st(0)
    L00417bf8:
            cmp edi, ebx
            jne L00417d61
            cmp esi, ebx
            jne L00417d61
            fld dword ptr [ecx + 0x1254]
            fcomp dword ptr [gFlyCarZero]
            mov dword ptr [ecx + 0x125c], ebx
            fnstsw ax
            test ah, 1
            je L00417cb9
            test edx, 0x800000
            jne L00417cb9
            mov eax, dword ptr [ecx + 8]
            fld dword ptr [eax + 0x68]
            fld dword ptr [eax + 0x6c]
            fld dword ptr [eax + 0x70]
            fxch st(2)
            fst dword ptr [esp + 0xc]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0xc]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0xc]
            fmul dword ptr [esp + 0xc]
            fxch st(3)
            faddp st(1), st(0)
            fld dword ptr [esp + 0x14]
            fmul dword ptr [gMatchFloat_005896f0]
            fxch st(3)
            faddp st(1), st(0)
            fld dword ptr [ecx + 0x1254]
            fxch st(1)
            fsqrt
            fst dword ptr [esp + 0x14]
            fsub dword ptr [gMatchFloat_005896e8]
            fdivr dword ptr [gMatchFloat_005896ec]
            fxch st(3)
            fmulp st(3), st(0)
            fxch st(2)
            fmul dword ptr [gFloat_005896f4]
            fmul qword ptr [gMatchDouble_00589778]
            fsubp st(2), st(0)
            fxch st(1)
            fstp st(1)
            fcom dword ptr [gFlyCarZero]
            fstp dword ptr [ecx + 0x1254]
            fnstsw ax
            test ah, 0x41
            jne L00417d61
            jmp L00417d5b
    L00417cb9:
            fld dword ptr [ecx + 0x1254]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x41
            jne L00417d61
            test edx, 0x800000
            jne L00417d61
            mov eax, dword ptr [ecx + 8]
            fld dword ptr [eax + 0x68]
            fld dword ptr [eax + 0x6c]
            fld dword ptr [eax + 0x70]
            fxch st(2)
            fst dword ptr [esp + 0xc]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0xc]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0xc]
            fmul dword ptr [esp + 0xc]
            fxch st(3)
            faddp st(1), st(0)
            fld dword ptr [esp + 0x14]
            fmul dword ptr [gMatchFloat_005896f0]
            fxch st(3)
            faddp st(1), st(0)
            fld dword ptr [ecx + 0x1254]
            fxch st(1)
            fsqrt
            fst dword ptr [esp + 0x14]
            fsub dword ptr [gMatchFloat_005896e8]
            fdivr dword ptr [gMatchFloat_005896ec]
            fxch st(3)
            fmulp st(3), st(0)
            fxch st(2)
            fmul dword ptr [gFloat_00589650]
            fmul qword ptr [gMatchDouble_00589778]
            fsubp st(2), st(0)
            fxch st(1)
            fstp st(1)
            fcom dword ptr [gFlyCarZero]
            fstp dword ptr [ecx + 0x1254]
            fnstsw ax
            test ah, 1
            je L00417d61
    L00417d5b:
            mov dword ptr [ecx + 0x1254], ebx
    L00417d61:
            fld dword ptr [ecx + 0x125c]
            fadd dword ptr [ecx + 0x1254]
            fcom dword ptr [ecx + 0x1258]
            fstp dword ptr [ecx + 0x1254]
            fnstsw ax
            test ah, 0x41
            jne L00417d8c
            mov eax, dword ptr [ecx + 0x1258]
            mov dword ptr [ecx + 0x1254], eax
    L00417d8c:
            fld dword ptr [ecx + 0x1254]
            fld dword ptr [ecx + 0x1258]
            fchs
            fxch st(1)
            fcomp st(1)
            fnstsw ax
            test ah, 1
            je L00417dbe
            fstp dword ptr [ecx + 0x1254]
            or edx, 0x10000
            mov dword ptr [ecx + 0x12d0], edx
            pop edi
            pop esi
            pop ebx
            pop ecx
            ret 4
    L00417dbe:
            or edx, 0x10000
            pop edi
            pop esi
            mov dword ptr [ecx + 0x12d0], edx
            fstp st(0)
            pop ebx
            pop ecx
            ret 4
            nop
            nop
            nop
            nop
            nop
            nop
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
#endif

void C2_HOOK_FASTCALL DrVector3RotateY(br_vector3* v, br_angle t) {
    br_scalar c;
    br_scalar s;
    br_scalar ts;

    c = cosf(BrAngleToRadian(t));
    s = sinf(BrAngleToRadian(t));
    ts = v->v[0] * c + v->v[2] * s;
    v->v[2] = v->v[2] * c - v->v[0] * s;
    v->v[0] = ts;
}

// FUNCTION: CARMA2_HW 0x004f8dc0
intptr_t C2_HOOK_CDECL ActorFunks(br_actor* pActor, void* pContext) {
    tFunk_index_cbfn* funk_index_callback;
    tUser_crush_data* user_crush_data;
    tCar_crush_buffer_entry* crush_data;
    int i;
    int funk_index;

    user_crush_data = pActor->user;
    funk_index_callback = pContext;

    if (user_crush_data != NULL) {
        crush_data = user_crush_data->crush_data;
        if (crush_data != NULL) {
            if (crush_data->smashables != NULL) {
                for (i = 0; i < crush_data->count_smashables; i++) {
                    funk_index = crush_data->smashables[i].funk;
                    if (funk_index >= 0) {
                        funk_index_callback(funk_index);
                    }
                }
            }
        }
    }
    return 0;
}

// GLOBAL: CARMA2_HW 0x006a82a8
tCar_spec* gRecalc_mass_car;

void C2_HOOK_FASTCALL MasterDisableFunkotronic(int pFunk_index);

static int C2_HOOK_FASTCALL SetCarMaterialToSolidGreenCB(br_material* pMaterial) {
    tCar_spec* car = gRecalc_mass_car;
    br_pixelmap* pix = car->field_0x1960;

    if (pMaterial->colour_map != pix) {
        pMaterial->colour_map = pix;
        BrMaterialUpdate(pMaterial, BR_MATU_ALL);
        return 1;
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x004f9020
void C2_NAKED C2_HOOK_FASTCALL RecalculateCarMassMomentOfInertia(tCar_spec* car) {
#ifndef CARPOCALYPSE2_MATCHING
    int i;
    int j;
    tCar_crush_spec* spec;
    br_actor* actor;
    tUser_crush_data* user;
    tCar_crush_buffer_entry* crush;
    br_material* solid_mat;

    DRActorEnumRecurse(car->car_model_actor, ActorFunks, (void*)MasterDisableFunkotronic);
    spec = car->car_crush_spec;
    for (i = 0; i < spec->field_0x270; i++) {
        actor = spec->field_0x274[i].field_0x0;
        user = (tUser_crush_data*)actor->user;
        if (user == NULL) {
            continue;
        }
        crush = user->crush_data;
        if (crush == NULL) {
            continue;
        }
        if (crush->smashables == NULL) {
            continue;
        }
        for (j = 0; j < crush->count_smashables; j++) {
            int funk_index = crush->smashables[j].funk;
            if (funk_index >= 0) {
                MasterDisableFunkotronic(funk_index);
            }
        }
    }
    for (i = 0; i < spec->field_0x2b0; i++) {
        actor = spec->field_0x2b4[i].field_0x0;
        user = (tUser_crush_data*)actor->user;
        if (user == NULL) {
            continue;
        }
        crush = user->crush_data;
        if (crush == NULL) {
            continue;
        }
        if (crush->smashables == NULL) {
            continue;
        }
        for (j = 0; j < crush->count_smashables; j++) {
            int funk_index = crush->smashables[j].funk;
            if (funk_index >= 0) {
                MasterDisableFunkotronic(funk_index);
            }
        }
    }
    solid_mat = BrMaterialFind("solidgrn");
    if (solid_mat != NULL && solid_mat->colour_map != NULL) {
        gRecalc_mass_car = car;
        car->field_0x1960 = solid_mat->colour_map;
        ForEveryCarMaterial(car, SetCarMaterialToSolidGreenCB, 1);
    }
#else
    __asm {
            sub esp, 0xc
            push ebx
            push ebp
            push esi
            mov esi, ecx
            push edi
            push offset MasterDisableFunkotronic
            mov edi, dword ptr [esi + 0x18d4]
            mov ecx, dword ptr [esi + 0xe0c]
            mov edx, offset ActorFunks
            mov dword ptr [esp + 0x1c], esi
            mov dword ptr [esp + 0x18], edi
            call DRActorEnumRecurse
            mov eax, dword ptr [edi + 0x270]
            test eax, eax
            mov dword ptr [esp + 0x10], 0
            jle L004f90c2
            lea ebp, [edi + 0x274]
    L004f9064:
            mov eax, dword ptr [ebp]
            mov eax, dword ptr [eax + 0x60]
            test eax, eax
            je L004f90a8
            mov esi, dword ptr [eax + 8]
            test esi, esi
            je L004f90a8
            mov eax, dword ptr [esi + 0x3c]
            test eax, eax
            je L004f90a8
            xor ebx, ebx
            cmp word ptr [esi + 0x38], bx
            jbe L004f90a8
            xor edi, edi
    L004f9086:
            mov eax, dword ptr [esi + 0x3c]
            mov ecx, dword ptr [eax + edi + 0x40]
            test ecx, ecx
            jl L004f9096
            call MasterDisableFunkotronic
    L004f9096:
            xor ecx, ecx
            inc ebx
            mov cx, word ptr [esi + 0x38]
            add edi, 0x7c
            cmp ebx, ecx
            jl L004f9086
            mov edi, dword ptr [esp + 0x14]
    L004f90a8:
            mov eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [edi + 0x270]
            inc eax
            add ebp, 0x14
            cmp eax, ecx
            mov dword ptr [esp + 0x10], eax
            jl L004f9064
            mov esi, dword ptr [esp + 0x18]
    L004f90c2:
            mov eax, dword ptr [edi + 0x2b0]
            mov dword ptr [esp + 0x10], 0
            test eax, eax
            jle L004f9138
            lea ebp, [edi + 0x2b4]
    L004f90da:
            mov eax, dword ptr [ebp]
            mov eax, dword ptr [eax + 0x60]
            test eax, eax
            je L004f911e
            mov esi, dword ptr [eax + 8]
            test esi, esi
            je L004f911e
            mov eax, dword ptr [esi + 0x3c]
            test eax, eax
            je L004f911e
            xor ebx, ebx
            cmp word ptr [esi + 0x38], bx
            jbe L004f911e
            xor edi, edi
    L004f90fc:
            mov edx, dword ptr [esi + 0x3c]
            mov ecx, dword ptr [edi + edx + 0x40]
            test ecx, ecx
            jl L004f910c
            call MasterDisableFunkotronic
    L004f910c:
            xor eax, eax
            inc ebx
            mov ax, word ptr [esi + 0x38]
            add edi, 0x7c
            cmp ebx, eax
            jl L004f90fc
            mov edi, dword ptr [esp + 0x14]
    L004f911e:
            mov eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [edi + 0x2b0]
            inc eax
            add ebp, 0x14
            cmp eax, ecx
            mov dword ptr [esp + 0x10], eax
            jl L004f90da
            mov esi, dword ptr [esp + 0x18]
    L004f9138:
            push 0x6601b0
            call BrMaterialFind
            add esp, 4
            test eax, eax
            je L004f916d
            mov ecx, dword ptr [eax + 0x40]
            test ecx, ecx
            je L004f916d
            mov dword ptr [gRecalc_mass_car], esi
            mov ecx, dword ptr [eax + 0x40]
            mov dword ptr [esi + 0x1960], ecx
            push 1
            mov edx, offset SetPixelmap
            mov ecx, esi
            call ForEveryCarMaterial
    L004f916d:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
            ret
            nop
            nop
            nop
            nop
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

#pragma auto_inline(off)
// FUNCTION: CARMA2_HW 0x0047b2b0
void C2_HOOK_FASTCALL MasterDisableFunkotronic(int pFunk_index) {
    gFunkotronics_array[pFunk_index].flags |= 0x2;
}

// FUNCTION: CARMA2_HW 0x0047b2e0
void C2_HOOK_FASTCALL MasterEnableFunkotronic(int pFunk_index) {
    gFunkotronics_array[pFunk_index].flags &= ~0x2;
}
#pragma auto_inline(on)

// FUNCTION: CARMA2_HW 0x004f9760
int C2_HOOK_FASTCALL RestorePixelmap(br_material* pMaterial) {
    if (pMaterial->colour_map != (br_pixelmap*)pMaterial->user) {
        pMaterial->colour_map = (br_pixelmap*)pMaterial->user;
        BrMaterialUpdate(pMaterial, BR_MATU_ALL);
        return 1;
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x0040e700
void C2_HOOK_FASTCALL MungeCarMaterials(tCar_spec* pCar, int pInternal_cam) {
    int i;

    for (i = 0; i < pCar->count_window_materials; i++) {
        int internal_map_missing = pInternal_cam;

        if (pInternal_cam) {
            int j;

            for (j = 0; j < pCar->window_materials[i].count_maps; j++) {
                if (pCar->window_materials[i].material->colour_map == pCar->window_materials[i].maps[j]) {
                    internal_map_missing = 0;
                }
            }
            if (internal_map_missing) {
                pCar->window_materials[i].material->flags &= ~BR_MATF_TWO_SIDED;
            }
        }
        if (!internal_map_missing) {
            pCar->window_materials[i].material->flags |= BR_MATF_TWO_SIDED;
        }
        BrMaterialUpdate(pCar->window_materials[i].material, BR_MATU_RENDERING);
    }
}

// FUNCTION: CARMA2_HW 0x0040f510
void C2_HOOK_FASTCALL CheckDisablePlingMaterials(tCar_spec* pCar) {
    br_matrix34* mat;
    br_scalar height;
    int i;

    height = gFLOAT_00589418;
    if (pCar->collision_info->water_d != 10000.f) {
        mat = &pCar->car_master_actor->t.t.mat;
        for (i = 0; i < 3; i++) {
            if (mat->m[i][1] > gFLOAT_00589418) {
                height += pCar->collision_info->bb2.max.v[i] * mat->m[i][1];
            } else {
                height += pCar->collision_info->bb2.min.v[i] * mat->m[i][1];
            }
        }
        {
            br_scalar d = mat->m[3][1] / WORLD_SCALE;

            if (d + height < pCar->collision_info->water_d) {
                DisablePlingMaterials();
            }
        }
    } else {
        DisablePlingMaterials();
    }
}

// FUNCTION: CARMA2_HW 0x0040f590
void C2_NAKED C2_HOOK_FASTCALL PositionCarMountedCamera(tCar_spec* pCar, tU32 pTime) {
#ifndef CARPOCALYPSE2_MATCHING
    // GLOBAL: CARMA2_HW 0x00679300
    static float swing_rate;
    // GLOBAL: CARMA2_HW 0x0058f624
    static float swing_frac = 1.f;
    br_vector3 offset;
    float weight;

    if (gCamera_key_flags.field_0x0_bit1 && !gCamera_key_flags.field_0x0_bit0 && swing_rate >= 0.f) {
        swing_rate = -0.0002f;
    } else if (gCamera_key_flags.field_0x0_bit2 && !gCamera_key_flags.field_0x0_bit0 && swing_rate <= 0.f) {
        swing_rate = 0.0002f;
    }

    swing_frac += (double)pTime * swing_rate;
    if (swing_frac > 1.f) {
        swing_rate = 0.f;
        swing_frac = 1.f;
    } else if (swing_frac < 0.f) {
        swing_rate = 0.f;
        swing_frac = 0.f;
    }

    weight = 1.f - swing_frac;
    offset.v[0] = pCar->camera_bumper_position.v[0] * weight + pCar->camera_cockpit_position.v[0] * swing_frac;
    offset.v[1] = pCar->camera_bumper_position.v[1] * weight + pCar->camera_cockpit_position.v[1] * swing_frac;
    offset.v[2] = pCar->camera_bumper_position.v[2] * weight + pCar->camera_cockpit_position.v[2] * swing_frac;

    BrMatrix34Copy(&gCamera->t.t.mat, &pCar->car_master_actor->t.t.mat);
    BrMatrix34PreTranslate(&gCamera->t.t.mat, offset.v[0], offset.v[1], offset.v[2]);

    if (swing_rate < 0.f) {
        swing_rate -= 0.0001;
    }
    if (swing_rate > 0.f) {
        swing_rate += 0.0001;
    }

    CollideCamera2(&pCar->pos, &gCamera->t.t.translate.t, NULL, 0, NULL);
#else
    __asm {
            sub esp, 0xc
            mov eax, dword ptr [gCamera]
            push ebx
            mov bl, byte ptr [gCamera_key_flags]
            push esi
            mov esi, ecx
            push edi
            lea edi, [eax + 0x2c]
            mov ecx, dword ptr [esi + 0x10]
            add ecx, 0x2c
            test bl, 2
            je L0040f5d5
            test bl, 1
            jne L0040f5d5
            _emit 0xd9
        _emit 0x05
        _emit 0x00
        _emit 0x93
        _emit 0x67
        _emit 0x00
            fcomp dword ptr [gFLOAT_00589418]
            fnstsw ax
            test ah, 1
            jne L0040f5d5
            _emit 0xc7
        _emit 0x05
        _emit 0x00
        _emit 0x93
        _emit 0x67
        _emit 0x00
        _emit 0x17
        _emit 0xb7
        _emit 0x51
        _emit 0xb9
            jmp L0040f5fc
    L0040f5d5:
            test bl, 4
            je L0040f5fc
            test bl, 1
            jne L0040f5fc
            _emit 0xd9
        _emit 0x05
        _emit 0x00
        _emit 0x93
        _emit 0x67
        _emit 0x00
            fcomp dword ptr [gFLOAT_00589418]
            fnstsw ax
            test ah, 0x41
            je L0040f5fc
            _emit 0xc7
        _emit 0x05
        _emit 0x00
        _emit 0x93
        _emit 0x67
        _emit 0x00
        _emit 0x17
        _emit 0xb7
        _emit 0x51
        _emit 0x39
    L0040f5fc:
            mov dword ptr [esp + 0xc], edx
            mov dword ptr [esp + 0x10], 0
            fild qword ptr [esp + 0xc]
            _emit 0xd8
        _emit 0x0d
        _emit 0x00
        _emit 0x93
        _emit 0x67
        _emit 0x00
            _emit 0xd8
        _emit 0x05
        _emit 0x24
        _emit 0xf6
        _emit 0x58
        _emit 0x00
            _emit 0xd9
        _emit 0x15
        _emit 0x24
        _emit 0xf6
        _emit 0x58
        _emit 0x00
            fcomp dword ptr [gFLOAT_00589440]
            fnstsw ax
            test ah, 0x41
            jne L0040f641
            _emit 0xc7
        _emit 0x05
        _emit 0x00
        _emit 0x93
        _emit 0x67
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0x00
            _emit 0xc7
        _emit 0x05
        _emit 0x24
        _emit 0xf6
        _emit 0x58
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0x80
        _emit 0x3f
            jmp L0040f668
    L0040f641:
            _emit 0xd9
        _emit 0x05
        _emit 0x24
        _emit 0xf6
        _emit 0x58
        _emit 0x00
            fcomp dword ptr [gFLOAT_00589418]
            fnstsw ax
            test ah, 1
            je L0040f668
            _emit 0xc7
        _emit 0x05
        _emit 0x00
        _emit 0x93
        _emit 0x67
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0x00
            _emit 0xc7
        _emit 0x05
        _emit 0x24
        _emit 0xf6
        _emit 0x58
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0x00
    L0040f668:
            fld dword ptr [gFLOAT_00589440]
            _emit 0xd8
        _emit 0x25
        _emit 0x24
        _emit 0xf6
        _emit 0x58
        _emit 0x00
            fld dword ptr [esi + 0x18d8]
            fld dword ptr [esi + 0x18e4]
            fld dword ptr [esi + 0x18dc]
            fld dword ptr [esi + 0x18e8]
            fld dword ptr [esi + 0x18e0]
            fld dword ptr [esi + 0x18ec]
            fxch st(5)
            fmul st(0), st(6)
            fxch st(4)
            _emit 0xd8
        _emit 0x0d
        _emit 0x24
        _emit 0xf6
        _emit 0x58
        _emit 0x00
            push ecx
            push edi
            faddp st(4), st(0)
            fxch st(2)
            fmul st(0), st(5)
            fxch st(3)
            fstp dword ptr [esp + 0x14]
            _emit 0xd8
        _emit 0x0d
        _emit 0x24
        _emit 0xf6
        _emit 0x58
        _emit 0x00
            fxch st(1)
            fmul st(0), st(4)
            fxch st(1)
            faddp st(2), st(0)
            fxch st(2)
            _emit 0xd8
        _emit 0x0d
        _emit 0x24
        _emit 0xf6
        _emit 0x58
        _emit 0x00
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            faddp st(1), st(0)
            fstp dword ptr [esp + 0x1c]
            fstp st(0)
            call BrMatrix34Copy
            mov ecx, dword ptr [esp + 0x1c]
            mov edx, dword ptr [esp + 0x18]
            mov eax, dword ptr [esp + 0x14]
            add esp, 8
            push ecx
            push edx
            push eax
            push edi
            call BrMatrix34PreTranslate
            _emit 0xd9
        _emit 0x05
        _emit 0x00
        _emit 0x93
        _emit 0x67
        _emit 0x00
            fcomp dword ptr [gFLOAT_00589418]
            add esp, 0x10
            fnstsw ax
            test ah, 1
            je L0040f71b
            _emit 0xd9
        _emit 0x05
        _emit 0x00
        _emit 0x93
        _emit 0x67
        _emit 0x00
            fsub qword ptr [gSwing_forward_speed_threshold]
            _emit 0xd9
        _emit 0x1d
        _emit 0x00
        _emit 0x93
        _emit 0x67
        _emit 0x00
    L0040f71b:
            _emit 0xd9
        _emit 0x05
        _emit 0x00
        _emit 0x93
        _emit 0x67
        _emit 0x00
            fcomp dword ptr [gFLOAT_00589418]
            fnstsw ax
            test ah, 0x41
            jne L0040f740
            _emit 0xd9
        _emit 0x05
        _emit 0x00
        _emit 0x93
        _emit 0x67
        _emit 0x00
            fsub qword ptr [gMatchDouble_00589468]
            _emit 0xd9
        _emit 0x1d
        _emit 0x00
        _emit 0x93
        _emit 0x67
        _emit 0x00
    L0040f740:
            push 0
            push 0
            push 0
            lea edx, [edi + 0x24]
            lea ecx, [esi + 0x4c]
            call CollideCamera2
            pop edi
            pop esi
            pop ebx
            add esp, 0xc
            ret
            nop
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

// FUNCTION: CARMA2_HW 0x0040f4a0
tCar_spec* C2_HOOK_FASTCALL GetRaceLeader(void) {
    int i;
    int best;
    tCar_spec* leader;

    leader = gRace_board[0].car;
    best = gRace_board[0].meter;
    if (gCurrent_net_game->type == eNet_game_type_foxy) {
        i = gIt_or_fox;
        if (i >= 0 && i < gNumber_of_net_players) {
            return gRace_board[i].car;
        }
    }
    if (gNumber_of_net_players > 1) {
        for (i = 1; i < gNumber_of_net_players; i++) {
            if (gRace_board[i].meter < best) {
                best = gRace_board[i].meter;
                leader = gRace_board[i].car;
            }
        }
    }
    return leader;
}

void C2_HOOK_FASTCALL CheckCameraHither(void) {
    br_camera *cam;
    // GLOBAL: CARMA2_HW 0x0067931c
    static int old_hither;

    cam = gCamera->type_data;
    if (TestForNan(&cam->hither_z)) {
        cam->hither_z = (float)old_hither;
    }
    old_hither = (int)cam->hither_z;
}

void C2_HOOK_FASTCALL AmIGettingBoredWatchingCameraSpin(void) {
    // GLOBAL: CARMA2_HW 0x00679298
    static tU32 time_of_death;

    // GLOBAL: CARMA2_HW 0x00679320
    static tU32 headup_timer;
    char s[256];

    if (gNet_mode != eNet_mode_none
            && (gCurrent_net_game->type == eNet_game_type_4
                    || gCurrent_net_game->type == eNet_game_type_fight_to_death)) {
        if (!gRace_finished) {
            time_of_death = 0;
            gOpponent_viewing_mode = 0;
        } else if (time_of_death == 0) {
            time_of_death = GetRaceTime();
        } else if (GetRaceTime() >= time_of_death + 10000) {
            if (gOpponent_viewing_mode == 0) {
                gOpponent_viewing_mode = 1;
                gNet_player_to_view_index = -2;
                ViewNetPlayer();
            }
            if (gNet_player_to_view_index >= gNumber_of_net_players) {
                gNet_player_to_view_index = -2;
                ViewNetPlayer();
            }
            if (gNet_player_to_view_index < 0 && gCar_to_view != GetRaceLeader()) {
                gNet_player_to_view_index = -2;
                ViewNetPlayer();
            }
            if ((GetRaceTime() > headup_timer + 1000 || headup_timer > GetRaceTime()) && gRace_over_reason == eRace_not_over_yet) {
                strcpy(s, GetMiscString(eMiscString_watching));
                strcat(s, " ");
                if (gNet_player_to_view_index >= 0) {
                    strcat(s, gNet_players[gNet_player_to_view_index].player_name);
                } else {
                    strcat(s, GetMiscString(eMiscString_race_leader));
                }
                headup_timer = GetRaceTime();
                NewTextHeadupSlot(6, 0, 500, -4, s);
            }
        }
    }
}

// FUNCTION: CARMA2_HW 0x00410be0
void C2_HOOK_FASTCALL SaveCameraPosition(int i) {
    if (gSave_camera[i].saved != 1) {
        gSave_camera[i].zoom = gCamera_zoom;
        gSave_camera[i].yaw = gCamera_yaw;
        gSave_camera[i].saved = 1;
    }
}

// FUNCTION: CARMA2_HW 0x00410c20
void C2_HOOK_FASTCALL RestoreCameraPosition(int i) {
    if (gSave_camera[i].saved != 0) {
        gCamera_zoom = gSave_camera[i].zoom;
        gCamera_yaw = gSave_camera[i].yaw;
        gSave_camera[i].saved = 0;
    }
}

void C2_HOOK_FASTCALL DoCameraControls(tCamera_key_flags *pCamera_controls, tU32 pTime_difference) {
    int flag;
    int swirl_mode;
    int up_and_down_mode;
    int going_down;
    // GLOBAL: CARMA2_HW 0x0067930c
    static int last_swirl_mode;

    flag = 0;
    swirl_mode = !GetRuntimeVariable(99) && gRace_finished && !gAction_replay_mode && (gCar_to_view == &gProgram_state.current_car || gCar_to_view->knackered);
    up_and_down_mode = swirl_mode && !gCamera_has_collided;
    going_down = gCamera_zoom > 1.0;
    if (last_swirl_mode != swirl_mode) {
        if (swirl_mode) {
            SaveCameraPosition(0);
        } else {
            RestoreCameraPosition(0);
        }
        last_swirl_mode = swirl_mode;
    }
    if (gMap_view != 2 && !gProgram_state.cockpit_on && (!gAction_replay_mode || gAction_replay_camera_mode < kActionReplayCameraMode_Panning)) {
        if (pCamera_controls->field_0x0_bit2 || (up_and_down_mode && !going_down)) {
            gCamera_zoom += (float)pTime_difference * 5.f / 10000.f / (float)(2 * swirl_mode + 1);
            if (gCamera_zoom > 2.f) {
                gCamera_zoom = 2.f;
            }
            if (up_and_down_mode && gCamera_zoom > 1.f) {
                gCamera_zoom = 1.f;
            }
        }
        if (pCamera_controls->field_0x0_bit1 || (up_and_down_mode && going_down)) {
            float zoom;

            gCamera_zoom -= (float)pTime_difference * 5.f / 10000.f / (float)(2 * swirl_mode + 1);
            if (gAction_replay_camera_mode == kActionReplayCameraMode_Peds) {
                zoom = 0.001f;
            } else {
                zoom = 0.1f;
            }
            if (gCamera_zoom < zoom) {
                gCamera_zoom = zoom;
            }
            if (up_and_down_mode && gCamera_zoom < 1.0f) {
                gCamera_zoom = 1.0f;
            }
        }
        if (swirl_mode && gProgram_state.current_car.speedo_speed < 0.001449275362318841) {
            pCamera_controls->field_0x0_bit4 = 0;
            pCamera_controls->field_0x0_bit3 = 1;
        }

        if (gCamera_sign ? pCamera_controls->field_0x0_bit3 : pCamera_controls->field_0x0_bit4) {
            if (!gCamera_reset) {
                gCamera_yaw += BrDegreeToAngle((float)pTime_difference * 0.05f);
            }
            flag = 1;
        }
        if (gCamera_sign ? pCamera_controls->field_0x0_bit4 : pCamera_controls->field_0x0_bit3) {
            if (!gCamera_reset) {
                gCamera_yaw -= BrDegreeToAngle((float)pTime_difference * 0.05f);
            }
            if (flag) {
                gCamera_yaw = 0;
                gCamera_reset = 1;
            }
        } else {
            if (!flag) {
                gCamera_reset = 0;
            }
        }
    }
}

void C2_HOOK_FASTCALL MoveWithWheels(tCar_spec* pCar, br_vector3* pDir, int pManual_swing) {
    br_angle yaw;
    br_angle theta;
    // GLOBAL: CARMA2_HW 0x0058f638
    static int move_with_wheels = 1;


    if (pCar != NULL && pCar->speed <= 0.0001f && !gCamera_mode) {
        if (pManual_swing) {
            if (gCamera_yaw > BrDegreeToAngle(180)) {
                yaw = gCamera_yaw - BrDegreeToAngle(180);
            } else {
                yaw = gCamera_yaw;
            }
            if (yaw > BrDegreeToAngle(45) && yaw < BrDegreeToAngle(135)) {
                if (move_with_wheels) {
                    theta = BrRadianToAngle(atan2f(pCar->wpos[0].v[2] * pCar->curvature, 1.f));
                    gCamera_yaw += (-2 * gCamera_sign + 1) * theta;
                    move_with_wheels = 0;
                }
            } else {
                if (!move_with_wheels) {
                    theta = BrRadianToAngle(atan2f(pCar->wpos[0].v[2] * pCar->curvature, 1.f));
                    gCamera_yaw -= (-2 * gCamera_sign + 1) * theta;
                    move_with_wheels = 1;
                }
            }
        }
        if (move_with_wheels) {
            if (!gCar_flying && gAction_replay_camera_mode != kActionReplayCameraMode_Rigid) {
                theta = BrRadianToAngle(atan2f(pCar->wpos[0].v[2] * pCar->curvature, 1.f));
                DrVector3RotateY(pDir, theta);
            }
        }
    }
}

// FUNCTION: CARMA2_HW 0x00410c60
void C2_NAKED C2_HOOK_FASTCALL GeneralisedPositionExternalCamera(tCar_spec* pCar, br_matrix34* pMat, br_vector3* pPos, float pSpeed, float pSpeedo_speed, br_vector3* pDirection, br_vector3* pOmega, tU32 pTime_difference) {
#ifndef CARPOCALYPSE2_MATCHING
    br_vector3 old_camera_pos;
    br_matrix34* m1;
    int swoop;

    m1 = &gCamera->t.t.mat;
    swoop = gCountdown && gCamera_height > pPos->v[1] + 0.001f;
    BrVector3Copy(&old_camera_pos, &gCamera->t.t.translate.t);
    if (!gProgram_state.cockpit_on) {
        int manual_swing;
        float d;
        float l;
        float height_inc;
        float time;

        DoCameraControls(&gCamera_key_flags, pTime_difference);
        manual_swing = gCamera_key_flags.field_0x0_bit4 || gCamera_key_flags.field_0x0_bit3 || swoop;
        if (swoop) {
            gCamera_yaw = 0;
        }
        if (fabsf(pSpeedo_speed) > 0.0006f && gCamera_mode > 0) {
            gCamera_mode = -1;
            if (gAction_replay_camera_mode == kActionReplayCameraMode_Standard) {
                gCamera_sign = 0;
            } else if (BrVector3Dot((br_vector3*)pMat->m[2], pDirection) <= 0.f) {
                gCamera_sign = 0;
            } else {
                gCamera_sign = 1;
            }
        }
        if (pCar != NULL && pCar->frame_collision_flag && gCamera_mode != -2
                && (!gAction_replay_mode || ARReplayForwards())) {
            gCamera_mode = 1;
        }
        if (gCar_flying || gCamera_reset
                || gCamera_mode == -2 || gAction_replay_camera_mode == kActionReplayCameraMode_Rigid) {
            gCamera_mode = 0;
        }
        d = sqrtf(gCamera_zoom) + 4.f / WORLD_SCALE;
        if (!gCamera_mode || gCamera_mode == -1) {
            br_vector3 vn;
            br_vector3 a;

            if (gAction_replay_camera_mode == kActionReplayCameraMode_Rigid) {
                BrVector3Negate(&vn, (br_vector3 *) pMat->m[2]);
            } else {
                BrVector3Copy(&vn, pDirection);
            }
            MoveWithWheels(pCar, &vn, manual_swing);
            vn.v[1] = 0.0f;
            BrVector3Normalise(&vn, &vn);
            vn.v[1] = 0.0f;
            if (gCar_flying || gAction_replay_camera_mode == kActionReplayCameraMode_Rigid) {
                gCamera_sign = 0;
            }
            if (!gAction_replay_mode || !ARReplayIsReallyPaused()) {
                SwingCamera(pMat, m1, &vn, pOmega, pSpeed, pSpeedo_speed, pTime_difference, pCar);
            } else {
                SwingCamera(pMat, m1, &vn, pOmega, pSpeed, pSpeedo_speed, 0, pCar);
            }
            BrVector3Scale(&a, &vn, d);
            BrVector3Sub(&gCamera->t.t.translate.t, pPos, &a);
            BrVector3Copy(&gView_direction, &vn);
        } else {
            gUNK_006792f4 = 0;
            gUNK_006792f8 = 0;
        }
        if (gCamera_mode == 1) {
            br_vector3 vn;
            br_vector3 a;
            br_scalar dist;
            br_scalar l;

            BrVector3Sub(&a, pPos, &old_camera_pos);
            BrVector3Copy(&old_camera_pos, &gCamera_pos_before_collide);
            a.v[1] = 0.0f;
            if (manual_swing) {
                DrVector3RotateY(&a, (gCamera_sign == 0 ? 1 : -1) * (gCamera_yaw - gOld_yaw__car));
                gCamera_yaw = gOld_yaw__car;
            }
            BrVector3Normalise(&vn, &a);
            if (gAction_replay_camera_mode != kActionReplayCameraMode_Standard || manual_swing
                    || BrVector3Dot((br_vector3*)pMat->m[2], &vn) < BrVector3Dot((br_vector3*)pMat->m[2], &gView_direction)) {
                BrVector3Copy(&gView_direction, &vn);
            }
            BrVector3Scale(&vn, &vn, -d);
            BrVector3Accumulate(&a, &vn);
            dist = BrVector3Length(&a);
            l = (float)pTime_difference / 1000.0f * (dist + 1.0f) / dist;
            if (gAction_replay_camera_mode != kActionReplayCameraMode_Standard
                    && l < 1.0f && BrVector3Dot(&a, &vn) > 0.0f) {
                BrVector3Scale(&a, &a, l - 1.f);
                BrVector3Accumulate(&vn, &a);
            }
            BrVector3Add(&gCamera->t.t.translate.t, pPos, &vn);
        }

        height_inc = gCamera_zoom * gCamera_zoom + 0.3f;
        time = pTime_difference / 1000.f;
        if (!gCamera_frozen && (!gAction_replay_mode || !ARReplayIsReallyPaused())) {
            if (pTime_difference >= 5000) {
                gCamera_height = pPos->v[1];
            } else if (swoop) {
                if (time > 0.2f) {
                    time = 0.2f;
                }
                gCamera_height -= 5.0f * time;
                if (gCamera_height < pPos->v[1]) {
                    gCamera_height = pPos->v[1];
                }
            } else {
                gCamera_height += 5.0f * time * pPos->v[1];
                gCamera_height /= 5.0f * time + 1.0f;
            }
        }
        l = pDirection->v[1] * d;
        if (l > 0) {
            br_scalar new_height = pPos->v[1] - l - height_inc / 2.0f;
            if (new_height > gCamera_height) {
                gCamera_height = new_height;
            }
        }

        gCamera->t.t.translate.t.v[1] = height_inc + gCamera_height;
        BrVector3Copy(&gCamera_pos_before_collide, &gCamera->t.t.translate.t);
        CollideCameraWithOtherCars(pPos, &gCamera->t.t.translate.t);
        CollideCamera2(pPos, &gCamera->t.t.translate.t, &old_camera_pos,
            manual_swing || gCamera_key_flags.field_0x0_bit1 || gCamera_key_flags.field_0x0_bit2, pCar != NULL ? pCar->collision_info : NULL);
        if (gCamera_has_collided && swoop) {
            gCamera_height = pPos->v[1];
        }
        PointCameraAtCar(pPos, m1, 1.f);
    }
    gOld_yaw__car = gCamera_yaw;
    gOld_zoom = (int)gCamera_zoom;
#else
    __asm {
            sub esp, 0x54
            mov eax, dword ptr [gCamera]
            mov dword ptr [esp + 0x10], ecx
            push ebx
            xor ebx, ebx
            lea ecx, [eax + 0x2c]
            mov eax, dword ptr [gCountdown]
            push ebp
            push esi
            cmp eax, ebx
            push edi
            mov dword ptr [esp + 0x10], edx
            mov dword ptr [esp + 0x24], ecx
            mov ebp, 1
            je L00410cad
            mov edx, dword ptr [esp + 0x68]
            mov dword ptr [esp + 0x1c], ebp
            fld dword ptr [edx + 4]
            fsub qword ptr [gMatchDouble_005894b8]
            fld dword ptr [gCamera_height]
            fxch st(1)
            fcompp
            fnstsw ax
            test ah, 1
            jne L00410cb1
    L00410cad:
            mov dword ptr [esp + 0x1c], ebx
    L00410cb1:
            lea eax, [ecx + 0x24]
            mov dword ptr [esp + 0x28], eax
            mov eax, dword ptr [eax]
            mov dword ptr [esp + 0x58], eax
            mov edx, dword ptr [ecx + 0x28]
            mov dword ptr [esp + 0x5c], edx
            mov eax, dword ptr [ecx + 0x2c]
            mov dword ptr [esp + 0x60], eax
            mov eax, dword ptr [gProgram_state+0x4c]
            cmp eax, ebx
            jne L0041190b
            mov ecx, 0x63
            mov dword ptr [esp + 0x18], ebx
            call GetRuntimeVariable
            test eax, eax
            jne L00410d13
            cmp dword ptr [gRace_finished], ebx
            je L00410d13
            cmp dword ptr [gPed_676914], ebx
            jne L00410d13
            mov eax, dword ptr [gCar_to_view]
            cmp eax, offset gProgram_state+0xac
            je L00410d0f
            cmp dword ptr [eax + 0x1d4], ebx
            je L00410d13
    L00410d0f:
            mov ecx, ebp
            jmp L00410d15
    L00410d13:
            xor ecx, ecx
    L00410d15:
            cmp ecx, ebx
            je L00410d25
            cmp dword ptr [gCamera_has_collided], ebx
            jne L00410d25
            mov esi, ebp
            jmp L00410d27
    L00410d25:
            xor esi, esi
    L00410d27:
            fld dword ptr [gCamera_zoom]
            fcomp dword ptr [gFLOAT_00589440]
            fnstsw ax
            test ah, 0x41
            jne L00410d3e
            mov edx, ebp
            jmp L00410d40
    L00410d3e:
            xor edx, edx
    L00410d40:
            _emit 0x3b
        _emit 0x0d
        _emit 0x0c
        _emit 0x93
        _emit 0x67
        _emit 0x00
            je L00410db4
            mov eax, dword ptr [gSave_camera]
            cmp ecx, ebx
            je L00410d7b
            cmp eax, ebp
            je L00410da5
            mov eax, dword ptr [gCamera_zoom]
            mov di, word ptr [gCamera_yaw]
            mov dword ptr [gSave_camera+0x4], eax
            mov word ptr [gSave_camera+0x8], di
            mov dword ptr [gSave_camera], ebp
            _emit 0x89
        _emit 0x0d
        _emit 0x0c
        _emit 0x93
        _emit 0x67
        _emit 0x00
            jmp L00410dbb
    L00410d7b:
            cmp eax, ebx
            je L00410da5
            mov eax, dword ptr [gSave_camera+0x4]
            mov di, word ptr [gSave_camera+0x8]
            mov dword ptr [gCamera_zoom], eax
            mov word ptr [gCamera_yaw], di
            mov dword ptr [gSave_camera], ebx
            _emit 0x89
        _emit 0x0d
        _emit 0x0c
        _emit 0x93
        _emit 0x67
        _emit 0x00
            jmp L00410dbb
    L00410da5:
            mov di, word ptr [gCamera_yaw]
            _emit 0x89
        _emit 0x0d
        _emit 0x0c
        _emit 0x93
        _emit 0x67
        _emit 0x00
            jmp L00410dbb
    L00410db4:
            mov di, word ptr [gCamera_yaw]
    L00410dbb:
            mov eax, dword ptr [gMap_view]
            mov ebp, dword ptr [gCamera_sign]
            cmp eax, 2
            je L00411010
            cmp dword ptr [gProgram_state+0x4c], ebx
            jne L00411010
            cmp dword ptr [gPed_676914], ebx
            je L00410def
            cmp dword ptr [gAction_replay_camera_mode], ebx
            jg L00411010
    L00410def:
            mov ebx, dword ptr [gCamera_key_flags]
            test bl, 4
            jne L00410e02
            test esi, esi
            je L00410e72
            test edx, edx
            jne L00410e72
    L00410e02:
            mov eax, dword ptr [esp + 0x7c]
            mov dword ptr [esp + 0x3c], 0
            mov dword ptr [esp + 0x38], eax
            lea eax, [ecx + ecx + 1]
            fild qword ptr [esp + 0x38]
            mov dword ptr [esp + 0x38], eax
            fild dword ptr [esp + 0x38]
            fxch st(1)
            fmul dword ptr [gMatchFloat_005894c0]
            fxch st(1)
            fdivp st(1), st(0)
            fadd dword ptr [gCamera_zoom]
            fst dword ptr [gCamera_zoom]
            fcomp dword ptr [gMatchFloat_00589484]
            fnstsw ax
            test ah, 0x41
            jne L00410e51
            mov dword ptr [gCamera_zoom], 0x40000000
    L00410e51:
            test esi, esi
            je L00410e72
            fld dword ptr [gCamera_zoom]
            fcomp dword ptr [gFLOAT_00589440]
            fnstsw ax
            test ah, 0x41
            jne L00410e72
            mov dword ptr [gCamera_zoom], 0x3f800000
    L00410e72:
            test bl, 2
            jne L00410e87
            test esi, esi
            je L00410f25
            test edx, edx
            je L00410f25
    L00410e87:
            mov edx, dword ptr [esp + 0x7c]
            mov dword ptr [esp + 0x3c], 0
            mov dword ptr [esp + 0x38], edx
            lea eax, [ecx + ecx + 1]
            fild qword ptr [esp + 0x38]
            mov dword ptr [esp + 0x38], eax
            mov edx, dword ptr [gAction_replay_camera_mode]
            fild dword ptr [esp + 0x38]
            fxch st(1)
            fmul dword ptr [gMatchFloat_005894c0]
            fxch st(1)
            fdivp st(1), st(0)
            cmp edx, 5
            fsubr dword ptr [gCamera_zoom]
            fstp dword ptr [gCamera_zoom]
            jne L00410ed2
            fld qword ptr [gMatchDouble_005894c8]
            jmp L00410ed8
    L00410ed2:
            fld qword ptr [gMatchDouble_005894d0]
    L00410ed8:
            fld dword ptr [gCamera_zoom]
            fcompp
            fnstsw ax
            test ah, 1
            je L00410f25
            cmp dword ptr [gAction_replay_camera_mode], 5
            jne L00410ef8
            fld qword ptr [gMatchDouble_005894c8]
            jmp L00410efe
    L00410ef8:
            fld qword ptr [gMatchDouble_005894d0]
    L00410efe:
            fstp dword ptr [gCamera_zoom]
            test esi, esi
            je L00410f25
            fld dword ptr [gCamera_zoom]
            fcomp dword ptr [gFLOAT_00589440]
            fnstsw ax
            test ah, 1
            je L00410f25
            mov dword ptr [gCamera_zoom], 0x3f800000
    L00410f25:
            test ecx, ecx
            je L00410f48
            fld dword ptr [gProgram_state+0x550]
            fcomp qword ptr [gMatchDouble_005894d8]
            fnstsw ax
            test ah, 1
            je L00410f48
            and ebx, 0xffffffef
            or ebx, 8
            mov dword ptr [gCamera_key_flags], ebx
    L00410f48:
            test ebp, ebp
            mov eax, ebx
            je L00410f53
            shr eax, 3
            jmp L00410f56
    L00410f53:
            shr eax, 4
    L00410f56:
            mov esi, dword ptr [gCamera_reset]
            and eax, 1
            test eax, eax
            je L00410f9a
            test esi, esi
            jne L00410f92
            mov ecx, dword ptr [esp + 0x7c]
            mov dword ptr [esp + 0x3c], esi
            mov dword ptr [esp + 0x38], ecx
            fild qword ptr [esp + 0x38]
            fmul dword ptr [gMatchFloat_005894e0]
            fmul qword ptr [gDegreesToAngle_00589400]
            call _ftol
            add di, ax
            mov word ptr [gCamera_yaw], di
    L00410f92:
            mov dword ptr [esp + 0x18], 1
    L00410f9a:
            test ebp, ebp
            mov eax, ebx
            je L00410fa5
            shr eax, 4
            jmp L00410fa8
    L00410fa5:
            shr eax, 3
    L00410fa8:
            and eax, 1
            test eax, eax
            je L00410ffc
            test esi, esi
            jne L00410fde
            mov edx, dword ptr [esp + 0x7c]
            mov dword ptr [esp + 0x3c], esi
            mov dword ptr [esp + 0x38], edx
            fild qword ptr [esp + 0x38]
            fmul dword ptr [gMatchFloat_005894e0]
            fmul qword ptr [gMatchDouble_005894e8]
            call _ftol
            add di, ax
            mov word ptr [gCamera_yaw], di
    L00410fde:
            mov eax, dword ptr [esp + 0x18]
            test eax, eax
            je L00411016
            xor di, di
            mov dword ptr [gCamera_reset], 1
            mov word ptr [gCamera_yaw], di
            jmp L00411016
    L00410ffc:
            mov eax, dword ptr [esp + 0x18]
            test eax, eax
            jne L00411016
            mov dword ptr [gCamera_reset], 0
            jmp L00411016
    L00411010:
            mov ebx, dword ptr [gCamera_key_flags]
    L00411016:
            test bl, 0x18
            jne L0041102b
            mov eax, dword ptr [esp + 0x1c]
            mov dword ptr [esp + 0x14], 0
            test eax, eax
            je L00411033
    L0041102b:
            mov dword ptr [esp + 0x14], 1
    L00411033:
            test bl, 6
            mov dword ptr [esp + 0x38], 0
            je L00411048
            mov dword ptr [esp + 0x38], 1
    L00411048:
            mov eax, dword ptr [esp + 0x1c]
            test eax, eax
            je L00411062
            xor di, di
            mov dword ptr [esp + 0x14], 1
            mov word ptr [gCamera_yaw], di
    L00411062:
            fld dword ptr [esp + 0x70]
            fabs
            fcomp qword ptr [gSwing_reverse_speed_threshold]
            mov edx, dword ptr [esp + 0x74]
            mov ecx, dword ptr [gCamera_mode]
            fnstsw ax
            test ah, 0x41
            jne L004110a1
            test ecx, ecx
            jle L004110a1
            mov eax, dword ptr [gAction_replay_camera_mode]
            or ecx, 0xffffffff
            test eax, eax
            mov dword ptr [gCamera_mode], ecx
            jne L00411932
            xor ebp, ebp
            mov dword ptr [gCamera_sign], ebp
    L004110a1:
            mov ebx, dword ptr [esp + 0x10]
    L004110a5:
            mov esi, dword ptr [esp + 0x20]
            test esi, esi
            je L004110f5
            mov eax, dword ptr [esi + 0x64]
            test eax, eax
            je L004110f5
            cmp ecx, -2
            je L004110f5
            mov eax, dword ptr [gPed_676914]
            test eax, eax
            je L004110d8
            call ARReplayForwards
            mov di, word ptr [gCamera_yaw]
            test eax, eax
            je L004110e5
            mov ebp, dword ptr [gCamera_sign]
    L004110d8:
            mov ecx, 1
            mov dword ptr [gCamera_mode], ecx
            jmp L004110f1
    L004110e5:
            mov ecx, dword ptr [gCamera_mode]
            mov ebp, dword ptr [gCamera_sign]
    L004110f1:
            mov edx, dword ptr [esp + 0x74]
    L004110f5:
            mov eax, dword ptr [gCar_flying]
            test eax, eax
            jne L00411115
            mov eax, dword ptr [gCamera_reset]
            test eax, eax
            jne L00411115
            cmp ecx, -2
            je L00411115
            cmp dword ptr [gAction_replay_camera_mode], 4
            jne L0041111d
    L00411115:
            xor ecx, ecx
            mov dword ptr [gCamera_mode], ecx
    L0041111d:
            fld dword ptr [gCamera_zoom]
            fsqrt
            test ecx, ecx
            fsub dword ptr [gMatchFloat_005894f8]
            fstp dword ptr [esp + 0x18]
            je L00411154
            cmp ecx, -1
            je L00411154
            mov esi, dword ptr [esp + 0x24]
            mov ebx, dword ptr [esp + 0x68]
            xor edx, edx
            mov word ptr [gUNK_006792f4], dx
            mov dword ptr [gUNK_006792f8], edx
            jmp L00411433
    L00411154:
            cmp dword ptr [gAction_replay_camera_mode], 4
            jne L00411169
            fld dword ptr [ebx + 0x18]
            fchs
            fld dword ptr [ebx + 0x20]
            fchs
            jmp L0041116e
    L00411169:
            _emit 0xd9
        _emit 0x02
            fld dword ptr [edx + 8]
    L0041116e:
            test esi, esi
            je L004112f7
            fld dword ptr [esi + 0x7c]
            fcomp dword ptr [gMatchFloat_005894fc]
            fnstsw ax
            test ah, 0x41
            je L004112f7
            test ecx, ecx
            jne L004112f7
            mov eax, dword ptr [esp + 0x14]
            test eax, eax
            je L0041124e
            cmp di, 0x7ff8
            mov ax, di
            jbe L004111b5
            sub ax, 0x7ff8
            mov dword ptr [esp + 0x30], eax
            mov ax, word ptr [esp + 0x30]
    L004111b5:
            cmp ax, 0x1ffe
            jbe L00411204
            cmp ax, 0x5ffa
            jae L00411204
            _emit 0xa1
        _emit 0x38
        _emit 0xf6
        _emit 0x58
        _emit 0x00
            test eax, eax
            je L004112f7
            fld dword ptr [esi + 0x122c]
            fmul dword ptr [esi + 0x1254]
            fld qword ptr [gOne_00589438]
            fpatan
            fmul qword ptr [gRadiansToAngle_00589448]
            call _ftol
            lea ecx, [ebp + ebp]
            mov edx, 1
            sub edx, ecx
            _emit 0xc7
        _emit 0x05
        _emit 0x38
        _emit 0xf6
        _emit 0x58
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0x00
            jmp L00411241
    L00411204:
            _emit 0xa1
        _emit 0x38
        _emit 0xf6
        _emit 0x58
        _emit 0x00
            test eax, eax
            jne L0041125b
            fld dword ptr [esi + 0x122c]
            fmul dword ptr [esi + 0x1254]
            fld qword ptr [gOne_00589438]
            fpatan
            fmul qword ptr [gMatchDouble_00589500]
            call _ftol
            lea ecx, [ebp + ebp]
            mov edx, 1
            sub edx, ecx
            _emit 0xc7
        _emit 0x05
        _emit 0x38
        _emit 0xf6
        _emit 0x58
        _emit 0x00
        _emit 0x01
        _emit 0x00
        _emit 0x00
        _emit 0x00
    L00411241:
            imul eax, edx
            add di, ax
            mov word ptr [gCamera_yaw], di
    L0041124e:
            _emit 0xa1
        _emit 0x38
        _emit 0xf6
        _emit 0x58
        _emit 0x00
            test eax, eax
            je L004112f7
    L0041125b:
            mov eax, dword ptr [gCar_flying]
            test eax, eax
            jne L004112f7
            cmp dword ptr [gAction_replay_camera_mode], 4
            je L004112f7
            fld dword ptr [esi + 0x122c]
            fmul dword ptr [esi + 0x1254]
            fld qword ptr [gOne_00589438]
            fpatan
            fmul qword ptr [gRadiansToAngle_00589448]
            call _ftol
            and eax, 0xffff
            mov dword ptr [esp + 0x30], eax
            fild dword ptr [esp + 0x30]
            fld st(1)
            fxch st(1)
            fmul qword ptr [gBrAngleToRadiansScale]
            fld st(0)
            fld st(1)
            fxch st(1)
            fcos
            fxch st(1)
            fsin
            fxch st(1)
            fst dword ptr [esp + 0x30]
            fxch st(1)
            fst dword ptr [esp + 0x30]
            fxch st(1)
            fst dword ptr [esp + 0x30]
            fmul st(0), st(5)
            fxch st(1)
            fstp dword ptr [esp + 0x2c]
            fxch st(2)
            fmul dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x2c]
            fxch st(4)
            fmul dword ptr [esp + 0x30]
            fxch st(4)
            fmul st(0), st(5)
            fxch st(3)
            faddp st(1), st(0)
            fst dword ptr [esp + 0x30]
            fxch st(2)
            fsubp st(3), st(0)
            fxch st(1)
            fstp st(3)
            fstp st(0)
    L004112f7:
            fld st(1)
            fld st(1)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(2)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gFLOAT_00589430]
            fnstsw ax
            test ah, 0x41
            jne L0041133a
            fdivr qword ptr [gOne_00589438]
            mov dword ptr [esp + 0x44], 0
            fld st(0)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(2)
            fxch st(1)
            fstp dword ptr [esp + 0x40]
            fstp dword ptr [esp + 0x48]
            fstp st(0)
            fstp st(0)
            jmp L00411358
    L0041133a:
            fstp st(0)
            fstp st(0)
            fstp st(0)
            mov dword ptr [esp + 0x40], 0x3f800000
            mov dword ptr [esp + 0x44], 0
            mov dword ptr [esp + 0x48], 0
    L00411358:
            mov eax, dword ptr [gCar_flying]
            test eax, eax
            jne L0041136a
            cmp dword ptr [gAction_replay_camera_mode], 4
            jne L00411374
    L0041136a:
            mov dword ptr [gCamera_sign], 0
    L00411374:
            mov eax, dword ptr [gPed_676914]
            test eax, eax
            je L0041138f
            call ARReplayIsReallyPaused
            test eax, eax
            je L0041138f
            mov eax, dword ptr [esp + 0x20]
            push eax
            push 0
            jmp L00411399
    L0041138f:
            mov edx, dword ptr [esp + 0x20]
            mov eax, dword ptr [esp + 0x7c]
            push edx
            push eax
    L00411399:
            mov ecx, dword ptr [esp + 0x78]
            mov edx, dword ptr [esp + 0x74]
            mov eax, dword ptr [esp + 0x80]
            mov esi, dword ptr [esp + 0x2c]
            push ecx
            push edx
            lea ecx, [esp + 0x50]
            push eax
            push ecx
            mov ecx, dword ptr [esp + 0x28]
            mov edx, esi
            call SwingCamera
            fld dword ptr [esp + 0x40]
            fmul dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x44]
            fmul dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x48]
            fxch st(2)
            mov ebx, dword ptr [esp + 0x68]
            mov edx, dword ptr [esp + 0x28]
            _emit 0xd8
        _emit 0x2b
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            _emit 0xd9
        _emit 0x1a
            fld dword ptr [ebx + 4]
            fsub st(0), st(1)
            fxch st(2)
            fstp st(1)
            fxch st(1)
            fstp dword ptr [esi + 0x28]
            fld dword ptr [ebx + 8]
            fsub st(0), st(1)
            fstp dword ptr [esi + 0x2c]
            mov ecx, dword ptr [esp + 0x44]
            mov edx, dword ptr [esp + 0x48]
            mov eax, dword ptr [esp + 0x40]
            mov di, word ptr [gCamera_yaw]
            mov ebp, dword ptr [gCamera_sign]
            mov dword ptr [gView_direction+0x4], ecx
            mov ecx, dword ptr [gCamera_mode]
            mov dword ptr [gView_direction+0x8], edx
            fstp st(0)
            mov dword ptr [gView_direction], eax
            xor edx, edx
    L00411433:
            cmp ecx, 1
            jne L00411748
            _emit 0xd9
        _emit 0x03
            fsub dword ptr [gCamera_pos_before_collide]
            mov eax, dword ptr [esp + 0x14]
            mov ecx, dword ptr [gCamera_pos_before_collide+0x4]
            fld dword ptr [ebx + 8]
            fsub dword ptr [gCamera_pos_before_collide+0x8]
            fxch st(1)
            fstp dword ptr [esp + 0x4c]
            cmp eax, edx
            mov eax, dword ptr [gCamera_pos_before_collide]
            mov dword ptr [esp + 0x58], eax
            mov eax, dword ptr [gCamera_pos_before_collide+0x8]
            fstp dword ptr [esp + 0x54]
            mov dword ptr [esp + 0x5c], ecx
            mov dword ptr [esp + 0x60], eax
            je L0041150e
            mov ax, word ptr [gOld_yaw__car]
            sub di, ax
            mov word ptr [gCamera_yaw], ax
            neg ebp
            sbb ebp, ebp
            and ebp, 0xfffffffe
            inc ebp
            imul edi, ebp
            fld dword ptr [esp + 0x54]
            fld dword ptr [esp + 0x54]
            mov eax, edi
            and eax, 0xffff
            mov dword ptr [esp + 0x70], eax
            fild dword ptr [esp + 0x70]
            fmul qword ptr [gBrAngleToRadiansScale]
            fld st(0)
            fld st(1)
            fxch st(1)
            fcos
            fxch st(1)
            fsin
            fxch st(1)
            fst dword ptr [esp + 0x70]
            fxch st(1)
            fst dword ptr [esp + 0x70]
            fxch st(1)
            fst dword ptr [esp + 0x68]
            fmul dword ptr [esp + 0x4c]
            fxch st(1)
            fstp dword ptr [esp + 0x70]
            fxch st(3)
            fmul dword ptr [esp + 0x70]
            fld dword ptr [esp + 0x70]
            fxch st(3)
            fmul dword ptr [esp + 0x68]
            fxch st(3)
            fmul dword ptr [esp + 0x4c]
            fxch st(4)
            faddp st(1), st(0)
            fstp dword ptr [esp + 0x70]
            mov ecx, dword ptr [esp + 0x70]
            fxch st(2)
            fsubp st(1), st(0)
            mov dword ptr [esp + 0x4c], ecx
            fstp dword ptr [esp + 0x54]
            fstp st(0)
    L0041150e:
            fld dword ptr [esp + 0x54]
            fld dword ptr [esp + 0x4c]
            fmul dword ptr [esp + 0x4c]
            fxch st(1)
            fmul dword ptr [esp + 0x54]
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gFLOAT_00589430]
            fnstsw ax
            test ah, 0x41
            jne L00411555
            fdivr qword ptr [gOne_00589438]
            fld st(0)
            fmul dword ptr [esp + 0x4c]
            fld dword ptr [gFLOAT_00589418]
            fxch st(2)
            fmul dword ptr [esp + 0x54]
            fxch st(1)
            fxch st(2)
            fxch st(1)
            fstp dword ptr [esp + 0x48]
            jmp L0041156b
    L00411555:
            fstp st(0)
            fld dword ptr [gFLOAT_00589440]
            fld dword ptr [gFLOAT_00589418]
            mov dword ptr [esp + 0x48], 0
    L0041156b:
            mov ecx, dword ptr [gAction_replay_camera_mode]
            cmp ecx, edx
            jne L004115e7
            cmp dword ptr [esp + 0x14], edx
            jne L004115e7
            mov eax, dword ptr [esp + 0x10]
            fld dword ptr [eax + 0x18]
            fld dword ptr [eax + 0x20]
            fld dword ptr [eax + 0x18]
            fld dword ptr [eax + 0x20]
            fld dword ptr [eax + 0x1c]
            fxch st(4)
            fmul st(0), st(6)
            fld dword ptr [eax + 0x1c]
            fxch st(4)
            fmul dword ptr [esp + 0x48]
            faddp st(1), st(0)
            fxch st(4)
            fmul st(0), st(5)
            faddp st(4), st(0)
            fxch st(1)
            fmul dword ptr [gView_direction]
            fxch st(1)
            fmul dword ptr [gView_direction+0x8]
            fxch st(2)
            fmul dword ptr [gView_direction+0x4]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fcompp
            fnstsw ax
            test ah, 0x41
            je L004115e7
            mov eax, dword ptr [gView_direction+0x8]
            fstp st(0)
            fstp st(0)
            fld dword ptr [gView_direction]
            fld dword ptr [gView_direction+0x4]
            mov dword ptr [esp + 0x48], eax
            jmp L004115fe
    L004115e7:
            mov eax, dword ptr [esp + 0x48]
            fld st(1)
            mov dword ptr [gView_direction+0x8], eax
            fstp dword ptr [gView_direction]
            fst dword ptr [gView_direction+0x4]
    L004115fe:
            fld dword ptr [esp + 0x18]
            fchs
            fxch st(2)
            fmul st(0), st(2)
            fld dword ptr [esp + 0x48]
            fxch st(2)
            fmul st(0), st(3)
            fld dword ptr [esp + 0x4c]
            fxch st(3)
            fmul st(0), st(4)
            fld dword ptr [esp + 0x54]
            fxch st(3)
            fstp dword ptr [esp + 0x40]
            fxch st(3)
            fadd dword ptr [esp + 0x40]
            fxch st(1)
            fst dword ptr [esp + 0x44]
            fxch st(3)
            fstp dword ptr [esp + 0x48]
            fxch st(1)
            fadd dword ptr [esp + 0x48]
            fxch st(1)
            fst dword ptr [esp + 0x4c]
            fmul dword ptr [esp + 0x4c]
            fxch st(2)
            fst dword ptr [esp + 0x50]
            fmul dword ptr [esp + 0x50]
            fxch st(1)
            fst dword ptr [esp + 0x54]
            fmul dword ptr [esp + 0x54]
            fxch st(1)
            faddp st(2), st(0)
            mov eax, dword ptr [esp + 0x7c]
            mov dword ptr [esp + 0x34], edx
            mov dword ptr [esp + 0x30], eax
            cmp ecx, edx
            fild qword ptr [esp + 0x30]
            fxch st(1)
            faddp st(2), st(0)
            fxch st(1)
            fsqrt
            fst dword ptr [esp + 0x70]
            fxch st(1)
            fmul dword ptr [gSwing_milliseconds_to_seconds]
            fxch st(1)
            fst dword ptr [esp + 0x70]
            _emit 0xd8
        _emit 0x25
        _emit 0x90
        _emit 0x94
        _emit 0x58
        _emit 0x00
            fxch st(1)
            fmulp st(1), st(0)
            fdiv dword ptr [esp + 0x70]
            fstp dword ptr [esp + 0x70]
            fstp st(0)
            je L00411728
            fld dword ptr [esp + 0x70]
            fcomp dword ptr [gFLOAT_00589440]
            fnstsw ax
            test ah, 1
            je L00411728
            fld dword ptr [esp + 0x50]
            fld dword ptr [esp + 0x4c]
            fmul dword ptr [esp + 0x40]
            fld dword ptr [esp + 0x54]
            fxch st(2)
            fmul dword ptr [esp + 0x44]
            fxch st(2)
            fmul dword ptr [esp + 0x48]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fcomp dword ptr [gFLOAT_00589418]
            fnstsw ax
            test ah, 0x41
            jne L00411728
            fld dword ptr [esp + 0x70]
            fsub dword ptr [gFLOAT_00589440]
            fld dword ptr [esp + 0x4c]
            fld dword ptr [esp + 0x50]
            fld dword ptr [esp + 0x54]
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fadd dword ptr [esp + 0x40]
            fxch st(2)
            fadd dword ptr [esp + 0x44]
            fxch st(1)
            fadd dword ptr [esp + 0x48]
            fxch st(2)
            fstp dword ptr [esp + 0x40]
            fstp dword ptr [esp + 0x44]
            fstp dword ptr [esp + 0x48]
            fstp st(0)
    L00411728:
            _emit 0xd9
        _emit 0x03
            fadd dword ptr [esp + 0x40]
            mov ecx, dword ptr [esp + 0x28]
            _emit 0xd9
        _emit 0x19
            fld dword ptr [ebx + 4]
            fadd dword ptr [esp + 0x44]
            fstp dword ptr [esi + 0x28]
            fld dword ptr [esp + 0x48]
            fadd dword ptr [ebx + 8]
            fstp dword ptr [esi + 0x2c]
    L00411748:
            fld dword ptr [gCamera_zoom]
            mov eax, dword ptr [esp + 0x7c]
            mov dword ptr [esp + 0x34], edx
            fmul dword ptr [gCamera_zoom]
            mov dword ptr [esp + 0x30], eax
            mov eax, dword ptr [gCamera_frozen]
            fild qword ptr [esp + 0x30]
            fxch st(1)
            fsub dword ptr [gMatchFloat_00589514]
            fxch st(1)
            fmul dword ptr [gMatchFloat_00589518]
            fxch st(1)
            fstp dword ptr [esp + 0x68]
            cmp eax, edx
            fstp dword ptr [esp + 0x70]
            jne L00411833
            mov eax, dword ptr [gPed_676914]
            test eax, eax
            je L004117a1
            call ARReplayIsReallyPaused
            test eax, eax
            jne L00411833
    L004117a1:
            cmp dword ptr [esp + 0x7c], 0x1388
            jb L004117b6
            mov ecx, dword ptr [ebx + 4]
            mov dword ptr [gCamera_height], ecx
            jmp L00411833
    L004117b6:
            mov eax, dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x70]
            test eax, eax
            je L00411802
            fcomp dword ptr [gMatchFloat_0058951c]
            fnstsw ax
            test ah, 0x41
            jne L004117d7
            mov dword ptr [esp + 0x70], 0x3e4ccccd
    L004117d7:
            fld dword ptr [esp + 0x70]
            fmul dword ptr [gMatchFloat_00589520]
            fsubr dword ptr [gCamera_height]
            fst dword ptr [gCamera_height]
            fcomp dword ptr [ebx + 4]
            fnstsw ax
            test ah, 1
            je L00411833
            mov edx, dword ptr [ebx + 4]
            mov dword ptr [gCamera_height], edx
            jmp L00411833
    L00411802:
            fmul dword ptr [gMatchFloat_00589520]
            fld dword ptr [ebx + 4]
            fld dword ptr [esp + 0x70]
            fmul dword ptr [gMatchFloat_00589524]
            fxch st(2)
            fmulp st(1), st(0)
            fxch st(1)
            fsubr dword ptr [gFLOAT_00589440]
            fxch st(1)
            fadd dword ptr [gCamera_height]
            fxch st(1)
            fdivp st(1), st(0)
            fstp dword ptr [gCamera_height]
    L00411833:
            mov eax, dword ptr [esp + 0x74]
            fld dword ptr [eax + 4]
            fmul dword ptr [esp + 0x18]
            fcom dword ptr [gFLOAT_00589418]
            fnstsw ax
            test ah, 0x41
            jne L00411875
            fld dword ptr [esp + 0x68]
            fld dword ptr [ebx + 4]
            fsubrp st(2), st(0)
            fmul dword ptr [gMatchFloat_00589494]
            fld dword ptr [gCamera_height]
            fxch st(1)
            fsubp st(2), st(0)
            fcomp st(1)
            fnstsw ax
            test ah, 1
            je L00411875
            fstp dword ptr [gCamera_height]
            jmp L00411877
    L00411875:
            fstp st(0)
    L00411877:
            fld dword ptr [esp + 0x68]
            mov edi, dword ptr [esp + 0x28]
            mov ecx, ebx
            fadd dword ptr [gCamera_height]
            _emit 0xd9
        _emit 0x07
            fxch st(1)
            mov edx, edi
            fstp dword ptr [esi + 0x28]
            fstp dword ptr [gCamera_pos_before_collide]
            mov eax, dword ptr [esi + 0x28]
            mov dword ptr [gCamera_pos_before_collide+0x4], eax
            mov eax, dword ptr [esi + 0x2c]
            mov dword ptr [gCamera_pos_before_collide+0x8], eax
            call CollideCameraWithOtherCars
            mov eax, dword ptr [esp + 0x20]
            test eax, eax
            je L004118b8
            mov ecx, dword ptr [eax + 8]
            jmp L004118ba
    L004118b8:
            xor ecx, ecx
    L004118ba:
            mov eax, dword ptr [esp + 0x14]
            test eax, eax
            jne L004118ce
            mov eax, dword ptr [esp + 0x38]
            test eax, eax
            jne L004118ce
            xor eax, eax
            jmp L004118d3
    L004118ce:
            mov eax, 1
    L004118d3:
            push ecx
            lea ecx, [esp + 0x5c]
            push eax
            push ecx
            mov edx, edi
            mov ecx, ebx
            call CollideCamera2
            mov eax, dword ptr [gCamera_has_collided]
            test eax, eax
            je L004118fd
            mov eax, dword ptr [esp + 0x1c]
            test eax, eax
            je L004118fd
            mov edx, dword ptr [ebx + 4]
            mov dword ptr [gCamera_height], edx
    L004118fd:
            push 0x3f800000
            mov edx, esi
            mov ecx, ebx
            call PointCameraAtCar
    L0041190b:
            mov ax, word ptr [gCamera_yaw]
            fld dword ptr [gCamera_zoom]
            mov word ptr [gOld_yaw__car], ax
            call _ftol
            pop edi
            pop esi
            pop ebp
            mov word ptr [gOld_zoom], ax
            pop ebx
            add esp, 0x54
            ret 0x18
    L00411932:
            mov ebx, dword ptr [esp + 0x10]
            fld dword ptr [edx + 8]
            fld dword ptr [ebx + 0x20]
            fld dword ptr [ebx + 0x1c]
            fld dword ptr [ebx + 0x18]
            fxch st(2)
            fmulp st(3), st(0)
            fmul dword ptr [edx + 4]
            fxch st(1)
            _emit 0xd8
        _emit 0x0a
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fcomp dword ptr [gFLOAT_00589418]
            fnstsw ax
            test ah, 0x41
            jne L00411970
            mov ebp, 1
            mov dword ptr [gCamera_sign], ebp
            jmp L004110a5
    L00411970:
            xor ebp, ebp
            mov dword ptr [gCamera_sign], ebp
            jmp L004110a5
            nop
            nop
            nop
    }
#endif
}

void C2_HOOK_FASTCALL NormalPositionExternalCamera(tCar_spec* pCar, tU32 pTime_difference) {

    GeneralisedPositionExternalCamera(pCar, &pCar->car_master_actor->t.t.mat,
        &pCar->pos, pCar->speed, pCar->speedo_speed, &pCar->direction, &pCar->collision_info->omega, pTime_difference);
}

void C2_HOOK_FASTCALL SetPanningFieldOfView(void) {
    br_camera* camera_ptr;

    camera_ptr = gCamera->type_data;
    if (gPanning_camera_angle == 0) {
        gPanning_camera_angle = BrDegreeToAngle(gCamera_angle * 0.7f);
    }
    camera_ptr->field_of_view = gPanning_camera_angle;
}

// FUNCTION: CARMA2_HW 0x0040ef90
void C2_NAKED C2_HOOK_FASTCALL FrozenCamera(tCar_spec* pCar, tU32 pTime) {
#ifndef CARPOCALYPSE2_MATCHING

    NOT_IMPLEMENTED();
#else
    __asm {
            sub esp, 0x28
            push ebx
            push esi
            push edi
            mov edi, ecx
            mov ecx, dword ptr [gCamera_key_flags]
            mov esi, edx
            mov eax, ecx
            and eax, 8
            je L0040efeb
            test cl, 0x10
            je L0040efeb
            call InitialiseExternalCamera
            mov eax, dword ptr [edi + 8]
            mov edx, dword ptr [edi + 0x4a4]
            add eax, 0x74
            push esi
            lea ecx, [edi + 0x70]
            push eax
            mov eax, dword ptr [edi + 0x7c]
            push ecx
            push edx
            mov edx, dword ptr [edi + 0x10]
            lea ecx, [edi + 0x4c]
            push eax
            push ecx
            add edx, 0x2c
            mov ecx, edi
            call GeneralisedPositionExternalCamera
            mov ecx, dword ptr [gCamera_key_flags]
            mov dword ptr [gAction_replay_manual_camera_target_type], 0
            jmp L0040f026
    L0040efeb:
            test eax, eax
            je L0040f003
            fld dword ptr [gManual_camera_yaw]
            fsub dword ptr [gManual_camera_turn_step]
            fstp dword ptr [gManual_camera_yaw]
            jmp L0040f026
    L0040f003:
            test cl, 0x10
            je L0040f01c
            fld dword ptr [gManual_camera_yaw]
            fsub dword ptr [gManual_camera_reverse_step]
            fstp dword ptr [gManual_camera_yaw]
            jmp L0040f026
    L0040f01c:
            mov dword ptr [gManual_camera_yaw], 0
    L0040f026:
            mov edx, dword ptr [gCamera]
            test cl, 1
            jne L0040f089
            mov eax, ecx
            mov dword ptr [gManual_camera_vertical], 0
            and eax, 2
            jne L0040f056
            test cl, 4
            jne L0040f056
            mov dword ptr [gManual_camera_dolly], 0
            jmp L0040f0ff
    L0040f056:
            test eax, eax
            je L0040f06c
            fld dword ptr [gManual_camera_dolly]
            fsub dword ptr [gManual_camera_reverse_step]
            fstp dword ptr [gManual_camera_dolly]
    L0040f06c:
            test cl, 4
            je L0040f0ff
            fld dword ptr [gManual_camera_dolly]
            fsub dword ptr [gManual_camera_turn_step]
            fstp dword ptr [gManual_camera_dolly]
            jmp L0040f0ff
    L0040f089:
            mov eax, ecx
            mov dword ptr [gManual_camera_dolly], 0
            and eax, 2
            jne L0040f0ab
            test cl, 4
            jne L0040f0ab
            mov dword ptr [gManual_camera_vertical], 0
            jmp L0040f0ff
    L0040f0ab:
            test eax, eax
            je L0040f0e8
            fld dword ptr [gManual_camera_vertical]
            fsub dword ptr [gManual_camera_reverse_step]
            fstp dword ptr [gManual_camera_vertical]
            mov eax, dword ptr [edi + 8]
            fld dword ptr [edx + 0x54]
            fld dword ptr [eax + 0xb4]
            fsub dword ptr [gManual_camera_min_height]
            fxch st(1)
            fcompp
            fnstsw ax
            test ah, 0x41
            jne L0040f0e8
            mov dword ptr [gManual_camera_vertical], 0
    L0040f0e8:
            test cl, 4
            je L0040f0ff
            fld dword ptr [gManual_camera_vertical]
            fsub dword ptr [gManual_camera_turn_step]
            fstp dword ptr [gManual_camera_vertical]
    L0040f0ff:
            fld dword ptr [gManual_camera_vertical]
            mov ecx, dword ptr [edx + 0x50]
            mov dword ptr [esp + 0x14], esi
            mov dword ptr [esp + 0x18], 0
            mov dword ptr [esp + 0x28], ecx
            fild qword ptr [esp + 0x14]
            mov eax, dword ptr [edx + 0x54]
            mov dword ptr [esp + 0xc], 0x3e4ccccd
            mov dword ptr [esp + 0x2c], eax
            mov ecx, dword ptr [edx + 0x58]
            fstp dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x14]
            mov dword ptr [esp + 0x30], ecx
            fadd dword ptr [edx + 0x54]
            fstp dword ptr [edx + 0x54]
            mov eax, dword ptr [gAction_replay_manual_camera_target_type]
            cmp eax, 3
            ja L0040f21e
            jmp dword ptr [eax*4 + 0x40f484]
            mov eax, dword ptr [edi + 8]
            lea esi, [edi + 0x4c]
            fld dword ptr [eax + 0x38]
            fsub dword ptr [eax + 0x2c]
            fstp dword ptr [esp + 0xc]
            jmp L0040f222
            mov esi, offset gAction_replay_manual_camera_target_position
            jmp L0040f222
            mov eax, dword ptr [gAction_replay_manual_camera_target_car]
            mov esi, offset gAction_replay_manual_camera_target_position
            mov edx, dword ptr [eax + 0x10]
            mov eax, dword ptr [eax + 8]
            add edx, 0x2c
            add eax, 0x14
            push edx
            push eax
            push esi
            call BrMatrix34ApplyP
            add esp, 0xc
            jmp L0040f222
            mov eax, dword ptr [gAction_replay_manual_camera_target_pedestrian]
            mov esi, offset gAction_replay_manual_camera_target_position
            test byte ptr [eax + 8], 1
            je L0040f222
            mov ecx, dword ptr [eax]
            mov edx, dword ptr [gAction_replay_manual_camera_target_character_actor]
            add edx, 0x2c
            lea ebx, [esp + 0x1c]
            mov ecx, dword ptr [ecx]
            push edx
            push ebx
            push esi
            fld dword ptr [ecx + 0x34]
            fadd dword ptr [ecx + 0x40]
            fstp dword ptr [esp + 0x28]
            mov ecx, dword ptr [eax]
            fld dword ptr [esp + 0x28]
            mov ecx, dword ptr [ecx]
            fld dword ptr [ecx + 0x38]
            fadd dword ptr [ecx + 0x44]
            fxch st(1)
            fmul qword ptr [gHalf_00589428]
            fxch st(1)
            fstp dword ptr [esp + 0x2c]
            mov edx, dword ptr [eax]
            fld dword ptr [esp + 0x2c]
            mov eax, dword ptr [edx]
            fld dword ptr [eax + 0x3c]
            fadd dword ptr [eax + 0x48]
            fxch st(1)
            fmul qword ptr [gHalf_00589428]
            fxch st(2)
            fstp dword ptr [esp + 0x28]
            fxch st(1)
            fxch st(1)
            fmul qword ptr [gHalf_00589428]
            fxch st(1)
            fstp dword ptr [esp + 0x2c]
            fstp dword ptr [esp + 0x30]
            call BrMatrix34ApplyP
            add esp, 0xc
            jmp L0040f222
    L0040f21e:
            mov esi, dword ptr [esp + 0x14]
    L0040f222:
            mov ecx, dword ptr [gCamera]
            fld dword ptr [ecx + 0x50]
            _emit 0xd8
        _emit 0x26
            fld dword ptr [gManual_camera_dolly]
            fcomp dword ptr [gFLOAT_00589418]
            fstp dword ptr [esp + 0x1c]
            fld dword ptr [ecx + 0x54]
            fsub dword ptr [esi + 4]
            fld dword ptr [esp + 0x1c]
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fstp dword ptr [esp + 0x20]
            fld dword ptr [ecx + 0x58]
            fsub dword ptr [esi + 8]
            fnstsw ax
            test ah, 0x40
            fst dword ptr [esp + 0x24]
            fmul dword ptr [esp + 0x24]
            faddp st(1), st(0)
            fsqrt
            jne L0040f35c
            mov eax, dword ptr [ecx + 0x44]
            mov dword ptr [esp + 0x20], 0
            mov dword ptr [esp + 0x1c], eax
            fld dword ptr [ecx + 0x4c]
            fld dword ptr [esp + 0x1c]
            fmul dword ptr [esp + 0x1c]
            fld st(1)
            fmul st(0), st(2)
            fld dword ptr [gManual_camera_dolly]
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            faddp st(2), st(0)
            fxch st(1)
            fsqrt
            fst dword ptr [esp + 0x10]
            fxch st(1)
            fld st(1)
            fcomp dword ptr [gFLOAT_00589430]
            fstp dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 0x41
            jne L0040f2d3
            fdivr qword ptr [gOne_00589438]
            fld st(0)
            fmul dword ptr [esp + 0x1c]
            fld dword ptr [gFLOAT_00589418]
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp st(3)
            jmp L0040f2e9
    L0040f2d3:
            fstp st(0)
            fstp st(0)
            fld dword ptr [gFLOAT_00589440]
            fld dword ptr [gFLOAT_00589418]
            fld dword ptr [gFLOAT_00589418]
    L0040f2e9:
            fld st(3)
            fsub dword ptr [esp + 0x10]
            fcomp dword ptr [esp + 0xc]
            fnstsw ax
            test ah, 1
            je L0040f304
            fld st(3)
            fsub dword ptr [esp + 0xc]
            fstp dword ptr [esp + 0x10]
    L0040f304:
            fld dword ptr [esp + 0x10]
            fchs
            fld st(1)
            fxch st(4)
            fmul st(0), st(1)
            fxch st(3)
            fmul st(0), st(1)
            fxch st(4)
            fmul st(0), st(1)
            fxch st(3)
            fst dword ptr [esp + 0x1c]
            fxch st(4)
            fstp dword ptr [esp + 0x20]
            fxch st(2)
            fstp dword ptr [esp + 0x24]
            fxch st(2)
            fadd dword ptr [ecx + 0x50]
            fstp dword ptr [ecx + 0x50]
            mov eax, dword ptr [gCamera]
            fxch st(1)
            fstp st(0)
            fstp st(0)
            fld dword ptr [esp + 0x20]
            fadd dword ptr [eax + 0x54]
            fstp dword ptr [eax + 0x54]
            mov eax, dword ptr [gCamera]
            fld dword ptr [esp + 0x24]
            fadd dword ptr [eax + 0x58]
            fstp dword ptr [eax + 0x58]
            mov ecx, dword ptr [gCamera]
    L0040f35c:
            fld dword ptr [gManual_camera_yaw]
            fcomp dword ptr [gFLOAT_00589418]
            fnstsw ax
            test ah, 0x40
            jne L0040f3f4
            fld dword ptr [ecx + 0x50]
            _emit 0xd8
        _emit 0x26
            fstp dword ptr [ecx + 0x50]
            mov eax, dword ptr [gCamera]
            fld dword ptr [eax + 0x54]
            fsub dword ptr [esi + 4]
            fstp dword ptr [eax + 0x54]
            mov eax, dword ptr [gCamera]
            fld dword ptr [eax + 0x58]
            fsub dword ptr [esi + 8]
            fstp dword ptr [eax + 0x58]
            fld dword ptr [gManual_camera_yaw]
            fmul dword ptr [esp + 0x14]
            fdiv st(0), st(1)
            fmul qword ptr [gRadiansToAngle_00589448]
            call _ftol
            mov ecx, dword ptr [gCamera]
            push eax
            add ecx, 0x2c
            push ecx
            fstp st(0)
            call BrMatrix34PostRotateY
            mov eax, dword ptr [gCamera]
            add esp, 8
            _emit 0xd9
        _emit 0x06
            fadd dword ptr [eax + 0x50]
            fstp dword ptr [eax + 0x50]
            mov eax, dword ptr [gCamera]
            fld dword ptr [esi + 4]
            fadd dword ptr [eax + 0x54]
            fstp dword ptr [eax + 0x54]
            mov eax, dword ptr [gCamera]
            fld dword ptr [esi + 8]
            fadd dword ptr [eax + 0x58]
            fstp dword ptr [eax + 0x58]
            mov ecx, dword ptr [gCamera]
            jmp L0040f3f6
    L0040f3f4:
            fstp st(0)
    L0040f3f6:
            lea edx, [ecx + 0x50]
            mov ecx, esi
            call CollideCameraWithOtherCars
            mov edx, dword ptr [edi + 8]
            mov eax, dword ptr [gCamera]
            push edx
            push 1
            push 0
            lea edx, [eax + 0x50]
            lea ecx, [esp + 0x34]
            call CollideCamera2
            mov eax, dword ptr [gCamera_has_collided]
            test eax, eax
            je L0040f466
            fld dword ptr [esp + 0x28]
            mov ecx, dword ptr [gCamera]
            mov dword ptr [gManual_camera_yaw], 0
            mov dword ptr [gManual_camera_dolly], 0
            mov dword ptr [gManual_camera_vertical], 0
            fstp dword ptr [ecx + 0x50]
            fld dword ptr [esp + 0x2c]
            mov edx, dword ptr [gCamera]
            fstp dword ptr [edx + 0x54]
            fld dword ptr [esp + 0x30]
            mov eax, dword ptr [gCamera]
            fstp dword ptr [eax + 0x58]
    L0040f466:
            mov ecx, dword ptr [gCamera]
            push 0x3f800000
            lea edx, [ecx + 0x2c]
            mov ecx, esi
            call PointCameraAtCar
            pop edi
            pop esi
            pop ebx
            add esp, 0x28
            ret
            mov edi, edi
            _emit 0x55
            _emit 0xf1
            _emit 0x40
            _emit 0x00
            _emit 0x6a
            _emit 0xf1
            _emit 0x40
            _emit 0x00
            _emit 0x74
            _emit 0xf1
            _emit 0x40
            _emit 0x00
            _emit 0x9a
            _emit 0xf1
            _emit 0x40
            _emit 0x00
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
    }
#endif
}

void C2_HOOK_FASTCALL PositionPedCam(tPed_character_instance* pPed_character, tU32 pTime) {

    if (pPed_character == NULL) {
        ChangeCameraType();
    } else {
        br_matrix34* mat;

        mat = GetCharacterMatrixPtr(pPed_character);
        GeneralisedPositionExternalCamera(NULL, mat, (br_vector3*)mat->m[3],
            0.f, 0.f, &pPed_character->field_0xc0, &gZero_v__car, pTime);
    }
}

void C2_HOOK_FASTCALL PositionDroneCam(tU32 pTime_difference) {

    if (OKToViewDrones()) {
        br_matrix34* mat;
        br_vector3* dir;

        mat = GetCurrentViewDroneMat();
        dir = GetCurrentViewDroneDirection();
        GeneralisedPositionExternalCamera(NULL, mat, (br_vector3*)mat->m[3], 0.f, 0.f, dir, &gZero_v__car, pTime_difference);
    }
}

// FUNCTION: CARMA2_HW 0x00411980
void C2_NAKED C2_HOOK_FASTCALL SwingCamera(br_matrix34* pM1, br_matrix34* pM2, br_vector3* pVn, br_vector3* pOmega, float pSpeed, float pSpeedo_speed, tU32 pTime_difference, tCar_spec* pCar) {
#ifndef CARPOCALYPSE2_MATCHING
    br_angle yaw;
    br_scalar cos_dtheta;
    br_scalar sign;
    int manual_swing;
    br_scalar v16;
    br_scalar v17;
    br_scalar v18;
    br_scalar abs_v18;
    br_angle v8;
    br_angle v9;
    // GLOBAL: CARMA2_HW 0x0058f63c
    static int elapsed_time = -1;
    // GLOBAL: CARMA2_HW 0x00679338
    static br_vector3 old_vn;

    manual_swing = gOld_yaw__car != gCamera_yaw;
    if (elapsed_time > 500) {
        elapsed_time = -1;
    }
    if (elapsed_time >= 0) {
        elapsed_time += pTime_difference;
    }
    sign = -BrVector3Dot((br_vector3*)pM1->m[2], pVn);

    if ((sign < 0.0f) == gCamera_sign) {
        elapsed_time = -1;
    } else if (BrVector3Dot(pVn, &old_vn) <= 0.0 || elapsed_time >= 0) {
        if (gAction_replay_camera_mode != kActionReplayCameraMode_Standard || gCamera_sign) {
            if (elapsed_time < 0) {
                elapsed_time = 0;
            }
            if (elapsed_time < 500 && sign <= 0.0f) {
                BrVector3Negate(pVn, pVn);
            } else {
                gCamera_sign = !gCamera_sign;
                gUNK_006792f4 = BrDegreeToAngle(200.f * (gUNK_006792f8 ? .06f : .04f));

                if (gCamera_yaw > BR_ANGLE_DEG(180)) {
                    yaw = gCamera_yaw - BR_ANGLE_DEG(180);
                } else {
                    yaw = gCamera_yaw;
                }
                if (gCamera_yaw + BR_ANGLE_DEG(90) > BR_ANGLE_DEG(180)) {
                    gCamera_yaw = BR_ANGLE_DEG(180) - gCamera_yaw;
                } else if (yaw > BR_ANGLE_DEG(45) && yaw < BR_ANGLE_DEG(135)) {
                    gCamera_yaw = BR_ANGLE_DEG(180) - gCamera_yaw;
                }
            }
        }
    } else {
        gCamera_sign = !gCamera_sign;
        if (gCamera_yaw > BR_ANGLE_DEG(180)) {
            yaw = gCamera_yaw - BR_ANGLE_DEG(180);
        } else {
            yaw = gCamera_yaw;
        }
        if (yaw > BR_ANGLE_DEG(45) && yaw < BR_ANGLE_DEG(135)) {
            gCamera_yaw = -gCamera_yaw;
        }
    }
    BrVector3Copy(&old_vn, pVn);
    if (gCamera_sign) {
        yaw = -gCamera_yaw;
    } else {
        yaw = gCamera_yaw;
    }
    if (!gCar_flying) {
        DrVector3RotateY(pVn, yaw);
    }
    v16 = pVn->v[0] * gView_direction.v[0] + pVn->v[2] * gView_direction.v[2];
    v17 = pVn->v[0] * gView_direction.v[2] - pVn->v[2] * gView_direction.v[0];

    if (v16 < 0.5f && gCamera_yaw == 0) {
        gUNK_006792f8 = 1;
    }

    v18 = pOmega->v[0] * pM1->m[0][1] + pOmega->v[1] * pM1->m[1][1] + pOmega->v[2] * pM1->m[2][1];
    abs_v18 = fabsf(v18);
    v8 = BrRadianToAngle((float)pTime_difference * (abs_v18 + CARPOCALYPSE2_PI_F / 36.f) / 1000.f);
    v9 = BrRadianToAngle((float)sqrt(fabsf(v17)));

    if (!(gUNK_006792f4 == 0 && v16 > 0.f && v9 < v8) && !gCar_flying && !manual_swing) {
        br_angle omega;

        if (gUNK_006792f4 == 0) {
            gUNK_006792f4 = BrDegreeToAngle((gUNK_006792f8 ? .06f : .04f) * 50.f);
        }
        omega = pTime_difference * gUNK_006792f4 / 100;
        if (omega < v8) {
            omega = v8;
        }
        cos_dtheta = BR_COS(omega);
        if (cos_dtheta > v16) {
            br_scalar ts;

            if (v16 < -.7f && abs_v18 > 0.8f && v18 * v17 > 0.f) {
                omega = -omega;
            }
            ts = BrAngleToRadian(omega);
            if (v17 > 0.f) {
                pVn->v[0] = sinf(ts) * gView_direction.v[2] + cosf(ts) * gView_direction.v[0];
                pVn->v[2] = cosf(ts) * gView_direction.v[2] - sinf(ts) * gView_direction.v[0];
            } else {
                pVn->v[0] = cosf(ts) * gView_direction.v[0] - sinf(ts) * gView_direction.v[2];
                pVn->v[2] = sinf(ts) * gView_direction.v[0] + cosf(ts) * gView_direction.v[2];
            }
            gUNK_006792f4 += BrDegreeToAngle(pTime_difference * (gUNK_006792f8 ? .06f : .04f));

            if (gUNK_006792f4 > BrDegreeToAngle(gUNK_006792f8 ? 40.f : 10.f)) {
                gUNK_006792f4 = BrDegreeToAngle(gUNK_006792f8 ? 40.f : 10.f);
            }
            return;
        }
    }
    gUNK_006792f8 = 0;
    gCamera_mode = 0;
    gUNK_006792f4 = 0;
#else
    __asm {
            sub esp, 0x10
            push ebx
            push ebp
            push esi
            push edi
            mov di, word ptr [gCamera_yaw]
            xor eax, eax
            cmp word ptr [gOld_yaw__car], di
            mov ebp, ecx
            _emit 0x8b
        _emit 0x0d
        _emit 0x3c
        _emit 0xf6
        _emit 0x58
        _emit 0x00
            setne al
            cmp ecx, 0x1f4
            mov dword ptr [esp + 0x1c], eax
            jle L004119b7
            or ecx, 0xffffffff
            _emit 0x89
        _emit 0x0d
        _emit 0x3c
        _emit 0xf6
        _emit 0x58
        _emit 0x00
    L004119b7:
            test ecx, ecx
            jl L004119c5
            add ecx, dword ptr [esp + 0x34]
            _emit 0x89
        _emit 0x0d
        _emit 0x3c
        _emit 0xf6
        _emit 0x58
        _emit 0x00
    L004119c5:
            mov esi, dword ptr [esp + 0x24]
            fld dword ptr [ebp + 0x20]
            fld dword ptr [esi + 8]
            fld dword ptr [ebp + 0x1c]
            fld dword ptr [ebp + 0x18]
            fxch st(2)
            fmulp st(3), st(0)
            fmul dword ptr [esi + 4]
            fxch st(1)
            _emit 0xd8
        _emit 0x0e
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [esi + 4]
            fld dword ptr [esi + 8]
            fxch st(2)
            faddp st(3), st(0)
            _emit 0xd9
        _emit 0x05
        _emit 0x38
        _emit 0x93
        _emit 0x67
        _emit 0x00
            fxch st(1)
            fmul dword ptr [gMatchData_0067933c]
            fxch st(3)
            fchs
            fxch st(2)
            fmul dword ptr [gMatchData_00679340]
            fxch st(2)
            fst dword ptr [esp + 0x24]
            fxch st(1)
            _emit 0xd8
        _emit 0x0e
            fxch st(1)
            fcomp dword ptr [gFLOAT_00589418]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fnstsw ax
            test ah, 1
            je L00411a2e
            mov eax, 1
            jmp L00411a30
    L00411a2e:
            xor eax, eax
    L00411a30:
            mov ebx, dword ptr [gCamera_sign]
            cmp eax, ebx
            je L00411be3
            fcomp dword ptr [gFLOAT_00589418]
            fnstsw ax
            test ah, 0x41
            jne L00411a9e
            test ecx, ecx
            jge L00411a9e
            xor ecx, ecx
            test ebx, ebx
            sete cl
            mov ebx, ecx
            cmp di, 0x7ff8
            mov dword ptr [gCamera_sign], ebx
            jbe L00411a78
            mov dx, di
            sub dx, 0x7ff8
            mov dword ptr [esp + 0x24], edx
            mov ax, word ptr [esp + 0x24]
            jmp L00411a7b
    L00411a78:
            mov ax, di
    L00411a7b:
            cmp ax, 0x1ffe
            jbe L00411bef
            cmp ax, 0x5ffa
            jae L00411bef
            neg di
            mov word ptr [gCamera_yaw], di
            jmp L00411bef
    L00411a9e:
            mov eax, dword ptr [gAction_replay_camera_mode]
            test eax, eax
            jne L00411aaf
            test ebx, ebx
            je L00411bbe
    L00411aaf:
            test ecx, ecx
            jge L00411abb
            xor ecx, ecx
            _emit 0x89
        _emit 0x0d
        _emit 0x3c
        _emit 0xf6
        _emit 0x58
        _emit 0x00
    L00411abb:
            cmp ecx, 0x1f4
            jge L00411ad8
            fld dword ptr [esp + 0x24]
            fcomp dword ptr [gFLOAT_00589418]
            fnstsw ax
            test ah, 0x41
            jne L00411bbe
    L00411ad8:
            fld dword ptr [esp + 0x24]
            fcomp dword ptr [gFLOAT_00589418]
            _emit 0xc7
        _emit 0x05
        _emit 0x3c
        _emit 0xf6
        _emit 0x58
        _emit 0x00
        _emit 0xf4
        _emit 0x01
        _emit 0x00
        _emit 0x00
            fnstsw ax
            test ah, 0x41
            jne L00411afb
            fld qword ptr [gSwing_forward_speed_threshold]
            jmp L00411b01
    L00411afb:
            fld qword ptr [gSwing_reverse_speed_threshold]
    L00411b01:
            fld dword ptr [esp + 0x30]
            fabs
            fcomp st(1)
            fnstsw ax
            test ah, 0x41
            fstp st(0)
            jne L00411bbe
            mov eax, dword ptr [gCar_flying]
            test eax, eax
            jne L00411bbe
            xor eax, eax
            test ebx, ebx
            sete al
            mov ebx, eax
            mov eax, dword ptr [gUNK_006792f8]
            test eax, eax
            mov dword ptr [gCamera_sign], ebx
            je L00411b43
            fld qword ptr [gSwing_fast_acceleration]
            jmp L00411b49
    L00411b43:
            fld qword ptr [gSwing_slow_acceleration]
    L00411b49:
            fmul qword ptr [gSwing_reverse_acceleration_time]
            fmul qword ptr [gDegreesToAngle_00589400]
            call _ftol
            cmp di, 0x7ff8
            mov word ptr [gUNK_006792f4], ax
            jbe L00411b7a
            mov cx, di
            sub cx, 0x7ff8
            mov dword ptr [esp + 0x24], ecx
            mov ax, word ptr [esp + 0x24]
            jmp L00411b7d
    L00411b7a:
            mov ax, di
    L00411b7d:
            mov dx, di
            add dx, 0x3ffc
            cmp dx, 0x7ff8
            jbe L00411b9f
            mov ax, 0x7ff8
            sub ax, di
            mov di, ax
            mov word ptr [gCamera_yaw], di
            jmp L00411bef
    L00411b9f:
            cmp ax, 0x1ffe
            jbe L00411bef
            cmp ax, 0x5ffa
            jae L00411bef
            mov cx, 0x7ff8
            sub cx, di
            mov di, cx
            mov word ptr [gCamera_yaw], di
            jmp L00411bef
    L00411bbe:
            _emit 0xd9
        _emit 0x06
            fchs
            _emit 0xd9
        _emit 0x1e
            fld dword ptr [esi + 4]
            fchs
            fstp dword ptr [esi + 4]
            fld dword ptr [esi + 8]
            fchs
            fstp dword ptr [esi + 8]
            mov di, word ptr [gCamera_yaw]
            mov ebx, dword ptr [gCamera_sign]
            jmp L00411bef
    L00411be3:
            fstp st(0)
            _emit 0xc7
        _emit 0x05
        _emit 0x3c
        _emit 0xf6
        _emit 0x58
        _emit 0x00
        _emit 0xff
        _emit 0xff
        _emit 0xff
        _emit 0xff
    L00411bef:
            mov edx, dword ptr [esi]
            _emit 0x89
        _emit 0x15
        _emit 0x38
        _emit 0x93
        _emit 0x67
        _emit 0x00
            mov eax, dword ptr [esi + 4]
            mov dword ptr [gMatchData_0067933c], eax
            mov ecx, dword ptr [esi + 8]
            test ebx, ebx
            mov dword ptr [gMatchData_00679340], ecx
            je L00411c14
            mov ax, di
            neg ax
            jmp L00411c1d
    L00411c14:
            mov word ptr [esp + 0x24], di
            mov eax, dword ptr [esp + 0x24]
    L00411c1d:
            mov ecx, dword ptr [gCar_flying]
            test ecx, ecx
            jne L00411c9a
            and eax, 0xffff
            mov dword ptr [esp + 0x24], eax
            fild dword ptr [esp + 0x24]
            fld dword ptr [esi + 8]
            fld dword ptr [esi + 8]
            fxch st(2)
            fmul qword ptr [gBrAngleToRadiansScale]
            fld st(0)
            fld st(1)
            fxch st(1)
            fcos
            fxch st(1)
            fsin
            fxch st(1)
            fst dword ptr [esp + 0x24]
            fxch st(1)
            fst dword ptr [esp + 0x24]
            fxch st(1)
            fst dword ptr [esp + 0x30]
            _emit 0xd8
        _emit 0x0e
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fxch st(2)
            fmul dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x24]
            fxch st(4)
            fmul dword ptr [esp + 0x30]
            fxch st(4)
            _emit 0xd8
        _emit 0x0e
            fxch st(3)
            faddp st(1), st(0)
            fst dword ptr [esp + 0x24]
            fxch st(2)
            fsubp st(3), st(0)
            fxch st(1)
            _emit 0xd9
        _emit 0x1e
            fxch st(1)
            fstp dword ptr [esi + 8]
            mov di, word ptr [gCamera_yaw]
            fstp st(0)
    L00411c9a:
            fld dword ptr [esi + 8]
            _emit 0xd9
        _emit 0x06
            fmul dword ptr [gView_direction]
            fxch st(1)
            fmul dword ptr [gView_direction+0x8]
            fld dword ptr [esi + 8]
            fxch st(2)
            faddp st(1), st(0)
            _emit 0xd9
        _emit 0x06
            fmul dword ptr [gView_direction+0x8]
            fxch st(1)
            fst dword ptr [esp + 0x24]
            fcomp qword ptr [gHalf_00589428]
            fxch st(1)
            fmul dword ptr [gView_direction]
            fnstsw ax
            fsubp st(1), st(0)
            test ah, 1
            fstp dword ptr [esp + 0x30]
            je L00411cec
            test di, di
            jne L00411cec
            mov dword ptr [gUNK_006792f8], 1
    L00411cec:
            mov eax, dword ptr [esp + 0x28]
            mov edx, dword ptr [esp + 0x34]
            fld dword ptr [ebp + 0x10]
            fld dword ptr [eax + 4]
            fld dword ptr [eax + 8]
            fld dword ptr [ebp + 4]
            fxch st(2)
            fmulp st(3), st(0)
            fmul dword ptr [ebp + 0x1c]
            fxch st(1)
            _emit 0xd8
        _emit 0x08
            fxch st(1)
            faddp st(2), st(0)
            mov dword ptr [esp + 0x14], edx
            mov dword ptr [esp + 0x18], 0
            faddp st(1), st(0)
            fild qword ptr [esp + 0x14]
            fxch st(1)
            fst dword ptr [esp + 0x10]
            fabs
            fst dword ptr [esp + 0x28]
            fsub dword ptr [gSwing_negative_min_angular_speed]
            fxch st(1)
            fmulp st(1), st(0)
            fmul dword ptr [gSwing_milliseconds_to_seconds]
            fmul qword ptr [gRadiansToAngle_00589448]
            call _ftol
            mov bx, word ptr [gUNK_006792f4]
            xor ebp, ebp
            cmp bx, bp
            mov edi, eax
            jne L00411d8c
            fld dword ptr [esp + 0x24]
            fcomp dword ptr [gFLOAT_00589418]
            fnstsw ax
            test ah, 0x41
            jne L00411d8c
            fld dword ptr [esp + 0x30]
            fabs
            fst dword ptr [esp + 0x14]
            _emit 0xe8
        _emit 0x48
        _emit 0x46
        _emit 0x16
        _emit 0x00
            fmul qword ptr [gRadiansToAngle_00589448]
            call _ftol
            cmp ax, di
            jb L00411fa0
    L00411d8c:
            cmp dword ptr [gCar_flying], ebp
            jne L00411fa0
            cmp dword ptr [esp + 0x1c], ebp
            jne L00411fa0
            cmp bx, bp
            jne L00411dd4
            cmp dword ptr [gUNK_006792f8], ebp
            je L00411db7
            fld qword ptr [gSwing_fast_acceleration]
            jmp L00411dbd
    L00411db7:
            fld qword ptr [gSwing_slow_acceleration]
    L00411dbd:
            fmul qword ptr [gSwing_initial_acceleration_time]
            fmul qword ptr [gDegreesToAngle_00589400]
            call _ftol
            mov word ptr [gUNK_006792f4], ax
    L00411dd4:
            mov eax, dword ptr [gUNK_006792f4]
            mov ecx, dword ptr [esp + 0x34]
            and eax, 0xffff
            imul ecx, eax
            mov eax, 0x51eb851f
            mul ecx
            shr edx, 5
            cmp dx, di
            jae L00411df6
            mov edx, edi
    L00411df6:
            fld dword ptr [esp + 0x24]
            mov ecx, edx
            and ecx, 0xffff
            mov dword ptr [esp + 0x1c], ecx
            fild dword ptr [esp + 0x1c]
            fmul qword ptr [gBrAngleToRadiansScale]
            fxch st(1)
            fxch st(1)
            fcos
            fst dword ptr [esp + 0x1c]
            fxch st(1)
            fcompp
            fnstsw ax
            test ah, 1
            je L00411fa0
            fld dword ptr [esp + 0x24]
            fcomp qword ptr [gSwing_turn_dot_threshold]
            fnstsw ax
            test ah, 1
            je L00411e62
            fld dword ptr [esp + 0x28]
            fcomp qword ptr [gSwing_turn_speed_threshold]
            fnstsw ax
            test ah, 0x41
            jne L00411e62
            fld dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x30]
            fcomp dword ptr [gFLOAT_00589418]
            fnstsw ax
            test ah, 0x41
            jne L00411e62
            neg edx
    L00411e62:
            fld dword ptr [esp + 0x30]
            fcomp dword ptr [gFLOAT_00589418]
            fnstsw ax
            test ah, 0x41
            jne L00411ec8
            and edx, 0xffff
            mov dword ptr [esp + 0x24], edx
            fild dword ptr [esp + 0x24]
            fld dword ptr [gView_direction+0x8]
            fld dword ptr [gView_direction]
            fxch st(2)
            fmul qword ptr [gBrAngleToRadiansScale]
            fld st(0)
            fcos
            fxch st(1)
            fsin
            fxch st(3)
            fmul st(0), st(1)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            _emit 0xd9
        _emit 0x1e
            fld dword ptr [gView_direction]
            fld dword ptr [gView_direction+0x8]
            fmul st(0), st(2)
            fxch st(1)
            fmul st(0), st(3)
            fsubp st(1), st(0)
            fstp dword ptr [esi + 8]
            fxch st(1)
            jmp L00411f17
    L00411ec8:
            and edx, 0xffff
            mov dword ptr [esp + 0x24], edx
            fild dword ptr [esp + 0x24]
            fld dword ptr [gView_direction]
            fld dword ptr [gView_direction+0x8]
            fxch st(2)
            fmul qword ptr [gBrAngleToRadiansScale]
            fld st(0)
            fcos
            fxch st(1)
            fsin
            fxch st(2)
            fmul st(0), st(1)
            fxch st(3)
            fmul st(0), st(2)
            fsubp st(3), st(0)
            fxch st(2)
            _emit 0xd9
        _emit 0x1e
            fld dword ptr [gView_direction+0x8]
            fld dword ptr [gView_direction]
            fmul st(0), st(2)
            fxch st(1)
            fmul st(0), st(3)
            faddp st(1), st(0)
            fstp dword ptr [esi + 8]
    L00411f17:
            mov esi, dword ptr [gUNK_006792f8]
            fstp st(0)
            cmp esi, ebp
            fstp st(0)
            je L00411f2d
            fld qword ptr [gSwing_fast_acceleration]
            jmp L00411f33
    L00411f2d:
            fld qword ptr [gSwing_slow_acceleration]
    L00411f33:
            fild dword ptr [esp + 0x34]
            fmul st(0), st(1)
            fmul qword ptr [gDegreesToAngle_00589400]
            call _ftol
            add word ptr [gUNK_006792f4], ax
            cmp esi, ebp
            fstp st(0)
            je L00411f59
            fld qword ptr [gSwing_fast_max_degrees]
            jmp L00411f5f
    L00411f59:
            fld qword ptr [gSwing_slow_max_degrees]
    L00411f5f:
            fmul qword ptr [gDegreesToAngle_00589400]
            call _ftol
            cmp word ptr [gUNK_006792f4], ax
            jbe L00411fb3
            cmp esi, ebp
            je L00411f7f
            fld qword ptr [gSwing_fast_max_degrees]
            jmp L00411f85
    L00411f7f:
            fld qword ptr [gSwing_slow_max_degrees]
    L00411f85:
            fmul qword ptr [gDegreesToAngle_00589400]
            call _ftol
            mov word ptr [gUNK_006792f4], ax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x10
            ret 0x18
    L00411fa0:
            mov word ptr [gUNK_006792f4], bp
            mov dword ptr [gCamera_mode], ebp
            mov dword ptr [gUNK_006792f8], ebp
    L00411fb3:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x10
            ret 0x18
            nop
            nop
            nop
    }
#endif
}

// FUNCTION: CARMA2_HW 0x00413570
int C2_HOOK_FASTCALL CollideCameraWithOtherCars(br_vector3* pPos, br_vector3* pCamera_pos) {
    return 0;
}

// FUNCTION: CARMA2_HW 0x00411fc0
void C2_NAKED C2_HOOK_FASTCALL PointCameraAtCar(br_vector3* pPos, br_matrix34* pMat, float pFov_factor) {
#ifndef CARPOCALYPSE2_MATCHING
    br_vector3 vn;
    br_vector3 tv;
    br_vector3 tv2;
    br_scalar dist;
    br_scalar frac;
    br_angle theta;
    br_vector3* pos;
    br_camera* camera_ptr;
    int swoop;

    camera_ptr = gCamera->type_data;
    theta = (br_angle)(pFov_factor * camera_ptr->field_of_view / 5.f);
    swoop = gCountdown && gCamera_height > pPos->v[1] + 0.01f;
    if (swoop) {
        BrVector3Sub(&tv, &gAverage_grid_position, pPos);
        frac = (gCamera_height - pPos->v[1]) / 10.0f;
        BrVector3Scale(&tv, &tv, frac);
        BrVector3Add(&tv, pPos, &tv);
        pos = &tv;
        theta = (br_angle)((1.0f - frac) * (float)theta);
    } else {
        pos = pPos;
    }
    BrVector3Sub(&vn, pPos, (br_vector3*)pMat->m[3]);
    vn.v[1] = 0.f;
    BrVector3Normalise(&vn, &vn);
    pMat->m[0][0] = -vn.v[2];
    pMat->m[0][1] = 0.0f;
    pMat->m[0][2] = vn.v[0];
    pMat->m[1][0] = 0.0f;
    pMat->m[1][1] = 1.0f;
    pMat->m[1][2] = 0.0f;
    pMat->m[2][0] = -vn.v[0];
    pMat->m[2][1] = 0.0f;
    pMat->m[2][2] = -vn.v[2];
    BrVector3Sub(&tv2, pos, (br_vector3*)pMat->m[3]);
    dist = BrVector3Dot(&tv2, &vn);
    BrMatrix34PreRotateX(pMat, theta - BrRadianToAngle(atan2f(pMat->m[3][1] - pos->v[1], dist)));
#else
    __asm {
            sub esp, 0xc
            mov eax, dword ptr [gCamera]
            push ebx
            push ebp
            push esi
            fld dword ptr [esp + 0x1c]
            push edi
            mov edi, ecx
            mov ecx, dword ptr [eax + 0x5c]
            mov esi, edx
            fmul dword ptr [gMatchFloat_00589420]
            xor edx, edx
            mov dx, word ptr [ecx + 6]
            mov dword ptr [esp + 0x20], edx
            fimul dword ptr [esp + 0x20]
            call _ftol
            mov ebp, eax
            mov eax, dword ptr [gCountdown]
            xor ecx, ecx
            cmp eax, ecx
            je L0041201a
            fld dword ptr [edi + 4]
            fsub dword ptr [gMatchFloat_00589570]
            fcomp dword ptr [gCamera_height]
            fnstsw ax
            test ah, 1
            je L0041201a
            mov eax, 1
            jmp L0041201c
    L0041201a:
            xor eax, eax
    L0041201c:
            cmp eax, ecx
            je L004120bc
            fld dword ptr [gCamera_height]
            fsub dword ptr [edi + 4]
            fld dword ptr [gAverage_grid_position]
            fld dword ptr [gAverage_grid_position+0x4]
            fld dword ptr [gAverage_grid_position+0x8]
            fxch st(2)
            _emit 0xd8
        _emit 0x27
            fxch st(1)
            fsub dword ptr [edi + 4]
            fxch st(2)
            fsub dword ptr [edi + 8]
            fxch st(3)
            fmul dword ptr [gMatchFloat_00589574]
            fxch st(1)
            fmul st(0), st(1)
            fxch st(2)
            fmul st(0), st(1)
            fld dword ptr [gFLOAT_00589440]
            fxch st(4)
            fmul st(0), st(2)
            fxch st(4)
            fsub st(0), st(2)
            and ebp, 0xffff
            lea ebx, [esp + 0x10]
            mov dword ptr [esp + 0x20], ebp
            fild dword ptr [esp + 0x20]
            fxch st(4)
            fst dword ptr [esp + 0x10]
            _emit 0xd8
        _emit 0x07
            fxch st(2)
            fst dword ptr [esp + 0x14]
            fadd dword ptr [edi + 4]
            fxch st(5)
            fst dword ptr [esp + 0x18]
            fadd dword ptr [edi + 8]
            fxch st(4)
            fmulp st(1), st(0)
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            fxch st(3)
            fstp dword ptr [esp + 0x14]
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            fxch st(1)
            call _ftol
            fstp st(0)
            mov ebp, eax
            xor ecx, ecx
            jmp L004120be
    L004120bc:
            mov ebx, edi
    L004120be:
            fld dword ptr [edi + 8]
            _emit 0xd9
        _emit 0x07
            fsub dword ptr [esi + 0x24]
            fxch st(1)
            fsub dword ptr [esi + 0x2c]
            fld st(1)
            fld st(1)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(2)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gFLOAT_00589430]
            fnstsw ax
            test ah, 0x41
            jne L00412102
            fdivr qword ptr [gOne_00589438]
            fld st(0)
            fmulp st(3), st(0)
            fld dword ptr [gFLOAT_00589418]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(1)
            fstp st(2)
            jmp L0041211a
    L00412102:
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fld dword ptr [gFLOAT_00589440]
            fld dword ptr [gFLOAT_00589418]
            fld dword ptr [gFLOAT_00589418]
    L0041211a:
            fld st(0)
            fld st(3)
            fxch st(1)
            fchs
            fld st(4)
            fld st(1)
            fxch st(3)
            fchs
            fxch st(3)
            _emit 0xd9
        _emit 0x1e
            mov dword ptr [esi + 4], ecx
            mov dword ptr [esi + 0xc], ecx
            fstp dword ptr [esi + 8]
            fxch st(1)
            fstp dword ptr [esi + 0x18]
            mov dword ptr [esi + 0x10], 0x3f800000
            mov dword ptr [esi + 0x14], ecx
            fstp dword ptr [esi + 0x20]
            mov dword ptr [esi + 0x1c], ecx
            fld dword ptr [ebx + 4]
            _emit 0xd9
        _emit 0x03
            fsub dword ptr [esi + 0x24]
            fxch st(1)
            fsub dword ptr [esi + 0x28]
            fld dword ptr [ebx + 8]
            fsub dword ptr [esi + 0x2c]
            fxch st(1)
            fmul st(0), st(4)
            fxch st(2)
            fmul st(0), st(5)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [esi + 0x28]
            fsub dword ptr [ebx + 4]
            fxch st(1)
            faddp st(2), st(0)
            fxch st(1)
            fstp st(4)
            fxch st(1)
            fxch st(3)
            fpatan
            fmul qword ptr [gRadiansToAngle_00589448]
            call _ftol
            fxch st(1)
            fstp st(0)
            sub ebp, eax
            push ebp
            push esi
            fstp st(0)
            call BrMatrix34PreRotateX
            add esp, 8
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
            ret 4
            nop
            nop
            nop
            nop
            nop
            nop
    }
#endif
}

// FUNCTION: CARMA2_HW 0x00414ca0
int C2_HOOK_FASTCALL IsCarInTheSea(void) {
    return gInTheSea;
}

// FUNCTION: CARMA2_HW 0x0043aa80
void C2_NAKED C2_HOOK_FASTCALL FUN_0043aa80(tCar_spec* pCar, void* pArg2) {
#ifndef CARPOCALYPSE2_MATCHING
    int i;
    br_actor** wheel_actor;
    br_vector3 vector;
    br_vector3 new_position;

    wheel_actor = pCar->wheel_actors;
    i = 0;
    do {
        br_actor* actor;
        tGroovidelic_spec* groove;

        actor = wheel_actor[6];
        if (actor == NULL) {
            actor = wheel_actor[0];
        }
        if (actor != NULL) {
            groove = ActorsGroove(actor);
            if (groove != NULL && groove->path_type == eGroove_path_straight) {
                br_vector3* centre;
                br_vector3* crush_position;

                centre = &groove->path_data.straight_info.centre;
                crush_position = (br_vector3*)((tU8*)pCar->car_crush_spec->field_0x1ec + i);
                BrVector3Negate(&vector, centre);
                BrVector3Copy(centre, crush_position);
                FUN_00434f60(centre, pArg2);
                centre->v[1] = crush_position->v[1];
                BrVector3Add(&vector, centre, &vector);
                PipeSingleVector3(centre, &vector);
            }
        }
        i += 0xc;
        wheel_actor++;
    } while (i < 0x48);

    for (i = 0; i < CARPOCALYPSE2_ASIZE(pCar->wpos); i++) {
        new_position.v[0] = pCar->car_crush_spec->field_0x234[i].v[0] * gDOUBLE_00589a38;
        new_position.v[1] = pCar->car_crush_spec->field_0x234[i].v[1] * gDOUBLE_00589a38;
        new_position.v[2] = pCar->car_crush_spec->field_0x234[i].v[2] * gDOUBLE_00589a38;
        FUN_00434f60(&new_position, pArg2);
        pCar->wpos[i].v[0] = new_position.v[0] * gDOUBLE_00589af8;
        pCar->wpos[i].v[1] = new_position.v[1] * gDOUBLE_00589af8;
        pCar->wpos[i].v[2] = new_position.v[2] * gDOUBLE_00589af8;
    }

    SetCarSuspGiveAndHeight(pCar, 1.f, 1.f, 1.f, 0.f, 0.f);
    {
        tU8* model_data;
        float angle;

        model_data = *(tU8**)((tU8*)pArg2 + 0x34);
        if (*(float*)(model_data + 0x20) == pCar->car_crush_spec->bend_z_min) {
            angle = *(tU16*)(model_data + 0x3e) * gDOUBLE_00589b00;
            if (angle >= gFLOAT_00589b08) {
                angle -= gFLOAT_00589b0c;
            }
            pCar->field_0x1260 = angle * gFLOAT_00589b10;
        }
    }
#else
    __asm {
            sub esp, 0x24
            push ebx
            push ebp
            push esi
            push edi
            mov edi, ecx
            mov dword ptr [esp + 0x10], edx
            xor ebx, ebx
            lea ebp, [edi + 0x12ec]
    L0043aa95:
            mov ecx, dword ptr [ebp + 0x18]
            test ecx, ecx
            jne L0043aaa7
            mov ecx, dword ptr [ebp]
            test ecx, ecx
            je L0043ab52
    L0043aaa7:
            call ActorsGroove
            test eax, eax
            je L0043ab52
            mov ecx, dword ptr [eax + 0x18]
            test ecx, ecx
            jne L0043ab52
            fld dword ptr [eax + 0x38]
            lea esi, [eax + 0x38]
            mov eax, dword ptr [edi + 0x18d4]
            fchs
            fstp dword ptr [esp + 0x1c]
            fld dword ptr [esi + 4]
            fchs
            fstp dword ptr [esp + 0x20]
            fld dword ptr [esi + 8]
            fchs
            fstp dword ptr [esp + 0x24]
            mov ecx, dword ptr [ebx + eax + 0x1ec]
            mov dword ptr [esi], ecx
            mov edx, dword ptr [edi + 0x18d4]
            mov eax, dword ptr [ebx + edx + 0x1f0]
            mov dword ptr [esi + 4], eax
            mov ecx, dword ptr [edi + 0x18d4]
            mov edx, dword ptr [ebx + ecx + 0x1f4]
            mov ecx, esi
            mov dword ptr [esi + 8], edx
            mov edx, dword ptr [esp + 0x10]
            call FUN_00434f60
            mov eax, dword ptr [edi + 0x18d4]
            lea edx, [esp + 0x1c]
            fld dword ptr [esi]
            mov ecx, dword ptr [ebx + eax + 0x1f0]
            mov dword ptr [esi + 4], ecx
            mov ecx, esi
            fadd dword ptr [esp + 0x1c]
            fstp dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x20]
            fadd dword ptr [esi + 4]
            fstp dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x24]
            fadd dword ptr [esi + 8]
            fstp dword ptr [esp + 0x24]
            call PipeSingleVector3
    L0043ab52:
            add ebx, 0xc
            add ebp, 4
            cmp ebx, 0x48
            jl L0043aa95
            mov ebx, 0xfffff00c
            mov ecx, 0xffffedd8
            sub ebx, edi
            sub ecx, edi
            lea esi, [edi + 0x1228]
            mov dword ptr [esp + 0x18], ecx
            mov dword ptr [esp + 0x14], 4
            jmp L0043ab87
    L0043ab83:
            mov ecx, dword ptr [esp + 0x18]
    L0043ab87:
            mov eax, dword ptr [edi + 0x18d4]
            lea ebp, [ebx + esi]
            add ecx, esi
            mov edx, dword ptr [esp + 0x10]
            fld dword ptr [ebp + eax]
            fmul qword ptr [gDOUBLE_00589a38]
            fstp dword ptr [esp + 0x28]
            fld dword ptr [eax + ecx + 0x238]
            add eax, ecx
            lea ecx, [esp + 0x28]
            fmul qword ptr [gDOUBLE_00589a38]
            fstp dword ptr [esp + 0x2c]
            fld dword ptr [eax + 0x23c]
            fmul qword ptr [gDOUBLE_00589a38]
            fstp dword ptr [esp + 0x30]
            call FUN_00434f60
            fld dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x28]
            fmul qword ptr [gDOUBLE_00589af8]
            fld dword ptr [esp + 0x30]
            fxch st(2)
            fmul qword ptr [gDOUBLE_00589af8]
            fxch st(2)
            fmul qword ptr [gDOUBLE_00589af8]
            fxch st(1)
            fstp dword ptr [esi - 4]
            mov eax, dword ptr [esp + 0x14]
            add esi, 0xc
            fxch st(1)
            fstp dword ptr [esi - 0xc]
            fstp dword ptr [esi - 8]
            dec eax
            mov dword ptr [esp + 0x14], eax
            jne L0043ab83
            push 0
            push 0
            push 0x3f800000
            push 0x3f800000
            push 0x3f800000
            mov ecx, edi
            call SetCarSuspGiveAndHeight
            mov eax, dword ptr [edi + 0x18d4]
            mov edx, dword ptr [esp + 0x10]
            mov ecx, dword ptr [edx + 0x34]
            fld dword ptr [ecx + 0x20]
            fcomp dword ptr [eax + 0x14c]
            fnstsw ax
            test ah, 0x40
            je L0043ac7b
            xor edx, edx
            mov dx, word ptr [ecx + 0x3e]
            mov dword ptr [esp + 0x18], edx
            fild dword ptr [esp + 0x18]
            fmul qword ptr [gDOUBLE_00589b00]
            fcom dword ptr [gFLOAT_00589b08]
            fnstsw ax
            test ah, 1
            jne L0043ac6f
            fsub dword ptr [gFLOAT_00589b0c]
    L0043ac6f:
            fmul dword ptr [gFLOAT_00589b10]
            fstp dword ptr [edi + 0x1260]
    L0043ac7b:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x24
            ret
            nop
            nop
            nop
            nop
            nop
            nop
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

// FUNCTION: CARMA2_HW 0x0043b840
float C2_HOOK_FASTCALL RepairCar(tU16 pCar_ID, tU32 pFrame_period, br_scalar* pTotal_deflection) {
    return ComputeCarImpact(
        VEHICLE_TYPE_FROM_ID(pCar_ID) == eVehicle_self
            ? &gProgram_state.current_car
            : GetCarSpec(VEHICLE_TYPE_FROM_ID(pCar_ID), VEHICLE_INDEX_FROM_ID(pCar_ID)),
        pFrame_period,
        pTotal_deflection);
}

// FUNCTION: CARMA2_HW 0x0041e580
void C2_HOOK_FASTCALL CancelPendingCunningStunt(void) {
    gQuite_wild_start = 0;
    gQuite_wild_end = 0;
    gOn_me_wheels_start = 0;
    gWoz_upside_down_at_all = 0;
    gWild_start = 0;
}

// FUNCTION: CARMA2_HW 0x004157e0
void C2_NAKED C2_HOOK_FASTCALL CalcGraphicalWheelStuff(tCar_spec* pCar) {
#ifndef CARPOCALYPSE2_MATCHING

    pCar->steering_angle = (br_scalar)BrRadianToDegree(atan((pCar->wpos[0].v[2] - pCar->wpos[2].v[2]) * (pCar->field_0x1260 + pCar->curvature)));
    pCar->lr_sus_position = (br_scalar)((pCar->wpos[0].v[1] - pCar->oldd[0]) / WORLD_SCALE_D);
    pCar->rr_sus_position = (br_scalar)((pCar->wpos[1].v[1] - pCar->oldd[1]) / WORLD_SCALE_D);
    pCar->lf_sus_position = (br_scalar)((pCar->wpos[2].v[1] - pCar->oldd[2]) / WORLD_SCALE_D);
    pCar->rf_sus_position = (br_scalar)((pCar->wpos[3].v[1] - pCar->oldd[3]) / WORLD_SCALE_D);
    PipeSingleGraphicalWheelStuff(pCar);
#else
    __asm {
            fld dword ptr [ecx + 0x122c]
            fld dword ptr [ecx + 0x1260]
            fadd dword ptr [ecx + 0x1254]
            fxch st(1)
            fsub dword ptr [ecx + 0x1244]
            fld1
            fxch st(1)
            fmulp st(2), st(0)
            fld dword ptr [ecx + 0x1228]
            fld dword ptr [ecx + 0x1234]
            fxch st(3)
            fxch st(1)
            fxch st(2)
            fpatan
            fld dword ptr [ecx + 0x1240]
            fld dword ptr [ecx + 0x124c]
            fxch st(3)
            fsub dword ptr [ecx + 0x1264]
            fxch st(4)
            fsub dword ptr [ecx + 0x1268]
            fxch st(1)
            fsub dword ptr [ecx + 0x126c]
            fxch st(3)
            fsub dword ptr [ecx + 0x1270]
            fxch st(2)
            fmul qword ptr [gMatchDouble_00589680]
            fxch st(4)
            fmul qword ptr [gDouble_00589688]
            fxch st(1)
            fmul qword ptr [gDouble_00589688]
            fxch st(3)
            fmul qword ptr [gDouble_00589688]
            fxch st(2)
            fmul qword ptr [gDouble_00589688]
            fxch st(4)
            fstp dword ptr [ecx + 0x4a0]
            fstp dword ptr [ecx + 0x4b0]
            fxch st(1)
            fstp dword ptr [ecx + 0x4b4]
            fstp dword ptr [ecx + 0x4a8]
            fstp dword ptr [ecx + 0x4ac]
            jmp PipeSingleGraphicalWheelStuff
            nop
    }
#endif
}

#ifdef C2_ASM_FinishCars
#include <stddef.h>
_Static_assert(offsetof(tCar_spec, collision_info) == 8 && offsetof(tCar_spec, driver) == 12 && offsetof(tCar_spec, car_master_actor) == 16 && offsetof(tCar_spec, pos) == 76 && offsetof(tCar_spec, direction) == 112 && offsetof(tCar_spec, speed) == 124 && offsetof(tCar_spec, speedo_speed) == 0x4a4 && offsetof(tCar_spec, susp_height) == 0x1218 && offsetof(tCar_spec, oldd) == 0x1264 && offsetof(tCar_spec, material_index) == 0x1274 && offsetof(tPhysics_object, actor) == 0 && offsetof(tPhysics_object, cmpos) == 20 && offsetof(tPhysics_object, v) == 104 && offsetof(tPhysics_object, transform_matrix) == 0x8c && offsetof(tPhysics_object, disable_move_rotate) == 0xec && offsetof(br_actor, t.t.mat) == 0x2c && offsetof(tRace_info, material_modifiers[0].smoke_type) == 0xf28 && sizeof(gCurrent_race.material_modifiers[0]) == 40, "FinishCars offsets");
#endif
#ifndef C2_ASM_FinishCars /* sh4/car.S */
// FUNCTION: CARMA2_HW 0x00416500
void C2_NAKED C2_HOOK_FASTCALL FinishCars(tU32 pLast_frame_time, tU32 pTime) {
#ifndef CARPOCALYPSE2_MATCHING
    int i;

    if (gCar_flying) {
        BrMatrix34Copy(&gCar_to_view->collision_info->actor->t.t.mat,
            &gCar_to_view->collision_info->transform_matrix);
    }
    for (i = 0; i < gNum_cars_and_non_cars; i++) {
        tCar_spec* car;
        float original_speed;
        br_vector3 minus_k;

        car = gActive_car_list[i];
        BrMatrix34ApplyP(&car->pos, &car->collision_info->cmpos, &car->car_master_actor->t.t.mat);
        original_speed = car->speed;
        car->speed = BR_LENGTH2(car->collision_info->v.v[0], car->collision_info->v.v[2]) / 1000.f;
        BrVector3Negate(&minus_k, (br_vector3*)&car->car_master_actor->t.t.mat.m[2]);
        if (original_speed < 0.0001f && car->speed > 0.0001f) {
            car->speed = .0001f;
        }
        if (car->speed > .0001f) {
            BrVector3Normalise(&car->direction, &car->collision_info->v);
        } else {
            float ts;
            if (BrVector3Dot(&car->direction, &minus_k) < 0.f ) {
                ts = 1.f;
            } else {
                ts = -1.f;
            }
            BrVector3SetFloat(&minus_k, 0.f, 0.f, ts);
            BrMatrix34ApplyV(&car->direction, &minus_k, &car->car_master_actor->t.t.mat);
        }
        if (car != NULL && car->driver > 5) {
            int wheel;

            car->speedo_speed = BrVector3Dot(&minus_k, &car->collision_info->v) / 1000.f;
            CalcGraphicalWheelStuff(car);

            for (wheel = 0; wheel < 4; wheel++) {
                if (car->oldd[wheel] < car->susp_height[wheel / 2] && gCurrent_race.material_modifiers[car->material_index[wheel]].smoke_type >= 2 && !car->collision_info->disable_move_rotate) {
                    GenerateContinuousSmoke(car, wheel, pTime);
                }
            }
        }
    }
    if (pLast_frame_time < gPHIL_last_physics_tick && gCar_to_view->speed > .0001f) {
        br_vector3 tv;
        br_scalar dt;

        dt = (gPHIL_last_physics_tick - pLast_frame_time) / 40.f;
        BrVector3Sub(&tv, &gCar_to_view_original_v, &gCar_to_view->collision_info->v);
        BrVector3Scale(&tv, &tv, dt);
        BrVector3Accumulate(&tv, &gCar_to_view->collision_info->v);
        BrVector3Normalise(&gCar_to_view->direction, &tv);
    }
#else
    __asm {
            sub esp, 0x2c
            mov eax, dword ptr [gCar_flying]
            push ebx
            push ebp
            push esi
            xor ebx, ebx
            mov esi, ecx
            cmp eax, ebx
            push edi
            mov dword ptr [esp + 0x20], edx
            mov dword ptr [esp + 0x24], esi
            je L00416539
            mov eax, dword ptr [gCar_to_view]
            mov eax, dword ptr [eax + 8]
            mov edx, dword ptr [eax]
            lea ecx, [eax + 0x8c]
            add edx, 0x2c
            push ecx
            push edx
            call BrMatrix34Copy
            add esp, 8
    L00416539:
            mov eax, dword ptr [gNum_cars_and_non_cars]
            mov dword ptr [esp + 0x18], ebx
            cmp eax, ebx
            jle L004167a1
            mov dword ptr [esp + 0x14], 0x74c7c0
    L00416552:
            mov eax, dword ptr [esp + 0x14]
            mov esi, dword ptr [eax]
            mov ecx, dword ptr [esi + 0x10]
            mov edx, dword ptr [esi + 8]
            add ecx, 0x2c
            add edx, 0x14
            push ecx
            lea eax, [esi + 0x4c]
            push edx
            push eax
            call BrMatrix34ApplyP
            mov eax, dword ptr [esi + 8]
            mov edx, dword ptr [esi + 0x7c]
            mov dword ptr [esp + 0x28], edx
            mov ecx, dword ptr [esi + 0x10]
            fld dword ptr [eax + 0x70]
            fld dword ptr [eax + 0x68]
            fst dword ptr [esp + 0x1c]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fmul st(0), st(2)
            add esp, 0xc
            faddp st(1), st(0)
            fld dword ptr [esp + 0x1c]
            fxch st(1)
            fsqrt
            fst dword ptr [esp + 0x10]
            fmul dword ptr [gMatchFloat_005895fc]
            fxch st(1)
            fcomp dword ptr [gFloat_005896ac]
            fstp dword ptr [esi + 0x7c]
            fnstsw ax
            fstp st(0)
            fld dword ptr [ecx + 0x44]
            fchs
            fstp dword ptr [esp + 0x30]
            mov ecx, dword ptr [esi + 0x10]
            test ah, 1
            fld dword ptr [ecx + 0x48]
            fchs
            fstp dword ptr [esp + 0x34]
            mov edx, dword ptr [esi + 0x10]
            fld dword ptr [edx + 0x4c]
            fchs
            fstp dword ptr [esp + 0x38]
            je L004165f5
            fld dword ptr [esi + 0x7c]
            fcomp dword ptr [gFloat_005896ac]
            fnstsw ax
            test ah, 0x41
            jne L004165f5
            mov dword ptr [esi + 0x7c], 0x38d1b717
    L004165f5:
            fld dword ptr [esi + 0x7c]
            fcomp dword ptr [gFloat_005896ac]
            fnstsw ax
            test ah, 0x41
            jne L0041667b
            mov ecx, dword ptr [esi + 8]
            fld dword ptr [ecx + 0x68]
            fld dword ptr [ecx + 0x6c]
            fld dword ptr [ecx + 0x70]
            fxch st(2)
            fst dword ptr [esp + 0x10]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            fsqrt
            fstp st(1)
            fcom dword ptr [gFloat_005895e8]
            fnstsw ax
            test ah, 0x41
            jne L0041666a
            fdivr qword ptr [gZero]
            fld dword ptr [ecx + 0x68]
            fmul st(0), st(1)
            fstp dword ptr [esi + 0x70]
            fld dword ptr [ecx + 0x6c]
            fmul st(0), st(1)
            fstp dword ptr [esi + 0x74]
            fld dword ptr [ecx + 0x70]
            fmul st(0), st(1)
            fstp dword ptr [esi + 0x78]
            fstp st(0)
            jmp L004166e1
    L0041666a:
            fstp st(0)
            mov dword ptr [esi + 0x70], 0x3f800000
            mov dword ptr [esi + 0x74], ebx
            mov dword ptr [esi + 0x78], ebx
            jmp L004166e1
    L0041667b:
            fld dword ptr [esi + 0x74]
            fld dword ptr [esi + 0x78]
            fld dword ptr [esi + 0x70]
            fmul dword ptr [esp + 0x30]
            fxch st(2)
            fmul dword ptr [esp + 0x34]
            fxch st(1)
            fmul dword ptr [esp + 0x38]
            fxch st(1)
            faddp st(2), st(0)
            lea edi, [esi + 0x70]
            faddp st(1), st(0)
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 1
            jne L004166b8
            push 0xbf800000
            push ebx
            lea eax, [esp + 0x38]
            push ebx
            push eax
            jmp L004166c4
    L004166b8:
            push 0x3f800000
            push ebx
            lea ecx, [esp + 0x38]
            push ebx
            push ecx
    L004166c4:
            call BrVector3SetFloat
            mov edx, dword ptr [esi + 0x10]
            add esp, 0x10
            add edx, 0x2c
            lea eax, [esp + 0x30]
            push edx
            push eax
            push edi
            call BrMatrix34ApplyV
            add esp, 0xc
    L004166e1:
            cmp esi, ebx
            je L0041677b
            cmp dword ptr [esi + 0xc], 5
            jle L0041677b
            mov eax, dword ptr [esi + 8]
            mov ecx, esi
            fld dword ptr [eax + 0x6c]
            fld dword ptr [eax + 0x68]
            fld dword ptr [eax + 0x70]
            fxch st(2)
            fmul dword ptr [esp + 0x34]
            fxch st(1)
            fmul dword ptr [esp + 0x30]
            fxch st(2)
            fmul dword ptr [esp + 0x38]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fmul dword ptr [gMatchFloat_005895fc]
            fstp dword ptr [esi + 0x4a4]
            call CalcGraphicalWheelStuff
            lea ebp, [esi + 0x1274]
            xor edi, edi
    L00416734:
            fld dword ptr [ebp - 0x10]
            mov ecx, edi
            sar ecx, 1
            fcomp dword ptr [esi + ecx*4 + 0x1218]
            fnstsw ax
            test ah, 1
            je L00416772
            mov eax, dword ptr [ebp]
            lea edx, [eax + eax*4]
            cmp dword ptr [edx*8 + gCurrent_race+0xf28], 2
            jl L00416772
            mov eax, dword ptr [esi + 8]
            cmp byte ptr [eax + 0xec], bl
            jne L00416772
            mov ecx, dword ptr [esp + 0x20]
            mov edx, edi
            push ecx
            mov ecx, esi
            call GenerateContinuousSmoke
    L00416772:
            inc edi
            add ebp, 4
            cmp edi, 4
            jl L00416734
    L0041677b:
            mov eax, dword ptr [esp + 0x18]
            mov edx, dword ptr [esp + 0x14]
            mov ecx, dword ptr [gNum_cars_and_non_cars]
            inc eax
            add edx, 4
            cmp eax, ecx
            mov dword ptr [esp + 0x18], eax
            mov dword ptr [esp + 0x14], edx
            jl L00416552
            mov esi, dword ptr [esp + 0x24]
    L004167a1:
            mov ecx, dword ptr [gPHIL_last_physics_tick]
            cmp ecx, esi
            jbe L004168b8
            mov edx, dword ptr [gCar_to_view]
            fld dword ptr [edx + 0x7c]
            fcomp dword ptr [gFloat_005896ac]
            fnstsw ax
            test ah, 0x41
            jne L004168b8
            mov eax, dword ptr [edx + 8]
            sub ecx, esi
            mov dword ptr [esp + 0x28], ebx
            mov dword ptr [esp + 0x24], ecx
            fild qword ptr [esp + 0x24]
            fld dword ptr [gCar_to_view_original_v+0x4]
            fld dword ptr [gCar_to_view_original_v]
            fsub dword ptr [eax + 0x68]
            fxch st(2)
            fmul dword ptr [gMatchFloat_005896b0]
            fxch st(1)
            fsub dword ptr [eax + 0x6c]
            fld dword ptr [gCar_to_view_original_v+0x8]
            fsub dword ptr [eax + 0x70]
            fxch st(3)
            fmul st(0), st(2)
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fmul st(0), st(2)
            fxch st(1)
            fst dword ptr [esp + 0x24]
            fxch st(3)
            fst dword ptr [esp + 0x28]
            fxch st(3)
            fadd dword ptr [eax + 0x68]
            fxch st(3)
            fadd dword ptr [eax + 0x6c]
            fxch st(1)
            fst dword ptr [esp + 0x2c]
            fadd dword ptr [eax + 0x70]
            fxch st(3)
            fstp st(2)
            fld st(1)
            fld st(1)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(2)
            fld st(4)
            fmul st(0), st(5)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gFloat_005895e8]
            fxch st(2)
            fxch st(3)
            fxch st(1)
            fxch st(2)
            fnstsw ax
            test ah, 0x41
            jne L00416897
            fdivr qword ptr [gZero]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul st(0), st(5)
            fxch st(1)
            fmul st(0), st(4)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp dword ptr [edx + 0x70]
            mov edx, dword ptr [gCar_to_view]
            fxch st(1)
            fstp dword ptr [edx + 0x74]
            mov eax, dword ptr [gCar_to_view]
            fstp dword ptr [eax + 0x78]
            fstp st(0)
            fstp st(0)
            fstp st(0)
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x2c
            ret
    L00416897:
            mov dword ptr [edx + 0x70], 0x3f800000
            mov ecx, dword ptr [gCar_to_view]
            fstp st(0)
            fstp st(0)
            mov dword ptr [ecx + 0x74], ebx
            mov edx, dword ptr [gCar_to_view]
            fstp st(0)
            fstp st(0)
            mov dword ptr [edx + 0x78], ebx
    L004168b8:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x2c
            ret
    }
#endif
}
#endif

extern void C2_HOOK_FASTCALL AddNonCarActorToPipingSession(int pCar_ID, br_actor* pActor);

// FUNCTION: CARMA2_HW 0x004207a0
int C2_NAKED C2_HOOK_FASTCALL PipeNonCarObject(tPhysics_object* pCollision_info, void* pUser_data) {
#ifndef CARPOCALYPSE2_MATCHING
    br_actor* actor;
    tNon_car_spec* non_car;

    CARPOCALYPSE2_THISCALL_UNUSED(pUser_data);

    if (pCollision_info->disable_move_rotate == 0) {
        actor = pCollision_info->actor;
        if (actor != NULL) {
            non_car = (tNon_car_spec*)actor->type_data;
            if (non_car != NULL) {
                PHILSendDetachBit(non_car->car_ID, actor);
            }
        }
    }
    ((tU8*)pCollision_info->owner)[0xfc] = pCollision_info->disable_move_rotate;
    return 0;
#else
    __asm {
            push esi
            mov esi, ecx
            mov al, byte ptr [esi + 0xec]
            test al, al
            jne L004207c8
            mov edx, dword ptr [esi]
            test edx, edx
            je L004207c8
            mov eax, dword ptr [edx + 0x5c]
            test eax, eax
            je L004207c8
            xor ecx, ecx
            mov cx, word ptr [eax + 0x80]
            call AddNonCarActorToPipingSession
    L004207c8:
            mov eax, dword ptr [esi + 0x23c]
            mov cl, byte ptr [esi + 0xec]
            pop esi
            mov byte ptr [eax + 0xfc], cl
            xor eax, eax
            ret
            nop
            nop
    }
#endif
}

void C2_HOOK_FASTCALL PipeNonCars(void) {
    int i;

    ARStartPipingSession(ePipe_chunk_non_car);
    for (i = 0; i < gNum_active_non_cars; i++) {
        tNon_car_spec* non_car;

        non_car = gActive_non_car_list[i];
        if (non_car->car_ID != -1) {
            PhysicsObjectRecurse(non_car->collision_info, PipeNonCarObject, NULL);
        }
    }
    AREndPipingSession();
}

// FUNCTION: CARMA2_HW 0x004203c0
void C2_NAKED C2_HOOK_FASTCALL CheckForDeAttachmentOfNonCars(tU32 pTime) {
#ifndef CARPOCALYPSE2_MATCHING
    // GLOBAL: CARMA2_HW 0x00679418
    static tU32 total_time;
    int new_count;

    new_count = 0;
    if (gNum_active_non_cars != 0) {
        PipeNonCars();
        total_time += pTime;
        if (total_time >= 1000) {
            int i;

            total_time = 0;
            for (i = 0; i < gNum_active_non_cars; i++) {
                tNon_car_spec* non_car;

                non_car = gActive_non_car_list[i];

                if (non_car->actor->t.t.translate.t.v[1] < gMin_world_y - 10.f) {
                    non_car->collision_info->disable_move_rotate = 1;
                }
                if (TestForNan(&non_car->actor->t.t.translate.t.v[1])) {
                    BrVector3Set(&non_car->collision_info->omega, 0.f, 0.f, 0.f);
                    BrMatrix34Identity(&non_car->actor->t.t.mat);
                    BrVector3Set(&non_car->actor->t.t.translate.t, 2000.f, 0.f, 0.f);
                    non_car->collision_info->disable_move_rotate = 1;
                }
                gActive_non_car_list[new_count] = non_car;
                if (non_car->collision_info->disable_move_rotate && non_car->driver == eDriver_4) {
                    int j;
                    int drop;
                    br_actor *non_car_actor;

                    drop = 1;
                    non_car_actor = non_car->actor;
                    for (j = 0; j < gNum_cars_and_non_cars; j++) {
                        tCar_spec *car;

                        car = gActive_car_list[j];
                        if (car != (tCar_spec*)non_car && !car->collision_info->disable_move_rotate) {
                            br_matrix34 mat;
                            br_bounds3 bb;

                            BrMatrix34Mul(&mat, &non_car_actor->t.t.mat, &car->collision_info->field_0x144);
                            GetNewBoundingBox(&bb, &non_car_actor->model->bounds, &mat);
                            if (!(bb.min.v[0] > car->collision_info->field_0x124.max.v[0]
                                  || bb.min.v[1] > car->collision_info->field_0x124.max.v[1]
                                  || bb.min.v[2] > car->collision_info->field_0x124.max.v[2]
                                  || car->collision_info->field_0x124.min.v[0] > bb.max.v[0]
                                  || car->collision_info->field_0x124.min.v[1] > bb.max.v[1]
                                  || car->collision_info->field_0x124.min.v[2] > bb.max.v[2])) {
                                drop = 0;
                                break;
                            }
                        }
                    }
                    if (drop) {
                        C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPhysics_object, field_0x17c, 0x17c);

                        if (non_car->flags & 0x10000) {
                            if (Vector3DistanceSquared(&non_car->collision_info->field_0x17c,
                                    (br_vector3*)non_car->collision_info->transform_matrix.m[3]) > CARPOCALYPSE2_SQR(.005f)) {
                                drop = 0;
                            } else {
                                BrVector3Copy((br_vector3 *) &non_car->collision_info->transform_matrix.m[3],
                                    &non_car->collision_info->field_0x17c);
                            }
                        }
                        if ((tCar_spec*)non_car != gCar_to_view) {
                            BrActorRemove(non_car_actor);
                            ClearSplashes(non_car->collision_info);
                            new_count -= 1;
                            non_car->driver = eDriver_non_car_unused_slot;
                            if (non_car->car_ID != -1) {
                                tU8 col_x;
                                tU8 col_z;
                                br_actor *parent;

                                XZToColumnXZ(&col_x, &col_z, non_car_actor->t.t.mat.m[3][0],
                                    non_car_actor->t.t.mat.m[3][2], &gProgram_state.track_spec);
                                parent = gTrack_actor;
                                if (gProgram_state.track_spec.columns[col_z][col_x].actor_0x0 != NULL) {
                                    parent = gProgram_state.track_spec.columns[col_z][col_x].actor_0x0;
                                }
                                BrActorAdd(parent, non_car_actor);
                            } else if (gAdditional_actors != NULL) {
                                BrActorAdd(gAdditional_actors, non_car_actor);
                            }
                            non_car_actor->type_data = NULL;
                            PHILRemoveObject(non_car->collision_info);
                        }
                    }
                }
                new_count += 1;
            }
            gNum_active_non_cars = new_count;
        }
    }
#else
    __asm {
            sub esp, 0x74
            mov eax, dword ptr [gNum_active_non_cars]
            push ebx
            xor ebx, ebx
            push ebp
            push esi
            cmp eax, ebx
            push edi
            mov ebp, ecx
            mov dword ptr [esp + 0x14], ebx
            je L00420791
            mov ecx, 0xe
            call ARStartPipingSession
            mov eax, dword ptr [gNum_active_non_cars]
            xor esi, esi
            cmp eax, ebx
            jle L0042041e
            mov edi, offset gActive_non_car_list
    L004203f6:
            mov eax, dword ptr [edi]
            cmp word ptr [eax + 0x80], 0xffff
            je L00420411
            mov ecx, dword ptr [eax + 8]
            push ebx
            mov edx, offset PipeNonCarObject
            call PhysicsObjectRecurse
    L00420411:
            mov eax, dword ptr [gNum_active_non_cars]
            inc esi
            add edi, 4
            cmp esi, eax
            jl L004203f6
    L0042041e:
            call AREndPipingSession
            _emit 0xa1
        _emit 0x18
        _emit 0x94
        _emit 0x67
        _emit 0x00
            add eax, ebp
            cmp eax, 0x3e8
            _emit 0xa3
        _emit 0x18
        _emit 0x94
        _emit 0x67
        _emit 0x00
            jb L00420791
            mov eax, dword ptr [gNum_active_non_cars]
            _emit 0x89
        _emit 0x1d
        _emit 0x18
        _emit 0x94
        _emit 0x67
        _emit 0x00
            cmp eax, ebx
            mov dword ptr [esp + 0x24], ebx
            jle L00420787
            mov edi, offset gActive_non_car_list
            mov dword ptr [esp + 0x20], edi
            mov dword ptr [esp + 0x10], edi
    L0042045e:
            mov esi, dword ptr [edi]
            fld dword ptr [gMin_world_y]
            fsub dword ptr [gFlyCarAccelerationRate2]
            mov eax, dword ptr [esi + 0x10]
            fcomp dword ptr [eax + 0x54]
            fnstsw ax
            test ah, 0x41
            jne L00420483
            mov ecx, dword ptr [esi + 8]
            mov byte ptr [ecx + 0xec], 1
    L00420483:
            mov ecx, dword ptr [esi + 0x10]
            add ecx, 0x54
            call TestForNan
            test eax, eax
            je L004204d3
            mov edx, dword ptr [esi + 8]
            mov dword ptr [edx + 0x74], ebx
            mov eax, dword ptr [esi + 8]
            mov dword ptr [eax + 0x78], ebx
            mov ecx, dword ptr [esi + 8]
            mov dword ptr [ecx + 0x7c], ebx
            mov edx, dword ptr [esi + 0x10]
            add edx, 0x2c
            push edx
            call BrMatrix34Identity
            mov eax, dword ptr [esi + 0x10]
            add esp, 4
            mov dword ptr [eax + 0x50], 0x44fa0000
            mov ecx, dword ptr [esi + 0x10]
            mov dword ptr [ecx + 0x54], ebx
            mov edx, dword ptr [esi + 0x10]
            mov dword ptr [edx + 0x58], ebx
            mov eax, dword ptr [esi + 8]
            mov byte ptr [eax + 0xec], 1
    L004204d3:
            mov edx, dword ptr [esp + 0x10]
            mov ecx, dword ptr [edi]
            mov ebp, dword ptr [esi + 0x10]
            mov dword ptr [edx], ecx
            mov eax, dword ptr [esi + 8]
            mov cl, byte ptr [eax + 0xec]
            test cl, cl
            je L00420755
            cmp dword ptr [esi + 0xc], 4
            jne L00420755
            mov eax, dword ptr [gNum_cars_and_non_cars]
            mov dword ptr [esp + 0x18], 1
            test eax, eax
            jle L004205f0
            mov dword ptr [esp + 0x1c], 0x74c7c0
    L00420516:
            mov ecx, dword ptr [esp + 0x1c]
            mov edi, dword ptr [ecx]
            cmp esi, edi
            je L004205c9
            mov eax, dword ptr [edi + 8]
            mov cl, byte ptr [eax + 0xec]
            test cl, cl
            jne L004205c9
            add eax, 0x144
            lea edx, [ebp + 0x2c]
            push eax
            lea eax, [esp + 0x58]
            push edx
            push eax
            call BrMatrix34Mul
            mov edx, dword ptr [ebp + 0x18]
            add esp, 0xc
            lea ecx, [esp + 0x54]
            add edx, 0x34
            push ecx
            lea ecx, [esp + 0x40]
            call GetNewBoundingBox
            mov ecx, dword ptr [edi + 8]
            fld dword ptr [esp + 0x3c]
            fcomp dword ptr [ecx + 0x130]
            fnstsw ax
            test ah, 0x41
            je L004205c9
            fld dword ptr [esp + 0x40]
            fcomp dword ptr [ecx + 0x134]
            fnstsw ax
            test ah, 0x41
            je L004205c9
            fld dword ptr [esp + 0x44]
            fcomp dword ptr [ecx + 0x138]
            fnstsw ax
            test ah, 0x41
            je L004205c9
            fld dword ptr [esp + 0x48]
            fcomp dword ptr [ecx + 0x124]
            fnstsw ax
            test ah, 1
            jne L004205c9
            fld dword ptr [esp + 0x4c]
            fcomp dword ptr [ecx + 0x128]
            fnstsw ax
            test ah, 1
            jne L004205c9
            fld dword ptr [esp + 0x50]
            fcomp dword ptr [ecx + 0x12c]
            fnstsw ax
            test ah, 1
            je L004205e4
    L004205c9:
            mov ecx, dword ptr [esp + 0x1c]
            mov eax, dword ptr [gNum_cars_and_non_cars]
            inc ebx
            add ecx, 4
            cmp ebx, eax
            mov dword ptr [esp + 0x1c], ecx
            jl L00420516
            jmp L004205ec
    L004205e4:
            mov dword ptr [esp + 0x18], 0
    L004205ec:
            mov edi, dword ptr [esp + 0x20]
    L004205f0:
            mov eax, dword ptr [esp + 0x18]
            test eax, eax
            je L00420753
            mov edx, dword ptr [edi]
            test dword ptr [edx + 0x100], 0x10000
            je L0042069c
            mov ecx, dword ptr [esi + 8]
            fld dword ptr [ecx + 0x180]
            fld dword ptr [ecx + 0x17c]
            fsub dword ptr [ecx + 0xb0]
            fxch st(1)
            fsub dword ptr [ecx + 0xb4]
            fld dword ptr [ecx + 0x184]
            fsub dword ptr [ecx + 0xb8]
            fxch st(2)
            fst dword ptr [esp + 0x30]
            fxch st(1)
            fst dword ptr [esp + 0x34]
            fxch st(1)
            fmul dword ptr [esp + 0x30]
            fxch st(1)
            fmul dword ptr [esp + 0x34]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fcomp dword ptr [gMatchFloat_00589938]
            fnstsw ax
            test ah, 0x41
            fstp st(0)
            jne L00420672
            mov dword ptr [esp + 0x18], 0
            jmp L0042069c
    L00420672:
            mov eax, dword ptr [ecx + 0x17c]
            mov dword ptr [ecx + 0xb0], eax
            mov eax, dword ptr [esi + 8]
            mov ecx, dword ptr [eax + 0x180]
            mov dword ptr [eax + 0xb4], ecx
            mov eax, dword ptr [esi + 8]
            mov edx, dword ptr [eax + 0x184]
            mov dword ptr [eax + 0xb8], edx
    L0042069c:
            mov eax, dword ptr [esp + 0x18]
            test eax, eax
            je L00420753
            cmp esi, dword ptr [gCar_to_view]
            je L00420753
            push ebp
            call BrActorRemove
            mov ecx, dword ptr [esi + 8]
            add esp, 4
            call ClearSplashes
            mov edx, dword ptr [esp + 0x14]
            mov ecx, dword ptr [esp + 0x10]
            xor ebx, ebx
            dec edx
            sub ecx, 4
            cmp word ptr [esi + 0x80], 0xffff
            mov dword ptr [esi + 0xc], ebx
            mov dword ptr [esp + 0x14], edx
            mov dword ptr [esp + 0x10], ecx
            jne L004206f6
            mov eax, dword ptr [gAdditional_actors]
            cmp eax, ebx
            je L00420748
            push ebp
            push eax
            jmp L00420740
    L004206f6:
            mov eax, dword ptr [ebp + 0x58]
            mov ecx, dword ptr [ebp + 0x50]
            push offset gProgram_state+0x1ba0
            push eax
            push ecx
            lea edx, [esp + 0x34]
            lea ecx, [esp + 0x38]
            call XZToColumnXZ
            mov ecx, dword ptr [gProgram_state+0x1bb8]
            mov edx, dword ptr [esp + 0x28]
            mov eax, dword ptr [esp + 0x2c]
            and edx, 0xff
            and eax, 0xff
            push ebp
            mov edx, dword ptr [ecx + edx*4]
            lea eax, [eax + eax*2]
            mov eax, dword ptr [edx + eax*4]
            cmp eax, ebx
            je L0042073a
            push eax
            jmp L00420740
    L0042073a:
            mov eax, dword ptr [gTrack_actor]
            push eax
    L00420740:
            call BrActorAdd
            add esp, 8
    L00420748:
            mov dword ptr [ebp + 0x5c], ebx
            mov ecx, dword ptr [esi + 8]
            call PHILRemoveObject
    L00420753:
            xor ebx, ebx
    L00420755:
            mov eax, dword ptr [esp + 0x24]
            mov esi, dword ptr [esp + 0x14]
            mov edx, dword ptr [esp + 0x10]
            mov ecx, dword ptr [gNum_active_non_cars]
            inc eax
            add edi, 4
            inc esi
            add edx, 4
            cmp eax, ecx
            mov dword ptr [esp + 0x24], eax
            mov dword ptr [esp + 0x20], edi
            mov dword ptr [esp + 0x14], esi
            mov dword ptr [esp + 0x10], edx
            jl L0042045e
    L00420787:
            mov ecx, dword ptr [esp + 0x14]
            mov dword ptr [gNum_active_non_cars], ecx
    L00420791:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x74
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


__inline void C2_HOOK_FASTCALL StopSkid(tCar_spec* pC) {

    if (gLast_car_to_skid[0] == pC) {
        DRS3StopSound(gSkid_tag[0]);
    }
    if (gLast_car_to_skid[1] == pC) {
        DRS3StopSound(gSkid_tag[1]);
    }
}

// FUNCTION: CARMA2_HW 0x00415890
void C2_NAKED C2_HOOK_FASTCALL APTCPreCollision(void) {
#ifndef CARPOCALYPSE2_MATCHING
    tPhysics_object* obj;
    tCar_spec* car;
    tNon_car_spec* non_car;
    tPhysics_object* node;
    void** wp;
    int i;
    float x;
    float f;

    gDrivable_on_count = 0;
    for (obj = gList_collision_infos; obj != NULL && gDrivable_on_count < 50; obj = obj->next) {
        if (obj->drivable_on) {
            gDrivable_on_list[gDrivable_on_count] = obj;
            gDrivable_on_count += 1;
        }
    }

    gCar_to_view_original_v.v[0] = gCar_to_view->collision_info->v.v[0];
    gCar_to_view_original_v.v[1] = gCar_to_view->collision_info->v.v[1];
    gCar_to_view_original_v.v[2] = gCar_to_view->collision_info->v.v[2];

    i = 0;
    if (i < gNum_active_cars) {
        wp = (void**)gActive_car_list;
        do {
            if (*wp != NULL && ((tCar_spec*)*wp)->driver > 5) {
                car = (tCar_spec*)*wp;
                BrMatrix34Copy(&car->car_master_actor->t.t.mat,
                               &car->collision_info->transform_matrix);
                if (car->collision_info->field_0x261 == 0x10
                        && car->collision_info->message_time == gPHIL_last_physics_tick) {
                    if (car == NULL || car->driver != eDriver_local_human) {
                        car->curvature = (float)car->collision_info->field_0x278 * car->maxcurve * 0.000030518509f;
                    }
                    if (gNet_mode == eNet_mode_host) {
                        car->collision_info->field_0xf0 = 1;
                    }
                    SetCollisionFlagsAndStuff(car);
                }
                if (car->disabled == 0) {
                    if (!(car->collision_info->disable_move_rotate != 0
                            && gPalette_fade_time != 0
                            && car != NULL
                            && car->driver == eDriver_local_human)) {
                        if (car->collision_info->box_face_ref != gFace_num__car
                                && (car->collision_info->box_face_ref != gFace_num__car - 1
                                    || car->collision_info->box_face_start <= gFace_count)) {
                            GetFacesInBox(car->collision_info, &gWorld_callbacks);
                        }
                        if (car->dt != gFlyCarZero) {
                            MoveAndCollideCar(car, 0.04f);
                        }
                        if (car->collision_info->child != NULL) {
                            PhysicsObjectMoveVelocityList(car->collision_info->child);
                            for (node = car->collision_info->child; node != NULL; node = node->next) {
                                AddDrag(car, node, 0.04f);
                                if (node->child != NULL) {
                                    DragChildren(car, node->child);
                                }
                            }
                            PositionChildren(car->collision_info);
                        }
                    }
                }
            }
            i++;
            wp++;
        } while (i < gNum_active_cars);
    }

    i = 0;
    if (i < gNum_active_non_cars) {
        wp = (void**)gActive_non_car_list;
        do {
            non_car = (tNon_car_spec*)*wp;
            if (non_car->collision_info->field_0x261 != 0
                    && non_car->collision_info->message_time == gPHIL_last_physics_tick) {
                SetCollisionFlagsAndStuff((tCar_spec*)non_car);
            }
            if (non_car->flags & 0x10000) {
                if (non_car->field_0xf8 != 0 && non_car->field_0xf8 < GetRaceTime()) {
                    non_car->field_0xf8 = 0;
                    non_car->flags = (non_car->flags & 0xffff0100) | 0x100;
                    non_car->collision_info->disable_move_rotate = 0;
                }
            }
            if (non_car->collision_info->disable_move_rotate == 0
                    || (non_car->flags & 0xff) != 0
                    || (non_car->flags & 0xff00) != 0) {
                non_car->collision_info->disable_move_rotate = 0;
                if (non_car->dt != gFlyCarZero) {
                    MoveAndCollideNonCar(non_car, 0.04f);
                }
                if (non_car->collision_info->child != NULL) {
                    PhysicsObjectMoveVelocityList(non_car->collision_info->child);
                    PositionChildren(non_car->collision_info);
                }
            }
            i++;
            wp++;
        } while (i < gNum_active_non_cars);
    }

    i = 0;
    if (i < gNum_active_cars) {
        wp = (void**)gActive_car_list;
        do {
            car = (tCar_spec*)*wp;
            if (car->field_0x4c8 != gZero) {
                x = car->field_0x4c8;
                f = car->collision_info->M; f *= x; car->collision_info->M = f;
                f = car->collision_info->I.v[0]; f *= x; car->collision_info->I.v[0] = f;
                f = car->collision_info->I.v[1]; f *= x; car->collision_info->I.v[1] = f;
                f = car->collision_info->I.v[2]; f *= x; car->collision_info->I.v[2] = f;
            }
            i++;
            wp++;
        } while (i < gNum_active_cars);
    }

    if (gCar_flying) {
        tCar_spec* c = gCar_to_view;

        c->collision_info->transform_matrix.m[3][1] -= gFneg1000;
        BrMatrix34Copy(&c->car_master_actor->t.t.mat,
                       &c->collision_info->transform_matrix);
        PositionChildren(c->collision_info);
        SetCollisionInfoChildsDoNothing(c->collision_info, 1);
    }
    MinePreCollisionStuff();
    PedPreCollisionStuff();
    DronePreCollisionStuff();
#else
    __asm {
            push ecx
            mov eax, dword ptr [gList_collision_infos]
            push ebx
            push ebp
            xor ecx, ecx
            push esi
            push edi
            test eax, eax
            mov dword ptr [gDrivable_on_count], ecx
            je L004158cd
    L004158a6:
            cmp ecx, 0x32
            jae L004158cd
            mov dl, byte ptr [eax + 0x4d4]
            test dl, dl
            je L004158c3
            mov dword ptr [ecx*4 + gDrivable_on_list], eax
            inc ecx
            mov dword ptr [gDrivable_on_count], ecx
    L004158c3:
            mov eax, dword ptr [eax + 0x220]
            test eax, eax
            jne L004158a6
    L004158cd:
            mov eax, dword ptr [gCar_to_view]
            xor ebp, ebp
            mov ecx, dword ptr [eax + 8]
            mov edx, dword ptr [ecx + 0x68]
            mov dword ptr [gCar_to_view_original_v], edx
            mov ecx, dword ptr [eax + 8]
            mov edx, dword ptr [ecx + 0x6c]
            mov dword ptr [gCar_to_view_original_v+0x4], edx
            mov eax, dword ptr [eax + 8]
            mov ecx, dword ptr [eax + 0x70]
            mov eax, dword ptr [gNum_active_cars]
            test eax, eax
            mov dword ptr [gCar_to_view_original_v+0x8], ecx
            jle L00415a7c
            mov ebx, offset gActive_car_list
    L0041590a:
            mov esi, dword ptr [ebx]
            test esi, esi
            je L00415a6b
            cmp dword ptr [esi + 0xc], 5
            jle L00415a6b
            mov edx, dword ptr [esi + 8]
            mov eax, dword ptr [esi + 0x10]
            add edx, 0x8c
            add eax, 0x2c
            push edx
            push eax
            call BrMatrix34Copy
            mov eax, dword ptr [esi + 8]
            add esp, 8
            cmp byte ptr [eax + 0x261], 0x10
            jne L00415998
            mov ecx, dword ptr [gPHIL_last_physics_tick]
            mov edx, dword ptr [eax + 0x268]
            cmp edx, ecx
            jne L00415998
            test esi, esi
            je L0041595d
            cmp dword ptr [esi + 0xc], 8
            je L0041597e
    L0041595d:
            movsx edx, word ptr [eax + 0x278]
            mov dword ptr [esp + 0x10], edx
            fild dword ptr [esp + 0x10]
            fmul dword ptr [esi + 0x1258]
            fmul dword ptr [gMatchFloat_00589690]
            fstp dword ptr [esi + 0x1254]
    L0041597e:
            cmp dword ptr [gNet_mode], 2
            jne L00415991
            mov dword ptr [eax + 0xf0], 1
    L00415991:
            mov ecx, esi
            call SetCollisionFlagsAndStuff
    L00415998:
            mov eax, dword ptr [esi + 4]
            test eax, eax
            jne L00415a6b
            mov ecx, dword ptr [esi + 8]
            mov al, byte ptr [ecx + 0xec]
            test al, al
            je L004159c7
            mov eax, dword ptr [gPalette_fade_time]
            test eax, eax
            je L004159c7
            test esi, esi
            je L004159c7
            cmp dword ptr [esi + 0xc], 8
            je L00415a6b
    L004159c7:
            mov edx, dword ptr [gFace_num__car]
            xor eax, eax
            mov ax, word ptr [ecx + 0x178]
            cmp eax, edx
            je L004159fc
            dec edx
            cmp eax, edx
            jne L004159f2
            mov edx, dword ptr [gFace_count]
            xor eax, eax
            mov ax, word ptr [ecx + 0x174]
            cmp eax, edx
            jg L004159fc
    L004159f2:
            mov edx, offset gWorld_callbacks
            call GetFacesInBox
    L004159fc:
            fld dword ptr [esi + 0xc4]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x40
            jne L00415a1b
            push 0x3d23d70a
            mov ecx, esi
            call MoveAndCollideCar
    L00415a1b:
            mov ecx, dword ptr [esi + 8]
            mov ecx, dword ptr [ecx + 0x224]
            test ecx, ecx
            je L00415a6b
            call PhysicsObjectMoveVelocityList
            mov edx, dword ptr [esi + 8]
            mov edi, dword ptr [edx + 0x224]
            test edi, edi
            je L00415a63
    L00415a3a:
            push 0x3d23d70a
            mov edx, edi
            mov ecx, esi
            call AddDrag
            mov edx, dword ptr [edi + 0x224]
            test edx, edx
            je L00415a59
            mov ecx, esi
            call DragChildren
    L00415a59:
            mov edi, dword ptr [edi + 0x220]
            test edi, edi
            jne L00415a3a
    L00415a63:
            mov ecx, dword ptr [esi + 8]
            call PositionChildren
    L00415a6b:
            mov eax, dword ptr [gNum_active_cars]
            inc ebp
            add ebx, 4
            cmp ebp, eax
            jl L0041590a
    L00415a7c:
            mov eax, dword ptr [gNum_active_non_cars]
            xor ebp, ebp
            test eax, eax
            jle L00415b70
            mov edi, offset gActive_non_car_list
            mov ebx, 0x10000
    L00415a95:
            mov esi, dword ptr [edi]
            mov eax, dword ptr [esi + 8]
            mov cl, byte ptr [eax + 0x261]
            test cl, cl
            je L00415abb
            mov ecx, dword ptr [gPHIL_last_physics_tick]
            mov edx, dword ptr [eax + 0x268]
            cmp edx, ecx
            jne L00415abb
            mov ecx, esi
            call SetCollisionFlagsAndStuff
    L00415abb:
            test dword ptr [esi + 0x100], ebx
            je L00415b03
            mov eax, dword ptr [esi + 0xf8]
            test eax, eax
            je L00415b03
            call GetRaceTime
            cmp dword ptr [esi + 0xf8], eax
            jae L00415b03
            mov edx, dword ptr [esi + 0x100]
            mov eax, dword ptr [esi + 8]
            and edx, 0xffff0100
            mov dword ptr [esi + 0xf8], 0
            or dh, 1
            mov dword ptr [esi + 0x100], edx
            mov byte ptr [eax + 0xec], 0
    L00415b03:
            mov eax, dword ptr [esi + 8]
            mov cl, byte ptr [eax + 0xec]
            test cl, cl
            je L00415b26
            mov ecx, dword ptr [esi + 0x100]
            test cl, cl
            jne L00415b1f
            test ch, 0xff
            je L00415b5f
    L00415b1f:
            mov byte ptr [eax + 0xec], 0
    L00415b26:
            fld dword ptr [esi + 0xc4]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x40
            jne L00415b45
            push 0x3d23d70a
            mov ecx, esi
            call MoveAndCollideNonCar
    L00415b45:
            mov ecx, dword ptr [esi + 8]
            mov ecx, dword ptr [ecx + 0x224]
            test ecx, ecx
            je L00415b5f
            call PhysicsObjectMoveVelocityList
            mov ecx, dword ptr [esi + 8]
            call PositionChildren
    L00415b5f:
            mov eax, dword ptr [gNum_active_non_cars]
            inc ebp
            add edi, 4
            cmp ebp, eax
            jl L00415a95
    L00415b70:
            mov eax, dword ptr [gNum_active_cars]
            xor edx, edx
            test eax, eax
            jle L00415bd6
            mov esi, offset gActive_car_list
    L00415b80:
            mov ecx, dword ptr [esi]
            fld dword ptr [ecx + 0x4c8]
            fcomp qword ptr [gZero]
            fnstsw ax
            test ah, 0x40
            jne L00415bc9
            mov eax, dword ptr [ecx + 8]
            fld dword ptr [ecx + 0x4c8]
            fld dword ptr [eax + 4]
            fmul st(0), st(1)
            fstp dword ptr [eax + 4]
            mov eax, dword ptr [ecx + 8]
            fld dword ptr [eax + 8]
            fmul st(0), st(1)
            fstp dword ptr [eax + 8]
            mov eax, dword ptr [ecx + 8]
            fld dword ptr [eax + 0xc]
            fmul st(0), st(1)
            fstp dword ptr [eax + 0xc]
            mov ecx, dword ptr [ecx + 8]
            fld dword ptr [ecx + 0x10]
            fmul st(0), st(1)
            fstp dword ptr [ecx + 0x10]
            fstp st(0)
    L00415bc9:
            mov eax, dword ptr [gNum_active_cars]
            inc edx
            add esi, 4
            cmp edx, eax
            jl L00415b80
    L00415bd6:
            mov eax, dword ptr [gCar_flying]
            test eax, eax
            je L00415c28
            mov esi, dword ptr [gCar_to_view]
            mov eax, dword ptr [esi + 8]
            fld dword ptr [eax + 0xb4]
            fsub dword ptr [gFneg1000]
            fstp dword ptr [eax + 0xb4]
            mov edx, dword ptr [esi + 8]
            mov eax, dword ptr [esi + 0x10]
            add edx, 0x8c
            add eax, 0x2c
            push edx
            push eax
            call BrMatrix34Copy
            mov ecx, dword ptr [esi + 8]
            add esp, 8
            call PositionChildren
            mov ecx, dword ptr [esi + 8]
            mov edx, 1
            call SetCollisionInfoChildsDoNothing
    L00415c28:
            call MinePreCollisionStuff
            call PedPreCollisionStuff
            call DronePreCollisionStuff
            pop edi
            pop esi
            pop ebp
            pop ebx
            pop ecx
            ret
            nop
            nop
            nop
    }
#endif
}

#pragma auto_inline(off)

// FUNCTION: CARMA2_HW 0x00415c40
void C2_HOOK_FASTCALL SetCollisionFlagsAndStuff(tCar_spec* pCar) {
    float temp;
    int i;

    if (gNet_mode == eNet_mode_host
            && pCar->collision_info->field_0x49c > pCar->collision_info->field_0x274) {
        pCar->collision_info->field_0x261 = 0;
        pCar->dt = -1.f;
        return;
    }

    switch (pCar->collision_info->field_0xf0) {
    case 0:
        SelectCrushNetwork(&pCar->collision_info->field_0x294, pCar->collision_info, 2);
        break;
    case 1:
        SelectCrushNetwork(&pCar->collision_info->field_0x294, pCar->collision_info, 1);
        break;
    case 2:
        SelectCrushNetwork(&pCar->collision_info->field_0x294, pCar->collision_info, 1);
        break;
    }

    if (pCar != NULL && pCar->driver > 5) {
        for (i = 0; i < 4; i++) {
            pCar->oldd[i] = (float)pCar->collision_info->field_0x26c[i]
                    * pCar->susp_height[i >> 1] * (1.f / 255.f);
        }

        if (pCar->driver == eDriver_net_human) {
            pCar->revs = (float)pCar->collision_info->field_0x27a;
        }

        if (pCar->driver >= eDriver_net_human
                && pCar->collision_info->field_0x27c > pCar->repair_time) {
            if (pCar->collision_info->field_0x27c - pCar->repair_time >= 100000) {
                TotallyRepairACar(pCar);
                pCar->repair_time = pCar->collision_info->field_0x27c;
            } else {
                ComputeCarImpact(pCar, pCar->collision_info->field_0x27c - pCar->repair_time, &temp);
            }
            for (i = 0; i < 12; i++) {
                pCar->damage_units[i].damage_level = (int)pCar->collision_info->field_0x280[i];
            }
            SetSmokeLastDamageLevel(pCar);
            StopCarSmoking(pCar);
        } else {
            for (i = 0; i < 12; i++) {
                pCar->damage_units[i].damage_level = (int)pCar->collision_info->field_0x280[i];
            }
            SortOutSmoke(pCar);
        }

        if (pCar->collision_info->disable_move_rotate != 0) {
            if (BrVector3LengthSquared(&pCar->collision_info->v) != gFlyCarZero) {
                pCar->collision_info->disable_move_rotate = 0;
            }
        }

        if (pCar->driver >= eDriver_net_human
                && (pCar->collision_info->field_0x292 & 1) != 0
                && (pCar->collision_info->field_0x290 != pCar->car_crush_spec->field_0x24
                        || pCar->driver == eDriver_local_human)) {
            if ((pCar->collision_info->field_0x292 & 2) != 0) {
                WeldCarByNetwork(pCar);
            } else if (pCar->car_crush_spec->field_0x144 != 0) {
                CrushCarByNetwork(pCar);
            }

            if ((pCar->collision_info->field_0x292 & 4) != 0) {
                WeldCarPartial(pCar);
            } else if (pCar->car_crush_spec->field_0x4b8 != 0) {
                WeldCar(pCar);
            }

            UpdateCrushVertices(pCar, (tU8*)&pCar->collision_info->field_0x2fc);
        }

        if (pCar->driver != eDriver_local_human) {
            for (i = 0; i < 4; i++) {
                pCar->wheel_dam_offset[i] = pCar->collision_info->field_0x48c[i];
            }
        }

        GetFacesInBox(pCar->collision_info, &gWorld_callbacks);
    }

    pCar->collision_info->field_0x261 = 0;
    if (gNet_mode == eNet_mode_client) {
        pCar->collision_info->field_0x49c = pCar->collision_info->field_0x274;
    }
}

// FUNCTION: CARMA2_HW 0x00415ef0
void C2_NAKED C2_HOOK_FASTCALL AddDrag(tCar_spec* pCar, tPhysics_object* pObject, br_scalar pDt) {
#ifndef CARPOCALYPSE2_MATCHING
    br_scalar drag;
    br_scalar k;
    br_scalar s;
    double kd;
    br_vector3 v;

    drag = pDt * gFloat_0058969c;
    if (pObject->last_special_volume != NULL) {
        k = pObject->last_special_volume->viscosity_multiplier;
        if (pCar->underwater_ability != 0) {
            k *= 0.6;
        }
        drag *= k;
        drag *= pObject->water_depth_factor;
    }

    s = BrVector3Length(&pObject->v);
    k = s * drag * gDouble_00589628 / pObject->M;
    v.v[0] = pObject->v.v[0] * k;
    v.v[1] = pObject->v.v[1] * k;
    v.v[2] = pObject->v.v[2] * k;
    DRVector3Diminish(&pObject->v, &v);

    s = BrVector3Length(&pObject->omega);
    k = s * drag;
    v.v[0] = pObject->omega.v[0] * k;
    v.v[1] = pObject->omega.v[1] * k;
    v.v[2] = pObject->omega.v[2] * k;
    ApplyWaterOmegaBrake(pObject, &v);
#else
    __asm {
            sub esp, 0x10
            fld dword ptr [esp + 0x14]
            fmul dword ptr [gFloat_0058969c]
            push esi
            mov esi, edx
            mov eax, dword ptr [esi + 0x258]
            fstp dword ptr [esp + 0x18]
            test eax, eax
            je L00415f32
            mov edx, dword ptr [ecx + 0x1b0]
            fld dword ptr [eax + 0x8c]
            test edx, edx
            je L00415f24
            fmul qword ptr [gDouble_005896a0]
    L00415f24:
            fmul dword ptr [esp + 0x18]
            fmul dword ptr [esi + 0x254]
            fstp dword ptr [esp + 0x18]
    L00415f32:
            fld dword ptr [esi + 0x68]
            fld dword ptr [esi + 0x6c]
            fld dword ptr [esi + 0x70]
            fxch st(2)
            fst dword ptr [esp + 4]
            lea ecx, [esi + 0x68]
            lea edx, [esp + 8]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 4]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 4]
            fmul dword ptr [esp + 4]
            fxch st(3)
            faddp st(1), st(0)
            fld dword ptr [esi + 4]
            fxch st(3)
            faddp st(1), st(0)
            _emit 0xd9
        _emit 0x01
            fld dword ptr [esi + 0x6c]
            fxch st(2)
            fsqrt
            fst dword ptr [esp + 4]
            fmul dword ptr [esp + 0x18]
            fld dword ptr [esi + 0x70]
            fxch st(1)
            fmul qword ptr [gDouble_00589628]
            fst dword ptr [esp + 4]
            fxch st(5)
            fdivp st(5), st(0)
            fxch st(4)
            fstp dword ptr [esp + 4]
            fmul dword ptr [esp + 4]
            fxch st(1)
            fmul dword ptr [esp + 4]
            fxch st(3)
            fmul dword ptr [esp + 4]
            fxch st(1)
            fstp dword ptr [esp + 8]
            fxch st(2)
            fstp dword ptr [esp + 0xc]
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            fstp st(0)
            call DRVector3Diminish
            fld dword ptr [esi + 0x74]
            fld dword ptr [esi + 0x78]
            fld dword ptr [esi + 0x7c]
            fxch st(2)
            fst dword ptr [esp + 4]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 4]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 4]
            fmul dword ptr [esp + 4]
            fxch st(3)
            faddp st(1), st(0)
            fld dword ptr [esi + 0x74]
            fxch st(3)
            faddp st(1), st(0)
            lea edx, [esp + 8]
            mov ecx, esi
            fsqrt
            fst dword ptr [esp + 4]
            fmul dword ptr [esp + 0x18]
            fstp st(1)
            fxch st(1)
            fmul st(0), st(1)
            fstp dword ptr [esp + 8]
            fld dword ptr [esi + 0x7c]
            fld dword ptr [esi + 0x78]
            fmul st(0), st(2)
            fxch st(1)
            fmul st(0), st(2)
            fxch st(1)
            fstp dword ptr [esp + 0xc]
            fstp dword ptr [esp + 0x10]
            fstp st(0)
            call ApplyWaterOmegaBrake
            pop esi
            add esp, 0x10
            ret 4
            nop
            nop
            nop
            nop
            nop
            nop
    }
#endif
}

// FUNCTION: CARMA2_HW 0x00416030
void C2_HOOK_FASTCALL DragChildren(tCar_spec* pCar, tPhysics_object* pChild) {
    while (pChild != NULL) {
        AddDrag(pCar, pChild, 0.04f);
        if (pChild->child != NULL) {
            DragChildren(pCar, pChild->child);
        }
        pChild = pChild->next;
    }
}

#ifndef C2_ASM_MoveAndCollideCar /* sh4/car.S */
// FUNCTION: CARMA2_HW 0x004168c0
void C2_NAKED C2_HOOK_FASTCALL MoveAndCollideCar(tCar_spec* pCar, br_scalar pDt) {
#ifndef CARPOCALYPSE2_MATCHING
    br_scalar wheel_spin_force;
    br_scalar ts;
    int new_gear;
    br_vector3 v;
    br_scalar scale;
    br_scalar k;
    int i;

    if (pCar->dt >= 0.f) {
        pDt = pCar->dt;
    }
    if (pDt == 0.f) {
        return;
    }
    if (gCar_flying && pCar == gCar_to_view) {
        return;
    }

    pCar->new_skidding = 0;
    if (pCar->collision_info->water_d != 10000.f) {
        TestAutoSpecialVolume(pCar->collision_info);
    }
    MungeSpecialVolume(pCar->collision_info);
    BrVector3Scale((br_vector3*)&pCar->car_master_actor->t.t.mat.m[3],
        (br_vector3*)&pCar->car_master_actor->t.t.mat.m[3], WORLD_SCALE);

    if (pCar->field_0x18c8 != 0) {
        if (pCar->collision_info->disable_move_rotate == 0) {
            k = pDt * 10.f;
            if (pCar->collision_info->last_special_volume != NULL) {
                k *= pCar->collision_info->last_special_volume->gravity_multiplier;
                pCar->collision_info->v.v[1] = pCar->collision_info->v.v[1] - k * (1.0 / 6.9);
            } else {
                pCar->collision_info->v.v[1] = pCar->collision_info->v.v[1] - k * (1.0 / 6.9);
            }
        }
        if (pCar->field_0x18c8 == 2) {
            BrMatrix34TApplyV(&v, (br_vector3*)&gCamera->t.t.mat,
                &pCar->collision_info->actor->t.t.mat);
            scale = BR_LENGTH3(v.v[0], v.v[1], v.v[2]);
            if (scale > BR_SCALAR_EPSILON * 2) {
                scale = gZero / scale;
                v.v[0] = v.v[0] * scale;
                v.v[1] = v.v[1] * scale;
                v.v[2] = v.v[2] * scale;
            } else {
                v.v[0] = 1.f;
                v.v[1] = 0.f;
                v.v[2] = 0.f;
            }
            if (pCar->keys.dec) {
                pCar->collision_info->omega.v[0] += v.v[0];
                pCar->collision_info->omega.v[1] += v.v[1];
                pCar->collision_info->omega.v[2] += v.v[2];
            }
            if (pCar->keys.acc) {
                pCar->collision_info->omega.v[0] -= v.v[0];
                pCar->collision_info->omega.v[1] -= v.v[1];
                pCar->collision_info->omega.v[2] -= v.v[2];
            }
            scale = BR_LENGTH3(pCar->collision_info->velocity_car_space.v[0],
                pCar->collision_info->velocity_car_space.v[1],
                pCar->collision_info->velocity_car_space.v[2]);
            if (scale > BR_SCALAR_EPSILON * 2) {
                scale = gZero / scale;
                ts = pCar->collision_info->velocity_car_space.v[0];
                v.v[0] = ts * scale;
                ts = pCar->collision_info->velocity_car_space.v[1];
                v.v[1] = ts * scale;
                ts = pCar->collision_info->velocity_car_space.v[2];
                v.v[2] = ts * scale;
            } else {
                v.v[0] = 1.f;
                v.v[1] = 0.f;
                v.v[2] = 0.f;
            }
            if (pCar->keys.right) {
                pCar->collision_info->omega.v[0] += v.v[0];
                pCar->collision_info->omega.v[1] += v.v[1];
                pCar->collision_info->omega.v[2] += v.v[2];
            }
            if (pCar->keys.left) {
                pCar->collision_info->omega.v[0] -= v.v[0];
                pCar->collision_info->omega.v[1] -= v.v[1];
                pCar->collision_info->omega.v[2] -= v.v[2];
            }
            if (pCar->keys.brake) {
                pCar->collision_info->omega.v[0] = 0.f;
                pCar->collision_info->omega.v[1] = 0.f;
                pCar->collision_info->omega.v[2] = 0.f;
            }
        }
    } else if (pCar == NULL || pCar->driver < eDriver_net_human) {
        CalcForce(pCar, pDt);
    } else {
        if (gCar_flying && pCar->driver == eDriver_local_human) {
            pCar->acc_force = 0.f;
        } else {
            CalcEngineForce(pCar, pDt);
        }
        CalcForce(pCar, pDt);

        ts = -BrVector3Dot(&pCar->collision_info->v, (br_vector3*)&pCar->car_master_actor->t.t.mat.m[2]) * 6.9;
        pCar->target_revs = (pCar->gear == 0) ? 0.f : (float)(ts / pCar->speed_revs_ratio / (double)pCar->gear);
        if (pCar->target_revs < 0.f) {
            pCar->target_revs = 0.f;
            pCar->gear = 0;
        }
        if (!pCar->number_of_wheels_on_ground || ((pCar->wheel_slip & 2) + 1) != 0 || !pCar->gear) {
            if (!pCar->number_of_wheels_on_ground) {
                wheel_spin_force = pCar->torque * pCar->force_torque_ratio;
            } else {
                wheel_spin_force = pCar->torque * pCar->force_torque_ratio
                    - pCar->gear * pCar->acc_force;
            }
            if (pCar->gear == 0) {
                if (pCar->revs > gF1000 && !pCar->keys.brake
                        && (pCar->keys.acc || pCar->joystick.acc > 0)
                        && gCountdown == 0) {
                    new_gear = pCar->keys.backwards ? -1 : 1;
                    pCar->gear = new_gear;
                    pCar->target_revs = ts / pCar->speed_revs_ratio / (double)new_gear;
                }
                wheel_spin_force = pCar->torque * pCar->force_torque_ratio;
            } else if (pCar->gear < 2 && (pCar->keys.dec || pCar->joystick.dec > 0)
                    && fabsf(ts) < 1.f && pCar->revs > gF1000) {
                pCar->gear = -pCar->gear;
            }
            pCar->revs = pCar->revs
                - wheel_spin_force / pCar->force_torque_ratio * pDt * -5000.;
            if (pCar->traction_control && wheel_spin_force > 0.f) {
                if (pCar->revs > pCar->target_revs && pCar->gear != 0
                        && pCar->target_revs > gF1000) {
                    pCar->revs = pCar->target_revs;
                }
            }
            if (pCar->revs <= 0.f) {
                pCar->revs = 0.f;
            }
        }
        while ((pCar->wheel_slip & 2) == 0 && pCar->target_revs > 6000.f
                && pCar->gear < pCar->max_gear && pCar->gear > 0
                && !pCar->just_changed_gear) {
            pCar->target_revs = pCar->target_revs * pCar->gear / (pCar->gear + 1);
            pCar->gear++;
        }
        while (pCar->gear > 1 && pCar->target_revs < 3000.f
                && !pCar->just_changed_gear) {
            pCar->target_revs = pCar->target_revs * pCar->gear / (pCar->gear - 1);
            pCar->gear--;
        }
        if (pCar->revs < 200.f && pCar->target_revs < 200.f && pCar->gear <= 1
                && !pCar->keys.acc && pCar->joystick.acc <= 0
                && !pCar->just_changed_gear) {
            pCar->gear = 0;
        }
        if (pCar->just_changed_gear && pCar->revs < 6000.f && pCar->revs > 200.f
                && (pCar->gear < 2 || pCar->revs >= 3000.f)) {
            pCar->just_changed_gear = 0;
        }
        if (pCar->revs >= 6000.f && (pCar->keys.acc || pCar->joystick.acc > 0)) {
            pCar->just_changed_gear = 0;
        }
    }

    BrVector3InvScale((br_vector3*)&pCar->car_master_actor->t.t.mat.m[3],
        (br_vector3*)&pCar->car_master_actor->t.t.mat.m[3], WORLD_SCALE);
    BrMatrix34ApplyP(&pCar->pos, &pCar->collision_info->cmpos,
        &pCar->collision_info->transform_matrix);
    for (i = 0; i < 4; i++) {
        SkidMark(pCar, i);
    }
#else
    __asm {
            sub esp, 0x18
            push ebx
            push esi
            mov esi, ecx
            push edi
            fld dword ptr [esi + 0xc4]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 1
            jne L004168e5
            mov eax, dword ptr [esi + 0xc4]
            mov dword ptr [esp + 0x28], eax
    L004168e5:
            fld dword ptr [esp + 0x28]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x40
            jne L0041701b
            mov eax, dword ptr [gCar_flying]
            xor ebx, ebx
            cmp eax, ebx
            je L00416911
            cmp esi, dword ptr [gCar_to_view]
            je L0041701b
    L00416911:
            mov ecx, dword ptr [esi + 8]
            mov dword ptr [esi + 0x159c], ebx
            cmp dword ptr [ecx + 0x250], 0x461c4000
            je L0041692b
            call TestAutoSpecialVolume
    L0041692b:
            mov ecx, dword ptr [esi + 8]
            call MungeSpecialVolume
            mov eax, dword ptr [esi + 0x10]
            fld dword ptr [eax + 0x50]
            fmul dword ptr [gFloat_005896b4]
            fstp dword ptr [eax + 0x50]
            mov eax, dword ptr [esi + 0x10]
            fld dword ptr [eax + 0x54]
            fmul dword ptr [gFloat_005896b4]
            fstp dword ptr [eax + 0x54]
            mov eax, dword ptr [esi + 0x10]
            fld dword ptr [eax + 0x58]
            fmul dword ptr [gFloat_005896b4]
            fstp dword ptr [eax + 0x58]
            cmp byte ptr [esi + 0x18c8], bl
            je L00416bd4
            mov eax, dword ptr [esi + 8]
            cmp byte ptr [eax + 0xec], bl
            jne L004169a8
            mov ecx, dword ptr [eax + 0x258]
            fld dword ptr [esp + 0x28]
            fmul dword ptr [gFlyCarAccelerationRate2]
            cmp ecx, ebx
            je L00416998
            fmul dword ptr [ecx + 0x88]
            fld dword ptr [eax + 0x6c]
            fxch st(1)
            jmp L0041699d
    L00416998:
            fld dword ptr [eax + 0x6c]
            fxch st(1)
    L0041699d:
            fmul qword ptr [gDouble_00589688]
            fsubp st(1), st(0)
            fstp dword ptr [eax + 0x6c]
    L004169a8:
            cmp byte ptr [esi + 0x18c8], 2
            jne L00416fc3
            mov ecx, dword ptr [esi + 8]
            mov edx, dword ptr [gCamera]
            add edx, 0x2c
            lea eax, [esp + 0x18]
            mov ecx, dword ptr [ecx]
            add ecx, 0x2c
            push ecx
            push edx
            push eax
            call BrMatrix34TApplyV
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x24]
            fmul dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x2c]
            fxch st(2)
            fmul dword ptr [esp + 0x28]
            fxch st(2)
            fmul dword ptr [esp + 0x2c]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            add esp, 0xc
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gFloat_005895e8]
            fnstsw ax
            test ah, 0x41
            jne L00416a36
            fdivr qword ptr [gZero]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fmul dword ptr [esp + 0x1c]
            fxch st(2)
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            fxch st(1)
            fstp dword ptr [esp + 0x1c]
            fstp dword ptr [esp + 0x20]
            jmp L00416a50
    L00416a36:
            fstp st(0)
            mov dword ptr [esp + 0x18], 0x3f800000
            mov dword ptr [esp + 0x1c], 0
            mov dword ptr [esp + 0x20], 0
    L00416a50:
            test dword ptr [esi + 0x12d0], 0x80000
            je L00416a83
            mov eax, dword ptr [esi + 8]
            fld dword ptr [esp + 0x18]
            fadd dword ptr [eax + 0x74]
            fstp dword ptr [eax + 0x74]
            mov eax, dword ptr [esi + 8]
            fld dword ptr [esp + 0x1c]
            fadd dword ptr [eax + 0x78]
            fstp dword ptr [eax + 0x78]
            mov eax, dword ptr [esi + 8]
            fld dword ptr [esp + 0x20]
            fadd dword ptr [eax + 0x7c]
            fstp dword ptr [eax + 0x7c]
    L00416a83:
            test dword ptr [esi + 0x12d0], 0x40000
            je L00416ab6
            mov eax, dword ptr [esi + 8]
            fld dword ptr [eax + 0x74]
            fsub dword ptr [esp + 0x18]
            fstp dword ptr [eax + 0x74]
            mov eax, dword ptr [esi + 8]
            fld dword ptr [eax + 0x78]
            fsub dword ptr [esp + 0x1c]
            fstp dword ptr [eax + 0x78]
            mov eax, dword ptr [esi + 8]
            fld dword ptr [eax + 0x7c]
            fsub dword ptr [esp + 0x20]
            fstp dword ptr [eax + 0x7c]
    L00416ab6:
            mov ecx, dword ptr [esi + 8]
            fld dword ptr [ecx + 0x1a8]
            fld dword ptr [ecx + 0x1ac]
            fld dword ptr [ecx + 0x1b0]
            fxch st(2)
            fst dword ptr [esp + 0x28]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0x28]
            fmul dword ptr [esp + 0x28]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            fsqrt
            fstp st(1)
            fcom dword ptr [gFloat_005895e8]
            fnstsw ax
            test ah, 0x41
            jne L00416b30
            fdivr qword ptr [gZero]
            fld dword ptr [ecx + 0x1a8]
            fmul st(0), st(1)
            fstp dword ptr [esp + 0x18]
            fld dword ptr [ecx + 0x1ac]
            fmul st(0), st(1)
            fstp dword ptr [esp + 0x1c]
            fld dword ptr [ecx + 0x1b0]
            fmul st(0), st(1)
            fstp dword ptr [esp + 0x20]
            fstp st(0)
            jmp L00416b4a
    L00416b30:
            fstp st(0)
            mov dword ptr [esp + 0x18], 0x3f800000
            mov dword ptr [esp + 0x1c], 0
            mov dword ptr [esp + 0x20], 0
    L00416b4a:
            test dword ptr [esi + 0x12d0], 0x20000
            je L00416b7a
            fld dword ptr [esp + 0x18]
            fadd dword ptr [ecx + 0x74]
            fstp dword ptr [ecx + 0x74]
            mov eax, dword ptr [esi + 8]
            fld dword ptr [esp + 0x1c]
            fadd dword ptr [eax + 0x78]
            fstp dword ptr [eax + 0x78]
            mov eax, dword ptr [esi + 8]
            fld dword ptr [esp + 0x20]
            fadd dword ptr [eax + 0x7c]
            fstp dword ptr [eax + 0x7c]
    L00416b7a:
            test dword ptr [esi + 0x12d0], 0x10000
            je L00416bad
            mov eax, dword ptr [esi + 8]
            fld dword ptr [eax + 0x74]
            fsub dword ptr [esp + 0x18]
            fstp dword ptr [eax + 0x74]
            mov eax, dword ptr [esi + 8]
            fld dword ptr [eax + 0x78]
            fsub dword ptr [esp + 0x1c]
            fstp dword ptr [eax + 0x78]
            mov eax, dword ptr [esi + 8]
            fld dword ptr [eax + 0x7c]
            fsub dword ptr [esp + 0x20]
            fstp dword ptr [eax + 0x7c]
    L00416bad:
            test dword ptr [esi + 0x12d0], 0x100000
            je L00416fc3
            mov edx, dword ptr [esi + 8]
            mov dword ptr [edx + 0x74], ebx
            mov eax, dword ptr [esi + 8]
            mov dword ptr [eax + 0x78], ebx
            mov ecx, dword ptr [esi + 8]
            mov dword ptr [ecx + 0x7c], ebx
            jmp L00416fc3
    L00416bd4:
            cmp esi, ebx
            je L00416fb7
            mov eax, dword ptr [esi + 0xc]
            cmp eax, 7
            jl L00416fb7
            mov ecx, dword ptr [gCar_flying]
            mov edi, dword ptr [esp + 0x28]
            cmp ecx, ebx
            je L00416c03
            cmp eax, 8
            jne L00416c03
            mov dword ptr [esi + 0x12b8], ebx
            jmp L00416c0b
    L00416c03:
            push edi
            mov ecx, esi
            call CalcEngineForce
    L00416c0b:
            mov ecx, esi
            push edi
            call CalcForce
            mov eax, dword ptr [esi + 8]
            mov ecx, dword ptr [esi + 0x10]
            fld dword ptr [eax + 0x6c]
            fld dword ptr [ecx + 0x48]
            fld dword ptr [eax + 0x68]
            fld dword ptr [ecx + 0x44]
            fld dword ptr [eax + 0x70]
            fxch st(3)
            fmulp st(4), st(0)
            mov eax, dword ptr [esi + 0x135c]
            fmulp st(1), st(0)
            cmp eax, ebx
            mov dword ptr [esp + 0xc], eax
            faddp st(2), st(0)
            fmul dword ptr [ecx + 0x4c]
            faddp st(1), st(0)
            fchs
            fmul qword ptr [gDouble_00589628]
            fstp dword ptr [esp + 0x10]
            jne L00416c57
            fld dword ptr [gFlyCarZero]
            jmp L00416c65
    L00416c57:
            fld dword ptr [esp + 0x10]
            fdiv dword ptr [esi + 0x1368]
            fidiv dword ptr [esp + 0xc]
    L00416c65:
            fcom dword ptr [gFlyCarZero]
            fstp dword ptr [esi + 0x1344]
            fnstsw ax
            test ah, 1
            je L00416c84
            mov dword ptr [esi + 0x1344], ebx
            mov dword ptr [esi + 0x135c], ebx
    L00416c84:
            mov eax, dword ptr [esi + 0x12e8]
            mov edx, 0x40000
            cmp eax, ebx
            je L00416caf
            mov ecx, dword ptr [esi + 0x11f8]
            and ecx, 2
            inc ecx
            jne L00416cab
            cmp dword ptr [esi + 0x135c], ebx
            jne L00416e2c
    L00416cab:
            cmp eax, ebx
            jne L00416cc1
    L00416caf:
            fld dword ptr [esi + 0x12bc]
            fmul dword ptr [esi + 0x136c]
            fst dword ptr [esp + 0xc]
            jmp L00416ce5
    L00416cc1:
            fild dword ptr [esi + 0x135c]
            fld dword ptr [esi + 0x12bc]
            fmul dword ptr [esi + 0x136c]
            fxch st(1)
            fmul dword ptr [esi + 0x12b8]
            fxch st(1)
            fstp dword ptr [esp + 0xc]
            fsubr dword ptr [esp + 0xc]
    L00416ce5:
            mov ecx, dword ptr [esi + 0x135c]
            cmp ecx, ebx
            jne L00416d55
            fstp st(0)
            fld dword ptr [esi + 0x1340]
            fcomp dword ptr [gF1000]
            fnstsw ax
            test ah, 0x41
            jne L00416d4f
            mov eax, dword ptr [esi + 0x12d0]
            test eax, 0x100000
            jne L00416d4f
            test eax, edx
            jne L00416d1d
            cmp dword ptr [esi + 0x12dc], ebx
            jle L00416d4f
    L00416d1d:
            cmp dword ptr [gCountdown], ebx
            jne L00416d4f
            fld dword ptr [esp + 0x10]
            fdiv dword ptr [esi + 0x1368]
            and eax, 0x1000000
            neg eax
            sbb eax, eax
            and al, 0xfe
            inc eax
            mov dword ptr [esp + 0x14], eax
            mov dword ptr [esi + 0x135c], eax
            fidiv dword ptr [esp + 0x14]
            fstp dword ptr [esi + 0x1344]
    L00416d4f:
            fld dword ptr [esp + 0xc]
            jmp L00416d9c
    L00416d55:
            cmp ecx, 2
            jge L00416d9c
            test dword ptr [esi + 0x12d0], 0x80000
            jne L00416d6e
            cmp dword ptr [esi + 0x12e0], ebx
            jle L00416d9c
    L00416d6e:
            fld dword ptr [esp + 0x10]
            fabs
            fcomp dword ptr [gOne]
            fnstsw ax
            test ah, 1
            je L00416d9c
            fld dword ptr [esi + 0x1340]
            fcomp dword ptr [gF1000]
            fnstsw ax
            test ah, 0x41
            jne L00416d9c
            neg ecx
            mov dword ptr [esi + 0x135c], ecx
    L00416d9c:
            fld st(0)
            fdiv dword ptr [esi + 0x136c]
            cmp dword ptr [esi + 0x12c4], ebx
            fmul dword ptr [esp + 0x28]
            fld dword ptr [esi + 0x1340]
            fxch st(1)
            fmul qword ptr [gMatchDouble_005896c0]
            fsubp st(1), st(0)
            fst dword ptr [esp + 0x28]
            fstp dword ptr [esi + 0x1340]
            je L00416e11
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x41
            jne L00416e13
            fld dword ptr [esp + 0x28]
            fcomp dword ptr [esi + 0x1344]
            fnstsw ax
            test ah, 0x41
            jne L00416e13
            cmp dword ptr [esi + 0x135c], ebx
            je L00416e13
            fld dword ptr [esi + 0x1344]
            fcomp dword ptr [gF1000]
            fnstsw ax
            test ah, 0x41
            jne L00416e13
            mov eax, dword ptr [esi + 0x1344]
            mov dword ptr [esi + 0x1340], eax
            jmp L00416e13
    L00416e11:
            fstp st(0)
    L00416e13:
            fld dword ptr [esi + 0x1340]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x41
            je L00416e2c
            mov dword ptr [esi + 0x1340], ebx
    L00416e2c:
            mov ecx, dword ptr [esi + 0x11f8]
            and ecx, 2
            jne L00416e93
    L00416e37:
            fld dword ptr [esi + 0x1344]
            fcomp dword ptr [gMatchFloat_005896c8]
            fnstsw ax
            test ah, 0x41
            jne L00416e93
            mov eax, dword ptr [esi + 0x135c]
            mov edi, dword ptr [esi + 0x1364]
            cmp eax, edi
            mov dword ptr [esp + 0xc], eax
            jge L00416e93
            cmp eax, ebx
            jle L00416e93
            cmp dword ptr [esi + 0x1360], ebx
            jne L00416e93
            fild dword ptr [esp + 0xc]
            inc eax
            cmp ecx, ebx
            mov dword ptr [esp + 0x28], eax
            mov dword ptr [esi + 0x135c], eax
            fild dword ptr [esp + 0x28]
            fxch st(1)
            fmul dword ptr [esi + 0x1344]
            fxch st(1)
            fdivp st(1), st(0)
            fstp dword ptr [esi + 0x1344]
            je L00416e37
    L00416e93:
            mov eax, dword ptr [esi + 0x135c]
            mov ecx, 1
            cmp eax, ecx
            jle L00416ef0
    L00416ea2:
            fld dword ptr [esi + 0x1344]
            fcomp dword ptr [gMatchFloat_005896cc]
            fnstsw ax
            test ah, 1
            je L00416ef0
            cmp dword ptr [esi + 0x1360], ebx
            jne L00416ef0
            mov eax, dword ptr [esi + 0x135c]
            mov dword ptr [esp + 0xc], eax
            dec eax
            fild dword ptr [esp + 0xc]
            mov dword ptr [esp + 0x28], eax
            cmp eax, ecx
            fild dword ptr [esp + 0x28]
            fxch st(1)
            fmul dword ptr [esi + 0x1344]
            fxch st(1)
            mov dword ptr [esi + 0x135c], eax
            fdivp st(1), st(0)
            fstp dword ptr [esi + 0x1344]
            jg L00416ea2
    L00416ef0:
            fld dword ptr [esi + 0x1340]
            fcomp dword ptr [gFloat_005896d0]
            fnstsw ax
            test ah, 1
            je L00416f3c
            fld dword ptr [esi + 0x1344]
            fcomp dword ptr [gFloat_005896d0]
            fnstsw ax
            test ah, 1
            je L00416f3c
            cmp dword ptr [esi + 0x135c], ecx
            jg L00416f3c
            test dword ptr [esi + 0x12d0], edx
            jne L00416f3c
            cmp dword ptr [esi + 0x12dc], ebx
            jg L00416f3c
            cmp dword ptr [esi + 0x1360], ebx
            jne L00416f44
            mov dword ptr [esi + 0x135c], ebx
    L00416f3c:
            cmp dword ptr [esi + 0x1360], ebx
            je L00416f8c
    L00416f44:
            fld dword ptr [esi + 0x1340]
            fcomp dword ptr [gMatchFloat_005896c8]
            fnstsw ax
            test ah, 1
            je L00416f8c
            fld dword ptr [esi + 0x1340]
            fcomp dword ptr [gFloat_005896d0]
            fnstsw ax
            test ah, 0x41
            jne L00416f8c
            cmp dword ptr [esi + 0x135c], 2
            jl L00416f86
            fld dword ptr [esi + 0x1340]
            fcomp dword ptr [gMatchFloat_005896cc]
            fnstsw ax
            test ah, 1
            jne L00416f8c
    L00416f86:
            mov dword ptr [esi + 0x1360], ebx
    L00416f8c:
            fld dword ptr [esi + 0x1340]
            fcomp dword ptr [gMatchFloat_005896c8]
            fnstsw ax
            test ah, 1
            jne L00416fc3
            test dword ptr [esi + 0x12d0], edx
            jne L00416faf
            cmp dword ptr [esi + 0x12dc], ebx
            jle L00416fc3
    L00416faf:
            mov dword ptr [esi + 0x1360], ebx
            jmp L00416fc3
    L00416fb7:
            mov ecx, dword ptr [esp + 0x28]
            push ecx
            mov ecx, esi
            call CalcForce
    L00416fc3:
            mov eax, dword ptr [esi + 0x10]
            fld dword ptr [eax + 0x50]
            fmul dword ptr [gFloat_005896d4]
            fstp dword ptr [eax + 0x50]
            mov eax, dword ptr [esi + 0x10]
            fld dword ptr [eax + 0x54]
            fmul dword ptr [gFloat_005896d4]
            fstp dword ptr [eax + 0x54]
            mov eax, dword ptr [esi + 0x10]
            fld dword ptr [eax + 0x58]
            fmul dword ptr [gFloat_005896d4]
            fstp dword ptr [eax + 0x58]
            mov eax, dword ptr [esi + 8]
            lea edx, [eax + 0x8c]
            add eax, 0x14
            push edx
            push eax
            lea eax, [esi + 0x4c]
            push eax
            call BrMatrix34ApplyP
            add esp, 0xc
            xor edi, edi
    L0041700c:
            mov edx, edi
            mov ecx, esi
            call SkidMark
            inc edi
            cmp edi, 4
            jl L0041700c
    L0041701b:
            pop edi
            pop esi
            pop ebx
            add esp, 0x18
            ret 4
            nop
            nop
            nop
            nop
            nop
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
#endif

#undef C2_MOVE_AND_COLLIDE_CAR_BODY

// GLOBAL: CARMA2_HW 0x00661678
br_vector3 gUp_vector__car = { { 0.f, 1.f, 0.f } };

void C2_HOOK_FASTCALL ApplyNonCarTumble(tPhysics_object* pObject, br_vector3* pV, br_scalar pTumbleFactor, br_scalar pTumbleThreshold);

#ifdef C2_ASM_MoveNonCar
#include <stddef.h>
_Static_assert(offsetof(tNon_car_spec, collision_info) == 8 && offsetof(tNon_car_spec, actor) == 16 && offsetof(tNon_car_spec, pos) == 76 && offsetof(tNon_car_spec, free_mass) == 0xcc && offsetof(tNon_car_spec, tumble_factor) == 0xdc && offsetof(tNon_car_spec, tumble_threshold) == 0xe0 && offsetof(tNon_car_spec, I_over_M) == 0xe4 && offsetof(tNon_car_spec, field_0xf0) == 0xf0 && offsetof(tNon_car_spec, translation_parameters) == 0xf4 && offsetof(tNon_car_spec, field_0xf8) == 0xf8 && offsetof(tNon_car_spec, number_of_pushes) == 0xfd && offsetof(tNon_car_spec, flags) == 0x100 && offsetof(tPhysics_object, M) == 4 && offsetof(tPhysics_object, I) == 8 && offsetof(tPhysics_object, field_0x54) == 0x54 && offsetof(tPhysics_object, v) == 104 && offsetof(tPhysics_object, omega) == 116 && offsetof(tPhysics_object, transform_matrix) == 0x8c && offsetof(tPhysics_object, disable_move_rotate) == 0xec && offsetof(tPhysics_object, field_0xed) == 0xed && offsetof(tPhysics_object, physics_joint2) == 0x18c && offsetof(tPhysics_object, velocity_car_space) == 0x1a8 && offsetof(tPhysics_object, field_0x1b4) == 0x1b4 && offsetof(tPhysics_object, rotate_omega) == 0x1c0 && offsetof(tPhysics_object, field183_0x1d8) == 0x1d8 && offsetof(tPhysics_object, collision_flag) == 0x1dd && offsetof(tPhysics_object, flags_0x238) == 0x238 && offsetof(tPhysics_object, owner) == 0x23c && offsetof(tPhysics_object, last_special_volume) == 0x258 && offsetof(tSpecial_volume, gravity_multiplier) == 0x88 && offsetof(tSpecial_volume, viscosity_multiplier) == 0x8c && offsetof(br_actor, identifier) == 20 && offsetof(tPhysics_joint, hinge_axis) == 56 && eNet_mode_client == 3, "MoveNonCar offsets");
#endif
#ifndef C2_ASM_MoveNonCar /* sh4/car.S */
// FUNCTION: CARMA2_HW 0x00418250
void C2_NAKED C2_HOOK_FASTCALL MoveNonCar(tNon_car_spec* pNon_car, br_scalar pDt) {
#ifndef CARPOCALYPSE2_MATCHING
    tPhysics_object* pObject;
    tSpecial_volume* last_special_volume;
    tJoint_translation_params* translation_parameters;
    br_vector3 drag_vector;
    br_vector3 projected_axis;
    br_scalar drag;
    br_scalar k;
    br_scalar tumble;
    br_scalar speed;
    br_scalar along;
    br_scalar acceleration;
    br_scalar scale;
    br_scalar gravity;

    last_special_volume = pNon_car->collision_info->last_special_volume;
    pNon_car->flags |= 0x100000;
    if (gCar_flying && gCar_to_view == (tCar_spec*)pNon_car) {
        return;
    }
    if (pNon_car->actor->identifier[3] != '!') {
        pNon_car->actor->identifier[3] = '&';
        if (pNon_car->collision_info->physics_joint2 == NULL) {
            pNon_car->collision_info->actor->identifier[3] = '!';
            pNon_car->collision_info->omega.v[0] = 0.f;
            pNon_car->collision_info->omega.v[1] = 0.f;
            pNon_car->collision_info->omega.v[2] = 0.f;
            pNon_car->collision_info->v.v[0] = 0.f;
            pNon_car->collision_info->v.v[1] = 0.f;
            pNon_car->collision_info->v.v[2] = 0.f;
            pNon_car->collision_info->M = pNon_car->free_mass;
            pNon_car->collision_info->field_0xed = 1;
            pNon_car->collision_info->I.v[0] = pNon_car->I_over_M.v[0] * pNon_car->collision_info->M;
            pNon_car->collision_info->I.v[1] = pNon_car->I_over_M.v[1] * pNon_car->collision_info->M;
            pNon_car->collision_info->I.v[2] = pNon_car->I_over_M.v[2] * pNon_car->collision_info->M;
            if (pNon_car->collision_info->field183_0x1d8 != NULL
                && pNon_car->collision_info->field183_0x1d8->owner != NULL
                && pNon_car->collision_info->field183_0x1d8->flags_0x238 == 1
                && pNon_car->collision_info->field183_0x1d8->owner != pNon_car) {
                PushObject(pNon_car->collision_info, &pNon_car->pos, &pNon_car->collision_info->v, &gUp_vector__car);
            }
        } else {
            BrVector3SetFloat(&pNon_car->collision_info->v, 0.f, 0.f, 0.f);
            BrVector3SetFloat(&pNon_car->collision_info->omega, 0.f, 0.f, 0.f);
            BrVector3SetFloat(&pNon_car->collision_info->rotate_omega, 0.f, 0.f, 0.f);
            pNon_car->collision_info->disable_move_rotate = 1;
        }
    }
    if (pNon_car->actor->identifier[3] != '!') {
        return;
    }
    if (last_special_volume != NULL) {
        gravity = pDt * 10.f;
        gravity *= last_special_volume->gravity_multiplier;
        gravity *= 0.144928;
    } else {
        gravity = pDt * 1.44928;
    }
    pNon_car->collision_info->field_0x54.v[0] = 0.f;
    pNon_car->collision_info->field_0x54.v[1] = -gravity;
    pNon_car->collision_info->field_0x54.v[2] = 0.f;
    pNon_car->collision_info->v.v[1] -= gravity;
    speed = BrVector3Length(&pNon_car->collision_info->v) * 6.9;
    if (last_special_volume != NULL) {
        speed *= last_special_volume->viscosity_multiplier;
    }
    drag = pDt * 0.0005f;
    speed *= drag;
    k = speed / pNon_car->collision_info->M;
    drag_vector.v[0] = k * pNon_car->collision_info->v.v[0];
    drag_vector.v[1] = k * pNon_car->collision_info->v.v[1];
    drag_vector.v[2] = k * pNon_car->collision_info->v.v[2];
    DRVector3Diminish(&pNon_car->collision_info->v, &drag_vector);
    speed = BrVector3Length(&pNon_car->collision_info->omega) * 6.9;
    if (last_special_volume != NULL) {
        speed *= last_special_volume->viscosity_multiplier;
    }
    speed *= drag;
    k = speed;
    drag_vector.v[0] = k * pNon_car->collision_info->omega.v[0];
    drag_vector.v[1] = k * pNon_car->collision_info->omega.v[1];
    drag_vector.v[2] = k * pNon_car->collision_info->omega.v[2];
    ApplyWaterOmegaBrake(pNon_car->collision_info, &drag_vector);
    tumble = pNon_car->tumble_factor;
    if (tumble != 0.f) {
        ApplyNonCarTumble(pNon_car->collision_info, &pNon_car->collision_info->v, tumble, pNon_car->tumble_threshold);
    }
    if ((pNon_car->flags & 0x10000) == 0) {
        return;
    }
    BrMatrix34ApplyV(&projected_axis, &pNon_car->field_0xf0->hinge_axis, &pNon_car->collision_info->transform_matrix);
    pObject = pNon_car->collision_info;
    translation_parameters = pNon_car->translation_parameters;
    along = BrVector3Dot(&pObject->velocity_car_space, &pNon_car->field_0xf0->hinge_axis);
    speed = along - (BrVector3Dot(&pObject->field_0x1b4, &projected_axis) + translation_parameters->forward_resistance);
    acceleration = 0.f;
    scale = translation_parameters->forward_resistance;
    if ((pNon_car->flags & 0x20000) != 0
        && (pObject->collision_flag & 2) != 0
        && (pNon_car->flags & 0xff) == 0
        && (pNon_car->flags & 0xff00) == 0
        && pNon_car->field_0xf8 == 0
        && gNet_mode != eNet_mode_client) {
        pNon_car->flags = (pNon_car->flags & 1) | 1;
    }
    if ((pNon_car->flags & 0xff) != 0) {
        goto forward;
    }
    if (pObject->disable_move_rotate == 0 && pNon_car->field_0xf8 != 0) {
        goto forward;
    }
    if ((pNon_car->flags & 0xff00) != 0) {
        goto reverse;
    }
    if (pObject->disable_move_rotate != 0 || pNon_car->field_0xf8 != 0) {
        goto apply;
    }
reverse:
    acceleration = -translation_parameters->reverse_acceleration * 0.057971;
    scale = translation_parameters->reverse_resistance;
    if (speed <= 0.05) {
        goto apply;
    }
    if (along <= -0.005) {
        goto apply;
    }
    if ((pNon_car->flags >> 8) < pNon_car->number_of_pushes && (pObject->collision_flag & 2) != 0) {
        pNon_car->flags = (pNon_car->flags & ~0xff00) | 0x100;
        goto apply;
    }
    pNon_car->flags = pNon_car->flags & ~0xff00;
    pObject->disable_move_rotate = 1;
    BrVector3SetFloat(&pObject->v, 0.f, 0.f, 0.f);
    BrVector3SetFloat(&pObject->omega, 0.f, 0.f, 0.f);
    acceleration = 0.f;
    goto apply;
forward:
    acceleration = translation_parameters->forward_acceleration * 0.057971;
    if (speed >= -0.05) {
        goto apply;
    }
    if (along >= 0.005) {
        goto apply;
    }
    if (pNon_car->field_0xf8 == 0 || (pNon_car->flags & 0xff) == 1) {
        pNon_car->field_0xf8 = GetRaceTime() + translation_parameters->pause_at_top;
    }
    if ((pNon_car->flags & 0xff) < pNon_car->number_of_pushes && (pObject->collision_flag & 2) != 0) {
        if ((pNon_car->flags & 0xff) == 0) {
            goto apply;
        }
        pNon_car->flags = (pNon_car->flags & ~0xff) | ((pNon_car->flags + 1) & 0xff);
        goto apply;
    }
    pNon_car->flags = pNon_car->flags & ~0xff;
    pObject->disable_move_rotate = 1;
    BrVector3SetFloat(&pObject->v, 0.f, 0.f, 0.f);
    BrVector3SetFloat(&pObject->omega, 0.f, 0.f, 0.f);
    acceleration = 0.f;
apply:
    pObject->v.v[0] = pObject->v.v[0] + pNon_car->field_0xf0->hinge_axis.v[0] * acceleration;
    pObject->v.v[1] = pObject->v.v[1] + pNon_car->field_0xf0->hinge_axis.v[1] * acceleration;
    pObject->v.v[2] = pObject->v.v[2] + pNon_car->field_0xf0->hinge_axis.v[2] * acceleration;
    pObject->v.v[0] = pObject->v.v[0] * scale;
    pObject->v.v[1] = pObject->v.v[1] * scale;
    pObject->v.v[2] = pObject->v.v[2] * scale;
#else
    __asm {
            sub esp, 0x20
            push ebx
            push ebp
            push esi
            mov esi, ecx
            push edi
            xor ebx, ebx
            mov eax, dword ptr [esi + 8]
            mov ecx, dword ptr [esi + 0x100]
            or ecx, 0x100000
            mov edi, dword ptr [eax + 0x258]
            mov dword ptr [esi + 0x100], ecx
            cmp dword ptr [gCar_flying], ebx
            je L0041828a
            cmp dword ptr [gCar_to_view], esi
            je L00418843
    L0041828a:
            mov ecx, dword ptr [esi + 0x10]
            mov eax, dword ptr [ecx + 0x14]
            cmp byte ptr [eax + 3], 0x21
            je L00418394
            mov byte ptr [eax + 3], 0x26
            mov eax, dword ptr [esi + 8]
            cmp dword ptr [eax + 0x18c], ebx
            jne L00418354
            mov edx, dword ptr [eax]
            mov eax, dword ptr [edx + 0x14]
            mov byte ptr [eax + 3], 0x21
            mov ecx, dword ptr [esi + 8]
            mov dword ptr [ecx + 0x74], ebx
            mov edx, dword ptr [esi + 8]
            mov dword ptr [edx + 0x78], ebx
            mov eax, dword ptr [esi + 8]
            mov dword ptr [eax + 0x7c], ebx
            mov ecx, dword ptr [esi + 8]
            mov dword ptr [ecx + 0x68], ebx
            mov edx, dword ptr [esi + 8]
            mov dword ptr [edx + 0x6c], ebx
            mov eax, dword ptr [esi + 8]
            mov dword ptr [eax + 0x70], ebx
            mov ecx, dword ptr [esi + 8]
            mov edx, dword ptr [esi + 0xcc]
            mov dword ptr [ecx + 4], edx
            mov eax, dword ptr [esi + 8]
            mov byte ptr [eax + 0xed], 1
            mov eax, dword ptr [esi + 8]
            fld dword ptr [esi + 0xe4]
            fmul dword ptr [eax + 4]
            fstp dword ptr [eax + 8]
            mov eax, dword ptr [esi + 8]
            fld dword ptr [esi + 0xe8]
            fmul dword ptr [eax + 4]
            fstp dword ptr [eax + 0xc]
            mov eax, dword ptr [esi + 8]
            fld dword ptr [esi + 0xec]
            fmul dword ptr [eax + 4]
            fstp dword ptr [eax + 0x10]
            mov ecx, dword ptr [esi + 8]
            mov eax, dword ptr [ecx + 0x1d8]
            cmp eax, ebx
            je L00418394
            mov edx, dword ptr [eax + 0x23c]
            cmp edx, ebx
            je L00418394
            cmp byte ptr [eax + 0x238], 1
            jne L00418394
            cmp edx, esi
            je L00418394
            lea edx, [ecx + 0x68]
            push offset gVector3_00661678
            push edx
            lea edx, [esi + 0x4c]
            call PushObject
            jmp L00418394
    L00418354:
            push ebx
            push ebx
            add eax, 0x68
            push ebx
            push eax
            call BrVector3SetFloat
            mov eax, dword ptr [esi + 8]
            add esp, 0x10
            add eax, 0x74
            push ebx
            push ebx
            push ebx
            push eax
            call BrVector3SetFloat
            mov ecx, dword ptr [esi + 8]
            add esp, 0x10
            add ecx, 0x1c0
            push ebx
            push ebx
            push ebx
            push ecx
            call BrVector3SetFloat
            mov edx, dword ptr [esi + 8]
            add esp, 0x10
            mov byte ptr [edx + 0xec], 1
    L00418394:
            mov eax, dword ptr [esi + 0x10]
            mov ecx, dword ptr [eax + 0x14]
            cmp byte ptr [ecx + 3], 0x21
            jne L00418843
            cmp edi, ebx
            je L004183c0
            fld dword ptr [esp + 0x34]
            fmul dword ptr [gFlyCarAccelerationRate2]
            fmul dword ptr [edi + 0x88]
            fmul qword ptr [gDouble_00589688]
            jmp L004183ca
    L004183c0:
            fld dword ptr [esp + 0x34]
            fmul qword ptr [gDouble_00589790]
    L004183ca:
            mov edx, dword ptr [esi + 8]
            cmp edi, ebx
            fld st(0)
            mov dword ptr [edx + 0x54], ebx
            mov eax, dword ptr [esi + 8]
            fchs
            fstp dword ptr [eax + 0x58]
            mov ecx, dword ptr [esi + 8]
            mov dword ptr [ecx + 0x5c], ebx
            mov eax, dword ptr [esi + 8]
            fld dword ptr [eax + 0x6c]
            fsub st(0), st(1)
            fstp dword ptr [eax + 0x6c]
            mov eax, dword ptr [esi + 8]
            fstp st(0)
            fld dword ptr [eax + 0x68]
            fld dword ptr [eax + 0x6c]
            fld dword ptr [eax + 0x70]
            fxch st(2)
            fst dword ptr [esp + 0x14]
            lea ecx, [eax + 0x68]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x14]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            fsqrt
            fstp st(1)
            fmul qword ptr [gDouble_00589628]
            je L00418436
            fmul dword ptr [edi + 0x8c]
    L00418436:
            fld dword ptr [esp + 0x34]
            fmul dword ptr [gFloat_0058969c]
            lea edx, [esp + 0x18]
            fstp dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x14]
            _emit 0xd9
        _emit 0x01
            fxch st(1)
            fdiv dword ptr [eax + 4]
            fxch st(1)
            fmul st(0), st(1)
            fstp dword ptr [esp + 0x18]
            fld dword ptr [eax + 0x6c]
            fmul st(0), st(1)
            fstp dword ptr [esp + 0x1c]
            fld dword ptr [eax + 0x70]
            fmul st(0), st(1)
            fstp dword ptr [esp + 0x20]
            fstp st(0)
            call DRVector3Diminish
            mov ecx, dword ptr [esi + 8]
            cmp edi, ebx
            fld dword ptr [ecx + 0x74]
            fld dword ptr [ecx + 0x78]
            fld dword ptr [ecx + 0x7c]
            fxch st(2)
            fst dword ptr [esp + 0x34]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x34]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0x34]
            fmul dword ptr [esp + 0x34]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            fsqrt
            fstp st(1)
            je L004184b4
            fmul dword ptr [edi + 0x8c]
    L004184b4:
            fmul dword ptr [esp + 0x14]
            fld dword ptr [ecx + 0x74]
            fmul st(0), st(1)
            lea edx, [esp + 0x18]
            fstp dword ptr [esp + 0x18]
            fld dword ptr [ecx + 0x78]
            fmul st(0), st(1)
            fstp dword ptr [esp + 0x1c]
            fld dword ptr [ecx + 0x7c]
            fmul st(0), st(1)
            fstp dword ptr [esp + 0x20]
            fstp st(0)
            call ApplyWaterOmegaBrake
            fld dword ptr [esi + 0xdc]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x40
            jne L00418510
            mov ecx, dword ptr [esi + 8]
            fld dword ptr [esi + 0xe0]
            push ecx
            lea edx, [ecx + 0x68]
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            fld dword ptr [esi + 0xdc]
            push ecx
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            call ApplyNonCarTumble
    L00418510:
            test dword ptr [esi + 0x100], 0x10000
            je L00418843
            mov edx, dword ptr [esi + 8]
            mov eax, dword ptr [esi + 0xf0]
            add edx, 0x8c
            add eax, 0x38
            push edx
            lea ecx, [esp + 0x28]
            push eax
            push ecx
            call BrMatrix34ApplyV
            mov edi, dword ptr [esi + 8]
            mov eax, dword ptr [esi + 0xf0]
            mov ebp, dword ptr [esi + 0xf4]
            add esp, 0xc
            fld dword ptr [edi + 0x1b0]
            fld dword ptr [eax + 0x40]
            fld dword ptr [edi + 0x1a8]
            fld dword ptr [eax + 0x38]
            fld dword ptr [edi + 0x1b8]
            fld dword ptr [edi + 0x1bc]
            fxch st(4)
            fmulp st(5), st(0)
            fld dword ptr [edi + 0x1ac]
            fxch st(2)
            fmulp st(3), st(0)
            fxch st(2)
            faddp st(4), st(0)
            fld dword ptr [eax + 0x3c]
            fld dword ptr [edi + 0x1b4]
            fxch st(1)
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(4), st(0)
            fld dword ptr [gFlyCarZero]
            fxch st(4)
            fstp dword ptr [esp + 0x14]
            fxch st(1)
            fmul dword ptr [esp + 0x28]
            fxch st(2)
            fmul dword ptr [esp + 0x2c]
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [ebp + 8]
            fxch st(1)
            faddp st(2), st(0)
            fxch st(2)
            fstp dword ptr [esp + 0x34]
            mov eax, dword ptr [esi + 0x100]
            fsubr dword ptr [esp + 0x14]
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            test eax, 0x20000
            je L00418604
            test byte ptr [edi + 0x1dd], 2
            je L00418604
            cmp al, bl
            jne L00418604
            test ah, 0xff
            jne L00418604
            cmp dword ptr [esi + 0xf8], ebx
            jne L00418604
            cmp dword ptr [gNet_mode], 3
            je L00418604
            and al, 1
            or al, 1
            mov dword ptr [esi + 0x100], eax
    L00418604:
            mov ecx, dword ptr [esi + 0x100]
            mov edx, ecx
            and edx, 0xff
            jne L00418703
            mov al, byte ptr [edi + 0xec]
            cmp al, bl
            jne L0041862e
            cmp dword ptr [esi + 0xf8], ebx
            jne L00418703
    L0041862e:
            test ch, 0xff
            jne L00418647
            cmp al, bl
            jne L004187d8
            cmp dword ptr [esi + 0xf8], ebx
            jne L004187d8
    L00418647:
            fld dword ptr [ebp + 4]
            fmul qword ptr [gDouble_00589798]
            fxch st(1)
            fcomp qword ptr [gDouble_00589738]
            fld dword ptr [ebp + 0xc]
            fxch st(1)
            fchs
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            fnstsw ax
            fstp dword ptr [esp + 0x34]
            test ah, 0x41
            jne L004187da
            fld dword ptr [esp + 0x14]
            fcomp qword ptr [gDouble_005897a0]
            fnstsw ax
            test ah, 0x41
            jne L004187da
            xor edx, edx
            xor eax, eax
            mov dl, byte ptr [esi + 0xfd]
            mov al, ch
            cmp eax, edx
            jae L004186c2
            test byte ptr [edi + 0x1dd], 2
            je L004186c2
            mov edx, ecx
            and dl, 0
            add edx, 0x100
            xor edx, ecx
            and edx, 0xff00
            xor edx, ecx
            mov dword ptr [esi + 0x100], edx
            jmp L004187da
    L004186c2:
            and ch, 0
            push ebx
            mov dword ptr [esi + 0x100], ecx
            mov byte ptr [edi + 0xec], 1
            mov eax, dword ptr [esi + 8]
            push ebx
            add eax, 0x68
            push ebx
            push eax
            call BrVector3SetFloat
            mov ecx, dword ptr [esi + 8]
            add esp, 0x10
            add ecx, 0x74
            push ebx
            push ebx
            push ebx
            push ecx
            call BrVector3SetFloat
            add esp, 0x10
            mov dword ptr [esp + 0x34], 0
            jmp L004187da
    L00418703:
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            fmul qword ptr [gDouble_00589798]
            fxch st(1)
            fcomp qword ptr [gDouble_005897a8]
            fnstsw ax
            fstp dword ptr [esp + 0x34]
            test ah, 1
            je L004187da
            fld dword ptr [esp + 0x14]
            fcomp qword ptr [gDouble_005897b0]
            fnstsw ax
            test ah, 1
            je L004187da
            cmp dword ptr [esi + 0xf8], ebx
            je L00418745
            cmp edx, 1
            jne L00418759
    L00418745:
            call GetRaceTime
            mov edx, dword ptr [esi + 0xf4]
            add eax, dword ptr [edx + 0x10]
            mov dword ptr [esi + 0xf8], eax
    L00418759:
            mov eax, dword ptr [esi + 0x100]
            xor edx, edx
            mov dl, byte ptr [esi + 0xfd]
            mov ecx, eax
            and ecx, 0xff
            cmp ecx, edx
            jae L00418798
            mov edx, dword ptr [esi + 8]
            test byte ptr [edx + 0x1dd], 2
            je L00418798
            cmp ecx, ebx
            je L004187da
            lea ecx, [eax + 1]
            xor ecx, eax
            and ecx, 0xff
            xor ecx, eax
            mov dword ptr [esi + 0x100], ecx
            jmp L004187da
    L00418798:
            mov edx, dword ptr [esi + 8]
            and al, 0
            mov dword ptr [esi + 0x100], eax
            push ebx
            mov byte ptr [edx + 0xec], 1
            mov eax, dword ptr [esi + 8]
            push ebx
            add eax, 0x68
            push ebx
            push eax
            call BrVector3SetFloat
            mov ecx, dword ptr [esi + 8]
            add esp, 0x10
            add ecx, 0x74
            push ebx
            push ebx
            push ebx
            push ecx
            call BrVector3SetFloat
            add esp, 0x10
            mov dword ptr [esp + 0x34], 0
            jmp L004187da
    L004187d8:
            fstp st(0)
    L004187da:
            mov edx, dword ptr [esi + 0xf0]
            mov eax, dword ptr [esi + 8]
            fld dword ptr [edx + 0x38]
            fmul dword ptr [esp + 0x34]
            fadd dword ptr [eax + 0x68]
            fstp dword ptr [eax + 0x68]
            mov ecx, dword ptr [esi + 0xf0]
            mov eax, dword ptr [esi + 8]
            fld dword ptr [ecx + 0x3c]
            fmul dword ptr [esp + 0x34]
            fadd dword ptr [eax + 0x6c]
            fstp dword ptr [eax + 0x6c]
            mov edx, dword ptr [esi + 0xf0]
            mov eax, dword ptr [esi + 8]
            fld dword ptr [edx + 0x40]
            fmul dword ptr [esp + 0x34]
            fadd dword ptr [eax + 0x70]
            fstp dword ptr [eax + 0x70]
            mov eax, dword ptr [esi + 8]
            fld dword ptr [eax + 0x68]
            fmul dword ptr [esp + 0x10]
            fstp dword ptr [eax + 0x68]
            mov eax, dword ptr [esi + 8]
            fld dword ptr [eax + 0x6c]
            fmul dword ptr [esp + 0x10]
            fstp dword ptr [eax + 0x6c]
            mov esi, dword ptr [esi + 8]
            fld dword ptr [esi + 0x70]
            fmul dword ptr [esp + 0x10]
            fstp dword ptr [esi + 0x70]
    L00418843:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x20
            ret 4
            nop
            nop
            nop
    }
#endif
}
#endif

// FUNCTION: CARMA2_HW 0x00417030
void C2_HOOK_FASTCALL MoveAndCollideNonCar(tNon_car_spec* pNon_car, br_scalar pDt) {
    if (pNon_car->collision_info->water_d != 10000.0f) {
        TestAutoSpecialVolume(pNon_car->collision_info);
    }
    MungeSpecialVolume(pNon_car->collision_info);
    if (pNon_car->dt >= gFlyCarZero) {
        pDt = pNon_car->dt;
    }
    MoveNonCar(pNon_car, pDt);
    BrMatrix34ApplyP(&pNon_car->pos, &pNon_car->centre_of_mass_world_scale, &pNon_car->actor->t.t.mat);
    {
        br_scalar pos_x = pNon_car->pos.v[0];
        br_scalar pos_y = pNon_car->pos.v[1];
        br_scalar pos_z = pNon_car->pos.v[2];

        pNon_car->pos.v[0] = pos_x * gFloat_005896d4;
        pNon_car->pos.v[1] = pos_y * gFloat_005896d4;
        pNon_car->pos.v[2] = pos_z * gFloat_005896d4;
    }
}

// FUNCTION: CARMA2_HW 0x004c2060
void C2_HOOK_FASTCALL GetFacesInBox(tPhysics_object* pCollision, tWorld_callbacks* pWorld_callbacks) {
    tBounds bnds;
    br_bounds xformed_bounds;
    br_bounds tmp_bounds;
    br_vector3 vel;
    br_matrix34 mat1;
    br_matrix34 mat2;
    br_matrix34 mat3;
    br_matrix34 mat4;
    int i;
    int flags;

    if (pCollision->flags & 0x40) {
        pCollision->box_face_start = pCollision->box_face_end;
        return;
    }
    if ((pCollision->flags & 0x2) && pCollision->parent != NULL) {
        pCollision->box_face_start = pCollision->parent->box_face_start;
        pCollision->box_face_end = pCollision->parent->box_face_end;
        pCollision->box_face_ref = pCollision->parent->box_face_ref;
        return;
    }
    if (pCollision->flags & 0x1) {
        if (pCollision->box_face_ref == gFace_num__car
                || (pCollision->box_face_ref == gFace_num__car - 1
                    && pCollision->box_face_start > gFace_count)) {
            if (pCollision->field_0x10c.min.v[0] > pCollision->field_0x124.min.v[0]
                    && pCollision->field_0x10c.min.v[1] > pCollision->field_0x124.min.v[1]
                    && pCollision->field_0x10c.min.v[2] > pCollision->field_0x124.min.v[2]
                    && pCollision->field_0x10c.max.v[0] < pCollision->field_0x124.max.v[0]
                    && pCollision->field_0x10c.max.v[1] < pCollision->field_0x124.max.v[1]
                    && pCollision->field_0x10c.max.v[2] < pCollision->field_0x124.max.v[2]) {
                return;
            }
        }
        BrVector3Scale(&vel, &pCollision->v, 0.12f);
        for (i = 0; i < 3; i++) {
            bnds.original_bounds.min.v[i] = pCollision->field_0x10c.min.v[i] - 0.15;
            bnds.original_bounds.max.v[i] = pCollision->field_0x10c.max.v[i] + 0.15;
            if (vel.v[i] < gFLOAT_0058a768) {
                bnds.original_bounds.min.v[i] += vel.v[i];
            } else {
                bnds.original_bounds.max.v[i] += vel.v[i];
            }
            pCollision->field_0x124.min.v[i] = bnds.original_bounds.min.v[i] + 0.005;
            pCollision->field_0x124.max.v[i] = bnds.original_bounds.max.v[i] - 0.005;
        }
        bnds.mat = &mat3;
        BrMatrix34Identity(&mat3);
    } else {
        br_matrix34* actor_mat = &pCollision->actor->t.t.mat;
        br_matrix34* trans_mat = &pCollision->transform_matrix;

        if (pCollision->box_face_ref == gFace_num__car
                || (pCollision->box_face_ref == gFace_num__car - 1
                    && pCollision->box_face_start > gFace_count)) {
            BrMatrix34Mul(&mat1, actor_mat, &pCollision->field_0x144);
            GetNewBoundingBox(&xformed_bounds, &pCollision->bb2, &mat1);
            if (xformed_bounds.max.v[0] < pCollision->field_0x124.max.v[0]
                    && xformed_bounds.max.v[1] < pCollision->field_0x124.max.v[1]
                    && xformed_bounds.max.v[2] < pCollision->field_0x124.max.v[2]
                    && xformed_bounds.min.v[0] > pCollision->field_0x124.min.v[0]
                    && xformed_bounds.min.v[1] > pCollision->field_0x124.min.v[1]
                    && xformed_bounds.min.v[2] > pCollision->field_0x124.min.v[2]) {
                return;
            }
        }
        BrMatrix34LPInverse(&mat3, actor_mat);
        BrMatrix34Mul(&mat2, trans_mat, &mat3);
        GetNewBoundingBox(&bnds.original_bounds, &pCollision->bb2, &mat2);
        for (i = 0; i < 3; i++) {
            bnds.original_bounds.min.v[i] = bnds.original_bounds.min.v[i] < pCollision->bb2.min.v[i]
                ? bnds.original_bounds.min.v[i] : pCollision->bb2.min.v[i];
            bnds.original_bounds.max.v[i] = bnds.original_bounds.max.v[i] > pCollision->bb2.max.v[i]
                ? bnds.original_bounds.max.v[i] : pCollision->bb2.max.v[i];
            bnds.original_bounds.min.v[i] -= 0.0025f;
            bnds.original_bounds.max.v[i] += 0.0025f;
        }
        BrMatrix34Mul(&mat1, &mat2, &mat2);
        BrMatrix34Mul(&mat4, &mat1, &mat2);
        BrMatrix34LPInverse(&mat1, &mat4);
        GetNewBoundingBox(&tmp_bounds, &pCollision->bb2, &mat1);
        for (i = 0; i < 3; i++) {
            bnds.original_bounds.min.v[i] = bnds.original_bounds.min.v[i] < tmp_bounds.min.v[i]
                ? bnds.original_bounds.min.v[i] : tmp_bounds.min.v[i];
            bnds.original_bounds.max.v[i] = bnds.original_bounds.max.v[i] > tmp_bounds.max.v[i]
                ? bnds.original_bounds.max.v[i] : tmp_bounds.max.v[i];
            bnds.original_bounds.min.v[i] -= 0.02f;
            bnds.original_bounds.max.v[i] += 0.02f;
        }
        pCollision->field_0x124 = bnds.original_bounds;
        BrMatrix34Copy(&pCollision->field_0x144, &mat3);
        bnds.mat = actor_mat;
    }
    pCollision->box_face_start = gFace_count;
    gPling_face = NULL;
    flags = pCollision->flags;
    gActorBoxPick_StopGroovidelics = (tU8)(~flags) >> 7;
    if (pWorld_callbacks != NULL && pWorld_callbacks->find_faces_in_box != NULL) {
        gFace_count += pWorld_callbacks->find_faces_in_box(&bnds, &gFace_list__car[gFace_count], 300 - gFace_count, pWorld_callbacks);
        if (gFace_count >= 300) {
            pCollision->box_face_start = 0;
            gFace_count = pWorld_callbacks->find_faces_in_box(&bnds, gFace_list__car, 300, pWorld_callbacks);
            gFace_num__car++;
        }
    }
    pCollision->box_face_end = gFace_count;
    pCollision->box_face_ref = gFace_num__car;
    gActorBoxPick_StopGroovidelics = 1;
    if (pWorld_callbacks != NULL && pWorld_callbacks->new_face_list != NULL) {
        pWorld_callbacks->new_face_list(pCollision, gPling_face);
    }
    if (pCollision->flags & 0x80) {
        pCollision->box_face_end = pCollision->box_face_start;
    }
}

#pragma auto_inline(on)

// FUNCTION: CARMA2_HW 0x00416070
void C2_NAKED C2_HOOK_FASTCALL APTCPostCollision(void) {
#ifndef CARPOCALYPSE2_MATCHING
    void** wp;
    tCar_spec* car;
    int i;

    if (gCar_flying) {
        tCar_spec* c = gCar_to_view;
        c->collision_info->transform_matrix.m[3][1] -= gF1000;

        BrMatrix34Copy(&c->car_master_actor->t.t.mat,
                       &c->collision_info->transform_matrix);
        PositionChildren(c->collision_info);
        SetCollisionInfoChildsDoNothing(c->collision_info, 0);
    }

    i = 0;
    if (i < gNum_active_cars) {
        wp = (void**)gActive_car_list;
        do {
            float x;
            float fac;
            float f;

            car = (tCar_spec*)*wp;
            if (car->field_0x4c8 != gZero) {
                x = car->field_0x4c8;
                fac = (float)(gZero / x);
                f = car->collision_info->M; f *= fac; car->collision_info->M = f;
                f = car->collision_info->I.v[0]; f *= fac; car->collision_info->I.v[0] = f;
                f = car->collision_info->I.v[1]; f *= fac; car->collision_info->I.v[1] = f;
                f = car->collision_info->I.v[2]; f *= fac; car->collision_info->I.v[2] = f;
            }
            if (((tCar_spec*)*wp)->number_of_wheels_on_ground != 0) {
                SetCollisionInfoChildsDoNothing(((tCar_spec*)*wp)->collision_info, 0);
            }
            i++;
            wp++;
        } while (i < gNum_active_cars);
    }

    i = 0;
    if (i < gNum_cars_and_non_cars) {
        wp = (void**)gActive_car_list;
        do {
            car = (tCar_spec*)*wp;
            car->frame_collision_flag |= (int)(signed char)car->collision_info->collision_flag;
            i++;
            wp++;
        } while (i < gNum_cars_and_non_cars);
    }

    UpdateCrushTimers();
    if (gNet_mode) {
        UpdateCrushPainList();
    }
    APTCPostCollisionTree(gList_collision_infos);
#else
    __asm {
            mov eax, dword ptr [gCar_flying]
            push esi
            test eax, eax
            push edi
            je L004160c0
            mov esi, dword ptr [gCar_to_view]
            mov eax, dword ptr [esi + 8]
            fld dword ptr [eax + 0xb4]
            fsub dword ptr [gF1000]
            fstp dword ptr [eax + 0xb4]
            mov eax, dword ptr [esi + 8]
            mov ecx, dword ptr [esi + 0x10]
            add eax, 0x8c
            add ecx, 0x2c
            push eax
            push ecx
            call BrMatrix34Copy
            mov ecx, dword ptr [esi + 8]
            add esp, 8
            call PositionChildren
            mov ecx, dword ptr [esi + 8]
            xor edx, edx
            call SetCollisionInfoChildsDoNothing
    L004160c0:
            mov eax, dword ptr [gNum_active_cars]
            xor edi, edi
            test eax, eax
            jle L00416142
            mov esi, offset gActive_car_list
    L004160d0:
            mov ecx, dword ptr [esi]
            fld dword ptr [ecx + 0x4c8]
            fcomp qword ptr [gZero]
            fnstsw ax
            test ah, 0x40
            jne L0041611f
            fld dword ptr [ecx + 0x4c8]
            mov eax, dword ptr [ecx + 8]
            fdivr qword ptr [gZero]
            fld dword ptr [eax + 4]
            fmul st(0), st(1)
            fstp dword ptr [eax + 4]
            mov eax, dword ptr [ecx + 8]
            fld dword ptr [eax + 8]
            fmul st(0), st(1)
            fstp dword ptr [eax + 8]
            mov eax, dword ptr [ecx + 8]
            fld dword ptr [eax + 0xc]
            fmul st(0), st(1)
            fstp dword ptr [eax + 0xc]
            mov ecx, dword ptr [ecx + 8]
            fld dword ptr [ecx + 0x10]
            fmul st(0), st(1)
            fstp dword ptr [ecx + 0x10]
            fstp st(0)
    L0041611f:
            mov eax, dword ptr [esi]
            mov ecx, dword ptr [eax + 0x12e8]
            test ecx, ecx
            je L00416135
            mov ecx, dword ptr [eax + 8]
            xor edx, edx
            call SetCollisionInfoChildsDoNothing
    L00416135:
            mov eax, dword ptr [gNum_active_cars]
            inc edi
            add esi, 4
            cmp edi, eax
            jl L004160d0
    L00416142:
            mov eax, dword ptr [gNum_cars_and_non_cars]
            xor edx, edx
            test eax, eax
            jle L00416173
            mov ecx, offset gActive_car_list
    L00416152:
            mov eax, dword ptr [ecx]
            add ecx, 4
            mov esi, dword ptr [eax + 8]
            mov edi, dword ptr [eax + 0x64]
            movsx esi, byte ptr [esi + 0x1dd]
            or edi, esi
            inc edx
            mov dword ptr [eax + 0x64], edi
            mov eax, dword ptr [gNum_cars_and_non_cars]
            cmp edx, eax
            jl L00416152
    L00416173:
            call UpdateCrushTimers
            mov eax, dword ptr [gNet_mode]
            test eax, eax
            je L00416186
            call UpdateCrushPainList
    L00416186:
            mov ecx, dword ptr [gList_collision_infos]
            call APTCPostCollisionTree
            pop edi
            pop esi
            ret
            nop
            nop
            nop
            nop
            nop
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

// FUNCTION: CARMA2_HW 0x004161a0
void C2_HOOK_FASTCALL APTCPostCollisionTree(tPhysics_object* node) {
    tPhysics_object* child;
    tCar_spec* car;
    int collided;

    for (; node != NULL; node = node->next) {
        if (gNet_mode == eNet_mode_host) {
            collided = (node->collision_flag & 0x2) != 0 || (node->flags & 0x1000) != 0;
            for (child = node->child; child != NULL; child = child->next) {
                collided |= child->collision_flag & 0x2;
            }
            if (collided) {
                node->field_0x49c = gPHIL_last_physics_tick + 40;
                if (node != NULL && node->owner != NULL && node->flags_0x238 == 1) {
                    car = node->owner;
                    if (car->driver > 5 && car->car_crush_spec != NULL) {
                        SetAllShapeStatusFlags(car->car_crush_spec->network_stuff);
                    }
                }
            }
        }
        node->disable_move_rotate &= ~0x2;
        APTCPostCollisionTree(node->child);
    }
}

// FUNCTION: CARMA2_HW 0x00416300
void C2_HOOK_FASTCALL APTCChangedObjects(tPhysics_object* pObject, undefined4 pArg2) {
    if (pObject != NULL && pObject->owner != NULL && pObject->flags_0x238 == 2) {
        BonerPedMovedByPhysics((tPed_character_instance*)pObject->owner, pArg2);
    }
    if (pObject != NULL && pObject->flags_0x238 == 0x10) {
        MoveMyDroneBaby(pObject, pArg2);
    }
}

// FUNCTION: CARMA2_HW 0x00416270
int C2_HOOK_FASTCALL APTCActiveHalted(tPhysics_object* pObject) {
    if (pObject != NULL && pObject->owner != NULL && pObject->flags_0x238 >= 2 && pObject->flags_0x238 <= 4) {
        return BonerActiveHalted((tPed_character_instance*)pObject->owner);
    }
    if (pObject != NULL && pObject->flags_0x238 == 0x10) {
        return MyDroneHathHalteth(pObject);
    }
    return 1;
}

// FUNCTION: CARMA2_HW 0x004162b0
int C2_HOOK_FASTCALL APTCPassiveActivated(tPhysics_object* pObject, tPhysics_object* pActivator) {
    if (pObject != NULL && pObject->owner != NULL && pObject->flags_0x238 >= 2 && pObject->flags_0x238 <= 4) {
        return BonerPassiveCollision((tPed_character_instance*)pObject->owner, pActivator);
    }
    if (pObject != NULL && pObject->flags_0x238 == 0x10) {
        return MyDroneHathCollideth(pObject, pActivator);
    }
    return 1;
}

void C2_HOOK_FASTCALL GetNonCars(void) {
    int i;
    int j;

    gNum_cars_and_non_cars = gNum_active_non_cars + gNum_active_cars;
    for (i = gNum_active_cars, j = 0; i < gNum_cars_and_non_cars; i++, j++) {
        gActive_car_list[i] = (tCar_spec*)gActive_non_car_list[j];
    }
}

// FUNCTION: CARMA2_HW 0x00416340
void C2_NAKED C2_HOOK_FASTCALL ApplyPhysicsToCars(tU32 pLast_tick_time, tU32 pFrame_period) {
#ifndef CARPOCALYPSE2_MATCHING
    int i;

    if (gFreeze_mechanics) {
        return;
    }
    if (gNet_mode == eNet_mode_client) {
        ForceRebuildActiveCarList();
    }
    GetNonCars();

    last_frame_start = pLast_tick_time;
    for (i = 0; i < gNum_cars_and_non_cars; i++) {
        tCar_spec* car;

        car = gActive_car_list[i];
        car->frame_collision_flag = gOver_shoot && car->collision_info->collision_flag;
        if (car != NULL && car->driver > 5) {
            RecordLastDamage(car);
            if (car->driver == eDriver_oppo && gStop_opponents_moving) {
                car->acc_force = 0.f;
                car->brake_force = 0.f;
                car->keys.acc = 0;
                car->keys.dec = 0;
                car->joystick.acc = -1;
                car->joystick.dec = -1;
            }
            if (!car->wheel_slip) {
                StopSkid(car);
            }
            if (car->driver == eDriver_net_human && car->collision_info->message_time < pLast_tick_time - 1000) {
                car->keys.acc = 0;
                car->keys.dec = 0;
                car->joystick.acc = -1;
                car->joystick.dec = -1;
                car->keys.horn = 0;
            }
            SetSmokeLastDamageLevel(car);
        }
    }
    PHILDoPhysics(&gCar_physics_callbacks, pLast_tick_time, pFrame_period);
    if (TimeToSendData()) {
        SendCarData(gPHIL_last_physics_tick);
        SendMines(gPHIL_last_physics_tick);
    }
    FinishCars(pLast_tick_time + pFrame_period, pFrame_period);
    CheckForDeAttachmentOfNonCars(pFrame_period);
#else
    __asm {
            sub esp, 0xc
            mov eax, dword ptr [gFreeze_mechanics]
            push ebx
            push ebp
            push esi
            xor ebx, ebx
            mov esi, edx
            mov ebp, ecx
            cmp eax, ebx
            mov dword ptr [esp + 0x14], esi
            mov dword ptr [esp + 0x10], ebp
            jne L004164f7
            mov eax, dword ptr [gNet_mode]
            push edi
            cmp eax, 3
            jne L00416371
            call ForceRebuildActiveCarList
    L00416371:
            mov edx, dword ptr [gNum_active_cars]
            mov eax, dword ptr [gNum_active_non_cars]
            add eax, edx
            cmp edx, eax
            mov dword ptr [gNum_cars_and_non_cars], eax
            jge L0041639d
            mov ecx, eax
            lea edi, [edx*4 + gActive_car_list]
            sub ecx, edx
            mov esi, offset gActive_non_car_list
            rep movsd
            mov esi, dword ptr [esp + 0x18]
    L0041639d:
            cmp eax, ebx
            mov dword ptr [last_frame_start], ebp
            mov dword ptr [esp + 0x10], ebx
            jle L004164b9
            mov ebp, offset gActive_car_list
            or edi, 0xffffffff
    L004163b7:
            mov eax, dword ptr [gOver_shoot]
            mov esi, dword ptr [ebp]
            cmp eax, ebx
            je L004163d5
            mov ecx, dword ptr [esi + 8]
            cmp byte ptr [ecx + 0x1dd], bl
            je L004163d5
            mov eax, 1
            jmp L004163d7
    L004163d5:
            xor eax, eax
    L004163d7:
            cmp esi, ebx
            mov dword ptr [esi + 0x64], eax
            je L00416497
            cmp dword ptr [esi + 0xc], 5
            jle L00416497
            mov ecx, esi
            call RecordLastDamage
            cmp dword ptr [esi + 0xc], 6
            jne L0041642a
            cmp dword ptr [gStop_opponents_moving], ebx
            je L0041642a
            mov eax, dword ptr [esi + 0x12d0]
            mov dword ptr [esi + 0x12b8], ebx
            and eax, 0xfff3ffff
            mov dword ptr [esi + 0x12c0], ebx
            mov dword ptr [esi + 0x12d0], eax
            mov dword ptr [esi + 0x12dc], edi
            mov dword ptr [esi + 0x12e0], edi
    L0041642a:
            cmp dword ptr [esi + 0x11f8], ebx
            jne L00416458
            cmp dword ptr [gLast_car_to_skid], esi
            jne L00416445
            mov ecx, dword ptr [gSkid_tag]
            call DRS3StopSound
    L00416445:
            cmp dword ptr [gLast_car_to_skid+0x4], esi
            jne L00416458
            mov ecx, dword ptr [gSkid_tag+0x4]
            call DRS3StopSound
    L00416458:
            cmp dword ptr [esi + 0xc], 7
            jne L00416490
            mov eax, dword ptr [esi + 8]
            mov edx, dword ptr [esp + 0x14]
            add edx, 0xfffffc18
            cmp dword ptr [eax + 0x268], edx
            jae L00416490
            mov eax, dword ptr [esi + 0x12d0]
            mov dword ptr [esi + 0x12dc], edi
            and eax, 0xf7f3ffff
            mov dword ptr [esi + 0x12e0], edi
            mov dword ptr [esi + 0x12d0], eax
    L00416490:
            mov ecx, esi
            call SetSmokeLastDamageLevel
    L00416497:
            mov eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [gNum_cars_and_non_cars]
            inc eax
            add ebp, 4
            cmp eax, ecx
            mov dword ptr [esp + 0x10], eax
            jl L004163b7
            mov ebp, dword ptr [esp + 0x14]
            mov esi, dword ptr [esp + 0x18]
    L004164b9:
            push esi
            mov edx, ebp
            mov ecx, offset gCar_physics_callbacks
            call PHILDoPhysics
            call TimeToSendData
            test eax, eax
            je L004164e5
            mov ecx, dword ptr [gPHIL_last_physics_tick]
            call SendCarData
            mov ecx, dword ptr [gPHIL_last_physics_tick]
            call SendMines
    L004164e5:
            mov edx, esi
            lea ecx, [esi + ebp]
            call FinishCars
            mov ecx, esi
            call CheckForDeAttachmentOfNonCars
            pop edi
    L004164f7:
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
            ret
    }
#endif
}

#ifdef C2_ASM_ApplyNonCarTumble
#include <stddef.h>
_Static_assert(offsetof(tPhysics_object, actor) == 0 && offsetof(tPhysics_object, M) == 4 && offsetof(tPhysics_object, I) == 8
        && offsetof(tPhysics_object, bb1) == 36 && offsetof(tPhysics_object, omega) == 116
        && offsetof(tPhysics_object, disable_move_rotate) == 0xec && offsetof(tPhysics_object, box_face_start) == 0x174
        && offsetof(tPhysics_object, collision_flag) == 0x1dd && offsetof(br_actor, t.t.mat) == 44
        && offsetof(tFace_ref, normal) == 0x34 && sizeof(tFace_ref) == 80 && sizeof(gZero) == 4, "sh4/car.S offsets");
#endif
#ifndef C2_ASM_ApplyNonCarTumble /* sh4/car.S */
// FUNCTION: CARMA2_HW 0x00417fb0
void C2_NAKED C2_HOOK_FASTCALL ApplyNonCarTumble(tPhysics_object* pObject, br_vector3* pV, br_scalar pTumbleFactor, br_scalar pTumbleThreshold) {
#ifndef CARPOCALYPSE2_MATCHING
    br_vector3 cross;
    br_vector3 out;
    br_vector3 size;
    br_scalar len2;
    br_scalar speed;
    br_scalar over;
    br_scalar scale;
    br_scalar k;
    br_scalar nx;
    br_scalar ny;
    br_scalar nz;
    br_scalar new_len2;
    int i;

    if (pObject->collision_flag == 0 && pObject->disable_move_rotate == 0) {
        return;
    }

    len2 = BrVector3LengthSquared(pV);
    if (len2 < pTumbleThreshold * pTumbleThreshold) {
        return;
    }

    DRVector3SafeCross(&cross, &gFace_list__car[pObject->box_face_start].normal, pV);

    scale = BR_LENGTH3(cross.v[0], cross.v[1], cross.v[2]);
    if (scale > BR_SCALAR_EPSILON * 2) {
        scale = gZero / scale;
        cross.v[0] = cross.v[0] * scale;
        cross.v[1] = cross.v[1] * scale;
        cross.v[2] = cross.v[2] * scale;
    } else {
        cross.v[0] = 1.f;
        cross.v[1] = 0.f;
        cross.v[2] = 0.f;
    }

    BrMatrix34TApplyV(&out, &cross, &pObject->actor->t.t.mat);

    if (out.v[1] * pObject->omega.v[1] + out.v[2] * pObject->omega.v[2]
            + out.v[0] * pObject->omega.v[0] > 1.5) {
        return;
    }

    speed = sqrt(len2);
    BrVector3Sub(&size, &pObject->bb1.max, &pObject->bb1.min);
    over = speed - pTumbleThreshold;

    for (i = 0; i < 3; i++) {
        out.v[i] = out.v[i] * (0.5f * size.v[i]) / pObject->I.v[i];
    }

    k = 0.1f * pTumbleFactor * over * pObject->M;
    nx = out.v[0] * k + pObject->omega.v[0];
    ny = out.v[1] * k + pObject->omega.v[1];
    nz = out.v[2] * k + pObject->omega.v[2];

    new_len2 = nx * nx + ny * ny + nz * nz;
    pObject->omega.v[0] = nx;
    pObject->omega.v[1] = ny;
    pObject->omega.v[2] = nz;
    if (new_len2 > 400.f) {
        scale = sqrt(400.f / new_len2);
        pObject->omega.v[0] = nx * scale;
        pObject->omega.v[1] = ny * scale;
        pObject->omega.v[2] = nz * scale;
    }
#else
    __asm {
            sub esp, 0x20
            push esi
            mov esi, ecx
            mov al, byte ptr [esi + 0x1dd]
            test al, al
            jne L00417fce
            mov al, byte ptr [esi + 0xec]
            test al, al
            je L00418227
    L00417fce:
            fld dword ptr [edx + 4]
            fld dword ptr [edx + 8]
            _emit 0xd9
        _emit 0x02
            fxch st(2)
            fst dword ptr [esp + 4]
            fxch st(1)
            fst dword ptr [esp + 8]
            fxch st(1)
            fmul dword ptr [esp + 4]
            fxch st(1)
            fmul dword ptr [esp + 8]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [esp + 0x2c]
            fmul dword ptr [esp + 0x2c]
            fxch st(1)
            faddp st(2), st(0)
            fxch st(1)
            fst dword ptr [esp + 8]
            fcompp
            fnstsw ax
            test ah, 1
            fstp st(0)
            jne L00418227
            xor eax, eax
            push edx
            mov ax, word ptr [esi + 0x174]
            lea ecx, [esp + 0x10]
            lea edx, [eax + eax*4]
            shl edx, 4
            add edx, offset gFace_list__car+0x34
            call DRVector3SafeCross
            fld dword ptr [esp + 0x10]
            fld dword ptr [esp + 0xc]
            fmul dword ptr [esp + 0xc]
            fld dword ptr [esp + 0x14]
            fxch st(2)
            fmul dword ptr [esp + 0x10]
            fxch st(2)
            fmul dword ptr [esp + 0x14]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gFloat_005895e8]
            fnstsw ax
            test ah, 0x41
            jne L00418097
            fdivr qword ptr [gZero]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0xc]
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(2)
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fstp dword ptr [esp + 0xc]
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            fstp dword ptr [esp + 0x14]
            jmp L004180b1
    L00418097:
            fstp st(0)
            mov dword ptr [esp + 0xc], 0x3f800000
            mov dword ptr [esp + 0x10], 0
            mov dword ptr [esp + 0x14], 0
    L004180b1:
            mov eax, dword ptr [esi]
            lea ecx, [esp + 0xc]
            add eax, 0x2c
            lea edx, [esp + 0x18]
            push eax
            push ecx
            push edx
            call BrMatrix34TApplyV
            fld dword ptr [esi + 0x78]
            fmul dword ptr [esp + 0x28]
            fld dword ptr [esi + 0x7c]
            fmul dword ptr [esp + 0x2c]
            add esp, 0xc
            faddp st(1), st(0)
            fld dword ptr [esi + 0x74]
            fmul dword ptr [esp + 0x18]
            faddp st(1), st(0)
            fcomp qword ptr [gMatchDouble_00589780]
            fnstsw ax
            test ah, 0x41
            je L00418227
            fld dword ptr [esp + 8]
            fsqrt
            lea edx, [esi + 8]
            xor eax, eax
            fld dword ptr [esi + 0x30]
            fld dword ptr [esi + 0x34]
            fld dword ptr [esi + 0x38]
            fxch st(2)
            fsub dword ptr [esi + 0x24]
            fxch st(1)
            fsub dword ptr [esi + 0x28]
            fxch st(2)
            fsub dword ptr [esi + 0x2c]
            fxch st(3)
            fsub dword ptr [esp + 0x2c]
            fxch st(1)
            fstp dword ptr [esp + 0xc]
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            fxch st(1)
            fstp dword ptr [esp + 0x14]
    L0041812e:
            fld dword ptr [esp + eax + 0xc]
            fmul dword ptr [gFloat_00589650]
            _emit 0xd9
        _emit 0x02
            fld dword ptr [esp + eax + 0x18]
            lea ecx, [esp + eax + 0x18]
            add eax, 4
            fmulp st(2), st(0)
            add edx, 4
            cmp eax, 0xc
            fdivp st(1), st(0)
            _emit 0xd9
        _emit 0x19
            jl L0041812e
            fld dword ptr [esp + 0x28]
            fmul dword ptr [gFloat_00589788]
            fld dword ptr [esi + 4]
            fxch st(1)
            fmulp st(2), st(0)
            fld dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x1c]
            fxch st(2)
            fmulp st(3), st(0)
            fld dword ptr [esp + 0x20]
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fadd dword ptr [esi + 0x74]
            fxch st(1)
            fadd dword ptr [esi + 0x78]
            fxch st(2)
            fadd dword ptr [esi + 0x7c]
            fxch st(1)
            fstp st(3)
            fld st(2)
            fxch st(1)
            fld st(2)
            fxch st(1)
            fst dword ptr [esp + 0x2c]
            fxch st(2)
            fst dword ptr [esp + 0x28]
            fxch st(1)
            fst dword ptr [esp + 8]
            fxch st(1)
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            fmul dword ptr [esp + 8]
            fxch st(2)
            fst dword ptr [esp + 0x28]
            fmul dword ptr [esp + 0x28]
            fxch st(2)
            faddp st(1), st(0)
            fld st(3)
            fld st(3)
            fxch st(3)
            faddp st(2), st(0)
            fld dword ptr [esp + 0x2c]
            fxch st(1)
            fstp dword ptr [esi + 0x74]
            fxch st(1)
            fst dword ptr [esp + 0x28]
            fcomp dword ptr [gMatchFloat_0058978c]
            fxch st(1)
            fstp dword ptr [esi + 0x78]
            fstp dword ptr [esi + 0x7c]
            fnstsw ax
            test ah, 0x41
            jne L00418223
            fld dword ptr [gMatchFloat_0058978c]
            fdiv dword ptr [esp + 0x28]
            fsqrt
            fld dword ptr [esp + 0x2c]
            fxch st(3)
            fmul st(0), st(1)
            fxch st(2)
            fmul st(0), st(1)
            fxch st(3)
            fmul st(0), st(1)
            fxch st(2)
            fstp dword ptr [esi + 0x74]
            fxch st(2)
            fstp dword ptr [esi + 0x78]
            fstp dword ptr [esi + 0x7c]
            fstp st(0)
            pop esi
            add esp, 0x20
            ret 8
    L00418223:
            fstp st(0)
            fstp st(0)
    L00418227:
            pop esi
            add esp, 0x20
            ret 8
            nop
            nop
    }
#endif
}
#endif

// FUNCTION: CARMA2_HW 0x00418230
void C2_HOOK_FASTCALL MakeLiftGoUp(tNon_car_spec* pNon_car) {
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tNon_car_spec, flags, 0x100);

    if (gNet_mode != eNet_mode_client) {
        pNon_car->flags &= ~0xff;
        pNon_car->flags |= 0x1;
    }
}
// FUNCTION: CARMA2_HW 0x00413cc0
void C2_HOOK_FASTCALL DamageUnit(tCar_spec* pCar, tDamage_type pUnit_type, int pDamage_amount) {
    tDamage_unit* the_damage;

    if (pDamage_amount <= 0) {
        return;
    }
    the_damage = &pCar->damage_units[pUnit_type];
    the_damage->damage_level += pDamage_amount;
    if (the_damage->damage_level >= 100) {
        the_damage->damage_level = 99;
    }
}

// FUNCTION: CARMA2_HW 0x00413d00
void C2_HOOK_FASTCALL DamageEngine(int pDamage_amount) {
    DamageUnit(&gProgram_state.current_car, eDamage_engine, pDamage_amount);
    SortOutSmoke(&gProgram_state.current_car);
}

// FUNCTION: CARMA2_HW 0x00413d30
void C2_HOOK_FASTCALL DamageTrans(int pDamage_amount) {
    DamageUnit(&gProgram_state.current_car, eDamage_transmission, pDamage_amount);
    SortOutSmoke(&gProgram_state.current_car);
}

// FUNCTION: CARMA2_HW 0x00413d90
void C2_HOOK_FASTCALL DamageLFWheel(int pDamage_amount) {
    DamageUnit(&gProgram_state.current_car, eDamage_lf_wheel, pDamage_amount);
    SortOutSmoke(&gProgram_state.current_car);
}

// FUNCTION: CARMA2_HW 0x00413dc0
void C2_HOOK_FASTCALL DamageLFBrake(int pDamage_amount) {
    DamageUnit(&gProgram_state.current_car, eDamage_lf_brake, pDamage_amount);
    SortOutSmoke(&gProgram_state.current_car);
}

// FUNCTION: CARMA2_HW 0x00413df0
void C2_HOOK_FASTCALL DamageLRBrake(int pDamage_amount) {
    DamageUnit(&gProgram_state.current_car, eDamage_lr_brake, pDamage_amount);
    SortOutSmoke(&gProgram_state.current_car);
}

// FUNCTION: CARMA2_HW 0x00413e20
void C2_HOOK_FASTCALL DamageLRWheel(int pDamage_amount) {
    DamageUnit(&gProgram_state.current_car, eDamage_lr_wheel, pDamage_amount);
    SortOutSmoke(&gProgram_state.current_car);
}

// FUNCTION: CARMA2_HW 0x00413e50
void C2_HOOK_FASTCALL DamageRFWheel(int pDamage_amount) {
    DamageUnit(&gProgram_state.current_car, eDamage_rf_wheel, pDamage_amount);
    SortOutSmoke(&gProgram_state.current_car);
}

// FUNCTION: CARMA2_HW 0x00413e80
void C2_HOOK_FASTCALL DamageRFBrake(int pDamage_amount) {
    DamageUnit(&gProgram_state.current_car, eDamage_rf_brake, pDamage_amount);
    SortOutSmoke(&gProgram_state.current_car);
}

// FUNCTION: CARMA2_HW 0x00413eb0
void C2_HOOK_FASTCALL DamageRRBrake(int pDamage_amount) {
    DamageUnit(&gProgram_state.current_car, eDamage_rr_brake, pDamage_amount);
    SortOutSmoke(&gProgram_state.current_car);
}

// FUNCTION: CARMA2_HW 0x00413ee0
void C2_HOOK_FASTCALL DamageRRWheel(int pDamage_amount) {
    DamageUnit(&gProgram_state.current_car, eDamage_rr_wheel, pDamage_amount);
    SortOutSmoke(&gProgram_state.current_car);
}

// SwitchCarModel

// FUNCTION: CARMA2_HW 0x00413f40
void C2_HOOK_FASTCALL SwitchCarModels(tCar_spec* pCar, int pIndex) {
#ifndef CARPOCALYPSE2_MATCHING
    DRActorEnumRecurse(pCar->car_model_actor, SwitchCarModel, &pIndex);
    pCar->field_0xe18 = pIndex;
#else
    DRActorEnumRecurse(pCar->car_model_actor, SwitchCarModel, &pIndex);
    pCar->field_0xe18 = pIndex;
#endif
}


// InitialiseCar2

// InitialiseCar

// InitialiseCarsEtc

// SetInitialPosition

// SetInitialPositions

// InitialiseNonCar

// NewFaceListCallBack

// IsCarInTheSea

// RememberSafePosition

// ControlNetCars

// ControlOurCar

#ifdef C2_ASM_CalcEngineForce
#include <stddef.h>
_Static_assert(offsetof(tCar_spec, collision_info) == 8 && offsetof(tCar_spec, field_0x4d4) == 0x4d4 && offsetof(tCar_spec, damage_units[0].damage_level) == 0x4e0 && offsetof(tCar_spec, curvature) == 0x1254 && offsetof(tCar_spec, maxcurve) == 0x1258 && offsetof(tCar_spec, initial_brake) == 0x12ac && offsetof(tCar_spec, brake_increase) == 0x12b0 && offsetof(tCar_spec, acc_force) == 0x12b8 && offsetof(tCar_spec, torque) == 0x12bc && offsetof(tCar_spec, brake_force) == 0x12c0 && offsetof(tCar_spec, traction_control) == 0x12c4 && offsetof(tCar_spec, keys) == 0x12d0 && offsetof(tCar_spec, joystick) == 0x12d4 && offsetof(tCar_spec, revs) == 0x1340 && offsetof(tCar_spec, target_revs) == 0x1344 && offsetof(tCar_spec, gear) == 0x135c && offsetof(tCar_spec, speed_revs_ratio) == 0x1368 && offsetof(tCar_spec, force_torque_ratio) == 0x136c && offsetof(tCar_spec, power_up_levels[1]) == 0x18ac && offsetof(tPhysics_object, M) == 4 && offsetof(tPhysics_object, velocity_car_space) == 0x1a8, "CalcEngineForce offsets");
#endif
#ifndef C2_ASM_CalcEngineForce /* sh4/car.S */
// FUNCTION: CARMA2_HW 0x00415300
void C2_NAKED C2_HOOK_FASTCALL CalcEngineForce(tCar_spec* pCar, br_scalar pDt) {
#ifndef CARPOCALYPSE2_MATCHING
    br_scalar speed;
    br_scalar factor;
    tS32 tmp_joy;

    speed = -pCar->collision_info->velocity_car_space.v[2] * gDouble_00589628;
    pCar->acc_force = 0.f;
    if (pCar->revs == gFlyCarZero) {
        pCar->gear = 0;
    }

    if ((!pCar->keys.backwards && pCar->gear < 0) ||
        (pCar->gear == 0 && speed < -0.5 && !pCar->keys.backwards)) {
        pCar->keys.backwards = !pCar->keys.backwards;
        pCar->keys.acc ^= pCar->keys.dec;
        pCar->keys.dec ^= pCar->keys.acc;
        pCar->keys.acc ^= pCar->keys.dec;
        tmp_joy = pCar->joystick.acc;
        pCar->joystick.acc = pCar->joystick.dec;
        pCar->joystick.dec = tmp_joy;
    }
    if ((pCar->keys.backwards && pCar->gear > 0) ||
        (pCar->gear == 0 && speed > gDouble_00589638 && pCar->keys.backwards)) {
        pCar->keys.backwards = !pCar->keys.backwards;
        pCar->keys.acc ^= pCar->keys.dec;
        pCar->keys.dec ^= pCar->keys.acc;
        pCar->keys.acc ^= pCar->keys.dec;
        tmp_joy = pCar->joystick.acc;
        pCar->joystick.acc = pCar->joystick.dec;
        pCar->joystick.dec = tmp_joy;
    }
    if (pCar->gear == 0 && !pCar->keys.acc && pCar->joystick.acc <= 0 &&
        (pCar->keys.dec || pCar->joystick.dec > 0) && !pCar->keys.backwards &&
        fabsf(speed) < gOne) {
        pCar->keys.backwards = 1;
        pCar->keys.acc = pCar->keys.dec;
        pCar->keys.dec = 0;
        tmp_joy = pCar->joystick.acc;
        pCar->joystick.acc = pCar->joystick.dec;
        pCar->joystick.dec = tmp_joy;
    }

    pCar->torque = pCar->revs * pCar->revs * -1e-08f - 0.2;
    if (pCar->keys.acc || pCar->joystick.acc >= 0) {
        if (fabsf(pCar->curvature) > pCar->maxcurve * gFloat_00589650 && pCar->gear < 2 &&
            pCar->gear != 0 && pCar->traction_control && pCar->joystick.acc < 0) {
            factor = 0.7f;
        } else if (pCar->joystick.acc >= 0) {
            factor = pCar->joystick.acc * (1.0 / 54613.0);
        } else {
            factor = 1.2f;
        }
        factor = factor * pCar->field_0x4d4;
        factor = factor * gPower_starting_value[pCar->power_up_levels[1]];
        if (pCar->damage_units[0].damage_level > 10) {
            factor = factor * (gOne - (pCar->damage_units[0].damage_level - 10) * 0.01f);
        }
        pCar->torque = pCar->torque + factor;
    } else {
        pCar->traction_control = 1;
    }

    if (pCar->keys.dec || (pCar->keys.acc && pCar->gear == 0) ||
        pCar->joystick.dec > 0 || (pCar->joystick.acc > 0 && pCar->gear == 0)) {
        if (pCar->joystick.dec > 0) {
            br_scalar bi = pCar->brake_increase;
            br_scalar q = (pCar->joystick.dec) / 65536;
            pCar->brake_force = pCar->initial_brake + bi * q;
        }
        if (pCar->brake_force == gFlyCarZero) {
            pCar->brake_force = pCar->initial_brake;
        } else {
            br_scalar bi = pCar->brake_increase;
            pCar->brake_force = pCar->brake_force + bi * pDt;
            if (pCar->brake_force > pCar->initial_brake + pCar->brake_increase) {
                pCar->brake_force = pCar->initial_brake + pCar->brake_increase;
            }
        }
    } else {
        pCar->brake_force = 0.f;
    }

    if (pCar->gear == 0) {
        return;
    }
    pCar->acc_force = pCar->force_torque_ratio * pCar->torque / (float)pCar->gear;
    if (pCar->brake_force != 0.f) {
        pCar->revs = pCar->target_revs;
    } else if (pCar->revs - gOne > pCar->target_revs ||
               pCar->revs - gFloat_00589668 < pCar->target_revs) {
        br_scalar lt = gZero / (pCar->speed_revs_ratio * pCar->collision_info->M) / (float)pCar->gear;
        pCar->acc_force = pCar->acc_force +
            (pCar->torque * pDt * 5000.0 + (pCar->revs - pCar->target_revs)) /
            ((lt +
              (float)pCar->gear * (gZero / (pCar->force_torque_ratio * 0.0002))) * pDt);
    }
#else
    __asm {
            sub esp, 0xc
            mov eax, dword ptr [ecx + 8]
            push ebx
            push ebp
            xor ebp, ebp
            fld dword ptr [eax + 0x1b0]
            fchs
            fmul qword ptr [gDouble_00589628]
            push esi
            push edi
            mov dword ptr [ecx + 0x12b8], ebp
            fstp dword ptr [esp + 0x10]
            fld dword ptr [ecx + 0x1340]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x40
            je L0041533d
            mov dword ptr [ecx + 0x135c], ebp
    L0041533d:
            mov edx, dword ptr [ecx + 0x12d0]
            mov esi, edx
            and esi, 0x1000000
            jne L0041535b
            mov ebx, dword ptr [ecx + 0x135c]
            cmp ebx, ebp
            mov dword ptr [esp + 0x14], ebx
            jl L00415386
    L0041535b:
            mov ebx, dword ptr [ecx + 0x135c]
            cmp ebx, ebp
            mov dword ptr [esp + 0x14], ebx
            jne L00415402
            fld dword ptr [esp + 0x10]
            fcomp qword ptr [gDouble_00589630]
            fnstsw ax
            test ah, 1
            je L00415402
            cmp esi, ebp
            jne L00415402
    L00415386:
            mov eax, edx
            not eax
            xor eax, edx
            and eax, 0x1000000
            xor eax, edx
            mov esi, eax
            mov edx, eax
            shr esi, 1
            and edx, 0x40000
            and esi, 0x40000
            xor edx, esi
            and eax, 0xfffbffff
            or edx, eax
            mov eax, edx
            mov esi, edx
            and eax, 0x40000
            and esi, 0x80000
            shl eax, 1
            xor eax, esi
            and edx, 0xfff7ffff
            or eax, edx
            mov edx, eax
            mov esi, eax
            shr edx, 1
            and edx, 0x40000
            and esi, 0x40000
            xor edx, esi
            and eax, 0xfffbffff
            or edx, eax
            mov eax, dword ptr [ecx + 0x12dc]
            mov dword ptr [ecx + 0x12d0], edx
            mov edx, dword ptr [ecx + 0x12e0]
            mov dword ptr [ecx + 0x12dc], edx
            mov dword ptr [ecx + 0x12e0], eax
    L00415402:
            mov edx, dword ptr [ecx + 0x12d0]
            mov esi, edx
            and esi, 0x1000000
            je L00415416
            cmp ebx, ebp
            jg L00415437
    L00415416:
            cmp ebx, ebp
            jne L0041552a
            fld dword ptr [esp + 0x10]
            fcomp qword ptr [gDouble_00589638]
            fnstsw ax
            test ah, 0x41
            jne L004154b3
            cmp esi, ebp
            je L004154b3
    L00415437:
            mov eax, edx
            not eax
            xor eax, edx
            and eax, 0x1000000
            xor eax, edx
            mov esi, eax
            mov edx, eax
            shr esi, 1
            and edx, 0x40000
            and esi, 0x40000
            xor edx, esi
            and eax, 0xfffbffff
            or edx, eax
            mov eax, edx
            mov esi, edx
            and eax, 0x40000
            and esi, 0x80000
            shl eax, 1
            xor eax, esi
            and edx, 0xfff7ffff
            or eax, edx
            mov edx, eax
            mov esi, eax
            shr edx, 1
            and edx, 0x40000
            and esi, 0x40000
            xor edx, esi
            and eax, 0xfffbffff
            or edx, eax
            mov eax, dword ptr [ecx + 0x12dc]
            mov dword ptr [ecx + 0x12d0], edx
            mov edx, dword ptr [ecx + 0x12e0]
            mov dword ptr [ecx + 0x12dc], edx
            mov dword ptr [ecx + 0x12e0], eax
    L004154b3:
            cmp ebx, ebp
            jne L0041552a
            mov edx, dword ptr [ecx + 0x12d0]
            test edx, 0x40000
            jne L0041552a
            mov esi, dword ptr [ecx + 0x12dc]
            cmp esi, ebp
            jg L0041552a
            test edx, 0x80000
            jne L004154df
            cmp dword ptr [ecx + 0x12e0], ebp
            jle L0041552a
    L004154df:
            test edx, 0x1000000
            jne L0041552a
            fld dword ptr [esp + 0x10]
            fabs
            fcomp dword ptr [gOne]
            fnstsw ax
            test ah, 1
            je L0041552a
            mov eax, edx
            or eax, 0x1000000
            mov edx, eax
            shr eax, 1
            and edx, 0xfff3ffff
            and eax, 0x40000
            or edx, eax
            mov eax, dword ptr [ecx + 0x12e0]
            mov dword ptr [ecx + 0x12d0], edx
            mov dword ptr [ecx + 0x12dc], eax
            mov dword ptr [ecx + 0x12e0], esi
    L0041552a:
            fld dword ptr [ecx + 0x1340]
            fld st(0)
            fmulp st(1), st(0)
            mov esi, dword ptr [ecx + 0x12d0]
            mov edi, esi
            fmul dword ptr [gFloat_00589640]
            and edi, 0x40000
            fsub qword ptr [gMatchDouble_00589648]
            fst dword ptr [ecx + 0x12bc]
            jne L00415571
            mov eax, dword ptr [ecx + 0x12dc]
            cmp eax, ebp
            jge L00415571
            fstp st(0)
            mov dword ptr [ecx + 0x12c4], 1
            jmp L00415618
    L00415571:
            fld dword ptr [ecx + 0x1254]
            fld dword ptr [ecx + 0x1258]
            fmul dword ptr [gFloat_00589650]
            fxch st(1)
            fabs
            fxch st(1)
            fcompp
            fnstsw ax
            test ah, 1
            je L004155b5
            cmp ebx, 2
            jge L004155b5
            cmp ebx, ebp
            je L004155b5
            cmp dword ptr [ecx + 0x12c4], ebp
            je L004155b5
            mov eax, dword ptr [ecx + 0x12dc]
            cmp eax, ebp
            jge L004155b5
            fld dword ptr [gMatchFloat_00589654]
            jmp L004155d5
    L004155b5:
            mov eax, dword ptr [ecx + 0x12dc]
            cmp eax, ebp
            mov dword ptr [esp + 0x10], eax
            jl L004155cf
            fild dword ptr [esp + 0x10]
            fmul qword ptr [gMatchDouble_00589658]
            jmp L004155d5
    L004155cf:
            fld dword ptr [gMatchFloat_00589660]
    L004155d5:
            mov ebp, dword ptr [ecx + 0x18ac]
            mov edx, dword ptr [ecx + 0x4e0]
            fmul dword ptr [ecx + 0x4d4]
            cmp edx, 0xa
            fmul dword ptr [ebp*4 + gPower_starting_value]
            jle L0041560c
            add edx, -0xa
            mov dword ptr [esp + 0x10], edx
            fild dword ptr [esp + 0x10]
            fmul dword ptr [gMatchFloat_00589664]
            fsubr dword ptr [gOne]
            fmulp st(1), st(0)
    L0041560c:
            fadd st(0), st(1)
            xor ebp, ebp
            fstp dword ptr [ecx + 0x12bc]
            fstp st(0)
    L00415618:
            test esi, 0x80000
            jne L00415643
            cmp edi, ebp
            je L00415628
            cmp ebx, ebp
            je L00415643
    L00415628:
            cmp dword ptr [ecx + 0x12e0], ebp
            jg L00415643
            cmp eax, ebp
            jle L00415638
            cmp ebx, ebp
            je L00415643
    L00415638:
            mov dword ptr [ecx + 0x12c0], ebp
            jmp L004156cd
    L00415643:
            mov eax, dword ptr [ecx + 0x12e0]
            cmp eax, ebp
            jle L00415675
            cdq
            fld dword ptr [ecx + 0x12b0]
            and edx, 0xffff
            add eax, edx
            sar eax, 0x10
            mov dword ptr [esp + 0x10], eax
            fild dword ptr [esp + 0x10]
            fmulp st(1), st(0)
            fadd dword ptr [ecx + 0x12ac]
            fstp dword ptr [ecx + 0x12c0]
    L00415675:
            fld dword ptr [ecx + 0x12c0]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x40
            je L00415696
            mov edx, dword ptr [ecx + 0x12ac]
            mov dword ptr [ecx + 0x12c0], edx
            jmp L004156cd
    L00415696:
            fld dword ptr [ecx + 0x12b0]
            fmul dword ptr [esp + 0x20]
            fld dword ptr [ecx + 0x12ac]
            fadd dword ptr [ecx + 0x12b0]
            fxch st(1)
            fadd dword ptr [ecx + 0x12c0]
            fcom st(1)
            fstp dword ptr [ecx + 0x12c0]
            fnstsw ax
            test ah, 0x41
            jne L004156cb
            fstp dword ptr [ecx + 0x12c0]
            jmp L004156cd
    L004156cb:
            fstp st(0)
    L004156cd:
            cmp ebx, ebp
            je L004157d6
            fld dword ptr [ecx + 0x136c]
            fmul dword ptr [ecx + 0x12bc]
            fild dword ptr [esp + 0x14]
            fld dword ptr [ecx + 0x12c0]
            fcomp dword ptr [gFlyCarZero]
            fstp dword ptr [esp + 0x10]
            fdiv dword ptr [esp + 0x10]
            fst dword ptr [esp + 0x14]
            fstp dword ptr [ecx + 0x12b8]
            fnstsw ax
            test ah, 0x40
            jne L00415720
            mov eax, dword ptr [ecx + 0x1344]
            mov dword ptr [ecx + 0x1340], eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
            ret 4
    L00415720:
            fld dword ptr [ecx + 0x1340]
            fsub dword ptr [gOne]
            fcomp dword ptr [ecx + 0x1344]
            fnstsw ax
            test ah, 0x41
            je L00415756
            fld dword ptr [ecx + 0x1340]
            fsub dword ptr [gFloat_00589668]
            fcomp dword ptr [ecx + 0x1344]
            fnstsw ax
            test ah, 1
            je L004157d6
    L00415756:
            mov eax, dword ptr [ecx + 8]
            fld dword ptr [ecx + 0x1368]
            fmul dword ptr [eax + 4]
            fld dword ptr [ecx + 0x136c]
            fxch st(1)
            fdivr qword ptr [gZero]
            fxch st(1)
            fmul qword ptr [gMatchDouble_00589678]
            fdivr qword ptr [gZero]
            fxch st(1)
            fdiv dword ptr [esp + 0x10]
            fld dword ptr [ecx + 0x12bc]
            fxch st(2)
            fst dword ptr [esp + 0x18]
            fxch st(2)
            fmul dword ptr [esp + 0x20]
            fld dword ptr [ecx + 0x1340]
            fsub dword ptr [ecx + 0x1344]
            fxch st(3)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul qword ptr [gMatchDouble_00589670]
            fxch st(1)
            faddp st(2), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            fst dword ptr [esp + 0x20]
            fxch st(1)
            fstp dword ptr [esp + 0x20]
            fdiv dword ptr [esp + 0x20]
            fadd dword ptr [esp + 0x14]
            fstp dword ptr [ecx + 0x12b8]
    L004157d6:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
            ret 4
    }
#endif
}
#endif

// PrepareCars

// CalcGraphicalWheelStuff

// FinishCars

// GetNonCars

// GetNetPos

// MungeCarsMass

// AddDrag

// DragChildren

// DoCarStuff

// DoNonCarStuff

// RemoveFlyingCar

// RestoreFlyingCar

// GetDrivableOnList

// APTCPreCollision

// SetCollisionFlagsAndStuff

// APTCPostCollision

// APTCActiveHalted

// APTCPassiveActivated

// APTCChangedObjects

// ApplyPhysicsToCars

// MoveAndCollideCar

// MoveAndCollideNonCar

// ControlCar2

// ControlCar3

// ControlCar4

// ControlCar5

// ControlCar1

// SteeringSelfCentre

// NonCarSnapOff

// TestNonCarSnapOff

// TumbleObjectWithV

// TumbleObject

// MakeLiftGoUp

// NonCarCalcForce

// DoBumpiness

// SmashFacesWithWheels

// ConditionallyNoteSkid

// FUNCTION: CARMA2_HW 0x0041bd40
void C2_NAKED C2_HOOK_FASTCALL ConditionallyNoteSkid(tCar_spec* pCar, tFace_ref** faces, int pIndex) {
#ifndef CARPOCALYPSE2_MATCHING
    tFace_ref* face = faces[pIndex];
    br_material* material;
    br_vector3* pos;
    br_vector3 wheel;
    br_scalar d;

    if (face == NULL) {
        return;
    }
    material = face->material;
    if (material != NULL) {
        if (material->colour_map != NULL && material->colour_map->type == 0x12) {
            return;
        }
        if (material->identifier != NULL && strlen(material->identifier) == 11 && material->identifier[5] == '|') {
            return;
        }
    }
    if (pCar->new_skidding & (1 << pIndex)) {
        return;
    }
    pCar->new_skidding |= 1 << pIndex;
    /* the wheel's contact point, nudged outwards, projected onto the face under it */
    wheel.v[0] = (pCar->wpos[pIndex].v[0] - ((pIndex & 1) ? gFloat_005897fc : gFloat_00589800)) * gFloat_005896d4;
    wheel.v[1] = (pCar->wpos[pIndex].v[1] - pCar->oldd[pIndex]) * gFloat_005896d4;
    wheel.v[2] = pCar->wpos[pIndex].v[2] * gFloat_005896d4;
    pos = &pCar->special_start[pIndex]; /* SkidMark takes it from here to prev_skid_pos */
    BrMatrix34ApplyP(pos, &wheel, &pCar->collision_info->transform_matrix);
    d = (face->v[0].v[0] - pos->v[0]) * face->normal.v[0]
        + (face->v[0].v[1] - pos->v[1]) * face->normal.v[1]
        + (face->v[0].v[2] - pos->v[2]) * face->normal.v[2];
    pos->v[0] += face->normal.v[0] * d;
    pos->v[1] += face->normal.v[1] * d;
    pos->v[2] += face->normal.v[2] * d;
#else
    __asm {
            sub esp, 0x10
            push ebx
            mov ebx, dword ptr [esp + 0x18]
            push ebp
            push esi
            mov eax, dword ptr [edx + ebx*4]
            push edi
            test eax, eax
            mov dword ptr [esp + 0x10], edx
            mov ebp, ecx
            je L0041bec5
            mov eax, dword ptr [eax]
            test eax, eax
            je L0041bd99
            mov ecx, dword ptr [eax + 0x40]
            test ecx, ecx
            je L0041bd73
            cmp byte ptr [ecx + 0x2c], 0x12
            je L0041bec5
    L0041bd73:
            test eax, eax
            je L0041bd99
            mov edx, dword ptr [eax + 4]
            test edx, edx
            je L0041bd99
            mov edi, edx
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            dec ecx
            cmp ecx, 0xb
            jne L0041bd99
            cmp byte ptr [edx + 5], 0x7c
            je L0041bec5
    L0041bd99:
            mov eax, dword ptr [ebp + 0x159c]
            mov edx, 1
            mov ecx, ebx
            shl edx, cl
            test eax, edx
            jne L0041bec5
            or eax, edx
            mov dword ptr [ebp + 0x159c], eax
            lea eax, [ebx + 0x183]
            test bl, 1
            je L0041bdd2
            lea eax, [eax + eax*2]
            fld dword ptr [ebp + eax*4]
            fsub dword ptr [gFloat_005897fc]
            jmp L0041bddf
    L0041bdd2:
            lea ecx, [eax + eax*2]
            fld dword ptr [ebp + ecx*4]
            fsub dword ptr [gFloat_00589800]
    L0041bddf:
            fmul dword ptr [gFloat_005896d4]
            lea eax, [ebx + ebx*2]
            mov edx, dword ptr [ebp + 8]
            add edx, 0x8c
            lea ecx, [esp + 0x14]
            fld dword ptr [ebp + eax*4 + 0x1228]
            fsub dword ptr [ebp + ebx*4 + 0x1264]
            fld dword ptr [ebp + eax*4 + 0x122c]
            lea esi, [ebp + eax*4]
            push edx
            fmul dword ptr [gFloat_005896d4]
            fxch st(1)
            fmul dword ptr [gFloat_005896d4]
            fxch st(2)
            fstp dword ptr [esp + 0x18]
            fxch st(1)
            fstp dword ptr [esp + 0x1c]
            lea edi, [esi + 0x15ac]
            push ecx
            fstp dword ptr [esp + 0x24]
            push edi
            call BrMatrix34ApplyP
            mov edx, dword ptr [esp + 0x1c]
            lea ecx, [ebx + 0x1cf]
            add esp, 0xc
            mov eax, dword ptr [edx + ebx*4]
            lea ecx, [ecx + ecx*2]
            fld dword ptr [eax + 8]
            fld dword ptr [eax + 0x38]
            fld dword ptr [eax + 0xc]
            _emit 0xd9
        _emit 0x07
            fld dword ptr [eax + 0x3c]
            fxch st(3)
            fmulp st(4), st(0)
            fld dword ptr [eax + 0x34]
            fld dword ptr [ebp + ecx*4]
            fxch st(4)
            fmulp st(3), st(0)
            fxch st(2)
            lea ebp, [ebp + ecx*4]
            faddp st(4), st(0)
            fld dword ptr [eax + 0x3c]
            fld dword ptr [eax + 4]
            fmul dword ptr [eax + 0x34]
            faddp st(5), st(0)
            fld dword ptr [esi + 0x15b0]
            fxch st(3)
            fmulp st(2), st(0)
            fmulp st(3), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fmul dword ptr [eax + 0x38]
            fld dword ptr [eax + 0x34]
            fxch st(1)
            faddp st(2), st(0)
            fxch st(1)
            fsubp st(2), st(0)
            fmul st(0), st(1)
            _emit 0xd8
        _emit 0x07
            _emit 0xd9
        _emit 0x1f
            mov eax, dword ptr [edx + ebx*4]
            fld dword ptr [eax + 0x38]
            fmul st(0), st(1)
            fadd dword ptr [esi + 0x15b0]
            fstp dword ptr [esi + 0x15b0]
            mov ecx, dword ptr [edx + ebx*4]
            fld dword ptr [ecx + 0x3c]
            fmul st(0), st(1)
            _emit 0xd8
        _emit 0x45
        _emit 0x00
            _emit 0xd9
        _emit 0x5d
        _emit 0x00
            fstp st(0)
    L0041bec5:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x10
            ret 4
            nop
    }
#endif
}

// NudgeObject

/* MSVC5 has no __declspec(noinline); keep CalcForce's helper calls out-of-line. */
#pragma inline_depth(0)

#ifdef CARPOCALYPSE2_MATCHING
/* Retail stores CalcForce's wheel-force switch table at the end of the function
 * (0x41bd24) with absolute addresses of labels inside CalcForce. Inline asm
 * cannot emit relocatable dwords and VC5 drops symbol+offset addends in static
 * initializers, so route each entry through a naked thunk: the jmp disp32 keeps
 * the addend (retail: start + 0x26e0/0x2555/0x261c/0x2437). The out-of-line
 * table also keeps the matching build's dispatch position-independent. */
__declspec(naked) static void CalcForce_case0(void) {
 __asm { jmp CalcForce+0x26e0 } }
__declspec(naked) static void CalcForce_case1(void) {
 __asm { jmp CalcForce+0x2555 } }
__declspec(naked) static void CalcForce_case2(void) {
 __asm { jmp CalcForce+0x261c } }
__declspec(naked) static void CalcForce_case3(void) {
 __asm { jmp CalcForce+0x2437 } }

// GLOBAL: CARMA2_HW 0x0041bd24
static void* const gCalcForce_jump_table[4] = {
    (void*)CalcForce_case0,
    (void*)CalcForce_case1,
    (void*)CalcForce_case2,
    (void*)CalcForce_case3,
};
#endif

// FUNCTION: CARMA2_HW 0x00418850
void C2_NAKED C2_HOOK_FASTCALL CalcForce(tCar_spec* pCar, br_scalar pDt) {
#ifndef CARPOCALYPSE2_MATCHING
    int i;
    int j;
    int normnum;
    int vol_mod;
    int count;
    int best_index;
    int ffb_force;
    br_scalar force[4];
    br_scalar d[4];
    tFace_ref* collected[4];
    br_scalar dd[4];
    br_scalar rt[4];
    br_scalar val[4];
    br_scalar best;
    br_scalar wheelratio;
    br_scalar k;
    br_scalar ts;
    br_scalar ts2;
    br_scalar ts3;
    br_scalar ts4;
    br_scalar maxfl;
    br_scalar maxfr;
    br_scalar friction_number;
    br_scalar deltaomega;
    br_scalar lateral_speed;
    br_scalar direction; /* +1 forwards, -1 backwards (esp+0x24) */
    br_scalar yaw_inertia;
    br_vector3 velocity_car_space_ws;
    br_scalar v98;
    br_scalar v99;
    br_scalar v87;
    br_scalar v106;
    br_scalar v108;
    br_scalar v109;
    br_scalar v116;
    br_scalar v125;
    br_scalar v128;
    br_scalar v129;
    br_scalar v134;
    br_scalar v135;
    br_scalar pV;
    br_scalar fl_oil_factor;
    br_scalar fr_oil_factor;
    br_scalar rl_oil_factor;
    br_scalar rr_oil_factor;
    int delta;
    br_vector3 b;
    br_vector3 f;
    br_vector3 B;
    br_vector3 v;
    br_vector3 tv;
    br_vector3 tmp;
    br_vector3 ray_dir;
    br_vector3 ray_dir_obj;
    br_vector3 ray_end;
    br_vector3 normal;
    br_vector3 nor2;
    br_vector3 vplane;
    br_vector3 rightplane;
    br_vector3 a;
    br_vector3 v103;
    br_vector3 v136;
    br_vector3 v123;
    br_vector3 norm[4];
    br_vector3 ray_pos[4];
    br_vector3 contact[4];
    br_vector3 wheel_pos[4];
    br_bounds bounds;
    tFace_ref* faces[4];
    tPhysics_object* objs[4];
    tPhysics_object* pObj;
    tPhysics_object** pList;
    tFace_ref* pFace;
    br_matrix34* mat;
    tSpecial_volume* vol;
    tMaterial_modifiers* mat_list;
    br_scalar* pd;
    static br_scalar stop_timer;
    static br_scalar slide_dist;

    B.v[0] = 0.f;
    B.v[1] = 0.f;
    B.v[2] = 0.f;
    pCar->curvature = pCar->curvature + pCar->field_0x1260;
    pCar->field_0x195c = 0;
    vol = pCar->collision_info->last_special_volume;
    wheelratio = (pCar->wpos[2].v[2] - pCar->centre_of_mass_world_scale.v[2])
        / (pCar->wpos[0].v[2] - pCar->centre_of_mass_world_scale.v[2]);
    faces[0] = NULL;
    faces[1] = NULL;
    faces[2] = NULL;
    faces[3] = NULL;
    normnum = 0;
    objs[0] = NULL;
    objs[1] = NULL;
    objs[2] = NULL;
    objs[3] = NULL;
    vol_mod = 0;
    f.v[0] = 0.f;
    f.v[1] = 0.f;
    f.v[2] = 0.f;
    mat = &pCar->car_master_actor->t.t.mat;
    b.v[0] = -mat->m[1][0];
    b.v[1] = -mat->m[1][1];
    b.v[2] = -mat->m[1][2];
    v.v[0] = pCar->collision_info->v.v[0] * 6.9;
    v.v[1] = pCar->collision_info->v.v[1] * 6.9;
    v.v[2] = pCar->collision_info->v.v[2] * 6.9;
    pCar->road_normal.v[0] = 0.f;
    pCar->road_normal.v[1] = 0.f;
    pCar->road_normal.v[2] = 0.f;
    for (i = 0; i < 4; i++) {
        BrMatrix34ApplyP(&wheel_pos[i], &pCar->wpos[i], mat);
    }
    k = (pCar->susp_height[0] < pCar->susp_height[1] ? pCar->susp_height[0] : pCar->susp_height[1]) - (-0.5);
    d[0] = 2.f;
    d[1] = 2.f;
    BrVector3Scale(&tmp, &b, k);
    d[2] = 2.f;
    d[3] = 2.f;
    for (i = 0; i < 4; i++) {
        BrVector3InvScale(&ray_pos[i], &wheel_pos[i], WORLD_SCALE);
    }
    BrVector3InvScale(&ray_dir, &tmp, WORLD_SCALE);
    for (i = pCar->collision_info->box_face_start, pFace = &gFace_list__car[i];
            i < pCar->collision_info->box_face_end;
            i++, pFace++) {
        if (gUNK_006793d0 != 0 && (pFace->flags & 0x80) != 0) {
            continue;
        }
        MultiRayCheckSingleFace(4, pFace, ray_pos, &ray_dir, &normal, rt);
        for (j = 0; j < 4; j++) {
            if (rt[j] < d[j]) {
                faces[j] = pFace;
                d[j] = rt[j];
                BrVector3Copy(&pCar->nor[j], &normal);
            }
        }
    }
    bounds.max = ray_pos[0];
    bounds.min = ray_pos[0];
    for (i = 1; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            if (ray_pos[i].v[j] < bounds.min.v[j]) {
                bounds.min.v[j] = ray_pos[i].v[j];
            }
            if (bounds.max.v[j] < ray_pos[i].v[j]) {
                bounds.max.v[j] = ray_pos[i].v[j];
            }
        }
    }
    for (j = 0; j < 3; j++) {
        if (ray_dir.v[j] < 0.f) {
            bounds.min.v[j] = bounds.min.v[j] + ray_dir.v[j];
        } else {
            bounds.max.v[j] = bounds.max.v[j] + ray_dir.v[j];
        }
    }
    for (i = 0, pList = gDrivable_on_list; i < (int)gDrivable_on_count; i++, pList++) {
        pObj = *pList;
        if (!BoundsOverlapTest__finteray(&bounds, &pObj->field_0xf4)) {
            continue;
        }
        BrMatrix34TApplyV(&ray_dir_obj, &ray_dir, &pObj->transform_matrix);
        if (pObj->shape == NULL) {
            continue;
        }
        for (;;) {
            for (j = 0; j < 4; j++) {
                DrMatrix34ApplyLPInverse(&tmp, &ray_pos[j], &pObj->transform_matrix);
                ray_end.v[0] = ray_dir_obj.v[0] + tmp.v[0];
                ray_end.v[1] = ray_dir_obj.v[1] + tmp.v[1];
                ray_end.v[2] = ray_dir_obj.v[2] + tmp.v[2];
                ShapeRayCast(&tmp, &ray_end, (const tPhysics_shape*)pObj->shape, (br_vector3*)rt, &ts, &normal);
                if (ts < d[j]) {
                    normal.v[0] = -normal.v[0];
                    normal.v[1] = -normal.v[1];
                    normal.v[2] = -normal.v[2];
                    BrMatrix34ApplyV(&normal, &normal, &pObj->transform_matrix);
                    d[j] = ts;
                    faces[j] = NULL;
                    objs[j] = pObj;
                }
            }
            if (pObj->next == NULL) {
                break;
            }
            pObj = (tPhysics_object*)pObj->next;
        }
    }
    if (pCar->collision_info->last_special_volume != NULL
        && pCar->collision_info->last_special_volume->material_modifier_index != 0) {
        vol_mod = pCar->collision_info->last_special_volume->material_modifier_index;
    }
    mat_list = gFriction_materials;
    for (i = 0, j = 0; j < 0x30; i++, j += 0xc) {
        pd = &d[i];
        *pd = *pd * k;
        ts = *pd;
        if (faces[i] != NULL
                && faces[i]->material != NULL
                && faces[i]->material->identifier != NULL) {
            pCar->material_index[i] = vol_mod != 0
                ? vol_mod
                : (signed char)faces[i]->material->identifier[0] - '/';
            if (pCar->material_index[i] < 0 || pCar->material_index[i] > 0xb) {
                pCar->material_index[i] = 0;
            }
            if (strlen(faces[i]->material->identifier) == 0xb
                    && faces[i]->material->identifier[5] == '|') {
                pCar->oil_remaining[i] = 0.f;
            }
        } else {
            pCar->material_index[i] = 0;
        }
        BrMatrix34TApplyV(&norm[i], &pCar->nor[i], mat);
        if (mat_list[pCar->material_index[i]].bumpiness != 0.f) {
            br_scalar tv0 = pCar->nor[i].v[0] * *pd;
            br_scalar tv2 = pCar->nor[i].v[2] * *pd;
            {
                int x = abs((int)(512.f * (tv0 + wheel_pos[i].v[0])));
                int y = abs((int)(512.f * (wheel_pos[i].v[2] + tv2)));
                x = x % 2048;
                y = y % 2048;
                if (x > 1024) {
                    x = 2048 - x;
                }
                if (y > 1024) {
                    y = 2048 - y;
                }
                if (x + y > 1024) {
                    delta = 2048 - x - y;
                } else {
                    delta = x + y;
                }
                delta = delta - 400;
                if (delta < 0) {
                    delta = 0;
                }
            }
            d[i] = delta * mat_list[pCar->material_index[i]].bumpiness / 42400.f
                * norm[i].v[1] + *pd;
        }
        if (*pd < -0.5f
                || pCar->wheel_dam_offset[i ^ 2] * 6.9 + pCar->susp_height[i / 2] < *pd) {
            force[i] = 0.f;
            d[i] = pCar->susp_height[i / 2];
        } else {
            BrVector3Accumulate(&pCar->road_normal, &norm[i]);
            normnum++;
            d[i] = d[i] - pCar->wheel_dam_offset[i ^ 2] * 6.9;
            force[i] = (pCar->susp_height[i / 2] - d[i]) * pCar->sk[i / 2];
            force[i] = force[i] - (d[i] - pCar->oldd[i]) / pDt * pCar->sb[i / 2];
            if (pCar->susp_height[i / 2] == pCar->oldd[i]
                && pCar->nor[i].v[0] * v.v[0] + pCar->nor[i].v[1] * v.v[1] + pCar->nor[i].v[2] * v.v[2] > -0.01f
                && pCar->collision_info->M * 5.f < force[i]) {
                d[i] = pCar->susp_height[i / 2];
                force[i] = pCar->collision_info->M * 5.f;
            }
            if (force[i] < 0.f) {
                force[i] = 0.f;
            }
            B.v[1] = force[i] + B.v[1];
            f.v[0] = f.v[0] - (pCar->wpos[i].v[2] - pCar->centre_of_mass_world_scale.v[2]) * force[i];
            f.v[2] = (pCar->wpos[i].v[0] - pCar->centre_of_mass_world_scale.v[0]) * force[i] + f.v[2];
        }
        dd[i] = pCar->oldd[i] - d[i];
        pCar->oldd[i] = d[i];
        if (objs[i] == NULL || force[i] == 0.f) {
            continue;
        }
        pCar->field_0x195c = (unsigned int)objs[i];
        if (objs[i]->disable_move_rotate != 0
                && objs[i]->owner != NULL
                && objs[i]->flags_0x238 == 1
                && ((tNon_car_spec*)objs[i]->owner)->driver <= 5
                && (((tNon_car_spec*)objs[i]->owner)->flags & 0x10000) != 0) {
            continue;
        }
        objs[i]->disable_move_rotate = 0;
        /* retail 0x4192d4..0x4192f8: the wheel's impulse, divided by the mass of the
         * object it stands on for the velocity (not for the torque below) */
        ts = force[i] * (1.0 / 6.9) * pDt;
        BrVector3Scale(&tmp, &b, ts / objs[i]->M);
        objs[i]->v.v[0] = tmp.v[0] + objs[i]->v.v[0];
        objs[i]->v.v[1] = tmp.v[1] + objs[i]->v.v[1];
        objs[i]->v.v[2] = tmp.v[2] + objs[i]->v.v[2];
        if (gUNK_006793d0 == 2) {
            pCar->collision_info->field_0x49c = gPHIL_last_physics_tick + 0x28;
        }
        if ((objs[i]->flags & 0x800) == 0) {
            /* retail 0x419341..0x419480: turn the normal impulse applied at
             * the wheel contact into angular velocity on the hit object. */
            BrMatrix34ApplyP(&a, &objs[i]->cmpos, &objs[i]->transform_matrix);
            a.v[0] = wheel_pos[i].v[0] * (1.0 / WORLD_SCALE_D) - a.v[0];
            a.v[1] = wheel_pos[i].v[1] * (1.0 / WORLD_SCALE_D) - a.v[1];
            a.v[2] = wheel_pos[i].v[2] * (1.0 / WORLD_SCALE_D) - a.v[2];
            tmp.v[0] = ts * (a.v[1] * b.v[2] - a.v[2] * b.v[1]);
            tmp.v[1] = ts * (a.v[2] * b.v[0] - a.v[0] * b.v[2]);
            tmp.v[2] = ts * (a.v[0] * b.v[1] - a.v[1] * b.v[0]);
            BrMatrix34TApplyV(&a, &tmp, &objs[i]->transform_matrix);
            for (j = 0; j < 3; j++) {
                objs[i]->omega.v[j] += a.v[j] / objs[i]->I.v[j];
            }
        }
    }
    if (objs[0] != NULL
            && objs[0] == objs[1]
            && objs[0] == objs[2]
            && objs[0] == objs[3]
            && objs[0]->owner != NULL
            && objs[0]->flags_0x238 == 1
            && ((tNon_car_spec*)objs[0]->owner)->driver <= 5
            && (((tNon_car_spec*)objs[0]->owner)->flags & 0x10000) != 0
            && (((tNon_car_spec*)objs[0]->owner)->flags & 0x40000) != 0
            && (((tNon_car_spec*)objs[0]->owner)->flags & 0xff) == 0
            && (((tNon_car_spec*)objs[0]->owner)->flags & 0xff00) == 0
            && ((tNon_car_spec*)objs[0]->owner)->field_0xf8 == 0
            && gUNK_006793d0 != 3) {
        ((tNon_car_spec*)objs[0]->owner)->flags = (((tNon_car_spec*)objs[0]->owner)->flags & 1) | 1;
    }
    if (pCar->collision_info->disable_move_rotate != 0 && normnum == 0) {
        goto steer_centre;
    }
    if (pCar->collision_info->disable_move_rotate != 0) {
        SetCollisionInfoDoNothingChain(pCar->collision_info, 0);
    }
    if (pCar == NULL || pCar->driver <= 5 || pCar->wall_climber_mode == 0
            || (pCar->road_normal.v[0] == 0.f && pCar->road_normal.v[1] == 0.f && pCar->road_normal.v[2] == 0.f)) {
        friction_number = 1.f;
        if (vol != NULL) {
            friction_number = (1.f - vol->gravity_multiplier) * pCar->collision_info->water_depth_factor;
            if (pCar->underwater_ability != 0) {
                friction_number = friction_number * 0.6f;
            }
            friction_number = 1.f - friction_number;
        }
        friction_number = friction_number * gGravity_multiplier * 10.f;
        /* retail 0x41bcbd..0x41bcea: the per-step gravity velocity the physics solver adds (field_0x54);
         * it follows water depth and the gravity multiplier */
        pCar->collision_info->field_0x54.v[0] = 0.f;
        pCar->collision_info->field_0x54.v[1] = -(friction_number * pDt) * (1.f / WORLD_SCALE);
        pCar->collision_info->field_0x54.v[2] = 0.f;
        B.v[0] = B.v[0] - mat->m[0][1] * pCar->collision_info->M * friction_number;
        B.v[1] = B.v[1] - mat->m[1][1] * pCar->collision_info->M * friction_number;
        B.v[2] = B.v[2] - mat->m[2][1] * pCar->collision_info->M * friction_number;
    } else {
        BrVector3Normalise(&tmp, &pCar->road_normal);
        BrVector3Scale(&tmp, &tmp, -(pCar->collision_info->M * 10.0f));
        BrVector3Accumulate(&B, &tmp);
    }
steer_centre:
    if (pCar != NULL && pCar->driver >= 7) {
        if (pCar->curvature > pCar->maxcurve) {
            pCar->curvature = pCar->maxcurve;
        }
        if (pCar->curvature < -pCar->maxcurve) {
            pCar->curvature = -pCar->maxcurve;
        }
        if (!(pCar->keys.left || pCar->keys.right || pCar->keys.holdw)
            && (gUNK_0074cf98 != 0
                || (pCar->joystick.left <= 0 && pCar->joystick.right <= 0))
            && (pCar->oldd[2] < pCar->susp_height[1] || pCar->oldd[3] < pCar->susp_height[1])) {
            ts = -((pCar->collision_info->omega.v[2] * pCar->road_normal.v[2]
                        + pCar->collision_info->omega.v[1] * pCar->road_normal.v[1]
                        + pCar->collision_info->omega.v[0] * pCar->road_normal.v[0])
                * (pDt / (pCar->wpos[0].v[2] - pCar->wpos[2].v[2])));
            ts2 = -(pCar->curvature * pDt);
            /* retail 0x4197c0..0x4197f4: the yaw-based correction ts is kept only when it is at
             * least as large as the curvature decay ts2 and has the same sign */
            if (fabs(ts) < fabs(ts2) || ts * ts2 < 0.f) {
                ts = ts2;
            }
            if (gKey_mapping[47] < 143 || gKey_mapping[48] < 143) {
                pCar->curvature += ts;
                if (pCar->curvature * ts > 0.f) {
                    pCar->curvature = 0.f;
                }
            }
            ffb_force = (int)(ts * 240000.f);
        } else {
            ffb_force = 0;
        }
        if (pCar->driver == eDriver_local_human) {
            SetJoystickFFBSteeringForce(ffb_force - (int)((dd[2] - dd[3]) * -30000.f));
        }
    }
    if (normnum != 0) {
        count = 0;
        best_index = -1;
        best = 0.f;
        for (i = 0; i < 4; i++) {
            pFace = faces[i];
            if (pFace == NULL || pFace->material == NULL
                    || pFace->material->identifier == NULL) {
                continue;
            }
            if (strlen(pFace->material->identifier) != 0xb
                    || pFace->material->identifier[5] != '|') {
                continue;
            }
            for (j = 0; j < count; j++) {
                if (collected[j] == pFace) {
                    break;
                }
            }
            if (j != count) {
                continue;
            }
            contact[count].v[0] = -pCar->oldd[i] * mat->m[1][0];
            contact[count].v[1] = -pCar->oldd[i] * mat->m[1][1];
            contact[count].v[2] = -pCar->oldd[i] * mat->m[1][2];
            val[count] = force[i] * 0.04f;
            contact[count].v[0] += wheel_pos[i].v[0];
            contact[count].v[1] += wheel_pos[i].v[1];
            contact[count].v[2] += wheel_pos[i].v[2];
            if (val[count] > best) {
                best = val[count];
                best_index = count;
            }
            collected[count] = pFace;
            count++;
        }
        if (best_index >= 0) {
            BrVector3InvScale(&contact[best_index], &contact[best_index], WORLD_SCALE);
            tv.v[0] = -val[best_index] * mat->m[1][0];
            tv.v[1] = -val[best_index] * mat->m[1][1];
            tv.v[2] = -val[best_index] * mat->m[1][2];
            SmashEnvironment(pCar->collision_info,
                (undefined4*)collected[best_index],
                val[best_index], &contact[best_index],
                &pCar->collision_info->v, &tv, 0, 0);
        }
        FlushSmashQueue(1);
        BrVector3NormaliseQuick(&pCar->road_normal, &pCar->road_normal);
        /* retail 0x419b16..0x419bae: from here on CalcForce works with the car-space velocity in
         * world-scale units (collision_info->velocity_car_space * 6.9, esp+0xb0) */
        BrVector3Scale(&velocity_car_space_ws, &pCar->collision_info->velocity_car_space, WORLD_SCALE);
        friction_number = pCar->road_normal.v[1] * mat->m[1][1]
            + pCar->road_normal.v[2] * mat->m[2][1]
            + pCar->road_normal.v[0] * mat->m[0][1];
        if (pCar->driver > 5 && pCar->wall_climber_mode != 0) {
            friction_number = 1.f;
        }
        friction_number = mat_list[pCar->material_index[0]].down_force * friction_number;
        if (friction_number > 0.f) {
            friction_number = fabs(velocity_car_space_ws.v[2])
                * pCar->collision_info->M * 10.0 * friction_number / pCar->downforce_to_weight;
            if (pCar->collision_info->M * 10.0 < friction_number) {
                friction_number = pCar->collision_info->M * 10.0;
            }
            if (pCar->number_of_wheels_on_ground == 4
                && pCar->oldd[2] == pCar->susp_height[1]
                && pCar->oldd[3] == pCar->susp_height[1]) {
                br_vector3 pos;
                br_vector3 delta;
                br_material* material;

                pos.v[0] = (mat->m[3][0] + mat->m[2][0] * pCar->wpos[2].v[2]) * (1.f / WORLD_SCALE);
                pos.v[1] = (mat->m[3][1] + mat->m[2][1] * pCar->wpos[2].v[2]) * (1.f / WORLD_SCALE);
                pos.v[2] = (mat->m[3][2] + mat->m[2][2] * pCar->wpos[2].v[2]) * (1.f / WORLD_SCALE);
                delta.v[0] = b.v[0] * (pCar->wpos[0].v[2] - pCar->wpos[2].v[2]) * (1.f / WORLD_SCALE);
                delta.v[1] = b.v[1] * (pCar->wpos[0].v[2] - pCar->wpos[2].v[2]) * (1.f / WORLD_SCALE);
                delta.v[2] = b.v[2] * (pCar->wpos[0].v[2] - pCar->wpos[2].v[2]) * (1.f / WORLD_SCALE);
                ActorFindFace(&pos, &delta, gTrack_actor, &nor2, &ts, &material, NULL);
                if (ts > 1.f) {
                    pCar->field_0x12a8 = 1;
                }
            }
            if (pCar->field_0x12a8 != 0
                && (pCar->oldd[2] < pCar->susp_height[1] || pCar->oldd[3] < pCar->susp_height[1])) {
                pCar->field_0x12a8 = 0;
            }
            if (pCar->field_0x12a8 != 0) {
                friction_number = friction_number
                    * ((pCar->wpos[2].v[2] - pCar->centre_of_mass_world_scale.v[2])
                        / (pCar->wpos[2].v[2] - pCar->wpos[0].v[2]));
                f.v[0] = f.v[0]
                    + (pCar->wpos[0].v[2] - pCar->centre_of_mass_world_scale.v[2]) * friction_number;
            }
            B.v[1] = B.v[1] - friction_number;
        }
        ts2 = BrVector3Dot(&velocity_car_space_ws, &pCar->road_normal);
        vplane.v[0] = velocity_car_space_ws.v[0] - ts2 * pCar->road_normal.v[0];
        vplane.v[1] = velocity_car_space_ws.v[1] - ts2 * pCar->road_normal.v[1];
        vplane.v[2] = velocity_car_space_ws.v[2] - ts2 * pCar->road_normal.v[2];
        if (vplane.v[2] < 0.f) {
            ts = 1.f;
        } else {
            ts = -1.f;
        }
        ts2 = BrVector3Length(&vplane);
        direction = ts;
        deltaomega = ts2 * pCar->curvature * ts;
        deltaomega = deltaomega - BrVector3Dot(&pCar->collision_info->omega, &pCar->road_normal);
        BrVector3Set(&v103, pCar->road_normal.v[1], -pCar->road_normal.v[0], 0.f);
        BrVector3Normalise(&v103, &v103);
        /* retail 0x41a02a..0x41a053: C2 keeps the yaw inertia in physics units; CalcForce scales it by
         * 47.61 (= WORLD_SCALE^2) and keeps the product (esp+0x40) for the grip-limit block below */
        yaw_inertia = pCar->collision_info->I.v[1] * 47.61f;
        friction_number = yaw_inertia / pDt * deltaomega;
        ts = friction_number / (pCar->wpos[2].v[2] - pCar->wpos[0].v[2]);
        v108 = ts;
        v109 = -ts;
        BrVector3Set(&rightplane, 0.f, pCar->road_normal.v[2], -pCar->road_normal.v[1]);
        BrVector3Normalise(&rightplane, &rightplane);
        v99 = pCar->acc_force;
        friction_number = BrVector3Dot(&rightplane, &vplane);
        /* retail keeps this dot product in its own slot (esp+0xbc); v108 (esp+0x44) still holds the
         * yaw correction ts from above, which the friction force is added to below */
        lateral_speed = BrVector3Dot(&v103, &vplane);
        ts2 = fabs(lateral_speed);
        friction_number = (pCar->wpos[0].v[2] - pCar->centre_of_mass_world_scale.v[2]) * friction_number * fabs(pCar->curvature);
        if (pCar->curvature <= 0.f) {
            friction_number = lateral_speed - friction_number;
        } else {
            friction_number = lateral_speed + friction_number;
        }
        friction_number = -(pCar->collision_info->M / pDt * friction_number);
        friction_number = friction_number - BrVector3Dot(&B, &v103);
        friction_number = friction_number / (1.0 - wheelratio);
        v108 = friction_number + v108;
        v109 = -wheelratio * friction_number + v109;
        friction_number = (pCar->wpos[0].v[2] - pCar->wpos[2].v[2]) * v108;
        v98 = friction_number * pCar->curvature;
        friction_number = BrVector3Dot(&velocity_car_space_ws, &rightplane) * pCar->collision_info->M / pDt;
        v129 = BrVector3Dot(&rightplane, &B) + friction_number;
        v128 = pCar->mu.v[0] * pCar->brake_force / (pCar->mu.v[1] / pCar->traction_multiplier + pCar->mu.v[0]);
        v125 = pCar->brake_force - v128;
        ts = (pCar->damage_units[7].damage_level + pCar->damage_units[6].damage_level) / 2;
        if (ts > 20.f) {
            v128 = (1.f - (ts - 20.f) / 80.f) * (1.f - (ts - 20.f) / 80.f) * v128;
        }
        ts = (pCar->damage_units[5].damage_level + pCar->damage_units[4].damage_level) / 2;
        if (ts > 20.f) {
            v125 = (1.f - (ts - 20.f) / 80.f) * (1.f - (ts - 20.f) / 80.f) * v125;
        }
        ts2 = (force[1] + force[0]) * pCar->rolling_resistance + v128;
        v106 = (force[2] + force[3]) * pCar->steerable_rolling_resistance + v125;
        v128 = pCar->wpos[0].v[2] - pCar->wpos[2].v[2];
        v128 = sqrt(v128 * v128 * pCar->curvature * pCar->curvature + 1.0);
        v106 = v106 / v128;
        v134 = v106 + ts2;
        if (fabs(v129) < fabs(v134)) {
            ts2 = v129 / v134 * ts2;
            v106 = v129 / v134 * v106;
        }
        if ((v106 + ts2) * v129 < 0.f) {
            ts2 = -ts2;
            v106 = -v106;
        }
        v129 = v129 - (ts2 + v106);
        v99 = v99 - ts2;
        if (pCar->keys.brake
                && pCar->damage_units[7].damage_level < 60
                && pCar->damage_units[6].damage_level < 60) {
            v99 = v99 - v129;
            pCar->gear = 0;
        }
        v99 = v99 / pCar->traction_multiplier;
        v135 = sqrt(v99 * v99 + v109 * v109) / 2.0;
        GetOilFrictionFactors(pCar, &fl_oil_factor, &fr_oil_factor, &rl_oil_factor, &rr_oil_factor);
        for (i = 0; i < 4; i++) {
            if (pCar->oil_remaining[i] != 0.f) {
                ConditionallyNoteSkid(pCar, faces, i);
            }
        }
        if (pCar->driver <= 5) {
            v116 = 1.f;
        } else {
            v116 = pCar->grip_multiplier;
        }
        BrVector3Sub(&a, &pCar->wpos[0], &pCar->centre_of_mass_world_scale);
        BrVector3Cross(&a, &pCar->collision_info->omega, &a);
        BrVector3Accumulate(&a, &velocity_car_space_ws);
        if (pCar != NULL && pCar->driver >= eDriver_net_human
            && (((pCar->keys.left || pCar->joystick.left > 0x8000) && pCar->curvature > 0.f && deltaomega > 0.1 && a.v[0] > 0.f)
                || ((pCar->keys.right || pCar->joystick.right > 0x8000) && pCar->curvature < 0.f && deltaomega < 0.1 && a.v[0] < 0.f))
            && direction > 0.f) {
            friction_number = pCar->mu.v[0];
        } else {
            friction_number = pCar->mu.v[2];
            ts2 = fabs(a.v[0]) / 10.f;
            if (ts2 > 1.f) {
                ts2 = 1.f;
            }
            friction_number = (pCar->mu.v[2] - pCar->mu.v[0]) * ts2 + friction_number;
        }
        maxfl = sqrt(force[0]) * friction_number * (rl_oil_factor * v116) * mat_list[pCar->material_index[0]].tyre_road_friction;
        maxfr = sqrt(force[1]) * friction_number * (rr_oil_factor * v116) * mat_list[pCar->material_index[1]].tyre_road_friction;
        pCar->max_force_rear = maxfr + maxfl;
        if (rl_oil_factor == 1.f && rr_oil_factor == 1.f && pCar->traction_control
                && v135 * 2.f > pCar->max_force_rear && pCar->acc_force > 0.f
                && (pCar == NULL || pCar->driver < eDriver_net_human
                    || (pCar->target_revs > 1000.f && pCar->gear > 0))) {
            ts2 = v99;
            if (v99 * v99 <= v135 * v135 * 4.f) {
                v87 = sqrt(v135 * v135 * 4.f - v99 * v99);
            } else {
                v87 = 0.f;
            }
            if (pCar->max_force_rear <= v87) {
                pCar->torque = -(pCar->revs * pCar->revs / 100000000.f) - 0.1f;
            } else {
                /* retail: the 0.99 factor goes on the grip limit, not on the result */
                float grip = pCar->max_force_rear * 0.99f;
                float v177 = grip > v87 ? sqrt(grip * grip - v87 * v87) : 0.f;
                ts3 = ts2 < 0.f ? -1.f : 1.f;
                ts4 = ts2 - ts3 * v177;
                if (fabs(ts2) > fabs(ts4)) {
                    ts2 = ts4;
                }
            }
            v99 = v99 - ts2;
            v135 = sqrt(v99 * v99 + v109 * v109) / 2.f;
        } else if (pCar != NULL && pCar->driver >= eDriver_net_human && pCar->gear > 0
                && pCar->revs > pCar->target_revs && !pCar->traction_control) {
            if (!pCar->keys.change_down) {
                pCar->traction_control = 1;
            }
            friction_number = 1.f - (pCar->revs - pCar->target_revs) / (float)(400 * pCar->gear);
            if (friction_number < 0.4f) {
                friction_number = 0.4f;
            }
            maxfl = friction_number * maxfl;
            maxfr = friction_number * maxfr;
        }
        if (fabs(v109) > maxfr + maxfl && maxfr + maxfl > 0.1f) {
            /* retail 0x41aa36..0x41abb7: scale the rear forces down to the grip limit, rebalance the
             * front lateral force so the yaw/lateral motion stays consistent, then undo the scale.
             * The scale lives in its own temporary; v106 (front rolling/brake force) is used below. */
            v87 = (maxfr + maxfl) / fabs(v109) * pDt;
            v109 = v87 * v109;
            v99 = pCar->traction_multiplier * v87 * v99;
            friction_number = -((pCar->wpos[2].v[2] - pCar->centre_of_mass_world_scale.v[2]) * v108
                    * ((pCar->wpos[2].v[2] - pCar->centre_of_mass_world_scale.v[2]) * v108) / yaw_inertia
                + (v98 * v98 + v108 * v108) / pCar->collision_info->M);
            ts2 = (BrVector3Dot(&v103, &vplane) + v109 / pCar->collision_info->M) * v108;
            ts2 = BrVector3Dot(&rightplane, &vplane) * v98 + ts2;
            ts2 = BrVector3Dot(&pCar->collision_info->omega, &pCar->road_normal) * (pCar->wpos[2].v[2] - pCar->centre_of_mass_world_scale.v[2]) * v108 + ts2;
            ts2 = (pCar->wpos[0].v[2] - pCar->centre_of_mass_world_scale.v[2]) * (pCar->wpos[2].v[2] - pCar->centre_of_mass_world_scale.v[2])
                * v109 / yaw_inertia * v108 + ts2;
            if (fabs(friction_number) > 0.1) {
                friction_number = ts2 / (friction_number * pDt);
                v108 = friction_number * v108;
                v98 = friction_number * v98;
            }
            v109 = v109 / v87;
            v99 = v99 / (pCar->traction_multiplier * v87);
        }
        v98 = v98 - v106;
        v108 = (pCar->wpos[0].v[2] - pCar->wpos[2].v[2]) * pCar->curvature * v106 + v108;
        if (v135 > 0.0001f) {
            v109 = v109 / (v135 * 2.f);
            v99 = v99 / (v135 * 2.0);
        }
        v99 = pCar->traction_multiplier * v99;
        force[0] = v135;
        force[1] = v135;
        pCar->wheel_slip = 0;
        switch ((force[0] > maxfl) + 2 * (force[1] > maxfr)) {
        case 0:
            slide_dist = 0.f;
            break;
        case 3:
            force[0] = pCar->friction_slipping_reduction * maxfl;
            force[1] = pCar->friction_slipping_reduction * maxfr;
            pCar->wheel_slip |= 2;
            pV = (v135 * 2.0 - maxfl - maxfr) / (maxfr + maxfl);
            if (&gProgram_state.current_car == pCar) {
                ts2 = 20.f;
            } else {
                ts2 = 60.f;
            }
            if (ts2 <= pV) {
                if (maxfl > 0.1f) {
                    ConditionallyNoteSkid(pCar, faces, 0);
                }
                if (maxfr > 0.1f) {
                    ConditionallyNoteSkid(pCar, faces, 1);
                }
            }
            if (IRandomBetween(0, 1)) {
                if (maxfl > 0.1f) {
                    SkidNoise(pCar, 0, pV, pCar->material_index[0]);
                }
            } else {
                if (maxfr > 0.1f) {
                    SkidNoise(pCar, 1, pV, pCar->material_index[1]);
                }
            }
            break;
        case 1:
            force[0] = pCar->friction_slipping_reduction * maxfl;
            force[1] = v135 - force[0] + force[1];
            if (force[1] <= maxfr) {
                slide_dist = 0.f;
            } else {
                if (maxfr > 0.1f) {
                    pV = (force[1] - maxfr) / maxfr;
                    if (&gProgram_state.current_car == pCar) {
                        ts2 = 20.f;
                    } else {
                        ts2 = 60.f;
                    }
                    if (ts2 <= pV) {
                        ConditionallyNoteSkid(pCar, faces, 1);
                    }
                    SkidNoise(pCar, 1, pV, pCar->material_index[1]);
                }
                force[1] = pCar->friction_slipping_reduction * maxfr;
                pCar->wheel_slip |= 2;
            }
            break;
        case 2:
            force[1] = pCar->friction_slipping_reduction * maxfr;
            force[0] = v135 - force[1] + force[0];
            if (force[0] <= maxfl) {
                slide_dist = 0.f;
            } else {
                if (maxfl > 0.1f) {
                    pV = (force[0] - maxfl) / maxfl;
                    if (&gProgram_state.current_car == pCar) {
                        ts2 = 20.f;
                    } else {
                        ts2 = 60.f;
                    }
                    if (ts2 <= pV) {
                        ConditionallyNoteSkid(pCar, faces, 0);
                    }
                    SkidNoise(pCar, 0, pV, pCar->material_index[0]);
                }
                force[0] = pCar->friction_slipping_reduction * maxfl;
                pCar->wheel_slip |= 2;
            }
            break;
        }
        /* retail 0x41af3a..0x41af97: counter-steering in a skid stops the wheel turning on */
        if (pCar->wheel_slip != 0
                && pCar->turn_speed * pCar->curvature > 0.f
                && fabs(v109) > 0.01f
                && pCar->curvature * v109 < 0.f
                && !pCar->keys.brake && !pCar->keys.change_down) {
            pCar->turn_speed = 0.f;
        }
        v135 = sqrt(v108 * v108 + v98 * v98) / 2.0;
        if (v135 > 0.0001f) {
            v108 = v108 / (v135 * 2.0);
            v98 = v98 / (v135 * 2.0);
        }
        maxfl = sqrt(force[2]) * pCar->mu.v[1] * (fl_oil_factor * v116) * mat_list[pCar->material_index[2]].tyre_road_friction;
        maxfr = sqrt(force[3]) * pCar->mu.v[1] * (fr_oil_factor * v116) * mat_list[pCar->material_index[3]].tyre_road_friction;
        if (pCar != NULL && pCar->driver == eDriver_local_human) {
            SetJoystickFFBForce((int)(225.0f * (maxfl * force[2] + maxfr * force[3]) / (1.0f + 750.0f * pCar->speed)));
        }
        pCar->max_force_front = maxfr + maxfl;
        force[2] = v135;
        force[3] = v135;
        switch ((v135 > maxfl) + 2 * (v135 > maxfr)) {
        case 3:
            force[2] = pCar->friction_slipping_reduction * maxfl;
            force[3] = pCar->friction_slipping_reduction * maxfr;
            pCar->wheel_slip |= 1;
            pV = (v135 * 2.0 - maxfl - maxfr) / (maxfr + maxfl);
            if (&gProgram_state.current_car == pCar) {
                ts2 = 20.f;
            } else {
                ts2 = 60.f;
            }
            if (ts2 <= pV) {
                if (maxfl > 0.1f) {
                    ConditionallyNoteSkid(pCar, faces, 2);
                }
                if (maxfr > 0.1f) {
                    ConditionallyNoteSkid(pCar, faces, 3);
                }
            }
            if (IRandomBetween(0, 1)) {
                if (maxfl > 0.1f) {
                    SkidNoise(pCar, 2, pV, pCar->material_index[2]);
                }
            } else {
                if (maxfr > 0.1f) {
                    SkidNoise(pCar, 3, pV, pCar->material_index[3]);
                }
            }
            break;
        case 1:
            force[2] = pCar->friction_slipping_reduction * maxfl;
            force[3] = v135 - force[2] + force[3];
            if (force[3] > maxfr) {
                if (maxfr > 0.1f) {
                    pV = (force[3] - maxfr) / maxfr;
                    if (&gProgram_state.current_car == pCar) {
                        ts2 = 20.f;
                    } else {
                        ts2 = 60.f;
                    }
                    if (ts2 <= pV) {
                        ConditionallyNoteSkid(pCar, faces, 3);
                    }
                    SkidNoise(pCar, 3, pV, pCar->material_index[3]);
                }
                force[3] = pCar->friction_slipping_reduction * maxfr;
                pCar->wheel_slip |= 1;
            }
            break;
        case 2:
            force[3] = pCar->friction_slipping_reduction * maxfr;
            force[2] = v135 - force[3] + force[2];
            if (force[2] > maxfl) {
                if (maxfl > 0.1f) {
                    pV = (force[2] - maxfl) / maxfl;
                    if (&gProgram_state.current_car == pCar) {
                        ts2 = 20.f;
                    } else {
                        ts2 = 60.f;
                    }
                    if (ts2 <= pV) {
                        ConditionallyNoteSkid(pCar, faces, 2);
                    }
                    SkidNoise(pCar, 2, pV, pCar->material_index[2]);
                }
                force[2] = pCar->friction_slipping_reduction * maxfl;
                pCar->wheel_slip |= 1;
            }
            break;
        }
        /* retail 0x41b3d2..0x41b8df: force direction vectors, then one
         * unrolled block per wheel */
        BrVector3Scale(&v136, &v103, v109);
        BrVector3Scale(&a, &rightplane, v99);
        BrVector3Accumulate(&v136, &a);
        BrVector3Scale(&v123, &v103, v108);
        BrVector3Scale(&a, &rightplane, v98);
        BrVector3Accumulate(&v123, &a);
        rightplane = pCar->wpos[0];
        rightplane.v[1] = rightplane.v[1] - pCar->oldd[0];
        BrVector3Sub(&rightplane, &rightplane, &pCar->centre_of_mass_world_scale);
        BrVector3Scale(&b, &v136, force[0]);
        BrVector3Accumulate(&B, &b);
        BrVector3Cross(&a, &rightplane, &b);
        BrVector3Accumulate(&f, &a);
        rightplane = pCar->wpos[1];
        rightplane.v[1] = rightplane.v[1] - pCar->oldd[1];
        BrVector3Sub(&rightplane, &rightplane, &pCar->centre_of_mass_world_scale);
        BrVector3Scale(&b, &v136, force[1]);
        BrVector3Accumulate(&B, &b);
        BrVector3Cross(&a, &rightplane, &b);
        BrVector3Accumulate(&f, &a);
        rightplane = pCar->wpos[2];
        rightplane.v[1] = rightplane.v[1] - pCar->oldd[2];
        BrVector3Sub(&rightplane, &rightplane, &pCar->centre_of_mass_world_scale);
        BrVector3Scale(&b, &v123, force[2]);
        BrVector3Accumulate(&B, &b);
        BrVector3Cross(&a, &rightplane, &b);
        BrVector3Accumulate(&f, &a);
        rightplane = pCar->wpos[3];
        rightplane.v[1] = rightplane.v[1] - pCar->oldd[3];
        BrVector3Sub(&rightplane, &rightplane, &pCar->centre_of_mass_world_scale);
        BrVector3Scale(&b, &v123, force[3]);
        BrVector3Accumulate(&B, &b);
        BrVector3Cross(&a, &rightplane, &b);
        BrVector3Accumulate(&f, &a);
    } else {
        pCar->max_force_front = 0.f;
        pCar->max_force_rear = 0.f;
        if (gLast_car_to_skid[0] == pCar) {
            DRS3StopSound(gSkid_tag[0]);
        }
        if (gLast_car_to_skid[1] == pCar) {
            DRS3StopSound(gSkid_tag[1]);
        }
    }
    pCar->number_of_wheels_on_ground = normnum;
    BrMatrix34ApplyV(&b, &B, mat);
    BrVector3Scale(&rightplane, &f, pDt);
    PhysicsObjectApplyTorque(pCar->collision_info, &rightplane);
    BrVector3Scale(&rightplane, &b, pDt / (pCar->collision_info->M * WORLD_SCALE));
    BrVector3Accumulate(&pCar->collision_info->v, &rightplane);
    if (BrVector3Dot(&pCar->collision_info->v, &pCar->collision_info->v) < 0.1f
        && ((!pCar->keys.acc && pCar->joystick.acc <= 0) || !pCar->gear)
        && !pCar->keys.dec
        && pCar->joystick.dec <= 0
        && pCar->bounce_rate == 0.f
        && BrVector3Length(&pCar->collision_info->omega) < 0.05) {
        if (vol != NULL) {
            friction_number = BrVector3Length(&b)
                / (pCar->driver > 5 && pCar->underwater_ability != 0
                    ? 1.0f - (1.0f - vol->gravity_multiplier) * 0.6
                    : vol->gravity_multiplier)
                / gGravity_multiplier;
        } else {
            friction_number = BrVector3Length(&b);
        }
        if (pCar->collision_info->M > friction_number || (pCar->keys.brake && normnum >= 3)) {
            if (stop_timer == 100.f) {
                stop_timer = 0.f;
            }
            if (stop_timer > 0.5f) {
                BrVector3SetFloat(&pCar->collision_info->v, 0.f, 0.f, 0.f);
                BrVector3SetFloat(&pCar->collision_info->omega, 0.f, 0.f, 0.f);
                stop_timer = 0.5f;
            }
        }
    }
    stop_timer = pDt + stop_timer;
    if (stop_timer > 1.f) {
        stop_timer = 100.f;
    }
    AddDrag(pCar, (tPhysics_object*)pCar->collision_info, pDt);
    if (pCar->driver >= eDriver_net_human) {
        pCar->acc_force = -(v136.v[2] * force[0]) - v136.v[2] * force[1];
    }
    pCar->curvature = pCar->curvature - pCar->field_0x1260;
#else
    __asm {
        sub esp, 0x1e4
        fld dword ptr [gFlyCarZero]
        fld dword ptr [gFlyCarZero]
        push ebx
        push ebp
        push esi
        mov esi, ecx
        xor ecx, ecx
        push edi
        fld dword ptr [esi+0x1254]
        fadd dword ptr [esi+0x1260]
        fxch st(2)
        fstp dword ptr [esp+0x78]
        mov eax, dword ptr [esi+0x8]
        mov edi, dword ptr [esi+0x10]
        fstp dword ptr [esp+0x7c]
        mov dword ptr [esp+0x74], ecx
        mov edx, dword ptr [eax+0x258]
        fstp dword ptr [esi+0x1254]
        mov dword ptr [esi+0x195c], ecx
        mov eax, dword ptr [esi+0x8]
        fld dword ptr [esi+0x122c]
        fld dword ptr [esi+0x1244]
        fsub dword ptr [esi+0x60]
        fxch st(1)
        fsub dword ptr [esi+0x60]
        add edi, 0x2c
        mov dword ptr [esp+0xf0], ecx
        fdivp st(1), st(0)
        mov dword ptr [esp+0xf4], ecx
        mov dword ptr [esp+0xf8], ecx
        mov dword ptr [esp+0xfc], ecx
        mov dword ptr [esp+0xe8], ecx
        mov dword ptr [esp+0xec], edx
        mov dword ptr [esp+0xe4], edi
        mov dword ptr [esp+0x104], ecx
        mov dword ptr [esp+0x108], ecx
        mov dword ptr [esp+0x10c], ecx
        mov dword ptr [esp+0x110], ecx
        mov dword ptr [esp+0x28], ecx
        mov dword ptr [esp+0xa4], ecx
        mov dword ptr [esp+0xa8], ecx
        mov dword ptr [esp+0xac], ecx
        lea ebp, dword ptr [esp+0x194]
        fld dword ptr [edi+0xc]
        fld dword ptr [eax+0x68]
        fld dword ptr [eax+0x6c]
        fld dword ptr [eax+0x70]
        fxch st(3)
        fchs
        fstp dword ptr [esp+0x2c]
        fld dword ptr [edi+0x10]
        fchs
        fxch st(2)
        fmul qword ptr [gDouble_00589628]
        fxch st(1)
        fmul qword ptr [gDouble_00589628]
        fxch st(3)
        fmul qword ptr [gDouble_00589628]
        fxch st(2)
        fstp dword ptr [esp+0x30]
        fld dword ptr [edi+0x14]
        fchs
        fxch st(1)
        fstp dword ptr [esp+0x98]
        fxch st(2)
        fstp dword ptr [esp+0x9c]
        mov dword ptr [esi+0x1348], ecx
        mov dword ptr [esi+0x134c], ecx
        fstp dword ptr [esp+0xa0]
        fstp dword ptr [esp+0x34]
        fstp dword ptr [esp+0x70]
        mov dword ptr [esi+0x1350], ecx
        lea ebx, dword ptr [esi+0x1224]
        mov dword ptr [esp+0x40], 0x4
L004189a2:
        push edi
        push ebx
        push ebp
        call BrMatrix34ApplyP
        mov eax, dword ptr [esp+0x4c]
        add esp, 0xc
        add ebx, 0xc
        add ebp, 0xc
        dec eax
        mov dword ptr [esp+0x40], eax
        jne L004189a2
        fld dword ptr [esi+0x1218]
        fld dword ptr [esi+0x121c]
        fcompp
        fnstsw ax
        test ah, 0x1
        je L004189db
        fld dword ptr [esi+0x1218]
        jmp L004189e1
L004189db:
        fld dword ptr [esi+0x121c]
L004189e1:
        fsub qword ptr [gDouble_00589630]
        mov ecx, 0x40000000
        xor eax, eax
        mov dword ptr [esp+0x120], ecx
        mov dword ptr [esp+0x124], ecx
        fst dword ptr [esp+0x1c]
        fld dword ptr [esp+0x1c]
        fld dword ptr [esp+0x1c]
        fxch st(2)
        fmul dword ptr [esp+0x2c]
        fxch st(1)
        fmul dword ptr [esp+0x30]
        fxch st(2)
        fmul dword ptr [esp+0x34]
        fxch st(1)
        fstp dword ptr [esp+0x64]
        fxch st(1)
        fstp dword ptr [esp+0x68]
        mov dword ptr [esp+0x128], ecx
        fstp dword ptr [esp+0x6c]
        mov dword ptr [esp+0x12c], ecx
L00418a38:
        fld dword ptr [esp+eax+0x194]
        fld dword ptr [esp+eax+0x198]
        fld dword ptr [esp+eax+0x19c]
        fxch st(2)
        fmul dword ptr [gFloat_005896d4]
        fxch st(1)
        fmul dword ptr [gFloat_005896d4]
        fxch st(2)
        fmul dword ptr [gFloat_005896d4]
        fxch st(1)
        fstp dword ptr [esp+eax+0x164]
        fxch st(1)
        fstp dword ptr [esp+eax+0x168]
        add eax, 0xc
        fstp dword ptr [esp+eax+0x160]
        cmp eax, 0x30
        jl L00418a38
        fld dword ptr [esp+0x64]
        fmul dword ptr [gFloat_005896d4]
        mov eax, dword ptr [esi+0x8]
        xor ebp, ebp
        xor edx, edx
        fstp dword ptr [esp+0xb0]
        fld dword ptr [esp+0x68]
        fmul dword ptr [gFloat_005896d4]
        fstp dword ptr [esp+0xb4]
        fld dword ptr [esp+0x6c]
        fmul dword ptr [gFloat_005896d4]
        fstp dword ptr [esp+0xb8]
        mov bp, word ptr [eax+0x174]
        mov dx, word ptr [eax+0x176]
        lea edi, dword ptr [ebp+ebp*4]
        shl edi, 0x4
        add edi, offset gFace_list__car
        cmp ebp, edx
        jge L00418b95
        mov bl, 0x80
L00418ae5:
        mov eax, dword ptr [gUNK_006793d0]
        test eax, eax
        je L00418af7
        test byte ptr [edi+0x40], bl
        jne L00418b7d
L00418af7:
        lea eax, dword ptr [esp+0x80]
        lea ecx, dword ptr [esp+0x114]
        push eax
        lea edx, dword ptr [esp+0xb4]
        push ecx
        lea eax, dword ptr [esp+0x16c]
        push edx
        push eax
        mov edx, edi
        mov ecx, 0x4
        call MultiRayCheckSingleFace
        lea edx, dword ptr [esi+0x1674]
        xor ecx, ecx
L00418b2b:
        fld dword ptr [esp+ecx+0x80]
        fcomp dword ptr [esp+ecx+0x120]
        fnstsw ax
        test ah, 0x1
        je L00418b72
        mov eax, dword ptr [esp+ecx+0x80]
        mov dword ptr [esp+ecx+0xf0], edi
        mov dword ptr [esp+ecx+0x120], eax
        mov eax, dword ptr [esp+0x114]
        mov dword ptr [edx-0x8], eax
        mov eax, dword ptr [esp+0x118]
        mov dword ptr [edx-0x4], eax
        mov eax, dword ptr [esp+0x11c]
        mov dword ptr [edx], eax
L00418b72:
        add ecx, 0x4
        add edx, 0xc
        cmp ecx, 0x10
        jl L00418b2b
L00418b7d:
        mov ecx, dword ptr [esi+0x8]
        xor edx, edx
        inc ebp
        add edi, 0x50
        mov dx, word ptr [ecx+0x176]
        cmp ebp, edx
        jl L00418ae5
L00418b95:
        mov edx, dword ptr [esp+0x16c]
        mov eax, dword ptr [esp+0x164]
        mov ecx, dword ptr [esp+0x168]
        mov dword ptr [esp+0x154], edx
        mov dword ptr [esp+0x160], edx
        mov dword ptr [esp+0x14c], eax
        mov dword ptr [esp+0x150], ecx
        mov dword ptr [esp+0x158], eax
        mov dword ptr [esp+0x15c], ecx
        lea edx, dword ptr [esp+0x170]
        mov ebx, 0x3
L00418be0:
        lea ecx, dword ptr [esp+0x158]
        mov edi, 0x3
L00418bec:
        fld dword ptr [ecx-0xc]
        fld dword ptr [edx]
        fcompp
        fnstsw ax
        test ah, 0x41
        jne L00418bff
        fld dword ptr [ecx-0xc]
        jmp L00418c01
L00418bff:
        fld dword ptr [edx]
L00418c01:
        fld dword ptr [edx]
        fxch st(1)
        fstp dword ptr [ecx-0xc]
        fld dword ptr [ecx]
        fxch st(1)
        fcompp
        fnstsw ax
        test ah, 0x1
        je L00418c19
        fld dword ptr [ecx]
        jmp L00418c1b
L00418c19:
        fld dword ptr [edx]
L00418c1b:
        fstp dword ptr [ecx]
        add edx, 0x4
        add ecx, 0x4
        dec edi
        jne L00418bec
        dec ebx
        jne L00418be0
        xor ecx, ecx
L00418c2b:
        fld dword ptr [esp+ecx+0xb0]
        fcomp dword ptr [gFlyCarZero]
        fnstsw ax
        test ah, 0x41
        jne L00418c56
        fld dword ptr [esp+ecx+0x158]
        fadd dword ptr [esp+ecx+0xb0]
        fstp dword ptr [esp+ecx+0x158]
        jmp L00418c6b
L00418c56:
        fld dword ptr [esp+ecx+0x14c]
        fadd dword ptr [esp+ecx+0xb0]
        fstp dword ptr [esp+ecx+0x14c]
L00418c6b:
        add ecx, 0x4
        cmp ecx, 0xc
        jl L00418c2b
        mov eax, dword ptr [gDrivable_on_count]
        mov dword ptr [esp+0x94], 0x0
        test eax, eax
        jbe L00418e3f
        mov dword ptr [esp+0x20], offset gDrivable_on_list
L00418c93:
        mov eax, dword ptr [esp+0x20]
        lea ecx, dword ptr [esp+0x14c]
        mov ebx, dword ptr [eax]
        mov dword ptr [esp+0xbc], ebx
        lea edx, dword ptr [ebx+0xf4]
        call BoundsOverlapTest__finteray
        test eax, eax
        je L00418e17
        mov edi, dword ptr [ebx+0x20]
        add ebx, 0x8c
        lea ecx, dword ptr [esp+0xb0]
        push ebx
        lea edx, dword ptr [esp+0x138]
        push ecx
        push edx
        mov dword ptr [esp+0x20], edi
        call BrMatrix34TApplyV
        add esp, 0xc
        test edi, edi
        je L00418e17
L00418ce8:
        lea ebp, dword ptr [esi+0x166c]
        lea eax, dword ptr [esp+0x164]
        sub eax, ebp
        xor edi, edi
        mov dword ptr [esp+0x5c], eax
L00418cfd:
        mov eax, dword ptr [esp+0x5c]
        push ebx
        lea ecx, dword ptr [esp+0x118]
        lea edx, dword ptr [eax+ebp]
        call DrMatrix34ApplyLPInverse
        fld dword ptr [esp+0x134]
        fadd dword ptr [esp+0x114]
        lea ecx, dword ptr [esp+0xc0]
        lea edx, dword ptr [esp+0x40]
        push ecx
        mov ecx, dword ptr [esp+0x18]
        lea eax, dword ptr [esp+0x84]
        push edx
        fstp dword ptr [esp+0xe0]
        fld dword ptr [esp+0x140]
        fadd dword ptr [esp+0x120]
        push eax
        push ecx
        lea edx, dword ptr [esp+0xe8]
        lea ecx, dword ptr [esp+0x124]
        fstp dword ptr [esp+0xec]
        fld dword ptr [esp+0x14c]
        fadd dword ptr [esp+0x12c]
        fstp dword ptr [esp+0xf0]
        call ShapeRayCast
        fld dword ptr [esp+0x40]
        fcomp dword ptr [esp+edi+0x120]
        fnstsw ax
        test ah, 0x1
        je L00418df5
        fld dword ptr [esp+0xc0]
        fchs
        fstp dword ptr [esp+0xc0]
        fld dword ptr [esp+0xc4]
        mov edx, dword ptr [esp+0x40]
        lea eax, dword ptr [esp+0xc0]
        fchs
        fstp dword ptr [esp+0xc4]
        fld dword ptr [esp+0xc8]
        push ebx
        push eax
        fchs
        fstp dword ptr [esp+0xd0]
        push ebp
        mov dword ptr [esp+edi+0x12c], edx
        call BrMatrix34ApplyV
        mov ecx, dword ptr [esp+0xc8]
        add esp, 0xc
        mov dword ptr [esp+edi+0xf0], 0x0
        mov dword ptr [esp+edi+0x104], ecx
L00418df5:
        add edi, 0x4
        add ebp, 0xc
        cmp edi, 0x10
        jl L00418cfd
        mov edx, dword ptr [esp+0x14]
        mov eax, dword ptr [edx+0x34]
        test eax, eax
        mov dword ptr [esp+0x14], eax
        jne L00418ce8
L00418e17:
        mov eax, dword ptr [esp+0x94]
        mov edx, dword ptr [esp+0x20]
        mov ecx, dword ptr [gDrivable_on_count]
        inc eax
        add edx, 0x4
        cmp eax, ecx
        mov dword ptr [esp+0x94], eax
        mov dword ptr [esp+0x20], edx
        jb L00418c93
L00418e3f:
        mov eax, dword ptr [esi+0x8]
        xor ecx, ecx
        mov eax, dword ptr [eax+0x258]
        cmp eax, ecx
        je L00418e5c
        mov eax, dword ptr [eax+0xb0]
        cmp eax, ecx
        je L00418e5c
        mov dword ptr [esp+0x28], eax
L00418e5c:
        lea eax, dword ptr [esi+0x166c]
        mov dword ptr [esp+0x48], ecx
        mov dword ptr [esp+0x20], eax
        lea eax, dword ptr [esi+0x1274]
        lea ebx, dword ptr [esp+0x120]
        mov dword ptr [esp+0x14], eax
        mov dword ptr [esp+0x38], ecx
L00418e7f:
        fld dword ptr [ebx]
        mov ecx, dword ptr [esp+0x48]
        fmul dword ptr [esp+0x1c]
        lea eax, dword ptr [ecx*4]
        mov dword ptr [esp+0x44], eax
        mov ecx, dword ptr [esp+eax+0xf0]
        fld st(0)
        test ecx, ecx
        fstp dword ptr [esp+0x3c]
        fstp dword ptr [ebx]
        je L00418f0d
        mov eax, dword ptr [ecx]
        test eax, eax
        je L00418f0d
        mov eax, dword ptr [eax+0x4]
        test eax, eax
        je L00418f0d
        mov edx, dword ptr [esp+0x28]
        test edx, edx
        je L00418ec0
        mov eax, edx
        jmp L00418ec6
L00418ec0:
        movsx eax, byte ptr [eax]
        sub eax, 0x2f
L00418ec6:
        mov ebp, dword ptr [esp+0x14]
        test eax, eax
        mov dword ptr [ebp], eax
        jl L00418ed6
        cmp eax, 0xb
        jle L00418edd
L00418ed6:
        mov dword ptr [ebp], 0x0
L00418edd:
        mov eax, dword ptr [ecx]
        test eax, eax
        je L00418f17
        mov edx, dword ptr [eax+0x4]
        test edx, edx
        je L00418f17
        mov edi, edx
        or ecx, -0x1
        xor eax, eax
        repne scasb
        not ecx
        dec ecx
        cmp ecx, 0xb
        jne L00418f17
        cmp byte ptr [edx+0x5], 0x7c
        jne L00418f17
        mov dword ptr [ebp+0x458], 0x0
        jmp L00418f17
L00418f0d:
        mov edx, dword ptr [esp+0x14]
        mov dword ptr [edx], 0x0
L00418f17:
        mov ebp, dword ptr [esp+0x38]
        mov ecx, dword ptr [esp+0xe4]
        mov edx, dword ptr [esp+0x20]
        push ecx
        lea eax, dword ptr [esp+ebp+0x1cc]
        push edx
        mov dword ptr [esp+0x9c], eax
        add eax, -0x4
        push eax
        mov dword ptr [esp+0xc8], eax
        call BrMatrix34TApplyV
        mov eax, dword ptr [esp+0x20]
        add esp, 0xc
        mov eax, dword ptr [eax]
        lea eax, dword ptr [eax+eax*4]
        mov dword ptr [esp+0x5c], eax
        fld dword ptr [eax*8+gCurrent_race+0xf14]
        fcomp dword ptr [gFlyCarZero]
        fnstsw ax
        test ah, 0x40
        jne L0041904a
        mov eax, dword ptr [esp+0x20]
        fld dword ptr [eax]
        fmul dword ptr [esp+0x3c]
        fld dword ptr [eax+0x8]
        fmul dword ptr [esp+0x3c]
        fstp dword ptr [esp+0xe0]
        fld dword ptr [esp+ebp+0x194]
        fadd st(0), st(1)
        fmul dword ptr [gFloat_005897b8]
        call _ftol
        cdq
        fstp st(0)
        fld dword ptr [esp+ebp+0x19c]
        xor eax, edx
        fadd dword ptr [esp+0xe0]
        sub eax, edx
        cdq
        xor eax, edx
        sub eax, edx
        and eax, 0x7ff
        xor eax, edx
        fmul dword ptr [gFloat_005897b8]
        mov edi, eax
        sub edi, edx
        call _ftol
        cdq
        xor eax, edx
        sub eax, edx
        cdq
        xor eax, edx
        sub eax, edx
        and eax, 0x7ff
        xor eax, edx
        sub eax, edx
        cmp edi, 0x400
        jle L00418fee
        mov ecx, 0x800
        sub ecx, edi
        mov edi, ecx
L00418fee:
        cmp eax, 0x400
        jle L00418ffe
        mov edx, 0x800
        sub edx, eax
        mov eax, edx
L00418ffe:
        lea ecx, dword ptr [edi+eax]
        cmp ecx, 0x400
        jle L00419012
        mov ecx, 0x800
        sub ecx, eax
        sub ecx, edi
L00419012:
        sub ecx, 0x190
        mov dword ptr [esp+0x40], ecx
        jns L00419026
        mov dword ptr [esp+0x40], 0x0
L00419026:
        fild dword ptr [esp+0x40]
        mov ecx, dword ptr [esp+0x5c]
        mov eax, dword ptr [esp+0x94]
        fmul dword ptr [ecx*8+gCurrent_race+0xf14]
        fmul dword ptr [gFloat_005897bc]
        fmul dword ptr [eax]
        fadd dword ptr [esp+0x3c]
        fstp dword ptr [ebx]
L0041904a:
        fld dword ptr [ebx]
        fcomp dword ptr [gFloat_005896f4]
        fnstsw ax
        test ah, 0x1
        jne L00419225
        mov eax, dword ptr [esp+0x48]
        fld dword ptr [ebx]
        mov ecx, eax
        xor eax, 0x2
        sar ecx, 0x1
        lea edi, dword ptr [esi+eax*4+0x132c]
        fld dword ptr [esi+ecx*4+0x1218]
        fld dword ptr [edi]
        fmul qword ptr [gDouble_00589728]
        fsubp st(1), st(0)
        fcompp
        fnstsw ax
        test ah, 0x1
        jne L00419225
        mov edx, dword ptr [esp+0xbc]
        mov eax, dword ptr [esp+0x94]
        mov ebp, dword ptr [esp+0x44]
        fld dword ptr [edx]
        fadd dword ptr [esi+0x1348]
        fld dword ptr [eax]
        fld dword ptr [eax+0x4]
        fld dword ptr [ebx]
        fxch st(3)
        fstp dword ptr [esi+0x1348]
        fxch st(1)
        fadd dword ptr [esi+0x134c]
        mov eax, dword ptr [esp+0xe8]
        lea edx, dword ptr [esp+ebp+0x80]
        inc eax
        mov dword ptr [esp+0xe8], eax
        fstp dword ptr [esi+0x134c]
        fadd dword ptr [esi+0x1350]
        fstp dword ptr [esi+0x1350]
        fld dword ptr [edi]
        fmul qword ptr [gDouble_00589628]
        fld dword ptr [esi+ecx*4+0x1218]
        fld dword ptr [esi+ecx*4+0x1200]
        fxch st(2)
        fsubp st(3), st(0)
        fld dword ptr [esi+ecx*4+0x1208]
        fxch st(3)
        fst dword ptr [esp+0x40]
        mov edi, dword ptr [esp+0x14]
        mov eax, dword ptr [esp+0x40]
        fld st(0)
        fsub dword ptr [edi-0x10]
        fxch st(2)
        fsub st(0), st(1)
        fld dword ptr [edi-0x10]
        fxch st(1)
        fmulp st(4), st(0)
        fxch st(2)
        fdiv dword ptr [esp+0x1f8]
        fxch st(4)
        mov dword ptr [ebx], eax
        fmulp st(4), st(0)
        fxch st(1)
        fcomp dword ptr [esi+ecx*4+0x1218]
        fxch st(2)
        fsubp st(1), st(0)
        fnstsw ax
        fstp dword ptr [esp+0x40]
        test ah, 0x40
        fstp st(0)
        fld dword ptr [esp+0x40]
        fstp dword ptr [edx]
        je L004191bc
        mov eax, dword ptr [esp+0x20]
        fld dword ptr [eax+0x4]
        fld dword ptr [eax+0x8]
        fld dword ptr [eax]
        fxch st(2)
        fmul dword ptr [esp+0x9c]
        fxch st(1)
        fmul dword ptr [esp+0xa0]
        fxch st(2)
        fmul dword ptr [esp+0x98]
        fxch st(2)
        faddp st(1), st(0)
        fxch st(1)
        faddp st(1), st(0)
        fcomp dword ptr [gFloat_005897c0]
        fnstsw ax
        test ah, 0x41
        jne L004191bc
        mov eax, dword ptr [esi+0x8]
        fld dword ptr [esp+0x40]
        fld dword ptr [eax+0x4]
        fmul dword ptr [gFloat_005897c4]
        fxch st(1)
        fcomp st(1)
        fnstsw ax
        test ah, 0x41
        jne L004191ba
        mov ecx, dword ptr [esi+ecx*4+0x1218]
        fstp dword ptr [edx]
        mov dword ptr [ebx], ecx
        jmp L004191bc
L004191ba:
        fstp st(0)
L004191bc:
        fld dword ptr [edx]
        fcomp dword ptr [gFlyCarZero]
        fnstsw ax
        test ah, 0x1
        je L004191d1
        mov dword ptr [edx], 0x0
L004191d1:
        mov eax, dword ptr [esp+0x20]
        fld dword ptr [eax-0x440]
        fld dword ptr [eax-0x448]
        fsub dword ptr [esi+0x58]
        fxch st(1)
        fsub dword ptr [esi+0x60]
        fld dword ptr [edx]
        fld dword ptr [edx]
        fld dword ptr [esp+0x78]
        fxch st(2)
        fmulp st(4), st(0)
        fxch st(1)
        fadd dword ptr [edx]
        fxch st(1)
        fmulp st(2), st(0)
        fxch st(2)
        fadd dword ptr [esp+0xac]
        fxch st(1)
        fsubr dword ptr [esp+0xa4]
        fxch st(2)
        fstp dword ptr [esp+0x78]
        fstp dword ptr [esp+0xac]
        fstp dword ptr [esp+0xa4]
        jmp L0041924d
L00419225:
        mov eax, dword ptr [esp+0x48]
        mov edx, dword ptr [esp+0x44]
        mov edi, dword ptr [esp+0x14]
        mov ebp, dword ptr [esp+0x44]
        sar eax, 0x1
        lea edx, dword ptr [esp+edx+0x80]
        mov ecx, dword ptr [esi+eax*4+0x1218]
        mov dword ptr [edx], 0x0
        mov dword ptr [ebx], ecx
L0041924d:
        fld dword ptr [edi-0x10]
        mov eax, dword ptr [ebx]
        fsub dword ptr [ebx]
        mov dword ptr [edi-0x10], eax
        mov edi, dword ptr [esp+ebp+0x104]
        test edi, edi
        fstp dword ptr [esp+ebp+0x134]
        je L00419482
        fld dword ptr [edx]
        fcomp dword ptr [gFlyCarZero]
        mov dword ptr [esi+0x195c], edi
        mov ecx, dword ptr [edi+0x23c]
        fnstsw ax
        test ah, 0x40
        jne L00419482
        mov al, byte ptr [edi+0xec]
        test al, al
        je L004192b9
        test ecx, ecx
        je L004192b9
        cmp byte ptr [edi+0x238], 0x1
        jne L004192b9
        cmp dword ptr [ecx+0xc], 0x5
        jg L004192b9
        test dword ptr [ecx+0x100], 0x10000
        jne L00419482
L004192b9:
        fld dword ptr [edx]
        fmul qword ptr [gDouble_00589688]
        fld dword ptr [esp+0x1f8]
        mov byte ptr [edi+0xec], 0x0
        fld dword ptr [edi+0x4]
        fxch st(1)
        fmulp st(2), st(0)
        fxch st(1)
        fstp dword ptr [esp+0x10]
        fdivr dword ptr [esp+0x10]
        fmul dword ptr [esp+0x2c]
        fstp dword ptr [esp+0x64]
        fld dword ptr [edi+0x4]
        fdivr dword ptr [esp+0x10]
        fmul dword ptr [esp+0x30]
        fld dword ptr [esp+0x64]
        fxch st(1)
        fstp dword ptr [esp+0x68]
        fld dword ptr [edi+0x4]
        fdivr dword ptr [esp+0x10]
        fmul dword ptr [esp+0x34]
        fstp dword ptr [esp+0x6c]
        fadd dword ptr [edi+0x68]
        fstp dword ptr [edi+0x68]
        fld dword ptr [esp+0x68]
        fadd dword ptr [edi+0x6c]
        fstp dword ptr [edi+0x6c]
        fld dword ptr [esp+0x6c]
        fadd dword ptr [edi+0x70]
        fstp dword ptr [edi+0x70]
        cmp dword ptr [gNet_mode], 0x2
        jne L00419341
        mov ecx, dword ptr [gPHIL_last_physics_tick]
        mov edx, dword ptr [esi+0x8]
        add ecx, 0x28
        mov dword ptr [edx+0x49c], ecx
L00419341:
        mov eax, dword ptr [edi+0x19c]
        test ah, 0x8
        jne L00419482
        lea ebp, dword ptr [edi+0x8c]
        lea eax, dword ptr [edi+0x14]
        push ebp
        lea ecx, dword ptr [esp+0xd0]
        push eax
        push ecx
        call BrMatrix34ApplyP
        mov eax, dword ptr [esp+0x44]
        add esp, 0xc
        lea edx, dword ptr [esp+0x64]
        fld dword ptr [esp+eax+0x194]
        fld dword ptr [esp+eax+0x198]
        fld dword ptr [esp+eax+0x19c]
        fxch st(2)
        fmul qword ptr [gDouble_00589688]
        fxch st(1)
        fmul qword ptr [gDouble_00589688]
        fxch st(2)
        fmul qword ptr [gDouble_00589688]
        fld st(1)
        fsub dword ptr [esp+0xcc]
        fxch st(3)
        fst dword ptr [esp+0x68]
        fsub dword ptr [esp+0xd0]
        fxch st(1)
        fst dword ptr [esp+0x6c]
        fsub dword ptr [esp+0xd4]
        fxch st(3)
        fst dword ptr [esp+0xcc]
        fld dword ptr [esp+0xcc]
        fxch st(1)
        fmul dword ptr [esp+0x34]
        fxch st(2)
        fst dword ptr [esp+0xd0]
        fld dword ptr [esp+0xd0]
        fxch st(1)
        fmul dword ptr [esp+0x34]
        fxch st(5)
        fst dword ptr [esp+0xd4]
        fld dword ptr [esp+0xd4]
        fxch st(1)
        fmul dword ptr [esp+0x30]
        push ebp
        lea eax, dword ptr [esp+0xd0]
        push edx
        push eax
        fsubp st(6), st(0)
        fmul dword ptr [esp+0x38]
        fxch st(5)
        fstp dword ptr [esp+0x70]
        fxch st(2)
        fsubp st(4), st(0)
        fld dword ptr [esp+0x70]
        fmul dword ptr [esp+0x1c]
        fxch st(4)
        fst dword ptr [esp+0x74]
        fmul dword ptr [esp+0x1c]
        fxch st(4)
        fstp dword ptr [esp+0x70]
        fxch st(3)
        fstp dword ptr [esp+0x74]
        fxch st(2)
        fmul dword ptr [esp+0x3c]
        fxch st(2)
        fmul dword ptr [esp+0x38]
        fsubp st(2), st(0)
        fxch st(1)
        fstp st(1)
        fmul dword ptr [esp+0x1c]
        fstp dword ptr [esp+0x78]
        call BrMatrix34TApplyV
        add edi, 0x74
        add esp, 0xc
        lea eax, dword ptr [esp+0xcc]
        mov ecx, 0x3
L0041946e:
        fld dword ptr [eax]
        fdiv dword ptr [edi-0x6c]
        add eax, 0x4
        add edi, 0x4
        dec ecx
        fadd dword ptr [edi-0x4]
        fstp dword ptr [edi-0x4]
        jne L0041946e
L00419482:
        mov eax, dword ptr [esp+0x20]
        mov ecx, dword ptr [esp+0x48]
        mov edi, dword ptr [esp+0x14]
        add eax, 0xc
        mov dword ptr [esp+0x20], eax
        mov eax, dword ptr [esp+0x38]
        add eax, 0xc
        inc ecx
        add edi, 0x4
        add ebx, 0x4
        cmp eax, 0x30
        mov dword ptr [esp+0x48], ecx
        mov dword ptr [esp+0x38], eax
        mov dword ptr [esp+0x14], edi
        jl L00418e7f
        mov eax, dword ptr [esp+0x104]
        xor edi, edi
        cmp eax, edi
        je L00419531
        cmp eax, dword ptr [esp+0x108]
        jne L00419531
        cmp eax, dword ptr [esp+0x10c]
        jne L00419531
        cmp eax, dword ptr [esp+0x110]
        jne L00419531
        mov ecx, dword ptr [eax+0x23c]
        cmp ecx, edi
        je L00419531
        cmp byte ptr [eax+0x238], 0x1
        jne L00419531
        cmp dword ptr [ecx+0xc], 0x5
        jg L00419531
        mov eax, dword ptr [ecx+0x100]
        test eax, 0x10000
        je L00419531
        test eax, 0x40000
        je L00419531
        test al, al
        jne L00419531
        test ah, 0xff
        jne L00419531
        cmp dword ptr [ecx+0xf8], edi
        jne L00419531
        cmp dword ptr [gNet_mode], 0x3
        je L00419531
        and al, 0x1
        or al, 0x1
        mov dword ptr [ecx+0x100], eax
L00419531:
        mov ecx, dword ptr [esi+0x8]
        mov ebp, dword ptr [esp+0xe8]
        mov al, byte ptr [ecx+0xec]
        test al, al
        je L0041954d
        cmp ebp, edi
        je L004196a4
L0041954d:
        test al, al
        je L00419558
        xor edx, edx
        call SetCollisionInfoDoNothingChain
L00419558:
        cmp esi, edi
        je L0041bc81
        cmp dword ptr [esi+0xc], 0x5
        jle L0041bc81
        cmp dword ptr [esi+0x1c4], edi
        je L0041bc81
        fld dword ptr [esi+0x1348]
        fcomp dword ptr [gFlyCarZero]
        fnstsw ax
        test ah, 0x40
        je L004195b3
        fld dword ptr [esi+0x134c]
        fcomp dword ptr [gFlyCarZero]
        fnstsw ax
        test ah, 0x40
        je L004195b3
        fld dword ptr [esi+0x1350]
        fcomp dword ptr [gFlyCarZero]
        fnstsw ax
        test ah, 0x40
        jne L0041bc81
L004195b3:
        fld dword ptr [esi+0x1348]
        fld dword ptr [esi+0x134c]
        fld dword ptr [esi+0x1350]
        fxch st(2)
        fst dword ptr [esp+0x14]
        fld st(1)
        fxch st(1)
        fmul dword ptr [esp+0x14]
        fxch st(1)
        fmul st(0), st(2)
        fxch st(3)
        fst dword ptr [esp+0x14]
        fmul dword ptr [esp+0x14]
        fxch st(3)
        faddp st(1), st(0)
        fxch st(2)
        faddp st(2), st(0)
        fxch st(1)
        fsqrt
        fstp st(1)
        fcom dword ptr [gFloat_005895e8]
        fnstsw ax
        test ah, 0x41
        jne L0041962a
        fdivr qword ptr [gZero]
        fld dword ptr [esi+0x1348]
        fld dword ptr [esi+0x134c]
        fld dword ptr [esi+0x1350]
        fxch st(2)
        fxch st(1)
        fxch st(1)
        fmul st(0), st(3)
        fxch st(1)
        fmul st(0), st(3)
        fxch st(2)
        fmul st(0), st(3)
        fxch st(1)
        fstp st(3)
        jmp L0041963e
L0041962a:
        fstp st(0)
        fld dword ptr [gOne]
        fld dword ptr [gFlyCarZero]
        fld dword ptr [gFlyCarZero]
L0041963e:
        mov ecx, dword ptr [esi+0x8]
        fld dword ptr [ecx+0x4]
        fmul dword ptr [gFlyCarAccelerationRate2]
        fchs
        fstp dword ptr [esp+0x1c]
        fxch st(1)
        fmul dword ptr [esp+0x1c]
        fld dword ptr [esp+0x78]
        fxch st(2)
        fmul dword ptr [esp+0x1c]
        fld dword ptr [esp+0x7c]
        fxch st(4)
        fmul dword ptr [esp+0x1c]
        fxch st(2)
        fstp dword ptr [esp+0xdc]
        fxch st(2)
        fadd dword ptr [esp+0xdc]
        fxch st(2)
        fstp dword ptr [esp+0xe0]
        fxch st(2)
        fadd dword ptr [esp+0xe0]
        fxch st(2)
        fadd dword ptr [esp+0x74]
        fxch st(1)
        fstp dword ptr [esp+0x78]
        fxch st(1)
        fstp dword ptr [esp+0x7c]
        fstp dword ptr [esp+0x74]
L004196a4:
        mov ebx, dword ptr [esp+0xec]
L004196ab:
        cmp esi, edi
        je L0041986d
        cmp dword ptr [esi+0xc], 0x7
        jl L0041986d
        fld dword ptr [esi+0x1254]
        fcomp dword ptr [esi+0x1258]
        fnstsw ax
        test ah, 0x41
        jne L004196dc
        mov edx, dword ptr [esi+0x1258]
        mov dword ptr [esi+0x1254], edx
L004196dc:
        fld dword ptr [esi+0x1254]
        fld dword ptr [esi+0x1258]
        fchs
        fxch st(1)
        fcomp st(1)
        fnstsw ax
        test ah, 0x1
        je L004196fd
        fstp dword ptr [esi+0x1254]
        jmp L004196ff
L004196fd:
        fstp st(0)
L004196ff:
        test dword ptr [esi+0x12d0], 0x830000
        jne L00419843
        mov eax, dword ptr [gUNK_0074cf98]
        test eax, eax
        jne L00419734
        mov eax, dword ptr [esi+0x12d4]
        test eax, eax
        jg L00419843
        mov eax, dword ptr [esi+0x12d8]
        test eax, eax
        jg L00419843
L00419734:
        fld dword ptr [esi+0x126c]
        fcomp dword ptr [esi+0x121c]
        fnstsw ax
        test ah, 0x1
        jne L0041975e
        fld dword ptr [esi+0x1270]
        fcomp dword ptr [esi+0x121c]
        fnstsw ax
        test ah, 0x1
        je L00419843
L0041975e:
        fld dword ptr [esi+0x122c]
        mov eax, dword ptr [esi+0x8]
        fsub dword ptr [esi+0x1244]
        fld dword ptr [eax+0x7c]
        fxch st(1)
        fdivr dword ptr [esp+0x1f8]
        fld dword ptr [esi+0x1350]
        fld dword ptr [eax+0x78]
        fxch st(1)
        fmulp st(3), st(0)
        fld dword ptr [eax+0x74]
        fxch st(1)
        fmul dword ptr [esi+0x134c]
        fxch st(1)
        fmul dword ptr [esi+0x1348]
        fxch st(1)
        faddp st(3), st(0)
        faddp st(2), st(0)
        fld dword ptr [esp+0x1f8]
        fmul dword ptr [esi+0x1254]
        fxch st(1)
        fmulp st(2), st(0)
        fchs
        fstp dword ptr [esp+0x1c]
        fchs
        fld dword ptr [esp+0x1c]
        fld st(1)
        fxch st(1)
        fabs
        fxch st(1)
        fabs
        fxch st(1)
        fst dword ptr [esp+0x5c]
        fxch st(1)
        fst dword ptr [esp+0x5c]
        fcompp
        fnstsw ax
        test ah, 0x1
        jne L004197ee
        fld st(0)
        fmul dword ptr [esp+0x1c]
        fcomp dword ptr [gFlyCarZero]
        fnstsw ax
        test ah, 0x1
        je L004197f4
L004197ee:
        fstp st(0)
        fld dword ptr [esp+0x1c]
L004197f4:
        mov ecx, dword ptr [gKey_mapping+0xbc]
        mov eax, 0x8f
        cmp ecx, eax
        jl L0041980b
        cmp dword ptr [gKey_mapping+0xc0], eax
        jge L00419834
L0041980b:
        fld dword ptr [esi+0x1254]
        fadd st(0), st(1)
        fld st(0)
        fmul st(0), st(2)
        fcomp dword ptr [gFlyCarZero]
        fstp dword ptr [esi+0x1254]
        fnstsw ax
        test ah, 0x41
        jne L00419834
        mov dword ptr [esi+0x1254], 0x0
L00419834:
        fmul dword ptr [gFloat_005897c8]
        call _ftol
        mov edi, eax
        jmp L00419845
L00419843:
        xor edi, edi
L00419845:
        cmp dword ptr [esi+0xc], 0x8
        jne L0041986d
        fld dword ptr [esp+0x13c]
        fsub dword ptr [esp+0x140]
        fmul dword ptr [gFloat_005895d0]
        call _ftol
        mov ecx, edi
        sub ecx, eax
        call SetJoystickFFBSteeringForce
L0041986d:
        xor ecx, ecx
        cmp ebp, ecx
        je L0041b8e8
        lea eax, dword ptr [esi+0x1264]
        mov dword ptr [esp+0x20], ecx
        mov dword ptr [esp+0x3c], -0x1
        mov dword ptr [esp+0x40], ecx
        lea edx, dword ptr [esp+0x168]
        lea ebx, dword ptr [esp+0x198]
        mov dword ptr [esp+0x38], eax
        mov dword ptr [esp+0x1c], ecx
        mov dword ptr [esp+0x48], ecx
L004198a7:
        mov eax, dword ptr [esp+0x1c]
        mov eax, dword ptr [esp+eax+0xf0]
        test eax, eax
        mov dword ptr [esp+0x14], eax
        je L004199c8
        mov ecx, eax
        mov eax, dword ptr [ecx]
        test eax, eax
        je L004199c8
        mov ebp, dword ptr [eax+0x4]
        test ebp, ebp
        je L004199c8
        mov edi, ebp
        or ecx, -0x1
        xor eax, eax
        repne scasb
        not ecx
        dec ecx
        cmp ecx, 0xb
        jne L004199c8
        cmp byte ptr [ebp+0x5], 0x7c
        jne L004199c8
        mov ecx, dword ptr [esp+0x48]
        xor eax, eax
        test ecx, ecx
        jle L0041991b
        mov edi, dword ptr [esp+0x20]
        mov ebp, dword ptr [esp+0x14]
        lea ecx, dword ptr [esp+0x120]
L0041990d:
        cmp ebp, dword ptr [ecx]
        je L00419923
        inc eax
        add ecx, 0x4
        cmp eax, edi
        jl L0041990d
        jmp L00419923
L0041991b:
        mov edi, dword ptr [esp+0x20]
        mov ebp, dword ptr [esp+0x14]
L00419923:
        cmp eax, edi
        jne L004199c8
        mov eax, dword ptr [esp+0x38]
        mov ecx, dword ptr [esp+0x1c]
        fld dword ptr [eax]
        mov eax, dword ptr [esi+0x10]
        fld dword ptr [eax+0x38]
        fxch st(1)
        fchs
        fxch st(1)
        fmul st(0), st(1)
        fld dword ptr [ebx-0x4]
        fld dword ptr [esp+ecx+0x80]
        fxch st(2)
        fstp dword ptr [edx-0x4]
        fld dword ptr [eax+0x3c]
        fmul st(0), st(3)
        fxch st(2)
        fmul dword ptr [gFloat_005897cc]
        fxch st(2)
        fstp dword ptr [edx]
        fld dword ptr [eax+0x40]
        fmul st(0), st(3)
        fxch st(2)
        fstp st(3)
        fld st(2)
        fxch st(2)
        fstp dword ptr [edx+0x4]
        fadd dword ptr [edx-0x4]
        fxch st(1)
        fcomp dword ptr [esp+0x40]
        fld dword ptr [ebx+0x4]
        fld st(2)
        fxch st(2)
        fstp dword ptr [edx-0x4]
        fld dword ptr [edx]
        fadd dword ptr [ebx]
        fnstsw ax
        test ah, 0x41
        fstp dword ptr [edx]
        mov eax, dword ptr [esp+0x48]
        fadd dword ptr [edx+0x4]
        fxch st(1)
        fstp dword ptr [esp+eax+0x104]
        fstp dword ptr [edx+0x4]
        jne L004199b0
        fstp dword ptr [esp+0x40]
        mov dword ptr [esp+0x3c], edi
        jmp L004199b2
L004199b0:
        fstp st(0)
L004199b2:
        mov dword ptr [esp+eax+0x120], ebp
        inc edi
        add edx, 0xc
        add eax, 0x4
        mov dword ptr [esp+0x20], edi
        mov dword ptr [esp+0x48], eax
L004199c8:
        mov eax, dword ptr [esp+0x1c]
        mov ebp, dword ptr [esp+0x38]
        add eax, 0x4
        add ebx, 0xc
        add ebp, 0x4
        cmp eax, 0x10
        mov dword ptr [esp+0x38], ebp
        mov dword ptr [esp+0x1c], eax
        jl L004198a7
        mov eax, dword ptr [esp+0x3c]
        xor ebp, ebp
        cmp eax, ebp
        jl L00419ac6
        lea ecx, dword ptr [eax*4]
        lea eax, dword ptr [eax+eax*2]
        shl eax, 0x2
        lea edx, dword ptr [esp+ecx+0x104]
        mov edi, dword ptr [esi+0x10]
        fld dword ptr [esp+eax+0x164]
        lea ebp, dword ptr [esp+eax+0x164]
        lea ebx, dword ptr [esp+eax+0x168]
        fmul dword ptr [gFloat_005896d4]
        fld dword ptr [edx]
        fxch st(1)
        fstp dword ptr [ebp]
        fld dword ptr [ebx]
        fmul dword ptr [gFloat_005896d4]
        fxch st(1)
        fchs
        fxch st(1)
        fstp dword ptr [ebx]
        lea eax, dword ptr [esp+eax+0x16c]
        mov dword ptr [esp+0xbc], ecx
        mov dword ptr [esp+0x5c], eax
        mov eax, dword ptr [edx]
        mov dword ptr [esp+0x90], eax
        mov eax, dword ptr [esp+0x5c]
        mov ecx, dword ptr [esi+0x8]
        mov edx, dword ptr [esp+0xbc]
        fld dword ptr [eax]
        fmul dword ptr [gFloat_005896d4]
        mov edx, dword ptr [esp+edx+0x120]
        push 0x0
        lea ebx, dword ptr [esp+0xdc]
        push 0x0
        fstp dword ptr [eax]
        fld dword ptr [edi+0x38]
        fmul st(0), st(1)
        mov eax, dword ptr [esp+0x98]
        add ecx, 0x68
        push ebx
        push ecx
        fstp dword ptr [esp+0xe8]
        fld dword ptr [edi+0x3c]
        fmul st(0), st(1)
        mov ecx, dword ptr [esi+0x8]
        push ebp
        push eax
        fstp dword ptr [esp+0xf4]
        fld dword ptr [edi+0x40]
        fmul st(0), st(1)
        fstp dword ptr [esp+0xf8]
        fstp st(0)
        call SmashEnvironment
        fstp st(0)
        xor ebp, ebp
L00419ac6:
        mov edi, dword ptr [esp+0xe4]
        mov ecx, 0x1
        call FlushSmashQueue
        fld dword ptr [esi+0x1348]
        fld dword ptr [esi+0x134c]
        fld dword ptr [esi+0x1350]
        fxch st(2)
        fst dword ptr [esp+0x14]
        fld st(1)
        fxch st(1)
        fmul dword ptr [esp+0x14]
        fxch st(1)
        fmul st(0), st(2)
        fxch st(3)
        fst dword ptr [esp+0x14]
        fmul dword ptr [esp+0x14]
        fxch st(3)
        faddp st(1), st(0)
        fld dword ptr [esi+0x1348]
        fxch st(3)
        faddp st(1), st(0)
        mov eax, dword ptr [esi+0x8]
        fld dword ptr [eax+0x1a8]
        fxch st(1)
        fsqrt
        fst dword ptr [esp+0x5c]
        fdivr qword ptr [gZero]
        fst dword ptr [esp+0x5c]
        fstp dword ptr [esp+0x1c]
        fxch st(2)
        fmul dword ptr [esp+0x1c]
        fld dword ptr [eax+0x1ac]
        fld dword ptr [eax+0x1b0]
        fxch st(2)
        fstp dword ptr [esi+0x1348]
        fld dword ptr [esi+0x134c]
        fmul dword ptr [esp+0x1c]
        fxch st(4)
        fmul dword ptr [gFloat_005896b4]
        fxch st(4)
        fstp dword ptr [esi+0x134c]
        fld dword ptr [esi+0x1350]
        fmul dword ptr [esp+0x1c]
        fxch st(1)
        fmul dword ptr [gFloat_005896b4]
        fxch st(1)
        fst dword ptr [esp+0x40]
        fxch st(2)
        fmul dword ptr [gFloat_005896b4]
        fxch st(2)
        fstp dword ptr [esi+0x1350]
        fld dword ptr [edi+0x4]
        fxch st(4)
        fstp dword ptr [esp+0xb0]
        fld dword ptr [edi+0x1c]
        fxch st(1)
        fstp dword ptr [esp+0xb4]
        fld dword ptr [esi+0x134c]
        fxch st(2)
        fstp dword ptr [esp+0xb8]
        fxch st(3)
        fmul dword ptr [esi+0x1348]
        fxch st(3)
        fmul dword ptr [esp+0x40]
        cmp esi, ebp
        faddp st(3), st(0)
        fmul dword ptr [edi+0x10]
        faddp st(2), st(0)
        fxch st(1)
        fstp st(1)
        je L00419be8
        cmp dword ptr [esi+0xc], 0x5
        jle L00419be8
        cmp dword ptr [esi+0x1c4], ebp
        je L00419be8
        fstp st(0)
        fld dword ptr [gOne]
L00419be8:
        mov eax, dword ptr [esi+0x1274]
        lea ecx, dword ptr [eax+eax*4]
        fmul dword ptr [ecx*8+gCurrent_race+0xf10]
        fcom dword ptr [gFlyCarZero]
        fnstsw ax
        test ah, 0x41
        jne L00419e4b
        fld dword ptr [esp+0xb8]
        mov eax, dword ptr [esi+0x8]
        fabs
        fmul dword ptr [eax+0x4]
        fmul dword ptr [gFlyCarAccelerationRate2]
        fld dword ptr [eax+0x4]
        fmul dword ptr [gFlyCarAccelerationRate2]
        fxch st(1)
        fmul st(0), st(2)
        fxch st(1)
        fstp st(2)
        fdiv dword ptr [esi+0x12a4]
        fst dword ptr [esp+0x10]
        fcomp st(1)
        fnstsw ax
        test ah, 0x41
        jne L00419c48
        fstp dword ptr [esp+0x10]
        jmp L00419c4a
L00419c48:
        fstp st(0)
L00419c4a:
        cmp dword ptr [esi+0x12e8], 0x4
        jne L00419dc1
        fld dword ptr [esi+0x126c]
        fcomp dword ptr [esi+0x121c]
        fnstsw ax
        test ah, 0x40
        je L00419dc1
        fld dword ptr [esi+0x1270]
        fcomp dword ptr [esi+0x121c]
        fnstsw ax
        test ah, 0x40
        je L00419dc1
        fld dword ptr [edi+0x18]
        fmul dword ptr [esi+0x1244]
        fstp dword ptr [esp+0x64]
        fld dword ptr [edi+0x1c]
        fmul dword ptr [esi+0x1244]
        fstp dword ptr [esp+0x68]
        fld dword ptr [edi+0x20]
        fmul dword ptr [esi+0x1244]
        fld dword ptr [esi+0x122c]
        fsub dword ptr [esi+0x1244]
        fxch st(1)
        fstp dword ptr [esp+0x6c]
        fld dword ptr [edi+0x24]
        fadd dword ptr [esp+0x64]
        fld dword ptr [esp+0x30]
        fld dword ptr [esp+0x34]
        fld dword ptr [esp+0x2c]
        fxch st(3)
        fstp dword ptr [esp+0x64]
        fld dword ptr [edi+0x28]
        fadd dword ptr [esp+0x68]
        fxch st(2)
        fmul st(0), st(4)
        fld dword ptr [esp+0x64]
        fxch st(2)
        fmul st(0), st(5)
        fxch st(3)
        fstp dword ptr [esp+0x68]
        fld dword ptr [edi+0x2c]
        fadd dword ptr [esp+0x6c]
        fxch st(4)
        fmul st(0), st(5)
        fld dword ptr [esp+0x68]
        fxch st(5)
        fst dword ptr [esp+0x6c]
        fxch st(1)
        fst dword ptr [esp+0x2c]
        fxch st(2)
        fst dword ptr [esp+0x30]
        fxch st(4)
        fst dword ptr [esp+0x34]
        fxch st(3)
        fmul dword ptr [gFloat_005896d4]
        fstp dword ptr [esp+0x134]
        fxch st(1)
        fmul dword ptr [gFloat_005896d4]
        fxch st(4)
        fmul dword ptr [gFloat_005896d4]
        fxch st(1)
        fmul dword ptr [gFloat_005896d4]
        fxch st(3)
        fmul dword ptr [gFloat_005896d4]
        fxch st(2)
        fmul dword ptr [gFloat_005896d4]
        fxch st(1)
        lea edx, dword ptr [esp+0x5c]
        push ebp
        fstp dword ptr [esp+0x13c]
        fxch st(2)
        fstp dword ptr [esp+0x140]
        fxch st(2)
        fstp dword ptr [esp+0xdc]
        fxch st(1)
        fstp dword ptr [esp+0xe0]
        lea eax, dword ptr [esp+0x50]
        push edx
        mov edx, dword ptr [gTrack_actor]
        lea ecx, dword ptr [esp+0x1cc]
        fstp dword ptr [esp+0xe8]
        push eax
        push ecx
        push edx
        lea edx, dword ptr [esp+0xec]
        lea ecx, dword ptr [esp+0x148]
        fstp st(0)
        call ActorFindFace
        fld dword ptr [esp+0x4c]
        fcomp dword ptr [gOne]
        fnstsw ax
        test ah, 0x41
        jne L00419df5
        mov dword ptr [esi+0x12a8], 0x1
        jmp L00419df5
L00419dc1:
        cmp dword ptr [esi+0x12a8], ebp
        je L00419e3d
        fld dword ptr [esi+0x126c]
        fcomp dword ptr [esi+0x121c]
        fnstsw ax
        test ah, 0x1
        jne L00419def
        fld dword ptr [esi+0x1270]
        fcomp dword ptr [esi+0x121c]
        fnstsw ax
        test ah, 0x1
        je L00419df5
L00419def:
        mov dword ptr [esi+0x12a8], ebp
L00419df5:
        cmp dword ptr [esi+0x12a8], ebp
        je L00419e3d
        fld dword ptr [esi+0x1244]
        fld dword ptr [esi+0x1244]
        fsub dword ptr [esi+0x60]
        fxch st(1)
        fsub dword ptr [esi+0x122c]
        fld dword ptr [esi+0x122c]
        fxch st(1)
        fdivp st(2), st(0)
        fsub dword ptr [esi+0x60]
        fxch st(1)
        fmul dword ptr [esp+0x10]
        fstp dword ptr [esp+0x10]
        fmul dword ptr [esp+0x10]
        fadd dword ptr [esp+0xa4]
        fstp dword ptr [esp+0xa4]
L00419e3d:
        fld dword ptr [esp+0x78]
        fsub dword ptr [esp+0x10]
        fstp dword ptr [esp+0x78]
        jmp L00419e4d
L00419e4b:
        fstp st(0)
L00419e4d:
        fld dword ptr [esi+0x1348]
        fld dword ptr [esi+0x1350]
        fld dword ptr [esi+0x134c]
        fxch st(2)
        fmul dword ptr [esp+0xb0]
        fxch st(1)
        fmul dword ptr [esp+0xb8]
        fxch st(2)
        fmul dword ptr [esp+0xb4]
        fxch st(2)
        faddp st(1), st(0)
        fld dword ptr [esi+0x1350]
        fxch st(2)
        faddp st(1), st(0)
        fld dword ptr [esp+0xb8]
        fld dword ptr [esi+0x1348]
        fxch st(2)
        fstp dword ptr [esp+0x1c]
        fxch st(2)
        fmul dword ptr [esp+0x1c]
        fld dword ptr [esi+0x134c]
        fxch st(3)
        fsub st(0), st(1)
        fxch st(2)
        fmul dword ptr [esp+0x1c]
        fxch st(3)
        fmul dword ptr [esp+0x1c]
        fxch st(2)
        fst dword ptr [esp+0xa0]
        fcomp dword ptr [gFlyCarZero]
        fld dword ptr [esp+0xb0]
        fld dword ptr [esp+0xb4]
        fxch st(4)
        fstp dword ptr [esp+0x98]
        fsub dword ptr [esp+0x98]
        fxch st(2)
        fstp dword ptr [esp+0x9c]
        fxch st(2)
        fsub dword ptr [esp+0x9c]
        fxch st(1)
        fstp dword ptr [esp+0x98]
        fnstsw ax
        fstp dword ptr [esp+0x9c]
        test ah, 0x1
        fstp st(0)
        mov dword ptr [esp+0x24], 0x3f800000
        jne L00419f1f
        mov dword ptr [esp+0x24], -0x40800000
L00419f1f:
        fld dword ptr [esp+0x9c]
        fld dword ptr [esp+0x98]
        fmul dword ptr [esp+0x98]
        fld dword ptr [esi+0x1348]
        fxch st(2)
        fmul dword ptr [esp+0x9c]
        fld dword ptr [esp+0xa0]
        fxch st(1)
        faddp st(2), st(0)
        fld dword ptr [esi+0x134c]
        fxch st(1)
        fmul dword ptr [esp+0xa0]
        mov ecx, dword ptr [esi+0x8]
        faddp st(2), st(0)
        fld dword ptr [esi+0x1254]
        fxch st(2)
        fsqrt
        fxch st(3)
        fchs
        fxch st(2)
        fmulp st(3), st(0)
        fld dword ptr [ecx+0x78]
        fxch st(3)
        fstp dword ptr [esp+0x18]
        fld st(0)
        fld st(2)
        fxch st(1)
        fmul st(0), st(2)
        fld dword ptr [esi+0x134c]
        fld dword ptr [esp+0x24]
        fmul dword ptr [esp+0x18]
        fxch st(3)
        fmul st(0), st(5)
        faddp st(2), st(0)
        fmulp st(5), st(0)
        fsqrt
        fld dword ptr [ecx+0x74]
        fmul dword ptr [esi+0x1348]
        faddp st(5), st(0)
        fld dword ptr [ecx+0x7c]
        fmul dword ptr [esi+0x1350]
        faddp st(5), st(0)
        fst dword ptr [esp+0x5c]
        fst dword ptr [esp+0x40]
        fcomp dword ptr [gFloat_005895e8]
        fxch st(3)
        fsubp st(3), st(0)
        fxch st(2)
        fnstsw ax
        fstp dword ptr [esp+0x18]
        test ah, 0x41
        jne L0041a005
        fld dword ptr [esp+0x40]
        fdivr qword ptr [gZero]
        mov dword ptr [esp+0xc8], 0x0
        fld st(0)
        fmul st(0), st(3)
        fxch st(1)
        fmul st(0), st(2)
        fxch st(1)
        fstp dword ptr [esp+0xc0]
        fstp dword ptr [esp+0xc4]
        fstp st(0)
        fstp st(0)
        jmp L0041a02a
L0041a005:
        fstp st(0)
        fstp st(0)
        mov dword ptr [esp+0xc0], 0x3f800000
        mov dword ptr [esp+0xc4], 0x0
        mov dword ptr [esp+0xc8], 0x0
L0041a02a:
        fld dword ptr [ecx+0xc]
        fld dword ptr [esi+0x134c]
        fld dword ptr [esi+0x1350]
        fxch st(2)
        fmul dword ptr [gFloat_005897d0]
        fxch st(1)
        fchs
        fld st(2)
        fmul st(0), st(3)
        fld st(1)
        fmul st(0), st(2)
        fxch st(3)
        fst dword ptr [esp+0x40]
        fdiv dword ptr [esp+0x1f8]
        fxch st(3)
        faddp st(1), st(0)
        fld dword ptr [esi+0x1244]
        fsub dword ptr [esi+0x122c]
        fxch st(1)
        fsqrt
        fxch st(3)
        fmul dword ptr [esp+0x18]
        fxch st(3)
        fst dword ptr [esp+0x5c]
        fxch st(1)
        fdivp st(3), st(0)
        fcom dword ptr [gFloat_005895e8]
        fxch st(2)
        fst dword ptr [esp+0x44]
        fchs
        fstp dword ptr [esp+0x38]
        fnstsw ax
        test ah, 0x41
        fxch st(1)
        jne L0041a0bf
        fdivr qword ptr [gZero]
        mov dword ptr [esp+0x50], 0x0
        fld st(0)
        fmul st(0), st(3)
        fxch st(1)
        fmul st(0), st(2)
        fxch st(1)
        fstp dword ptr [esp+0x54]
        fstp dword ptr [esp+0x58]
        fstp st(0)
        fstp st(0)
        jmp L0041a0dd
L0041a0bf:
        fstp st(0)
        fstp st(0)
        fstp st(0)
        mov dword ptr [esp+0x50], 0x3f800000
        mov dword ptr [esp+0x54], 0x0
        mov dword ptr [esp+0x58], 0x0
L0041a0dd:
        fld dword ptr [esp+0xc4]
        fld dword ptr [esp+0xc0]
        fmul dword ptr [esp+0x98]
        fld dword ptr [esp+0xc8]
        fxch st(2)
        fmul dword ptr [esp+0x9c]
        fld dword ptr [esp+0x98]
        fld dword ptr [esp+0x9c]
        fxch st(4)
        fmul dword ptr [esp+0xa0]
        fxch st(2)
        faddp st(3), st(0)
        fld dword ptr [esi+0x1254]
        fxch st(2)
        faddp st(3), st(0)
        fxch st(1)
        fabs
        fxch st(2)
        fst dword ptr [esp+0xbc]
        fxch st(2)
        fld st(2)
        fabs
        fst dword ptr [esp+0x5c]
        fstp dword ptr [esp+0x4c]
        fxch st(1)
        fmul dword ptr [esp+0x50]
        fld dword ptr [esp+0xa0]
        fxch st(4)
        fmul dword ptr [esp+0x54]
        fld dword ptr [esi+0x122c]
        fxch st(1)
        faddp st(2), st(0)
        fxch st(4)
        fmul dword ptr [esp+0x58]
        fxch st(4)
        fsub dword ptr [esi+0x60]
        fld dword ptr [esi+0x1254]
        fxch st(5)
        faddp st(2), st(0)
        fxch st(4)
        fcomp dword ptr [gFlyCarZero]
        fxch st(3)
        mov eax, dword ptr [esi+0x12b8]
        fmulp st(3), st(0)
        fxch st(2)
        mov dword ptr [esp+0x3c], eax
        fnstsw ax
        fmulp st(2), st(0)
        fxch st(1)
        fxch st(1)
        test ah, 0x41
        jne L0041a19f
        fadd st(0), st(1)
        fxch st(1)
        jmp L0041a1a3
L0041a19f:
        fsub st(0), st(1)
        fxch st(1)
L0041a1a3:
        fstp st(0)
        fld dword ptr [ecx+0x4]
        fdiv dword ptr [esp+0x1f8]
        fld dword ptr [esi+0x1298]
        fdiv dword ptr [esi+0x12a0]
        fld dword ptr [esp+0x78]
        fld dword ptr [esp+0x74]
        fmul dword ptr [esp+0xc0]
        fld dword ptr [esp+0x7c]
        fxch st(4)
        fmulp st(5), st(0)
        fxch st(4)
        fchs
        fxch st(1)
        fmul dword ptr [esp+0xc4]
        faddp st(4), st(0)
        fxch st(2)
        fmul dword ptr [esp+0xc8]
        fld dword ptr [gOne]
        fxch st(1)
        faddp st(4), st(0)
        fsub dword ptr [esp+0x70]
        fld dword ptr [esp+0x44]
        fxch st(4)
        fsubp st(3), st(0)
        fld dword ptr [esp+0x70]
        fxch st(3)
        fxch st(4)
        fxch st(3)
        fxch st(1)
        fdivr st(0), st(4)
        fxch st(2)
        fadd dword ptr [esi+0x1294]
        fxch st(2)
        fstp dword ptr [esp+0x10]
        fxch st(2)
        fadd dword ptr [esp+0x10]
        fxch st(2)
        fchs
        fmul dword ptr [esp+0x10]
        fxch st(2)
        fstp dword ptr [esp+0x44]
        fld dword ptr [esi+0x122c]
        fxch st(2)
        fadd dword ptr [esp+0x38]
        fld dword ptr [esi+0x1244]
        fsubp st(3), st(0)
        fstp dword ptr [esp+0x38]
        fxch st(1)
        fmul dword ptr [esp+0x44]
        fld dword ptr [esp+0xb0]
        fmul dword ptr [esp+0x50]
        fxch st(1)
        fmul dword ptr [esi+0x1254]
        fxch st(1)
        fxch st(2)
        fxch st(1)
        fld dword ptr [esp+0xb4]
        fmul dword ptr [esp+0x54]
        fxch st(1)
        fstp dword ptr [esp+0x48]
        faddp st(2), st(0)
        fld dword ptr [esp+0xb8]
        fmul dword ptr [esp+0x58]
        fld dword ptr [ecx+0x4]
        fld dword ptr [esi+0x1294]
        fxch st(2)
        faddp st(4), st(0)
        fld dword ptr [esp+0x74]
        fxch st(1)
        fmulp st(4), st(0)
        mov edi, dword ptr [esi+0x614]
        mov ecx, dword ptr [esi+0x5e8]
        fmul dword ptr [esp+0x50]
        fld dword ptr [esp+0x78]
        fxch st(4)
        fdiv dword ptr [esp+0x1f8]
        fxch st(4)
        lea eax, dword ptr [ecx+edi]
        cdq
        sub eax, edx
        sar eax, 0x1
        cmp eax, 0x14
        fmul dword ptr [esp+0x54]
        faddp st(1), st(0)
        fld dword ptr [esp+0x7c]
        fmul dword ptr [esp+0x58]
        faddp st(1), st(0)
        faddp st(3), st(0)
        fmul dword ptr [esi+0x12c0]
        fxch st(2)
        fstp dword ptr [esp+0x20]
        fdivp st(1), st(0)
        fstp st(1)
        fld dword ptr [esi+0x12c0]
        fsub st(0), st(1)
        fstp dword ptr [esp+0x1c]
        jle L0041a313
        add eax, -0x14
        mov dword ptr [esp+0x5c], eax
        fild dword ptr [esp+0x5c]
        fmul dword ptr [gFloat_005897d4]
        fsubr dword ptr [gOne]
        fld st(0)
        fmul st(0), st(1)
        fmulp st(2), st(0)
        fstp st(0)
L0041a313:
        mov eax, dword ptr [esi+0x5bc]
        mov edx, dword ptr [esi+0x590]
        add eax, edx
        cdq
        sub eax, edx
        sar eax, 0x1
        cmp eax, 0x14
        jle L0041a350
        add eax, -0x14
        mov dword ptr [esp+0x5c], eax
        fild dword ptr [esp+0x5c]
        fmul dword ptr [gFloat_005897d4]
        fsubr dword ptr [gOne]
        fld st(0)
        fmul st(0), st(1)
        fmul dword ptr [esp+0x1c]
        fstp dword ptr [esp+0x1c]
        fstp st(0)
L0041a350:
        fld dword ptr [esp+0x80]
        fadd dword ptr [esp+0x84]
        fld dword ptr [esi+0x12cc]
        fld dword ptr [esi+0x122c]
        fsub dword ptr [esi+0x1244]
        fxch st(1)
        fmulp st(2), st(0)
        fxch st(1)
        fadd st(0), st(2)
        fxch st(1)
        fstp st(2)
        fld st(1)
        fmul st(0), st(2)
        fmul dword ptr [esi+0x1254]
        fld dword ptr [esp+0x88]
        fadd dword ptr [esp+0x8c]
        fxch st(1)
        fmul dword ptr [esi+0x1254]
        fxch st(1)
        fxch st(2)
        fxch st(1)
        fld dword ptr [esi+0x12c8]
        fxch st(1)
        fsub dword ptr [gFloat_00589668]
        fsqrt
        fxch st(1)
        fmulp st(3), st(0)
        fst dword ptr [esp+0x5c]
        fxch st(2)
        fadd dword ptr [esp+0x1c]
        fxch st(2)
        fstp st(3)
        fstp dword ptr [esp+0x4c]
        fst dword ptr [esp+0x94]
        fdiv st(0), st(1)
        fstp dword ptr [esp+0x14]
        fstp st(0)
        fld dword ptr [esp+0x14]
        fadd dword ptr [esp+0x4c]
        fld dword ptr [esp+0x20]
        fabs
        fxch st(1)
        fst dword ptr [esp+0x70]
        fabs
        fxch st(1)
        fxch st(1)
        fcompp
        fnstsw ax
        test ah, 0x41
        jne L0041a424
        fld dword ptr [esp+0x20]
        fdiv dword ptr [esp+0x70]
        fld dword ptr [esp+0x4c]
        fld dword ptr [esp+0x14]
        fxch st(2)
        fabs
        fxch st(1)
        fmul st(0), st(1)
        fxch st(2)
        fmul st(0), st(1)
        fxch st(2)
        fstp dword ptr [esp+0x4c]
        fxch st(1)
        fstp dword ptr [esp+0x14]
        fstp st(0)
L0041a424:
        fld dword ptr [esp+0x94]
        fadd dword ptr [esp+0x4c]
        fmul dword ptr [esp+0x20]
        fcomp dword ptr [gFlyCarZero]
        fnstsw ax
        test ah, 0x1
        je L0041a454
        fld dword ptr [esp+0x4c]
        fchs
        fstp dword ptr [esp+0x4c]
        fld dword ptr [esp+0x14]
        fchs
        fstp dword ptr [esp+0x14]
L0041a454:
        fld dword ptr [esp+0x14]
        fadd dword ptr [esp+0x4c]
        fld dword ptr [esp+0x3c]
        fsub dword ptr [esp+0x4c]
        fxch st(1)
        fsubr dword ptr [esp+0x20]
        test dword ptr [esi+0x12d0], 0x100000
        fstp dword ptr [esp+0x20]
        je L0041a48e
        cmp ecx, 0x3c
        jge L0041a48e
        cmp edi, 0x3c
        jge L0041a48e
        fsub dword ptr [esp+0x20]
        mov dword ptr [esi+0x135c], ebp
L0041a48e:
        fld dword ptr [esi+0x12a0]
        fdivr st(0), st(1)
        lea ecx, dword ptr [esp+0x100]
        lea edx, dword ptr [esp+0x130]
        push ecx
        lea eax, dword ptr [esp+0x14c]
        push edx
        push eax
        lea edx, dword ptr [esp+0x150]
        mov ecx, esi
        fstp dword ptr [esp+0x48]
        fstp st(0)
        fld dword ptr [esp+0x44]
        fld dword ptr [esp+0x48]
        fmul dword ptr [esp+0x48]
        fxch st(1)
        fmul dword ptr [esp+0x44]
        fxch st(1)
        fst dword ptr [esp+0xa0]
        fxch st(1)
        fstp dword ptr [esp+0x9c]
        fadd dword ptr [esp+0x9c]
        fsqrt
        fmul dword ptr [gFloat_00589650]
        fstp dword ptr [esp+0x34]
        call GetOilFrictionFactors
        lea ebx, dword ptr [esi+0x16cc]
        xor edi, edi
L0041a501:
        fld dword ptr [ebx]
        fcomp dword ptr [gFlyCarZero]
        fnstsw ax
        test ah, 0x40
        jne L0041a51f
        push edi
        lea edx, dword ptr [esp+0xf4]
        mov ecx, esi
        call ConditionallyNoteSkid
L0041a51f:
        inc edi
        add ebx, 0x4
        cmp edi, 0x4
        jl L0041a501
        cmp esi, ebp
        je L0041a53e
        cmp dword ptr [esi+0xc], 0x5
        jle L0041a53e
        mov ecx, dword ptr [esi+0x4d0]
        mov dword ptr [esp+0x1c], ecx
        jmp L0041a546
L0041a53e:
        mov dword ptr [esp+0x1c], 0x3f800000
L0041a546:
        fld dword ptr [esi+0x122c]
        fsub dword ptr [esi+0x60]
        fld dword ptr [esi+0x1228]
        fld dword ptr [esi+0x1224]
        fsub dword ptr [esi+0x58]
        fxch st(1)
        fsub dword ptr [esi+0x5c]
        fxch st(2)
        fstp dword ptr [esp+0x5c]
        mov ecx, dword ptr [esi+0x8]
        mov edx, dword ptr [esp+0x5c]
        fstp dword ptr [esp+0xcc]
        mov dword ptr [esp+0xd4], edx
        cmp esi, ebp
        fstp dword ptr [esp+0xd0]
        fld dword ptr [ecx+0x7c]
        fld dword ptr [ecx+0x78]
        fmul dword ptr [esp+0xd4]
        fxch st(1)
        fmul dword ptr [esp+0xd0]
        mov ebx, 0x7
        fsubp st(1), st(0)
        fld dword ptr [esp+0xb0]
        fld dword ptr [esp+0xb4]
        fxch st(2)
        fstp dword ptr [esp+0x64]
        fld dword ptr [ecx+0x74]
        fld dword ptr [ecx+0x7c]
        fmul dword ptr [esp+0xcc]
        fxch st(1)
        fmul dword ptr [esp+0xd4]
        fld dword ptr [esp+0xb8]
        fxch st(1)
        fsubp st(2), st(0)
        fxch st(2)
        fadd dword ptr [esp+0x64]
        fxch st(1)
        fstp dword ptr [esp+0x68]
        fld dword ptr [ecx+0x78]
        fld dword ptr [ecx+0x74]
        fmul dword ptr [esp+0xd0]
        fxch st(1)
        fmul dword ptr [esp+0xcc]
        fxch st(4)
        fadd dword ptr [esp+0x68]
        fxch st(4)
        fsubp st(1), st(0)
        fxch st(1)
        fstp dword ptr [esp+0x64]
        fxch st(2)
        fstp dword ptr [esp+0x68]
        fadd st(0), st(1)
        fstp dword ptr [esp+0x6c]
        fstp st(0)
        je L0041a6da
        cmp dword ptr [esi+0xc], ebx
        jl L0041a6da
        mov edx, dword ptr [esi+0x12d0]
        mov edi, 0x8000
        test edx, 0x10000
        jne L0041a643
        cmp dword ptr [esi+0x12d4], edi
        jle L0041a678
L0041a643:
        fld dword ptr [esi+0x1254]
        fcomp dword ptr [gFlyCarZero]
        fnstsw ax
        test ah, 0x41
        jne L0041a678
        fld dword ptr [esp+0x18]
        fcomp qword ptr [gDouble_00589618]
        fnstsw ax
        test ah, 0x41
        jne L0041a678
        fld dword ptr [esp+0x64]
        fcomp dword ptr [gFlyCarZero]
        fnstsw ax
        test ah, 0x41
        je L0041a6bd
L0041a678:
        test edx, 0x20000
        jne L0041a688
        cmp dword ptr [esi+0x12d8], edi
        jle L0041a6da
L0041a688:
        fld dword ptr [esi+0x1254]
        fcomp dword ptr [gFlyCarZero]
        fnstsw ax
        test ah, 0x1
        je L0041a6da
        fld dword ptr [esp+0x18]
        fcomp qword ptr [gDouble_00589618]
        fnstsw ax
        test ah, 0x1
        je L0041a6da
        fld dword ptr [esp+0x64]
        fcomp dword ptr [gFlyCarZero]
        fnstsw ax
        test ah, 0x1
        je L0041a6da
L0041a6bd:
        fld dword ptr [esp+0x24]
        fcomp dword ptr [gFlyCarZero]
        fnstsw ax
        test ah, 0x41
        jne L0041a6da
        mov eax, dword ptr [esi+0x1294]
        mov dword ptr [esp+0x10], eax
        jmp L0041a71f
L0041a6da:
        fld dword ptr [esp+0x64]
        fabs
        fmul dword ptr [gFloat_005897d8]
        fld dword ptr [esi+0x129c]
        fxch st(1)
        fst dword ptr [esp+0x4c]
        fcomp dword ptr [gOne]
        fnstsw ax
        test ah, 0x41
        jne L0041a707
        mov dword ptr [esp+0x4c], 0x3f800000
L0041a707:
        fld dword ptr [esi+0x129c]
        fsub dword ptr [esi+0x1294]
        fmul dword ptr [esp+0x4c]
        fadd st(0), st(1)
        fstp dword ptr [esp+0x10]
        fstp st(0)
L0041a71f:
        fld dword ptr [esp+0x80]
        fld dword ptr [esp+0x84]
        fsqrt
        mov edx, dword ptr [esi+0x1278]
        mov eax, dword ptr [esi+0x1274]
        lea edx, dword ptr [edx+edx*4]
        lea eax, dword ptr [eax+eax*4]
        fxch st(1)
        fsqrt
        fld dword ptr [esp+0x100]
        fxch st(1)
        fst dword ptr [esp+0x70]
        fld dword ptr [esp+0x130]
        fxch st(2)
        fmul dword ptr [esp+0x1c]
        fxch st(2)
        fmul dword ptr [esp+0x1c]
        fxch st(3)
        fmul dword ptr [esp+0x10]
        fxch st(1)
        fmul dword ptr [esp+0x10]
        fxch st(2)
        fmulp st(1), st(0)
        fxch st(2)
        fmulp st(1), st(0)
        fxch st(1)
        fmul dword ptr [edx*8+gCurrent_race+0xf0c]
        fxch st(1)
        fmul dword ptr [eax*8+gCurrent_race+0xf0c]
        fld dword ptr [esp+0x130]
        fxch st(2)
        fst dword ptr [esp+0x18]
        fxch st(2)
        fcomp dword ptr [gOne]
        fstp dword ptr [esp+0x24]
        fadd dword ptr [esp+0x24]
        fnstsw ax
        test ah, 0x40
        fst dword ptr [esp+0x20]
        fstp dword ptr [esi+0x1358]
        je L0041a945
        fld dword ptr [esp+0x100]
        fcomp dword ptr [gOne]
        fnstsw ax
        test ah, 0x40
        je L0041a945
        cmp dword ptr [esi+0x12c4], ebp
        je L0041a945
        fld dword ptr [esp+0x28]
        fadd st(0), st(0)
        fcomp dword ptr [esp+0x20]
        fnstsw ax
        test ah, 0x41
        jne L0041a945
        fld dword ptr [esi+0x12b8]
        fcomp dword ptr [gFlyCarZero]
        fnstsw ax
        test ah, 0x41
        jne L0041a945
        cmp esi, ebp
        je L0041a839
        cmp dword ptr [esi+0xc], ebx
        jl L0041a839
        fld dword ptr [esi+0x1344]
        fcomp dword ptr [gF1000]
        fnstsw ax
        test ah, 0x41
        jne L0041a945
        cmp dword ptr [esi+0x135c], ebp
        jle L0041a945
L0041a839:
        fld dword ptr [esp+0x28]
        fmul dword ptr [esp+0x28]
        fld dword ptr [esp+0x94]
        mov eax, dword ptr [esp+0x3c]
        fld st(1)
        fmul dword ptr [gFloat_005897dc]
        fxch st(1)
        mov dword ptr [esp+0x4c], eax
        fcompp
        fnstsw ax
        test ah, 0x41
        jne L0041a86d
        fstp st(0)
        fld dword ptr [gFlyCarZero]
        jmp L0041a87c
L0041a86d:
        fmul dword ptr [gFloat_005897dc]
        fsub dword ptr [esp+0x94]
        fsqrt
L0041a87c:
        fcom dword ptr [esp+0x20]
        fnstsw ax
        test ah, 0x1
        je L0041a8fd
        fld dword ptr [esp+0x3c]
        fcomp dword ptr [gFlyCarZero]
        mov dword ptr [esp+0x70], -0x1
        fnstsw ax
        test ah, 0x1
        jne L0041a8a8
        mov dword ptr [esp+0x70], 0x1
L0041a8a8:
        fld dword ptr [esp+0x20]
        fmul dword ptr [gFloat_005897e0]
        fld st(1)
        fmul st(0), st(2)
        fxch st(1)
        fstp st(2)
        fld st(1)
        fmul st(0), st(2)
        fild dword ptr [esp+0x70]
        fxch st(2)
        fsubp st(1), st(0)
        fld dword ptr [esp+0x3c]
        fabs
        fxch st(1)
        fsqrt
        fst dword ptr [esp+0x70]
        fxch st(2)
        fmulp st(2), st(0)
        fst dword ptr [esp+0x70]
        fxch st(1)
        fsubr dword ptr [esp+0x3c]
        fstp st(2)
        fld st(1)
        fabs
        fst dword ptr [esp+0x70]
        fxch st(1)
        fcompp
        fnstsw ax
        test ah, 0x41
        jne L0041a91b
        fstp dword ptr [esp+0x4c]
        jmp L0041a91d
L0041a8fd:
        fstp st(0)
        fld dword ptr [esi+0x1340]
        fld st(0)
        fmul st(0), st(1)
        fmul dword ptr [gFloat_00589640]
        fsub qword ptr [gDouble_00589618]
        fstp dword ptr [esi+0x12bc]
L0041a91b:
        fstp st(0)
L0041a91d:
        fld dword ptr [esp+0x3c]
        fsub dword ptr [esp+0x4c]
        fst dword ptr [esp+0x3c]
        fld st(0)
        fmul st(0), st(1)
        fadd dword ptr [esp+0x90]
        fsqrt
        fmul dword ptr [gFloat_00589650]
        fstp dword ptr [esp+0x28]
        jmp L0041a9f3
L0041a945:
        cmp esi, ebp
        je L0041a9ef
        cmp dword ptr [esi+0xc], ebx
        jl L0041a9ef
        mov edx, dword ptr [esi+0x135c]
        cmp edx, ebp
        jle L0041a9ef
        fld dword ptr [esi+0x1340]
        fcomp dword ptr [esi+0x1344]
        fnstsw ax
        test ah, 0x41
        jne L0041a9ef
        cmp dword ptr [esi+0x12c4], ebp
        jne L0041a9ef
        test dword ptr [esi+0x12d0], 0x4000000
        jne L0041a995
        mov dword ptr [esi+0x12c4], 0x1
L0041a995:
        fld dword ptr [esi+0x1340]
        fsub dword ptr [esi+0x1344]
        lea eax, dword ptr [edx+edx*4]
        lea edx, dword ptr [eax+eax*4]
        shl edx, 0x4
        mov dword ptr [esp+0x90], edx
        fild dword ptr [esp+0x90]
        fdivp st(1), st(0)
        fsubr dword ptr [gOne]
        fcom dword ptr [gFloat_005895c4]
        fnstsw ax
        test ah, 0x1
        je L0041a9d5
        fstp st(0)
        fld dword ptr [gFloat_005895c4]
L0041a9d5:
        fld dword ptr [esp+0x18]
        fld dword ptr [esp+0x24]
        fmul st(0), st(2)
        fxch st(1)
        fmul st(0), st(2)
        fxch st(1)
        fstp dword ptr [esp+0x24]
        fstp dword ptr [esp+0x18]
        fstp st(0)
L0041a9ef:
        fld dword ptr [esp+0x3c]
L0041a9f3:
        fld dword ptr [esp+0x38]
        fld dword ptr [esp+0x18]
        fadd dword ptr [esp+0x24]
        fxch st(1)
        fabs
        fst dword ptr [esp+0x90]
        fxch st(1)
        fstp dword ptr [esp+0x20]
        fcomp dword ptr [esp+0x20]
        fnstsw ax
        test ah, 0x41
        jne L0041abb9
        fld dword ptr [esp+0x20]
        fcomp qword ptr [gDouble_00589618]
        fnstsw ax
        test ah, 0x41
        jne L0041abb9
        fstp st(0)
        fld dword ptr [esp+0x20]
        fdiv dword ptr [esp+0x90]
        fmul dword ptr [esp+0x1f8]
        fld dword ptr [esp+0x38]
        fld dword ptr [esi+0x1244]
        fsub dword ptr [esi+0x60]
        fxch st(1)
        fmul st(0), st(2)
        fld dword ptr [esp+0x44]
        fmul st(0), st(2)
        fxch st(1)
        fst dword ptr [esp+0x38]
        fdiv dword ptr [ecx+0x4]
        fld dword ptr [esp+0x48]
        fld dword ptr [esp+0x44]
        fmul dword ptr [esp+0x44]
        fld dword ptr [esp+0x98]
        fld dword ptr [esp+0x3c]
        fmul st(0), st(7)
        fxch st(5)
        fstp dword ptr [esp+0x90]
        fxch st(4)
        fmul dword ptr [esi+0x12a0]
        fstp dword ptr [esp+0x3c]
        fxch st(1)
        fmul dword ptr [esp+0x48]
        fld dword ptr [esp+0x9c]
        fxch st(4)
        fmul dword ptr [esp+0x50]
        fxch st(1)
        faddp st(2), st(0)
        fld dword ptr [ecx+0x4]
        fxch st(4)
        fmul dword ptr [esp+0x54]
        fxch st(4)
        fdivp st(2), st(0)
        fld dword ptr [esp+0x90]
        fmul dword ptr [esp+0x90]
        fdiv dword ptr [esp+0x40]
        faddp st(2), st(0)
        fxch st(3)
        faddp st(3), st(0)
        fld dword ptr [esp+0xa0]
        fmul dword ptr [esp+0x58]
        fxch st(1)
        fchs
        fxch st(1)
        faddp st(3), st(0)
        fstp dword ptr [esp+0x10]
        fadd dword ptr [esp+0xbc]
        fxch st(1)
        fmul dword ptr [esp+0x48]
        fxch st(1)
        fmul dword ptr [esp+0x44]
        fld dword ptr [esi+0x1348]
        fxch st(1)
        faddp st(2), st(0)
        fxch st(1)
        fstp dword ptr [esp+0x4c]
        fld dword ptr [ecx+0x74]
        fld dword ptr [ecx+0x78]
        fld dword ptr [ecx+0x7c]
        fxch st(3)
        fmulp st(2), st(0)
        fmul dword ptr [esi+0x134c]
        faddp st(1), st(0)
        fxch st(1)
        fmul dword ptr [esi+0x1350]
        faddp st(1), st(0)
        fmul st(0), st(1)
        fmul dword ptr [esp+0x44]
        fadd dword ptr [esp+0x4c]
        fstp dword ptr [esp+0x4c]
        fld dword ptr [esp+0x5c]
        fmul st(0), st(1)
        fld dword ptr [esp+0x10]
        fabs
        fxch st(1)
        fmul dword ptr [esp+0x38]
        fxch st(1)
        fstp st(2)
        fdiv dword ptr [esp+0x40]
        fxch st(1)
        fcomp qword ptr [gDouble_00589618]
        fmul dword ptr [esp+0x44]
        fnstsw ax
        fadd dword ptr [esp+0x4c]
        test ah, 0x41
        fstp dword ptr [esp+0x4c]
        jne L0041ab9d
        fld dword ptr [esp+0x10]
        fmul dword ptr [esp+0x1f8]
        fld dword ptr [esp+0x44]
        fld dword ptr [esp+0x48]
        fxch st(2)
        fdivr dword ptr [esp+0x4c]
        fxch st(1)
        fmul st(0), st(1)
        fxch st(2)
        fmul st(0), st(1)
        fxch st(2)
        fstp dword ptr [esp+0x44]
        fxch st(1)
        fstp dword ptr [esp+0x48]
        fstp st(0)
L0041ab9d:
        fld st(0)
        fmul dword ptr [esi+0x12a0]
        fld dword ptr [esp+0x38]
        fdiv st(0), st(2)
        fxch st(1)
        fdivr dword ptr [esp+0x3c]
        fxch st(1)
        fstp dword ptr [esp+0x38]
        fstp st(1)
L0041abb9:
        fld dword ptr [esi+0x122c]
        fsub dword ptr [esi+0x1244]
        fmul dword ptr [esi+0x1254]
        fld dword ptr [esp+0x28]
        fcomp dword ptr [gFloat_005896ac]
        fld dword ptr [esp+0x48]
        fxch st(1)
        fmul dword ptr [esp+0x14]
        fxch st(1)
        fsub dword ptr [esp+0x14]
        fxch st(1)
        fadd dword ptr [esp+0x44]
        fxch st(1)
        fstp dword ptr [esp+0x48]
        fnstsw ax
        fstp dword ptr [esp+0x44]
        test ah, 0x41
        jne L0041ac14
        fld dword ptr [esp+0x28]
        fadd st(0), st(0)
        fld dword ptr [esp+0x38]
        fdiv st(0), st(1)
        fxch st(2)
        fdiv st(0), st(1)
        fxch st(2)
        fstp dword ptr [esp+0x38]
        fstp st(0)
L0041ac14:
        fld dword ptr [esp+0x28]
        fcomp dword ptr [esp+0x24]
        fld dword ptr [esi+0x12a0]
        fld dword ptr [esp+0x28]
        fld dword ptr [esp+0x28]
        fxch st(2)
        fmul st(0), st(3)
        fnstsw ax
        fstp dword ptr [esp+0x3c]
        test ah, 0x41
        fstp dword ptr [esp+0x80]
        mov dword ptr [esi+0x11f8], ebp
        fstp dword ptr [esp+0x84]
        fstp st(0)
        jne L0041ac58
        mov edi, 0x1
        mov ecx, edi
        jmp L0041ac5f
L0041ac58:
        xor ecx, ecx
        mov edi, 0x1
L0041ac5f:
        fld dword ptr [esp+0x28]
        fcomp dword ptr [esp+0x18]
        fnstsw ax
        test ah, 0x41
        jne L0041ac72
        mov eax, edi
        jmp L0041ac74
L0041ac72:
        xor eax, eax
L0041ac74:
        lea eax, dword ptr [ecx+eax*2]
        cmp eax, 0x3
        ja L0041af3a
        jmp dword ptr [eax*4+gCalcForce_jump_table]
L0041ac87:
        fld dword ptr [esp+0x28]
        fadd st(0), st(0)
        fld dword ptr [esi+0x12b4]
        fxch st(1)
        fsub dword ptr [esp+0x24]
        fld dword ptr [esi+0x12b4]
        fxch st(1)
        fsub dword ptr [esp+0x18]
        fxch st(2)
        fmul dword ptr [esp+0x24]
        fxch st(2)
        fdiv dword ptr [esp+0x20]
        fxch st(1)
        cmp esi, offset gProgram_state+0xac
        mov dword ptr [esi+0x11f8], 0x2
        fmul dword ptr [esp+0x18]
        fxch st(2)
        fstp dword ptr [esp+0x80]
        fxch st(1)
        fstp dword ptr [esp+0x84]
        fst dword ptr [esp+0x10]
        jne L0041ace7
        fld dword ptr [gFloat_005897e4]
        jmp L0041aced
L0041ace7:
        fld dword ptr [gFloat_005897e8]
L0041aced:
        fxch st(1)
        fcomp st(1)
        fnstsw ax
        test ah, 0x1
        fstp st(0)
        jne L0041ad3a
        fld dword ptr [esp+0x24]
        fcomp qword ptr [gDouble_00589618]
        fnstsw ax
        test ah, 0x41
        jne L0041ad1a
        push ebp
        lea edx, dword ptr [esp+0xf4]
        mov ecx, esi
        call ConditionallyNoteSkid
L0041ad1a:
        fld dword ptr [esp+0x18]
        fcomp qword ptr [gDouble_00589618]
        fnstsw ax
        test ah, 0x41
        jne L0041ad3a
        push edi
        lea edx, dword ptr [esp+0xf4]
        mov ecx, esi
        call ConditionallyNoteSkid
L0041ad3a:
        mov edx, edi
        xor ecx, ecx
        call IRandomBetween
        test eax, eax
        je L0041ad76
        fld dword ptr [esp+0x24]
        fcomp qword ptr [gDouble_00589618]
        fnstsw ax
        test ah, 0x41
        jne L0041af3a
        mov eax, dword ptr [esi+0x1274]
        mov ecx, dword ptr [esp+0x10]
        push eax
        push ecx
        xor edx, edx
        mov ecx, esi
        call SkidNoise
        jmp L0041af3a
L0041ad76:
        fld dword ptr [esp+0x18]
        fcomp qword ptr [gDouble_00589618]
        fnstsw ax
        test ah, 0x41
        jne L0041af3a
        mov edx, dword ptr [esi+0x1278]
        mov eax, dword ptr [esp+0x10]
        push edx
        push eax
        mov edx, edi
        mov ecx, esi
        call SkidNoise
        jmp L0041af3a
L0041ada5:
        fld dword ptr [esi+0x12b4]
        fmul dword ptr [esp+0x24]
        fld dword ptr [esp+0x28]
        fxch st(1)
        fstp dword ptr [esp+0x80]
        fsub dword ptr [esp+0x80]
        fadd dword ptr [esp+0x28]
        fst dword ptr [esp+0x84]
        fcomp dword ptr [esp+0x18]
        fnstsw ax
        test ah, 0x41
        jne L0041af30
        fld dword ptr [esp+0x18]
        fcomp qword ptr [gDouble_00589618]
        fnstsw ax
        test ah, 0x41
        jne L0041ae48
        fld dword ptr [esp+0x84]
        fsub dword ptr [esp+0x18]
        cmp esi, offset gProgram_state+0xac
        fdiv dword ptr [esp+0x18]
        fst dword ptr [esp+0x10]
        jne L0041ae11
        fld dword ptr [gFloat_005897e4]
        jmp L0041ae17
L0041ae11:
        fld dword ptr [gFloat_005897e8]
L0041ae17:
        fxch st(1)
        fcomp st(1)
        fnstsw ax
        test ah, 0x1
        fstp st(0)
        jne L0041ae33
        push edi
        lea edx, dword ptr [esp+0xf4]
        mov ecx, esi
        call ConditionallyNoteSkid
L0041ae33:
        mov ecx, dword ptr [esi+0x1278]
        mov edx, dword ptr [esp+0x10]
        push ecx
        push edx
        mov edx, edi
        mov ecx, esi
        call SkidNoise
L0041ae48:
        fld dword ptr [esi+0x12b4]
        mov eax, dword ptr [esi+0x11f8]
        fmul dword ptr [esp+0x18]
        or al, 0x2
        mov dword ptr [esi+0x11f8], eax
        fstp dword ptr [esp+0x84]
        jmp L0041af3a
L0041ae6c:
        fld dword ptr [esi+0x12b4]
        fmul dword ptr [esp+0x18]
        fld dword ptr [esp+0x28]
        fxch st(1)
        fstp dword ptr [esp+0x84]
        fsub dword ptr [esp+0x84]
        fadd dword ptr [esp+0x28]
        fst dword ptr [esp+0x80]
        fcomp dword ptr [esp+0x24]
        fnstsw ax
        test ah, 0x41
        jne L0041af30
        fld dword ptr [esp+0x24]
        fcomp qword ptr [gDouble_00589618]
        fnstsw ax
        test ah, 0x41
        jne L0041af0f
        fld dword ptr [esp+0x80]
        fsub dword ptr [esp+0x24]
        cmp esi, offset gProgram_state+0xac
        fdiv dword ptr [esp+0x24]
        fst dword ptr [esp+0x10]
        jne L0041aed8
        fld dword ptr [gFloat_005897e4]
        jmp L0041aede
L0041aed8:
        fld dword ptr [gFloat_005897e8]
L0041aede:
        fxch st(1)
        fcomp st(1)
        fnstsw ax
        test ah, 0x1
        fstp st(0)
        jne L0041aefa
        push ebp
        lea edx, dword ptr [esp+0xf4]
        mov ecx, esi
        call ConditionallyNoteSkid
L0041aefa:
        mov eax, dword ptr [esi+0x1274]
        mov ecx, dword ptr [esp+0x10]
        push eax
        push ecx
        xor edx, edx
        mov ecx, esi
        call SkidNoise
L0041af0f:
        fld dword ptr [esi+0x12b4]
        mov eax, dword ptr [esi+0x11f8]
        fmul dword ptr [esp+0x24]
        or al, 0x2
        mov dword ptr [esi+0x11f8], eax
        fstp dword ptr [esp+0x80]
        jmp L0041af3a
L0041af30:
        mov dword ptr [gSlide_dist], 0x0
L0041af3a:
        cmp dword ptr [esi+0x11f8], ebp
        je L0041af97
        fld dword ptr [esi+0x125c]
        fmul dword ptr [esi+0x1254]
        fcomp dword ptr [gFlyCarZero]
        fnstsw ax
        test ah, 0x41
        jne L0041af97
        fld dword ptr [esp+0x38]
        fabs
        fcomp dword ptr [gFloat_005897ec]
        fnstsw ax
        test ah, 0x41
        jne L0041af97
        fld dword ptr [esi+0x1254]
        fmul dword ptr [esp+0x38]
        fcomp dword ptr [gFlyCarZero]
        fnstsw ax
        test ah, 0x1
        je L0041af97
        test dword ptr [esi+0x12d0], 0x4100000
        jne L0041af97
        mov dword ptr [esi+0x125c], ebp
L0041af97:
        fld dword ptr [esp+0x48]
        fld dword ptr [esp+0x44]
        fmul dword ptr [esp+0x44]
        fxch st(1)
        fmul dword ptr [esp+0x48]
        faddp st(1), st(0)
        fsqrt
        fmul dword ptr [gFloat_00589650]
        fst dword ptr [esp+0x28]
        fcomp dword ptr [gFloat_005896ac]
        fnstsw ax
        test ah, 0x41
        jne L0041afe4
        fld dword ptr [esp+0x28]
        fadd st(0), st(0)
        fld dword ptr [esp+0x48]
        fld dword ptr [esp+0x44]
        fdiv st(0), st(2)
        fxch st(1)
        fdiv st(0), st(2)
        fxch st(1)
        fstp dword ptr [esp+0x44]
        fstp dword ptr [esp+0x48]
        fstp st(0)
L0041afe4:
        fld dword ptr [esp+0x8c]
        fld dword ptr [esp+0x88]
        fsqrt
        mov eax, dword ptr [esi+0x127c]
        mov ecx, dword ptr [esi+0x1280]
        lea edx, dword ptr [eax+eax*4]
        lea eax, dword ptr [ecx+ecx*4]
        cmp esi, ebp
        fxch st(1)
        fsqrt
        fld dword ptr [esi+0x1298]
        fld dword ptr [esi+0x1298]
        fxch st(2)
        fst dword ptr [esp+0x5c]
        fld dword ptr [esp+0x144]
        fld dword ptr [esp+0x148]
        fxch st(3)
        fmulp st(5), st(0)
        fmul dword ptr [esp+0x1c]
        fld dword ptr [edx*8+gCurrent_race+0xf0c]
        fxch st(1)
        fmulp st(5), st(0)
        fmulp st(4), st(0)
        fxch st(2)
        fmulp st(2), st(0)
        fxch st(2)
        fstp dword ptr [esp+0x24]
        fxch st(1)
        fmul dword ptr [esp+0x1c]
        fmulp st(1), st(0)
        fmul dword ptr [eax*8+gCurrent_race+0xf0c]
        fstp dword ptr [esp+0x18]
        je L0041b0ad
        cmp dword ptr [esi+0xc], 0x8
        jne L0041b0ad
        fld dword ptr [esp+0x24]
        fld dword ptr [esp+0x18]
        fmul dword ptr [esp+0x8c]
        fld dword ptr [esi+0x7c]
        fxch st(2)
        fmul dword ptr [esp+0x88]
        fxch st(2)
        fmul dword ptr [gFloat_005897f4]
        fxch st(2)
        faddp st(1), st(0)
        fxch st(1)
        fsubr dword ptr [gOne]
        fxch st(1)
        fmul dword ptr [gFloat_005897f0]
        fxch st(1)
        fdivp st(1), st(0)
        call _ftol
        mov ecx, eax
        call SetJoystickFFBForce
L0041b0ad:
        fld dword ptr [esp+0x28]
        fld dword ptr [esp+0x18]
        fadd dword ptr [esp+0x24]
        fxch st(1)
        fcomp dword ptr [esp+0x24]
        mov ecx, dword ptr [esp+0x28]
        mov edx, ecx
        mov dword ptr [esp+0x88], ecx
        mov dword ptr [esp+0x8c], edx
        fst dword ptr [esp+0x20]
        fstp dword ptr [esi+0x1354]
        fnstsw ax
        test ah, 0x41
        jne L0041b0e8
        mov ecx, edi
        jmp L0041b0ea
L0041b0e8:
        xor ecx, ecx
L0041b0ea:
        fld dword ptr [esp+0x28]
        fcomp dword ptr [esp+0x18]
        fnstsw ax
        test ah, 0x41
        jne L0041b0fd
        mov eax, edi
        jmp L0041b0ff
L0041b0fd:
        xor eax, eax
L0041b0ff:
        lea eax, dword ptr [ecx+eax*2]
        dec eax
        je L0041b30c
        dec eax
        je L0041b241
        dec eax
        jne L0041b3d2
        fld dword ptr [esp+0x28]
        fadd st(0), st(0)
        fld dword ptr [esi+0x12b4]
        fxch st(1)
        fsub dword ptr [esp+0x24]
        fld dword ptr [esi+0x12b4]
        fxch st(1)
        fsub dword ptr [esp+0x18]
        fxch st(2)
        fmul dword ptr [esp+0x24]
        fxch st(2)
        fdiv dword ptr [esp+0x20]
        fxch st(1)
        mov ecx, dword ptr [esi+0x11f8]
        or ecx, edi
        cmp esi, offset gProgram_state+0xac
        mov dword ptr [esi+0x11f8], ecx
        fmul dword ptr [esp+0x18]
        fxch st(2)
        fstp dword ptr [esp+0x88]
        fxch st(1)
        fstp dword ptr [esp+0x8c]
        fst dword ptr [esp+0x10]
        jne L0041b17b
        fld dword ptr [gFloat_005897e4]
        jmp L0041b181
L0041b17b:
        fld dword ptr [gFloat_005897e8]
L0041b181:
        fxch st(1)
        fcomp st(1)
        fnstsw ax
        test ah, 0x1
        fstp st(0)
        jne L0041b1d0
        fld dword ptr [esp+0x24]
        fcomp qword ptr [gDouble_00589618]
        fnstsw ax
        test ah, 0x41
        jne L0041b1af
        push 0x2
        lea edx, dword ptr [esp+0xf4]
        mov ecx, esi
        call ConditionallyNoteSkid
L0041b1af:
        fld dword ptr [esp+0x18]
        fcomp qword ptr [gDouble_00589618]
        fnstsw ax
        test ah, 0x41
        jne L0041b1d0
        push 0x3
        lea edx, dword ptr [esp+0xf4]
        mov ecx, esi
        call ConditionallyNoteSkid
L0041b1d0:
        mov edx, edi
        xor ecx, ecx
        call IRandomBetween
        test eax, eax
        je L0041b20f
        fld dword ptr [esp+0x24]
        fcomp qword ptr [gDouble_00589618]
        fnstsw ax
        test ah, 0x41
        jne L0041b3d2
        mov eax, dword ptr [esi+0x127c]
        mov ecx, dword ptr [esp+0x10]
        push eax
        push ecx
        mov edx, 0x2
        mov ecx, esi
        call SkidNoise
        jmp L0041b3d2
L0041b20f:
        fld dword ptr [esp+0x18]
        fcomp qword ptr [gDouble_00589618]
        fnstsw ax
        test ah, 0x41
        jne L0041b3d2
        mov edx, dword ptr [esi+0x1280]
        mov eax, dword ptr [esp+0x10]
        push edx
        push eax
        mov edx, 0x3
        mov ecx, esi
        call SkidNoise
        jmp L0041b3d2
L0041b241:
        fld dword ptr [esi+0x12b4]
        fmul dword ptr [esp+0x18]
        fld dword ptr [esp+0x28]
        fxch st(1)
        fstp dword ptr [esp+0x8c]
        fsub dword ptr [esp+0x8c]
        fadd dword ptr [esp+0x28]
        fst dword ptr [esp+0x88]
        fcomp dword ptr [esp+0x24]
        fnstsw ax
        test ah, 0x41
        jne L0041b3d2
        fld dword ptr [esp+0x24]
        fcomp qword ptr [gDouble_00589618]
        fnstsw ax
        test ah, 0x41
        jne L0041b2e8
        fld dword ptr [esp+0x88]
        fsub dword ptr [esp+0x24]
        cmp esi, offset gProgram_state+0xac
        fdiv dword ptr [esp+0x24]
        fst dword ptr [esp+0x10]
        jne L0041b2ad
        fld dword ptr [gFloat_005897e4]
        jmp L0041b2b3
L0041b2ad:
        fld dword ptr [gFloat_005897e8]
L0041b2b3:
        fxch st(1)
        fcomp st(1)
        fnstsw ax
        test ah, 0x1
        fstp st(0)
        jne L0041b2d0
        push 0x2
        lea edx, dword ptr [esp+0xf4]
        mov ecx, esi
        call ConditionallyNoteSkid
L0041b2d0:
        mov ecx, dword ptr [esi+0x127c]
        mov edx, dword ptr [esp+0x10]
        push ecx
        push edx
        mov edx, 0x2
        mov ecx, esi
        call SkidNoise
L0041b2e8:
        fld dword ptr [esi+0x12b4]
        mov eax, dword ptr [esi+0x11f8]
        fmul dword ptr [esp+0x24]
        or eax, edi
        mov dword ptr [esi+0x11f8], eax
        fstp dword ptr [esp+0x88]
        jmp L0041b3d2
L0041b30c:
        fld dword ptr [esi+0x12b4]
        fmul dword ptr [esp+0x24]
        fld dword ptr [esp+0x28]
        fxch st(1)
        fstp dword ptr [esp+0x88]
        fsub dword ptr [esp+0x88]
        fadd dword ptr [esp+0x28]
        fst dword ptr [esp+0x8c]
        fcomp dword ptr [esp+0x18]
        fnstsw ax
        test ah, 0x41
        jne L0041b3d2
        fld dword ptr [esp+0x18]
        fcomp qword ptr [gDouble_00589618]
        fnstsw ax
        test ah, 0x41
        jne L0041b3b3
        fld dword ptr [esp+0x8c]
        fsub dword ptr [esp+0x18]
        cmp esi, offset gProgram_state+0xac
        fdiv dword ptr [esp+0x18]
        fst dword ptr [esp+0x10]
        jne L0041b378
        fld dword ptr [gFloat_005897e4]
        jmp L0041b37e
L0041b378:
        fld dword ptr [gFloat_005897e8]
L0041b37e:
        fxch st(1)
        fcomp st(1)
        fnstsw ax
        test ah, 0x1
        fstp st(0)
        jne L0041b39b
        push 0x3
        lea edx, dword ptr [esp+0xf4]
        mov ecx, esi
        call ConditionallyNoteSkid
L0041b39b:
        mov eax, dword ptr [esi+0x1280]
        mov ecx, dword ptr [esp+0x10]
        push eax
        push ecx
        mov edx, 0x3
        mov ecx, esi
        call SkidNoise
L0041b3b3:
        fld dword ptr [esi+0x12b4]
        mov eax, dword ptr [esi+0x11f8]
        fmul dword ptr [esp+0x18]
        or eax, edi
        mov dword ptr [esi+0x11f8], eax
        fstp dword ptr [esp+0x8c]
L0041b3d2:
        fld dword ptr [esp+0x38]
        fld dword ptr [esp+0x3c]
        fld dword ptr [esp+0x38]
        fld dword ptr [esp+0x3c]
        fxch st(3)
        fmul dword ptr [esp+0xc0]
        fld dword ptr [esp+0x38]
        fxch st(3)
        fmul dword ptr [esp+0x50]
        fld dword ptr [esp+0x3c]
        fxch st(1)
        faddp st(2), st(0)
        fxch st(2)
        fmul dword ptr [esp+0xc4]
        fld dword ptr [esp+0x44]
        fxch st(2)
        fst dword ptr [esp+0xb0]
        fxch st(5)
        fmul dword ptr [esp+0x54]
        faddp st(1), st(0)
        fxch st(3)
        fmul dword ptr [esp+0xc8]
        fld dword ptr [esp+0x48]
        fxch st(4)
        fst dword ptr [esp+0xb4]
        fxch st(3)
        fmul dword ptr [esp+0x58]
        faddp st(1), st(0)
        fxch st(1)
        fmul dword ptr [esp+0xc0]
        fld dword ptr [esp+0x44]
        fxch st(2)
        fst dword ptr [esp+0xb8]
        fxch st(4)
        fmul dword ptr [esp+0x50]
        faddp st(1), st(0)
        fxch st(1)
        fmul dword ptr [esp+0xc4]
        fld dword ptr [esp+0x48]
        fxch st(2)
        fstp dword ptr [esp+0x98]
        fld dword ptr [esi+0x1228]
        fxch st(2)
        fmul dword ptr [esp+0x54]
        faddp st(1), st(0)
        fld dword ptr [esp+0x44]
        fxch st(1)
        fstp dword ptr [esp+0x9c]
        fld dword ptr [esp+0x48]
        fxch st(1)
        fmul dword ptr [esp+0xc8]
        fxch st(1)
        fmul dword ptr [esp+0x58]
        faddp st(1), st(0)
        fxch st(1)
        fsub dword ptr [esi+0x1264]
        fxch st(1)
        fstp dword ptr [esp+0xa0]
        fld dword ptr [esi+0x1224]
        fsub dword ptr [esi+0x58]
        fxch st(1)
        fsub dword ptr [esi+0x5c]
        fxch st(1)
        fstp dword ptr [esp+0x50]
        fld dword ptr [esi+0x122c]
        fsub dword ptr [esi+0x60]
        fxch st(1)
        fstp dword ptr [esp+0x54]
        fxch st(3)
        fmul dword ptr [esp+0x80]
        fld dword ptr [esp+0x74]
        fxch st(4)
        fstp dword ptr [esp+0x58]
        fstp dword ptr [esp+0x2c]
        fxch st(2)
        fadd dword ptr [esp+0x2c]
        fxch st(2)
        fmul dword ptr [esp+0x80]
        fld dword ptr [esp+0x78]
        fxch st(2)
        fmul dword ptr [esp+0x80]
        fxch st(1)
        fstp dword ptr [esp+0x30]
        fxch st(1)
        fadd dword ptr [esp+0x30]
        fxch st(1)
        fstp dword ptr [esp+0x34]
        fxch st(1)
        fstp dword ptr [esp+0x74]
        fstp dword ptr [esp+0x78]
        fld dword ptr [esi+0x1234]
        fld dword ptr [esp+0x34]
        fld dword ptr [esp+0x2c]
        fxch st(2)
        fsub dword ptr [esi+0x1268]
        fxch st(1)
        fmul dword ptr [esp+0x54]
        fld dword ptr [esp+0xb0]
        fxch st(3)
        fmul dword ptr [esp+0x54]
        fld dword ptr [esp+0xb4]
        fld dword ptr [esp+0xb8]
        fld dword ptr [esp+0x7c]
        fadd dword ptr [esp+0x34]
        fstp dword ptr [esp+0x7c]
        fld dword ptr [esp+0x30]
        fmul dword ptr [esp+0x58]
        fsubp st(4), st(0)
        fxch st(3)
        fadd dword ptr [esp+0xa4]
        fstp dword ptr [esp+0xa4]
        fld dword ptr [esi+0x1230]
        fld dword ptr [esp+0x2c]
        fmul dword ptr [esp+0x58]
        fld dword ptr [esp+0x34]
        fmul dword ptr [esp+0x50]
        fsubp st(1), st(0)
        fstp dword ptr [esp+0xa8]
        fld dword ptr [esp+0x30]
        fmul dword ptr [esp+0x50]
        fxch st(3)
        fsubp st(3), st(0)
        fxch st(2)
        fadd dword ptr [esp+0xac]
        fstp dword ptr [esp+0xac]
        fld dword ptr [esi+0x1238]
        fxch st(4)
        fst dword ptr [esp+0x54]
        fxch st(2)
        fsub dword ptr [esi+0x58]
        fstp dword ptr [esp+0x50]
        fxch st(4)
        fmul dword ptr [esp+0x84]
        fxch st(1)
        fsub dword ptr [esi+0x5c]
        fxch st(4)
        fmul dword ptr [esp+0x84]
        fxch st(2)
        fmul dword ptr [esp+0x84]
        fxch st(3)
        fsub dword ptr [esi+0x60]
        fxch st(1)
        fst dword ptr [esp+0x2c]
        fxch st(2)
        fst dword ptr [esp+0x30]
        fxch st(3)
        fst dword ptr [esp+0x34]
        fld dword ptr [esp+0x34]
        fxch st(5)
        fstp dword ptr [esp+0x54]
        fmul dword ptr [esp+0x54]
        fxch st(1)
        fstp dword ptr [esp+0x58]
        fxch st(2)
        fmul dword ptr [esp+0x58]
        fxch st(1)
        fmul dword ptr [esp+0x58]
        fxch st(1)
        fsubp st(2), st(0)
        fld dword ptr [esp+0x74]
        fadd dword ptr [esp+0x2c]
        fxch st(2)
        fadd dword ptr [esp+0xa4]
        fld dword ptr [esp+0x78]
        fadd dword ptr [esp+0x30]
        fxch st(3)
        fstp dword ptr [esp+0x74]
        fstp dword ptr [esp+0xa4]
        fld dword ptr [esp+0x7c]
        fadd dword ptr [esp+0x34]
        fxch st(2)
        fstp dword ptr [esp+0x78]
        fxch st(2)
        fmul dword ptr [esp+0x50]
        fxch st(1)
        fstp dword ptr [esp+0x7c]
        fsubp st(1), st(0)
        fadd dword ptr [esp+0xa8]
        fstp dword ptr [esp+0xa8]
        fld dword ptr [esp+0x2c]
        fld dword ptr [esi+0x1240]
        fsub dword ptr [esi+0x126c]
        fxch st(1)
        fmul dword ptr [esp+0x54]
        fld dword ptr [esp+0x98]
        fld dword ptr [esp+0x9c]
        fld dword ptr [esp+0xa0]
        fld dword ptr [esp+0x30]
        fmul dword ptr [esp+0x50]
        fxch st(4)
        fsubp st(4), st(0)
        fxch st(4)
        fsub dword ptr [esi+0x5c]
        fxch st(3)
        fadd dword ptr [esp+0xac]
        fld dword ptr [esi+0x123c]
        fxch st(1)
        fstp dword ptr [esp+0xac]
        fld dword ptr [esi+0x1244]
        fxch st(1)
        fsub dword ptr [esi+0x58]
        fstp dword ptr [esp+0x50]
        fxch st(2)
        fmul dword ptr [esp+0x88]
        fxch st(1)
        fmul dword ptr [esp+0x88]
        fxch st(2)
        fsub dword ptr [esi+0x60]
        fxch st(4)
        fmul dword ptr [esp+0x88]
        fxch st(1)
        fst dword ptr [esp+0x2c]
        fld dword ptr [esp+0x2c]
        fxch st(4)
        fstp dword ptr [esp+0x54]
        fxch st(3)
        fmul dword ptr [esp+0x54]
        fxch st(4)
        fstp dword ptr [esp+0x58]
        fxch st(2)
        fmul dword ptr [esp+0x58]
        fxch st(1)
        fst dword ptr [esp+0x30]
        fld dword ptr [esp+0x30]
        fxch st(1)
        fmul dword ptr [esp+0x58]
        fxch st(1)
        fmul dword ptr [esp+0x50]
        fxch st(3)
        fst dword ptr [esp+0x34]
        fld dword ptr [esp+0x34]
        fld dword ptr [esp+0x74]
        fadd dword ptr [esp+0x2c]
        fstp dword ptr [esp+0x74]
        fld dword ptr [esp+0x78]
        fadd dword ptr [esp+0x30]
        fstp dword ptr [esp+0x78]
        fld dword ptr [esp+0x7c]
        fadd dword ptr [esp+0x34]
        fstp dword ptr [esp+0x7c]
        fxch st(1)
        fmul dword ptr [esp+0x54]
        fxch st(2)
        fsubp st(2), st(0)
        fmul dword ptr [esp+0x50]
        fxch st(4)
        fsubp st(3), st(0)
        fxch st(3)
        fsubp st(1), st(0)
        fxch st(2)
        fadd dword ptr [esp+0xa4]
        fxch st(2)
        fadd dword ptr [esp+0xa8]
        fxch st(1)
        fadd dword ptr [esp+0xac]
        fxch st(2)
        fstp dword ptr [esp+0xa4]
        fstp dword ptr [esp+0xa8]
        fld dword ptr [esi+0x124c]
        fsub dword ptr [esi+0x1270]
        fxch st(1)
        fstp dword ptr [esp+0xac]
        fld dword ptr [esi+0x1248]
        fsub dword ptr [esi+0x58]
        fxch st(1)
        fstp dword ptr [esp+0x54]
        fstp dword ptr [esp+0x50]
        fld dword ptr [esp+0x98]
        fld dword ptr [esp+0x9c]
        fld dword ptr [esp+0xa0]
        fld dword ptr [esi+0x1250]
        fld dword ptr [esp+0x54]
        fxch st(4)
        fmul dword ptr [esp+0x8c]
        fxch st(4)
        fsub dword ptr [esi+0x5c]
        fxch st(3)
        fmul dword ptr [esp+0x8c]
        fxch st(2)
        fmul dword ptr [esp+0x8c]
        fxch st(1)
        fsub dword ptr [esi+0x60]
        fxch st(4)
        fst dword ptr [esp+0x2c]
        fld dword ptr [esp+0x2c]
        fxch st(4)
        fstp dword ptr [esp+0x54]
        fxch st(3)
        fmul dword ptr [esp+0x54]
        fxch st(4)
        fstp dword ptr [esp+0x58]
        fxch st(2)
        fmul dword ptr [esp+0x58]
        fxch st(1)
        fst dword ptr [esp+0x30]
        fld dword ptr [esp+0x30]
        fxch st(1)
        fmul dword ptr [esp+0x58]
        fxch st(1)
        fmul dword ptr [esp+0x50]
        fxch st(3)
        fst dword ptr [esp+0x34]
        fld dword ptr [esp+0x34]
        fld dword ptr [esp+0x74]
        fadd dword ptr [esp+0x2c]
        fstp dword ptr [esp+0x74]
        fld dword ptr [esp+0x78]
        fadd dword ptr [esp+0x30]
        fstp dword ptr [esp+0x78]
        fld dword ptr [esp+0x7c]
        fadd dword ptr [esp+0x34]
        fstp dword ptr [esp+0x7c]
        fxch st(1)
        fmul dword ptr [esp+0x54]
        fxch st(2)
        fsubp st(2), st(0)
        fmul dword ptr [esp+0x50]
        fxch st(4)
        fsubp st(3), st(0)
        fxch st(3)
        fsubp st(1), st(0)
        fxch st(2)
        fstp dword ptr [esp+0x64]
        fstp dword ptr [esp+0x6c]
        fstp dword ptr [esp+0x68]
        fld dword ptr [esp+0xa4]
        fld dword ptr [esp+0xa8]
        fld dword ptr [esp+0xac]
        fxch st(2)
        fadd dword ptr [esp+0x64]
        fxch st(1)
        fadd dword ptr [esp+0x68]
        fxch st(2)
        fadd dword ptr [esp+0x6c]
        fxch st(1)
        fstp dword ptr [esp+0xa4]
        mov ebp, dword ptr [esp+0xe8]
        mov ebx, dword ptr [esp+0xec]
        fxch st(1)
        fstp dword ptr [esp+0xa8]
        fstp dword ptr [esp+0xac]
        jmp L0041b91a
L0041b8e8:
        mov dword ptr [esi+0x1354], ecx
        mov dword ptr [esi+0x1358], ecx
        cmp dword ptr [gLast_car_to_skid], esi
        jne L0041b907
        mov ecx, dword ptr [gSkid_tag]
        call DRS3StopSound
L0041b907:
        cmp dword ptr [gLast_car_to_skid+4], esi
        jne L0041b91a
        mov ecx, dword ptr [gSkid_tag+4]
        call DRS3StopSound
L0041b91a:
        mov eax, dword ptr [esp+0xe4]
        lea edx, dword ptr [esp+0x74]
        push eax
        lea ecx, dword ptr [esp+0x30]
        push edx
        push ecx
        mov dword ptr [esi+0x12e8], ebp
        call BrMatrix34ApplyV
        fld dword ptr [esp+0xb0]
        fld dword ptr [esp+0xb4]
        fld dword ptr [esp+0xb8]
        fxch st(2)
        fmul dword ptr [esp+0x204]
        fxch st(1)
        fmul dword ptr [esp+0x204]
        fxch st(2)
        fmul dword ptr [esp+0x204]
        fxch st(1)
        fstp dword ptr [esp+0x5c]
        mov ecx, dword ptr [esi+0x8]
        add esp, 0xc
        fxch st(1)
        fstp dword ptr [esp+0x54]
        lea edx, dword ptr [esp+0x50]
        fstp dword ptr [esp+0x58]
        call PhysicsObjectApplyTorque
        mov eax, dword ptr [esi+0x8]
        fld dword ptr [eax+0x4]
        fmul qword ptr [gDouble_00589628]
        fld dword ptr [esp+0x1f8]
        fxch st(1)
        fdivp st(1), st(0)
        fmul dword ptr [esp+0x2c]
        fld dword ptr [esp+0x1f8]
        fld dword ptr [esp+0x30]
        fxch st(2)
        fstp dword ptr [esp+0x50]
        fld dword ptr [eax+0x4]
        fmul qword ptr [gDouble_00589628]
        fld dword ptr [esp+0x1f8]
        fld dword ptr [esp+0x34]
        fxch st(2)
        fdivp st(3), st(0)
        fxch st(3)
        fmulp st(2), st(0)
        fld dword ptr [esp+0x50]
        fxch st(2)
        fstp dword ptr [esp+0x54]
        fld dword ptr [eax+0x4]
        fmul qword ptr [gDouble_00589628]
        fdivp st(3), st(0)
        fmulp st(2), st(0)
        fxch st(1)
        fstp dword ptr [esp+0x58]
        fadd dword ptr [eax+0x68]
        fstp dword ptr [eax+0x68]
        mov eax, dword ptr [esi+0x8]
        fld dword ptr [esp+0x54]
        fadd dword ptr [eax+0x6c]
        fstp dword ptr [eax+0x6c]
        mov eax, dword ptr [esi+0x8]
        fld dword ptr [esp+0x58]
        fadd dword ptr [eax+0x70]
        fstp dword ptr [eax+0x70]
        mov ecx, dword ptr [esi+0x8]
        fld dword ptr [ecx+0x68]
        fld dword ptr [ecx+0x6c]
        fld dword ptr [ecx+0x70]
        fld st(2)
        fld st(2)
        fxch st(1)
        fmul st(0), st(4)
        fxch st(1)
        fmul st(0), st(3)
        fxch st(2)
        fstp st(4)
        fld st(3)
        fmul st(0), st(4)
        fxch st(2)
        faddp st(1), st(0)
        fxch st(1)
        faddp st(1), st(0)
        fcomp dword ptr [gFloat_00589788]
        fnstsw ax
        fstp st(0)
        test ah, 0x1
        fstp st(0)
        je L0041bbf2
        mov edx, dword ptr [esi+0x12d0]
        test edx, 0x40000
        jne L0041ba60
        mov eax, dword ptr [esi+0x12dc]
        test eax, eax
        jle L0041ba6e
L0041ba60:
        mov eax, dword ptr [esi+0x135c]
        test eax, eax
        jne L0041bbf2
L0041ba6e:
        test edx, 0x80000
        jne L0041bbf2
        mov eax, dword ptr [esi+0x12e0]
        test eax, eax
        jg L0041bbf2
        fld dword ptr [esi+0x4c0]
        fcomp dword ptr [gFlyCarZero]
        fnstsw ax
        test ah, 0x40
        je L0041bbf2
        fld dword ptr [ecx+0x74]
        fld dword ptr [ecx+0x78]
        fld dword ptr [ecx+0x7c]
        fxch st(2)
        fst dword ptr [esp+0x5c]
        fld st(1)
        fxch st(1)
        fmul dword ptr [esp+0x5c]
        fxch st(1)
        fmul st(0), st(2)
        fxch st(3)
        fst dword ptr [esp+0x5c]
        fmul dword ptr [esp+0x5c]
        fxch st(3)
        faddp st(1), st(0)
        fxch st(2)
        faddp st(2), st(0)
        fxch st(1)
        fsqrt
        fstp st(1)
        fcomp qword ptr [gDouble_00589738]
        fnstsw ax
        test ah, 0x1
        je L0041bbf2
        test ebx, ebx
        je L0041bb51
        test esi, esi
        je L0041bb15
        cmp dword ptr [esi+0xc], 0x5
        jle L0041bb15
        mov eax, dword ptr [esi+0x1b0]
        test eax, eax
        je L0041bb15
        fld dword ptr [gOne]
        fsub dword ptr [ebx+0x88]
        fmul qword ptr [gDouble_005896a0]
        fsubr qword ptr [gZero]
        jmp L0041bb1b
L0041bb15:
        fld dword ptr [ebx+0x88]
L0041bb1b:
        fstp qword ptr [esp+0x5c]
        fld dword ptr [esp+0x30]
        fld dword ptr [esp+0x2c]
        fmul dword ptr [esp+0x2c]
        fld dword ptr [esp+0x34]
        fxch st(2)
        fmul dword ptr [esp+0x30]
        fxch st(2)
        fmul dword ptr [esp+0x34]
        fxch st(2)
        faddp st(1), st(0)
        fxch st(1)
        faddp st(1), st(0)
        fsqrt
        fdiv qword ptr [esp+0x5c]
        fdiv dword ptr [gGravity_multiplier]
        jmp L0041bb77
L0041bb51:
        fld dword ptr [esp+0x30]
        fld dword ptr [esp+0x2c]
        fmul dword ptr [esp+0x2c]
        fld dword ptr [esp+0x34]
        fxch st(2)
        fmul dword ptr [esp+0x30]
        fxch st(2)
        fmul dword ptr [esp+0x34]
        fxch st(2)
        faddp st(1), st(0)
        fxch st(1)
        faddp st(1), st(0)
        fsqrt
L0041bb77:
        fcomp dword ptr [ecx+0x4]
        fnstsw ax
        test ah, 0x1
        jne L0041bb8e
        test edx, 0x100000
        je L0041bbf2
        cmp ebp, 0x3
        jl L0041bbf2
L0041bb8e:
        fld dword ptr [gStop_timer]
        fcomp dword ptr [gFloat_005897f8]
        fnstsw ax
        test ah, 0x40
        je L0041bbab
        mov dword ptr [gStop_timer], 0x0
L0041bbab:
        fld dword ptr [gStop_timer]
        fcomp dword ptr [gFloat_00589650]
        fnstsw ax
        test ah, 0x41
        jne L0041bbf2
        mov edx, dword ptr [esi+0x8]
        push 0x0
        push 0x0
        add edx, 0x68
        push 0x0
        push edx
        call BrVector3SetFloat
        mov eax, dword ptr [esi+0x8]
        add esp, 0x10
        add eax, 0x74
        push 0x0
        push 0x0
        push 0x0
        push eax
        call BrVector3SetFloat
        add esp, 0x10
        mov dword ptr [gStop_timer], 0x3f000000
L0041bbf2:
        fld dword ptr [gStop_timer]
        fadd dword ptr [esp+0x1f8]
        fst dword ptr [gStop_timer]
        fcomp dword ptr [gOne]
        fnstsw ax
        test ah, 0x41
        jne L0041bc1c
        mov dword ptr [gStop_timer], 0x42c80000
L0041bc1c:
        mov ecx, dword ptr [esp+0x1f8]
        mov edx, dword ptr [esi+0x8]
        push ecx
        mov ecx, esi
        call AddDrag
        test esi, esi
        je L0041bc62
        cmp dword ptr [esi+0xc], 0x7
        jl L0041bc62
        fld dword ptr [esp+0xb8]
        fmul dword ptr [esp+0x80]
        fld dword ptr [esp+0xb8]
        fmul dword ptr [esp+0x84]
        fxch st(1)
        fchs
        fxch st(1)
        fsubp st(1), st(0)
        fstp dword ptr [esi+0x12b8]
L0041bc62:
        fld dword ptr [esi+0x1254]
        fsub dword ptr [esi+0x1260]
        pop edi
        fstp dword ptr [esi+0x1254]
        pop esi
        pop ebp
        pop ebx
        add esp, 0x1e4
        ret 0x4
L0041bc81:
        mov ebx, dword ptr [esp+0xec]
        fld dword ptr [gOne]
        cmp ebx, edi
        je L0041bcb7
        fsub dword ptr [ebx+0x88]
        mov edx, dword ptr [esi+0x8]
        mov eax, dword ptr [esi+0x1b0]
        cmp eax, edi
        fmul dword ptr [edx+0x254]
        je L0041bcb1
        fmul qword ptr [gDouble_005896a0]
L0041bcb1:
        fsubr dword ptr [gOne]
L0041bcb7:
        fmul dword ptr [gGravity_multiplier]
        mov eax, dword ptr [esi+0x8]
        fmul dword ptr [gFlyCarAccelerationRate2]
        mov dword ptr [eax+0x54], edi
        mov ecx, dword ptr [esi+0x8]
        mov eax, dword ptr [esp+0xe4]
        fld st(0)
        fmul dword ptr [esp+0x1f8]
        fchs
        fmul qword ptr [gDouble_00589688]
        fstp dword ptr [ecx+0x58]
        mov edx, dword ptr [esi+0x8]
        mov dword ptr [edx+0x5c], edi
        mov ecx, dword ptr [esi+0x8]
        fld dword ptr [eax+0x4]
        fld dword ptr [ecx+0x4]
        fmulp st(2), st(0)
        fmul st(0), st(1)
        fsubr dword ptr [esp+0x74]
        fstp dword ptr [esp+0x74]
        fld dword ptr [eax+0x10]
        fmul st(0), st(1)
        fsubr dword ptr [esp+0x78]
        fstp dword ptr [esp+0x78]
        fld dword ptr [eax+0x1c]
        fmul st(0), st(1)
        fsubr dword ptr [esp+0x7c]
        fstp dword ptr [esp+0x7c]
        fstp st(0)
        jmp L004196ab
    }
#endif
}

#pragma inline_depth(1)

// DoRevs

// ScrapeNoise

// SkidNoise

// FUNCTION: CARMA2_HW 0x0041bed0
void C2_NAKED C2_HOOK_FASTCALL SkidNoise(tCar_spec* pCar, int pSide, br_scalar pV, int pMaterial_index) {
#ifndef CARPOCALYPSE2_MATCHING
    br_vector3 pos;
    br_vector3 wv;
    br_vector3 world_pos;
    br_vector3 wvw;
    br_vector3 tv;
    br_scalar ts;
    static tS3_volume last_skid_vol[2];
    int i;

    i = IRandomBetween(0, 1);
    if (pV < 5.0f) {
        return;
    }
    if (gCurrent_race.material_modifiers[pMaterial_index].tyre_noise_index == -1) {
        return;
    }
    if (IRandomBetween(0, 4) != 0) {
        return;
    }

    last_skid_vol[i] = pV * 10.0f;
    pos.v[0] = pCar->wpos[pSide].v[0];
    pos.v[1] = pCar->wpos[pSide].v[1] - pCar->oldd[pSide];
    pos.v[2] = pCar->wpos[pSide].v[2];
    BrMatrix34ApplyP(&world_pos, &pos, &pCar->car_master_actor->t.t.mat);
    BrVector3InvScale(&world_pos, &world_pos, WORLD_SCALE);
    if (!DRS3SoundStillPlaying(gSkid_tag[i])
            || (pCar != NULL && pCar->driver == eDriver_local_human && gLast_car_to_skid[i] != pCar)) {
        gSkid_tag[i] = DRS3StartSound3D(gXXX_outlet,
            IRandomBetween(0, 4) + 9000,
            &world_pos,
            &pCar->vel,
            1,
            last_skid_vol[i],
            IRandomBetween(49152, 81920),
            0x10000);
        gLast_car_to_skid[i] = pCar;
    }
    if (gCurrent_race.material_modifiers[pMaterial_index].smoke_type == 1) {
        BrVector3Cross(&wv, &pCar->collision_info->omega, &pos);
        BrVector3Scale(&tv, &pCar->collision_info->velocity_car_space, WORLD_SCALE);
        BrVector3Add(&wv, &wv, &tv);
        ts = -(BrVector3Dot(&wv, &pCar->road_normal));
        BrVector3Scale(&wvw, &pCar->road_normal, ts);
        BrVector3Accumulate(&wv, &wvw);
        BrMatrix34ApplyV(&wvw, &wv, &pCar->car_master_actor->t.t.mat);
        CreatePuffOfSmoke(&world_pos, &wvw, pV / 25.0f, 1.0f, 4);
    }
#else
    __asm {
            sub esp, 0x3c
            push ebx
            push ebp
            push esi
            mov ebx, edx
            mov esi, ecx
            push edi
            mov edx, 1
            xor ecx, ecx
            call IRandomBetween
            fld dword ptr [esp + 0x50]
            fcomp dword ptr [gFloat_005897c4]
            mov edi, eax
            fnstsw ax
            test ah, 1
            jne L0041c19a
            mov eax, dword ptr [esp + 0x54]
            lea ebp, [eax + eax*4]
            shl ebp, 3
            cmp dword ptr [ebp + gCurrent_race+0xf18], -1
            je L0041c19a
            mov edx, 4
            xor ecx, ecx
            call IRandomBetween
            test eax, eax
            jne L0041c19a
            fld dword ptr [esp + 0x50]
            fmul dword ptr [gFlyCarAccelerationRate2]
            call _ftol
            mov dword ptr [edi*4 + 0x679408], eax
            lea eax, [ebx + 0x183]
            lea ecx, [ebx + ebx*2]
            lea eax, [eax + eax*2]
            mov edx, dword ptr [esi + ecx*4 + 0x122c]
            fld dword ptr [esi + eax*4]
            lea eax, [esi + ecx*4]
            mov dword ptr [esp + 0x24], edx
            fstp dword ptr [esp + 0x1c]
            fld dword ptr [eax + 0x1228]
            mov eax, dword ptr [esi + 0x10]
            lea ecx, [esp + 0x1c]
            fsub dword ptr [esi + ebx*4 + 0x1264]
            add eax, 0x2c
            lea edx, [esp + 0x28]
            push eax
            push ecx
            push edx
            fstp dword ptr [esp + 0x2c]
            call BrMatrix34ApplyP
            fld dword ptr [esp + 0x34]
            fmul dword ptr [gFloat_005896d4]
            mov ecx, dword ptr [edi*4 + gSkid_tag]
            add esp, 0xc
            fstp dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x2c]
            fmul dword ptr [gFloat_005896d4]
            fstp dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x30]
            fmul dword ptr [gFloat_005896d4]
            fstp dword ptr [esp + 0x30]
            call DRS3SoundStillPlaying
            test eax, eax
            je L0041bfd7
            test esi, esi
            je L0041c02f
            cmp dword ptr [esi + 0xc], 8
            jne L0041c02f
            cmp dword ptr [edi*4 + gLast_car_to_skid], esi
            je L0041c02f
    L0041bfd7:
            push 0x10000
            mov edx, 0x14000
            mov ecx, 0xc000
            call IRandomBetween
            lea ecx, [esi + 0x13cc]
            lea edx, [esp + 0x2c]
            push eax
            mov eax, dword ptr [edi*4 + 0x679408]
            push eax
            push 1
            push ecx
            push edx
            mov edx, 4
            xor ecx, ecx
            call IRandomBetween
            mov ecx, dword ptr [gXXX_outlet]
            mov edx, eax
            add edx, 0x2328
            call DRS3StartSound3D
            mov dword ptr [edi*4 + gSkid_tag], eax
            mov dword ptr [edi*4 + gLast_car_to_skid], esi
    L0041c02f:
            cmp dword ptr [ebp + gCurrent_race+0xf28], 1
            jne L0041c19a
            mov eax, dword ptr [esi + 8]
            fld dword ptr [eax + 0x7c]
            fld dword ptr [eax + 0x78]
            fmul dword ptr [esp + 0x24]
            fxch st(1)
            fmul dword ptr [esp + 0x20]
            fsubp st(1), st(0)
            fld dword ptr [esi + 0x1350]
            fld dword ptr [esi + 0x134c]
            fxch st(2)
            fstp dword ptr [esp + 0x10]
            fld dword ptr [eax + 0x74]
            fld dword ptr [eax + 0x7c]
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            fsubp st(1), st(0)
            fld dword ptr [esi + 0x1348]
            fxch st(1)
            fstp dword ptr [esp + 0x14]
            fld dword ptr [eax + 0x78]
            fld dword ptr [eax + 0x74]
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            fmul dword ptr [esp + 0x1c]
            fsubp st(1), st(0)
            fld dword ptr [esi + 0x1348]
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            fld dword ptr [eax + 0x1b0]
            fld dword ptr [eax + 0x1ac]
            fmul dword ptr [gFloat_005896b4]
            fld st(0)
            fxch st(2)
            fmul dword ptr [gFloat_005896b4]
            fst dword ptr [esp + 0x48]
            fld dword ptr [eax + 0x1a8]
            fmul dword ptr [gFloat_005896b4]
            fadd dword ptr [esp + 0x10]
            fstp dword ptr [esp + 0x10]
            fxch st(2)
            fadd dword ptr [esp + 0x14]
            fstp dword ptr [esp + 0x14]
            fxch st(5)
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fadd dword ptr [esp + 0x18]
            fxch st(3)
            fmul dword ptr [esp + 0x10]
            fld dword ptr [esi + 0x134c]
            fxch st(4)
            fstp dword ptr [esp + 0x18]
            fxch st(4)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            faddp st(1), st(0)
            fxch st(3)
            faddp st(3), st(0)
            fxch st(2)
            fchs
            fstp dword ptr [esp + 0x54]
            fxch st(1)
            fmul dword ptr [esp + 0x54]
            fxch st(1)
            fmul dword ptr [esp + 0x54]
            fxch st(1)
            fstp dword ptr [esp + 0x34]
            mov eax, dword ptr [esi + 0x10]
            lea ecx, [esp + 0x10]
            fstp dword ptr [esp + 0x38]
            add eax, 0x2c
            lea edx, [esp + 0x34]
            fstp st(0)
            fld dword ptr [esi + 0x1350]
            fmul dword ptr [esp + 0x54]
            fld dword ptr [esp + 0x38]
            fld dword ptr [esp + 0x34]
            fadd dword ptr [esp + 0x10]
            fxch st(1)
            fadd dword ptr [esp + 0x14]
            fxch st(2)
            fst dword ptr [esp + 0x3c]
            fadd dword ptr [esp + 0x18]
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            fxch st(1)
            fstp dword ptr [esp + 0x14]
            push eax
            push ecx
            fstp dword ptr [esp + 0x20]
            push edx
            call BrMatrix34ApplyV
            fld dword ptr [esp + 0x5c]
            fmul dword ptr [gMatchFloat_00589804]
            add esp, 0xc
            lea edx, [esp + 0x34]
            push 4
            push 0x3f800000
            push ecx
            lea ecx, [esp + 0x34]
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            call CreatePuffOfSmoke
    L0041c19a:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x3c
            ret 8
            nop
            nop
            nop
            nop
            nop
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

// StopSkid

// FUNCTION: CARMA2_HW 0x0041ddc0
void C2_HOOK_FASTCALL CrashNoise(br_vector3* pForce, br_vector3* pPosition, int pMaterial) {
    tS3_volume vol;
    br_vector3 velocity;

    vol = gDouble_00589850 * BrVector3Length(pForce);
    if (gCurrent_race.material_modifiers[pMaterial].crash_noise_index == -1) {
    } else {
        if (vol > 255) {
            vol = 255;
        }
        if (gCrash_noise_tag == 0 || !DRS3SoundStillPlaying(gCrash_noise_tag)) {
            if (vol > 30) {
                gCrash_noise_volume = vol;
                BrVector3Set(&velocity, 0.f, 0.f, 0.f);
                gCrash_noise_tag = DRS3StartSound3D(gXXX_outlet,
                    gMetal_crunch_sound_id[IRandomBetween(0, CARPOCALYPSE2_ASIZE(gMetal_crunch_sound_id) - 1)],
                    pPosition, &velocity, 1, vol, IRandomBetween(49152, 81920), 0x10000);
            }
        }
    }
}

// FUNCTION: CARMA2_HW 0x0041deb0
void C2_NAKED C2_HOOK_FASTCALL FUN_0041deb0(tCar_spec* pCar, const br_vector3* pPosition, const br_vector3* pImpulse, tCar_spec* pOtherCar, undefined4 pArg5, const br_vector3* pPoints, undefined4 pArg7) {
#ifndef CARPOCALYPSE2_MATCHING
    float fVar1;
    float fVar2;
    int iVar3;
    register int five = 5;
    register int seven;
    struct {
        float impulse[3];
        float force[3];
        float output[3];
        br_matrix34 matrix;
    } local;

    (void)pArg7;

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tCar_spec, field_0xc8, 0xc8);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tCar_spec, damage_magnitude_accumulator, 0x133c);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tCar_spec, invulnerable_no_damage, 0x1b8);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tCar_spec, knackered, 0x1d4);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tCar_spec, power_up_levels, 0x18a8);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tCar_spec, softness_factor, 0x18d0);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tCar_spec, time_last_hit, 0x13e4);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tCar_spec, field_0x4c8, 0x4c8);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tCar_spec, damage_multiplier, 0x4cc);

    if (pOtherCar != NULL) {
        if (pOtherCar->field_0xc8 == NULL || pOtherCar->driver > five) {
            pOtherCar->field_0xc8 = (undefined*)pCar;
        }
        if (pCar->field_0xc8 != NULL) {
            if (pCar == NULL) {
                return;
            }
            if (pCar->driver > five) {
                goto after_link;
            }
        }
        pCar->field_0xc8 = (undefined*)pOtherCar;
    }
after_link:
    if (pCar == NULL || pCar->driver <= five) {
        return;
    }

    if (gNet_mode == eNet_mode_none) {
        fVar1 = gCar_softness.initial[gProgram_state.skill_level];
    } else {
        fVar1 = gCar_softness.initial_network[gCurrent_net_game->type];
    }
    if (pCar->driver == 6) {
        local.force[0] = pCar->pos.v[0] - gCamera_to_world.m[3][0];
        local.force[1] = pCar->pos.v[1] - gCamera_to_world.m[3][1];
        fVar2 = pCar->pos.v[2] - gCamera_to_world.m[3][2];
        if (fVar2 * fVar2 + local.force[1] * local.force[1] + local.force[0] * local.force[0] > gFloat_005896d0) {
            return;
        }
    }
    seven = 7;
    if (pOtherCar == NULL) {
        if (pCar->driver == 6) {
            fVar1 = pCar->softness_factor * fVar1;
            if (5000 < PDGetTotalTime() - pCar->time_last_hit) {
                fVar1 *= gFloat_00589868;
            }
        }
    } else {
        if (pOtherCar->driver > five) {
            TwoCarsHitEachOther(pCar, pOtherCar);
        }
        if (pCar->driver >= seven) {
            fVar1 = (float)(gArmour_starting_value[pCar->power_up_levels[0]] * gDouble_00589858 * fVar1);
        }
        iVar3 = pOtherCar->driver;
        if (iVar3 >= seven) {
            if (gNet_mode == eNet_mode_none) {
                fVar2 = gCar_car_damage_multiplier.initial[gProgram_state.skill_level];
            } else {
                fVar2 = gCar_car_damage_multiplier.initial_network[gCurrent_net_game->type];
            }
            fVar1 = (float)(fVar1 * fVar2 * gOffensive_starting_value[pOtherCar->power_up_levels[2]] * pOtherCar->damage_multiplier * gDouble_00589860);
        }
        if (pCar->driver == 6 && iVar3 == 6) {
            fVar1 *= gFloat_00589868;
        }
        if (iVar3 < 6) {
            pOtherCar = NULL;
        } else {
            fVar1 = (float)(fVar1 / ((pOtherCar->softness_factor - gDouble_00589870) * gDouble_00589878));
        }
    }

    fVar1 *= gFloat_00589868;
    local.impulse[0] = pImpulse->v[0] * fVar1;
    local.impulse[1] = pImpulse->v[1] * fVar1;
    local.impulse[2] = pImpulse->v[2] * fVar1;
    fVar1 = local.impulse[2] * local.impulse[2] + local.impulse[1] * local.impulse[1] + local.impulse[0] * local.impulse[0];
    iVar3 = pCar->driver;
    if (iVar3 <= five || pCar->invulnerable_no_damage == 0) {
        pCar->damage_magnitude_accumulator += fVar1;
    }
    five = 8;
    if (iVar3 < seven) {
        local.force[0] = local.impulse[0] * gFloat_00589880;
        local.force[1] = local.impulse[1] * gFloat_00589880;
        local.force[2] = local.impulse[2] * gFloat_00589880;
    } else {
        if (pCar->field_0x4c8 != gZero) {
            local.impulse[0] /= pCar->field_0x4c8;
            local.impulse[1] /= pCar->field_0x4c8;
            local.impulse[2] /= pCar->field_0x4c8;
        }
        local.force[0] = local.impulse[0] * gFloat_00589650;
        local.force[1] = local.impulse[1] * gFloat_00589650;
        local.force[2] = local.impulse[2] * gFloat_00589650;
        if (iVar3 == five) {
            DoPratcamHit((br_vector3*)&local.impulse[0]);
        }
    }
    if (gNet_mode == 2 && gCurrent_net_game->type == 7 && pOtherCar != NULL
        && pCar->driver >= seven && pOtherCar->driver >= seven) {
        if (pCar == gNet_players[gIt_or_fox].car) {
            if (pOtherCar->knackered == 0) {
                CarInContactWithFox(NetPlayerFromCar(pOtherCar));
            }
        } else if (pOtherCar == gNet_players[gIt_or_fox].car && pCar->knackered == 0) {
            CarInContactWithFox(NetPlayerFromCar(pCar));
        }
    }
    if (gNet_mode != 3 || pOtherCar == NULL) {
        DamageCarInDirection(pCar, (float*)pPosition, &local.impulse[0], pOtherCar != NULL);
    }
    /* retail passes the contact count here (0x41e240), not the squared force */
    FUN_0042d400(pCar, (int)pArg5, pPoints, (br_vector3*)&local.force[0], gPHIL_last_physics_tick);
    if (pOtherCar != NULL && pOtherCar->driver == five && fVar1 > gDouble_00589888) {
        PipeSingleCarIncident(pCar, (br_vector3*)pPosition, fVar1);
    }
    if (pOtherCar == NULL && pCar->driver == five && fVar1 > gDouble_00589888) {
        BrMatrix34Copy(&local.matrix, &pCar->car_master_actor->t.t.mat);
        local.matrix.m[3][0] *= gFloat_005896d4;
        local.matrix.m[3][1] *= gFloat_005896d4;
        local.matrix.m[3][2] *= gFloat_005896d4;
        BrMatrix34ApplyP((br_vector3*)&local.output[0], pPosition, &local.matrix);
        PipeSingleLocalCarIncident(fVar1);
    }
#else
    __asm {
            sub esp, 0x58
            push ebx
            push ebp
            push esi
            push edi
            mov edi, dword ptr [esp + 0x70]
            mov dword ptr [esp + 0x10], edx
            test edi, edi
            mov esi, ecx
            mov ebp, 5
            je L0041defc
            mov eax, dword ptr [edi + 0xc8]
            test eax, eax
            je L0041ded9
            cmp dword ptr [edi + 0xc], ebp
            jle L0041dedf
    L0041ded9:
            mov dword ptr [edi + 0xc8], esi
    L0041dedf:
            mov eax, dword ptr [esi + 0xc8]
            test eax, eax
            je L0041def6
            test esi, esi
            je L0041e2ff
            cmp dword ptr [esi + 0xc], ebp
            jle L0041defc
    L0041def6:
            mov dword ptr [esi + 0xc8], edi
    L0041defc:
            test esi, esi
            je L0041e2ff
            mov ecx, dword ptr [esi + 0xc]
            cmp ecx, ebp
            jle L0041e2ff
            mov eax, dword ptr [gNet_mode]
            test eax, eax
            je L0041df29
            mov eax, dword ptr [gCurrent_net_game]
            mov edx, dword ptr [eax + 0x74]
            fld dword ptr [edx*4 + gCar_softness+0xc]
            jmp L0041df35
    L0041df29:
            mov eax, dword ptr [gProgram_state+0x20]
            fld dword ptr [eax*4 + gCar_softness]
    L0041df35:
            fst dword ptr [esp + 0x70]
            cmp ecx, 6
            jne L0041df90
            fld dword ptr [esi + 0x50]
            fld dword ptr [esi + 0x4c]
            fsub dword ptr [gCamera_to_world+0x24]
            fxch st(1)
            fsub dword ptr [gCamera_to_world+0x28]
            fld dword ptr [esi + 0x54]
            fsub dword ptr [gCamera_to_world+0x2c]
            fxch st(2)
            fst dword ptr [esp + 0x20]
            fxch st(1)
            fst dword ptr [esp + 0x24]
            fxch st(1)
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fcomp dword ptr [gFloat_005896d0]
            fnstsw ax
            test ah, 0x41
            fstp st(0)
            je L0041e2fd
    L0041df90:
            test edi, edi
            mov ebx, 7
            je L0041e04b
            cmp dword ptr [edi + 0xc], ebp
            jle L0041dfb1
            mov edx, edi
            mov ecx, esi
            fstp st(0)
            call TwoCarsHitEachOther
            fld dword ptr [esp + 0x70]
    L0041dfb1:
            mov ecx, dword ptr [esi + 0xc]
            cmp ecx, ebx
            jl L0041dfcd
            mov edx, dword ptr [esi + 0x18a8]
            fld dword ptr [edx*4 + gArmour_starting_value]
            fmul qword ptr [gDouble_00589858]
            fmulp st(1), st(0)
    L0041dfcd:
            mov eax, dword ptr [edi + 0xc]
            cmp eax, ebx
            jl L0041e01e
            mov edx, dword ptr [gNet_mode]
            test edx, edx
            je L0041dff0
            mov edx, dword ptr [gCurrent_net_game]
            mov edx, dword ptr [edx + 0x74]
            fld dword ptr [edx*4 + gCar_car_damage_multiplier+0xc]
            jmp L0041dffd
    L0041dff0:
            mov edx, dword ptr [gProgram_state+0x20]
            fld dword ptr [edx*4 + gCar_car_damage_multiplier]
    L0041dffd:
            mov edx, dword ptr [edi + 0x18b0]
            fld dword ptr [edx*4 + gOffensive_starting_value]
            fmul dword ptr [edi + 0x4cc]
            fxch st(1)
            fmulp st(1), st(0)
            fmul qword ptr [gDouble_00589860]
            fxch st(1)
            fmulp st(1), st(0)
    L0041e01e:
            cmp ecx, 6
            jne L0041e02d
            cmp eax, ecx
            jne L0041e02d
            fmul dword ptr [gFloat_00589868]
    L0041e02d:
            cmp eax, ebp
            jle L0041e047
            fld dword ptr [edi + 0x18d0]
            fsub qword ptr [gDouble_00589870]
            fmul qword ptr [gDouble_00589878]
            fdivp st(1), st(0)
            jmp L0041e07c
    L0041e047:
            xor edi, edi
            jmp L0041e07c
    L0041e04b:
            cmp ecx, 6
            jne L0041e07c
            fld dword ptr [esi + 0x18d0]
            fmul st(0), st(1)
            fstp dword ptr [esp + 0x70]
            fstp st(0)
            call PDGetTotalTime
            mov edx, dword ptr [esi + 0x13e4]
            fld dword ptr [esp + 0x70]
            sub eax, edx
            cmp eax, 0x1388
            jle L0041e07c
            fmul dword ptr [gFloat_00589868]
    L0041e07c:
            mov eax, dword ptr [esp + 0x6c]
            mov ecx, dword ptr [esi + 0xc]
            fmul dword ptr [gFloat_00589868]
            fld dword ptr [eax + 4]
            fld dword ptr [eax + 8]
            _emit 0xd9
        _emit 0x00
            fmul st(0), st(3)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fst dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fst dword ptr [esp + 0x18]
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            fst dword ptr [esp + 0x1c]
            fmul dword ptr [esp + 0x1c]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            cmp ecx, ebp
            fstp dword ptr [esp + 0x70]
            fstp st(0)
            jle L0041e0d5
            mov eax, dword ptr [esi + 0x1b8]
            test eax, eax
            jne L0041e0e5
    L0041e0d5:
            fld dword ptr [esp + 0x70]
            fadd dword ptr [esi + 0x133c]
            fstp dword ptr [esi + 0x133c]
    L0041e0e5:
            cmp ecx, ebx
            mov ebp, 8
            jl L0041e172
            fld dword ptr [esi + 0x4c8]
            fcomp qword ptr [gZero]
            fnstsw ax
            test ah, 0x40
            jne L0041e12f
            fld dword ptr [esi + 0x4c8]
            fdivr dword ptr [esp + 0x14]
            fstp dword ptr [esp + 0x14]
            fld dword ptr [esi + 0x4c8]
            fdivr dword ptr [esp + 0x18]
            fstp dword ptr [esp + 0x18]
            fld dword ptr [esi + 0x4c8]
            fdivr dword ptr [esp + 0x1c]
            fstp dword ptr [esp + 0x1c]
    L0041e12f:
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x1c]
            fxch st(2)
            fmul dword ptr [gFloat_00589650]
            fxch st(1)
            fmul dword ptr [gFloat_00589650]
            fxch st(2)
            fmul dword ptr [gFloat_00589650]
            fxch st(1)
            fstp dword ptr [esp + 0x20]
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            cmp ecx, ebp
            fstp dword ptr [esp + 0x28]
            jne L0041e1a6
            lea ecx, [esp + 0x14]
            call DoPratcamHit
            jmp L0041e1a6
    L0041e172:
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x1c]
            fxch st(2)
            fmul dword ptr [gFloat_00589880]
            fxch st(1)
            fmul dword ptr [gFloat_00589880]
            fxch st(2)
            fmul dword ptr [gFloat_00589880]
            fxch st(1)
            fstp dword ptr [esp + 0x20]
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fstp dword ptr [esp + 0x28]
    L0041e1a6:
            cmp dword ptr [gNet_mode], 2
            jne L0041e20b
            mov eax, dword ptr [gCurrent_net_game]
            cmp dword ptr [eax + 0x74], ebx
            jne L0041e20b
            test edi, edi
            je L0041e20b
            cmp dword ptr [esi + 0xc], ebx
            jl L0041e20b
            cmp dword ptr [edi + 0xc], ebx
            jl L0041e20b
            mov eax, dword ptr [gIt_or_fox]
            lea ecx, [eax + eax*2]
            lea ecx, [ecx + ecx*8]
            shl ecx, 1
            sub ecx, eax
            mov eax, dword ptr [ecx*4 + gNet_players+0xc8]
            cmp esi, eax
            jne L0041e1ef
            mov ecx, dword ptr [edi + 0x1d4]
            test ecx, ecx
            jne L0041e1ef
            mov ecx, edi
            jmp L0041e1ff
    L0041e1ef:
            cmp edi, eax
            jne L0041e20b
            mov eax, dword ptr [esi + 0x1d4]
            test eax, eax
            jne L0041e20b
            mov ecx, esi
    L0041e1ff:
            call NetPlayerFromCar
            mov ecx, eax
            call CarInContactWithFox
    L0041e20b:
            cmp dword ptr [gNet_mode], 3
            jne L0041e218
            test edi, edi
            jne L0041e230
    L0041e218:
            xor edx, edx
            lea eax, [esp + 0x14]
            test edi, edi
            setne dl
            push edx
            mov edx, dword ptr [esp + 0x14]
            push eax
            mov ecx, esi
            call DamageCarInDirection
    L0041e230:
            mov ecx, dword ptr [gPHIL_last_physics_tick]
            mov eax, dword ptr [esp + 0x78]
            lea edx, [esp + 0x20]
            push ecx
            push edx
            mov edx, dword ptr [esp + 0x7c]
            push eax
            mov ecx, esi
            call FUN_0042d400
            test edi, edi
            mov ebx, dword ptr [esp + 0x70]
            je L0041e276
            cmp dword ptr [edi + 0xc], ebp
            jne L0041e276
            fld dword ptr [esp + 0x70]
            fcomp qword ptr [gDouble_00589888]
            fnstsw ax
            test ah, 0x41
            jne L0041e276
            mov edx, dword ptr [esp + 0x10]
            mov ecx, esi
            push ebx
            call PipeSingleCarIncident
    L0041e276:
            test edi, edi
            jne L0041e2ff
            cmp dword ptr [esi + 0xc], ebp
            jne L0041e2ff
            fld dword ptr [esp + 0x70]
            fcomp qword ptr [gDouble_00589888]
            fnstsw ax
            test ah, 0x41
            jne L0041e2ff
            mov ecx, dword ptr [esi + 0x10]
            lea edx, [esp + 0x38]
            add ecx, 0x2c
            push ecx
            push edx
            call BrMatrix34Copy
            fld dword ptr [esp + 0x64]
            fmul dword ptr [gFloat_005896d4]
            mov ecx, dword ptr [esp + 0x18]
            add esp, 8
            lea eax, [esp + 0x38]
            lea edx, [esp + 0x2c]
            fstp dword ptr [esp + 0x5c]
            fld dword ptr [esp + 0x60]
            fmul dword ptr [gFloat_005896d4]
            push eax
            push ecx
            push edx
            fstp dword ptr [esp + 0x6c]
            fld dword ptr [esp + 0x70]
            fmul dword ptr [gFloat_005896d4]
            fstp dword ptr [esp + 0x70]
            call BrMatrix34ApplyP
            add esp, 0xc
            lea ecx, [esp + 0x2c]
            push ebx
            call PipeSingleLocalCarIncident
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x58
            ret 0x14
    L0041e2fd:
            fstp st(0)
    L0041e2ff:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x58
            ret 0x14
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

// PointInFaceByQuiteABitActually

// DoEnvironmentSmashes

// ProcessForcesCallBack

// ProcessJointForcesCallBack

// MultiFindFloorInBoxM

// MultiRayCastOnObjects

// MultiFindFloorInBoxBU

// FindFace

// findfloor

// FindFloorInBoxBU

// CancelPendingCunningStunt

// SetAmbientPratCam

// SetTextureBits

// MungeSomeOtherCarGraphics

// MungeCarGraphics

// TurnOffNonGroovers

// DoLODCarModels

// DoComplexCarModels

// ResetCarScreens

// FlyCar

// GetCarOverallBoundsMinY

// SetCarSuspGiveAndHeight

// TestForCarInSensiblePlace

// PullActorFromWorld

// DoPullActorFromWorld

// PipeNonCarObject

// PipeNonCars

// CheckForDeAttachmentOfNonCars

// FUNCTION: CARMA2_HW 0x004207e0
void C2_HOOK_FASTCALL AdjustNonCar(br_actor* pActor, const br_matrix34* pMatrix) {
    tU8 column_x;
    tU8 column_z;
    br_actor* parent;

    BrMatrix34Copy(&pActor->t.t.mat, pMatrix);
    if (pActor->parent == gNon_track_actor) {
        return;
    }
    XZToColumnXZ(&column_x, &column_z, pActor->t.t.mat.m[3][0], pActor->t.t.mat.m[3][2], &gProgram_state.track_spec);
    parent = gProgram_state.track_spec.columns[column_z][column_x].actor_0x0;
    if (parent != pActor->parent && parent != NULL) {
        BrActorRemove(pActor);
        BrActorAdd(gProgram_state.track_spec.columns[column_z][column_x].actor_0x0, pActor);
    }
}

// GetPrecalculatedFacesUnderCar

// FUNCTION: CARMA2_HW 0x004208f0
void C2_HOOK_FASTCALL TurnOnNonCar(int pIndex) {
    gProgram_state.track_spec.non_car_list[pIndex]->render_style = BR_RSTYLE_FACES;
}

// FUNCTION: CARMA2_HW 0x00420900
void C2_HOOK_FASTCALL TurnOffNonCar(int pIndex) {
    gProgram_state.track_spec.non_car_list[pIndex]->render_style = BR_RSTYLE_NONE;
}
// FUNCTION: CARMA2_HW 0x004170c0
void C2_HOOK_FASTCALL CycleControlCar(void) {
    gControl__car++;
    if (ControlCar[gControl__car] == NULL) {
        gControl__car = 0;
    }
    switch (gControl__car) {
    case 0:
        NewTextHeadupSlot(4, 0, 500, -1, "Original Controls");
        return;
    case 1:
        NewTextHeadupSlot(4, 0, 500, -1, "Accelerated steering");
        return;
    case 2:
        NewTextHeadupSlot(4, 0, 500, -1, "0.75 Accelerated");
        return;
    case 3:
        NewTextHeadupSlot(4, 0, 500, -1, "0.5 Accelerated");
        return;
    default:
        NewTextHeadupSlot(4, 0, 500, -1, "New controls");
        return;
    }
}

// FUNCTION: CARMA2_HW 0x0041e320
int C2_HOOK_FASTCALL FUN_0041e320(void) {
    return 1;
}

// FUNCTION: CARMA2_HW 0x0041f4a0
void C2_HOOK_FASTCALL PutOpponentsInNeutral(void) {
    gStop_opponents_moving = !gStop_opponents_moving;
    if (gStop_opponents_moving) {
        NewTextHeadupSlot(4, 0, 3000, -4, "Opponents in neutral");
    } else {
        NewTextHeadupSlot(4, 0, 3000, -4, "Back in gear");
    }
}

// FUNCTION: CARMA2_HW 0x00420310
int C2_HOOK_FASTCALL FUN_00420310(tPhysics_object* pObject) {
    pObject->field_0xed = 1;
    pObject->field_0x194 = 0;
    pObject->field_0x198 = 0;
    if (*(float*)((tU8*)pObject->owner + 0xd8) < gOne) {
        pObject->physics_joint2 = NULL;
    }
    pObject->field_0x218 = 0;
    pObject->v.v[0] = 0.0f;
    pObject->v.v[1] = 0.0f;
    pObject->v.v[2] = 0.0f;
    return 0;
}

// FUNCTION: CARMA2_HW 0x00420360
int C2_HOOK_FASTCALL FUN_00420360(tPhysics_object* pObject) {
    tNon_car_spec* non_car;

    non_car = (tNon_car_spec*)pObject->owner;
    if (*(br_scalar*)((tU8*)pObject->actor + 0x3c) < non_car->snap_off_cosine) {
        pObject->field_0xed = 1;
        pObject->field_0x194 = 0;
        pObject->field_0x198 = 0;
        if (non_car->snap_off_cosine < gOne) {
            pObject->physics_joint2 = NULL;
        }
        pObject->field_0x218 = 0;
        pObject->v.v[0] = 0.f;
        pObject->v.v[1] = 0.f;
        pObject->v.v[2] = 0.f;
    }
    return 0;
}
