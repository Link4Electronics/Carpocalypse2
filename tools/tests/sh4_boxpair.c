/* FUN_00427870 in sh4/ray.S against the C, bit for bit: sh sh4_run.sh
 * sh4_boxpair.c ../../src/carma2/common/sh4/ray.S FUN_00427870 */
#include "sh4_test.h"

#define C2_HOOK_FASTCALL
typedef struct { float m[4][3]; } br_matrix34;
typedef struct { br_vector3 min, max; } br_bounds3;
typedef union { struct { int type; br_bounds3 bb; char pad[36]; } common; } tPhysics_shape;
typedef struct tPhysics_object tPhysics_object;
struct tPhysics_object {
    void* actor; float M; br_vector3 I, cmpos; tPhysics_shape* shape; br_bounds3 bb1; char pad0[0x8c - 60];
    br_matrix34 transform_matrix; char pad1[0x19c - 0x8c - 48];
    int flags; char pad2[0x228 - 0x1a0];
    tPhysics_object* parent; char pad3[24];
};
_Static_assert(offsetof(tPhysics_object, bb1) == 36 && offsetof(tPhysics_object, transform_matrix) == 0x8c
    && offsetof(tPhysics_object, flags) == 0x19c && offsetof(tPhysics_object, parent) == 0x228
    && offsetof(tPhysics_shape, common.bb) == 4, "layout");

const float gFLOAT_00589a10 = 0.005f, gFLOAT_00589a14 = -0.005f, gFLOAT_00589a1c = 0.5f;
const br_scalar gFLOAT_005899a8 = 2.384186e-07f;
const double gDouble_005899b0 = 1.0;

static unsigned calls[4096], count;
static void Note(unsigned x) { calls[count++ & 4095] = x; }
static void NoteData(const void* p, int words) { const unsigned* w = p; while (words--) Note(*w++); }
static unsigned dice;
static unsigned Roll(void) { dice = dice * 69069u + 1u; return dice >> 20; }
static int collisions, counts[2], tails;

void BrMatrix34ApplyP(br_vector3* d, const br_vector3* a, const br_matrix34* m) {
    int i;
    Note(1); NoteData(a, 3); Note((unsigned)m);
    for (i = 0; i < 3; i++) d->v[i] = a->v[i] * 0.5f + m->m[3][i] + m->m[i][i] * 0.25f;
}
void BrMatrix34ApplyV(br_vector3* d, const br_vector3* a, const br_matrix34* m) {
    int i;
    Note(2); NoteData(a, 3); Note((unsigned)m);
    for (i = 0; i < 3; i++) d->v[i] = a->v[i] * 0.75f - m->m[i][(i + 1) % 3] * 0.5f;
}
void BrMatrix34TApplyV(br_vector3* d, const br_vector3* a, const br_matrix34* m) {
    int i;
    Note(3); NoteData(a, 3); Note((unsigned)m);
    for (i = 0; i < 3; i++) d->v[i] = a->v[i] * 0.625f + m->m[(i + 2) % 3][i] * 0.5f;
}
static void NoteCodes(const tU8* c, int n) { int i; for (i = 0; i < n; i++) Note(c[i]); }
static int countA, countB;
static tPhysics_object *bodyA, *bodyB;
int FUN_00427fd0(tPhysics_object* o1, tPhysics_object* o2, tPhysics_shape* s1, tPhysics_shape* s2, int v, float* recs,
    int n, undefined4 arg, const tU8* codes, int* collided, float* normal) {
    Note(4); Note((unsigned)o1); Note((unsigned)o2); Note((unsigned)s1); Note((unsigned)s2); Note(v); Note((unsigned)recs);
    Note(n); Note(arg); NoteCodes(codes, o1 == bodyA ? countA : countB); NoteData(normal, 3);
    if (Roll() % 3 == 0) *collided = 1;
    return n + Roll() % 3;
}
int FUN_00428530(tPhysics_object* o1, tPhysics_object* o2, tPhysics_shape* s1, tPhysics_shape* s2, float t, int n,
    float* recs, int count_in, undefined4 arg, tU8* codes) {
    Note(5); Note((unsigned)o1); Note((unsigned)o2); Note((unsigned)s1); Note((unsigned)s2); NoteData(&t, 1); Note(n);
    Note((unsigned)recs); Note(count_in); Note(arg); NoteCodes(codes, n);
    return count_in + Roll() % 3;
}
int FUN_004287a0(tPhysics_object* o1, tPhysics_object* o2, tPhysics_shape* s1, tPhysics_shape* s2, const br_vector3* v1,
    const br_vector3* v2, void* recs, int n, undefined4 arg, const tU8* c1, const tU8* c2) {
    tails++; Note(6); Note((unsigned)o1); Note((unsigned)o2); Note((unsigned)s1); Note((unsigned)s2); Note((unsigned)v1);
    Note((unsigned)v2); Note((unsigned)recs); Note(n); Note(arg);
    NoteCodes(c1, o1 == bodyA ? countA : countB); NoteCodes(c2, o2 == bodyA ? countA : countB);
    return n * 7 + Roll() % 5;
}

#include "sh4_boxpair_ref.h"

int FUN_00427870(tPhysics_object*, tPhysics_object*, tPhysics_shape*, tPhysics_shape*, const br_vector3*,
    const br_vector3*, int, int, void*, int, undefined4);

#define NV 12
static tPhysics_object bodies[3], saved[3];
static tPhysics_shape shapes[2];
static br_vector3 verts1[NV * 2], verts2[NV * 2];
static float records[16][24];

int main(void) {
    static unsigned seen[4096];
    int i, j, k, early = 0, flagged = 0, hit = 0, parents = 0, both = 0, swapped = 0, one = 0, tail = 0;

    bodyA = &bodies[0]; bodyB = &bodies[1];
    for (i = 0; i < 15000; i++) {
        int ret[2], flags_after[2][2], rec_count = Next() % 4;
        unsigned seen_count = 0;
        float reach = i % 4 == 0 ? 3.0f : 6.0f;

        for (j = 0; j < 3; j++) Fill((float*)&bodies[j], sizeof(bodies[j]) / 4);
        for (j = 0; j < 2; j++) {
            shapes[j].common.type = 1 + Next() % 3;
            for (k = 0; k < 3; k++) {
                shapes[j].common.bb.min.v[k] = -1.0f - (float)(Next() % 8) / 4.0f;
                shapes[j].common.bb.max.v[k] = 1.0f + (float)(Next() % 8) / 4.0f;
            }
            bodies[j].shape = &shapes[j];
            bodies[j].flags = (Next() % 3 ? 0x100 : 0) | (Next() % 2 ? 0x200 : 0) | (Next() % 5);
            bodies[j].parent = Next() % 3 == 0 ? &bodies[2] : Next() % 2 ? &bodies[j] : NULL;
        }
        if (i % 5 == 0) bodies[1].parent = bodies[0].parent;
        for (j = 0; j < 4; j++) bodies[0].bb1.min.v[j % 3] = -(float)(Next() % 5), bodies[1].bb1.max.v[j % 3] = (float)(Next() % 5);
        countA = 1 + Next() % NV; countB = 1 + Next() % NV;
        if (i % 6 == 0) { countA = 1 + Next() % 2; countB = 1 + Next() % 2; }
        for (j = 0; j < NV * 2; j++) for (k = 0; k < 3; k++) {
            verts1[j].v[k] = ((int)(Next() % 4097) - 2048) / 2048.0f * reach;
            verts2[j].v[k] = ((int)(Next() % 4097) - 2048) / 2048.0f * reach;
        }
        for (j = 0; j < 16; j++) {
            Fill(records[j], 24);
            *(tPhysics_object**)&records[j][1] = Next() % 2 ? &bodies[0] : &bodies[1];
        }
        memcpy(saved, bodies, sizeof(bodies));
        for (j = 0; j < 2; j++) {
            count = 0;
            dice = i * 7919u + 13;
            memset(calls, 0, sizeof(calls));
            memcpy(bodies, saved, sizeof(bodies));
            if (j) ret[1] = FUN_00427870(&bodies[0], &bodies[1], &shapes[0], &shapes[1], verts1, verts2, countA, countB, records, rec_count, 0x5a5a);
            else {
                ret[0] = Ref_FUN_00427870(&bodies[0], &bodies[1], &shapes[0], &shapes[1], verts1, verts2, countA, countB, records, rec_count, 0x5a5a);
                memcpy(seen, calls, sizeof(calls));
                seen_count = count;
            }
            flags_after[j][0] = bodies[0].flags; flags_after[j][1] = bodies[1].flags;
        }
        if (ret[0] != ret[1]) return 1;
        if (seen_count != count || Differ(seen, calls, sizeof(calls))) return 2;
        if (Differ(flags_after[0], flags_after[1], sizeof(flags_after[0]))) return 3;
        early += seen_count == 0;
        flagged += flags_after[0][0] != (saved[0].flags);
        hit += seen_count && calls[0] == 1;
        both += seen_count > 60;
        parents += ret[0] == rec_count && seen_count > 0;
        swapped += seen_count && calls[seen_count - 1] != 0 && ret[0] >= rec_count * 7;
        one += (saved[0].flags | saved[1].flags) & 0x100 ? 1 : 0;
    }
    return early < 500 ? 4 : flagged < 300 ? 5 : hit < 500 ? 6 : both < 100 ? 7 : parents < 100 ? 8 : tails < 600 ? 9 : 0;
}
