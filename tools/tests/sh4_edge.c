/* FUN_0045d920 in sh4/geom.S against the C, bit for bit: sh sh4_run.sh
 * sh4_edge.c ../../src/carma2/common/sh4/geom.S FUN_0045d920 */
#include "sh4_test.h"

typedef struct { br_scalar f[5]; } tCollision_shape_sphere_data;
const float gUNK_00589fac = 0.0f, gUNK_00589fc4 = 2.384185791015625e-7f, gFloat_00589fd0 = 2.0f;
const double gDouble_00589fd8 = 0.000001, gDouble_00589fe8 = 1.0;
const float gFLOAT_00589ff4 = 0.002f, gFLOAT_00589ff8 = -2.0f;
float gUNK_00589fb0 = 1.0f;

/* both sides call these: they log what they were given and answer from it */
static unsigned trace, vertex_calls, edge_calls;
static void Note(const void* p, int words) { const unsigned* w = p; while (words--) trace = trace * 31 + *w++; }

__attribute__((noinline)) void FUN_0045e020(const br_vector3* a, const br_vector3* b, const br_vector3* c, const br_vector3* d,
    const tCollision_shape_sphere_data* s, br_vector3* pos, br_vector3* n, br_scalar* t) {
    vertex_calls++;
    Note(&a, 1); Note(&b, 1); Note(&c, 1); Note(d, 3); Note(&s, 1); Note(&pos, 1); Note(&n, 1); Note(&t, 1);
    if (a->v[0] > 0) { pos->v[0] = d->v[1]; *t = a->v[1] > 0 ? 0.5f : 3.0f; }
}
__attribute__((noinline)) void StationarySphereEdgeCollide(const br_vector3* a, const br_vector3* b, br_vector3* ray, br_scalar len2,
    const br_vector3* e, const tCollision_shape_sphere_data* s, br_vector3* pos, br_vector3* n, br_scalar* t) {
    edge_calls++;
    Note(&a, 1); Note(&b, 1); Note(ray, 3); Note(&len2, 1); Note(&e, 1); Note(&s, 1); Note(&pos, 1); Note(&n, 1); Note(&t, 1);
}

#include "sh4_edge_ref.h"

void FUN_0045d920(br_scalar*, br_scalar*, br_scalar*, br_scalar*, br_scalar*, br_scalar*, br_scalar*, br_scalar*, tU32, tU32);

static float in[4][3], sphere[5], pos[3], normal[3], t;

int main(void) {
    int i, k, hits = 0;

    for (i = 0; i < 200000; i++) {
        float out[2][7];
        unsigned logged[2], saved = trace;
        tU32 flags0 = Next() & 0xff, flags1 = Next() & 0xff;
        float small = i % 4 == 0 ? 0.01f : 1.0f;

        Vectors((br_vector3*)in, 4, i);
        if (i % 2) { /* an edge that crosses near the ray */
            float a = (Next() % 1000) / 900.0f - 0.05f, b = (Next() % 1000) / 900.0f - 0.05f;
            for (k = 0; k < 3; k++) {
                float point = in[0][k] + (in[1][k] - in[0][k]) * a + Rnd() * 0.05f * small;
                float side = Rnd() * small;
                in[2][k] = point - side * b;
                in[3][k] = point + side * (1.0f - b);
            }
        }
        if (i % 13 == 0) /* parallel: the edge has nothing across the ray */
            for (k = 0; k < 3; k++) in[3][k] = in[2][k] + (in[1][k] - in[0][k]) + (i % 3 ? Rnd() * 0.001f : 0.0f);
        sphere[0] = Rnd() * 0.1f;
        sphere[4] = Rnd() * Rnd() * (i % 3 ? 0.2f : 0.002f);
        if (i % 17 == 0) sphere[4] = 0.0f;
        for (k = 0; k < 2; k++) {
            int j;
            Fill1234(pos, 3);
            Fill1234(normal, 3);
            t = 1234.0f;
            trace = saved;
            if (k == 0) Ref_FUN_0045d920(in[0], in[1], in[2], in[3], sphere, pos, normal, &t, flags0, flags1);
            else FUN_0045d920(in[0], in[1], in[2], in[3], sphere, pos, normal, &t, flags0, flags1);
            logged[k] = trace;
            for (j = 0; j < 3; j++) { out[k][j] = pos[j]; out[k][3 + j] = normal[j]; }
            out[k][6] = t;
        }
        if (Differ(out[0], out[1], sizeof(out[0]))) return 1;
        if (logged[0] != logged[1]) return 2;
        hits += normal[0] != 1234.0f;
    }
    /* every way out has been taken, both sides alike */
    return hits < 1000 || vertex_calls < 2000 || edge_calls < 2000 ? 3 : 0;
}
