/* FinishCars in sh4/car.S against the C, bit for bit: sh sh4_run.sh
 * sh4_finish.c ../../src/carma2/common/sh4/car.S FinishCars */
#include "sh4_test.h"

#define BR_LENGTH2(a, b) sqrtf((a) * (a) + (b) * (b))
#define BrVector3Negate(d, a) do { (d)->v[0] = -(a)->v[0]; (d)->v[1] = -(a)->v[1]; (d)->v[2] = -(a)->v[2]; } while (0)
#define BrVector3Accumulate(d, s) BrVector3Add(d, d, s)
#define BrVector3Normalise(d, a) do { \
    float l_ = sqrtf(BrVector3LengthSquared(a)); \
    if (l_ > 2.3841858e-7f) { float s_ = 1.0f / l_; BrVector3Scale(d, a, s_); } \
    else { (d)->v[0] = 1.0f; (d)->v[1] = 0.0f; (d)->v[2] = 0.0f; } } while (0)

typedef struct { float m[4][3]; } br_matrix34;
typedef struct { char pad0[0x2c]; struct { struct { br_matrix34 mat; } t; } t; } br_actor;
typedef struct {
    br_actor* actor; char pad0[16]; br_vector3 cmpos; char pad1[104 - 32]; br_vector3 v;
    char pad2[0x8c - 116]; br_matrix34 transform_matrix; char pad3[0xec - 0xbc]; tU8 disable_move_rotate;
} tPhysics_object;
typedef struct {
    int pad[2]; tPhysics_object* collision_info; tU32 driver; br_actor* car_master_actor; char pad0[76 - 20];
    br_vector3 pos; char pad1[112 - 88]; br_vector3 direction; float speed; char pad2[0x4a4 - 128]; float speedo_speed;
    char pad3[0x1218 - 0x4a8]; float susp_height[2]; char pad4[0x1264 - 0x1220]; float oldd[4]; int material_index[4];
} tCar_spec;
struct { char pad[0xf28]; struct { int smoke_type; int pad[9]; } material_modifiers[12]; } gCurrent_race;
_Static_assert(offsetof(tCar_spec, material_index) == 0x1274 && offsetof(tPhysics_object, disable_move_rotate) == 0xec, "layout");

int gCar_flying, gNum_cars_and_non_cars;
tCar_spec* gCar_to_view;
tCar_spec* gActive_car_list[4];
tU32 gPHIL_last_physics_tick;
br_vector3 gCar_to_view_original_v;

static unsigned calls[64], count;
static void Note(unsigned x) { calls[count++ & 63] = x; }

void BrMatrix34Copy(br_matrix34* d, br_matrix34* s) { Note((unsigned)d); Note((unsigned)s); *d = *s; }
void BrMatrix34ApplyP(br_vector3* d, br_vector3* p, br_matrix34* m) {
    int i;
    Note((unsigned)d);
    for (i = 0; i < 3; i++) d->v[i] = p->v[0] * m->m[0][i] + p->v[1] * m->m[1][i] + m->m[3][i];
}
void BrMatrix34ApplyV(br_vector3* d, br_vector3* p, br_matrix34* m) {
    int i;
    Note((unsigned)d);
    for (i = 0; i < 3; i++) d->v[i] = p->v[0] * m->m[0][i] + p->v[1] * m->m[1][i] + p->v[2] * m->m[2][i];
}
void BrVector3SetFloat(br_vector3* d, float x, float y, float z) { Note((unsigned)-1); d->v[0] = x; d->v[1] = y; d->v[2] = z; }
void CalcGraphicalWheelStuff(tCar_spec* c) { Note((unsigned)c); }
void GenerateContinuousSmoke(tCar_spec* c, int wheel, tU32 time) { Note((unsigned)c); Note(wheel); Note(time); }

#include "sh4_finish_ref.h"

void FinishCars(tU32, tU32);

static tCar_spec cars[3];
static tPhysics_object infos[3];
static br_actor actors[3];

typedef struct { tCar_spec cars[3]; tPhysics_object infos[3]; br_actor actors[3]; } tState;

static void Copy(tState* s, int back) {
    memcpy(back ? (void*)cars : (void*)s->cars, back ? (void*)s->cars : (void*)cars, sizeof(cars));
    memcpy(back ? (void*)infos : (void*)s->infos, back ? (void*)s->infos : (void*)infos, sizeof(infos));
    memcpy(back ? (void*)actors : (void*)s->actors, back ? (void*)s->actors : (void*)actors, sizeof(actors));
}

int main(void) {
    int i, j, k, smoked = 0, viewed = 0;
    for (i = 0; i < 2500; i++) {
        static tState start, first;
        unsigned seen[64], seen_count = 0;
        tU32 last, time = Next();

        for (j = 0; j < 3; j++) {
            tCar_spec* c = &cars[j];
            float speeds[4] = { 0.0f, 0.00005f, 0.0001f, 1.0f };
            int mode = Next() % 5;
            c->collision_info = &infos[j];
            c->car_master_actor = &actors[j];
            infos[j].actor = &actors[(j + 1) % 3];
            c->driver = Next() % 9;
            Fill(&actors[j].t.t.mat.m[0][0], 12);
            Fill(&infos[j].transform_matrix.m[0][0], 12);
            Vectors(&infos[j].cmpos, 1, i);
            Vectors(&infos[j].v, 1, i + j);
            if (mode < 2) {
                float tiny = mode ? 0.00003f : 0.0f;
                for (k = 0; k < 3; k++) infos[j].v.v[k] = ((int)(Next() % 9) - 4) * tiny;
            } else if (mode == 2) {
                for (k = 0; k < 3; k++) infos[j].v.v[k] = ((int)(Next() % 2001) - 1000) * 0.0002f;
            }
            infos[j].disable_move_rotate = Next() % 5 == 0;
            Vectors(&c->direction, 1, i + j);
            c->speed = speeds[Next() % 4];
            c->speedo_speed = Rnd();
            for (k = 0; k < 2; k++) c->susp_height[k] = Rnd();
            for (k = 0; k < 4; k++) {
                c->oldd[k] = Next() % 4 ? Rnd() : c->susp_height[k / 2];
                c->material_index[k] = Next() % 12;
            }
        }
        for (k = 0; k < 12; k++) gCurrent_race.material_modifiers[k].smoke_type = (int)(Next() % 5) - 1;
        for (j = 0; j < 3; j++) gActive_car_list[j] = &cars[(j + i) % 3];
        gNum_cars_and_non_cars = Next() % 4;
        gCar_to_view = &cars[Next() % 3];
        gCar_flying = Next() % 4 == 0;
        Vectors(&gCar_to_view_original_v, 1, i);
        last = Next();
        gPHIL_last_physics_tick = i % 4 == 0 ? last - Next() % 50 : last + (i % 9 == 0 ? 0x80000000u + Next() : Next() % 200);
        if (i % 6 == 0) {
            for (k = 0; k < 3; k++) { gCar_to_view_original_v.v[k] = 0.0f; gCar_to_view->collision_info->v.v[k] = 0.0f; }
            gCar_to_view->speed = 1.0f;
            gNum_cars_and_non_cars = 0;
        }
        Copy(&start, 0);
        for (k = 0; k < 2; k++) {
            Copy(&start, 1);
            count = 0;
            for (j = 0; j < 64; j++) calls[j] = 0;
            (k ? FinishCars : Ref_FinishCars)(last, time);
            if (!k) {
                for (j = 0; j < 64; j++) seen[j] = calls[j];
                seen_count = count;
                Copy(&first, 0);
            }
        }
        if (seen_count != count || Differ(seen, calls, sizeof(calls))) return 1;
        if (Differ(first.cars, cars, sizeof(cars))) return 2;
        if (Differ(first.infos, infos, sizeof(infos))) return 3;
        if (Differ(first.actors, actors, sizeof(actors))) return 4;
        smoked += count > 8;
        viewed += gPHIL_last_physics_tick > last && gCar_to_view->speed > 0.0001f;
    }
    return smoked < 100 || viewed < 100 ? 5 : 0;
}
