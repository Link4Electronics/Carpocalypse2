/* ProcessLevitate in sh4/ai.S against the C, bit for bit: sh sh4_run.sh
 * sh4_levitate.c ../../src/carma2/common/sh4/ai.S ProcessLevitate */
#include "sh4_test.h"
float StubPow(float a, float b) __asm__("_pow");
__attribute__((noinline)) float StubPow(float a, float b) { return 1.0f + a * b * 0.37f; }
#define pow(a, b) StubPow(a, b)

#define WORLD_SCALE 6.9f
#define BrVector3Length(a) sqrtf(BrVector3LengthSquared(a))
#define BrVector3InvScale(d, s, f) do { float r_ = 1.0f / (f); BrVector3Scale(d, s, r_); } while (0)
#define DoNotDprintf_opponent(...) ((void)0)
typedef enum { ePOC_start, ePOC_run, ePOC_die } tProcess_objective_command;
typedef struct { int pad; float M; char pad2[104 - 8]; br_vector3 v, omega; } tCollision;
typedef struct { char pad[84]; } tActorBytes;
typedef struct { struct { struct { struct { br_vector3 t; } translate; } t; } t; } tActor_stub_inner;
typedef struct { char pad0[80]; struct { struct { struct { br_vector3 t; } translate; } t; } t; } br_actor;
typedef struct {
    int pad[2]; tCollision* collision_info; int pad1; br_actor* car_master_actor;
    char pad2[0x1cc - 20]; int has_been_stolen; char pad3[0x12b8 - 0x1d0]; float acc_force; int pad4; float brake_force;
    const char* driver_name;
} tCar_spec;
typedef struct {
    int pad[2]; tCar_spec* car_spec; char pad1[0xb0 - 12];
    unsigned int new_objective_required : 1;
    unsigned int finished_for_this_race : 1;
    char pad2[0x180 - 0xb4];
    struct { int pad; float initial_y; tU32 time_started; unsigned waiting_to_levitate : 1; } levitate_data;
} tOpponent_spec;
_Static_assert(offsetof(br_actor, t.t.translate.t) == 80 && offsetof(tCar_spec, brake_force) == 0x12c0
        && offsetof(tOpponent_spec, levitate_data) == 0x180, "layout");

tU32 gTime_stamp_for_this_munging, gFrame_period_for_this_munging;
static unsigned calls[8];
static const char text[] = "x";
void TurnOpponentPhysicsOff(tOpponent_spec* o) { calls[0]++; calls[1] = (unsigned)o; }
const char* GetMiscString(int n) { calls[2] = n; return text; }
void NewTextHeadupSlot(int a, int b, int c, int d, const char* s) {
    calls[3] = a; calls[4] = b; calls[5] = c; calls[6] = d; calls[7] = (unsigned)s;
}

#include "sh4_levitate_ref.h"

void ProcessLevitate(tOpponent_spec*, tProcess_objective_command);

static tCollision ci[1];
static br_actor actor[1];
static tCar_spec car[1];
static tOpponent_spec opp[1], start_opp;
static tCar_spec start_car;

int main(void) {
    int i, k, rose = 0, started = 0, braked = 0;
    for (i = 0; i < 6000; i++) {
        static tCollision ci0, ci1;
        static br_actor actor0, actor1;
        static tOpponent_spec opp1;
        static tCar_spec car1;
        unsigned seen[8];
        int command = i % 8 == 0 ? 0 : i % 8 == 7 ? 2 : 1;
        float still = i % 3 ? 0.0004f : 0.5f;

        for (k = 0; k < 3; k++) {
            ci0.v.v[k] = Rnd() * still * 0.1f;
            ci0.omega.v[k] = Rnd() * (i % 5 ? 0.05f : 1.0f);
        }
        ci0.M = Rnd();
        Fill(actor0.t.t.translate.t.v, 3);
        car[0].collision_info = ci;
        car[0].car_master_actor = actor;
        car[0].has_been_stolen = Next() % 2;
        car[0].acc_force = Rnd();
        car[0].brake_force = Rnd();
        opp[0].car_spec = car;
        opp[0].new_objective_required = Next();
        opp[0].finished_for_this_race = Next() % 4 == 0;
        opp[0].levitate_data.initial_y = Rnd();
        opp[0].levitate_data.waiting_to_levitate = Next() % 2;
        opp[0].levitate_data.time_started = Next();
        gTime_stamp_for_this_munging = opp[0].levitate_data.time_started
                + (i % 9 == 0 ? 0x80000000u + Next() * 97u : Next() % (i % 2 ? 5000 : 90000));
        if (i % 13 == 0) gTime_stamp_for_this_munging = opp[0].levitate_data.time_started - Next() % 100;
        gFrame_period_for_this_munging = i % 19 == 0 ? 0x80000000u + Next() : Next() % 200;
        start_car = car[0];
        start_opp = opp[0];
        ci1 = ci0;
        actor1 = actor0;
        for (k = 0; k < 2; k++) {
            int j;
            car[0] = start_car;
            opp[0] = start_opp;
            ci[0] = ci0;
            actor[0] = actor0;
            for (j = 0; j < 8; j++) calls[j] = 0;
            (k ? ProcessLevitate : Ref_ProcessLevitate)(opp, command);
            if (!k) {
                for (j = 0; j < 8; j++) seen[j] = calls[j];
                opp1 = opp[0];
                car1 = car[0];
                ci1 = ci[0];
                actor1 = actor[0];
            }
        }
        if (Differ(seen, calls, sizeof(calls))) return 1;
        if (Differ(&opp1, &opp[0], sizeof(opp1))) return 2;
        if (Differ(&car1, &car[0], sizeof(car1))) return 3;
        if (Differ(&ci1, &ci[0], sizeof(ci1))) return 4;
        if (Differ(&actor1, &actor[0], sizeof(actor1))) return 5;
        rose += calls[0] != 0;
        started += opp1.levitate_data.time_started != start_opp.levitate_data.time_started;
        braked += car1.brake_force != start_car.brake_force;
    }
    return rose < 300 || started < 300 || braked < 300 ? 6 : 0;
}
