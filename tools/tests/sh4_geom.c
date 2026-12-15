/* sh4/geom.S against the C, bit for bit. In sh-elf-run, exit code 0; build as
 * sh4_solver.c, with a -DC2_ASM_<name> for each routine and geom.S. */
#include "sh4_test.h"

#define PED_SCALAR_EPSILON (2.384186e-6f)
static const br_vector3 g_Ped_x_unit_vector = { { 1.f, 0.f, 0.f } };
static const br_vector3 g_Ped_y_unit_vector = { { 0.f, 1.f, 0.f } };
static const br_vector3 g_Ped_z_unit_vector = { { 0.f, 0.f, 1.f } };
typedef struct { char a[16]; br_scalar radius_squared; } tCollision_shape_sphere_data;

#include "sh4_geom_ref.h"

float PointEdgeDistSq(const br_vector3* pP, const br_vector3* pA, const br_vector3* pB);
void DRVector3SafeCross(br_vector3* pDest, const br_vector3* pA, const br_vector3* pB);
void FUN_0045e020(br_vector3*, br_vector3*, br_vector3*, br_vector3*, tCollision_shape_sphere_data*, br_vector3*, br_vector3*, br_scalar*);

static int TestPointEdge(void) {
    br_vector3 v[3];
    int i;

    for (i = 0; i < 20000; i++) {
        float a, b;

        Vectors(v, 3, i);
        a = Ref_PointEdgeDistSq(&v[0], &v[1], &v[2]);
        b = PointEdgeDistSq(&v[0], &v[1], &v[2]);
        if (Differ(&a, &b, 4)) return 1;
    }
    return 0;
}

static int TestSafeCross(void) {
    br_vector3 v[2][3];
    int i, k;

    for (i = 0; i < 40000; i++) {
        int d = i % 5 == 0 ? 0 : i % 7 == 0 ? 1 : 2; /* the result on top of A or B */

        Vectors(v[0], 3, i);
        if (i & 1) { /* parallel, or nearly: the second cross */
            float s = (int)(Next() % 5) - 2;
            for (k = 0; k < 3; k++) v[0][1].v[k] = v[0][0].v[k] * s;
        }
        for (k = 0; k < 3; k++) v[1][k] = v[0][k];
        Ref_DRVector3SafeCross(&v[0][d], &v[0][0], &v[0][1]);
        DRVector3SafeCross(&v[1][d], &v[1][0], &v[1][1]);
        if (Differ(v[0], v[1], sizeof(v[0]))) return 1;
    }
    return 0;
}

static int TestSphereVertex(void) {
    br_vector3 v[4], p[2], n[2];
    tCollision_shape_sphere_data sphere;
    float t[2];
    int i, k, hits = 0;

    for (i = 0; i < 40000; i++) {
        Vectors(v, 4, i);
        sphere.radius_squared = Next() % 2 ? Rnd() * Rnd() * 4 : Rnd() * Rnd();
        for (k = 0; k < 2; k++) {
            t[k] = 1234.0f;
            Fill1234(p[k].v, 3);
            Fill1234(n[k].v, 3);
        }
        Ref_FUN_0045e020(&v[0], &v[1], &v[2], &v[3], &sphere, &p[0], &n[0], &t[0]);
        FUN_0045e020(&v[0], &v[1], &v[2], &v[3], &sphere, &p[1], &n[1], &t[1]);
        if (Differ(&p[0], &p[1], 12) || Differ(&n[0], &n[1], 12) || Differ(&t[0], &t[1], 4)) return 1;
        hits += t[0] != 1234.0f;
    }
    return hits < 100 ? 2 : 0; /* the writing path must have been exercised */
}

int main(void) {
    int r;
    if ((r = TestPointEdge())) return 10 + r;
    if ((r = TestSafeCross())) return 20 + r;
    if ((r = TestSphereVertex())) return 30 + r;
    return 0;
}
