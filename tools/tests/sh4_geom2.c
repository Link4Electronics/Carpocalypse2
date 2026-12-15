/* sh4/geom.S (second group) against the C, bit for bit; see sh4_run.sh. */
#include "sh4_test.h"
#include "../../src/carma2/include/carpocalypse2_macros.h"

typedef struct { br_vector3 p; float other[4]; } br_vertex;
typedef struct { br_vector3 min, max; } br_bounds;
typedef struct { int x0[2]; br_vertex* vertices; int x1; tU16 nvertices, x2; int x3[8]; br_bounds bounds; } br_model;
typedef struct { int x0[24]; void* user; } br_actor;
typedef struct { int x0[10]; float softness_factor; } tCar_crush_buffer_entry;
typedef struct { br_model* models[1]; int x0; tCar_crush_buffer_entry* crush_data; } tUser_crush_data;
typedef struct { const br_vector3* point; float distance, softness_factor; } tSoftnessOfNearestPointCB_Context;
typedef struct { float radius; br_vector3 center; float radius_squared; } tCollision_shape_sphere_data;

static const float gUNK_00589fac = 0.0f;
static const float gUNK_00589fc4 = 2.384185791015625e-7f;
float gUNK_00589fb0 = 1.0f;
static const double gDouble_00589fd8 = 0.000001, gDouble_00589fe0 = -0.002, gDouble_00589fe8 = 1.0;
static float FinterayScalar(double value) { volatile float scalar = (float)value; return scalar; }
static double FinterayShapeLoadScalar(const br_scalar* input) { return *(const volatile br_scalar*)input; }
static void FinterayBoxStoreScalar(br_scalar* output, const br_scalar* input) { *output = *input; }

/* records the fallback's arguments */
static float gCall[6];
static int gCalls;
void PointSphereCollision(br_vector3* a, br_vector3* b, float r, br_vector3* n, float* t) {
    gCall[0] = (float)(uintptr_t)a; gCall[1] = (float)(uintptr_t)b; gCall[2] = r;
    gCall[3] = (float)(uintptr_t)n; gCall[4] = (float)(uintptr_t)t; gCalls++;
    n->v[0] = r; *t = r + a->v[0] + b->v[1];
}

#include "sh4_geom2_ref.h"

intptr_t SoftnessOfNearestPointCB(br_actor* pActor, br_vector3* pPoint, void* pData);
void FUN_0045d5e0(tCollision_shape_sphere_data*, tCollision_shape_sphere_data*, br_vector3*, br_vector3*, br_vector3*, float*);
int LineSphereColl(br_vector3*, br_vector3*, tCollision_shape_sphere_data*, br_vector3*, br_vector3*, br_scalar*);

static int TestSoftness(void) {
    static br_vertex vertex[20];
    static br_model model;
    static tCar_crush_buffer_entry crush;
    static tUser_crush_data user;
    static br_actor actor;
    br_vector3 point, q;
    tSoftnessOfNearestPointCB_Context c[2];
    int i, k, found = 0;

    for (i = 0; i < 4000; i++) {
        for (k = 0; k < 20; k++) Vectors(&vertex[k].p, 1, i);
        Vectors(&model.bounds.min, 2, i);
        Vectors(&point, 1, i);
        Vectors(&q, 1, i);
        model.vertices = vertex;
        model.nvertices = Next() % 21;
        crush.softness_factor = Rnd();
        user.models[0] = i % 97 ? &model : 0;
        user.crush_data = i % 89 ? &crush : 0;
        actor.user = i % 83 ? &user : 0;
        for (k = 0; k < 2; k++) {
            c[k].point = &point;
            c[k].distance = i % 2 ? 1000.0f : (float)(Next() % 50);
            c[k].softness_factor = 1234.0f;
        }
        c[1].distance = c[0].distance;
        if (Ref_SoftnessOfNearestPointCB(&actor, &q, &c[0]) != SoftnessOfNearestPointCB(&actor, &q, &c[1])) return 1;
        if (Differ(&c[0], &c[1], sizeof(c[0]))) return 2;
        found += c[0].softness_factor != 1234.0f;
    }
    return found < 100 ? 3 : 0;
}

static void Sphere(tCollision_shape_sphere_data* s, int round) {
    Vectors(&s->center, 1, round);
    s->radius = (float)(Next() % 800) / 100.0f;
    s->radius_squared = s->radius * s->radius;
}

static int TestSweep(void) {
    tCollision_shape_sphere_data s1, s2;
    br_vector3 v[2], n[2];
    float t[2], call[6];
    int i, k, wrote = 0;

    for (i = 0; i < 40000; i++) {
        Sphere(&s1, i);
        Sphere(&s2, i);
        Vectors(v, 2, i);
        if (i % 11 == 0) v[1] = v[0];
        gUNK_00589fb0 = i % 4 ? 1.0f : 0.5f;
        Fill1234(n[0].v, 3); Fill1234(n[1].v, 3);
        t[0] = t[1] = 0;
        for (k = 0; k < 6; k++) gCall[k] = 0;
        gCalls = 0;
        Ref_FUN_0045d5e0(&s1, &s2, &v[0], &v[1], &n[0], &t[0]);
        k = gCalls;
        memcpy(call, gCall, sizeof(call));
        gCalls = 0;
        FUN_0045d5e0(&s1, &s2, &v[0], &v[1], &n[0 + 1], &t[1]);
        if (k != gCalls) return 1;
        if (k) { call[3] = gCall[3]; call[4] = gCall[4]; if (Differ(call, gCall, sizeof(call))) return 2; }
        if (Differ(&n[0], &n[1], 12) || Differ(&t[0], &t[1], 4)) return 3;
        wrote += !k && t[0] != 100.0f;
    }
    return wrote < 100 ? 4 : 0;
}

static int TestLine(void) {
    tCollision_shape_sphere_data s;
    br_vector3 v[2], p[2], n[2];
    float t[2];
    int i, k, a, b, hits = 0;

    for (i = 0; i < 40000; i++) {
        Sphere(&s, i);
        Vectors(v, 2, i);
        if (i % 11 == 0) v[1] = v[0];
        for (k = 0; k < 2; k++) { Fill1234(n[k].v, 3); Fill1234(p[k].v, 3); t[k] = 1234.0f; }
        a = Ref_LineSphereColl(&v[0], &v[1], &s, &p[0], i % 5 ? &n[0] : 0, &t[0]);
        b = LineSphereColl(&v[0], &v[1], &s, &p[1], i % 5 ? &n[1] : 0, &t[1]);
        if (a != b) return 1;
        if (Differ(&p[0], &p[1], 12) || Differ(&n[0], &n[1], 12) || Differ(&t[0], &t[1], 4)) return 2;
        hits += a == 1;
    }
    return hits < 100 ? 3 : 0;
}

int main(void) {
    int r;
    if ((r = TestSoftness())) return 10 + r;
    if ((r = TestSweep())) return 20 + r;
    if ((r = TestLine())) return 30 + r;
    return 0;
}
