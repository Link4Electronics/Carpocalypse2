/* What the sh-elf-run comparisons of assembly against C share (no libc). */
#include <stddef.h>
#include <stdint.h>

void* memset(void* p, int c, size_t n) { unsigned char* d = p; while (n--) *d++ = c; return p; }
void* memcpy(void* p, const void* q, size_t n) { unsigned char* d = p; const unsigned char* s = q; while (n--) *d++ = *s++; return p; }
static int Differ(const void* a, const void* b, unsigned n) { const unsigned char* x = a; const unsigned char* y = b; while (n--) if (*x++ != *y++) return 1; return 0; }

typedef float br_scalar;
typedef unsigned char tU8;
typedef unsigned short tU16;
typedef unsigned int tU32;
typedef unsigned int undefined4;
typedef struct { float v[3]; } br_vector3;
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define fabs(x) __builtin_fabs(x)
#define fabsf(x) __builtin_fabsf(x)
#define sqrt(x) __builtin_sqrt(x)
#define sqrtf(x) __builtin_sqrtf(x)
#define BrVector3Sub(d, a, b) do { (d)->v[0] = (a)->v[0] - (b)->v[0]; (d)->v[1] = (a)->v[1] - (b)->v[1]; (d)->v[2] = (a)->v[2] - (b)->v[2]; } while (0)
#define BrVector3Add(d, a, b) do { (d)->v[0] = (a)->v[0] + (b)->v[0]; (d)->v[1] = (a)->v[1] + (b)->v[1]; (d)->v[2] = (a)->v[2] + (b)->v[2]; } while (0)
#define BrVector3Scale(d, a, s) do { (d)->v[0] = (a)->v[0] * (s); (d)->v[1] = (a)->v[1] * (s); (d)->v[2] = (a)->v[2] * (s); } while (0)
#define BrVector3Dot(a, b) ((a)->v[0] * (b)->v[0] + (a)->v[1] * (b)->v[1] + (a)->v[2] * (b)->v[2])
#define BrVector3LengthSquared(a) BrVector3Dot(a, a)
#define BrVector3Cross(d, a, b) do { (d)->v[0] = (a)->v[1] * (b)->v[2] - (a)->v[2] * (b)->v[1]; \
    (d)->v[1] = (a)->v[2] * (b)->v[0] - (a)->v[0] * (b)->v[2]; (d)->v[2] = (a)->v[0] * (b)->v[1] - (a)->v[1] * (b)->v[0]; } while (0)

static unsigned seed = 1;
static unsigned Next(void) { seed = seed * 1103515245u + 12345u; return seed >> 16; }
static float Rnd(void) { return (int)Next() / 4096.0f - 8.0f + 0.001f; }
static void Fill(float* p, int n) { while (n--) *p++ = Rnd(); }
static void Fill1234(float* p, int n) { while (n--) *p++ = 1234.0f; }
/* random vectors; some rounds with small whole numbers, for ties and zeros */
static void Vectors(br_vector3* p, int n, int round) {
    int i;
    for (i = 0; i < n * 3; i++) (&p->v[0])[i] = round % 3 == 2 ? (float)((int)(Next() % 5) - 2) : Rnd();
}
