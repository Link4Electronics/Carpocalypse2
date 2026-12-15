/* Joins consecutive faces of a group into PVR triangle strips: a face that
 * holds the last two vertices of the strip costs one vertex instead of three
 * (a quad takes 4 vertices, not 6). Back faces are culled by the caller, so the
 * winding inside a strip does not matter. Host test: tools/tests/strip_test.c */
#ifndef _DC_STRIP_H_
#define _DC_STRIP_H_

#include <stdint.h>

typedef struct dc_strip {
    int a, b; /* the last two vertex indices of the open strip; a < 0: none */
} dc_strip;

/* Vertices to append for `face`, written to order[]: 1 continues the open
 * strip, 3 starts a new one. `next` (may be NULL) picks the order of a new
 * strip so that the edge shared with it comes last. */
static inline int DCStripAdd(dc_strip* s, const uint16_t* face, const uint16_t* next, int order[3]) {
    int i, j, k = 0;

    if (s->a >= 0) {
        for (i = 0; i < 3; i++) {
            if (face[i] != s->a) {
                continue;
            }
            for (j = 0; j < 3; j++) {
                if (j != i && face[j] == s->b) {
                    order[0] = face[3 - i - j];
                    s->a = s->b;
                    s->b = order[0];
                    return 1;
                }
            }
        }
    }
    if (next != 0) {
        for (i = 0; i < 3; i++) { /* the one vertex of this face the next one lacks goes first */
            if (face[i] != next[0] && face[i] != next[1] && face[i] != next[2]) {
                k = i;
                break;
            }
        }
    }
    order[0] = face[k];
    order[1] = face[(k + 1) % 3];
    order[2] = face[(k + 2) % 3];
    s->a = order[1];
    s->b = order[2];
    return 3;
}

#endif /* _DC_STRIP_H_ */
