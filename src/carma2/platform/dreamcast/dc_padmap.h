/* The controller's driving layout: which game action (index into gKey_mapping)
 * each button gives, with Y and Start as "tap or hold" shifts. No KallistiOS
 * here: tools/tests/padmap.c runs it on the PC. controls.py draws this layout. */
#ifndef DC_PADMAP_H
#define DC_PADMAP_H

enum { PAD_START, PAD_A, PAD_B, PAD_X, PAD_Y, PAD_UP, PAD_DOWN, PAD_LEFT, PAD_RIGHT, PAD_BUTTONS };

#define PAD_PAUSE (-1) /* the Escape key itself */
#define PAD_SHIFT (-2) /* the button went down as a shift: no key */
#define PAD_NONE (-3)
#define PAD_TAP_MS 100 /* how long a tapped shift holds its key */

typedef struct {
    int shift;                    /* the button held as shift, or PAD_NONE */
    int used;                     /* a combination was made with it */
    int tap;                      /* what its tap gives until tap_until */
    unsigned long long tap_until;
} tPad_shift;

#define PAD_SHIFT_INIT { PAD_NONE, 0, PAD_NONE, 0 }

/* A button went down while driving; pMap: the full map is open. */
static inline int DCPadPress(tPad_shift* pState, int pButton, int pMap) {
    /* handbrake, repair (hold), use weapon, recover, camera and target lock,
     * previous and next weapon; Start and Y are the shifts */
    static const signed char plain[PAD_BUTTONS] = { PAD_SHIFT, 54, 45, 61, PAD_SHIFT, 60, 72, 63, 64 };
    /* Y: next target, buy armour, power, offence (D-pad up, down, left, right) */
    static const signed char with_y[4] = { 68, 73, 67, 69 };
    /* Start: horn, doors, inventory; cockpit, replay, minimap, HUD detail */
    static const signed char with_start[PAD_BUTTONS] = { PAD_NONE, 59, PAD_NONE, 74, 62, 46, 58, 35, 76 };
    int action = PAD_NONE;

    if (pState->shift == PAD_Y && pButton >= PAD_UP) {
        action = with_y[pButton - PAD_UP];
    } else if (pState->shift == PAD_START) {
        action = with_start[pButton];
    }
    if (action != PAD_NONE) {
        pState->used = 1;
        return action;
    }
    if (pState->shift == PAD_NONE && plain[pButton] == PAD_SHIFT) {
        pState->shift = pButton;
        pState->used = 0;
        return PAD_SHIFT;
    }
    if (plain[pButton] == PAD_SHIFT) { /* the other shift, while one is held */
        return pButton == PAD_Y ? 57 : PAD_PAUSE;
    }
    if (pMap && pButton >= PAD_UP) {
        return 31 + pButton - PAD_UP; /* move the map window */
    }
    return plain[pButton];
}

/* A button that went down as PAD_SHIFT was let go: a tap if nothing used it. */
static inline void DCPadRelease(tPad_shift* pState, int pButton, unsigned long long pNow) {
    if (pButton != pState->shift) {
        return;
    }
    if (!pState->used) {
        pState->tap = pButton == PAD_Y ? 57 : PAD_PAUSE;
        pState->tap_until = pNow + PAD_TAP_MS;
    }
    pState->shift = PAD_NONE;
}

#endif
