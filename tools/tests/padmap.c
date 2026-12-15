/* PC test of the Dreamcast controller layout:
 *   gcc -Wall -o padmap tools/tests/padmap.c && ./padmap */
#include <assert.h>
#include <stdio.h>

#include "../../src/carma2/platform/dreamcast/dc_padmap.h"

int main(void) {
    tPad_shift s = PAD_SHIFT_INIT;

    /* direct buttons, and the D-pad moving the full map */
    assert(DCPadPress(&s, PAD_X, 0) == 61);
    assert(DCPadPress(&s, PAD_LEFT, 0) == 63);
    assert(DCPadPress(&s, PAD_LEFT, 1) == 33);
    /* a tap of Y: the map, once let go */
    assert(DCPadPress(&s, PAD_Y, 0) == PAD_SHIFT);
    DCPadRelease(&s, PAD_Y, 1000);
    assert(s.tap == 57 && s.tap_until == 1000 + PAD_TAP_MS && s.shift == PAD_NONE);
    /* a tap of Start: pause */
    assert(DCPadPress(&s, PAD_START, 0) == PAD_SHIFT);
    DCPadRelease(&s, PAD_START, 2000);
    assert(s.tap == PAD_PAUSE);
    /* Y combinations buy and give no tap; the handbrake still works */
    s.tap_until = 0;
    DCPadPress(&s, PAD_Y, 0);
    assert(DCPadPress(&s, PAD_LEFT, 0) == 67);
    assert(DCPadPress(&s, PAD_UP, 0) == 68);
    assert(DCPadPress(&s, PAD_RIGHT, 1) == 69);
    assert(DCPadPress(&s, PAD_DOWN, 0) == 73);
    assert(DCPadPress(&s, PAD_A, 0) == 54);
    DCPadRelease(&s, PAD_Y, 3000);
    assert(s.tap_until == 0 && DCPadPress(&s, PAD_LEFT, 0) == 63);
    /* Start combinations */
    DCPadPress(&s, PAD_START, 0);
    assert(DCPadPress(&s, PAD_A, 0) == 59);
    assert(DCPadPress(&s, PAD_X, 0) == 74);
    assert(DCPadPress(&s, PAD_Y, 0) == 62);
    assert(DCPadPress(&s, PAD_UP, 0) == 46);
    assert(DCPadPress(&s, PAD_DOWN, 0) == 58);
    assert(DCPadPress(&s, PAD_LEFT, 0) == 35);
    assert(DCPadPress(&s, PAD_RIGHT, 0) == 76);
    assert(DCPadPress(&s, PAD_B, 0) == 45);
    DCPadRelease(&s, PAD_Y, 4000); /* not the shift: nothing */
    assert(s.shift == PAD_START);
    DCPadRelease(&s, PAD_START, 4000);
    assert(s.tap_until == 0);
    /* Start while Y is held still pauses */
    DCPadPress(&s, PAD_Y, 0);
    assert(DCPadPress(&s, PAD_START, 0) == PAD_PAUSE);
    puts("padmap: ok");
    return 0;
}
