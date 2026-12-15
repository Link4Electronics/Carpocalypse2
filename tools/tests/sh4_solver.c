/* FUN_004b77b0, FUN_004c5830 and FUN_004c4f40: sh4/physics.S against the C, bit
 * for bit. In sh-elf-run, exit code 0:
 * sh-elf-gcc -ml -m4-single-only -O2 -fno-strict-aliasing -fno-math-errno -ffreestanding -nostartfiles -nostdlib
 *   -Wl,-e,start -Wl,-Ttext=0x10000 -DC2_ASM_FUN_004b77b0 -DC2_ASM_FUN_004c5830 -DC2_ASM_FUN_004c4f40
 *   sh4_sim_crt.S sh4_solver.c ../../src/carma2/common/sh4/physics.S -lm -lgcc
 * sh4_solver_ref.h holds the C bodies as they are in physics.c. */
#include <stddef.h>
#include <stdint.h>

void* memset(void* p, int c, size_t n) { unsigned char* d = p; while (n--) *d++ = c; return p; }
static int Differ(const void* a, const void* b, unsigned n) { const unsigned char* x = a; const unsigned char* y = b; while (n--) if (*x++ != *y++) return 1; return 0; }

typedef float br_scalar;
typedef unsigned char tU8;
typedef unsigned int tU32;
typedef unsigned int undefined4;
typedef struct { float v[3]; } br_vector3;
typedef struct { char a[116]; br_vector3 omega; char b[296]; br_vector3 velocity_car_space; } tPhysics_object;
typedef struct {
    int x0;
    tPhysics_object *object1, *object2;
    int x1[2];
    br_vector3 anchor1, anchor2, axis1, axis2;
    char x2[24];
    int field_0x5c;
} tPhysics_joint_data;
enum { eJoint_limit_11 = 11 };
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define fabs(x) __builtin_fabs(x)
#define fabsf(x) __builtin_fabsf(x)
#define sqrt(x) __builtin_sqrt(x)
#define sqrtf(x) __builtin_sqrtf(x)
static const float gFLOAT_0058a8b8 = 0.0f;
static const double gDOUBLE_0058a8c0 = 0.0;

#include "sh4_solver_ref.h"

void FUN_004b77b0(int* pDestination, int* pJoint_data, int pCount);
int FUN_004c5830(int pMatrix, int pSize, undefined4* pQMatrix);
void FUN_004c4f40(void* pA, undefined4 pArg1, int pCount, void* pB, void* pTableArg);

static unsigned seed = 1;
static unsigned Next(void) { seed = seed * 1103515245u + 12345u; return seed >> 16; }
static float Rnd(void) { return (int)Next() / 4096.0f - 8.0f + 0.001f; }
static void Fill(float* p, int n) { while (n--) *p++ = Rnd(); }

#define N 40
static float A[2][N * 100 + 1], B[2][N * 100 + 1], S[N * 100];
volatile int result;

static int TestVelocities(void) {
    static tPhysics_object object[8];
    static tPhysics_joint_data joint[32];
    static int rows[32];
    static float out[2][33];
    int round, i, k;

    for (round = 0; round < 200; round++) {
        for (i = 0; i < 8; i++) {
            for (k = 0; k < 3; k++) {
                object[i].omega.v[k] = Rnd();
                object[i].velocity_car_space.v[k] = Rnd();
            }
        }
        for (i = 0; i < 32; i++) {
            Fill(joint[i].anchor1.v, 12);
            joint[i].object1 = &object[Next() % 8];
            joint[i].object2 = Next() % 3 ? &object[Next() % 8] : 0;
            joint[i].field_0x5c = Next() % 3 ? (int)(Next() % 11) : 11;
            rows[i] = (int)(uintptr_t)&joint[Next() % 32];
        }
        for (i = 0; i <= 32; i++) out[0][i] = out[1][i] = 1234.0f;
        k = round % 33;
        Ref_FUN_004b77b0((int*)out[0], rows, k);
        FUN_004b77b0((int*)out[1], rows, k);
        if (Differ(out[0], out[1], sizeof(out[0]))) return 1;
    }
    return 0;
}

static int TestDecompose(void) {
    int round, n, i, k;

    for (round = 0; round < 4; round++) {
        for (n = 0; n <= N; n += (n < 8 ? 1 : 5)) {
            Fill(A[0], n * n);
            /* some all-zero rows, zero entries and negative diagonals */
            if (round == 1 && n > 1) for (i = 0; i < n; i++) A[0][(n / 2) * n + i] = 0.0f;
            if (round == 2) for (i = 0; i < n * n; i++) if (Next() & 1) A[0][i] = 0.0f;
            for (i = 0; i < n * n + 1; i++) { A[1][i] = A[0][i]; B[0][i] = B[1][i] = 1234.0f; }
            i = Ref_FUN_004c5830((int)(uintptr_t)A[0], n, (undefined4*)B[0]);
            k = FUN_004c5830((int)(uintptr_t)A[1], n, (undefined4*)B[1]);
            if (i != k) return 1;
            if (Differ(A[0], A[1], (n * n + 1) * 4) || Differ(B[0], B[1], (n * n + 1) * 4)) return 2;
        }
    }
    return 0;
}

static int TestAddRow(void) {
    static tU8 table[N];
    int round, n, i;

    for (round = 0; round < 4; round++) {
        for (n = 0; n < N; n += (n < 8 ? 1 : 5)) {
            Fill(A[0], N * 100);
            Fill(B[0], N * 100);
            Fill(S, N * 100);
            for (i = 0; i < N; i++) table[i] = Next() % N;
            if (round == 1) for (i = 0; i < N * 100; i++) if (Next() & 1) S[i] = 0.0f;
            if (round == 2) for (i = 0; i < n; i++) A[0][i * 101] = 0.0f;
            for (i = 0; i <= N * 100; i++) { A[1][i] = A[0][i]; B[1][i] = B[0][i]; }
            Ref_FUN_004c4f40(A[0], (undefined4)(uintptr_t)S, n, B[0], table);
            FUN_004c4f40(A[1], (undefined4)(uintptr_t)S, n, B[1], table);
            if (Differ(A[0], A[1], sizeof(A[0])) || Differ(B[0], B[1], sizeof(B[0]))) return 1;
        }
    }
    return 0;
}

int main(void) {
    int r;
    if ((r = TestVelocities())) return 10 + r;
    if ((r = TestDecompose())) return 20 + r;
    if ((r = TestAddRow())) return 30 + r;
    return 0;
}
