/* Dreamcast: the level's depth cue as PVR table fog on the 3D world. */
#include <kos.h>
#include <stdio.h>
#include <string.h>

extern int gDCFogOn; /* dcrend/video.c: world polygons are being drawn */

/* The registers are written here with integers, not through pvr_fog_table_color / pvr_fog_far_depth /
 * pvr_fog_table_custom: KOS is built -m4-single and the game -m4-single-only, so float arguments reach a
 * KOS function in another order (the channels came out swapped and its alpha was a channel, which scales the
 * whole table). Same encodings as KOS's pvr_fog.c. */
/* In-game tuner (L+R+Y, dc_input.c): the fog values by hand, to find by eye what the retail game does. */
enum { T_R, T_G, T_B, T_A, T_START, T_END, T_CURVE, T_DENS, T_COUNT };
static int gTune_on, gTune_sel, gTune_set;
#define FOG_DENSER 1.0f /* solid fog at the end of the view: 1.87 (chosen by eye) made it solid at ~1.07x the retail reach, which hid the whole LOD1 band */
static unsigned gTune_gen;
static float gTune[T_COUNT] = { 128, 128, 128, 255, 5, 70, 1, FOG_DENSER };
static const char* const kTune_name[T_COUNT] = { "R", "G", "B", "A", "INICIO m", "FIN m", "CURVA 0=lin 1=log", "DENS x" };
static const float kTune_step[T_COUNT] = { 1, 1, 1, 1, 0.5f, 0.5f, 0.05f, 0.1f };
static const float kTune_min[T_COUNT] = { 0, 0, 0, 0, 0.5f, 1, 0, 0.005f };
static const float kTune_max[T_COUNT] = { 255, 255, 255, 255, 400, 800, 1, 200 };

/* The second page of the same combination: how far each level of detail reaches, as a
 * multiple of the retail draw distance. LOD0 is the full detail, LOD1 the whole view
 * (the far models between both), CUTOUT where track columns stop being drawn. Kept while the page is closed. */
extern float gDCLod0Mult, gDCLodMult, gDCCutMult, gDCBaseReach; /* graphics.c */
static int gDist_on, gDist_sel;

static void DistanceAdjust(int pSel, int pAdjust, int pReset) {
    float* v;

    if (pReset) {
        gDCLod0Mult = 1.0f;
        gDCLodMult = 2.0f;
        gDCCutMult = 2.0f;
    }
    gDist_sel = (gDist_sel + pSel + 3) % 3;
    v = gDist_sel == 0 ? &gDCLod0Mult : gDist_sel == 1 ? &gDCLodMult : &gDCCutMult;
    *v += pAdjust * 0.25f;
    *v = *v < 0.5f ? 0.5f : *v > 6.0f ? 6.0f : *v;
}

/* pToggle goes off -> fog -> distances -> off, pSel moves the selection, pAdjust (+1/-1, times pMult) changes it, pReset goes back to the level's values */
void DCFogTuneEdit(int pToggle, int pSel, int pAdjust, int pReset, float pMult) {
    if (pToggle) {
        if (gTune_on) {
            gTune_on = 0;
            gDist_on = 1;
        } else if (gDist_on) {
            gDist_on = 0;
        } else {
            gTune_on = 1;
        }
        gTune_set = 0;
        gTune_gen++;
        return;
    }
    if (gDist_on) {
        DistanceAdjust(pSel, pAdjust, pReset);
        gTune_gen++;
        return;
    }
    if (pReset) {
        gTune_set = 0;
        gTune[T_CURVE] = 1;
        gTune[T_DENS] = FOG_DENSER;
        gTune[T_A] = 255;
    }
    gTune_sel = (gTune_sel + pSel + T_COUNT) % T_COUNT;
    if (pAdjust) {
        float v = gTune_sel == T_DENS ? gTune[T_DENS] * (1.0f + pAdjust * pMult * 0.05f) /* a scale: by percent */
                                      : gTune[gTune_sel] + pAdjust * pMult * kTune_step[gTune_sel];

        gTune[gTune_sel] = v < kTune_min[gTune_sel] ? kTune_min[gTune_sel] : v > kTune_max[gTune_sel] ? kTune_max[gTune_sel] : v;
    }
    gTune_gen++;
}

/* Overrides the level's fog while the tuner is on (the first frame it takes the level's values as the start). */
void DCFogTuneApply(int* pColour, float* pStart, float* pEnd) {
    if (!gTune_on) {
        return;
    }
    if (!gTune_set) {
        gTune_set = 1;
        gTune[T_R] = (float)((*pColour >> 16) & 255);
        gTune[T_G] = (float)((*pColour >> 8) & 255);
        gTune[T_B] = (float)(*pColour & 255);
        gTune[T_START] = *pStart;
        gTune[T_END] = *pEnd;
    }
    if (gTune[T_END] < gTune[T_START] + 0.5f) {
        gTune[T_END] = gTune[T_START] + 0.5f;
    }
    *pColour = ((int)gTune[T_R] << 16) | ((int)gTune[T_G] << 8) | (int)gTune[T_B];
    *pStart = gTune[T_START];
    *pEnd = gTune[T_END];
}

/* Row pRow of the on-screen list, 0 when there are no more (or the tuner is off). */
int DCFogTuneLine(int pRow, char* pOut, int pSize) {
    if (gDist_on) {
        if (pRow == 0) {
            snprintf(pOut, pSize, "DISTANCIA L+R: Y sale X base");
        } else if (pRow <= 3) {
            const float m = pRow == 1 ? gDCLod0Mult : pRow == 2 ? gDCLodMult : gDCCutMult;

            snprintf(pOut, pSize, "%c%s x%.2f %.0fm", pRow - 1 == gDist_sel ? '>' : ' ',
                pRow == 1 ? "LOD0 detalle" : pRow == 2 ? "LOD1 vista" : "CUTOUT", m, m * gDCBaseReach);
        }
        return pRow <= 3;
    }
    if (!gTune_on || pRow > T_COUNT) {
        return 0;
    }
    if (pRow == 0) {
        snprintf(pOut, pSize, "NIEBLA L+R: Y sale X nivel");
    } else {
        snprintf(pOut, pSize, "%c%s %.2f", pRow - 1 == gTune_sel ? '>' : ' ', kTune_name[pRow - 1], gTune[pRow - 1]);
    }
    return 1;
}

static void FogDensity(float pFar) {
    union {
        float f;
        uint32_t u;
    } v;

    v.f = pFar;
    PVR_SET(PVR_FOG_DENSITY, 0x8000 | ((v.u >> 8) & 0x7f00) | ((((v.u >> 23) & 0xff) - 127) & 0xff));
}

/* log2 without libm: libm is built like KOS (-m4-single), and logf(x) called from here would read x from
 * the wrong register, which left a table of garbage. Exponent from the bits, polynomial for the mantissa
 * (error below 1e-4, far under the 8 bits of the table). */
static float Log2(float pX) {
    union {
        float f;
        uint32_t u;
    } v;
    float m;

    v.f = pX;
    m = (float)(int)((v.u >> 23) & 0xff) - 127.0f;
    v.u = (v.u & 0x7fffff) | 0x3f800000;
    return m + (-1.7417939f + (2.8212026f + (-1.4699568f + (0.44717955f - 0.056570851f * v.f) * v.f) * v.f) * v.f);
}

/* Fog from pStart (none) to pEnd (solid) as the retail 3dfx driver builds it (3dfx_win.bdd):
 * its table ramps evenly over Glide's entries, which are spaced logarithmically in depth, so the
 * fog grows with log(depth). Entry 0 of the PVR table is the distance pEnd,
 * entry k is pEnd / (2^(k/16) * (16 + k%16) / 16).
 * (KOS's pvr_fog_table_linear reads past its table when start > end / 2.) */
static float Alpha(void) {
    return gTune_on ? gTune[T_A] : 255.0f;
}

static void FogTable(float pStart, float pEnd) {
    float table[129];
    int k;

    for (k = 0; k <= 128; k++) {
        float depth = pEnd * 16.0f / ((1 << (k >> 4)) * (16 + (k & 15)));
        float f = depth > pStart ? Log2(depth / pStart) / Log2(pEnd / pStart) : 0.0f;

        if (gTune_on && gTune[T_CURVE] < 1.0f) { /* linear to log */
            const float lin = depth > pStart ? (depth - pStart) / (pEnd - pStart) : 0.0f;

            f = lin + (f - lin) * gTune[T_CURVE];
        }

        table[k] = f < 0.0f ? 0.0f : f > 1.0f ? 1.0f : f;
    }
    FogDensity(pEnd / (gTune_on ? gTune[T_DENS] : FOG_DENSER)); /* the register is a distance: denser = nearer */
    {
        uint32_t idx, i, valh = (uint32_t)(Alpha() * table[0]) & 0xff;

        for (idx = PVR_FOG_TABLE_BASE, i = 1; i <= 128; idx += 4, i++) {
            const uint32_t vall = (uint32_t)(Alpha() * table[i]) & 0xff;

            PVR_SET(idx, ((valh << 8) & 0xff00) + vall);
            valh = vall;
        }
    }
}

/* Starts the fogged part of a frame. pColour is 0xRRGGBB. */
void DCFogWorldBegin(int pColour, float pStart, float pEnd) {
    static int last_colour = -1;
    static float last_start, last_end;
    static unsigned last_gen;

    if (pEnd <= pStart || pStart <= 0.0f) {
        return;
    }
    if (pColour != last_colour || pStart != last_start || pEnd != last_end || gTune_gen != last_gen) { /* registers: only on a change */
        last_colour = pColour;
        last_start = pStart;
        last_end = pEnd;
        last_gen = gTune_gen;
        PVR_SET(PVR_FOG_TABLE_COLOR, 0xff000000u | (uint32_t)pColour);
        FogTable(pStart, pEnd);
    }
    gDCFogOn = 1;
}

void DCFogWorldEnd(void) {
    gDCFogOn = 0;
}

int DCFogTuneActive(void) {
    return gTune_on;
}
