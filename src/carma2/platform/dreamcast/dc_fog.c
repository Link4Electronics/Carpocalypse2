/* Dreamcast: the level's depth cue as PVR table fog on the 3D world. */
#include <kos.h>
#include <math.h>
#include <string.h>

extern int gDCFogOn; /* dcrend/video.c: world polygons are being drawn */

/* KOS is built -m4-single and the game -m4-single-only (the toolchain has no other multilib):
 * float arguments reach a KOS function swapped in pairs. These two are the only KOS functions
 * with float parameters the game calls; any new one needs the same treatment. */
#ifdef __SH4_SINGLE_ONLY__
/* the same symbols, declared in the order the game must pass the arguments */
extern void KosFogColourSwapped(float r, float a, float b, float g) __asm__("_pvr_fog_table_color");
extern void KosFogDepthSwapped(float unused, float d) __asm__("_pvr_fog_far_depth");
#define KosFogColour(a, r, g, b) KosFogColourSwapped(r, a, b, g)
#define KosFogDepth(d) KosFogDepthSwapped(0.0f, d)
#else
#define KosFogColour pvr_fog_table_color
#define KosFogDepth pvr_fog_far_depth
#endif

/* Fog from pStart (none) to pEnd (solid) as the retail 3dfx driver builds it (3dfx_win.bdd):
 * its table ramps evenly over Glide's entries, which are spaced logarithmically in depth, so the
 * fog grows with log(depth). Entry 0 of the PVR table is the distance pEnd,
 * entry k is pEnd / (2^(k/16) * (16 + k%16) / 16).
 * (KOS's pvr_fog_table_linear reads past its table when start > end / 2.) */
static void FogTable(float pStart, float pEnd) {
    float table[129];
    int k;

    for (k = 0; k <= 128; k++) {
        float depth = pEnd * 16.0f / ((1 << (k >> 4)) * (16 + (k & 15)));
        float f = depth > pStart ? logf(depth / pStart) / logf(pEnd / pStart) : 0.0f;

        table[k] = f < 0.0f ? 0.0f : f > 1.0f ? 1.0f : f;
    }
    KosFogDepth(pEnd);
    pvr_fog_table_custom(table);
}

/* Starts the fogged part of a frame. pColour is 0xRRGGBB. */
void DCFogWorldBegin(int pColour, float pStart, float pEnd) {
    static int last_colour = -1;
    static float last_start, last_end;

    if (pEnd <= pStart || pStart <= 0.0f) {
        return;
    }
    if (pColour != last_colour || pStart != last_start || pEnd != last_end) { /* registers: only on a change */
        last_colour = pColour;
        last_start = pStart;
        last_end = pEnd;
        KosFogColour(1.0f, ((pColour >> 16) & 255) / 255.0f, ((pColour >> 8) & 255) / 255.0f,
            (pColour & 255) / 255.0f);
        FogTable(pStart, pEnd);
    }
    gDCFogOn = 1;
}

void DCFogWorldEnd(void) {
    gDCFogOn = 0;
}
