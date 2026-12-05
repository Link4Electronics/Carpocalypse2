/* CalcEngineForce in sh4/car.S against the C, bit for bit: sh sh4_run.sh
 * sh4_engine.c ../../src/carma2/common/sh4/car.S CalcEngineForce */
#include "sh4_test.h"

typedef int tS32;
typedef struct {
    int joystick_acc : 8; int joystick_dec : 8;
    unsigned int left : 1, right : 1, acc : 1, dec : 1, brake : 1, up : 1, down : 1, holdw : 1, backwards : 1,
        change_up : 1, change_down : 1, horn : 1;
} tCar_controls;
typedef struct { tS32 left, right, acc, dec; } tJoystick;
typedef struct { int x_coord, y_coord, damage_level; int pad[8]; } tDamage_unit;
typedef struct { int pad; float M; char pad0[0x1a8 - 8]; br_vector3 velocity_car_space; } tPhysics_object;
typedef struct {
    int pad0[2]; tPhysics_object* collision_info; char pad1[0x4d4 - 12]; float field_0x4d4;
    tDamage_unit damage_units[12]; char pad2[0x1254 - 0x4d8 - 12 * 44]; float curvature, maxcurve;
    char pad3[0x12ac - 0x125c]; float initial_brake, brake_increase; int pad4; float acc_force, torque, brake_force;
    int traction_control; int pad5[2]; tCar_controls keys; tJoystick joystick; char pad7[0x1340 - 0x12e4];
    float revs, target_revs; char pad8[0x135c - 0x1348]; int gear; char pad9[0x1368 - 0x1360];
    float speed_revs_ratio, force_torque_ratio; char pad10[0x187c - 0x1370 + 44]; int power_up_levels[3];
} tCar_spec;
_Static_assert(sizeof(tDamage_unit) == 44 && offsetof(tCar_spec, curvature) == 0x1254 && offsetof(tCar_spec, keys) == 0x12d0
        && offsetof(tCar_spec, joystick) == 0x12d4 + 0 && offsetof(tCar_spec, revs) == 0x1340
        && offsetof(tCar_spec, gear) == 0x135c && offsetof(tCar_spec, force_torque_ratio) == 0x136c
        && offsetof(tCar_spec, power_up_levels) == 0x18a8 && offsetof(tPhysics_object, velocity_car_space) == 0x1a8, "layout");

const double gDouble_00589628 = 6.9;
const br_scalar gFlyCarZero = 0.0f;
const double gDouble_00589638 = 0.5;
float gOne = 1.0f;
const br_scalar gFloat_00589650 = 0.5f;
float gPower_starting_value[100];
const br_scalar gFloat_00589668 = -1.0f;
double gZero = 1.0;

#include "sh4_engine_ref.h"

void CalcEngineForce(tCar_spec*, br_scalar);

static tCar_spec car;
static tPhysics_object info;

int main(void) {
    static tCar_spec start, first;
    int i, k, swapped = 0, pushed = 0, braked = 0, slipped = 0, reversed = 0;
    (void)start;
    for (i = 0; i < 60000; i++) {
        static const float revs[5] = { 0.0f, 100.0f, 3000.0f, 6000.0f, -1.0f };
        float dt = (Next() % 100) / 1000.0f + 0.001f;
        unsigned bits = Next();

        car.collision_info = &info;
        info.M = (Next() % 100) / 10.0f + 0.1f;
        info.velocity_car_space.v[2] = Next() % 3 ? ((int)(Next() % 41) - 20) / 100.0f : Rnd() * 4.0f;
        if (i % 19 == 0) info.velocity_car_space.v[2] = ((i % 38) ? 0.5f : -0.5f) / 6.9f;
        car.gear = (int)(Next() % 5) - 1;
        car.revs = Next() % 2 ? revs[Next() % 5] : Rnd() * 700.0f;
        car.target_revs = Next() % 3 ? car.revs + ((int)(Next() % 9) - 4) * 0.5f : Rnd() * 700.0f;
        *(unsigned*)&car.keys = bits | Next() << 16;
        car.joystick.acc = Next() % 3 ? -1 : (int)(Next() % 3 ? Next() : 0);
        car.joystick.dec = Next() % 3 ? -1 : (int)(Next() % 3 ? Next() * 3 : 0);
        car.curvature = Rnd() / 40.0f;
        car.maxcurve = Rnd() / 40.0f;
        car.traction_control = Next() % 2;
        car.field_0x4d4 = Rnd();
        car.damage_units[0].damage_level = Next() % 100;
        car.power_up_levels[1] = Next() % 20;
        gPower_starting_value[car.power_up_levels[1]] = Rnd();
        car.brake_force = Next() % 2 ? 0.0f : Rnd() * 5.0f;
        car.initial_brake = Next() % 5 == 0 ? 0.0f : Rnd();
        car.brake_increase = Rnd();
        car.acc_force = Rnd();
        car.torque = Rnd();
        car.force_torque_ratio = Rnd() + 20.0f;
        car.speed_revs_ratio = Rnd() + 20.0f;
        gOne = i % 41 == 0 ? 0.25f : 1.0f;
        gZero = i % 43 == 0 ? 2.0f : 1.0f;
        start = car;
        for (k = 0; k < 2; k++) {
            car = start;
            (k ? CalcEngineForce : Ref_CalcEngineForce)(&car, dt);
            if (!k) first = car;
        }
        if (Differ(&first, &car, sizeof(car))) return 1;
        swapped += first.keys.backwards != start.keys.backwards;
        pushed += first.acc_force != 0.0f;
        braked += first.brake_force != 0.0f;
        slipped += first.torque != start.torque && start.joystick.acc < 0;
        reversed += start.gear == 0 && !start.keys.backwards && first.keys.backwards;
    }
    return swapped < 1000 || pushed < 1000 || braked < 1000 || slipped < 100 || reversed < 100 ? 2 : 0;
}
