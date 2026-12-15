/* MoveAndCollideCar in sh4/car.S against the C, bit for bit, with the real headers: sh sh4_run.sh
 * sh4_movecar.c ../../src/carma2/common/sh4/car.S MoveAndCollideCar (needs the include path, see sh4_run.sh) */
#include <stddef.h>
#include <stdint.h>
#include "carpocalypse2_types.h"
#include "carpocalypse2_macros.h"
#include <brender/br_defs.h>
#include <brender/br_inline_funcs.h>
#define fabsf(x) __builtin_fabsf(x)
#define sqrt(x) __builtin_sqrt(x)

void* memset(void* p, int c, size_t n) { unsigned char* d = p; while (n--) *d++ = c; return p; }
void* memcpy(void* p, const void* q, size_t n) { unsigned char* d = p; const unsigned char* s = q; while (n--) *d++ = *s++; return p; }
static int Differ(const void* a, const void* b, unsigned n) { const unsigned char* x = a; const unsigned char* y = b; while (n--) if (*x++ != *y++) return 1; return 0; }
static unsigned seed = 1;
static unsigned Next(void) { seed = seed * 1103515245u + 12345u; return seed >> 16; }
static float Rnd(void) { return (int)Next() / 4096.0f - 8.0f + 0.001f; }
static void Fill(float* p, int n) { while (n--) *p++ = Rnd(); }

int gCar_flying, gCountdown;
tCar_spec* gCar_to_view;
br_actor* gCamera;
float gF1000 = 1000.0f;
double gZero = 1.0;

static unsigned calls[2048], count;
static void Note(unsigned x) { calls[count++ & 2047] = x; }
static void NoteData(const void* p, int words) { const unsigned* w = p; while (words--) Note(*w++); }
static unsigned dice;
static unsigned Roll(void) { dice = dice * 69069u + 1u; return dice >> 20; }
static int n_skid, n_force, n_engine, n_munge, n_auto, n_apply;

void TestAutoSpecialVolume(tPhysics_object* o) { n_auto++; Note(1); NoteData(&o->v, 3); }
void MungeSpecialVolume(tPhysics_object* o) { n_munge++; Note(2); NoteData(&o->v, 3); }
void CalcForce(tCar_spec* c, br_scalar dt) {
    n_force++; Note(3); NoteData(&dt, 1);
    c->acc_force = (int)(Roll() % 33) - 12.0f;
    c->torque = (int)(Roll() % 33) - 8.0f;
    c->number_of_wheels_on_ground = Roll() % 5 == 0 ? 0 : Roll() % 5;
    c->wheel_slip = Roll() % 4;
}
void CalcEngineForce(tCar_spec* c, br_scalar dt) {
    n_engine++; Note(4); NoteData(&dt, 1);
    c->acc_force = (int)(Roll() % 17) - 4.0f;
    c->revs = (int)(Roll() % 7000);
}
void BrMatrix34TApplyV(br_vector3* d, const br_vector3* a, const br_matrix34* m) {
    int i;
    Note(5); NoteData(a, 3); Note((unsigned)m);
    for (i = 0; i < 3; i++) d->v[i] = a->v[i] * 0.625f + m->m[(i + 2) % 3][i] * 0.5f;
}
void BrMatrix34ApplyP(br_vector3* d, const br_vector3* a, const br_matrix34* m) {
    int i;
    n_apply++; Note(6); NoteData(a, 3); Note((unsigned)m);
    for (i = 0; i < 3; i++) d->v[i] = a->v[i] * 0.5f + m->m[3][i] + m->m[i][i] * 0.25f;
}
void SkidMark(tCar_spec* c, int i) { n_skid++; Note(7); Note(i); }

#include "sh4_movecar_ref.h"

void MoveAndCollideCar(tCar_spec*, br_scalar);

static tCar_spec cars[2], saved;
static tPhysics_object bodies[2], body_saved;
static br_actor actors[2][3], actor_saved[3];
static char volume[2][0x100];

int main(void) {
    static unsigned seen[2048];
    int i, j, early = 0, flying = 0, fixed = 0, human = 0, shifts = 0, water = 0, spin = 0, gravity = 0;

    for (i = 0; i < 12000; i++) {
        float dt = i % 6 == 0 ? 0.0f : 0.04f;
        unsigned seen_count = 0;
        unsigned keys;

        Fill((float*)&saved, sizeof(saved) / 4);
        Fill((float*)&body_saved, sizeof(body_saved) / 4);
        Fill((float*)actor_saved, sizeof(actor_saved) / 4);
        saved.dt = i % 3 == 0 ? -1.0f : i % 3 == 1 ? 0.04f : 0.0f;
        saved.driver = i % 7 < 3 ? 8 : i % 7 < 5 ? 7 : (int)(Next() % 7);
        keys = Next() * 65537u + Next();
        memcpy(&saved.keys, &keys, sizeof(keys) < sizeof(saved.keys) ? sizeof(keys) : sizeof(saved.keys));
        saved.joystick.acc = (int)(Next() % 3) - 1; saved.joystick.dec = (int)(Next() % 3) - 1;
        saved.joystick.left = (int)(Next() % 3) - 1; saved.joystick.right = (int)(Next() % 3) - 1;
        saved.field_0x18c8 = i % 5 == 0 ? 2 : i % 5 == 1 ? 1 : 0;
        saved.gear = (int)(Next() % 7) - 1; saved.max_gear = 2 + Next() % 5; saved.just_changed_gear = Next() % 4 == 0;
        saved.traction_control = Next() % 2; saved.number_of_wheels_on_ground = Next() % 5;
        saved.wheel_slip = Next() % 4;
        saved.revs = (float)(Next() % 8000) - 200.0f; saved.target_revs = (float)(Next() % 9000) - 300.0f;
        saved.speed_revs_ratio = 0.5f + (Next() % 16) / 4.0f; saved.force_torque_ratio = 0.5f + (Next() % 8) / 4.0f;
        saved.torque = (float)(Next() % 20) - 4.0f; saved.acc_force = (float)(Next() % 20) - 4.0f;
        body_saved.water_d = i % 4 == 0 ? 10000.0f : 3.0f;
        body_saved.disable_move_rotate = Next() % 3 == 0;
        gCar_flying = i % 4 == 1; gCountdown = Next() % 3 == 0 ? 0 : 1;
        gF1000 = 1000.0f;
        for (j = 0; j < 2; j++) {
            cars[j] = saved;
            cars[j].collision_info = &bodies[0];
            cars[j].car_master_actor = &actors[0][1];
            bodies[j] = body_saved;
            bodies[j].actor = &actors[0][0];
            memcpy(actors[j], actor_saved, sizeof(actor_saved));
            Fill((float*)volume[j], 0x40);
        }
        memcpy(volume[1], volume[0], sizeof(volume[0]));
        bodies[0].last_special_volume = bodies[1].last_special_volume = Next() % 3 ? (tSpecial_volume*)volume[0] : NULL;
        gCar_to_view = i % 8 == 1 ? &cars[0] : NULL;
        {
            tCar_spec car_out[2]; tPhysics_object body_out[2]; br_actor actor_out[2][3]; char volume_out[2][0x100];
            for (j = 0; j < 2; j++) {
                cars[0] = saved; cars[0].collision_info = &bodies[0]; cars[0].car_master_actor = &actors[0][1];
                bodies[0] = body_saved; bodies[0].actor = &actors[0][0]; bodies[0].last_special_volume = bodies[1].last_special_volume;
                memcpy(actors[0], actor_saved, sizeof(actor_saved));
                memcpy(volume[0], volume[1], sizeof(volume[0]));
                if (i % 8 == 1) gCar_to_view = &cars[0];
                gCamera = &actors[0][2];
                count = 0; dice = i * 7919u + 3;
                memset(calls, 0, sizeof(calls));
                if (j) MoveAndCollideCar(&cars[0], dt);
                else {
                    Ref_MoveAndCollideCar(&cars[0], dt);
                    memcpy(seen, calls, sizeof(calls)); seen_count = count;
                }
                car_out[j] = cars[0]; body_out[j] = bodies[0]; memcpy(actor_out[j], actors[0], sizeof(actors[0]));
                memcpy(volume_out[j], volume[0], sizeof(volume[0]));
            }
            if (seen_count != count) return 1;
            for (j = 0; j < 2048; j++) if (seen[j] != calls[j]) return 2;
            if (Differ(&car_out[0], &car_out[1], sizeof(tCar_spec))) return 3;
            if (Differ(&body_out[0], &body_out[1], sizeof(tPhysics_object))) return 4;
            if (Differ(actor_out[0], actor_out[1], sizeof(actor_out[0]))) return 5;
            if (Differ(volume_out[0], volume_out[1], sizeof(volume_out[0]))) return 13;
            cars[0] = car_out[0];
        }
        early += seen_count == 0;
        flying += saved.field_0x18c8 == 2 && seen_count;
        human += saved.driver >= 7 && saved.field_0x18c8 == 0 && seen_count;
        shifts += cars[0].gear != saved.gear;
        water += body_saved.water_d != 10000.0f && seen_count;
        spin += cars[0].revs != saved.revs;
        gravity += saved.field_0x18c8 && !body_saved.disable_move_rotate && seen_count;
    }
    return early < 500 ? 6 : flying < 500 ? 7 : human < 1000 ? 8 : shifts < 300 ? 9 : water < 1000 ? 10 : spin < 500 ? 11 : gravity < 500 ? 12 : 0;
}
