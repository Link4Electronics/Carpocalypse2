/* ProcessTetrahedronPolyhedronCollisionShape in sh4/physics.S against the C, bit
 * for bit: sh sh4_run.sh sh4_tetra.c ../../src/carma2/common/sh4/physics.S
 * ProcessTetrahedronPolyhedronCollisionShape */
#include "sh4_test.h"

typedef struct { float v[4]; } br_vector4;
typedef struct { tU8 index1, index2; } tPolyhedron_edge_indexes;
typedef struct {
    int count_points, count_edges, count_planes; br_vector3* points; tPolyhedron_edge_indexes* edges; br_vector4* planes;
} tCollision_shape_polyhedron_data;
typedef int tPhysicsError;
enum { ePhysicsError_Ok = 0, ePhysicsError_UnknownShapeType = 1 };

#define BrVector3Copy(d, s) do { (d)->v[0] = (s)->v[0]; (d)->v[1] = (s)->v[1]; (d)->v[2] = (s)->v[2]; } while (0)
#define BrVector4Negate(d, s) do { (d)->v[0] = -(s)->v[0]; (d)->v[1] = -(s)->v[1]; (d)->v[2] = -(s)->v[2]; (d)->v[3] = -(s)->v[3]; } while (0)
#define BrVector3Normalise(d, s) do { float k = sqrtf(BrVector3LengthSquared(s)); \
    if (k > 1.1920928955078125e-7f * 2) { k = 1.0 / k; (d)->v[0] = (s)->v[0] * k; (d)->v[1] = (s)->v[1] * k; (d)->v[2] = (s)->v[2] * k; } \
    else { (d)->v[0] = 1.0f; (d)->v[1] = 0.0f; (d)->v[2] = 0.0f; } } while (0)

static float PlaneValue(const br_vector4* plane, const br_vector3* p) { return BrVector3Dot(plane, p) + plane->v[3]; }

static unsigned calls[64], count;
static unsigned dice;
static unsigned Roll(void) { dice = dice * 69069u + 1u; return dice >> 20; }
static int odds;
int Collinear(br_vector3* a, br_vector3* b, br_vector3* c) {
    calls[count++ & 63] = (unsigned)a ^ ((unsigned)b << 8) ^ ((unsigned)c << 16);
    return Roll() % 8 < (unsigned)odds;
}

#include "sh4_tetra_ref.h"

tPhysicsError ProcessTetrahedronPolyhedronCollisionShape(tCollision_shape_polyhedron_data*, tPolyhedron_edge_indexes*);

static struct { br_vector3 points[12]; br_vector4 planes[6]; tPolyhedron_edge_indexes edges[8], other[8]; } work, start, first;

int main(void) {
    static tCollision_shape_polyhedron_data data;
    static unsigned seen[64];
    int i, j, k, ok = 0, unknown = 0, flat = 0, moved = 0, degenerate = 0, flipped = 0;

    for (i = 0; i < 20000; i++) {
        int result, result0 = 0, total = 4 + Next() % 8, count0 = 0;
        unsigned seen_count = 0;

        odds = Next() % 7;
        Vectors(start.points, 12, i);
        for (j = 0; j < 6; j++) Fill(start.planes[j].v, 4);
        for (j = 0; j < 8; j++) { start.edges[j].index1 = Next(); start.edges[j].index2 = Next(); start.other[j].index1 = Next(); start.other[j].index2 = Next(); }
        if (i % 7 == 0) for (j = 1; j < 12; j++) start.points[j].v[2] = start.points[0].v[2];
        if (i % 11 == 0) start.points[3] = start.points[1];
        if (i % 13 == 0) start.points[1] = start.points[0];
        if (i % 17 == 0) for (j = 0; j < 12; j++) for (k = 0; k < 3; k++) start.points[j].v[k] *= 1.0e-4f;
        k = Next();
        for (j = 0; j < 2; j++) {
            work = start;
            data.count_points = total; data.count_edges = 99; data.count_planes = 98;
            data.points = work.points; data.edges = work.edges; data.planes = work.planes;
            count = 0;
            memset(calls, 0, sizeof(calls));
            dice = k;
            result = (j ? ProcessTetrahedronPolyhedronCollisionShape : Ref_ProcessTetrahedronPolyhedronCollisionShape)(&data, work.other);
            if (!j) {
                result0 = result;
                first = work;
                count0 = data.count_points * 10000 + data.count_edges * 100 + data.count_planes;
                memcpy(seen, calls, sizeof(calls));
                seen_count = count;
            }
        }
        if (result != result0) return 1;
        if (seen_count != count || Differ(seen, calls, sizeof(calls))) return 2;
        if (Differ(&first, &work, sizeof(work))) return 3;
        if (count0 != data.count_points * 10000 + data.count_edges * 100 + data.count_planes) return 4;
        ok += result == 0;
        unknown += result == 1;
        flat += result == 7;
        moved += result == 0 && count > 1;
        degenerate += result == 0 && work.planes[1].v[0] == 1.0f && work.planes[1].v[1] == 0.0f;
        flipped += result == 0 && work.planes[0].v[3] > 0.0f;
    }
    return ok < 8000 ? 5 : unknown < 500 ? 6 : flat < 500 ? 7 : moved < 2000 ? 8 : degenerate < 100 ? 9 : flipped < 1000 ? 10 : 0;
}
