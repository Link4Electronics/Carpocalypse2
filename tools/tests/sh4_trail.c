/* RecordNextTrailNode in sh4/ai.S against the C, bit for bit: sh sh4_run.sh
 * sh4_trail.c ../../src/carma2/common/sh4/ai.S RecordNextTrailNode */
#include "sh4_test.h"

#define CARPOCALYPSE2_ASIZE(a) (sizeof(a) / sizeof((a)[0]))
#define C2_HOOK_BUG_ON(c)
#define BrVector3Copy(d, s) do { (d)->v[0] = (s)->v[0]; (d)->v[1] = (s)->v[1]; (d)->v[2] = (s)->v[2]; } while (0)
#define BrVector3Length(a) sqrtf(BrVector3LengthSquared(a))
typedef struct {
    br_vector3 trail_nodes[25]; br_vector3 base_heading; tU32 time_of_next_recording; int pad;
    tU8 number_of_nodes, has_deviated_recently, nodes_shifted_this_frame, pad2;
} tPursuee_trail;
typedef struct { char pad0[80]; struct { struct { struct { br_vector3 t; } translate; } t; } t; } br_actor;
typedef struct {
    int pad[4]; br_actor* car_master_actor; char pad1[112 - 20]; br_vector3 direction;
    char pad2[0x13f8 - 124]; tPursuee_trail my_trail;
} tCar_spec;
_Static_assert(offsetof(tCar_spec, my_trail.number_of_nodes) == 0x1538 && offsetof(tCar_spec, my_trail.base_heading) == 0x1524, "layout");

tU32 gTime_stamp_for_this_munging;
static unsigned calls[16], count;
static int answers;
static float cosine;

static void Note(unsigned x) { calls[count++ & 15] = x; }
static unsigned Bits(const br_vector3* v) {
    const unsigned* w = (const unsigned*)v;
    return w[0] + w[1] * 3u + w[2] * 7u;
}
float FastScalarCos(int a) { Note(a); return cosine; }
void CalcNegativeXVector(br_vector3* x, br_vector3* start, br_vector3* finish, float length) {
    Note((unsigned)start);
    Note((unsigned)finish);
    x->v[0] = (finish->v[2] - start->v[2]) * length;
    x->v[1] = length * 0.25f;
    x->v[2] = (start->v[0] - finish->v[0]) * length;
}
int PointVisibleFromHere(br_vector3* from, br_vector3* to) {
    int yes = answers & 1;
    answers >>= 1;
    Note(Bits(from));
    Note(Bits(to));
    return yes;
}
void* memmove(void* to, const void* from, size_t n) {
    unsigned char* d = to;
    const unsigned char* s = from;
    Note(n);
    while (n--) *d++ = *s++;
    return to;
}

#include "sh4_trail_ref.h"

void RecordNextTrailNode(tCar_spec*);

static br_actor actor;
static tCar_spec car;

int main(void) {
    int i, k, shifted = 0, grown = 0, quiet = 0;
    car.car_master_actor = &actor;
    for (i = 0; i < 40000; i++) {
        static tPursuee_trail start, first;
        unsigned seen[16], seen_count = 0;
        int reply = Next() % 8, n = 2 + (i % 4 == 0 ? 23 : (int)(Next() % 24));
        float spread = i % 3 == 0 ? 0.12f : i % 3 == 1 ? 0.8f : 1.6f;
        br_vector3* node;

        Fill(&start.trail_nodes[0].v[0], 75);
        Vectors(&start.base_heading, 1, i);
        Vectors(&car.direction, 1, i);
        cosine = Rnd();
        if (i % 5 == 0) cosine = car.direction.v[0] * start.base_heading.v[0] + car.direction.v[1] * start.base_heading.v[1]
                + car.direction.v[2] * start.base_heading.v[2];
        node = &start.trail_nodes[n - 2];
        for (k = 0; k < 3; k++) actor.t.t.translate.t.v[k] = node->v[k] + ((int)(Next() % 2001) - 1000) / 1000.0f * spread;
        start.number_of_nodes = n;
        start.has_deviated_recently = Next() % 3 == 0;
        start.nodes_shifted_this_frame = Next();
        start.time_of_next_recording = Next() * 3u;
        gTime_stamp_for_this_munging = Next() * 3u;
        if (i % 7 == 0) gTime_stamp_for_this_munging = start.time_of_next_recording;
        if (i % 11 == 0) gTime_stamp_for_this_munging += 0x90000000u;
        for (k = 0; k < 2; k++) {
            int j;
            car.my_trail = start;
            answers = reply;
            count = 0;
            for (j = 0; j < 16; j++) calls[j] = 0;
            (k ? RecordNextTrailNode : Ref_RecordNextTrailNode)(&car);
            if (!k) {
                for (j = 0; j < 16; j++) seen[j] = calls[j];
                seen_count = count;
                first = car.my_trail;
            }
        }
        if (seen_count != count || Differ(seen, calls, sizeof(calls))) return 1;
        if (Differ(&first, &car.my_trail, sizeof(first))) return 2;
        shifted += first.nodes_shifted_this_frame == 1;
        grown += first.number_of_nodes != n;
        quiet += count == 0;
    }
    return shifted < 100 || grown < 100 || quiet < 100 ? 3 : 0;
}
