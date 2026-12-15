/* Dreamcast: the start selector (after TRX's dc_level_select.c). Shown once the
 * video is up, ahead of the long load: its main menu, or one of its races. BIOS font,
 * first controller: up/down pick, left/right jump a screen, A or Start goes. */
#include <kos.h>
#include <dc/biosfont.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "globvars.h"
#include "platform.h"

#define ROWS 15
#define PICK (CONT_A | CONT_START)

static int gStart_race = -1; /* the one picked, until the main menu takes it */

int DCTakeStartRace(void) {
    int race = gStart_race;

    gStart_race = -1;
    return race;
}

static void Text(int pRow, const char* pText) {
    bfont_draw_str((uint8_t*)gBack_screen->pixels + (8 + pRow * 24) * gBack_screen->row_bytes + 64 * 2,
        gBack_screen->row_bytes / 2, 1, pText);
}

static void Draw(int pSelected) {
    int count = gNumber_of_races + 1;
    int first = pSelected - ROWS / 2;
    int i;

    if (first > count - ROWS) {
        first = count - ROWS;
    }
    if (first < 0) {
        first = 0;
    }
    memset(gBack_screen->pixels, 0, gBack_screen->row_bytes * gBack_screen->height);
    Text(0, "CARMAGEDDON 2 - totoro222");
    Text(1, "A: empezar   izq/der: saltar");
    for (i = first; i < first + ROWS && i < count; i++) {
        char line[52];

        if (i == 0) {
            snprintf(line, sizeof(line), "%c Menu principal", i == pSelected ? '>' : ' ');
        } else {
            snprintf(line, sizeof(line), "%c %2d %.26s (%.12s)", i == pSelected ? '>' : ' ', i, gRace_list[i - 1].name,
                gRace_list[i - 1].file_name);
        }
        Text(3 + i - first, line);
    }
    PDScreenBufferSwap(0);
}

static uint32_t Buttons(void) {
    maple_device_t* pad = maple_enum_type(0, MAPLE_FUNC_CONTROLLER);
    cont_state_t* state = pad != NULL ? (cont_state_t*)maple_dev_status(pad) : NULL;

    return state != NULL ? state->buttons : 0;
}

void DCSelectStart(void) {
    int count = gNumber_of_races + 1;
    int selected = 0;
    uint32_t held;

    if (gBack_screen->width != 640 || gBack_screen->height != 480 || gBack_screen->pixels == NULL) {
        return;
    }
#ifdef CARPOCALYPSE2_DC_AUTOPLAY
    gStart_race = 2; /* unattended test: straight into the third race */
    (void)held; (void)count;
    return;
#endif
    Draw(selected);
    held = Buttons(); /* one held since the load does nothing */
    for (;;) {
        uint32_t now = Buttons();
        uint32_t pressed = now & ~held;
        int next = selected;

        held = now;
        if (pressed & PICK) {
            break;
        }
        if (pressed & CONT_DPAD_UP) {
            next = (selected + count - 1) % count;
        } else if (pressed & CONT_DPAD_DOWN) {
            next = (selected + 1) % count;
        } else if (pressed & CONT_DPAD_LEFT) {
            next = selected > ROWS ? selected - ROWS : 0;
        } else if (pressed & CONT_DPAD_RIGHT) {
            next = selected + ROWS < count ? selected + ROWS : count - 1;
        }
        if (next != selected) {
            selected = next;
            Draw(selected);
        }
        thd_sleep(16);
    }
    while (Buttons() & PICK) { /* the game must not see this press */
        thd_sleep(10);
    }
    printf("select: %d %s\n", selected - 1, selected > 0 ? gRace_list[selected - 1].name : "main menu");
    gStart_race = selected - 1;
}
