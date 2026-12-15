/* MorphCharacterBonePositions in sh4/ai.S against the C, bit for bit: sh sh4_run.sh
 * sh4_morph.c ../../src/carma2/common/sh4/ai.S MorphCharacterBonePositions */
#include "sh4_test.h"

typedef signed char tS8;
typedef signed short tS16;
#define BrVector3Set(d, x, y, z) do { (d)->v[0] = (x); (d)->v[1] = (y); (d)->v[2] = (z); } while (0)
#define BrVector3Copy(d, s) BrVector3Set(d, (s)->v[0], (s)->v[1], (s)->v[2])
typedef struct { float m[4][3]; } br_matrix34;
typedef struct { char pad0[0x2c]; struct { struct { br_matrix34 mat; } t; } t; } br_actor;
typedef struct { br_matrix34 mat; char pad[52 - 48]; } tPed_move_frame;
typedef struct { char pad0[76]; tPed_move_frame* frames; } tPed_move;
typedef struct { int pad; tPed_move* move; } tMove_ref;
typedef struct { int pad; br_actor** actors; } tPed_form_actor_set;
typedef struct { char pad0[40]; tS8 indices[2]; char pad1[52 - 42]; } tPed_form_bone;
typedef struct { char pad0[32]; br_vector3 field_0x20; br_vector3 field_0x2c; char pad1[60 - 56]; } tPed_personality_bone;
typedef struct {
    char pad0[41]; tU8 count_bones; char pad1[48 - 42]; tPed_form_actor_set* actor_sets; char pad2[60 - 52];
    tPed_form_bone* bones; tMove_ref* moves;
} tPed_form;
typedef struct { char pad0[40]; tPed_form* form; tPed_personality_bone* bones; } tPed_personality;
typedef struct { float field_0x0, field_0x4; br_vector3 field_0x8, field_0x14, field_0x20; tU8 field_0x2c; tS8 field_0x2d[16][6]; } tPed_morph;
typedef struct {
    tPed_personality* personality; tS8 field_0x4, field_0x5, field_0x6, field_0x7; int pad0; tU32 field_0xc; int pad1;
    tU32 field_0x14; int pad2; tS16 field_0x1c; char pad3[0x2c - 0x1e]; br_matrix34 field_0x2c; br_matrix34 field_0x5c;
    br_matrix34 field_0x8c; tPed_morph* field_0xbc; char pad4[0xe8 - 0xc0]; br_matrix34* field_0xe8;
} tPed_character_instance;
_Static_assert(sizeof(tPed_move_frame) == 52 && sizeof(tPed_form_bone) == 52 && sizeof(tPed_personality_bone) == 60
        && offsetof(tPed_form, moves) == 64 && offsetof(tPed_morph, field_0x2d) == 45
        && offsetof(tPed_character_instance, field_0x1c) == 28 && offsetof(tPed_character_instance, field_0xbc) == 0xbc
        && offsetof(tPed_character_instance, field_0xe8) == 0xe8, "layout");

float gFloat_0058935c = 1.0f;
tU32 gPow2_array[32];

static unsigned calls[512], count;
static void Note(unsigned x) { calls[count++ & 511] = x; }
static void NoteData(const void* p, int words) { const unsigned* w = p; while (words--) Note(*w++); }
static void Stir(br_matrix34* d, const float* a, float k) {
    int i;
    for (i = 0; i < 12; i++) (&d->m[0][0])[i] = a[i] * 0.5f + k + i;
}
void MakeRotationMatrix(br_matrix34* d, tU8 x, tU32 y, tU32 z) {
    static const float zero[12];
    Note(1); Note(x); Note(y); Note(z);
    Stir(d, zero, x + (y & 0xffff) * 0.25f + (z & 0xfff) * 0.125f);
}
void BrMatrix34Mul(br_matrix34* d, br_matrix34* a, br_matrix34* b) {
    Note(2); Note((unsigned)d); NoteData(a, 12); NoteData(b, 12);
    Stir(d, &a->m[0][0], b->m[3][0] + b->m[0][1]);
}
void BrMatrix34ApplyV(br_vector3* d, br_vector3* p, br_matrix34* m) {
    Note(3); Note((unsigned)m); NoteData(p, 3);
    d->v[0] = p->v[0] + m->m[0][0];
    d->v[1] = p->v[1] * 0.5f;
    d->v[2] = p->v[2] - m->m[1][1];
}
void BrMatrix34LPInverse(br_matrix34* d, br_matrix34* s) {
    Note(4); Note((unsigned)s);
    Stir(d, &s->m[0][0], 1.0f);
}
void SetBoner(tPed_character_instance* p, br_matrix34* mat, br_matrix34* parent, br_matrix34* m,
        tU8 a, tU8 b, tU8 c, br_vector3* v1, br_vector3* v2) {
    Note(5); Note((unsigned)p); Note((unsigned)mat); Note((unsigned)parent); Note((unsigned)m);
    Note(a); Note(b); Note(c); Note((unsigned)v1); Note((unsigned)v2);
}
void SetCharacterBonePositions(tPed_character_instance* p, int a, int b) { Note(6); Note((unsigned)p); Note(a); Note(b); }

#include "sh4_morph_ref.h"

int MorphCharacterBonePositions(tPed_character_instance*, tU32);

#define BONES 8
static tPed_character_instance ped;
static tPed_morph morph;
static br_matrix34 ped_mats[BONES];
static br_actor actors[2][BONES];

int main(void) {
    static br_actor* actor_list[2][BONES];
    static tPed_form_actor_set sets[2];
    static tPed_form_bone form_bones[BONES];
    static tPed_personality_bone bones[BONES];
    static tPed_move_frame frames[4];
    static tPed_move moves[3];
    static tMove_ref move_refs[3];
    static tPed_form form;
    static tPed_personality personality;
    int i, j, k, over = 0, stepped = 0, rooted = 0, boned = 0, big = 0;

    for (i = 0; i < 32; i++) gPow2_array[i] = 1u << i;
    for (j = 0; j < 2; j++) {
        sets[j].actors = actor_list[j];
        for (k = 0; k < BONES; k++) actor_list[j][k] = &actors[j][k];
    }
    for (j = 0; j < 3; j++) { move_refs[j].move = &moves[j]; moves[j].frames = &frames[j % 2]; }
    form.actor_sets = sets;
    form.bones = form_bones;
    form.moves = move_refs;
    personality.form = &form;
    personality.bones = bones;
    for (i = 0; i < 6000; i++) {
        static struct { tPed_character_instance ped; tPed_morph morph; br_matrix34 mats[BONES]; br_actor actors[2][BONES]; } start, first;
        static unsigned seen[512];
        unsigned seen_count = 0;
        int result, first_result = 0;
        tU32 time = i % 17 == 0 ? 0x80000000u + Next() * 23u : i % 3 ? Next() % 100 : Next();

        form.count_bones = i % 31 == 0 ? 0 : 1 + Next() % BONES;
        for (j = 0; j < BONES; j++) {
            form_bones[j].indices[0] = j == 0 || Next() % 4 == 0 ? -1 - (int)(Next() % 3) : (int)(Next() % BONES);
            Vectors(&bones[j].field_0x20, 2, i);
        }
        for (j = 0; j < 4; j++) Fill(&frames[j].mat.m[0][0], 12);
        for (j = 0; j < 2; j++) for (k = 0; k < BONES; k++) Fill(&actors[j][k].t.t.mat.m[0][0], 12);
        for (j = 0; j < BONES; j++) Fill(&ped_mats[j].m[0][0], 12);
        ped.personality = &personality;
        ped.field_0x4 = (int)(Next() % 3) - 1;
        ped.field_0x7 = Next() % 3;
        ped.field_0x1c = Next() % 3;
        ped.field_0xc = Next() % 3 ? Next() & Next() & 0xff : 0;
        ped.field_0x14 = Next() % 4 ? Next() & ~4u : 4;
        Fill(&ped.field_0x2c.m[0][0], 12);
        Fill(&ped.field_0x5c.m[0][0], 12);
        Fill(&ped.field_0x8c.m[0][0], 12);
        ped.field_0xbc = &morph;
        ped.field_0xe8 = Next() % 2 ? ped_mats : NULL;
        morph.field_0x0 = (Next() % 1000) / 1000.0f;
        morph.field_0x4 = i % 3 == 0 ? 0.01f : i % 3 == 1 ? 0.0000001f : 0.0f;
        if (i % 29 == 0) morph.field_0x0 = 1.0f;
        Vectors(&morph.field_0x8, 3, i);
        morph.field_0x2c = Next() % 4 == 0;
        for (j = 0; j < 16; j++) for (k = 0; k < 6; k++) morph.field_0x2d[j][k] = Next();
        if (i % 5 == 0) {
            /* angles past 2^31, for the unsigned conversions */
            gFloat_0058935c = 1.0e12f;
            morph.field_0x0 = (i % 10 ? 3.0e7f : 5.0e7f) + Next();
            morph.field_0x4 = 0.0f;
        } else {
            gFloat_0058935c = 1.0f;
        }
        start.ped = ped; start.morph = morph;
        memcpy(start.mats, ped_mats, sizeof(ped_mats));
        memcpy(start.actors, actors, sizeof(actors));
        for (k = 0; k < 2; k++) {
            ped = start.ped; morph = start.morph;
            memcpy(ped_mats, start.mats, sizeof(ped_mats));
            memcpy(actors, start.actors, sizeof(actors));
            count = 0;
            memset(calls, 0, sizeof(calls));
            result = (k ? MorphCharacterBonePositions : Ref_MorphCharacterBonePositions)(&ped, time);
            if (!k) {
                first_result = result;
                memcpy(seen, calls, sizeof(calls));
                seen_count = count;
                first.ped = ped; first.morph = morph;
                memcpy(first.mats, ped_mats, sizeof(ped_mats));
                memcpy(first.actors, actors, sizeof(actors));
            }
        }
        if (result != first_result) return 1;
        if (seen_count != count || Differ(seen, calls, sizeof(calls))) return 2;
        if (Differ(&first.ped, &ped, sizeof(ped)) || Differ(&first.morph, &morph, sizeof(morph))) return 3;
        if (Differ(first.mats, ped_mats, sizeof(ped_mats)) || Differ(first.actors, actors, sizeof(actors))) return 4;
        over += !result && start.morph.field_0x2c != 0;
        stepped += result;
        for (j = 0; j < (int)(count < 512 ? count : 512); j++) {
            if (seen[j] == 1 && j + 3 < 512) { rooted++; big += seen[j + 2] > 0x7fffffffu; }
        }
        boned += result && count > 40;
    }
    return over < 100 || stepped < 1000 || rooted < 200 || boned < 100 || big < 20 ? 5 : 0;
}
