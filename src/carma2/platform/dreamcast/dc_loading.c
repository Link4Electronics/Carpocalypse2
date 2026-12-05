/* Dreamcast: the loading screens. A thread of its own draws them while the main
 * thread loads: the controls pages of a race load (or the game's loading screen at
 * start-up), a smooth bar with a pedestrian running on it in panic (out of
 * breath, dancing, begging or angry while it stands still), and at the end of a
 * race load a pulsing "press A". Its pictures come from tools/dreamcast/controls.py. */
#include <kos.h>
#include <malloc.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "globvars.h"
#include "platform.h"

#define PAGES 3
#define BAR_X 160
#define BAR_Y 382
#define BAR_W 320
#define BAR_H 12
/* what the bar and its runner draw over: kept to be put back every frame */
#define STRIP_X 128
#define STRIP_Y 356
#define STRIP_W 384
#define STRIP_H 60
#define PROMPT_X 100
#define PROMPT_Y 420
#define PROMPT_W 440
#define PROMPT_H 30
#define NOTICE_Y 225
#define KEY 0xF81F
#define FRAME_MS 40
/* the runner's animations, in the file's order (peds.py), and their frame times */
#define ANIMS 5 /* the run, then those of a standstill */
#define RUN 0
/* the bar moves at this speed (percent a second) or faster: the pedestrian runs;
 * slower for STILL_MS, it stops (the creep between two steps counts as still) */
#define MOVING_SPEED 2.0f
#define STILL_MS 400
/* the runner's frame: this high, the figure standing on its bottom edge with the
 * top rows empty (tools/dreamcast/peds.py) */
#define RUNNER_H 48
#define RUNNER_EMPTY 8

/* the rows of the overlay the video driver uploads: only those that changed
 * (dcrend/video.c); 0 and 480 put it back as it was */
extern int gDCOverlayTop, gDCOverlayBottom;

/* the runner's file: header, then sets of frames * width * height pixels: anims
 * sets per plain pedestrian, then one (running) per burning one */
typedef struct {
    uint16_t plain, burning, anims, frames, width, height;
} tRunner_header;

static struct {
    kthread_t* thread;
    volatile int target; /* percent */
    volatile int finish; /* the load is over: reach 100, ask for A if there are pages */
    int pages;           /* 1: a race load with its controls pages */
    uint8_t* page[PAGES];
    uint8_t* prompt;     /* the text's alpha, PROMPT_W x PROMPT_H */
    uint16_t* runner;    /* the frames of the one chosen */
    int sets;            /* its animations: ANIMS, or 1 if burning */
    tRunner_header info;
    uint16_t* strip;
} gLoad;

static int gRace_load; /* from DCRaceLoadBegin to the load's end */

static uint16_t* Pixel(int x, int y) {
    return (uint16_t*)((uint8_t*)gBack_screen->pixels + y * gBack_screen->row_bytes) + x;
}

static int ScreenFits(void) {
    return gBack_screen->width == 640 && gBack_screen->height == 480 && gBack_screen->pixels != NULL;
}

static void* ReadFile(const char* pPath) {
    file_t file = fs_open(pPath, O_RDONLY);
    size_t size;
    void* data = NULL;

    if (file < 0) {
        printf("loading: no %s\n", pPath);
        return NULL;
    }
    size = fs_total(file);
    data = malloc(size);
    if (data != NULL && fs_read(file, data, size) != (ssize_t)size) {
        free(data);
        data = NULL;
    }
    fs_close(file);
    return data;
}

/* The game's loading screen without its 600 K pixelmap: after a few races the
 * 16 MB heap has no block that big left. */
static void LoadingScreen(void) {
    file_t file = fs_open("/cd/SCREENS/LOADSCRN.565", O_RDONLY);
    int y;

    memset(gBack_screen->pixels, 0, gBack_screen->row_bytes * gBack_screen->height);
    if (file < 0) {
        printf("loading: no LOADSCRN.565\n");
        return;
    }
    for (y = 0; y < 480 && fs_read(file, Pixel(0, y), 640 * 2) == 640 * 2; y++) {
    }
    fs_close(file);
}

/* A page: 256 colours, then runs of (length, colour) bytes. */
static void DrawPage(const uint8_t* pData) {
    const uint16_t* palette = (const uint16_t*)pData;
    const uint8_t* run = pData + 512;
    int x = 0, y = 0;

    while (y < 480) {
        int n = *run++;
        uint16_t colour = palette[*run++];

        while (n-- > 0 && y < 480) {
            *Pixel(x, y) = colour;
            if (++x == 640) {
                x = 0;
                y++;
            }
        }
    }
}

/* A bar with round ends and a smooth edge, blended over what is there (alpha up
 * to 256), as the menus draw theirs. */
static void Pill(int x, int y, int w, int h, uint16_t pColour, int pAlpha) {
    const float r = h * 0.5f;
    const int red = pColour >> 11, green = pColour >> 5 & 63, blue = pColour & 31;
    int i, j;

    for (j = 0; j < h; j++) {
        uint16_t* p = Pixel(x, y + j);
        float dy = j + 0.5f - r;
        float inset = r - sqrtf(r * r - dy * dy);

        for (i = 0; i < w; i++) {
            float cover = (i < w - 1 - i ? i : w - 1 - i) + 1 - inset; /* of this pixel */
            int a, d;

            if (cover <= 0.0f) {
                continue;
            }
            a = cover < 1.0f ? (int)(pAlpha * cover) : pAlpha;
            d = p[i];
            p[i] = ((d >> 11) + ((red - (d >> 11)) * a >> 8)) << 11
                | ((d >> 5 & 63) + ((green - (d >> 5 & 63)) * a >> 8)) << 5
                | ((d & 31) + ((blue - (d & 31)) * a >> 8));
        }
    }
}

static void CopyStrip(int pSave) {
    int y;

    for (y = 0; y < STRIP_H; y++) {
        if (pSave) {
            memcpy(gLoad.strip + y * STRIP_W, Pixel(STRIP_X, STRIP_Y + y), STRIP_W * 2);
        } else {
            memcpy(Pixel(STRIP_X, STRIP_Y + y), gLoad.strip + y * STRIP_W, STRIP_W * 2);
        }
    }
}

static void DrawBar(float pShown, int pAnim, unsigned pTime) {
    int filled = (int)(BAR_W * pShown / 100.0f);

    /* a see-through dark red track, seen on the black pages too; the fill inside it */
    Pill(BAR_X - 3, BAR_Y - 3, BAR_W + 6, BAR_H + 6, 0x7000, 150);
    Pill(BAR_X, BAR_Y, filled, BAR_H, 0xfd20, 256); /* orange */
    if (gLoad.runner != NULL) {
        const int w = gLoad.info.width, h = gLoad.info.height;
        static const unsigned frame_ms[ANIMS] = { 80, 110, 145, 120, 150 };
        const int anim = pAnim < gLoad.sets ? pAnim : RUN;
        const uint16_t* s = gLoad.runner + (anim * gLoad.info.frames + pTime / frame_ms[anim] % gLoad.info.frames) * w * h;
        const int left = BAR_X + filled - w / 2;
        const int top = BAR_Y + BAR_H / 2 - (h + RUNNER_EMPTY) / 2; /* the bar through its middle */
        int x, y;

        for (y = 0; y < h; y++, s += w) {
            uint16_t* d = Pixel(left, top + y);

            for (x = 0; x < w; x++) {
                if (s[x] != KEY) {
                    d[x] = s[x];
                }
            }
        }
    }
}

/* A red box with a line of white text (its alpha, PROMPT_W x PROMPT_H). */
static void DrawBox(int pTop, const uint8_t* pText, int pRed, int pBlue) {
    int x, y;

    for (y = 0; y < PROMPT_H; y++) {
        uint16_t* d = Pixel(PROMPT_X, pTop + y);
        const uint8_t* a = pText + y * PROMPT_W;
        int edge = y < PROMPT_H / 2 ? y : PROMPT_H - 1 - y;
        int cut = edge < 6 ? (6 - edge) * (6 - edge) / 6 : 0; /* rounded corners */

        for (x = cut; x < PROMPT_W - cut; x++) {
            int r = pRed + (255 - pRed) * a[x] / 255;
            int g = 235 * a[x] / 255;
            int b = pBlue + (235 - pBlue) * a[x] / 255;

            d[x] = (r >> 3) << 11 | (g >> 2) << 5 | b >> 3;
        }
    }
}

/* The box fades between dark and bright red every 1.5 s. */
static void DrawPrompt(unsigned pTime) {
    float t = (pTime % 1500) / 750.0f;

    t = t > 1.0f ? 2.0f - t : t;
    t = t * t * (3.0f - 2.0f * t); /* no sharp turn at either end */
    DrawBox(PROMPT_Y, gLoad.prompt, 55 + (int)(150 * t), 4 + (int)(6 * t));
}

/* What the player holds: bit 0 previous page, bit 1 next page, bit 2 go on. */
static int Input(void) {
    maple_device_t* pad = maple_enum_type(0, MAPLE_FUNC_CONTROLLER);
    maple_device_t* kbd = maple_enum_type(0, MAPLE_FUNC_KEYBOARD);
    cont_state_t* c = pad != NULL ? (cont_state_t*)maple_dev_status(pad) : NULL;
    kbd_state_t* k = kbd != NULL ? (kbd_state_t*)maple_dev_status(kbd) : NULL;
    int held = 0;

    if (c != NULL) {
        held |= (c->buttons & CONT_DPAD_LEFT) || c->ltrig > 64 ? 1 : 0;
        held |= (c->buttons & CONT_DPAD_RIGHT) || c->rtrig > 64 ? 2 : 0;
        held |= c->buttons & CONT_A ? 4 : 0;
    }
    if (k != NULL) {
        held |= k->key_states[KBD_KEY_LEFT].is_down ? 1 : 0;
        held |= k->key_states[KBD_KEY_RIGHT].is_down ? 2 : 0;
        held |= k->key_states[KBD_KEY_ENTER].is_down ? 4 : 0;
    }
    return held;
}

static void Present(int pTop, int pBottom) {
    gDCOverlayTop = pTop;
    gDCOverlayBottom = pBottom;
    PDScreenBufferSwap(0);
    gDCOverlayTop = 0;
    gDCOverlayBottom = 480;
}

static void* Run(void* pArg) {
    float shown = 0.0f;
    uint64_t start = timer_ms_gettime64(), last = start;
    int page = 0, drawn = -1, held = Input(), accepted = 0;
    int full = 2; /* whole-screen uploads still due */
    uint64_t moved = start, since = start; /* the bar's last move; the animation's start */
    unsigned random = (unsigned)timer_us_gettime64();
    int anim = RUN;

    (void)pArg;
    for (;;) {
        uint64_t now = timer_ms_gettime64();
        float dt = (now - last) / 1000.0f;
        int input = Input(), pressed = input & ~held;
        int target = gLoad.finish ? 100 : gLoad.target;
        int ready, next;
        float before = shown;

        last = now;
        held = input;
        if (gLoad.pages) {
            page = (page + (pressed & 2 ? 1 : 0) + (pressed & 1 ? PAGES - 1 : 0)) % PAGES;
        }
        if (page != drawn) {
            if (gLoad.pages) {
                DrawPage(gLoad.page[page]);
            }
            CopyStrip(drawn < 0 || gLoad.pages);
            drawn = page;
            full = 2;
        }
        /* towards the target, faster the further it is; past it only a creep,
         * so that a long step does not look hung */
        if (shown < target) {
            float step = (target - shown) * 4.0f;

            shown += (step < 15.0f ? 15.0f : step) * dt;
            shown = shown > target ? target : shown;
        } else if (!gLoad.finish && shown < target + 4 && shown < 99.0f) {
            shown += 0.5f * dt;
        }
        ready = gLoad.finish && shown >= 100.0f;
        if (shown - before > MOVING_SPEED * dt) {
            moved = now;
        }
        /* running while it moves; at each stop one of the others, at random */
        next = now - moved < STILL_MS ? RUN : anim;
        if (next == RUN && now - moved >= STILL_MS) {
            random = random * 1664525u + 1013904223u;
            next = RUN + 1 + (random >> 16) % (ANIMS - 1);
        }
        if (next != anim) {
            anim = next;
            since = now;
        }
        CopyStrip(0);
        DrawBar(shown, anim, (unsigned)(now - since));
        if (ready) {
            if (!gLoad.pages) {
                Present(full ? 0 : STRIP_Y, full ? 480 : STRIP_Y + STRIP_H);
                break;
            }
            DrawPrompt((unsigned)(now - start));
            accepted |= pressed & 4;
#ifdef CARPOCALYPSE2_DC_AUTOPLAY
            accepted = 1; /* unattended test: nobody presses A */
#endif
        }
        if (full > 0) {
            full--;
            Present(0, 480);
        } else {
            Present(STRIP_Y, ready ? PROMPT_Y + PROMPT_H : STRIP_Y + STRIP_H);
        }
        if (accepted && !(input & 4)) { /* let go: the race must not start braking */
            break;
        }
        thd_sleep(FRAME_MS);
    }
    return NULL;
}

/* One pedestrian of RUNNERS.BIN, one time in six a burning one. */
static void LoadRunner(void) {
    file_t file = fs_open("/cd/SCREENS/RUNNERS.BIN", O_RDONLY);
    unsigned r = (unsigned)timer_us_gettime64();
    tRunner_header* info = &gLoad.info;
    size_t size, offset;
    int pick;

    if (file < 0) {
        return;
    }
    if (fs_read(file, info, sizeof(*info)) == sizeof(*info) && info->plain > 0 && info->frames > 0
        && info->anims == ANIMS && info->width <= 40 && info->height == RUNNER_H) {
        r = r * 2654435761u >> 8;
        pick = info->burning > 0 && r % 6 == 0 ? info->plain + r / 6 % info->burning : r / 6 % info->plain;
        size = (size_t)info->frames * info->width * info->height * 2; /* of one set */
        gLoad.sets = pick < info->plain ? ANIMS : 1;
        pick = pick < info->plain ? pick * ANIMS : info->plain * ANIMS + pick - info->plain;
        offset = sizeof(*info) + pick * size;
        size *= gLoad.sets;
        gLoad.runner = malloc(size);
        if (gLoad.runner != NULL
            && (fs_seek(file, offset, SEEK_SET) < 0 || fs_read(file, gLoad.runner, size) != (ssize_t)size)) {
            free(gLoad.runner);
            gLoad.runner = NULL;
        }
    }
    fs_close(file);
}

static void Free(void) {
    int i;

    for (i = 0; i < PAGES; i++) {
        free(gLoad.page[i]);
    }
    free(gLoad.prompt);
    free(gLoad.runner);
    free(gLoad.strip);
    memset(&gLoad, 0, sizeof(gLoad));
}

int DCLoadingBusy(void) {
    return gLoad.thread != NULL;
}

/* True when the caller may put the screen up: while a load is drawn, only its thread. */
int DCLoadingOwnsScreen(void) {
    return gLoad.thread == NULL || thd_get_current() == gLoad.thread;
}

static void Begin(int pPages) {
    static const char* const paths[PAGES] = {
        "/cd/SCREENS/CONTROLS.RLE", "/cd/SCREENS/CONTROLS2.RLE", "/cd/SCREENS/CONTROLS3.RLE"
    };
    int i;

    if (gLoad.thread != NULL || !ScreenFits()) {
        return;
    }
    if (pPages) {
        gLoad.prompt = ReadFile("/cd/SCREENS/PROMPT.A8");
        gLoad.pages = gLoad.prompt != NULL;
        for (i = 0; i < PAGES; i++) {
            gLoad.page[i] = ReadFile(paths[i]);
            gLoad.pages &= gLoad.page[i] != NULL;
        }
    }
    /* without the pages: the loading screen, and no "press A" */
    if (!gLoad.pages) {
        LoadingScreen();
    }
    LoadRunner();
    gLoad.strip = malloc(STRIP_W * STRIP_H * 2);
    if (gLoad.strip != NULL) {
        gLoad.thread = thd_create(false, Run, NULL);
    }
    if (gLoad.thread == NULL) {
        Free();
        PDScreenBufferSwap(0);
    }
}

int DCRaceLoading(void) {
    return gRace_load;
}

/* A race load: the controls pages. */
void DCRaceLoadBegin(void) {
    gRace_load = 1;
    Begin(1);
}

/* The start-up load: the game's own loading screen. */
void DCBootLoadBegin(void) {
    Begin(0);
}

void DCLoadingProgress(int pPercent) {
    if (pPercent > gLoad.target) {
        gLoad.target = pPercent;
    }
}

/* The load is over: the bar fills up and, after a race load, A (or Enter) is
 * waited for. Does nothing if no load is being drawn. */
void DCLoadingEnd(void) {
    gRace_load = 0;
    if (gLoad.thread == NULL) {
        return;
    }
    gLoad.finish = 1;
    thd_join(gLoad.thread, NULL);
    Free();
}

/* The load was given up: stop drawing, without asking for A. */
void DCLoadingAbort(void) {
    gLoad.pages = 0;
    DCLoadingEnd();
}

/* A one-line notice in the middle of the screen (a .A8 of controls.py), for
 * dc_options.c. Returns what DCNoticeEnd puts back, NULL if nothing was shown. */
void* DCNoticeBegin(const char* pPath) {
    uint8_t* text;
    uint16_t* under;
    int y;

    if (gLoad.thread != NULL || gBack_screen == NULL || !ScreenFits()) {
        return NULL;
    }
    text = ReadFile(pPath);
    under = text != NULL ? malloc(PROMPT_W * PROMPT_H * 2) : NULL;
    if (under != NULL) {
        for (y = 0; y < PROMPT_H; y++) {
            memcpy(under + y * PROMPT_W, Pixel(PROMPT_X, NOTICE_Y + y), PROMPT_W * 2);
        }
        /* the menus draw with the PVR, so the back screen holds an old picture (it showed lilac): black */
        memset(gBack_screen->pixels, 0, gBack_screen->row_bytes * gBack_screen->height);
        DrawBox(NOTICE_Y, text, 160, 8);
        PDScreenBufferSwap(0);
    }
    free(text);
    return under;
}

void DCNoticeEnd(void* pUnder) {
    int y;

    if (pUnder == NULL) {
        return;
    }
    for (y = 0; y < PROMPT_H; y++) {
        memcpy(Pixel(PROMPT_X, NOTICE_Y + y), (uint16_t*)pUnder + y * PROMPT_W, PROMPT_W * 2);
    }
    PDScreenBufferSwap(0);
    free(pUnder);
}
