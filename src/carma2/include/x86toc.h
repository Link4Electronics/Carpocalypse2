/* Machine model used by the functions that tools/x86toc.py translates from the retail code. */
#ifndef X86TOC_H
#define X86TOC_H

#ifndef CARPOCALYPSE2_MATCHING
#include <math.h>
#include <stdint.h>

typedef uint32_t __attribute__((may_alias)) x86_u32;
typedef uint16_t __attribute__((may_alias)) x86_u16;
typedef float __attribute__((may_alias)) x86_f32;
/* the retail stack only aligns doubles to 4 bytes */
typedef double __attribute__((may_alias, aligned(4))) x86_f64;

#define PTR(a) ((void*)(uintptr_t)(uint32_t)(a))
#define ADDR(s) ((uint32_t)(uintptr_t) & (s))
#define M32(a) (*(x86_u32*)PTR(a))
#define M16(a) (*(x86_u16*)PTR(a))
#define M8(a) (*(uint8_t*)PTR(a))
#define FS(a) (*(x86_f32*)PTR(a))
#define FD(a) (*(x86_f64*)PTR(a))

/* flags: "cmp" keeps both operands, other instructions compare their result with zero */
#define X87_STATE                              \
    double x87[8] = { 0 };                     \
    unsigned int top = 0;                      \
    int32_t fl_a = 0, fl_b = 0;                \
    uint32_t fl_ua = 0, fl_ub = 0;             \
    uint32_t sw = 0;                           \
    int cf = 0

#define FLAGS_CMP(a, b, bits)                                 \
    do {                                                      \
        fl_a = (int##bits##_t)(a);                            \
        fl_b = (int##bits##_t)(b);                            \
        fl_ua = (uint##bits##_t)(a);                          \
        fl_ub = (uint##bits##_t)(b);                          \
        cf = fl_ua < fl_ub;                                   \
    } while (0)
#define FLAGS_RESULT(r, bits)                                 \
    do {                                                      \
        fl_a = (int##bits##_t)(r);                            \
        fl_b = 0;                                             \
        fl_ua = (uint##bits##_t)(r);                          \
        fl_ub = 0;                                            \
    } while (0)
#define CC_E (fl_ua == fl_ub)
#define CC_L (fl_a < fl_b)
#define CC_LE (fl_a <= fl_b)
#define CC_B (fl_ua < fl_ub)
#define CC_BE (fl_ua <= fl_ub)
#define CC_S (fl_a - fl_b < 0)

#define ST(i) x87[(top + (i)) & 7]
#define FPUSH(v)                 \
    do {                         \
        double v_ = (v);         \
        top = (top - 1) & 7;     \
        x87[top] = v_;           \
    } while (0)
#define FPOP() (top = (top + 1) & 7)
/* status word bits C0 (less), C2 (unordered), C3 (equal) */
#define FCOM(v)                                                                      \
    do {                                                                             \
        double a_ = ST(0), b_ = (v);                                                 \
        sw = (a_ > b_) ? 0u : (a_ < b_) ? 0x100u : (a_ == b_) ? 0x4000u : 0x4500u;   \
    } while (0)
#endif

#endif
