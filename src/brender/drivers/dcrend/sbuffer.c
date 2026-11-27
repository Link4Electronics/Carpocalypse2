/* Stored buffers (textures). The shared object scaffolding is in
 * commonrend/sbuffer_common.c. */
#include "drv.h"

#include "sbuffer_dc.h"

void BufferStoredDCInitFields(struct br_buffer_stored* self) {
    self->txr = NULL;
    self->txr_fmt = 0;
    self->blended = BR_FALSE;
    self->paletted_source_dirty = BR_FALSE;
    self->palette_revision = 0;
    self->palette_pointer = NULL;
}

static int IsPow2InRange(int v) {
    return v >= 8 && v <= 1024 && (v & (v - 1)) == 0;
}

/* 8-bit-per-channel colour to ARGB1555. Pure black is the game's colour key
 * (see brender.frag.glsl) and gets alpha 0; it only matters to polygons sent
 * to the punch-through list. */
static br_uint_16 To1555(unsigned r, unsigned g, unsigned b) {
    if ((r | g | b) == 0) {
        return 0;
    }
    return 0x8000 | ((r >> 3) << 10) | ((g >> 3) << 5) | (b >> 3);
}

/*
 * Converts the source pixelmap to a 16-bit PVR format and uploads it
 * twiddled. Everything becomes ARGB1555 except RGBA4444 sources (glass,
 * smoke), which keep their alpha as ARGB4444 and are drawn blended.
 *
 * ponytail: no mipmaps and no VQ compression; when PVR memory runs out the
 * texture stays NULL and its polygons are drawn untextured. Add VQ at load
 * if the 8 MB of video memory does not hold a level.
 */
br_error BufferStoredDCUpload(struct br_buffer_stored* self) {
    br_pixelmap* pm = self->source;
    br_uint_16* tmp;
    const br_uint_8* row;
    const br_colour* clut = self->device->clut->entries;
    int x, y, w, h;

    if (pm == NULL || pm->pixels == NULL) {
        return BRE_FAIL;
    }
    w = pm->width;
    h = pm->height;
    if (!IsPow2InRange(w) || !IsPow2InRange(h)) {
        return BRE_FAIL;
    }
    if (self->txr != NULL && (self->width != w || self->height != h)) {
        pvr_mem_free(self->txr);
        self->txr = NULL;
    }
    if (self->txr == NULL && (self->txr = pvr_mem_malloc(w * h * 2)) == NULL) {
        return BRE_FAIL;
    }
    self->width = w;
    self->height = h;
    self->blended = pm->type == BR_PMT_RGBA_4444;
    self->txr_fmt = self->blended ? PVR_TXRFMT_ARGB4444 : PVR_TXRFMT_ARGB1555;

    tmp = BrScratchAllocate(w * h * 2);
    row = (const br_uint_8*)pm->pixels + pm->base_y * pm->row_bytes;
    for (y = 0; y < h; y++, row += pm->row_bytes) {
        br_uint_16* out = tmp + y * w;

        switch (pm->type) {
        case BR_PMT_INDEX_8:
            for (x = 0; x < w; x++) {
                br_colour c = clut[row[pm->base_x + x]];
                out[x] = To1555(BR_RED(c), BR_GRN(c), BR_BLU(c));
            }
            break;
        case BR_PMT_RGB_565:
            for (x = 0; x < w; x++) {
                br_uint_16 p = ((const br_uint_16*)row)[pm->base_x + x];
                out[x] = p == 0 ? 0 : (0x8000 | ((p >> 1) & 0x7FE0) | (p & 0x001F));
            }
            break;
        case BR_PMT_RGB_555:
            for (x = 0; x < w; x++) {
                br_uint_16 p = ((const br_uint_16*)row)[pm->base_x + x] & 0x7FFF;
                out[x] = p == 0 ? 0 : (0x8000 | p);
            }
            break;
        case BR_PMT_RGBA_4444:
            /* BRender RGBA4444 is stored as ARGB nibbles, the PVR layout. */
            for (x = 0; x < w; x++) {
                out[x] = ((const br_uint_16*)row)[pm->base_x + x];
            }
            break;
        case BR_PMT_RGB_888:
            for (x = 0; x < w; x++) {
                const br_uint_8* p = row + (pm->base_x + x) * 3;
                out[x] = To1555(p[0], p[1], p[2]); /* R, G, B in memory, as commonrend/pixconv.c reads it */
            }
            break;
        case BR_PMT_RGBX_888:
        case BR_PMT_RGBA_8888:
            for (x = 0; x < w; x++) {
                br_uint_32 p = ((const br_uint_32*)row)[pm->base_x + x];
                out[x] = To1555(BR_RED(p), BR_GRN(p), BR_BLU(p));
            }
            break;
        default:
            BrScratchFree(tmp);
            pvr_mem_free(self->txr);
            self->txr = NULL;
            return BRE_FAIL;
        }
    }
    pvr_txr_load_ex(tmp, self->txr, w, h, PVR_TXRLOAD_16BPP);
    BrScratchFree(tmp);

    /* 8-bit textures follow the device palette: remember which revision this
     * conversion used (StateDCFillModelTexture reports when it is stale). */
    if (pm->type == BR_PMT_INDEX_8) {
        self->palette_pointer = self->device->clut;
        self->palette_revision = self->device->clut->revision;
    } else {
        self->palette_pointer = NULL;
    }
    self->paletted_source_dirty = BR_FALSE;
    return BRE_OK;
}

br_error BR_CMETHOD_DECL(br_buffer_stored_dc, update)(struct br_buffer_stored* self, struct br_device_pixelmap* pm,
    br_token_value* tv) {
    (void)tv;
    self->source = (br_pixelmap*)pm;
    self->source_flags = pm->pm_flags;
    /* A texture that cannot be uploaded is still a valid object: its
     * polygons are drawn untextured. */
    BufferStoredDCUpload(self);
    return BRE_OK;
}

void BR_CMETHOD_DECL(br_buffer_stored_dc, free)(br_object* _self) {
    struct br_buffer_stored* self = (struct br_buffer_stored*)_self;

    ObjectContainerRemove(self->renderer, (br_object*)self);
    if (self->txr != NULL) {
        pvr_mem_free(self->txr);
    }
    BrResFreeNoCallback(self);
}
