/* FUN_004becf0 in sh4/physics.S against the C, bit for bit: sh sh4_run.sh
 * sh4_jointimp.c ../../src/carma2/common/sh4/physics.S FUN_004becf0 */
#include "sh4_test.h"

#define C2_HOOK_FASTCALL
typedef struct { float m[4][3]; } br_matrix34;
typedef struct tPhysics_joint {
    int type; float friction; br_vector3 field_0x08, field_0x14, hinge_axis2, hinge_axis3, hinge_axis, parent_bone_axis;
} tPhysics_joint;
typedef struct tPhysics_object tPhysics_object;
struct tPhysics_object {
    int pad0; float M; br_vector3 I; br_vector3 cmpos; char pad1[0x8c - 32];
    br_matrix34 transform_matrix; char pad2[0x188 - 0x8c - 48];
    tPhysics_joint* physics_joint1; char pad3[0x1e4 - 0x18c];
    int field_0x1e4; char pad4[0x230 - 0x1e8];
    tPhysics_object* field_0x230; char pad5[16];
};
_Static_assert(offsetof(tPhysics_object, cmpos) == 20 && offsetof(tPhysics_object, transform_matrix) == 0x8c
    && offsetof(tPhysics_object, physics_joint1) == 0x188 && offsetof(tPhysics_object, field_0x1e4) == 0x1e4
    && offsetof(tPhysics_object, field_0x230) == 0x230 && offsetof(tPhysics_joint, hinge_axis) == 56
    && offsetof(tPhysics_joint, parent_bone_axis) == 68 && offsetof(tPhysics_joint, field_0x14) == 20, "layout");

static unsigned calls[4096], count;
static void Note(unsigned x) { calls[count++ & 4095] = x; }
static void NoteData(const void* p, int words) { const unsigned* w = p; while (words--) Note(*w++); }
void BrMatrix34ApplyV(br_vector3* d, const br_vector3* a, const br_matrix34* m) {
    int i;
    Note(1); NoteData(a, 3); Note((unsigned)m);
    for (i = 0; i < 3; i++) d->v[i] = a->v[i] * 0.75f - m->m[i][(i + 1) % 3] * 0.5f;
}
void BrMatrix34TApplyV(br_vector3* d, const br_vector3* a, const br_matrix34* m) {
    int i;
    Note(2); NoteData(a, 3); Note((unsigned)m);
    for (i = 0; i < 3; i++) d->v[i] = a->v[i] * 0.625f + m->m[(i + 2) % 3][i] * 0.5f;
}

#include "sh4_jointimp_ref.h"

tPhysics_object* FUN_004becf0(br_vector3*, br_vector3*, br_vector3*, br_vector3*, tPhysics_object*);

#define BODIES 3
typedef struct { int pad; tPhysics_object* partner; br_matrix34 m; } Link;
static tPhysics_object bodies[BODIES];
static tPhysics_joint joints[BODIES];
static Link links[BODIES];

int main(void) {
    static unsigned seen[4096];
    int i, j, k, same = 0, other = 0;

    for (i = 0; i < 12000; i++) {
        br_vector3 d0[4], d1[4], start[4];
        tPhysics_object *r0, *r1, *obj;
        unsigned seen_count = 0;
        float scale = i % 3 == 0 ? 0.01f : 1.0f;

        for (j = 0; j < BODIES; j++) {
            Fill((float*)&bodies[j], sizeof(bodies[j]) / 4);
            Fill((float*)&joints[j], sizeof(joints[j]) / 4);
            Fill((float*)&links[j], sizeof(links[j]) / 4);
            bodies[j].physics_joint1 = &joints[j];
            bodies[j].field_0x1e4 = (int)&links[j];
            links[j].partner = &bodies[(j + 1) % BODIES];
            bodies[j].field_0x230 = &bodies[(j + 2) % BODIES];
        }
        obj = &bodies[0];
        if (i % 2) obj->field_0x230 = links[0].partner;
        if (i % 7 == 3) obj->field_0x230 = NULL;
        Vectors(start, 4, i);
        for (j = 0; j < 4; j++) for (k = 0; k < 3; k++) start[j].v[k] *= scale;
        for (j = 0; j < 2; j++) {
            count = 0;
            memset(calls, 0, sizeof(calls));
            memcpy(j ? d1 : d0, start, sizeof(start));
            if (j) r1 = FUN_004becf0(&d1[0], &d1[1], &d1[2], &d1[3], obj);
            else {
                r0 = Ref_FUN_004becf0(&d0[0], &d0[1], &d0[2], &d0[3], obj);
                memcpy(seen, calls, sizeof(calls));
                seen_count = count;
            }
        }
        if (r0 != r1) return 1;
        if (seen_count != count || Differ(seen, calls, sizeof(calls))) return 2;
        if (Differ(d0, d1, sizeof(d0))) return 3;
        if (obj->field_0x230 == links[0].partner) same++; else other++;
    }
    return same < 3000 ? 4 : other < 3000 ? 5 : 0;
}
