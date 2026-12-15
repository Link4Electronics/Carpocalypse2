/* FUN_004236a0 in sh4/ray.S against the C, bit for bit: sh sh4_run.sh
 * sh4_edges.c ../../src/carma2/common/sh4/ray.S FUN_004236a0 */
#include "sh4_test.h"

enum { kCollisionShapeType_Polyhedron = 1, kCollisionShapeType_Sphere = 4 };
typedef struct { float m[4][3]; } br_matrix34;
typedef struct { char pad[44]; struct { struct { br_matrix34 mat; } t; } t; } br_actor;
typedef struct {
    br_actor* actor; char pad0[16]; br_vector3 cmpos; char pad1[0x8c - 32]; br_matrix34 transform_matrix;
    char pad2[0x174 - 0xbc]; tU16 box_face_start, box_face_end;
} tPhysics_object;
typedef struct { struct { int type; } common; } tPhysics_shape;
typedef struct { char pad[80]; } tFace_ref;
typedef struct { tU8 index1, index2; } tPolyhedron_edge_indexes;
typedef struct { br_vector3 points[128]; int point_flags[64]; tU16 point_count, edge_count; tPolyhedron_edge_indexes* edges; } tCollision_shape_test_data;
_Static_assert(offsetof(tPhysics_object, box_face_start) == 0x174 && offsetof(tCollision_shape_test_data, edges) == 0x704, "layout");

const br_scalar gFLOAT_0058996c = 1.0f;
const br_scalar gFLOAT_00589978 = 0.0f;
const br_scalar gFLOAT_005899a8 = 2.384186e-07f;
const double gDouble_005899b0 = 1.0;
const br_scalar gFLOAT_005899b8 = 0.01f;
const br_scalar gFLOAT_005899bc = 0.05f;
tFace_ref gFace_list__car[300];

static unsigned calls[2048], count;
static void Note(unsigned x) { calls[count++ & 2047] = x; }
static void NoteData(const void* p, int words) { const unsigned* w = p; while (words--) Note(*w++); }
static unsigned dice;
static unsigned Roll(void) { dice = dice * 69069u + 1u; return dice >> 20; }
static float Small(void) { return ((int)(Roll() % 41) - 20) / 20.0f; }
void BrMatrix34ApplyP(br_vector3* d, br_vector3* p, br_matrix34* m) {
    int i;
    Note(1); NoteData(p, 3); NoteData(m, 12);
    for (i = 0; i < 3; i++) d->v[i] = p->v[i] * 0.5f + m->m[3][i];
}
void BrMatrix34TApplyV(br_vector3* d, br_vector3* p, br_matrix34* m) {
    int i;
    Note(2); NoteData(p, 3); NoteData(m, 12);
    for (i = 0; i < 3; i++) d->v[i] = p->v[i] * m->m[i][i] + m->m[0][i];
}
static int mode;
static br_vector3 center_seen;
tFace_ref* RayCastThruFaceList(br_vector3* pos, br_vector3* dir, br_vector3* n, br_scalar* t, br_vector3* hit, tFace_ref* faces, int c) {
    int i;
    Note(3); Note((unsigned)pos); NoteData(dir, 3); Note((unsigned)faces); Note(c);
    if (Roll() % 3 == 0) return NULL;
    *t = Small();
    for (i = 0; i < 3; i++) {
        n->v[i] = mode == 1 ? (i == 0 ? (int)(Roll() % 5) * 0.025f - 0.05f : 0.0f) : Small();
        hit->v[i] = mode == 1 ? 0.0f : Small();
    }
    if (mode == 2 && Roll() % 3 == 0) for (i = 0; i < 3; i++) hit->v[i] = center_seen.v[i];
    return &gFace_list__car[Roll() % 300];
}
int FUN_00422fe0(float* list, float* pos, float t, float* n, undefined4 u, int c, tPhysics_object* owner, int type, void* data, float* opt) {
    Note(4); Note((unsigned)list); NoteData(pos, 3); NoteData(&t, 1); NoteData(n, 3); Note(u); Note(c);
    Note((unsigned)owner); Note(type); Note((unsigned)data); Note((unsigned)opt);
    return c + 1 + (int)(Roll() % 2);
}

#include "sh4_edges_ref.h"

int FUN_004236a0(tPhysics_object*, tPhysics_shape*, void*, int, int, tCollision_shape_test_data*, void*, int*);

static tCollision_shape_test_data data;
static tPhysics_object object;

int main(void) {
    static br_actor actor;
    static tPolyhedron_edge_indexes edges[24];
    static tPhysics_shape shape;
    int i, j, k, added = 0, hit = 0, flagged = 0, sphere = 0, near = 0;

    object.actor = &actor;
    data.edges = edges;
    for (i = 0; i < 7000; i++) {
        static int start_flags[64], first_flags[64];
        static unsigned seen[2048];
        unsigned seen_count = 0;
        int result, first = 0, flag, first_flag = 0, start_count = Next() % 20;

        mode = i % 7 == 0 ? 1 : i % 11 == 0 ? 2 : 0;
        shape.common.type = i % 13 == 0 ? kCollisionShapeType_Sphere : kCollisionShapeType_Polyhedron;
        Fill(&object.transform_matrix.m[0][0], 12);
        Fill(&actor.t.t.mat.m[0][0], 12);
        Vectors(&object.cmpos, 1, i);
        if (mode == 1) {
            /* centre one along x from the hits, so the dot is the normal's x */
            for (j = 0; j < 3; j++) { object.cmpos.v[j] = j == 0 ? 2.0f : 0.0f; object.transform_matrix.m[3][j] = 0.0f; }
        }
        for (j = 0; j < 3; j++) center_seen.v[j] = object.cmpos.v[j] * 0.5f + object.transform_matrix.m[3][j];
        object.box_face_start = Next() % 100;
        object.box_face_end = object.box_face_start + Next() % 100;
        for (j = 0; j < 128; j++) for (k = 0; k < 3; k++) data.points[j].v[k] = ((int)(Next() % 201) - 100) / 50.0f;
        data.edge_count = i % 17 == 0 ? 0 : 1 + Next() % 24;
        for (j = 0; j < 24; j++) { edges[j].index1 = Next() % 64; edges[j].index2 = Next() % 64; }
        for (j = 0; j < 64; j++) start_flags[j] = Next() % 2 ? 0 : 7;
        k = Next();
        for (j = 0; j < 2; j++) {
            memcpy(data.point_flags, start_flags, sizeof(start_flags));
            count = 0;
            memset(calls, 0, sizeof(calls));
            dice = k;
            flag = 55;
            result = (j ? FUN_004236a0 : Ref_FUN_004236a0)(&object, &shape, &actor, start_count, 99, &data, NULL, &flag);
            if (!j) {
                first = result;
                first_flag = flag;
                memcpy(first_flags, data.point_flags, sizeof(first_flags));
                memcpy(seen, calls, sizeof(calls));
                seen_count = count;
            }
        }
        if (result != first || flag != first_flag) return 1;
        if (seen_count != count || Differ(seen, calls, sizeof(calls))) return 2;
        if (Differ(first_flags, data.point_flags, sizeof(first_flags))) return 3;
        added += first > start_count;
        hit += first_flag == 1;
        flagged += Differ(first_flags, start_flags, sizeof(first_flags));
        sphere += shape.common.type == kCollisionShapeType_Sphere;
        near += mode == 1 && first_flag == 1;
    }
    return added < 500 ? 4 : hit < 1000 ? 5 : flagged < 1000 ? 6 : sphere < 100 ? 7 : near < 100 ? 8 : 0;
}
