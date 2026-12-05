#ifndef _DEVPIXMP_H_
#define _DEVPIXMP_H_

#ifdef BR_DEVICE_PIXELMAP_PRIVATE

#include "devpixmp_base.h"

typedef struct br_device_pixelmap {
    BR_DEVICE_PIXELMAP_BASE;

    union {
        struct {
            VIDEO video;
            br_int_32 num_refs;
        } asFront;
        struct {
            struct br_device_pixelmap* depthbuffer;
            void* lockedPixels;
            int possiblyDirty;
            int locked;
        } asBack;
        struct {
            struct br_device_pixelmap* backbuffer;
        } asDepth;
    };

    struct br_device_clut* clut;
} br_device_pixelmap;

BR_DEVICE_PIXELMAP_COMMON_DECLS;

#endif
#endif
