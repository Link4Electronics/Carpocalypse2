/* Dreamcast: the level's depth cue as PVR table fog on the 3D world. */
#include <kos.h>
#include <string.h>

extern int gDCFogOn; /* dcrend/video.c: world polygons are being drawn */

/* Linear fog from pStart (none) to pEnd (solid), as the retail hardware driver
 * builds it (RecalculateFog). Entry 0 of the PVR table is the distance pEnd,
 * entry k is pEnd / (2^(k/16) * (16 + k%16) / 16).
 * (KOS's pvr_fog_table_linear reads past its table when start > end / 2.) */
static void FogTable(float pStart, float pEnd) {
    float table[129];
    int k;

    for (k = 0; k <= 128; k++) {
        float depth = pEnd * 16.0f / ((1 << (k >> 4)) * (16 + (k & 15)));
        float f = (depth - pStart) / (pEnd - pStart);

        table[k] = f < 0.0f ? 0.0f : f > 1.0f ? 1.0f : f;
    }
    pvr_fog_far_depth(pEnd);
    pvr_fog_table_custom(table);
}

/* Starts the fogged part of a frame. pColour is 0xRRGGBB. */
void DCFogWorldBegin(int pColour, float pStart, float pEnd) {
    static int last_colour = -1;
    static float last_start, last_end;

    if (pEnd <= pStart) {
        return;
    }
    if (pColour != last_colour || pStart != last_start || pEnd != last_end) { /* registers: only on a change */
        last_colour = pColour;
        last_start = pStart;
        last_end = pEnd;
        pvr_fog_table_color(1.0f, ((pColour >> 16) & 255) / 255.0f, ((pColour >> 8) & 255) / 255.0f,
            (pColour & 255) / 255.0f);
        FogTable(pStart, pEnd);
    }
    gDCFogOn = 1;
}

void DCFogWorldEnd(void) {
    gDCFogOn = 0;
}
