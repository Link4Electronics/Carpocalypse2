/* sh4/car.S against the C, bit for bit: sh sh4_run.sh sh4_car.c
 * ../../src/carma2/common/sh4/car.S NAME... */
#include "sh4_test.h"

#define WORLD_SCALE 6.9f
#define CARPOCALYPSE2_THISCALL_UNUSED(a) (void)(a)
#define BrVector3Length(a) sqrtf(BrVector3LengthSquared(a))
static const br_scalar gFloat_005896d8 = 7.0f, gFloat_00589650 = 0.5f, gFlyCarZero = 0.0f;
typedef struct { br_vector3 min, max; } br_bounds3;
typedef struct {
    int pad0; br_scalar M; char pad1[28]; br_bounds3 bb1, bb2; char pad2[20]; br_vector3 v, omega;
    char pad3[296]; br_vector3 velocity_car_space;
} tCollision_info;
typedef struct {
    int joystick_acc : 8; int joystick_dec : 8;
    unsigned left : 1, right : 1, acc : 1, dec : 1, brake : 1, up : 1, down : 1, holdw : 1, rest : 4;
} tCar_controls;
typedef struct {
    char pad0[8]; tCollision_info* collision_info; char pad1[76]; br_vector3 centre_of_mass_world_scale;
    char pad2[0x11fc - 100];
    br_scalar damping, sk[2], sb[2], steerable_suspension_give, susp_give, susp_height[2], ride_height;
    br_vector3 wpos[4];
    br_scalar curvature, maxcurve, turn_speed;
    char pad3[0x12b8 - 0x1260];
    br_scalar acc_force; char pad4[20];
    tCar_controls keys;
    struct { int left, right; } joystick;
} tCar_spec;
_Static_assert(offsetof(tCar_spec, centre_of_mass_world_scale) == 88 && offsetof(tCar_spec, damping) == 0x11fc
        && offsetof(tCar_spec, curvature) == 0x1254 && offsetof(tCar_spec, acc_force) == 0x12b8
        && offsetof(tCar_spec, keys) == 0x12d0 && offsetof(tCollision_info, bb1) == 36
        && offsetof(tCollision_info, v) == 104 && offsetof(tCollision_info, velocity_car_space) == 424
        && offsetof(tCar_spec, joystick) == 0x12d4, "layout");

static const br_scalar gDouble_00589638 = 0.5f;
#include "sh4_car_ref.h"
#include "sh4_carb_ref.h"

void ControlCar2(tCar_spec*, undefined4, br_scalar);
void ControlCar3(tCar_spec*, undefined4, br_scalar);
void SetCarSuspGiveAndHeight(tCar_spec*, float, float, float, float, float);

void ControlCar4(tCar_spec*, undefined4, br_scalar);
void ControlCar5(tCar_spec*, undefined4, br_scalar);

static tCar_spec car[2];
static tCollision_info info[2];

/* zero often, so that both sides of every comparison with it are taken */
static float Small(void) { return Next() % 4 == 0 ? 0.0f : Rnd() / 16.0f; }

static void Setup(void) {
    int i;
    for (i = 0; i < 3; i++) {
        info[0].v.v[i] = Rnd();
        info[0].omega.v[i] = Small();
        car[0].centre_of_mass_world_scale.v[i] = Rnd();
    }
    info[0].M = Rnd() + 9.0f;
    Fill(info[0].bb1.min.v, 12);
    Fill(&car[0].damping, 10);
    Fill(car[0].wpos[0].v, 12);
    car[0].curvature = Small();
    car[0].maxcurve = Next() % 2 ? 0.02f : 3.0f;
    car[0].turn_speed = Small();
    car[0].acc_force = Rnd();
    *(unsigned*)&car[0].keys = Next() << 16 | Next() % 65536;
    { /* around ControlCar4's thresholds */
        static const float edge[] = { 0.0f, -0.001f, 0.001f, -0.01f, -0.02f, 0.02f, -0.0005f, -3.0f };
        if (Next() % 2) info[0].omega.v[1] = edge[Next() % 8];
        info[0].velocity_car_space.v[2] = Small();
        car[0].joystick.left = Next() % 3 == 0 ? (int)(Next() << Next() % 2) : -(int)(Next() % 2);
        car[0].joystick.right = Next() % 3 == 0 ? (int)(Next() << Next() % 2) : -(int)(Next() % 2);
    }
    info[1] = info[0];
    car[1] = car[0];
    car[0].collision_info = &info[0];
    car[1].collision_info = &info[1];
}

static int Same(void) {
    car[1].collision_info = car[0].collision_info;
    return !Differ(&car[0], &car[1], sizeof(car[0])) && !Differ(&info[0], &info[1], sizeof(info[0]));
}

int main(void) {
    int i;

    for (i = 0; i < 1500; i++) {
        float dt = Next() % 8 == 0 ? 0.0f : (Next() % 100) / 1000.0f;
#ifdef C2_ASM_ControlCar2
        Setup();
        Ref_ControlCar2(&car[0], 0, dt);
        ControlCar2(&car[1], 0, dt);
        if (!Same()) return 12;
#endif
#ifdef C2_ASM_ControlCar3
        Setup();
        Ref_ControlCar3(&car[0], 0, dt);
        ControlCar3(&car[1], 0, dt);
        if (!Same()) return 13;
#endif
#ifdef C2_ASM_ControlCar4
        for (int k = 0; k < 4; k++) {
            Setup();
            if (k & 1) { /* one key, no stick, wheels still: the fresh turn_speed shows */
                int j;
                for (j = 0; j < 2; j++) {
                    car[j].keys.left = k == 1;
                    car[j].keys.right = k == 3;
                    car[j].joystick.left = car[j].joystick.right = -1;
                    car[j].turn_speed = 0.0f;
                    car[j].curvature = k == 1 ? -0.0001f : 0.0001f;
                    car[j].maxcurve = 3.0f;
                    info[j].velocity_car_space.v[2] = -1.0f;
                }
            }
            Ref_ControlCar4(&car[0], 0, dt);
            ControlCar4(&car[1], 0, dt);
            if (!Same()) return 15;
        }
#endif
#ifdef C2_ASM_ControlCar5
        Setup();
        Ref_ControlCar5(&car[0], 0, dt);
        ControlCar5(&car[1], 0, dt);
        if (!Same()) return 16;
#endif
#ifdef C2_ASM_SetCarSuspGiveAndHeight
        {
            float a[5];
            Setup();
            Fill(a, 5);
            if (Next() % 2) { /* the usual call: positive gives */
                car[0].susp_give = car[1].susp_give = Rnd() * Rnd() + 1.0f;
                car[0].steerable_suspension_give = car[1].steerable_suspension_give = Rnd() * Rnd() + 1.0f;
                a[0] = a[1] = 1.0f;
            }
            Ref_SetCarSuspGiveAndHeight(&car[0], a[0], a[1], a[2], a[3], a[4]);
            SetCarSuspGiveAndHeight(&car[1], a[0], a[1], a[2], a[3], a[4]);
            if (!Same()) return 14;
        }
#endif
    }
#ifdef C2_ASM_ControlCar4
    /* the two sums of squares differ by a rounding in few cases: many speeds */
    Setup();
    for (i = 0; i < 120000; i++) {
        int j, k, left = i & 1;
        float dt = (Next() % 100 + 1) / 1000.0f;
        for (k = 0; k < 3; k++) info[0].v.v[k] = Rnd() * (i & 2 ? 0.37f : 0.013f);
        info[1].v = info[0].v;
        for (j = 0; j < 2; j++) {
            car[j].keys.left = left;
            car[j].keys.right = !left;
            car[j].joystick.left = car[j].joystick.right = -1;
            car[j].turn_speed = 0.0f;
            car[j].curvature = left ? -0.0001f : 0.0001f;
            car[j].maxcurve = 3.0f;
            info[j].velocity_car_space.v[2] = -1.0f;
            info[j].omega.v[1] = 0.0f;
        }
        Ref_ControlCar4(&car[0], 0, dt);
        ControlCar4(&car[1], 0, dt);
        if (Differ(&car[0].turn_speed, &car[1].turn_speed, 4) || Differ(&car[0].curvature, &car[1].curvature, 4)) return 17;
    }
#endif
    return 0;
}
