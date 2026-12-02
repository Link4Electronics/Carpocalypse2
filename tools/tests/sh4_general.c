/* FindNearestGeneralSection in sh4/ai.S against the C, bit for bit: sh sh4_run.sh
 * sh4_general.c ../../src/carma2/common/sh4/ai.S FindNearestGeneralSection */
#include "sh4_test.h"

typedef signed short tS16;
typedef struct { br_vector3 pos; int pad[5]; } tPath_node;
typedef struct { tU16 node_indices[2]; int pad[4]; } tPath_section;
typedef struct { char pad[0x13f8]; struct { br_vector3 trail_nodes[64]; } my_trail; } tCar_spec;
struct { char pad[0x5ebc]; struct { int pad; tPath_node* path_nodes; tPath_section* path_sections; } AI_vehicles; } gProgram_state;
_Static_assert(sizeof(tPath_node) == 32 && sizeof(tPath_section) == 20, "layout");

#define BrVector3Copy(d, s) do { (d)->v[0] = (s)->v[0]; (d)->v[1] = (s)->v[1]; (d)->v[2] = (s)->v[2]; } while (0)
#define BrVector3Accumulate(d, s) BrVector3Add(d, d, s)
#define BrVector3InvScale(d, s, f) do { float r_ = 1.0f / (f); BrVector3Scale(d, s, r_); } while (0)
#define BrVector3Length(a) sqrtf(BrVector3LengthSquared(a))
static inline float Vector3Distance(const br_vector3* a, const br_vector3* b) {
    br_vector3 d;
    BrVector3Sub(&d, a, b);
    return sqrtf(BrVector3LengthSquared(&d));
}

static tS16 want_section, want_node;
static float want_t;
static unsigned calls[4];

void WeightedFindNearestNodeAndSection(tCar_spec* car, const br_vector3* actor, tS16* section, tS16* node, float* t, float weight) {
    calls[0] = (unsigned)car;
    calls[1] = (unsigned)actor;
    calls[2] = *(unsigned*)&weight;
    calls[3]++;
    *section = want_section;
    *node = want_node;
    *t = want_t;
}

#include "sh4_general_ref.h"

tS16 FindNearestGeneralSection(tCar_spec*, const br_vector3*, br_vector3*, br_vector3*, br_scalar*);

static tCar_spec car;
static tPath_node nodes[64];
static tPath_section sections[64];

int main(void) {
    int i, k;
    gProgram_state.AI_vehicles.path_nodes = nodes;
    gProgram_state.AI_vehicles.path_sections = sections;
    Fill(&car.my_trail.trail_nodes[0].v[0], 64 * 3);
    for (i = 0; i < 64; i++) {
        Fill(nodes[i].pos.v, 3);
        sections[i].node_indices[0] = Next() % 64;
        sections[i].node_indices[1] = Next() % 64;
    }
    for (i = 0; i < 200000; i++) {
        br_vector3 actor, direction[2], intersect[2];
        float distance[2];
        tS16 result[2];
        tCar_spec* who = i % 2 ? &car : NULL;
        unsigned seen[4];

        Vectors(&actor, 1, i);
        want_section = Next() % 63;
        want_node = Next() % 2 ? -1 - (int)(Next() % 3) : (int)(Next() % 64);
        want_t = Rnd();
        if (i % 17 == 0) sections[want_section].node_indices[1] = Next() % 64;
        for (k = 0; k < 2; k++) {
            int j;
            Fill1234(direction[k].v, 3);
            Fill1234(intersect[k].v, 3);
            for (j = 0; j < 4; j++) calls[j] = 0;
            result[k] = (k ? FindNearestGeneralSection : Ref_FindNearestGeneralSection)(who, &actor, &direction[k], &intersect[k], &distance[k]);
            if (!k) {
                for (j = 0; j < 4; j++) seen[j] = calls[j];
            } else if (Differ(seen, calls, sizeof(calls))) {
                return 1;
            }
        }
        if (result[0] != result[1]) return 2;
        if (Differ(&direction[0], &direction[1], 12)) return 3;
        if (Differ(&intersect[0], &intersect[1], 12)) return 4;
        if (Differ(&distance[0], &distance[1], 4)) return 5;
    }
    return 0;
}
