/* SphereFaceCollide in sh4/geom.S against the C, bit for bit: sh sh4_run.sh
 * sh4_sface.c ../../src/carma2/common/sh4/geom.S SphereFaceCollide */
#include "sh4_test.h"

#define C2_HOOK_FASTCALL
#define BR_MATF_TWO_SIDED 0x1000
typedef unsigned int br_uint_32;
typedef struct { int pad; char* identifier; int pad2[6]; br_uint_32 flags; } br_material;
typedef struct { br_material* material; br_vector3 v[3]; int pad[3]; br_vector3 normal; float w; br_scalar d; int pad2[2]; } tFace_ref;
_Static_assert(offsetof(br_material, flags) == 32 && offsetof(tFace_ref, normal) == 0x34
        && offsetof(tFace_ref, d) == 0x44, "layout");

#include "sh4_sface_ref.h"

void SphereFaceCollide(tFace_ref*, br_vector3*, br_vector3*, br_scalar, void*, br_vector3*, br_scalar*);

static float Unit(void) { return (int)(Next() % 2001) / 1000.0f - 1.0f; }

int main(void) {
    static char names[5][4] = { "!a", ">a", "?a", "ab", "" };
    br_material material;
    tFace_ref face;
    int i, k, hits[3] = { 0, 0, 0 };

    for (i = 0; i < 300000; i++) {
        br_vector3 start, end, normal[2];
        float t[2], radius, side, d, length;
        int axis = Next() % 3;

        /* a triangle, its unit normal and plane; then a path that crosses it */
        for (k = 0; k < 9; k++) (&face.v[0].v[0])[k] = i % 9 == 0 ? (float)((int)(Next() % 3) - 1) : Unit() * 2;
        {
            br_vector3 a, b;
            BrVector3Sub(&a, &face.v[1], &face.v[0]);
            BrVector3Sub(&b, &face.v[2], &face.v[0]);
            BrVector3Cross(&face.normal, &a, &b);
        }
        length = sqrtf(BrVector3LengthSquared(&face.normal));
        if (length > 0.0001f) BrVector3Scale(&face.normal, &face.normal, 1.0f / length);
        d = BrVector3Dot(&face.normal, &face.v[0]);
        face.d = i % 23 == 0 ? Rnd() : d;
        radius = i % 5 == 0 ? 0.0f : (Next() % 1000) / 2000.0f;
        side = Next() % 2 ? 1.0f : -1.0f;
        {
            float u = (Next() % 1100) / 1000.0f - 0.05f, v = (Next() % 1100) / 1000.0f - 0.05f;
            float high = radius + (Next() % 1000) / 1000.0f - 0.05f, low = radius - (Next() % 1000) / 900.0f + 0.003f;
            if (u + v > 1.0f && Next() % 2) u = 1.0f - u, v = 1.0f - v;
            for (k = 0; k < 3; k++) {
                float on = face.v[0].v[k] + (face.v[1].v[k] - face.v[0].v[k]) * u + (face.v[2].v[k] - face.v[0].v[k]) * v;
                start.v[k] = on + face.normal.v[k] * high * side + Unit() * 0.05f;
                end.v[k] = on + face.normal.v[k] * low * side + Unit() * 0.05f;
            }
        }
        if (i % 7 == 0) { start.v[axis] = Rnd(); end.v[axis] = Rnd(); }
        material.identifier = Next() % 8 == 0 ? 0 : names[Next() % 5];
        material.flags = Next() % 3 ? 0x1000 : 0x40;
        face.material = Next() % 8 == 0 ? 0 : &material;
        for (k = 0; k < 2; k++) {
            t[k] = 1234.0f;
            Fill1234(normal[k].v, 3);
        }
        Ref_SphereFaceCollide(&face, &start, &end, radius, 0, &normal[0], &t[0]);
        SphereFaceCollide(&face, &start, &end, radius, 0, &normal[1], &t[1]);
        if (Differ(&t[0], &t[1], 4)) return 1;
        if (Differ(&normal[0], &normal[1], 12)) return 2;
        if (t[0] != 100.0f) {
            hits[fabsf(face.normal.v[0]) >= fabsf(face.normal.v[1])
                    ? (fabsf(face.normal.v[0]) >= fabsf(face.normal.v[2]) ? 0 : 2)
                    : (fabsf(face.normal.v[1]) >= fabsf(face.normal.v[2]) ? 1 : 2)]++;
        }
    }
    /* hits with each of the three axes dropped */
    return hits[0] < 500 || hits[1] < 500 || hits[2] < 500 ? 3 : 0;
}
