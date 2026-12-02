/* FUN_004c0430 in sh4/physics.S against the C, bit for bit: sh sh4_run.sh
 * sh4_factors.c ../../src/carma2/common/sh4/physics.S FUN_004c0430 */
#include "sh4_test.h"

typedef struct { float m[4][3]; } br_matrix34;
typedef struct br_actor { char pad[44]; struct { struct { br_matrix34 mat; } t; } t; } br_actor;
typedef struct tPhysics_object {
    br_actor* actor; float M; br_vector3 I; br_vector3 cmpos; char pad1[84];
    br_vector3 omega; char pad2[12]; br_matrix34 transform_matrix; char pad3[236];
    br_vector3 velocity_car_space; char pad4[43]; tU8 field_0x1df; char pad5[16];
} tPhysics_object;
typedef struct tCollision_contact {
    float impulse; tPhysics_object* object1; tPhysics_object* object2; int pad0; float field_0x10;
    br_vector3 r1, r2, normal, field_0x38; char pad[24]; int type;
} tCollision_contact;
_Static_assert(sizeof(tPhysics_object) == 0x1f0 && offsetof(tPhysics_object, transform_matrix) == 0x8c
    && offsetof(tPhysics_object, velocity_car_space) == 0x1a8 && offsetof(tPhysics_object, field_0x1df) == 0x1df
    && offsetof(tPhysics_object, omega) == 116 && offsetof(tPhysics_object, cmpos) == 20
    && offsetof(br_actor, t) == 44 && sizeof(tCollision_contact) == 96
    && offsetof(tCollision_contact, type) == 92 && offsetof(tCollision_contact, field_0x38) == 56
    && offsetof(tCollision_contact, normal) == 44 && offsetof(tCollision_contact, r2) == 32
    && offsetof(tCollision_contact, r1) == 20 && offsetof(tCollision_contact, field_0x10) == 16, "layout");

br_scalar gFLOAT_0058a768 = 0.0f;
const br_scalar gFLOAT_0058a7c8 = 25.0f, gFLOAT_0058a800 = 1.0f, gFLOAT_0058a804 = 0.1f;
const double gDOUBLE_0058a798 = 0.01, gDOUBLE_0058a7a0 = 0.001, gDOUBLE_0058a7d8 = -1.001, gDOUBLE_0058a7e0 = 25.0,
    gDOUBLE_0058a830 = 0.1, gDOUBLE_0058a838 = -0.1, gDOUBLE_0058a840 = 0.0099;

static unsigned calls[4096], count;
static void Note(unsigned x) { calls[count++ & 4095] = x; }
static void NoteData(const void* p, int words) { const unsigned* w = p; while (words--) Note(*w++); }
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
void DrMatrix34ApplyLPInverse(br_vector3* dest, const br_vector3* source, const br_matrix34* matrix) {
    br_vector3 relative;
    BrVector3Sub(&relative, source, (br_vector3*)matrix->m[3]);
    BrMatrix34TApplyV(dest, &relative, matrix);
}

#include "sh4_factors_ref.h"

int FUN_004c0430(float*, void*, int, int);

#define BODIES 5
#define MAXC 12
static tPhysics_object bodies[BODIES];
static br_actor actors[BODIES];
static tCollision_contact contacts[MAXC];
static tCollision_contact* list[MAXC];
static float factors[2][MAXC + 4];

int main(void) {
    static unsigned seen[4096];
    int i, j, k, ret0 = 0, ret1 = 0, small = 0, fixed = 0, spin = 0, soften = 0, lessened = 0, deep = 0, kind5 = 0;

    for (i = 0; i < 12000; i++) {
        int n = i % 29 == 0 ? 0 : 1 + Next() % MAXC, cap = n + Next() % 3, r0 = 0, r1 = 0;
        unsigned seen_count = 0;
        float scale = i % 5 == 0 ? 0.002f : i % 3 == 0 ? 0.05f : 1.0f;

        for (j = 0; j < BODIES; j++) {
            tPhysics_object* b = &bodies[j];
            Fill((float*)b, sizeof(*b) / 4);
            actors[j].t.t.mat = *(br_matrix34*)&b->cmpos;
            for (k = 0; k < 12; k++) (&actors[j].t.t.mat.m[0][0])[k] = Rnd();
            b->actor = &actors[j];
            b->field_0x1df = Next() % 3 != 0;
            Vectors(&b->omega, 1, i); Vectors(&b->velocity_car_space, 1, i);
            for (k = 0; k < 3; k++) { b->omega.v[k] *= scale; b->velocity_car_space.v[k] *= scale; }
        }
        for (j = 0; j < MAXC; j++) {
            tCollision_contact* c = &contacts[j];
            Fill((float*)c, 24);
            c->object1 = &bodies[Next() % BODIES];
            c->object2 = Next() % 3 == 0 ? NULL : &bodies[Next() % BODIES];
            c->type = Next() % 4 == 0 ? 11 : (int)(Next() % 8);
            if (i % 7 == 0 && Next() % 2) c->type = 5;
            c->impulse = (float)(Next() % 40) / 8.0f - (i % 4 == 0 ? 1.0f : 0.0f);
            c->field_0x10 = (int)Next() % 3 == 0 ? Rnd() : (Next() % 2 ? 0.0f : 0.1f * (Next() % 9));
            list[j] = c;
            if (c->type == 11 && i % 2) { c->impulse = 0.001f + (float)(Next() % 3) * 0.0004f; c->object2 = NULL; }
            if (c->type == 11 && i % 6 == 1) { c->object1->omega.v[0] = c->object1->omega.v[1] = c->object1->omega.v[2] = 0; c->normal.v[0] = 0; }
        }
        gFLOAT_0058a768 = i % 11 == 0 ? 0.5f : i % 13 == 0 ? -1.0f : 0.0f;
        for (j = 0; j < 2; j++) {
            count = 0;
            memset(calls, 0, sizeof(calls));
            for (k = 0; k < MAXC + 4; k++) factors[j][k] = 1234.0f;
            if (j) r1 = FUN_004c0430(factors[1], list, cap, n);
            else {
                r0 = Ref_FUN_004c0430(factors[0], list, cap, n);
                memcpy(seen, calls, sizeof(calls));
                seen_count = count;
            }
        }
        if (r0 != r1) return 1;
        if (seen_count != count || Differ(seen, calls, sizeof(calls))) return 2;
        if (Differ(factors[0], factors[1], sizeof(factors[0]))) return 3;
        ret0 += !r0; ret1 += r0;
        for (j = 0; j < n; j++) {
            small += factors[0][j] == 0.001f;
            fixed += factors[0][j] == 0.05f;
            spin += list[j]->type == 11;
            kind5 += list[j]->type == 5;
            soften += list[j]->impulse > 1.0f;
            lessened += list[j]->object1->field_0x1df && (!list[j]->object2 || list[j]->object2->field_0x1df);
            deep += list[j]->field_0x10 > gFLOAT_0058a768;
        }
    }
    return ret0 < 500 ? 4 : ret1 < 500 ? 5 : small < 200 ? 6 : fixed < 100 ? 7 : spin < 500 ? 8 : kind5 < 50 ? 9
        : soften < 500 ? 10 : lessened < 500 ? 11 : deep < 500 ? 12 : 0;
}
