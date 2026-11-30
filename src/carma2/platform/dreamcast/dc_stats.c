/* Dreamcast: on-screen meter drawn over the race, and "a race is on screen". */
#include <kos.h>
#include <dc/sound/sound.h>
#include <malloc.h>
#include <stdio.h>
#include <unistd.h>

#include <brender/brender.h>

extern uint64_t gDCPvrWaitUs; /* dcrend/video.c */
extern int gDCHudHidden;      /* dcrend/video.c: this frame's 2D layer is not shown */
extern void DCMusicStatus(int* pTrack, unsigned* pSecond, int* pVolume); /* dc_music.c */

static uint64_t gRace_frame_at;

int DCRaceActive(void) {
    return gRace_frame_at != 0 && timer_us_gettime64() - gRace_frame_at < 250000;
}

/* Called once per rendered race frame, after the HUD. */
void DCRaceFrame(br_pixelmap* pScreen, const float* pPos, int pWheels) {
    static uint64_t window_start, wait_start, memory_at;
    static unsigned frames, fps, cpu;
    static unsigned ram, vram, aica;
    uint64_t now = timer_us_gettime64();
    static char meter[80], where[80];
    static uint64_t text_at;
    int x, y;
    int track, volume;
    unsigned second;

    if (!DCRaceActive()) { /* first frame after a menu or a load */
        window_start = now;
        wait_start = gDCPvrWaitUs;
        frames = 0;
        memory_at = 0;
    }
    gRace_frame_at = now;
    frames++;
    if (now - window_start >= 1000000) {
        uint64_t elapsed = now - window_start;
        uint64_t waited = gDCPvrWaitUs - wait_start;

        fps = (unsigned)((frames * 1000000ull + elapsed / 2) / elapsed);
        cpu = waited < elapsed ? (unsigned)((elapsed - waited) * 100 / elapsed) : 0;
        window_start = now;
        wait_start = gDCPvrWaitUs;
        frames = 0;
    }
    if (memory_at == 0 || now - memory_at >= 2000000) { /* mallinfo walks the heap */
        /* free: untouched space below the main stack, plus holes in the heap */
        ram = (unsigned)(_arch_mem_top - 0x10000 - (uintptr_t)sbrk(0)) + (unsigned)mallinfo().fordblks;
        vram = (unsigned)pvr_mem_available();
        aica = (unsigned)snd_mem_available();
        memory_at = now;
    }
    if (gDCHudHidden) {
        return;
    }
    if (text_at == 0 || now - text_at >= 250000) { /* printf showed in profiles */
        text_at = now;
        snprintf(meter, sizeof(meter), "FPS %u  CPU %u%%  RAM %uK  VRAM %uK  AICA %uK libres",
            fps, cpu, ram / 1024, vram / 1024, aica / 1024);
        /* where the car is, so a screenshot pins down a fault in the level */
        DCMusicStatus(&track, &second, &volume);
        snprintf(where, sizeof(where), "POS %d %d %d  ruedas %d  MUS %d %us v%d", (int)(pPos[0] * 10), (int)(pPos[1] * 10), (int)(pPos[2] * 10), pWheels,
            track, second, volume);
    }
    x = 150 - pScreen->origin_x;
    y = 456 - pScreen->origin_y;
    BrPixelmapRectangleFill(pScreen, x - 2, y - 1, BrPixelmapTextWidth(pScreen, BrFontProp7x9, meter) + 4, 11, 0);
    BrPixelmapText(pScreen, x, y, 0xffe0, BrFontProp7x9, meter);
    y -= 12;
    BrPixelmapRectangleFill(pScreen, x - 2, y - 1, BrPixelmapTextWidth(pScreen, BrFontProp7x9, where) + 4, 11, 0);
    BrPixelmapText(pScreen, x, y, 0xffe0, BrFontProp7x9, where);
}
