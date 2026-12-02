/* ApplyNonCarTumble in sh4/car.S against the C, bit for bit: sh sh4_run.sh
 * sh4_tumble.c ../../src/carma2/common/sh4/car.S ApplyNonCarTumble */
#include "sh4_test.h"

#define BR_LENGTH3(a, b, c) ((br_scalar)sqrt((a) * (a) + (b) * (b) + (c) * (c)))
#define BR_SCALAR_EPSILON 1.192092896e-7f
typedef struct { float m[4][3]; } br_matrix34;
typedef struct { char pad[44]; struct { struct { br_matrix34 mat; } t; } t; } br_actor;
typedef struct { br_vector3 min, max; } br_bounds3;
typedef struct { char pad[0x34]; br_vector3 normal; char pad2[80 - 0x34 - 12]; } tFace_ref;
typedef struct {
    br_actor* actor; br_scalar M; br_vector3 I; char pad0[16]; br_bounds3 bb1; char pad1[56]; br_vector3 omega;
    char pad2[0xec - 128]; tU8 disable_move_rotate; char pad3[0x174 - 0xed]; tU16 box_face_start;
    char pad4[0x1dd - 0x176]; tU8 collision_flag;
} tPhysics_object;
_Static_assert(offsetof(tPhysics_object, bb1) == 36 && offsetof(tPhysics_object, omega) == 116
        && offsetof(tPhysics_object, disable_move_rotate) == 0xec && offsetof(tPhysics_object, box_face_start) == 0x174
        && offsetof(tPhysics_object, collision_flag) == 0x1dd && sizeof(tFace_ref) == 80, "layout");

tFace_ref gFace_list__car[300];
double gZero = 1.0;

/* both sides call these, so any version of them will do */
__attribute__((noinline)) void DRVector3SafeCross(br_vector3* d, const br_vector3* a, const br_vector3* b) {
    br_vector3 r;
    BrVector3Cross(&r, a, b);
    *d = r;
}
__attribute__((noinline)) void BrMatrix34TApplyV(br_vector3* d, const br_vector3* v, const br_matrix34* m) {
    int i;
    for (i = 0; i < 3; i++) d->v[i] = v->v[0] * m->m[i][0] + v->v[1] * m->m[i][1] + v->v[2] * m->m[i][2];
}

#include "sh4_tumble_ref.h"

void ApplyNonCarTumble(tPhysics_object*, br_vector3*, br_scalar, br_scalar);

static tPhysics_object obj[2];
static br_actor actor;

int main(void) {
    int i, k, changed = 0, clamped = 0;

    for (i = 0; i < 60000; i++) {
        br_vector3 v;
        float factor, threshold, small = i % 3 == 0 ? 0.01f : 1.0f;
        int face = Next() % 300;

        Vectors(&v, 1, i);
        Fill(&actor.t.t.mat.m[0][0], 12);
        for (k = 0; k < 12; k++) (&actor.t.t.mat.m[0][0])[k] *= 0.125f;
        Fill(gFace_list__car[face].normal.v, 3);
        if (i % 11 == 0) gFace_list__car[face].normal = v; /* parallel: no cross */
        obj[0].actor = &actor;
        obj[0].M = Rnd() + 9.0f;
        for (k = 0; k < 3; k++) {
            obj[0].I.v[k] = Rnd() + 9.0f;
            obj[0].bb1.min.v[k] = Rnd() * small;
            obj[0].bb1.max.v[k] = Rnd() * small;
            obj[0].omega.v[k] = Rnd() * (i % 5 == 0 ? 4.0f : 0.1f);
        }
        obj[0].disable_move_rotate = Next() % 2;
        obj[0].collision_flag = Next() % 2;
        obj[0].box_face_start = face;
        factor = Rnd() * small;
        threshold = Next() % 4 ? Rnd() * 0.25f : Rnd() * 4;
        obj[1] = obj[0];
        Ref_ApplyNonCarTumble(&obj[0], &v, factor, threshold);
        ApplyNonCarTumble(&obj[1], &v, factor, threshold);
        if (Differ(&obj[0], &obj[1], sizeof(obj[0]))) return 1;
    }
    return 0;
}
