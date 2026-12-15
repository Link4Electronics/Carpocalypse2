/* RqBackSub: sh4/physics.S against the C, bit for bit. In sh-elf-run, exit code 0:
 * sh-elf-gcc -ml -m4-single-only -O3 -ffreestanding -nostartfiles -nostdlib -Wl,-e,start -Wl,-Ttext=0x10000 -DC2_ASM_RqBackSub sh4_sim_crt.S sh4_rqbacksub.c ../../src/carma2/common/sh4/physics.S -lgcc */
static int memcmp_(const void* a, const void* b, unsigned n) { const unsigned char* x = a; const unsigned char* y = b; while (n--) if (*x++ != *y++) return 1; return 0; }
#define memcmp memcmp_
void RqBackSub(const float* pR, const float* pQ, const float* pRhs, float* pX, int pDim);
__attribute__((noinline)) static void Ref(const float* pR, const float* pQ, const float* pRhs, float* pX, int pDim) {
    float intermediate[100], sum; int i, j;
    intermediate[0] = pRhs[0] / pR[0];
    for (i = 1; i < pDim; i++) {
        sum = 0.0f;
        for (j = 0; j < i; j++) sum += intermediate[j] * pR[i * pDim + j];
        intermediate[i] = (pRhs[i] - sum) / pR[i * pDim + i];
    }
    for (i = 0; i < pDim; i++) {
        pX[i] = pQ[i] * intermediate[0];
        for (j = 1; j < pDim; j++) pX[i] += intermediate[j] * pQ[j * pDim + i];
    }
}
static float R[10000], Q[10000], B[100], X[101], Y[101];
static unsigned seed = 1;
static float Rnd(void) { seed = seed * 1103515245u + 12345u; return (int)(seed >> 16) / 4096.0f - 8.0f + 0.001f; }
volatile int result;
int main(void) {
    int n, i, k;
    for (k = 0; k < 3; k++) for (n = 1; n <= 100; n += (k ? 7 : 1)) {
        for (i = 0; i < n * n; i++) { R[i] = Rnd(); Q[i] = Rnd() / 8; }
        for (i = 0; i < n; i++) { B[i] = Rnd(); R[i * n + i] += R[i * n + i] < 0 ? -20 : 20; }
        for (i = 0; i <= n; i++) X[i] = Y[i] = 1234.0f;
        Ref(R, Q, B, X, n); RqBackSub(R, Q, B, Y, n);
        if (memcmp(X, Y, sizeof(float) * (n + 1)) != 0) return n;
    }
    return 0;
}
