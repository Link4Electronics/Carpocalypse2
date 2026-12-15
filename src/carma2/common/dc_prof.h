/* Dreamcast: time per game section, averaged by dc_stats.c and shown on the race meter. */
#ifndef CARPOCALYPSE2_DC_PROF_H
#define CARPOCALYPSE2_DC_PROF_H

#ifdef __DREAMCAST__
#include <kos/timer.h>

enum {
    eDCProf_ai,      /* MungeAIWorld */
    eDCProf_peds,    /* MungePedestrians */
    eDCProf_physics, /* ApplyPhysicsToCars */
    eDCProf_crush,   /* CrushBendFlapRend */
    eDCProf_track,   /* ProcessTrack */
    eDCProf_cars,    /* gNon_track_actor: cars, peds, props */
    eDCProf_shadows, /* RenderShadows */
    eDCProf_effects, /* limbs, lollipops, sparks, smoke, rays */
    eDCProf_render,  /* RenderAFrame, all of it */
    eDCProf_pass,    /* DoACompleteRenderPass: the 3D scene */
    eDCProf_swap,    /* PDScreenBufferSwap */
    eDCProf_hud,     /* tinted polys, headups, instruments, powerups */
    eDCProf_meter,   /* DCRaceFrame: this meter */
    eDCProf_count
};

extern uint64_t gDCProfUs[eDCProf_count];

#define DC_PROF(k, stmt)                                     \
    do {                                                     \
        const uint64_t dc_prof_at_ = timer_us_gettime64();   \
        stmt;                                                \
        gDCProfUs[k] += timer_us_gettime64() - dc_prof_at_;  \
    } while (0)
#else
#define DC_PROF(k, stmt) stmt
#endif

#endif
