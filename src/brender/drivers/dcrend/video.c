/* PVR setup, per-frame polygon lists and frame presentation. */
#include "drv.h"

#include <arch/cache.h>
#include <brassert.h>
#include <dc/sq.h>
#include <malloc.h>
#include <string.h>

/*
 * Polygon lists are buffered in main RAM and sent by DMA at the end of the
 * frame, so opaque, punch-through and translucent polygons can be submitted
 * in whatever order the scene produces them.
 *
 * shortcut: sizes are kept small so the menu fits in RAM and video memory.
 * KOS splits each buffer in two (one half per frame in flight); triangles are
 * sent unstripped at 96 bytes each, so the opaque list holds about 3400 per
 * frame (races peak: translucent 66 KB, punch-through under 8 KB per frame).
 * Geometry beyond a list is dropped: if a race loses polygons, stripify
 * models at load (a third of the bytes) before growing these.
 */
static const struct {
    pvr_list_t list;
    size_t size;
} gLists[] = {
    { PVR_LIST_OP_POLY, 640 * 1024 },
    { PVR_LIST_TR_POLY, 192 * 1024 },
    { PVR_LIST_PT_POLY, 64 * 1024 },
};

#define KEY2 ((br_uint_32)DC_OVERLAY_KEY << 16 | DC_OVERLAY_KEY)
#define BLOCK_PIXELS 16 /* one store queue: 32 bytes */

/* one bit per block of the texture: set while it is fully transparent there */
static br_uint_32 gClear[DC_OVERLAY_TEX_H][(DC_OVERLAY_TEX_W / BLOCK_PIXELS + 31) / 32];

static void* gListBuffers[BR_ASIZE(gLists)];

HVIDEO DCVideoOpen(HVIDEO hVideo) {
    static pvr_init_params_t params = {
        .opb_sizes = { PVR_BINSIZE_16, PVR_BINSIZE_0, PVR_BINSIZE_16, PVR_BINSIZE_0, PVR_BINSIZE_16 },
        .vertex_buf_size = 640 * 1024,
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
    memset(gClear, 0, sizeof(gClear));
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

/* Fills a row with the key colour. Whole cache lines are allocated without
 * being read first, which halves the memory traffic. */
static void FillKey(br_uint_16* p, int n) {
    br_uint_32* w;
    int i;

    while (n > 0 && ((uintptr_t)p & 31)) {
        *p++ = DC_OVERLAY_KEY;
        n--;
    }
    for (w = (br_uint_32*)p; n >= 16; n -= 16, w += 8) {
        arch_dcache_alloc_line_with_value(w, KEY2);
        for (i = 1; i < 8; i++) {
            w[i] = KEY2;
        }
    }
    for (p = (br_uint_16*)w; n > 0; n--) {
        *p++ = DC_OVERLAY_KEY;
    }
}

/* The first 3D scene of a frame makes its rectangle of the 2D back buffer
 * transparent, so the scene shows through and whatever the game draws on top
 * afterwards (HUD) stays visible. */
void DCVideoSceneBegin(HVIDEO hVideo, int x, int y, int w, int h) {
    FrameBegin(hVideo);
    if (hVideo->sceneCount++ == 0 && hVideo->lockedPixels != NULL && hVideo->pm_type == BR_PMT_RGB_565) {
        int row;

        if (x < 0) { w += x; x = 0; }
        if (y < 0) { h += y; y = 0; }
        if (x + w > hVideo->pm_width) { w = hVideo->pm_width - x; }
        if (y + h > hVideo->pm_height) { h = hVideo->pm_height - y; }
        for (row = 0; row < h; row++) {
            FillKey((br_uint_16*)((br_uint_8*)hVideo->lockedPixels + (y + row) * hVideo->pm_row_bytes) + x, w);
        }
    }
}

/*
 * Copies the 2D back buffer into the overlay texture. With a 3D scene under it
 * the texture is ARGB1555 and key-coloured pixels get alpha 0; otherwise the
 * RGB565 rows are uploaded as they are.
 *
 * During a race almost all of the buffer is key colour (only the HUD is drawn),
 * so the keyed path works on 16-pixel blocks and skips the video memory write
 * for blocks that were already transparent there.
 */
/* two RGB565 pixels to ARGB1555, key colour becoming transparent */
static inline br_uint_32 Keyed1555(br_uint_32 w) {
    br_uint_32 out = 0x80008000u | ((w >> 1) & 0x7fe07fe0u) | (w & 0x001f001fu);

    if ((w & 0xffffu) == DC_OVERLAY_KEY) {
        out &= 0xffff0000u;
    }
    if ((w >> 16) == DC_OVERLAY_KEY) {
        out &= 0x0000ffffu;
    }
    return out;
}

static void UploadKeyed(HVIDEO hVideo, int rows, int blocks) {
    const br_uint_8* src = hVideo->lockedPixels;
    uintptr_t dst = ((uintptr_t)hVideo->overlayTexture & 0xffffff) | PVR_TA_TEX_MEM;
    uint32_t* sq = sq_lock((void*)dst);
    int x, y, i;

    for (y = 0; y < rows; y++, src += hVideo->pm_row_bytes, sq += DC_OVERLAY_TEX_W * 2 / 4) {
        const br_uint_32* s = (const br_uint_32*)src;
        uint32_t* d = sq;

        for (x = 0; x < blocks; x++, s += 8, d += 8) {
            br_uint_32 bit = 1u << (x & 31);

            __builtin_prefetch(s + 16);
            if (((s[0] ^ KEY2) | (s[1] ^ KEY2) | (s[2] ^ KEY2) | (s[3] ^ KEY2)
                    | (s[4] ^ KEY2) | (s[5] ^ KEY2) | (s[6] ^ KEY2) | (s[7] ^ KEY2)) == 0) {
                if (gClear[y][x >> 5] & bit) {
                    continue;
                }
                gClear[y][x >> 5] |= bit;
                for (i = 0; i < 8; i++) {
                    d[i] = 0;
                }
            } else {
                gClear[y][x >> 5] &= ~bit;
                for (i = 0; i < 8; i++) {
                    d[i] = Keyed1555(s[i]);
                }
            }
            sq_flush(d);
        }
    }
    sq_wait();
    sq_unlock();
}

static void UploadOverlay(HVIDEO hVideo, int keyed) {
    const br_uint_8* src = hVideo->lockedPixels;
    br_uint_8* dst = (br_uint_8*)hVideo->overlayTexture;
    int rows = hVideo->pm_height < DC_OVERLAY_TEX_H ? hVideo->pm_height : DC_OVERLAY_TEX_H;
    int cols = hVideo->pm_width < DC_OVERLAY_TEX_W ? hVideo->pm_width : DC_OVERLAY_TEX_W;
    int y;

    if (keyed) {
        ASSERT(((uintptr_t)src & 3) == 0 && (hVideo->pm_row_bytes & 3) == 0 && cols % BLOCK_PIXELS == 0);
        UploadKeyed(hVideo, rows, cols / BLOCK_PIXELS);
        return;
    }
    memset(gClear, 0, sizeof(gClear));
    for (y = 0; y < rows; y++) {
        pvr_txr_load(src, dst, cols * 2);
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
