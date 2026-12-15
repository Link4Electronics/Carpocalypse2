/* SetPedXZDirection in sh4/ai.S against the C, bit for bit: sh sh4_run.sh
 * sh4_pedxz.c ../../src/carma2/common/sh4/ai.S SetPedXZDirection */
#include "sh4_test.h"

typedef signed char tS8;
typedef signed short tS16;
#define BrVector3Copy(d, s) do { (d)->v[0] = (s)->v[0]; (d)->v[1] = (s)->v[1]; (d)->v[2] = (s)->v[2]; } while (0)
typedef struct { float m[4][3]; } br_matrix34;
typedef struct { char pad0[0x2c]; struct { struct { br_matrix34 mat; } t; } t; } br_actor;
typedef struct {
    br_actor* actor; char pad0[28]; void* shape; char pad1[0x8c - 36]; br_matrix34 transform_matrix;
    char pad2[0x19c - 0xbc]; int flags;
} tPhysics_object;
typedef struct { int pad; tPhysics_object* collision_info; } tSimple;
typedef struct { int pad; tPhysics_object** collision_infos; } tBoned;
typedef struct { char pad0[41]; tU8 count_bones; char pad1[52 - 42]; tBoned* boned_physicing; tSimple* simple_physicing; } tForm;
typedef struct { char pad0[40]; tForm* form; } tPersonality;
typedef struct tPedestrian tPedestrian;
typedef struct {
    tPersonality* personality; tS8 field_0x4, field_0x5; char pad0[0x14 - 6]; int field_0x14; char pad1[0x1e - 0x18]; tS16 field_0x1e;
    char pad2[0xc0 - 0x20]; br_vector3 field_0xc0; br_vector3 field_0xcc; br_vector3 field_0xd8; tPedestrian* ped;
} tPed_character_instance;
typedef struct { char pad[52]; br_vector3 normal; } tFace_ref;
typedef struct { char pad[0x30]; tFace_ref* field_0x30; } tPed_face_cache_0x34;
typedef struct {
    char pad0[0x48]; br_vector3 field_0x48; br_vector3 field_0x54; br_vector3 field_0x60; tU32 field_0x6c; tU32 field_0x70;
    char pad1[0xb0 - 0x74]; tPed_face_cache_0x34* field_0xb0;
} tPed_cache_006944c0;
struct tPedestrian {
    tPed_character_instance* character; tS8 hit_points; char pad0; tS16 field_0x06; char pad1[4];
    tPed_cache_006944c0* field_0x0c; char pad2[84 - 16];
};
struct { char pad[40]; int racing; } gProgram_state;
_Static_assert(sizeof(tPedestrian) == 84 && offsetof(tPed_character_instance, ped) == 0xe4
        && offsetof(tPhysics_object, flags) == 0x19c && offsetof(tForm, simple_physicing) == 56, "layout");

#define ORIENTATION_CHANGED(o1, o2, cos) \
    (BrVector3Dot((br_vector3*)(o1)->m[0], (br_vector3*)(o2)->m[0]) < (cos) \
        || BrVector3Dot((br_vector3*)(o1)->m[1], (br_vector3*)(o2)->m[1]) < (cos) \
        || BrVector3Dot((br_vector3*)(o1)->m[2], (br_vector3*)(o2)->m[2]) < (cos))

br_vector3 y_unit_vector = { { 0.0f, 1.0f, 0.0f } };
float gConst_replay_rate_zero;
int gPed_676914, gBOOL_00744804;
#define gAction_replay_mode gPed_676914
tPedestrian gPeds[4];
tPedestrian* gPedestrian_array = gPeds;
static const double gPed_kill_min_height = 1.0, gPed_direction_hold_dot = 0.95, gPed_kill_relative_speed_ratio = 0.5;
static const float gPed_direction_length_epsilon = 2.384185791015625e-7f, gPed_turn_seconds_per_frame = 0.03333333507180214f,
    gPed_milliseconds_scale = -1000.0f, gPed_matrix_orientation_threshold = 0.7f;

static unsigned calls[16], count;
static void Note(unsigned x) { calls[count++ & 15] = x; }
void DRVector3SafeCross(br_vector3* d, br_vector3* a, br_vector3* b) {
    BrVector3Cross(d, a, b);
}
void SetCharacterDirection(tPed_character_instance* c, const br_vector3* dir, const br_vector3* up) {
    Note((unsigned)c);
    Note((unsigned)dir);
    Note((unsigned)up);
}
void PipeSinglePedDir(int id, const br_vector3* dir) {
    Note(id);
    Note((unsigned)dir);
}

static inline tPhysics_object* GetRootObject(tPed_character_instance* c) {
    tForm* form = c->personality->form;
    tBoned* boned = &form->boned_physicing[(tS8)c->field_0x5];
    int i;
    for (i = 0; i < form->count_bones; i++) {
        if (boned->collision_infos[i]->shape != NULL) {
            return boned->collision_infos[i];
        }
    }
    return NULL;
}

#include "sh4_pedxz_ref.h"

void SetPedXZDirection(tPedestrian*, br_vector3*, float, tU32);

static tPhysics_object objects[3];
static br_actor actors[3];
static tPed_character_instance character;
static tPed_cache_006944c0 cache;

int main(void) {
    static tPhysics_object* bone_list[4][3];
    static tBoned boned[4];
    static tSimple simple[4];
    static tForm form;
    static tPersonality personality;
    static tPed_face_cache_0x34 face_cache;
    static tFace_ref face;
    int i, j, k, turned = 0, timed = 0, copied = 0, piped = 0;

    form.boned_physicing = boned;
    form.simple_physicing = simple;
    personality.form = &form;
    character.personality = &personality;
    for (i = 0; i < 4; i++) boned[i].collision_infos = bone_list[i];
    for (i = 0; i < 40000; i++) {
        static tPed_cache_006944c0 start_cache, first_cache;
        static tPhysics_object start_objects[3], first_objects[3];
        unsigned seen[16], seen_count = 0;
        tPedestrian* ped = &gPeds[i % 4];
        br_vector3 dir;
        float distance = i % 2 ? 0.0f : (Next() % 4000) / 1000.0f - 0.5f;
        tU32 time = i % 7 == 0 ? 0x80000000u + Next() * 11u : i % 11 == 0 ? 0x7fffff00u : Next() * 7u;

        for (j = 0; j < 3; j++) {
            Fill(&actors[j].t.t.mat.m[0][0], 12);
            for (k = 0; k < 12; k++) {
                float* m = &actors[j].t.t.mat.m[0][0];
                m[k] = (k % 4 == 0) ? 1.0f : ((int)(Next() % 201) - 100) / 1000.0f;
                (&objects[j].transform_matrix.m[0][0])[k] = m[k];
            }
            if (Next() % 2) {
                k = Next() % 3;
                (&objects[j].transform_matrix.m[0][0])[k * 4] = ((int)(Next() % 200)) / 200.0f;
            }
            objects[j].actor = &actors[j];
            objects[j].shape = Next() % 2 ? &face : NULL;
            objects[j].flags = Next();
        }
        for (j = 0; j < 4; j++) {
            for (k = 0; k < 3; k++) bone_list[j][k] = &objects[(Next() + k) % 3];
            simple[j].collision_info = &objects[Next() % 3];
        }
        /* the root of a boned form must exist whenever the C would use it */
        form.count_bones = 3;
        character.field_0x5 = Next() % 4;
        objects[bone_list[character.field_0x5][2] - objects].shape = &face;
        character.field_0x14 = Next() % 8;
        character.field_0x1e = (int)(Next() % 60) - 10;
        for (k = 0; k < 3; k++) character.field_0xd8.v[k] = ((int)(Next() % 2001) - 1000) / (i % 3 ? 100.0f : 5.0f);
        Vectors(&character.field_0xc0, 1, i);
        character.ped = &gPeds[Next() % 4];
        character.ped->field_0x06 = Next();
        ped->character = &character;
        ped->field_0x0c = &cache;
        cache.field_0xb0 = i % 23 == 0 ? NULL : &face_cache;
        face_cache.field_0x30 = i % 29 == 0 ? NULL : &face;
        for (k = 0; k < 3; k++) {
            face.normal.v[k] = ((int)(Next() % 201) - 100) / 100.0f;
            dir.v[k] = ((int)(Next() % 201) - 100) / 100.0f;
        }
        if (i % 13 == 0) { dir.v[0] = 0.0f; dir.v[2] = 0.0f; }
        Vectors(&cache.field_0x48, 1, i);
        cache.field_0x6c = Next() % 2;
        cache.field_0x70 = Next();
        if (i % 3 == 0) {
            br_vector3 a, b;
            DRVector3SafeCross(&a, &y_unit_vector, &dir);
            DRVector3SafeCross(&b, &a, &face.normal);
            float l = sqrtf(BrVector3LengthSquared(&b));
            if (l > 0.001f) for (k = 0; k < 3; k++) cache.field_0x48.v[k] = b.v[k] / l * (i % 2 ? 1.0f : 0.949f);
        }
        gPed_676914 = Next() % 5 == 0;
        gBOOL_00744804 = Next() % 2;
        gProgram_state.racing = Next() % 4 != 0;
        start_cache = cache;
        memcpy(start_objects, objects, sizeof(objects));
        for (k = 0; k < 2; k++) {
            cache = start_cache;
            memcpy(objects, start_objects, sizeof(objects));
            count = 0;
            for (j = 0; j < 16; j++) calls[j] = 0;
            (k ? SetPedXZDirection : Ref_SetPedXZDirection)(ped, &dir, distance, time);
            if (!k) {
                for (j = 0; j < 16; j++) seen[j] = calls[j];
                seen_count = count;
                first_cache = cache;
                memcpy(first_objects, objects, sizeof(objects));
            }
        }
        if (seen_count != count || Differ(seen, calls, sizeof(calls))) return 1;
        if (Differ(&first_cache, &cache, sizeof(cache))) return 2;
        if (Differ(first_objects, objects, sizeof(objects))) return 3;
        turned += first_cache.field_0x6c == time && distance != 0.0f;
        timed += first_cache.field_0x70 != start_cache.field_0x70;
        copied += Differ(first_objects, start_objects, sizeof(objects));
        piped += count > 3;
    }
    return turned < 300 || timed < 300 || copied < 300 || piped < 300 ? 4 : 0;
}
