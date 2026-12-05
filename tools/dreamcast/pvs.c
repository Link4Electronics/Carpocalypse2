/* Column visibility by ray casting, for pvs.py (docs/dc-culling-lod-plan.md, phase B).
 *
 *   pvs <triangles in> <table out>
 *
 * In: int32 nx, nz, count; float origin x, z, column size x, z; count x (9 floats, int32 column,
 * int32 occludes). Out: nx*nz rows of nx*nz bytes: bit 0 seen by the sampling, bit 1 by the
 * independent check. Occluders: the opaque faces. A target column's own faces do not hide it. */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct { float v[9]; int column, occludes; } tTri;

#define SUB 6 /* ray grid cells per column side */
#define SAMPLES 64
#define LEVELS 3

static tTri* tri;
static int count, nx, nz, ncol, gx, gz;
static float org_x, org_z, size_x, size_z, cell_x, cell_z;
static int** cell;
static int* cell_n;
static unsigned seed = 1;

static float Random(void) { seed = seed * 1103515245u + 12345u; return (seed >> 16) / 65536.0f; }

static int Clamp(int v, int max) { return v < 0 ? 0 : v >= max ? max - 1 : v; }

static void BuildGrid(void) {
    int i, x, z, pass;

    gx = nx * SUB;
    gz = nz * SUB;
    cell_x = size_x / SUB;
    cell_z = size_z / SUB;
    cell = calloc((size_t)gx * gz, sizeof(*cell));
    cell_n = calloc((size_t)gx * gz, sizeof(*cell_n));
    for (pass = 0; pass < 2; pass++) {
        for (i = 0; i < count; i++) {
            const float* v = tri[i].v;
            int x0, x1, z0, z1;

            if (!tri[i].occludes) {
                continue;
            }
            x0 = Clamp((int)((fminf(v[0], fminf(v[3], v[6])) - org_x) / cell_x), gx);
            x1 = Clamp((int)((fmaxf(v[0], fmaxf(v[3], v[6])) - org_x) / cell_x), gx);
            z0 = Clamp((int)((fminf(v[2], fminf(v[5], v[8])) - org_z) / cell_z), gz);
            z1 = Clamp((int)((fmaxf(v[2], fmaxf(v[5], v[8])) - org_z) / cell_z), gz);
            for (z = z0; z <= z1; z++) {
                for (x = x0; x <= x1; x++) {
                    int c = z * gx + x;

                    if (pass) {
                        cell[c][cell_n[c]] = i;
                    }
                    cell_n[c]++;
                }
            }
        }
        for (i = 0; !pass && i < gx * gz; i++) {
            cell[i] = malloc(sizeof(int) * (cell_n[i] ? cell_n[i] : 1));
            cell_n[i] = 0;
        }
    }
}

/* Where along o + t d the triangle is hit (either side), or -1. */
static float Hit(const float* v, const float* o, const float* d) {
    float e1[3], e2[3], p[3], s[3], q[3], det, u, w;
    int k;

    for (k = 0; k < 3; k++) {
        e1[k] = v[3 + k] - v[k];
        e2[k] = v[6 + k] - v[k];
        s[k] = o[k] - v[k];
    }
    p[0] = d[1] * e2[2] - d[2] * e2[1];
    p[1] = d[2] * e2[0] - d[0] * e2[2];
    p[2] = d[0] * e2[1] - d[1] * e2[0];
    det = e1[0] * p[0] + e1[1] * p[1] + e1[2] * p[2];
    if (fabsf(det) < 1e-9f) {
        return -1.0f;
    }
    u = (s[0] * p[0] + s[1] * p[1] + s[2] * p[2]) / det;
    if (u < 0.0f || u > 1.0f) {
        return -1.0f;
    }
    q[0] = s[1] * e1[2] - s[2] * e1[1];
    q[1] = s[2] * e1[0] - s[0] * e1[2];
    q[2] = s[0] * e1[1] - s[1] * e1[0];
    w = (d[0] * q[0] + d[1] * q[1] + d[2] * q[2]) / det;
    if (w < 0.0f || u + w > 1.0f) {
        return -1.0f;
    }
    return (e2[0] * q[0] + e2[1] * q[1] + e2[2] * q[2]) / det;
}

/* Whether something other than the target column's faces lies between a and b. */
static int Blocked(const float* a, const float* b, int target) {
    float d[3] = { b[0] - a[0], b[1] - a[1], b[2] - a[2] };
    int x = Clamp((int)((a[0] - org_x) / cell_x), gx), z = Clamp((int)((a[2] - org_z) / cell_z), gz);
    int end_x = Clamp((int)((b[0] - org_x) / cell_x), gx), end_z = Clamp((int)((b[2] - org_z) / cell_z), gz);
    int step_x = d[0] > 0 ? 1 : -1, step_z = d[2] > 0 ? 1 : -1;
    float next_x = d[0] != 0 ? (org_x + (x + (d[0] > 0)) * cell_x - a[0]) / d[0] : 1e30f;
    float next_z = d[2] != 0 ? (org_z + (z + (d[2] > 0)) * cell_z - a[2]) / d[2] : 1e30f;
    int steps = abs(end_x - x) + abs(end_z - z), i;

    for (;;) {
        int c = z * gx + x;

        for (i = 0; i < cell_n[c]; i++) {
            const tTri* t = &tri[cell[c][i]];

            if (t->column != target) {
                float at = Hit(t->v, a, d);

                if (at > 1e-4f && at < 0.999f) {
                    return 1;
                }
            }
        }
        if (steps-- <= 0) {
            return 0;
        }
        if (next_x < next_z) {
            x = Clamp(x + step_x, gx);
            next_x += cell_x / fabsf(d[0]);
        } else {
            z = Clamp(z + step_z, gz);
            next_z += cell_z / fabsf(d[2]);
        }
    }
}

/* The heights of the surfaces under (x, z), lowest first, at most LEVELS of them. */
static int Ground(float x, float z, float* out) {
    int c = Clamp((int)((z - org_z) / cell_z), gz) * gx + Clamp((int)((x - org_x) / cell_x), gx);
    float o[3] = { x, 10000.0f, z }, d[3] = { 0, -1, 0 }, h[64];
    int i, j, n = 0, kept = 0;

    for (i = 0; i < cell_n[c] && n < 64; i++) {
        float at = Hit(tri[cell[c][i]].v, o, d);

        if (at > 0) {
            h[n++] = 10000.0f - at;
        }
    }
    for (i = 1; i < n; i++) {
        float v = h[i];

        for (j = i; j > 0 && h[j - 1] > v; j--) {
            h[j] = h[j - 1];
        }
        h[j] = v;
    }
    for (i = 0; i < n && kept < LEVELS; i++) {
        if (!kept || h[i] - out[kept - 1] > 1.0f) {
            out[kept++] = h[i];
        }
    }
    return kept;
}

/* A point on a face of a column, chosen with a chance proportional to nothing but its index; the
 * highest vertex first, since roofs and towers are what is seen over the rest. */
static void Sample(const int* faces, int n, int i, const int* top, float* p) {
    const float* v;
    float a = Random(), b = Random();
    int k;

    if (i < 8 && top[i] >= 0) {
        v = tri[top[i] / 3].v + 3 * (top[i] % 3);
        memcpy(p, v, 3 * sizeof(float));
        p[1] -= 0.01f;
        return;
    }
    v = tri[faces[(int)(Random() * n)]].v;
    if (a + b > 1.0f) {
        a = 1.0f - a;
        b = 1.0f - b;
    }
    for (k = 0; k < 3; k++) {
        p[k] = v[k] + a * (v[3 + k] - v[k]) + b * (v[6 + k] - v[k]);
    }
}

int main(int argc, char** argv) {
    static const float heights[] = { 0.25f, 0.7f, 2.0f }; /* cab, chase camera, a jump */
    FILE* f;
    int head[3], i, k, s, t, pass;
    float grid[4];
    int** faces;
    int* faces_n;
    int (*top)[8];
    float (*eye[2])[3];
    int* eye_n[2];
    unsigned char* table;

    if (argc != 3 || (f = fopen(argv[1], "rb")) == NULL || fread(head, 4, 3, f) != 3 || fread(grid, 4, 4, f) != 4) {
        return 1;
    }
    nx = head[0];
    nz = head[1];
    count = head[2];
    ncol = nx * nz;
    org_x = grid[0];
    org_z = grid[1];
    size_x = grid[2];
    size_z = grid[3];
    tri = malloc(count * sizeof(*tri));
    if (fread(tri, sizeof(*tri), count, f) != (size_t)count) {
        return 1;
    }
    fclose(f);
    BuildGrid();

    faces = calloc(ncol, sizeof(*faces));
    faces_n = calloc(ncol, sizeof(*faces_n));
    top = malloc(ncol * sizeof(*top));
    memset(top, -1, ncol * sizeof(*top));
    for (i = 0; i < ncol; i++) {
        faces[i] = malloc(count * sizeof(int));
    }
    for (i = 0; i < count; i++) {
        int c = tri[i].column;

        faces[c][faces_n[c]++] = i;
        for (k = 0; k < 3; k++) { /* keep the 8 highest vertices */
            int ref = i * 3 + k, j;

            for (j = 0; j < 8; j++) {
                if (top[c][j] < 0 || tri[ref / 3].v[3 * (ref % 3) + 1] > tri[top[c][j] / 3].v[3 * (top[c][j] % 3) + 1]) {
                    int swap = top[c][j];

                    top[c][j] = ref;
                    ref = swap;
                    if (ref < 0) {
                        break;
                    }
                }
            }
        }
    }

    /* eye points of each column: pass 0 a 4 x 4 grid, pass 1 (the check) random ones */
    for (pass = 0; pass < 2; pass++) {
        eye[pass] = malloc((size_t)ncol * 16 * LEVELS * 3 * sizeof(float[3]));
        eye_n[pass] = calloc(ncol, sizeof(int));
        for (s = 0; s < ncol; s++) {
            for (i = 0; i < 16; i++) {
                float x = org_x + (s % nx + (pass ? Random() : (i % 4) / 3.0f * 0.98f + 0.01f)) * size_x;
                float z = org_z + (s / nx + (pass ? Random() : (i / 4) / 3.0f * 0.98f + 0.01f)) * size_z;
                float level[LEVELS];
                int n = Ground(x, z, level), h;

                for (k = 0; k < n; k++) {
                    for (h = 0; h < 3; h++) {
                        float* e = eye[pass][(size_t)s * 16 * LEVELS * 3 + eye_n[pass][s]++];

                        e[0] = x;
                        e[1] = level[k] + (pass ? 0.2f + Random() * 1.8f : heights[h]);
                        e[2] = z;
                    }
                }
            }
        }
    }

    table = calloc((size_t)ncol * ncol, 1);
    for (s = 0; s < ncol; s++) {
        for (t = 0; t < ncol; t++) {
            if (!faces_n[t]) {
                continue;
            }
            if (!eye_n[0][s]) { /* nowhere to stand: everything is visible */
                table[s * ncol + t] = 3;
                continue;
            }
            if (abs(s % nx - t % nx) <= 1 && abs(s / nx - t / nx) <= 1) {
                table[s * ncol + t] = 3;
                continue;
            }
            for (pass = 0; pass < 2; pass++) {
                int rays = pass ? 400 : eye_n[0][s] * SAMPLES;

                for (i = 0; i < rays; i++) {
                    const int e = pass ? (int)(Random() * eye_n[1][s]) : i % eye_n[0][s];
                    float p[3];

                    if (pass && !eye_n[1][s]) {
                        break;
                    }
                    Sample(faces[t], faces_n[t], pass ? 8 : (i / eye_n[0][s] + e) % SAMPLES, top[t], p);
                    if (!Blocked(eye[pass][(size_t)s * 16 * LEVELS * 3 + e], p, t)) {
                        table[s * ncol + t] |= 1 << pass;
                        break;
                    }
                }
            }
        }
        if (s % nx == nx - 1) {
            fprintf(stderr, "row %d/%d\n", s / nx + 1, nz);
        }
    }
    f = fopen(argv[2], "wb");
    fwrite(table, 1, (size_t)ncol * ncol, f);
    fclose(f);
    return 0;
}
