#ifndef _SBUFFER_H_
#define _SBUFFER_H_

#ifdef BR_BUFFER_STORED_PRIVATE

/* A texture: the BRender source pixelmap plus its copy in PVR memory. */
typedef struct br_buffer_stored {
    struct br_buffer_stored_dispatch* dispatch;
    const char* identifier;
    br_device* device;
    br_renderer* renderer;

    br_pixelmap* source;
    br_uint_16 source_flags;

    pvr_ptr_t txr;      /* NULL until uploaded */
    br_uint_32 txr_fmt; /* PVR_TXRFMT_* */
    br_uint_32 source_sum; /* checksum of the texels last uploaded */
    int width;
    int height;
    br_boolean blended; /* has per-texel alpha: goes to the translucent list */

    /* 8-bit sources are converted with the device CLUT; these track when
     * the palette changed and the texture has to be converted again. */
    br_boolean paletted_source_dirty;

    /* texels at the quarter points, kept when the pixels are freed */
    br_uint_16 samples[4];
    br_boolean sampled;
    br_uint_32 palette_revision;
    struct br_device_clut* palette_pointer;

    struct br_tv_template* templates;

    /* the last polygon header built for this texture and what it was built
     * from (gstored.c PolyHeader) */
    br_uint_32 poly_key[4];
    br_uint_32 poly_hdr[8];
} br_buffer_stored;

#endif
#endif
