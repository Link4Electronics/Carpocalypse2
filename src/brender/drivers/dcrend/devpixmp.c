/*
 * Device pixelmaps for the Dreamcast driver: the front screen, offscreen
 * back buffers and depth buffers share one dispatch table.
 *
 * Back buffers are plain RGB565 memory, so 2D drawing goes through the
 * memory pixelmap methods of the BRender core. The front screen and depth
 * buffers have no CPU-visible pixels: drawing on them is accepted and ignored.
 */
#include "drv.h"

#include <brassert.h>
#include <string.h>

#include "core/pixelmap/pmmem.h"

static const struct br_device_pixelmap_dispatch devicePixelmapDispatch;

#define F(f) offsetof(struct br_device_pixelmap, f)
static struct br_tv_template_entry devicePixelmapTemplateEntries[] = {
    { BRT(WIDTH_I32), F(pm_width), BRTV_QUERY | BRTV_ALL, BRTV_CONV_I32_U16, 0 },
    { BRT(HEIGHT_I32), F(pm_height), BRTV_QUERY | BRTV_ALL, BRTV_CONV_I32_U16, 0 },
    { BRT(PIXEL_TYPE_U8), F(pm_type), BRTV_QUERY | BRTV_ALL, BRTV_CONV_I32_U8, 0 },
    { BRT(OUTPUT_FACILITY_O), F(output_facility), BRTV_QUERY | BRTV_ALL, BRTV_CONV_POINTER, 0 },
    { BRT(FACILITY_O), F(output_facility), BRTV_QUERY, BRTV_CONV_POINTER, 0 },
    { BRT(IDENTIFIER_CSTR), F(pm_identifier), BRTV_QUERY | BRTV_ALL, BRTV_CONV_POINTER, 0 },
};

/* The front screen also exposes the device CLUT (8-bit texture palette). */
static struct br_tv_template_entry devicePixelmapFrontTemplateEntries[] = {
    { BRT(WIDTH_I32), F(pm_width), BRTV_QUERY | BRTV_ALL, BRTV_CONV_I32_U16, 0 },
    { BRT(HEIGHT_I32), F(pm_height), BRTV_QUERY | BRTV_ALL, BRTV_CONV_I32_U16, 0 },
    { BRT(PIXEL_TYPE_U8), F(pm_type), BRTV_QUERY | BRTV_ALL, BRTV_CONV_I32_U8, 0 },
    { BRT(OUTPUT_FACILITY_O), F(output_facility), BRTV_QUERY | BRTV_ALL, BRTV_CONV_POINTER, 0 },
    { BRT(FACILITY_O), F(output_facility), BRTV_QUERY, BRTV_CONV_POINTER, 0 },
    { BRT(IDENTIFIER_CSTR), F(pm_identifier), BRTV_QUERY | BRTV_ALL, BRTV_CONV_POINTER, 0 },
    { BRT_CLUT_O, 0, F(clut), BRTV_QUERY | BRTV_ALL, BRTV_CONV_POINTER, 0 },
};
#undef F

struct pixelmapNewTokens {
    br_int_32 width;
    br_int_32 height;
    br_int_32 pixel_bits;
    br_uint_8 pixel_type;
};

#define F(f) offsetof(struct pixelmapNewTokens, f)
static struct br_tv_template_entry pixelmapNewTemplateEntries[] = {
    { BRT(WIDTH_I32), F(width), BRTV_SET, BRTV_CONV_COPY },
    { BRT(HEIGHT_I32), F(height), BRTV_SET, BRTV_CONV_COPY },
    { BRT(PIXEL_BITS_I32), F(pixel_bits), BRTV_SET, BRTV_CONV_COPY },
    { BRT(PIXEL_TYPE_U8), F(pixel_type), BRTV_SET, BRTV_CONV_COPY },
};
#undef F

struct pixelmapMatchTokens {
    br_int_32 width;
    br_int_32 height;
    br_int_32 pixel_bits;
    br_uint_8 type;
    br_token use_type;
};

#define F(f) offsetof(struct pixelmapMatchTokens, f)
static struct br_tv_template_entry pixelmapMatchTemplateEntries[] = {
    { BRT_WIDTH_I32, NULL, F(width), BRTV_SET, BRTV_CONV_COPY },
    { BRT_HEIGHT_I32, NULL, F(height), BRTV_SET, BRTV_CONV_COPY },
    { BRT_PIXEL_BITS_I32, NULL, F(pixel_bits), BRTV_SET, BRTV_CONV_COPY },
    { BRT_PIXEL_TYPE_U8, NULL, F(type), BRTV_SET, BRTV_CONV_COPY },
    { BRT_USE_T, NULL, F(use_type), BRTV_SET, BRTV_CONV_COPY },
};
#undef F

/* ---- front screen ---- */

br_device_pixelmap* DevicePixelmapDCAllocateFront(br_device* dev, br_output_facility* outfcty, br_token_value* tv) {
    br_device_pixelmap* self;
    br_int_32 count;
    struct pixelmapNewTokens pt = { -1, -1, -1, BR_PMT_MAX };

    if (dev->templates.pixelmapNewTemplate == NULL) {
        dev->templates.pixelmapNewTemplate = BrTVTemplateAllocate(dev, pixelmapNewTemplateEntries,
            BR_ASIZE(pixelmapNewTemplateEntries));
    }
    BrTokenValueSetMany(&pt, &count, NULL, tv, dev->templates.pixelmapNewTemplate);

    /* The PVR frame buffer and the 2D overlay are RGB565. */
    if (pt.width <= 0 || pt.height <= 0) {
        return NULL;
    }
    if (pt.pixel_type == BR_PMT_MAX && pt.pixel_bits == 16) {
        pt.pixel_type = BR_PMT_RGB_565;
    }
    if (pt.pixel_type != BR_PMT_RGB_565) {
        return NULL;
    }

    self = BrResAllocate(dev->res, sizeof(br_device_pixelmap), BR_MEMORY_OBJECT);
    self->pm_identifier = "DCPVR:Screen";
    self->dispatch = &devicePixelmapDispatch;
    self->device = dev;
    self->output_facility = outfcty;
    self->use_type = BRT_NONE;
    self->screen = self;
    self->clut = dev->clut;
    self->pm_type = pt.pixel_type;
    self->pm_width = pt.width;
    self->pm_height = pt.height;
    self->pm_row_bytes = 2 * pt.width;
    self->pm_flags |= BR_PMF_NO_ACCESS;

    if (DCVideoOpen(&self->asFront.video) == NULL) {
        BrResFree(self);
        return NULL;
    }
    self->asFront.num_refs = 0;

    ObjectContainerAddFront(self->output_facility, (br_object*)self);
    return self;
}

/* ---- common methods ---- */

void DevicePixelmapDCDeleteResources(br_device_pixelmap* self) {
    (void)self; /* the shared back buffer is owned by the front screen */
}

static void BR_CMETHOD_DECL(br_device_pixelmap_dc, freeAll)(br_object* _self) {
    br_device_pixelmap* self = (br_device_pixelmap*)_self;

    if (self->sub_pixelmap) {
        /* the minimap makes one every frame; it owns nothing but its header */
        BrResFreeNoCallback(self);
        return;
    }
    if (self->use_type == BRT_NONE) {
        DCVideoClose(&self->asFront.video);
        if (self->asFront.video.lockedPixels != NULL) {
            BrMemFree(self->asFront.video.lockedPixels);
            self->asFront.video.lockedPixels = NULL;
        }
    }
    ObjectContainerRemove(self->output_facility, (br_object*)self);
    BrResFreeNoCallback(self);
}

struct br_tv_template* BR_CMETHOD_DECL(br_device_pixelmap_dc, templateQuery)(br_object* _self) {
    br_device_pixelmap* self = (br_device_pixelmap*)_self;

    if (self->use_type == BRT_NONE) {
        if (self->device->templates.devicePixelmapFrontTemplate == NULL) {
            self->device->templates.devicePixelmapFrontTemplate = BrTVTemplateAllocate(self->device,
                devicePixelmapFrontTemplateEntries, BR_ASIZE(devicePixelmapFrontTemplateEntries));
        }
        return self->device->templates.devicePixelmapFrontTemplate;
    }
    if (self->device->templates.devicePixelmapTemplate == NULL) {
        self->device->templates.devicePixelmapTemplate = BrTVTemplateAllocate(self->device,
            devicePixelmapTemplateEntries, BR_ASIZE(devicePixelmapTemplateEntries));
    }
    return self->device->templates.devicePixelmapTemplate;
}

/* Creates a back buffer (from the screen or another back buffer) or a depth
 * buffer (from a back buffer). */
br_error BR_CMETHOD_DECL(br_device_pixelmap_dc, match)(br_device_pixelmap* self, br_device_pixelmap** newpm, br_token_value* tv) {
    br_int_32 count;
    br_error err;
    br_device_pixelmap* pm;
    HVIDEO hVideo = &self->screen->asFront.video;
    struct pixelmapMatchTokens mt = { self->pm_width, self->pm_height, -1, BR_PMT_MAX, BRT_NONE };

    if (self->device->templates.pixelmapMatchTemplate == NULL) {
        self->device->templates.pixelmapMatchTemplate = BrTVTemplateAllocate(self->device, pixelmapMatchTemplateEntries,
            BR_ASIZE(pixelmapMatchTemplateEntries));
    }
    err = BrTokenValueSetMany(&mt, &count, NULL, tv, self->device->templates.pixelmapMatchTemplate);
    if (err != BRE_OK) {
        return err;
    }
    if (mt.use_type == BRT_NO_RENDER) {
        mt.use_type = BRT_OFFSCREEN;
    }

    if (mt.use_type == BRT_DEPTH) {
        if (self->use_type != BRT_OFFSCREEN || mt.pixel_bits != 16) {
            return BRE_UNSUPPORTED;
        }
        if (self->asBack.depthbuffer != NULL) {
            return BRE_FAIL;
        }
        mt.type = BR_PMT_DEPTH_16;
    } else if (mt.use_type == BRT_OFFSCREEN) {
        if (self->use_type == BRT_DEPTH) {
            return BRE_UNSUPPORTED;
        }
        mt.type = BR_PMT_RGB_565;
    } else {
        return BRE_UNSUPPORTED;
    }

    pm = BrResAllocate(self->device, sizeof(br_device_pixelmap), BR_MEMORY_OBJECT);
    memset(pm, 0, sizeof(br_device_pixelmap));
    pm->dispatch = &devicePixelmapDispatch;
    pm->pm_identifier = mt.use_type == BRT_DEPTH ? "DCPVR:Depth" : "DCPVR:Backbuffer";
    pm->device = self->device;
    pm->output_facility = self->output_facility;
    pm->use_type = mt.use_type;
    pm->screen = self->screen;
    pm->pm_type = mt.type;
    pm->pm_width = mt.width;
    pm->pm_height = mt.height;
    pm->pm_row_bytes = 2 * mt.width;
    pm->pm_flags = BR_PMF_NO_ACCESS;
    pm->pm_origin_x = self->pm_origin_x;
    pm->pm_origin_y = self->pm_origin_y;

    if (mt.use_type == BRT_DEPTH) {
        /* The PVR depth buffer cannot be read or written by the CPU. */
        self->asBack.depthbuffer = pm;
        pm->asDepth.backbuffer = self;
    } else {
        /* Every back buffer aliases the one CPU buffer, as in sdl3gpurend. */
        if (hVideo->lockedPixels == NULL) {
            hVideo->lockedPixels = BrMemAllocate(pm->pm_height * pm->pm_row_bytes, BR_MEMORY_PIXELS);
            if (hVideo->lockedPixels == NULL) {
                BrResFreeNoCallback(pm);
                return BRE_FAIL;
            }
            memset(hVideo->lockedPixels, 0, (size_t)pm->pm_height * pm->pm_row_bytes);
            hVideo->pm_type = pm->pm_type;
            hVideo->pm_width = pm->pm_width;
            hVideo->pm_height = pm->pm_height;
            hVideo->pm_row_bytes = pm->pm_row_bytes;
        } else if (pm->pm_width > hVideo->pm_width || pm->pm_height > hVideo->pm_height) {
            BrResFreeNoCallback(pm);
            return BRE_FAIL;
        }
        pm->pm_row_bytes = hVideo->pm_row_bytes;
        pm->asBack.lockedPixels = hVideo->lockedPixels;
        pm->pm_pixels = hVideo->lockedPixels;
        pm->pm_flags &= ~BR_PMF_NO_ACCESS;
    }
    ++self->screen->asFront.num_refs;

    ObjectContainerAddFront(self->output_facility, (br_object*)pm);
    *newpm = pm;
    return BRE_OK;
}

/* Presents the frame: front <- back. */
static br_error BR_CMETHOD_DECL(br_device_pixelmap_dc, doubleBuffer)(br_device_pixelmap* self, br_device_pixelmap* src) {
    if (self == src) {
        return BRE_OK;
    }
    if (self->use_type != BRT_NONE || src->use_type != BRT_OFFSCREEN || ObjectDevice(src) != self->device) {
        return BRE_UNSUPPORTED;
    }
    DCVideoPresent(&self->asFront.video);
    BrRendererFrameBegin();
    return BRE_OK;
}

br_error BR_CMETHOD_DECL(br_device_pixelmap_dc, fill)(br_device_pixelmap* self, br_uint_32 colour) {
    if (self->pm_pixels == NULL) {
        return BRE_OK;
    }
    return _M_br_device_pixelmap_mem_fill((void*)self, colour);
}

br_error BR_CMETHOD_DECL(br_device_pixelmap_dc, rectangleFill)(br_device_pixelmap* self, br_rectangle* rect, br_uint_32 colour) {
    if (self->pm_pixels == NULL) {
        return BRE_OK;
    }
    return _M_br_device_pixelmap_mem_rectangleFill((void*)self, rect, colour);
}

br_error BR_CMETHOD_DECL(br_device_pixelmap_dc, rectangleCopyTo)(br_device_pixelmap* self, br_point* p,
    br_device_pixelmap* src, br_rectangle* sr) {
    if (self->pm_pixels == NULL) {
        return BRE_OK;
    }
    return _M_br_device_pixelmap_mem_rectangleCopyTo((void*)self, p, (void*)src, sr);
}

br_error BR_CMETHOD_DECL(br_device_pixelmap_dc, flush)(br_device_pixelmap* self) {
    (void)self; /* the back buffer is uploaded at present time */
    return BRE_OK;
}

br_error BR_CMETHOD_DECL(br_device_pixelmap_dc, directLock)(br_device_pixelmap* self, br_boolean block) {
    (void)block;
    if (self->use_type != BRT_OFFSCREEN) {
        return BRE_FAIL;
    }
    self->pm_pixels = self->asBack.lockedPixels;
    self->asBack.locked = 1;
    self->asBack.possiblyDirty = 1;
    return BRE_OK;
}

static const struct br_device_pixelmap_dispatch devicePixelmapDispatch = {
    .__reserved0 = NULL,
    .__reserved1 = NULL,
    .__reserved2 = NULL,
    .__reserved3 = NULL,
    ._free = BR_CMETHOD_REF(br_device_pixelmap_dc, freeAll),
    ._identifier = BR_CMETHOD_REF(br_device_pixelmap_dc, identifier),
    ._type = BR_CMETHOD_REF(br_device_pixelmap_dc, type),
    ._isType = BR_CMETHOD_REF(br_device_pixelmap_dc, isType),
    ._device = BR_CMETHOD_REF(br_device_pixelmap_dc, device),
    ._space = BR_CMETHOD_REF(br_device_pixelmap_dc, space),

    ._templateQuery = BR_CMETHOD_REF(br_device_pixelmap_dc, templateQuery),
    ._query = BR_CMETHOD_REF(br_object, query),
    ._queryBuffer = BR_CMETHOD_REF(br_object, queryBuffer),
    ._queryMany = BR_CMETHOD_REF(br_object, queryMany),
    ._queryManySize = BR_CMETHOD_REF(br_object, queryManySize),
    ._queryAll = BR_CMETHOD_REF(br_object, queryAll),
    ._queryAllSize = BR_CMETHOD_REF(br_object, queryAllSize),

    ._validSource = BR_CMETHOD_REF(br_device_pixelmap_mem, validSource),
    ._resize = BR_CMETHOD_REF(br_device_pixelmap_dc, resize),
    ._match = BR_CMETHOD_REF(br_device_pixelmap_dc, match),
    ._allocateSub = BR_CMETHOD_REF(br_device_pixelmap_dc, allocateSub),

    ._copy = BR_CMETHOD_REF(br_device_pixelmap_gen, copy),
    ._copyTo = BR_CMETHOD_REF(br_device_pixelmap_gen, copyTo),
    ._copyFrom = BR_CMETHOD_REF(br_device_pixelmap_gen, copyFrom),
    ._fill = BR_CMETHOD_REF(br_device_pixelmap_dc, fill),
    ._doubleBuffer = BR_CMETHOD_REF(br_device_pixelmap_dc, doubleBuffer),

    ._copyDirty = BR_CMETHOD_REF(br_device_pixelmap_gen, copyDirty),
    ._copyToDirty = BR_CMETHOD_REF(br_device_pixelmap_gen, copyToDirty),
    ._copyFromDirty = BR_CMETHOD_REF(br_device_pixelmap_gen, copyFromDirty),
    ._fillDirty = BR_CMETHOD_REF(br_device_pixelmap_gen, fillDirty),
    ._doubleBufferDirty = BR_CMETHOD_REF(br_device_pixelmap_gen, doubleBufferDirty),

    ._rectangle = BR_CMETHOD_REF(br_device_pixelmap_gen, rectangle),
    ._rectangle2 = BR_CMETHOD_REF(br_device_pixelmap_gen, rectangle2),
    ._rectangleCopy = BR_CMETHOD_REF(br_device_pixelmap_dc, rectangleCopyTo),
    ._rectangleCopyTo = BR_CMETHOD_REF(br_device_pixelmap_dc, rectangleCopyTo),
    ._rectangleCopyFrom = BR_CMETHOD_REF(br_device_pixelmap_mem, rectangleCopyFrom),
    ._rectangleStretchCopy = BR_CMETHOD_REF(br_device_pixelmap_dc, rectangleStretchCopy),
    ._rectangleStretchCopyTo = BR_CMETHOD_REF(br_device_pixelmap_fail, rectangleStretchCopyTo),
    ._rectangleStretchCopyFrom = BR_CMETHOD_REF(br_device_pixelmap_fail, rectangleStretchCopyFrom),
    ._rectangleFill = BR_CMETHOD_REF(br_device_pixelmap_dc, rectangleFill),
    ._pixelSet = BR_CMETHOD_REF(br_device_pixelmap_mem, pixelSet),
    ._line = BR_CMETHOD_REF(br_device_pixelmap_mem, line),
    ._copyBits = BR_CMETHOD_REF(br_device_pixelmap_mem, copyBits),

    ._text = BR_CMETHOD_REF(br_device_pixelmap_gen, text),
    ._textBounds = BR_CMETHOD_REF(br_device_pixelmap_gen, textBounds),

    ._rowSize = BR_CMETHOD_REF(br_device_pixelmap_fail, rowSize),
    ._rowQuery = BR_CMETHOD_REF(br_device_pixelmap_fail, rowQuery),
    ._rowSet = BR_CMETHOD_REF(br_device_pixelmap_fail, rowSet),

    ._pixelQuery = BR_CMETHOD_REF(br_device_pixelmap_mem, pixelQuery),
    ._pixelAddressQuery = BR_CMETHOD_REF(br_device_pixelmap_fail, pixelAddressQuery),

    ._pixelAddressSet = BR_CMETHOD_REF(br_device_pixelmap_fail, pixelAddressSet),
    ._originSet = BR_CMETHOD_REF(br_device_pixelmap_mem, originSet),

    ._flush = BR_CMETHOD_REF(br_device_pixelmap_dc, flush),
    ._synchronise = BR_CMETHOD_REF(br_device_pixelmap_fail, synchronise),
    ._directLock = BR_CMETHOD_REF(br_device_pixelmap_dc, directLock),
    ._directUnlock = BR_CMETHOD_REF(br_device_pixelmap_dc, directUnlock),
};
