/* PVR setup, per-frame polygon lists and frame presentation. */
#include "drv.h"

#include <malloc.h>
#include <string.h>

/*
 * Polygon lists are buffered in main RAM and sent by DMA at the end of the
 * frame, so opaque, punch-through and translucent polygons can be submitted
 * in whatever order the scene produces them.
 *
 * shortcut: sizes are kept small so the menu fits in RAM and video memory.
 * KOS splits each buffer in two (one half per frame in flight); triangles are
 * sent unstripped at 96 bytes each, so the opaque list holds about 2700 per
 * frame. Geometry beyond that is dropped: if a race loses polygons, stripify
 * models at load (a third of the bytes) before growing these.
 */
static const struct {
    pvr_list_t list;
    size_t size;
} gLists[] = {
    { PVR_LIST_OP_POLY, 512 * 1024 },
    { PVR_LIST_TR_POLY, 256 * 1024 },
    { PVR_LIST_PT_POLY, 256 * 1024 },
};

static void* gListBuffers[BR_ASIZE(gLists)];

HVIDEO DCVideoOpen(HVIDEO hVideo) {
    static pvr_init_params_t params = {
        .opb_sizes = { PVR_BINSIZE_16, PVR_BINSIZE_0, PVR_BINSIZE_16, PVR_BINSIZE_0, PVR_BINSIZE_16 },
        .vertex_buf_size = 512 * 1024,
        .dma_enabled = 1,
    };
    size_t i;

    if (pvr_init(&params) < 0) {
        return NULL;
    }
    pvr_set_pal_format(PVR_PAL_ARGB4444); /* font pages, see sbuffer.c */
    for (i = 0; i < BR_ASIZE(gLists); i++) {
        gListBuffers[i] = memalign(32, gLists[i].size);
        if (gListBuffers[i] == NULL) {
            DCVideoClose(hVideo);
            return NULL;
        }
        pvr_set_vertbuf(gLists[i].list, gListBuffers[i], gLists[i].size);
        /* pvr_scene_finish() appends up to a blank header and an end marker */
        hVideo->listSize[gLists[i].list] = gLists[i].size / 2 - 96;
    }
    hVideo->overlayTexture = pvr_mem_malloc(DC_OVERLAY_TEX_W * DC_OVERLAY_TEX_H * 2);
    if (hVideo->overlayTexture == NULL) {
        DCVideoClose(hVideo);
        return NULL;
    }
    return hVideo;
}

void DCVideoClose(HVIDEO hVideo) {
    size_t i;

    if (hVideo->overlayTexture != NULL) {
        pvr_mem_free(hVideo->overlayTexture);
        hVideo->overlayTexture = NULL;
    }
    pvr_shutdown();
    for (i = 0; i < BR_ASIZE(gLists); i++) {
        free(gListBuffers[i]);
        gListBuffers[i] = NULL;
    }
}

static void FrameBegin(HVIDEO hVideo) {
    if (hVideo->frameOpen) {
        return;
    }
    pvr_wait_ready();
    pvr_scene_begin();
    memset(hVideo->listUsed, 0, sizeof(hVideo->listUsed));
    hVideo->frameOpen = 1;
}

void* DCVideoListReserve(HVIDEO hVideo, pvr_list_t list, size_t bytes) {
    FrameBegin(hVideo);
    if (hVideo->listUsed[list] + bytes > hVideo->listSize[list]) {
        return NULL;
    }
    return pvr_vertbuf_tail(list);
}

void DCVideoListCommit(HVIDEO hVideo, pvr_list_t list, size_t bytes) {
    hVideo->listUsed[list] += bytes;
    pvr_vertbuf_written(list, bytes);
}

/* The first 3D scene of a frame makes its rectangle of the 2D back buffer
 * transparent, so the scene shows through and whatever the game draws on top
 * afterwards (HUD) stays visible. */
void DCVideoSceneBegin(HVIDEO hVideo, int x, int y, int w, int h) {
    FrameBegin(hVideo);
    if (hVideo->sceneCount++ == 0 && hVideo->lockedPixels != NULL && hVideo->pm_type == BR_PMT_RGB_565) {
        int row, col;

        if (x < 0) { w += x; x = 0; }
        if (y < 0) { h += y; y = 0; }
        if (x + w > hVideo->pm_width) { w = hVideo->pm_width - x; }
        if (y + h > hVideo->pm_height) { h = hVideo->pm_height - y; }
        for (row = 0; row < h; row++) {
            br_uint_16* p = (br_uint_16*)((br_uint_8*)hVideo->lockedPixels + (y + row) * hVideo->pm_row_bytes) + x;
            for (col = 0; col < w; col++) {
                p[col] = DC_OVERLAY_KEY;
            }
        }
    }
}

/*
 * Copies the 2D back buffer into the overlay texture. With a 3D scene under
 * it the texture is ARGB1555 and key-coloured pixels get alpha 0; otherwise
 * the RGB565 rows are uploaded as they are.
 *
 * ponytail: converts and uploads the whole 640x480 buffer every frame. This
 * loop is a candidate for SH4 assembly and, better, for dirty rectangles.
 */
static void UploadOverlay(HVIDEO hVideo, int keyed) {
    static br_uint_16 row_buffer[DC_OVERLAY_TEX_W] __attribute__((aligned(32)));
    const br_uint_8* src = hVideo->lockedPixels;
    br_uint_8* dst = (br_uint_8*)hVideo->overlayTexture;
    int rows = hVideo->pm_height < DC_OVERLAY_TEX_H ? hVideo->pm_height : DC_OVERLAY_TEX_H;
    int cols = hVideo->pm_width < DC_OVERLAY_TEX_W ? hVideo->pm_width : DC_OVERLAY_TEX_W;
    int x, y;

    for (y = 0; y < rows; y++) {
        if (keyed) {
            const br_uint_16* s = (const br_uint_16*)src;
            for (x = 0; x < cols; x++) {
                br_uint_16 p = s[x];
                row_buffer[x] = p == DC_OVERLAY_KEY ? 0 : (0x8000 | ((p >> 1) & 0x7FE0) | (p & 0x001F));
            }
            pvr_txr_load(row_buffer, dst, cols * 2);
        } else {
            pvr_txr_load(src, dst, cols * 2);
        }
        src += hVideo->pm_row_bytes;
        dst += DC_OVERLAY_TEX_W * 2;
    }
}

void DCVideoPresent(HVIDEO hVideo) {
    struct {
        pvr_poly_hdr_t hdr;
        pvr_vertex_t v[4];
    } *quad;
    pvr_poly_cxt_t cxt;
    int keyed = hVideo->sceneCount > 0;
    pvr_list_t list = keyed ? PVR_LIST_PT_POLY : PVR_LIST_OP_POLY;
    int i;

    FrameBegin(hVideo);
    if (hVideo->lockedPixels != NULL && hVideo->pm_type == BR_PMT_RGB_565
        && (quad = DCVideoListReserve(hVideo, list, sizeof(*quad))) != NULL) {
        float u = (float)hVideo->pm_width / DC_OVERLAY_TEX_W;
        float t = (float)hVideo->pm_height / DC_OVERLAY_TEX_H;

        UploadOverlay(hVideo, keyed);
        pvr_poly_cxt_txr(&cxt, list,
            (keyed ? PVR_TXRFMT_ARGB1555 : PVR_TXRFMT_RGB565) | PVR_TXRFMT_NONTWIDDLED,
            DC_OVERLAY_TEX_W, DC_OVERLAY_TEX_H, hVideo->overlayTexture, PVR_FILTER_NONE);
        cxt.depth.comparison = PVR_DEPTHCMP_ALWAYS;
        pvr_poly_compile(&quad->hdr, &cxt);
        for (i = 0; i < 4; i++) { /* strip: top-left, top-right, bottom-left, bottom-right */
            pvr_vertex_t* v = &quad->v[i];
            v->flags = i == 3 ? PVR_CMD_VERTEX_EOL : PVR_CMD_VERTEX;
            v->x = (i & 1) ? 640.0f : 0.0f;
            v->y = (i & 2) ? 480.0f : 0.0f;
            v->z = DC_Z_OVERLAY;
            v->u = (i & 1) ? u : 0.0f;
            v->v = (i & 2) ? t : 0.0f;
            v->argb = 0xffffffff;
            v->oargb = 0;
        }
        DCVideoListCommit(hVideo, list, sizeof(*quad));
    }
    pvr_scene_finish();
    hVideo->frameOpen = 0;
    hVideo->sceneCount = 0;
}
