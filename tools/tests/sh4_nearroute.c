/* NewCalcGetNearPlayerRoute in sh4/ai.S against the C, bit for bit: sh sh4_run.sh
 * sh4_nearroute.c ../../src/carma2/common/sh4/ai.S NewCalcGetNearPlayerRoute */
#include "sh4_test.h"

typedef signed short tS16;
typedef struct { float m[4][3]; } br_matrix34;
typedef struct { char pad0[44]; struct { union { br_matrix34 mat; struct { char pad[36]; br_vector3 t; } translate; } t; } t; } br_actor;
typedef struct { char pad[104]; br_vector3 v; } tCollision_info;
typedef struct {
    char pad0[8]; tCollision_info* collision_info; int pad1; br_actor* car_master_actor; char pad2[0x1540 - 20];
    tU32 field_0x1540; char pad3[0x155c - 0x1544]; tS16 field_0x155c;
} tCar_spec;
typedef struct { tS16 section_no; tU8 direction; tU8 pad; } tRoute_section;
typedef struct {
    int index; int pad0; tCar_spec* car_spec; char pad1[120 - 12]; tS16 players_section_when_last_calced_full_path; tS16 pad2;
    int nnext_sections; tRoute_section next_sections[12]; tRoute_section beyond;
} tOpponent_spec;
typedef struct { br_vector3 pos; char pad[20]; } tPath_node;
typedef struct { tS16 node_indices[2]; char pad0[8]; float length; char pad1[4]; } tPath_section;
typedef struct { char pad[0x19c]; int strength_rating; char pad1[0x1c0 - 0x1a0]; } tOpponent;
typedef struct { char pad[0x5ebc]; struct { int n; tPath_node* path_nodes; tPath_section* path_sections; } AI_vehicles; } tProgram_state;
_Static_assert(offsetof(tCar_spec, field_0x155c) == 0x155c && offsetof(tCar_spec, car_master_actor) == 16
        && offsetof(tCar_spec, field_0x1540) == 0x1540 && offsetof(tOpponent_spec, next_sections) == 128
        && sizeof(tPath_section) == 20 && sizeof(tPath_node) == 32 && sizeof(tOpponent) == 0x1c0
        && offsetof(br_actor, t.t.translate.t) == 80, "layout");

tProgram_state gProgram_state;
tOpponent* gOpponents;
tU32 gTime_stamp_for_this_munging;
int gSFS_cycles_this_time, gSFS_count, gSFS_total_cycles, gSFS_max_cycles;

static unsigned calls[512], count;
static void Note(unsigned x) { calls[count++ & 511] = x; }
static void NoteData(const void* p, int words) { const unsigned* w = p; while (words--) Note(*w++); }
static unsigned dice;
static unsigned Roll(void) { dice = dice * 69069u + 1u; return dice >> 20; }
static float Small(void) { return ((int)(Roll() % 401) - 200) / 100.0f; }
int IRandomBetween(int a, int b) { Note(1); Note(a); Note(b); return a + (int)(Roll() % (b - a + 1)); }
static int mode, debugged;
tS16 FindNearestGeneralSection(void* car, br_vector3* pos, br_vector3* dir, br_vector3* hit, float* dist) {
    int i;
    Note(2); Note((unsigned)car); Note((unsigned)pos);
    for (i = 0; i < 3; i++) { dir->v[i] = Small(); hit->v[i] = mode ? 0.0f : Small(); }
    *dist = Small();
    return Roll() % 9 == 0 ? -1 : Roll() % 4 == 0 ? 0 : (tS16)(Roll() % 8);
}
void SearchForSection(tRoute_section* route, tRoute_section* best, int* n, tS16 target, int depth, float far, tOpponent_spec* opp) {
    int i;
    Note(3); Note((tU16)route[0].section_no); Note(route[0].direction); Note((tU16)target); Note(depth); NoteData(&far, 1);
    Note((unsigned)opp); Note(opp->nnext_sections);
    *n = (int)(Roll() % 8) - 1;
    for (i = 0; i < 10; i++) { best[i].section_no = Roll() % 8; best[i].direction = Roll() % 2; best[i].pad = i; }
    gSFS_cycles_this_time += Roll() % 50;
}
void TopUpRandomRoute(tOpponent_spec* opp, int n) {
    int add = Roll() % (n + 1);
    Note(4); Note((unsigned)opp); Note(n);
    while (add-- && opp->nnext_sections < 12) opp->next_sections[opp->nnext_sections++].section_no = Roll() % 8;
}
void PDEnterDebugger(const char* s) { debugged++; Note(5); while (*s) Note(*s++); }

static double OpponentFloatDifference(const float* a, const float* b) { return (double)*a - (double)*b; }
static double OpponentAdd(double a, double b) { volatile double r = a + b; return r; }
static double OpponentSubtract(double a, double b) { volatile double r = a - b; return r; }
static double OpponentMultiply(double a, double b) { volatile double r = a * b; return r; }
static double OpponentSqrt(double a) { return sqrt(a); }
static double OpponentHybridLengthSquared(double x, double y, double z) {
    volatile float sx = x, sy = y;
    float fx = sx, fy = sy;
    return OpponentAdd(OpponentAdd(OpponentMultiply(x, fx), OpponentMultiply(y, fy)), OpponentMultiply(z, z));
}
int ShiftOpponentsProjectedRoute(tOpponent_spec* o, int places) {
    int i;
    if (o->nnext_sections > places) {
        for (i = 0; i < 12 - places; i++) {
            o->next_sections[i].section_no = o->next_sections[places + i].section_no;
            o->next_sections[i].direction = o->next_sections[places + i].direction;
        }
        o->nnext_sections -= places;
        return 1;
    }
    return 0;
}
int AddToOpponentsProjectedRoute(tOpponent_spec* o, tS16 section, int direction) {
    if (o->nnext_sections < 12) {
        o->next_sections[o->nnext_sections].section_no = section;
        o->next_sections[o->nnext_sections].direction = direction;
        o->nnext_sections++;
        return 1;
    }
    return 0;
}

#include "sh4_nearroute_ref.h"

void NewCalcGetNearPlayerRoute(tOpponent_spec*, tCar_spec*, int);

int main(void) {
    static tOpponent_spec opp;
    static tCar_spec car, pursuee;
    static br_actor actor, pursuee_actor;
    static tCollision_info info;
    static tPath_node nodes[8];
    static tPath_section sections[8];
    static tOpponent opponents[3];
    int i, j, k, early = 0, debugger = 0, searched = 0, twice = 0, filled = 0, fresh = 0, walked = 0;

    car.car_master_actor = &actor;
    car.collision_info = &info;
    pursuee.car_master_actor = &pursuee_actor;
    opp.car_spec = &car;
    gProgram_state.AI_vehicles.path_nodes = nodes;
    gProgram_state.AI_vehicles.path_sections = sections;
    gOpponents = opponents;
    for (i = 0; i < 12000; i++) {
        static tOpponent_spec start_opp, first_opp;
        static struct { tU32 time; tS16 section; } start_p, first_p;
        static int start_g[4], first_g[4];
        static unsigned seen[512];
        unsigned seen_count = 0;
        int force = Next() % 3 == 0;

        mode = i % 5 == 0;
        Fill(&actor.t.t.mat.m[0][0], 12);
        if (mode) for (k = 0; k < 3; k++) actor.t.t.mat.m[3][k] = 0.0f;
        for (k = 0; k < 3; k++) info.v.v[k] = ((int)(Next() % 201) - 100) / (i % 2 ? 10.0f : 100.0f);
        for (j = 0; j < 8; j++) {
            for (k = 0; k < 3; k++) nodes[j].pos.v[k] = ((int)(Next() % 201) - 100) / 100.0f;
            sections[j].node_indices[0] = Next() % 8;
            sections[j].node_indices[1] = Next() % 8;
            sections[j].length = (Next() % 100) / 100.0f;
        }
        for (j = 0; j < 3; j++) opponents[j].strength_rating = 3 + Next() % 5;
        opp.index = Next() % 3;
        opp.nnext_sections = i % 13 == 0 ? 12 : i % 7 == 0 ? 0 : 1 + Next() % 11;
        for (j = 0; j < 12; j++) { opp.next_sections[j].section_no = Next() % 8; opp.next_sections[j].direction = Next() % 2; }
        opp.beyond.section_no = Next() % 8;
        opp.players_section_when_last_calced_full_path = Next() % 8;
        pursuee.field_0x155c = i % 9 == 0 ? -1 : Next() % 8;
        pursuee.field_0x1540 = 900 + Next() % 200;
        gTime_stamp_for_this_munging = 1000;
        gSFS_count = Next(); gSFS_total_cycles = Next(); gSFS_max_cycles = Next() % 200;
        start_opp = opp;
        start_p.time = pursuee.field_0x1540; start_p.section = pursuee.field_0x155c;
        start_g[0] = 7; start_g[1] = gSFS_count; start_g[2] = gSFS_total_cycles; start_g[3] = gSFS_max_cycles;
        k = Next();
        for (j = 0; j < 2; j++) {
            opp = start_opp;
            pursuee.field_0x1540 = start_p.time; pursuee.field_0x155c = start_p.section;
            gSFS_cycles_this_time = start_g[0]; gSFS_count = start_g[1]; gSFS_total_cycles = start_g[2]; gSFS_max_cycles = start_g[3];
            count = 0;
            memset(calls, 0, sizeof(calls));
            dice = k;
            debugged = 0;
            (j ? NewCalcGetNearPlayerRoute : Ref_NewCalcGetNearPlayerRoute)(&opp, &pursuee, force);
            if (!j) {
                first_opp = opp;
                first_p.time = pursuee.field_0x1540; first_p.section = pursuee.field_0x155c;
                first_g[0] = gSFS_cycles_this_time; first_g[1] = gSFS_count; first_g[2] = gSFS_total_cycles; first_g[3] = gSFS_max_cycles;
                memcpy(seen, calls, sizeof(calls));
                seen_count = count;
            }
        }
        if (seen_count != count || Differ(seen, calls, sizeof(calls))) return 1;
        if (Differ(&first_opp, &opp, sizeof(opp))) return 2;
        if (first_p.time != pursuee.field_0x1540 || first_p.section != pursuee.field_0x155c) return 3;
        if (first_g[0] != gSFS_cycles_this_time || first_g[1] != gSFS_count || first_g[2] != gSFS_total_cycles || first_g[3] != gSFS_max_cycles) return 4;
        early += count == 0;
        debugger += debugged;
        searched += gSFS_count != start_g[1];
        twice += gSFS_count - start_g[1] > 1;
        filled += opp.nnext_sections == 12;
        fresh += opp.nnext_sections > 0 && start_opp.nnext_sections == 0;
        walked += opp.next_sections[0].section_no != start_opp.next_sections[0].section_no;
    }
    return early < 300 ? 5 : debugger < 300 ? 6 : searched < 3000 ? 7 : twice < 1000 ? 8 : filled < 1000 ? 9 : fresh < 300 ? 10 : walked < 500 ? 11 : 0;
}
