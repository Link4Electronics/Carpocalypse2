/* MoveNonCar in sh4/car.S against the C, bit for bit: sh sh4_run.sh
 * sh4_noncar.c ../../src/carma2/common/sh4/car.S MoveNonCar */
#include "sh4_test.h"

typedef signed short tS16;
#define BrVector3Length(v) sqrtf(BrVector3LengthSquared(v))
#define BrVector3SetFloatRaw(d, x, y, z) do { (d)->v[0] = (x); (d)->v[1] = (y); (d)->v[2] = (z); } while (0)
typedef struct { float m[4][3]; } br_matrix34;
typedef struct { char pad[20]; char* identifier; } br_actor;
typedef struct { char pad0[0x88]; float gravity_multiplier, viscosity_multiplier; } tSpecial_volume;
typedef struct { char pad[56]; br_vector3 hinge_axis; } tPhysics_joint;
typedef struct tPhysics_object tPhysics_object;
struct tPhysics_object {
    br_actor* actor; float M; br_vector3 I; char pad0[0x54 - 20]; br_vector3 field_0x54; char pad1[104 - 0x60];
    br_vector3 v, omega; char pad2[0x8c - 128]; br_matrix34 transform_matrix; char pad3[0xec - 0xbc];
    tU8 disable_move_rotate, field_0xed; char pad4[0x18c - 0xee]; void* physics_joint2; char pad5[0x1a8 - 0x190];
    br_vector3 velocity_car_space, field_0x1b4; br_vector3 rotate_omega; char pad6[0x1d8 - 0x1cc];
    tPhysics_object* field183_0x1d8; char pad7[0x1dd - 0x1dc]; tU8 collision_flag; char pad8[0x238 - 0x1de];
    tU8 flags_0x238; char pad9[3]; void* owner; char pad10[0x258 - 0x240]; tSpecial_volume* last_special_volume;
};
typedef struct { br_scalar forward_acceleration, reverse_acceleration, forward_resistance, reverse_resistance; tU32 pause_at_top; } tJoint_translation_params;
typedef struct {
    int index; int pad0; tPhysics_object* collision_info; int driver; br_actor* actor; char pad1[76 - 20]; br_vector3 pos;
    char pad2[0xcc - 88]; float free_mass; char pad3[0xdc - 0xd0]; float tumble_factor, tumble_threshold; br_vector3 I_over_M;
    tPhysics_joint* field_0xf0; tJoint_translation_params* translation_parameters; tU32 field_0xf8; tU8 field_0xfc, number_of_pushes;
    tU32 flags;
} tNon_car_spec;
typedef struct { int pad; } tCar_spec;
_Static_assert(offsetof(tPhysics_object, owner) == 0x23c && offsetof(tPhysics_object, rotate_omega) == 0x1c0
        && offsetof(tPhysics_object, collision_flag) == 0x1dd && offsetof(tPhysics_object, last_special_volume) == 0x258
        && offsetof(tNon_car_spec, I_over_M) == 0xe4 && offsetof(tNon_car_spec, flags) == 0x100
        && offsetof(tNon_car_spec, number_of_pushes) == 0xfd && offsetof(tNon_car_spec, pos) == 76, "layout");

int gCar_flying;
tCar_spec* gCar_to_view;
enum { eNet_mode_none, eNet_mode_thinking, eNet_mode_host, eNet_mode_client };
int gNet_mode;
br_vector3 gUp_vector__car = { { 0.f, 1.f, 0.f } };

static unsigned calls[256], count;
static void Note(unsigned x) { calls[count++ & 255] = x; }
static void NoteData(const void* p, int words) { const unsigned* w = p; while (words--) Note(*w++); }
void BrVector3SetFloat(br_vector3* d, float x, float y, float z) { Note(1); Note((unsigned)d); BrVector3SetFloatRaw(d, x, y, z); }
void PushObject(tPhysics_object* o, br_vector3* p, br_vector3* v, br_vector3* up) {
    Note(2); Note((unsigned)o); Note((unsigned)p); Note((unsigned)v); Note((unsigned)up);
}
void DRVector3Diminish(br_vector3* v, br_vector3* d) { Note(3); Note((unsigned)v); NoteData(d, 3); v->v[0] -= d->v[0] * 0.5f; }
void ApplyWaterOmegaBrake(tPhysics_object* o, br_vector3* d) { Note(4); Note((unsigned)o); NoteData(d, 3); o->omega.v[1] *= 0.5f; }
void ApplyNonCarTumble(tPhysics_object* o, br_vector3* v, float a, float b) {
    Note(5); Note((unsigned)o); Note((unsigned)v); NoteData(&a, 1); NoteData(&b, 1);
}
static float proj[3];
void BrMatrix34ApplyV(br_vector3* d, br_vector3* a, br_matrix34* m) {
    int i;
    Note(6); Note((unsigned)a); Note((unsigned)m);
    for (i = 0; i < 3; i++) d->v[i] = proj[i] + a->v[i] * 0.25f;
}
static tU32 now;
tU32 GetRaceTime(void) { Note(7); return now; }

#include "sh4_noncar_ref.h"

void MoveNonCar(tNon_car_spec*, br_scalar);

typedef struct {
    tNon_car_spec car; tPhysics_object info, other; tSpecial_volume volume; tPhysics_joint joint;
    tJoint_translation_params params; char names[2][8];
} tState;
static tState state;
static br_actor actors[2];

static float Small(void) { return ((int)(Next() % 41) - 20) / 100.0f; }

int main(void) {
    int i, j, k, held = 0, loosened = 0, pushed = 0, fwd = 0, rev = 0, stopped = 0, stepped = 0, autos = 0;
    for (i = 0; i < 60000; i++) {
        static tState start, first;
        static unsigned seen[256];
        unsigned seen_count = 0;
        float dt = (Next() % 100) / 1000.0f + 0.001f;
        tNon_car_spec* c = &state.car;
        tPhysics_object* o = &state.info;

        actors[0].identifier = state.names[0];
        actors[1].identifier = state.names[1];
        for (j = 0; j < 2; j++) state.names[j][3] = Next() % 3 == 0 ? '!' : 'x';
        c->collision_info = o;
        c->actor = &actors[0];
        o->actor = &actors[Next() % 2];
        c->field_0xf0 = &state.joint;
        c->translation_parameters = &state.params;
        Vectors(&c->pos, 1, i);
        c->free_mass = Rnd() + 20.0f;
        c->tumble_factor = Next() % 3 ? 0.0f : Rnd();
        c->tumble_threshold = Rnd();
        Vectors(&c->I_over_M, 1, i);
        c->field_0xf8 = Next() % 3 ? 0 : Next();
        c->number_of_pushes = Next() % 2 ? Next() % 4 : Next();
        c->flags = (Next() % 2 ? 0x10000 : 0) | (Next() % 2 ? 0x20000 : 0) | (Next() % 3 ? 0 : Next() % 4)
            | (Next() % 3 ? 0 : (Next() % 3) << 8) | (Next() % 8 ? 0 : 0x1000000);
        o->M = Rnd() + 20.0f;
        Vectors(&o->I, 1, i);
        Vectors(&o->v, 2, i);
        for (j = 0; j < 3; j++) {
            o->velocity_car_space.v[j] = Next() % 2 ? Small() / 20.0f : Small();
            o->field_0x1b4.v[j] = Next() % 2 ? 0.0f : Small();
            state.joint.hinge_axis.v[j] = Next() % 2 ? (float)(j == i % 3) : Small() * 4.0f;
            proj[j] = Small();
        }
        Fill(&o->transform_matrix.m[0][0], 12);
        o->disable_move_rotate = Next() % 2;
        o->field_0xed = Next();
        o->physics_joint2 = Next() % 4 == 0 ? &state.joint : NULL;
        o->field183_0x1d8 = Next() % 4 ? &state.other : NULL;
        state.other.owner = Next() % 4 == 0 ? NULL : Next() % 4 == 0 ? (void*)c : (void*)&state.other;
        state.other.flags_0x238 = Next() % 3;
        o->collision_flag = Next() % 4;
        o->last_special_volume = Next() % 2 ? &state.volume : NULL;
        state.volume.gravity_multiplier = Rnd();
        state.volume.viscosity_multiplier = Rnd();
        state.params.forward_acceleration = Rnd();
        state.params.reverse_acceleration = Rnd();
        state.params.forward_resistance = Next() % 2 ? Small() / 20.0f : Rnd() / 8.0f;
        state.params.reverse_resistance = Rnd() / 8.0f;
        state.params.pause_at_top = Next();
        now = Next() * 70000u;
        gCar_flying = Next() % 10 == 0;
        gCar_to_view = Next() % 2 ? (tCar_spec*)c : NULL;
        gNet_mode = Next() % 4;
        if (i % 37 == 0) {
            /* exactly on the limits */
            o->velocity_car_space.v[0] = i % 74 ? 0.005f : -0.005f;
            o->velocity_car_space.v[1] = o->velocity_car_space.v[2] = 0.0f;
            state.joint.hinge_axis.v[0] = 1.0f; state.joint.hinge_axis.v[1] = state.joint.hinge_axis.v[2] = 0.0f;
            for (j = 0; j < 3; j++) o->field_0x1b4.v[j] = 0.0f;
            state.params.forward_resistance = i % 111 == 0 ? o->velocity_car_space.v[0] - 0.05f : o->velocity_car_space.v[0] + 0.05f;
        }
        start = state;
        for (k = 0; k < 2; k++) {
            state = start;
            count = 0;
            memset(calls, 0, sizeof(calls));
            (k ? MoveNonCar : Ref_MoveNonCar)(c, dt);
            if (!k) {
                first = state;
                memcpy(seen, calls, sizeof(calls));
                seen_count = count;
            }
        }
        if (seen_count != count || Differ(seen, calls, sizeof(calls))) return 1;
        if (Differ(&first, &state, sizeof(state))) return 2;
        held += seen_count && seen[0] == 1 && start.info.physics_joint2 != NULL && start.names[0][3] != '!';
        loosened += first.info.field_0xed == 1;
        for (j = 0; j < (int)seen_count && j < 256; j++) {
            pushed += seen[j] == 2;
            autos += seen[j] == 7;
        }
        stepped += (start.car.flags & 0x10000) && Differ(&first.info.v, &start.info.v, 12);
        fwd += (start.car.flags & 0xff) && first.car.flags != start.car.flags;
        rev += (start.car.flags & 0xff00) && first.car.flags != start.car.flags;
        stopped += !start.info.disable_move_rotate && first.info.disable_move_rotate;
    }
    return held < 100 || loosened < 100 || pushed < 30 || autos < 100 || stepped < 1000 || fwd < 100 || rev < 100 || stopped < 100 ? 3 : 0;
}
