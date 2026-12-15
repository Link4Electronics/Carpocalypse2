#ifndef _VIDEO_H_
#define _VIDEO_H_

#include <dc/pvr.h>

#include "shader_data.h"

/* Overlay texture: smallest power-of-two size that holds a 640x480 screen. */
#define DC_OVERLAY_TEX_W 1024
#define DC_OVERLAY_TEX_H 512
/* texels stored per row and rows stored: a stride texture, so only the screen's
 * 640x480 takes video memory (600 KB instead of 1 MB) */
#define DC_OVERLAY_STRIDE 640
#define DC_OVERLAY_ROWS 480

/* The game's "transparent" colour in the 2D back buffer (RGB565 magenta):
 * where it is set, the 3D scene shows through the overlay. */
#define DC_OVERLAY_KEY 0xF81F

/* Depth (1/w) used for geometry forced behind or in front of the scene, and
 * for the 2D overlay, which is always on top. */
#define DC_Z_BACK 1.0e-6f
#define DC_Z_FRONT 1.0e5f
#define DC_Z_OVERLAY 1.0e6f

typedef struct _VIDEO {
    /* CPU back buffer shared by every offscreen pixelmap (RGB565). The game
     * draws its 2D (menus, HUD) here; it reaches the screen as a textured quad. */
    void* lockedPixels;
    br_uint_8 pm_type;
    int pm_width;
    int pm_height;
    int pm_row_bytes;

    pvr_ptr_t overlayTexture;
    int sceneCount; /* 3D scenes begun since the last present */
    int hudSkip;    /* race frames: this one keeps the previous frame's overlay */
    int frameOpen;  /* pvr_scene_begin() done for this frame */

    /* Bytes written this frame to each list's vertex buffer (indexed by
     * pvr_list_t) and the per-frame capacity. */
    size_t listUsed[PVR_LIST_PT_POLY + 1];
    size_t listSize[PVR_LIST_PT_POLY + 1];
} VIDEO, *HVIDEO;

HVIDEO DCVideoOpen(HVIDEO hVideo);
void DCVideoClose(HVIDEO hVideo);
void DCVideoPresent(HVIDEO hVideo);

/* The main menu's picture, a 1024x512 VQ texture (tools/dreamcast/pretex.c --backdrop)
 * drawn behind the 3D scene; NULL frees it. */
void DCBackdrop(const char* pPath);

/* Called at the start of every 3D scene; x/y/w/h is the scene's rectangle in
 * the back buffer. */
void DCVideoSceneBegin(HVIDEO hVideo, int x, int y, int w, int h);

/* Returns room for `bytes` of polygon data in a list, or NULL when the list
 * is full for this frame. Follow with DCVideoListCommit(). */
size_t DCVideoListRoom(HVIDEO hVideo, pvr_list_t list); /* bytes left this frame */
void* DCVideoListReserve(HVIDEO hVideo, pvr_list_t list, size_t bytes);
void DCVideoListCommit(HVIDEO hVideo, pvr_list_t list, size_t bytes);

#endif /* _VIDEO_H_ */
