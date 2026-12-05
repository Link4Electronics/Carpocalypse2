/* Dreamcast measurement build (CARPOCALYPSE2_DC_LODTEST, docs/dc-culling-lod-plan.md, phase 1).
 * The world pass alternates, frame by frame, between four modes:
 *   0 1x without the column view cull     1 1x with it
 *   2 3x, far models, without the cull    3 3x, far models, with it
 * "out"/"outus": columns outside the view and, in the modes without the cull, their time.
 * "Far" is a column whose centre lies beyond the 1x visible distance. Every 20 frames of a
 * mode it prints one [lod] line of per-frame averages on the serial console. */
#ifdef CARPOCALYPSE2_DC_LODTEST
#include <kos.h>
#include <stdio.h>
#include <string.h>

#include <brender/brender.h>

#include "globvars.h"

extern size_t gDCListPeak[2];         /* dcrend/video.c */
extern unsigned gDCStat[3];           /* dcrend/gstored.c: groups, vertices, faces */
extern float gDCSizeCull;             /* dcrend/video.c */
int DCTrackListFull(void);            /* dcrend/video.c */

#define WINDOW 20

typedef struct {
    unsigned frames;
    double world, near_us, far_us;               /* microseconds */
    double op, tr;                               /* bytes at the end of the frame */
    double opnear, opfar;                        /* bytes the columns added */
    double peak;                                 /* highest opaque list of the window */
    double cols_near, cols_far, cut_full, cut_far;
    double stat[2][3];                           /* [near, far][groups, vertices, faces] */
    double all[3];                               /* the whole world pass */
    double swapped;                              /* columns drawn with their far model */
    double out, out_us;                          /* columns outside the view */
} tSum;

extern float gDCLodMult; /* graphics.c */
extern unsigned gDCFarSwapped; /* brucetrk.c */
void DCTrackAdd(br_actor* pActor, tTrack_spec* pSpec, int pX, int pZ, br_matrix34* pCamera); /* brucetrk.c */
static int gMode;
static unsigned gFrame;
static float gFar2;
static uint64_t gWorld_at;
static tSum gSum[4];
static size_t gOp, gTr;
static double gFrame_near_us, gFrame_far_us, gFrame_opnear, gFrame_opfar;
static unsigned gFrame_cols[2], gFrame_cut_full, gFrame_cut_far;
static unsigned gFrame_stat[2][3];
static unsigned gFrame_out;
static double gFrame_out_us;
extern int gDCColCull; /* brucetrk.c */
int DCColumnCulled(const tTrack_spec* pSpec, int pX, int pZ);

void DCLodFrameBegin(float pYon1x) {
    gMode = (int)(gFrame++ & 3);
    gDCLodMult = gMode & 2 ? 3.0f : 1.0f;
    gDCColCull = gMode & 1;
    gFrame_out = 0;
    gFrame_out_us = 0;
    gFar2 = pYon1x * pYon1x;
    gDCListPeak[0] = gDCListPeak[1] = 0;
    gOp = gTr = 0;
    gFrame_near_us = gFrame_far_us = gFrame_opnear = gFrame_opfar = 0;
    memset(gFrame_cols, 0, sizeof(gFrame_cols));
    memset(gFrame_stat, 0, sizeof(gFrame_stat));
    gFrame_cut_full = gFrame_cut_far = 0;
    gDCStat[0] = gDCStat[1] = gDCStat[2] = 0;
    gDCFarSwapped = 0;
    gWorld_at = timer_us_gettime64();
}

int DCLodFull(void) {
    if (DCTrackListFull()) {
        gFrame_cut_full++;
        return 1;
    }
    return 0;
}

void DCLodAdd(br_actor* pActor, tTrack_spec* pSpec, int pX, int pZ, br_matrix34* pCamera) {
    const float dx = pSpec->origin_x + (pX + 0.5f) * pSpec->column_size_x - pCamera->m[3][0];
    const float dz = pSpec->origin_z + (pZ + 0.5f) * pSpec->column_size_z - pCamera->m[3][2];
    const int far = dx * dx + dz * dz > gFar2;
    uint64_t start;
    unsigned before[3];
    size_t op;
    double us;

    const int out = DCColumnCulled(pSpec, pX, pZ);

    gFrame_out += out;
    memcpy(before, gDCStat, sizeof(before));
    gDCListPeak[0] = gDCListPeak[1] = 0;
    start = timer_us_gettime64();
    DCTrackAdd(pActor, pSpec, pX, pZ, pCamera);
    us = (double)(timer_us_gettime64() - start);
    gFrame_out_us += out ? us : 0;
    op = gDCListPeak[0];
    if (op > gOp) {
        gFrame_opnear += far ? 0 : (double)(op - gOp);
        gFrame_opfar += far ? (double)(op - gOp) : 0;
        gOp = op;
    }
    if (gDCListPeak[1] > gTr) {
        gTr = gDCListPeak[1];
    }
    if (far) {
        gFrame_far_us += us;
    } else {
        gFrame_near_us += us;
    }
    gFrame_cols[far]++;
    gFrame_stat[far][0] += gDCStat[0] - before[0];
    gFrame_stat[far][1] += gDCStat[1] - before[1];
    gFrame_stat[far][2] += gDCStat[2] - before[2];
}

void DCLodFrameEnd(void) {
    tSum* s = &gSum[gMode];
    const double n = WINDOW;
    int i;

    if (gDCListPeak[0] > gOp) {
        gOp = gDCListPeak[0];
    }
    if (gDCListPeak[1] > gTr) {
        gTr = gDCListPeak[1];
    }
    s->frames++;
    s->swapped += gDCFarSwapped;
    s->out += gFrame_out;
    s->out_us += gFrame_out_us;
    s->world += (double)(timer_us_gettime64() - gWorld_at);
    s->near_us += gFrame_near_us;
    s->far_us += gFrame_far_us;
    s->op += (double)gOp;
    s->tr += (double)gTr;
    s->opnear += gFrame_opnear;
    s->opfar += gFrame_opfar;
    if ((double)gOp > s->peak) {
        s->peak = (double)gOp;
    }
    s->cols_near += gFrame_cols[0];
    s->cols_far += gFrame_cols[1];
    s->cut_full += gFrame_cut_full;
    s->cut_far += gFrame_cut_far;
    for (i = 0; i < 3; i++) {
        s->stat[0][i] += gFrame_stat[0][i];
        s->stat[1][i] += gFrame_stat[1][i];
        s->all[i] += gDCStat[i];
    }
    if (s->frames == WINDOW) {
        printf("[lod] m%d world %.0f near %.0f far %.0f op %.0f opnear %.0f opfar %.0f pk %.0f tr %.0f colsN %.1f colsF %.1f "
               "cutfull %.1f cutfar %.1f gN %.0f vN %.0f fN %.0f gF %.0f vF %.0f fF %.0f gA %.0f vA %.0f fA %.0f sw %.1f out %.1f outus %.0f\n",
            gMode, s->world / n, s->near_us / n, s->far_us / n, s->op / n, s->opnear / n, s->opfar / n, s->peak, s->tr / n,
            s->cols_near / n, s->cols_far / n, s->cut_full / n, s->cut_far / n, s->stat[0][0] / n, s->stat[0][1] / n,
            s->stat[0][2] / n, s->stat[1][0] / n, s->stat[1][1] / n, s->stat[1][2] / n, s->all[0] / n, s->all[1] / n,
            s->all[2] / n, s->swapped / n,
            s->out / n, s->out_us / n);
        memset(s, 0, sizeof(*s));
    }
}
#endif
