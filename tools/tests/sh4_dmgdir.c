/* DamageCarInDirection in sh4/geom.S against the C, bit for bit: sh sh4_run.sh
 * sh4_dmgdir.c ../../src/carma2/common/sh4/geom.S DamageCarInDirection */
#include "sh4_test.h"

#define C2_HOOK_FASTCALL
#define C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(t, f, o) _Static_assert(offsetof(t, f) == (o), #t "." #f)
typedef int tAxis_comp, tDamage_type, tDriver, tImpact_location;
enum { eImpact_top, eImpact_bottom, eImpact_left, eImpact_right, eImpact_front, eImpact_back, eImpact_unknown = 7 };
enum { eAxis_x, eAxis_y, eAxis_z };
enum { eCondition_less_than, eCondition_greater_than };
enum { eDriver_net_human = 7, eDriver_local_human = 8 };
enum { eNet_mode_none = 0 };
typedef struct { tAxis_comp axis_comp; int condition_operator; float comparitor; } tDamage_condition;
typedef struct { tDamage_type type; float weakness_factor; } tDamage_effect;
typedef struct {
    tDamage_condition conditions[2]; int effect_count; int condition_count; tDamage_effect effects[4];
} tDamage_clause;
typedef struct { int clause_count; tDamage_clause* clauses; } tDamage_program;
typedef struct { br_vector3 min, max; } br_bounds3;
typedef struct { char pad[0x24]; br_bounds3 bb1; } tPhysics_object;
typedef struct tCar_spec {
    int pad0[2]; tPhysics_object* collision_info; tDriver driver; char pad1[0x1b8 - 16];
    int invulnerable_no_damage; char pad2[0x6f4 - 0x1bc];
    tImpact_location last_impact_location; tDamage_program damage_programs[6]; char pad3[0x13d8 - 0x6f8 - 48];
    br_vector3 last_impact_position; char pad4[0x18d0 - 0x13d8 - 12];
    float softness_factor; char pad5[16];
} tCar_spec;

const br_scalar gFloat_00589b64 = 0.0f, gFloat_00589b70 = 0.5f, gFloat_00589b74 = 15.0f, gFloat_00589b78 = 1500.0f,
    gFloat_00589b7c = 30.0f, gFloat_00589b98 = 10.0f, gFloat_00589b9c = 7.0f, gFloat_00589ba0 = 4.0f,
    gFloat_00589ba4 = 20.0f, gFloat_00589ba8 = 5.0f, gFloat_00589bac = 100.0f, gFloat_00589bb0 = 50.0f,
    gFloat_00589bb4 = 1.0f, gFloat_00589bb8 = 60.0f, gFloat_00589bbc = 25.0f, gFloat_00589bc0 = 150.0f,
    gFloat_00589bc4 = -50.0f;
const double gDouble_00589b68 = 1.4285714285714286, gDouble_00589b80 = 1.0, gDouble_00589b88 = 99.0,
    gDouble_00589b90 = -0.05;
struct { int index; } gCurrent_race;
int gNumber_of_races, gNet_mode;

static unsigned calls[1024], count;
static void Note(unsigned x) { calls[count++ & 1023] = x; }
static unsigned dice;
static int n_dmg, n_pct, n_wob, n_wob_kind[6];
static unsigned Roll(void) { dice = dice * 69069u + 1u; return dice >> 20; }
static void NoteF(float f) { unsigned u; memcpy(&u, &f, 4); Note(u); }
void DoDamage(tCar_spec* car, int type, int amount) { n_dmg++; Note(1); Note(type); Note(amount); }
int PercentageChance(int p) { n_pct++; Note(2); Note(p); return Roll() % 2; }
void NewScreenWobble(float a, float b, float c) { n_wob++; Note(3); NoteF(a); NoteF(b); NoteF(c); }
float FRandomBetween(float a, float b) { Note(4); NoteF(a); NoteF(b); return a + (b - a) * (Roll() % 16) / 16.0f; }

#include "sh4_dmgdir_ref.h"

void DamageCarInDirection(tCar_spec*, float*, float*, int);

static tCar_spec cars[2], saved;
static tPhysics_object body;
static tDamage_clause clauses[6][3];

int main(void) {
    static unsigned seen[1024];
    int i, j, k, m, early = 0, loc[8] = {0}, with = 0, wobbled = 0, damaged = 0, net = 0, human = 0, recorded = 0;

    for (i = 0; i < 20000; i++) {
        float pos[3], imp[3];
        int with_car = Next() % 3 == 0, calls0 = 0;
        unsigned seen_count = 0;

        Fill((float*)&saved, sizeof(saved) / 4);
        for (j = 0; j < 6; j++) {
            saved.damage_programs[j].clause_count = Next() % 4;
            saved.damage_programs[j].clauses = clauses[j];
            for (k = 0; k < 3; k++) {
                tDamage_clause* c = &clauses[j][k];
                c->condition_count = Next() % 3; c->effect_count = Next() % 5;
                for (m = 0; m < 2; m++) {
                    c->conditions[m].axis_comp = Next() % 4;
                    c->conditions[m].condition_operator = Next() % 3;
                    c->conditions[m].comparitor = ((int)(Next() % 41) - 10) / 20.0f;
                }
                for (m = 0; m < 4; m++) {
                    c->effects[m].type = Next() % 12;
                    c->effects[m].weakness_factor = (float)(Next() % 30) / 8.0f;
                }
            }
        }
        for (j = 0; j < 3; j++) {
            body.bb1.min.v[j] = -1.0f - (float)(Next() % 8) / 4.0f;
            body.bb1.max.v[j] = 0.5f + (float)(Next() % 8) / 4.0f;
            pos[j] = ((int)(Next() % 4001) - 2000) / 800.0f;
        }
        Vectors((br_vector3*)imp, 1, i);
        if (i % 9 == 0) imp[0] = imp[1] = imp[2] = 0.0f;
        for (j = 0; j < 3; j++) imp[j] *= (i % 4 == 0 ? 0.05f : 40.0f);
        saved.collision_info = &body;
        saved.driver = i % 5 == 0 ? 8 : i % 5 == 1 ? 7 : (int)(Next() % 10);
        saved.invulnerable_no_damage = i % 11 == 0;
        saved.last_impact_location = i % 2 ? 7 : (int)(Next() % 8);
        saved.softness_factor = i % 13 == 0 ? 0.0f : (float)(Next() % 20) / 8.0f;
        gNumber_of_races = 1 + Next() % 20; gCurrent_race.index = Next() % gNumber_of_races;
        gNet_mode = Next() % 2;
        for (j = 0; j < 2; j++) {
            count = 0; dice = i * 7919u + 11;
            memset(calls, 0, sizeof(calls));
            cars[j] = saved;
            if (j) DamageCarInDirection(&cars[1], pos, imp, with_car);
            else {
                Ref_DamageCarInDirection(&cars[0], pos, imp, with_car);
                memcpy(seen, calls, sizeof(calls)); seen_count = count;
            }
        }
        cars[0].damage_programs[0].clauses = cars[1].damage_programs[0].clauses;
        for (j = 0; j < count; j++) calls0 += calls[j] != 0;
        if (seen_count != count) return 100 + (seen_count < count) * 50 + i % 40;
        for (j = 0; j < 1024; j++) if (seen[j] != calls[j]) return 20 + j % 70;
        if (Differ(&cars[0], &cars[1], sizeof(tCar_spec))) return 3;
        early += seen_count == 0;
        loc[cars[0].last_impact_location & 7]++;
        recorded += cars[0].last_impact_location != saved.last_impact_location;
        with += with_car;
        net += saved.driver == 7 && gNet_mode;
        human += saved.driver == 8;
    }
    return early < 500 ? 4 : recorded < 500 ? 5 : n_dmg < 3000 ? 6 : n_pct < 200 ? 10 : n_wob < 1000 ? 11 : net < 100 ? 7 : human < 500 ? 8 : with < 500 ? 9 : 0;
}
