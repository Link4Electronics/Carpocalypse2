/* SetCharacterDirection in sh4/ped.S against the C, bit for bit, with the real headers: sh sh4_run.sh
 * sh4_chardir.c ../../src/carma2/common/sh4/ped.S SetCharacterDirection (with INC, see sh4_movecar.c) */
#include <stddef.h>
#include <stdint.h>
#include "carpocalypse2_types.h"
#include "carpocalypse2_macros.h"
#include <brender/br_defs.h>
#include <brender/br_inline_funcs.h>
#define fabsf(x) __builtin_fabsf(x)
#define sqrt(x) __builtin_sqrt(x)
#define sqrtf(x) __builtin_sqrtf(x)

void* memset(void* p, int c, size_t n) { unsigned char* d = p; while (n--) *d++ = c; return p; }
void* memcpy(void* p, const void* q, size_t n) { unsigned char* d = p; const unsigned char* s = q; while (n--) *d++ = *s++; return p; }
static int Differ(const void* a, const void* b, unsigned n) { const unsigned char* x = a; const unsigned char* y = b; while (n--) if (*x++ != *y++) return 1; return 0; }
static unsigned seed = 1;
static unsigned Next(void) { seed = seed * 1103515245u + 12345u; return seed >> 16; }
static float Rnd(void) { return (int)Next() / 4096.0f - 8.0f + 0.001f; }
static void Fill(float* p, int n) { while (n--) *p++ = Rnd(); }

int gPed_676914;
#define gAction_replay_mode gPed_676914
const float gMatchFloat_00589368 = 2.384186e-07f;
const double gMatchDouble_00589370 = 1.0;

static unsigned calls[2048], count;
static void Note(unsigned x) { calls[count++ & 2047] = x; }
static void NoteData(const void* p, int words) { const unsigned* w = p; while (words--) Note(*w++); }
static int n_bones;

br_matrix34* GetCharacterMatrixPtr(tPed_character_instance* pCharacter) {
    if (pCharacter->field_0x4 < 0) return &pCharacter->field_0x2c;
    if (pCharacter->field_0xe8 != NULL) return pCharacter->field_0xe8;
    return &pCharacter->personality->form->actor_sets[pCharacter->field_0x4].actors[0]->t.t.mat;
}
static void Mix(br_matrix34* d, const br_matrix34* a, const br_matrix34* b, float k) {
    int i;
    for (i = 0; i < 12; i++) (&d->m[0][0])[i] = (&a->m[0][0])[i] * k + (&b->m[0][0])[i] * 0.5f;
}
br_scalar BrMatrix34Inverse(br_matrix34* d, const br_matrix34* a) { Note(1); NoteData(a, 12); Mix(d, a, a, 0.25f); return 1.0f; }
void BrMatrix34Mul(br_matrix34* d, const br_matrix34* a, const br_matrix34* b) { Note(2); NoteData(a, 12); NoteData(b, 12); Mix(d, a, b, 0.75f); }
void BrMatrix34Pre(br_matrix34* a, const br_matrix34* b) { br_matrix34 t; Note(3); NoteData(a, 12); NoteData(b, 12); Mix(&t, a, b, 0.5f); *a = t; }
void BrMatrix34Post(br_matrix34* a, const br_matrix34* b) { br_matrix34 t; Note(4); NoteData(a, 12); NoteData(b, 12); Mix(&t, b, a, 0.625f); *a = t; }
void BrMatrix34LPNormalise(br_matrix34* d, const br_matrix34* a) { Note(5); NoteData(a, 12); Mix(d, a, a, 0.5f); }
void DropPointOntoPlane(br_vector3* p, br_vector3* n, br_vector3* d) {
    int i;
    Note(6); NoteData(p, 3); NoteData(n, 3);
    for (i = 0; i < 3; i++) d->v[i] = p->v[i] - n->v[i] * 0.25f;
}
void OrthogonalVector(br_vector3* d, br_vector3* a, br_vector3* b) {
    Note(7); NoteData(a, 3); NoteData(b, 3);
    d->v[0] = a->v[1] * b->v[2] - a->v[2] * b->v[1]; d->v[1] = a->v[2] * b->v[0] - a->v[0] * b->v[2];
    d->v[2] = a->v[0] * b->v[1] - a->v[1] * b->v[0];
}
void DRMatrix34RotateCos(br_matrix34* m, br_vector3* axis, br_scalar c) {
    int i;
    Note(8); NoteData(axis, 3); NoteData(&c, 1);
    for (i = 0; i < 12; i++) (&m->m[0][0])[i] = (i % 4 == 0 ? c : 0.25f) + (i < 3 ? axis->v[i] : 0.0f);
}
void DRVector3SafeCross(br_vector3* d, br_vector3* a, br_vector3* b) {
    Note(9); NoteData(a, 3); NoteData(b, 3);
    d->v[0] = a->v[1] * b->v[2] - a->v[2] * b->v[1]; d->v[1] = a->v[2] * b->v[0] - a->v[0] * b->v[2];
    d->v[2] = a->v[0] * b->v[1] - a->v[1] * b->v[0];
}
void SetCharacterBonePositions(tPed_character_instance* p, int a, int b) { n_bones++; Note(10); Note(a); Note(b); NoteData(&p->field_0x5c, 12); }

#include "sh4_chardir_ref.h"

void SetCharacterDirection(tPed_character_instance*, const br_vector3*, const br_vector3*);

static tPed_character_instance peds[2], saved;
static tPed_personality personality;
static tPed_form form;
static tPed_form_move form_moves[4];
static tPed_move moves[4];
static tPed_morph morph, morph_saved;
static br_matrix34 other, other_saved;
static tPed_form_actor_set sets[2];
static br_actor* actor_list[2], actor_a[2];
static br_actor actors[2];

int main(void) {
    static unsigned seen[2048];
    int i, j, early = 0, kept = 0, morphs = 0, upless = 0, replay = 0, bones = 0, parts = 0;

    for (i = 0; i < 12000; i++) {
        br_vector3 dir, up;
        unsigned seen_count = 0;
        tPed_character_instance out[2];
        br_matrix34 mat_out[2], other_out[2];
        tPed_morph morph_out[2];
        int mode = i % 5;

        Fill((float*)&saved, sizeof(saved) / 4);
        Fill((float*)&morph_saved, sizeof(morph_saved) / 4);
        Fill((float*)&other_saved, 12);
        for (j = 0; j < 4; j++) { Fill((float*)&moves[j], sizeof(moves[j]) / 4); form_moves[j].move = &moves[j]; }
        form.moves = form_moves; form.actor_sets = sets; personality.form = &form;
        sets[0].actors = actor_list; sets[1].actors = actor_list;
        actor_list[0] = &actors[0]; actor_list[1] = &actors[1];
        Fill((float*)actors, sizeof(actors) / 4);
        saved.personality = &personality;
        saved.field_0x4 = i % 4 == 0 ? -1 : (int)(Next() % 2);
        saved.field_0x7 = i % 17 == 0 ? -1 : (int)(Next() % 4);
        saved.field_0x14 = i % 7 == 0 ? 4 : (int)(Next() % 8) & ~4;
        saved.field_0xe8 = i % 3 == 0 ? &other : NULL;
        saved.field_0xbc = i % 2 ? &morph : NULL;
        gPed_676914 = i % 11 == 0;
        dir.v[0] = mode == 2 ? 0.0f : Rnd(); dir.v[1] = mode == 2 ? 0.0f : Rnd(); dir.v[2] = mode == 2 ? 0.0f : Rnd();
        up.v[0] = i % 6 == 0 ? 0.0f : Rnd(); up.v[1] = Rnd(); up.v[2] = i % 6 == 0 ? 0.0f : Rnd();
        if (i % 13 == 0) { up.v[0] = up.v[2] = 0.0f; up.v[1] = 1.0f; }
        for (j = 0; j < 2; j++) {
            peds[0] = saved; morph = morph_saved; other = other_saved; actors[0].t.t.mat = other_saved; actors[1].t.t.mat = other_saved;
            count = 0; n_bones = 0;
            memset(calls, 0, sizeof(calls));
            if (j) SetCharacterDirection(&peds[0], mode == 0 ? NULL : &dir, mode == 4 ? NULL : &up);
            else {
                Ref_SetCharacterDirection(&peds[0], mode == 0 ? NULL : &dir, mode == 4 ? NULL : &up);
                memcpy(seen, calls, sizeof(calls)); seen_count = count;
            }
            out[j] = peds[0]; mat_out[j] = actors[0].t.t.mat; other_out[j] = other; morph_out[j] = morph;
        }
        if (seen_count != count) return 1;
        for (j = 0; j < 2048; j++) if (seen[j] != calls[j]) return 2;
        if (Differ(&out[0], &out[1], sizeof(out[0]))) return 3;
        if (Differ(&mat_out[0], &mat_out[1], sizeof(mat_out[0]))) return 4;
        if (Differ(&other_out[0], &other_out[1], sizeof(other_out[0]))) return 5;
        if (Differ(&morph_out[0], &morph_out[1], sizeof(morph_out[0]))) return 6;
        early += seen_count == 0;
        kept += mode == 0 && seen_count;
        morphs += saved.field_0xbc != NULL && seen_count > 40;
        upless += mode == 4 && seen_count;
        replay += saved.field_0x14 & 4 && gPed_676914 && seen_count;
        bones += n_bones;
        parts += seen_count > 60;
    }
    return early < 300 ? 7 : kept < 300 ? 8 : morphs < 500 ? 9 : upless < 300 ? 10 : replay < 30 ? 11 : bones < 1000 ? 12 : 0;
}
