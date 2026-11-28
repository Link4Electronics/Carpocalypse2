#ifndef DC_VRAM_H
#define DC_VRAM_H

#include <brender/br_types.h>

/* Moves the pixels of a read-mostly pixelmap to video RAM, if there is room.
 * shortcut: no 8-bit writes to such pixels (the video bus ignores byte enables);
 * only use it on maps the game reads or draws on with 16-bit pixels. */
void DCPixelsToVRAM(br_pixelmap* pMap);

#endif
