/* FUN_00434320 in sh4/geom.S against the C, bit for bit: sh sh4_run.sh
 * sh4_flapa.c ../../src/carma2/common/sh4/geom.S FUN_00434320 */
#include "sh4_test.h"

typedef signed short tS16;
typedef unsigned int uintptr_t_;
typedef tU16 br_angle;
typedef struct { float m[4][3]; } br_matrix34;
typedef struct { br_vector3 p; char pad[16]; } br_vertex;
typedef struct { char pad0[8]; br_vertex* vertices; int pad1; tU16 nvertices; char pad2[40 - 18]; void* user; } br_model;
typedef struct br_actor br_actor;
struct br_actor { char pad0[12]; br_actor* parent; char pad1[44 - 16]; struct { struct { br_matrix34 mat; } t; } t; char pad2[96 - 92]; void* user; };
typedef struct {
    tU8 field_0x0, pad0; tU16 field_0x2, field_0x4, field_0x6, field_0x8, hinge0, field_0xc, hinge1, hinge2, field_0x12;
    tU8 pad1; tU8 field_0x15; tU8 pad2[10]; tU8 kev_o_flap;
} tCar_crush_flap_data;
typedef struct { char pad[48]; tCar_crush_flap_data* flap_data; } tCar_crush_buffer_entry;
typedef struct { br_model* models[2]; tCar_crush_buffer_entry* crush_data; } tUser_crush_data;
typedef struct { tU16 p[3]; tU8 flags, field_0x7; tS16 limit_number; } tModel_detail_vertex_data;
typedef struct { int pad; tModel_detail_vertex_data* field_0x4; } tUser_detail_level_model;
_Static_assert(sizeof(br_vertex) == 28 && sizeof(tModel_detail_vertex_data) == 10 && offsetof(br_actor, user) == 96
        && offsetof(tCar_crush_flap_data, kev_o_flap) == 32 && offsetof(tCar_crush_flap_data, field_0x15) == 21
        && offsetof(tCar_crush_flap_data, field_0x12) == 18 && offsetof(tUser_crush_data, crush_data) == 8, "layout");

float gFLOAT_00589a5c = 2.3841858e-7f;
double gDOUBLE_00589a60 = 1.0;
br_scalar gCrushZero = 0.0f;
const double gDOUBLE_00589ad0 = 10430.378350470453;

static unsigned calls[1024], count;
static void Note(unsigned x) { calls[count++ & 1023] = x; }
static void NoteData(const void* p, int words) { const unsigned* w = p; while (words--) Note(*w++); }
float StubAtan2(float y, float x) __asm__("_atan2");
float StubAtan2(float y, float x) { Note(1); NoteData(&y, 1); NoteData(&x, 1); return y * 0.37f - x * 0.21f; }
#define atan2(a, b) StubAtan2(a, b)
void DrMatrix34ApplyLPInverse(br_vector3* d, br_vector3* a, br_matrix34* m) {
    Note(2); Note((unsigned)a); Note((unsigned)m);
    d->v[0] = a->v[0] + m->m[0][0]; d->v[1] = a->v[1] * 0.5f; d->v[2] = a->v[2] - m->m[1][1];
}
void PipeSingleFlap(unsigned actor, br_angle a) { Note(3); Note(actor); Note(a); }
void BrMatrix34Translate(br_matrix34* m, float x, float y, float z) {
    Note(4); Note((unsigned)m); NoteData(&x, 1); NoteData(&y, 1); NoteData(&z, 1);
    m->m[3][0] = x; m->m[3][1] = y; m->m[3][2] = z;
}
void BrMatrix34PostRotate(br_matrix34* m, br_angle a, br_vector3* v) { Note(5); Note((unsigned)m); Note(a); NoteData(v, 3); }
void BrMatrix34PostTranslate(br_matrix34* m, float x, float y, float z) {
    Note(6); Note((unsigned)m); NoteData(&x, 1); NoteData(&y, 1); NoteData(&z, 1);
}
#define uintptr_t unsigned

#include "sh4_flapa_ref.h"

int FUN_00434320(br_actor*, int);

#define VERTS 12
static br_actor actor, parent;
static tCar_crush_flap_data flap;
static br_vertex vertices[VERTS], parent_vertices[VERTS];

int main(void) {
    static tModel_detail_vertex_data details[VERTS];
    static tUser_detail_level_model level = { 0, details };
    static br_model model, parent_model, null_model;
    static tCar_crush_buffer_entry entry = { { 0 }, &flap };
    static tUser_crush_data user, parent_user;
    int i, j, k, ran = 0, piped_low = 0, piped_high = 0, swept = 0, zero_dot = 0, degenerate = 0;

    (void)null_model;
    model.vertices = vertices;
    parent_model.vertices = parent_vertices;
    parent_user.models[0] = &parent_model;
    parent.user = &parent_user;
    for (i = 0; i < 12000; i++) {
        static struct { br_actor actor; tCar_crush_flap_data flap; } start, first;
        static unsigned seen[1024];
        unsigned seen_count = 0;
        int gate = Next() % 40;

        actor.parent = &parent;
        actor.user = gate == 0 ? NULL : &user;
        user.crush_data = gate == 1 ? NULL : &entry;
        entry.flap_data = gate == 2 ? NULL : &flap;
        flap.kev_o_flap = gate == 3;
        flap.field_0x0 = gate == 4 ? 0 : 1 + Next() % 200;
        flap.field_0x15 = gate == 5 ? 0 : 1 + Next() % 200;
        user.models[0] = gate == 6 ? NULL : &model;
        model.user = gate == 7 ? NULL : &level;
        level.field_0x4 = gate == 8 ? NULL : details;
        model.nvertices = i % 17 == 0 ? 0 : 1 + Next() % VERTS;
        for (j = 0; j < VERTS; j++) {
            Vectors(&vertices[j].p, 1, i);
            Vectors(&parent_vertices[j].p, 1, i);
            details[j].flags = Next() % 8;
        }
        flap.hinge0 = Next() % VERTS;
        flap.hinge1 = Next() % VERTS;
        flap.hinge2 = Next() % VERTS;
        flap.field_0xc = Next() % VERTS;
        flap.field_0x12 = Next() % VERTS;
        flap.field_0x2 = Next();
        flap.field_0x4 = Next();
        flap.field_0x6 = Next();
        flap.field_0x8 = Next();
        Fill(&actor.t.t.mat.m[0][0], 12);
        if (i % 11 == 0) vertices[flap.hinge1] = vertices[flap.hinge0];
        if (i % 13 == 0) vertices[flap.hinge2] = vertices[flap.hinge0];
        gCrushZero = i % 19 == 0 ? 1.0e9f : 0.0f;
        gDOUBLE_00589a60 = i % 23 == 0 ? 0.5f : 1.0f;
        start.actor = actor;
        start.flap = flap;
        for (k = 0; k < 2; k++) {
            int result;
            actor = start.actor;
            flap = start.flap;
            count = 0;
            memset(calls, 0, sizeof(calls));
            result = (k ? FUN_00434320 : Ref_FUN_00434320)(&actor, i);
            if (result != 0) return 1;
            if (!k) {
                first.actor = actor;
                first.flap = flap;
                memcpy(seen, calls, sizeof(calls));
                seen_count = count;
            }
        }
        if (seen_count != count || Differ(seen, calls, sizeof(calls))) return 2;
        if (Differ(&first.actor, &actor, sizeof(actor)) || Differ(&first.flap, &flap, sizeof(flap))) return 3;
        ran += seen_count > 0;
        piped_low += first.flap.field_0x4 == first.flap.field_0x2;
        piped_high += first.flap.field_0x4 == first.flap.field_0x6;
        swept += seen_count > 28;
        degenerate += gate > 8 && (i % 11 == 0 || i % 13 == 0);
        zero_dot += i % 19 == 0 && gate > 8;
    }
    return ran < 5000 ? 4 : piped_low < 300 ? 5 : piped_high < 300 ? 6 : swept < 1000 ? 7 : degenerate < 100 ? 8 : zero_dot < 100 ? 9 : 0;
}
