/* DCProjectVertices, DCEmitFaces and DCFrustumTest against their C, bit for bit.
 * sh4_cull_ref.h holds that C. Build like sh4_run.sh, with -I../../src/brender/drivers/dcrend
 * and dcrend/sh4/project.S, emit.S, bounds.S as separate files (their labels clash if joined). */
#include "sh4_test.h"
#include "strip.h"

#define PVR_CMD_VERTEX 0xe0000000u
#define PVR_CMD_VERTEX_EOL 0xf0000000u
typedef struct { unsigned flags; float x, y, z, u, v; unsigned argb, oargb; } pvr_vertex_t;
typedef struct { float v[4]; } br_vector4;
typedef struct { float m[4][4]; } br_matrix4;
typedef struct { br_vector3 min, max; } br_bounds3_f;
typedef struct { struct { float v[3]; } p; struct { float v[2]; } map; } fmt_vertex;
typedef struct { tU16 vertices[3]; tU16 pad[5]; } v11face;
typedef unsigned br_uint_32;
#define X 0
#define Y 1
#define Z 2
#define W 3
#define BR_MAC3(a, b, c, d, e, f) ((a) * (b) + (c) * (d) + (e) * (f))
float gDCSizeCull;

#include "sh4_cull_ref.h"

void DCProjectVertices(pvr_vertex_t*, const br_vector4*, const fmt_vertex*, int, const dc_projection*);
void DCEmitFaces(dc_run*);
int DCFrustumTest(const br_matrix4*, const br_bounds3_f*);

#define N 24
#define F 40
static br_vector4 clip[N + 4] __attribute__((aligned(32)));
static fmt_vertex src[N];
static pvr_vertex_t a[N] __attribute__((aligned(32))), b[N] __attribute__((aligned(32)));
static pvr_vertex_t oa[F * 3 + 3] __attribute__((aligned(32))), ob[F * 3 + 3] __attribute__((aligned(32)));
static v11face faces[F];

static float R(void) { return (int)(Next() % 2001 - 1000) / 100.0f; }

int main(void) {
    int round, i, k;
    unsigned emitted = 0, culled = 0, outside = 0, small = 0;

    for (round = 0; round < 3000; round++) {
        dc_projection p = { 0.5f, 320, -240, 320, 240, 1, 0, 0, 0, 1, 0, 0, 0xff808080u, 0, 640, 0, 480, 0 };
        dc_run ra, rb;
        br_matrix4 m;
        br_bounds3_f box;
        int one_sided = round & 1, ea, eb;

        p.min_invw = round % 3 ? 1.0f / (2 + Next() % 8) : 0.0f;
        p.fixed_z = round % 7 == 0 ? 1.0e-6f : 0.0f;
        for (i = 0; i < N; i++) {
            for (k = 0; k < 4; k++) clip[i].v[k] = R();
            if (round % 4) clip[i].v[3] = 1.0f + Next() % 12;
            for (k = 0; k < 2; k++) src[i].map.v[k] = R();
        }
        memset(a, 0, sizeof(a));
        memset(b, 0, sizeof(b));
        DCProjectVertices(a, clip, src, N, &p);
        RefProject(b, clip, src, N, &p);
        for (i = 0; i < N; i++) {
            if (a[i].flags != b[i].flags || (a[i].flags && Differ(&a[i], &b[i], 32))) return 1;
            if (a[i].flags && a[i].oargb) outside++;
        }
        for (i = 0; i < F; i++) {
            for (k = 0; k < 3; k++) faces[i].vertices[k] = Next() % (round % 2 ? N : 5);
        }
        ra.proj = a; ra.face = faces; ra.left = F; ra.out = oa; ra.limit = oa + (round % 5 ? F * 3 : 7);
        ra.facing = round % 11 == 0 ? 0.0f : Next() & 1 ? 1.0f : -1.0f;
        ra.one_sided = one_sided; ra.strip.a = ra.strip.b = -1;
        ra.min_area = round % 4 < 2 ? 0.0f : (float)(Next() % 90000);
        rb = ra; rb.out = ob; rb.limit = ob + (ra.limit - oa);
        memset(oa, 0, sizeof(oa));
        memset(ob, 0, sizeof(ob));
        DCEmitFaces(&ra);
        RefEmit(&rb);
        ea = ra.out - oa;
        eb = rb.out - ob;
        if (ea != eb || ra.left != rb.left || ra.face != rb.face || ra.strip.a != rb.strip.a || ra.strip.b != rb.strip.b) return 2;
        if (Differ(oa, ob, ea * 32)) return 3;
        emitted += ea;
        culled += F - ea / 3 > 0;

        for (i = 0; i < 16; i++) (&m.m[0][0])[i] = R() / 4.0f;
        m.m[3][3] = R() * 4.0f;
        for (k = 0; k < 3; k++) {
            box.min.v[k] = R();
            box.max.v[k] = box.min.v[k] + (Next() % 100) / (round % 2 ? 10000.0f : 10.0f);
        }
        gDCSizeCull = 0.0f;
        k = RefFrustum(&m, &box);
        if (DCFrustumTest(&m, &box) != k) return 4;
        gDCSizeCull = round % 2 ? 1.5f : 100.0f;
        i = RefFrustum(&m, &box);
        if (DCFrustumTest(&m, &box) != i) return 5;
        small += i != k;
    }
    /* every branch has to have run */
    return emitted && culled && outside && small ? 0 : 6;
}
