/* ProcessPursueAndTwat in sh4/ai.S against the C, bit for bit: sh sh4_run.sh
 * sh4_pursue.c ../../src/carma2/common/sh4/ai.S ProcessPursueAndTwat */
#include "sh4_test.h"

typedef signed short tS16;
typedef struct { float m[4][3]; } br_matrix34;
typedef struct { char pad0[44]; struct { union { br_matrix34 mat; struct { char pad[36]; br_vector3 t; } translate; } t; } t; } br_actor;
typedef struct { int pad0; float M; char pad1[104 - 8]; br_vector3 v; } tCollision_info;
typedef struct { br_vector3 pos; tU16 sections[8]; tU8 number_of_sections; tU8 pad[3]; } tPath_node;
typedef struct { tU16 node_indices[2]; tU8 min_speed[2]; tU8 max_speed[2]; float width; float length; tU8 type; tU8 one_way; } tPath_section;
typedef struct { br_vector3 trail_nodes[25]; br_vector3 base; tU32 a, b; tU8 number_of_nodes, deviated, nodes_shifted_this_frame, pad; } tTrail;
typedef struct {
    char pad0[8]; tCollision_info* collision_info; int pad1; br_actor* car_master_actor; char pad2[0x80 - 20];
    tU16 car_ID; char pad3[0x1254 - 0x82]; float curvature; char pad4[0x12b8 - 0x1258]; float acc_force; int pad5;
    float brake_force; char pad6[0x13f8 - 0x12c4]; tTrail my_trail;
} tCar_spec;
typedef struct {
    tCar_spec* pursuee; tU32 time_of_next_visibility_check, start_backup_time, time_last_twatted_em, time_pursuee_last_visible,
    time_last_away_from_pursuee; tPath_node direct_line_nodes[2]; tPath_section direct_line_section; tU8 state;
} tPursue_car_data;
typedef struct {
    int index; int current_objective; tCar_spec* car_spec; char pad0[8]; float distance_from_home, player_to_oppo_d;
    char pad1[0xb0 - 28];
    unsigned new_objective_required : 1, a : 4, cheating : 1, b : 3, player_in_view_now : 1, c : 22;
    int field_0xb4; char pad2[0xe8 - 0xb8]; struct { tS16 section_no; } follow_path_data; char pad3[0x114 - 0xea];
    tPursue_car_data pursue_car_data;
} tOpponent_spec;
typedef struct { char pad[0x1b0]; struct { char pad[8]; tU8 grudge_against_player; } psyche; char pad1[0x1c0 - 0x1b9]; } tOpponent;
_Static_assert(offsetof(tCar_spec, my_trail.nodes_shifted_this_frame) == 0x153a && offsetof(tCar_spec, brake_force) == 0x12c0
        && offsetof(tOpponent_spec, field_0xb4) == 0xb4 && offsetof(tOpponent_spec, follow_path_data) == 0xe8
        && offsetof(tOpponent_spec, pursue_car_data.state) == 0x114 + 108 && sizeof(tOpponent) == 0x1c0, "layout");

typedef int tProcess_objective_command;
enum { ePOC_start, ePOC_run, ePOC_die };
enum { eOOT_complete_race = 1, eOOT_pursue_and_twat = 2, eOOT_get_near_player = 4, eOOT_return_to_start = 9 };
enum { eFPR_end_of_path = 1, eFPR_given_up = 2 };
#define CAR_SPEC_IS_ROZZER(c) (((c)->car_ID >> 8) == 3)
#define BrVector3Copy(d, a) do { (d)->v[0] = (a)->v[0]; (d)->v[1] = (a)->v[1]; (d)->v[2] = (a)->v[2]; } while (0)
#define BrVector3Accumulate(d, a) do { (d)->v[0] += (a)->v[0]; (d)->v[1] += (a)->v[1]; (d)->v[2] += (a)->v[2]; } while (0)
#define BrVector3Length(a) sqrtf(BrVector3LengthSquared(a))

tU32 gTime_stamp_for_this_munging;
tOpponent* gOpponents;
int gNum_of_opponents_completing_race, gNum_of_opponents_pursuing, gNum_of_opponents_getting_near;
float gOppo_pursuit_precinct_distance, gOppo_pursuit_near_distance, gOppo_pursuit_stationary_speed, gOppo_pursuit_cheat_distance,
    gOppo_pursuit_sight_distance, gOppo_pursuit_trail_distance, gOppo_pursuit_one, gOppo_render_zero, gOppo_pursuit_velocity_scale,
    gOppo_pursuit_minimum_velocity_ratio, gOppo_pursuit_reverse_brake, gOppo_pursuit_reverse_acceleration;

static unsigned calls[256], count;
static void Note(unsigned x) { calls[count++ & 255] = x; }
static void NoteData(const void* p, int words) { const unsigned* w = p; while (words--) Note(*w++); }
static unsigned dice;
static unsigned Roll(void) { dice = dice * 69069u + 1u; return dice >> 20; }
static float Small(void) { return (int)(Roll() % 41) / 10.0f; }
void NewObjective(tOpponent_spec* o, int what) { Note(1); Note((unsigned)o); Note(what); }
int PointVisibleFromHere(br_vector3* a, br_vector3* b) { Note(2); Note((unsigned)b); NoteData(a, 3); return Roll() % 3 != 0; }
int ProcessFollowPath(tOpponent_spec* o, int cmd, int a, int b, int c) {
    Note(3); Note((unsigned)o); Note(cmd); Note(a); Note(b); Note(c);
    Note(o->pursue_car_data.state); NoteData(o->pursue_car_data.direct_line_nodes, 16); Note((tU16)o->follow_path_data.section_no);
    return Roll() % 4;
}
tS16 FindNearestGeneralSection(tCar_spec* car, br_vector3* pos, br_vector3* dir, br_vector3* hit, float* far) {
    int i;
    Note(4); Note((unsigned)car); Note((unsigned)pos);
    for (i = 0; i < 3; i++) { dir->v[i] = Small(); hit->v[i] = Small(); }
    *far = Small();
    return Roll() % 5 == 0 ? -1 : (tS16)(Roll() % 100);
}

#include "sh4_pursue_ref.h"

void ProcessPursueAndTwat(tOpponent_spec*, int);

static float Few(void) { return (int)(Next() % 41) / 10.0f; }

int main(void) {
    static tOpponent_spec opp, start_opp, first_opp;
    static tCar_spec car, pursuee, start_car, first_car;
    static br_actor actor, pursuee_actor;
    static tCollision_info info, pursuee_info;
    static tOpponent opponents[3];
    static unsigned seen[256];
    int i, j, k, state[4] = { 0, 0, 0, 0 }, gave_up = 0, aimed = 0, backed = 0, joined = 0, lowered = 0, rozzer = 0;
    float* constants[12] = { &gOppo_pursuit_precinct_distance, &gOppo_pursuit_near_distance, &gOppo_pursuit_stationary_speed,
        &gOppo_pursuit_cheat_distance, &gOppo_pursuit_sight_distance, &gOppo_pursuit_trail_distance, &gOppo_pursuit_one,
        &gOppo_render_zero, &gOppo_pursuit_velocity_scale, &gOppo_pursuit_minimum_velocity_ratio, &gOppo_pursuit_reverse_brake,
        &gOppo_pursuit_reverse_acceleration };

    car.car_master_actor = &actor;
    car.collision_info = &info;
    pursuee.car_master_actor = &pursuee_actor;
    pursuee.collision_info = &pursuee_info;
    opp.car_spec = &car;
    opp.pursue_car_data.pursuee = &pursuee;
    gOpponents = opponents;
    for (i = 0; i < 20000; i++) {
        unsigned seen_count = 0;
        int command = i % 11 == 0 ? 0 : i % 13 == 0 ? 2 : 1;
        tU32 now = 20000 + Next() % 100;
        int counts[3] = { 0, 0, 0 };
        static const int ago[15] = { 0, 999, 1000, 1001, 2199, 2200, 2201, 2999, 3000, 3001, 6999, 7000, 7001, 10000, 11000 };

        for (j = 0; j < 12; j++) *constants[j] = Few();
        gOppo_pursuit_precinct_distance += 2.0f;
        gTime_stamp_for_this_munging = now;
        Fill(&actor.t.t.mat.m[0][0], 12);
        Fill(&pursuee_actor.t.t.mat.m[0][0], 12);
        for (k = 0; k < 3; k++) { info.v.v[k] = (int)(Next() % 21 - 10) / 8.0f; pursuee_info.v.v[k] = (int)(Next() % 21 - 10) / 8.0f; }
        if (i % 17 == 0) pursuee_info.v = info.v;
        info.M = Few();
        opponents[0].psyche.grudge_against_player = 10 + Next() % 10;
        opp.index = 0;
        opp.current_objective = Next() % 6;
        opp.distance_from_home = Few() * 2;
        opp.player_to_oppo_d = Few();
        opp.new_objective_required = 0;
        opp.cheating = Next() % 3 == 0;
        opp.player_in_view_now = Next() % 3 == 0;
        opp.field_0xb4 = Next() % 2 ? 3 : Next() % 3;
        opp.follow_path_data.section_no = Next() % 2 ? 15000 + Next() % 3 : Next() % 100;
        opp.pursue_car_data.time_of_next_visibility_check = now - 5 + Next() % 11;
        opp.pursue_car_data.start_backup_time = now - ago[Next() % 15];
        opp.pursue_car_data.time_last_twatted_em = now - ago[Next() % 15];
        opp.pursue_car_data.time_pursuee_last_visible = Next() % 3 ? now - ago[Next() % 15] : 0;
        opp.pursue_car_data.time_last_away_from_pursuee = now - ago[Next() % 15];
        opp.pursue_car_data.state = Next() % 5;
        car.car_ID = (Next() % 4) << 8;
        car.curvature = Few(); car.acc_force = Few(); car.brake_force = Few();
        pursuee.my_trail.number_of_nodes = Next() % 4;
        pursuee.my_trail.nodes_shifted_this_frame = Next() % 2;
        start_opp = opp; start_car = car;
        k = Next();
        for (j = 0; j < 2; j++) {
            opp = start_opp; car = start_car;
            gNum_of_opponents_completing_race = 5; gNum_of_opponents_pursuing = 6; gNum_of_opponents_getting_near = 7;
            count = 0;
            memset(calls, 0, sizeof(calls));
            dice = k;
            (j ? ProcessPursueAndTwat : Ref_ProcessPursueAndTwat)(&opp, command);
            if (!j) {
                first_opp = opp; first_car = car;
                counts[0] = gNum_of_opponents_completing_race; counts[1] = gNum_of_opponents_pursuing; counts[2] = gNum_of_opponents_getting_near;
                memcpy(seen, calls, sizeof(calls));
                seen_count = count;
            }
        }
        if (seen_count != count || Differ(seen, calls, sizeof(calls))) return 1;
        if (Differ(&first_opp, &opp, sizeof(opp))) return 2;
        if (Differ(&first_car, &car, sizeof(car))) return 3;
        if (counts[0] != gNum_of_opponents_completing_race || counts[1] != gNum_of_opponents_pursuing
                || counts[2] != gNum_of_opponents_getting_near) return 4;
        if (command == 1 && opp.pursue_car_data.state < 4) state[opp.pursue_car_data.state]++;
        gave_up += opp.new_objective_required;
        aimed += Differ(&start_opp.pursue_car_data.direct_line_nodes[1], &opp.pursue_car_data.direct_line_nodes[1], 12) && command == 1;
        backed += start_opp.pursue_car_data.state != 3 && opp.pursue_car_data.state == 3;
        joined += command == 1 && start_opp.follow_path_data.section_no != opp.follow_path_data.section_no;
        lowered += counts[0] + counts[1] + counts[2] != 18;
        rozzer += count > 0 && calls[0] == 1 && calls[2] == 9;
    }
    return state[0] < 100 ? 5 : state[1] < 500 ? 6 : state[2] < 500 ? 7 : state[3] < 500 ? 8 : gave_up < 300 ? 9 : aimed < 500 ? 10
        : backed < 300 ? 11 : joined < 300 ? 12 : lowered < 100 ? 13 : rozzer < 100 ? 14 : 0;
}
