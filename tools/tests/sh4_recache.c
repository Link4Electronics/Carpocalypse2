/* RecacheAndSetFace in sh4/ai.S against the C, bit for bit: sh sh4_run.sh
 * sh4_recache.c ../../src/carma2/common/sh4/ai.S RecacheAndSetFace */
#include "sh4_test.h"

typedef signed char tS8;
typedef struct { float m[4][3]; } br_matrix34;
typedef struct { br_vector3 min, max; } br_bounds3;
typedef struct { int pad; br_vector3 v[3]; int pad2[3]; br_vector3 normal; } tFace_ref;
typedef struct { char pad[0x2c]; struct { struct { br_matrix34 mat; } t; } t; } br_actor_stub;
typedef struct { int pad; br_actor_stub** actors; } tActor_set;
typedef struct { char pad[0x30]; tActor_set* actor_sets; } tForm;
typedef struct { float pad; float grounding_offset; } tMove;
typedef struct { char pad[0x28]; tForm* form; int pad2; tMove* moves; } tPersonality;
typedef struct {
    tPersonality* personality; tS8 field_0x4; char pad[0x2c - 5]; br_matrix34 field_0x2c;
    char pad2[0xe8 - 0x2c - 48]; br_matrix34* field_0xe8;
} tPed_character_instance;
typedef struct {
    tFace_ref* field_0x0; tU8 field_0x4; char pad[0x18 - 5]; br_bounds3 bounds; tFace_ref* field_0x30;
} tPed_face_cache_0x34;
typedef struct { br_vector3 field_0x00; char pad[0xb0 - 12]; tPed_face_cache_0x34* field_0xb0; } tPed_cache_006944c0;
typedef struct { tPed_character_instance* character; int pad[2]; tPed_cache_006944c0* field_0x0c; } tPedestrian;
_Static_assert(offsetof(tFace_ref, normal) == 0x34 && offsetof(tPersonality, form) == 0x28
        && offsetof(tPersonality, moves) == 0x30 && offsetof(tPed_character_instance, field_0xe8) == 0xe8
        && offsetof(tPed_face_cache_0x34, bounds) == 0x18 && offsetof(tPed_face_cache_0x34, field_0x30) == 0x30
        && offsetof(tPed_cache_006944c0, field_0xb0) == 0xb0, "layout");

float gPed_face_cache_margin, gConst_replay_rate_zero, gPed_face_normal_threshold;

static unsigned calls[12];
static tPed_face_cache_0x34 *fill_result;
static tFace_ref* cast_result;

void CachePedestrianFaces(tPedestrian* ped, br_vector3* v, tU32 time) {
    calls[0]++;
    calls[1] = (unsigned)ped;
    calls[2] = (unsigned)v;
    calls[3] = time;
    ped->field_0x0c->field_0xb0 = fill_result;
}

tFace_ref* CastRayDownThruFaces(br_vector3* pos, tFace_ref* faces, int count, float clearance, br_vector3* v) {
    calls[4]++;
    calls[5] = (unsigned)pos;
    calls[6] = (unsigned)faces;
    calls[7] = count;
    calls[8] = *(unsigned*)&clearance;
    calls[9] = (unsigned)v;
    return cast_result;
}

static inline br_matrix34* GetCharacterMatrixPtr(tPed_character_instance* c) {
    if (c->field_0x4 < 0) return &c->field_0x2c;
    if (c->field_0xe8 != NULL) return c->field_0xe8;
    return &c->personality->form->actor_sets[c->field_0x4].actors[0]->t.t.mat;
}

static inline float GetClearanceFromCharacterInstance(tPed_character_instance* c, int n) {
    return c->personality->moves[n].grounding_offset;
}

#include "sh4_recache_ref.h"

tPed_face_cache_0x34* RecacheAndSetFace(tPedestrian*, int*, int*, br_vector3*, int, tU32);

static float Small(int i) { return i % 3 == 2 ? (float)((int)(Next() % 5) - 2) : (int)(Next() % 4001) / 1000.0f - 2.0f; }

int main(void) {
    static br_actor_stub actors[4];
    static br_actor_stub* actor_ptrs[4] = { &actors[0], &actors[1], &actors[2], &actors[3] };
    static tActor_set sets[4];
    static tForm form;
    static tMove moves[1];
    static tPersonality personality;
    static tPed_character_instance character;
    static br_matrix34 own;
    static tPed_face_cache_0x34 cache, other;
    static tPed_cache_006944c0 slot;
    static tPedestrian ped;
    static tFace_ref face, hit, faces[1];
    int i, k, casts = 0, kept = 0, fills = 0;

    for (k = 0; k < 4; k++) sets[k].actors = &actor_ptrs[3 - k];
    form.actor_sets = sets;
    personality.form = &form;
    personality.moves = moves;
    character.personality = &personality;
    ped.character = &character;
    ped.field_0x0c = &slot;

    for (i = 0; i < 200000; i++) {
        int force = i % 11 == 0, cached[2], changed[2];
        tU32 time = Next();
        br_vector3 v;
        tPed_face_cache_0x34* result[2];
        tFace_ref* after[2];
        unsigned seen[12];
        br_matrix34* mat;

        character.field_0x4 = (int)(Next() % 6) - 2;
        character.field_0xe8 = Next() % 2 ? &own : NULL;
        mat = GetCharacterMatrixPtr(&character);
        for (k = 0; k < 3; k++) mat->m[3][k] = Small(i);
        gPed_face_cache_margin = (Next() % 100) / 100.0f;
        gConst_replay_rate_zero = 0.0f;
        gPed_face_normal_threshold = Small(i) * 0.5f;
        moves[0].grounding_offset = Rnd();
        for (k = 0; k < 3; k++) {
            cache.bounds.min.v[k] = mat->m[3][k] - 1.5f + Small(i);
            cache.bounds.max.v[k] = mat->m[3][k] + 1.5f + Small(i);
            slot.field_0x00.v[k] = Small(i);
            face.normal.v[k] = hit.normal.v[k] = Small(i);
        }
        for (k = 0; k < 9; k++) (&face.v[0].v[0])[k] = Small(i);
        cache.field_0x0 = faces;
        cache.field_0x4 = Next();
        fill_result = Next() % 3 ? &other : NULL;
        cast_result = Next() % 3 ? &hit : NULL;
        {
            int none = Next() % 13 == 0, bare = Next() % 11 == 0;
            for (k = 0; k < 2; k++) {
                int j;
                slot.field_0xb0 = none ? NULL : &cache;
                cache.field_0x30 = bare ? NULL : &face;
                cached[k] = changed[k] = 77;
                for (j = 0; j < 12; j++) calls[j] = 0;
                result[k] = (k ? RecacheAndSetFace : Ref_RecacheAndSetFace)(&ped, &cached[k], &changed[k], &v, force, time);
                after[k] = cache.field_0x30;
                if (!k) {
                    for (j = 0; j < 12; j++) seen[j] = calls[j];
                } else if (Differ(seen, calls, sizeof(calls))) {
                    return 1;
                }
            }
        }
        if (result[0] != result[1]) return 2;
        if (cached[0] != cached[1] || changed[0] != changed[1]) return 3;
        if (after[0] != after[1]) return 4;
        casts += calls[4];
        fills += calls[0];
        kept += !calls[4] && !calls[0];
    }
    return casts < 5000 || fills < 5000 || kept < 5000 ? 5 : 0;
}
