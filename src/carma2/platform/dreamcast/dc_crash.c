/* Dreamcast: nothing ends the game in silence (after TRX's dc_strict.c). A
 * console under DreamShell loads the disc again after an exception, a panic,
 * abort() or exit(), so each of them is written on the screen and the game
 * stops there. What cannot be caught (a hard reset) leaves a note in RAM, which
 * the next start shows: the last file opened. */
#include <kos.h>
#include <arch/irq.h>
#include <dc/biosfont.h>
#include <dc/video.h>
#include <errno.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define NOTE_MAGIC 0x43324443u
/* bottom of the main thread's stack area, which the game never gets down to;
 * uncached, so it is in RAM when the console restarts */
#define NOTE ((volatile tNote*)0xacff0200u)
#define LOAD_ADDRESS 0x8c010000u /* where the game starts; a loader must sit below */

typedef struct {
    uint32_t magic;
    uint32_t ms;
    char file[96];
} tNote;

static const char* gFatal; /* PDFatalError's text */
static int gArmed; /* the last run's note has been read: files are noted from now on */

static uint32_t LoaderAddress(void) {
    return *(volatile uint32_t*)0x8c0000bcu; /* the GD-ROM system call vector */
}

/* One BIOS font glyph (12x24, two rows in three bytes). KallistiOS' bfont_draw_*
 * lock the font through thd_poll, which asserts inside an exception. */
static void DrawChar(uint16_t* pDst, char pChar) {
    const uint8_t* glyph = bfont_find_char((unsigned char)pChar);
    int y, x;

    for (y = 0; y < 24; y += 2, glyph += 3) {
        uint32_t bits = (uint32_t)glyph[0] << 16 | (uint32_t)glyph[1] << 8 | glyph[2];

        for (x = 0; x < 12; x++) {
            pDst[y * 640 + x] = bits & (0x800000u >> x) ? 0xffff : 0;
            pDst[(y + 1) * 640 + x] = bits & (0x800u >> x) ? 0xffff : 0;
        }
    }
}

/* Straight into the frame buffer being shown: it needs neither the PowerVR nor
 * a thread, so it also works from an exception. */
static void Draw(const char* pText) {
    uint16_t* fb = (uint16_t*)(0xa5000000u + (*(volatile uint32_t*)0xa05f8050u & 0x00ffffffu));
    int row;

    if (vid_mode == NULL || vid_mode->pm != PM_RGB565 || vid_mode->width != 640) {
        return;
    }
    memset(fb, 0, 640 * 2 * 19 * 24);
    for (row = 0; row < 19 && *pText != '\0'; row++) {
        int n = 0;

        while (pText[n] != '\0' && pText[n] != '\n' && n < 52) {
            DrawChar(fb + (row * 24 + 12) * 640 + 8 + n * 12, pText[n]);
            n++;
        }
        pText += n;
        if (*pText == '\n') {
            pText++;
        }
    }
}

static __noreturn void Halt(void) {
    irq_disable();
    for (;;) {
    }
}

static void Report(const char* pFmt, ...) {
    static char text[1024];
    static int reported;
    char file[sizeof(NOTE->file)];
    va_list va;
    size_t at;
    unsigned i;

    if (reported) { /* the report itself failed, or the exit did: keep the first */
        Halt();
    }
    reported = 1;
    for (i = 0; i < sizeof(file); i++) {
        file[i] = NOTE->file[i];
    }
    file[sizeof(file) - 1] = '\0';
    va_start(va, pFmt);
    at = vsnprintf(text, sizeof(text), pFmt, va);
    va_end(va);
    if (at < sizeof(text)) {
        snprintf(text + at, sizeof(text) - at, "\n%s%s\nt=%u ms  loader %08lx\nultimo archivo:\n%s",
            gFatal != NULL ? "error: " : "", gFatal != NULL ? gFatal : "",
            (unsigned)timer_ms_gettime64(), (unsigned long)LoaderAddress(), file);
    }
    Draw(text); /* first: the serial print is the part that can fail */
    printf("[crash] %s\n", text);
}

static void OnException(irq_t pCode, irq_context_t* pContext, void* pData) {
    (void)pData;
    Report("CARMA2: EXCEPCION %03x\n(sacar foto a esta pantalla)\npc %08lx  pr %08lx\n"
           "direccion %08lx  sp %08lx\nr0 %08lx r1 %08lx r2 %08lx\nr3 %08lx r4 %08lx r5 %08lx\n"
           "r6 %08lx r7 %08lx r8 %08lx\nr9 %08lx r10 %08lx r11 %08lx\nr12 %08lx r13 %08lx r14 %08lx",
        (unsigned)pCode, (unsigned long)pContext->pc, (unsigned long)pContext->pr,
        (unsigned long)*(volatile uint32_t*)0xff00000cu, (unsigned long)pContext->r[15],
        (unsigned long)pContext->r[0], (unsigned long)pContext->r[1], (unsigned long)pContext->r[2],
        (unsigned long)pContext->r[3], (unsigned long)pContext->r[4], (unsigned long)pContext->r[5],
        (unsigned long)pContext->r[6], (unsigned long)pContext->r[7], (unsigned long)pContext->r[8],
        (unsigned long)pContext->r[9], (unsigned long)pContext->r[10], (unsigned long)pContext->r[11],
        (unsigned long)pContext->r[12], (unsigned long)pContext->r[13], (unsigned long)pContext->r[14]);
    Halt();
}

void __wrap_arch_panic(const char* pMessage) {
    Report("CARMA2: KERNEL PANIC\n%s\ndesde %08lx", pMessage, (unsigned long)__builtin_return_address(0));
    Halt();
}

void __wrap_arch_abort(void) {
    Report("CARMA2: ABORT\ndesde %08lx", (unsigned long)__builtin_return_address(0));
    Halt();
}

void __wrap_abort(void) {
    Report("CARMA2: abort()\ndesde %08lx", (unsigned long)__builtin_return_address(0));
    Halt();
}

void __real_arch_exit_handler(int pCode) __noreturn;

void __wrap_arch_exit_handler(int pCode) {
    Report("CARMA2: EL JUEGO TERMINO (codigo %d)", pCode);
    if (pCode != 0 || gFatal != NULL) {
        Halt();
    }
    thd_sleep(15000); /* quit from the menu: shown, then back to the loader */
    NOTE->magic = 0;
    __real_arch_exit_handler(pCode);
}

file_t __real_fs_open(const char* pPath, int pMode);
int DCDiscMissing(const char* pPath); /* dc_disc.c */
file_t DCCacheOpen(const char* pPath, int pMode);

file_t __wrap_fs_open(const char* pPath, int pMode) {
    unsigned i;

    if (gArmed) { /* KallistiOS opens files of its own before main */
        for (i = 0; i < sizeof(NOTE->file) - 1 && pPath[i] != '\0'; i++) {
            NOTE->file[i] = pPath[i];
        }
        NOTE->file[i] = '\0';
        NOTE->ms = (uint32_t)timer_ms_gettime64();
        NOTE->magic = NOTE_MAGIC;
    }
    if (DCDiscMissing(pPath)) {
        errno = ENOENT;
        return -1;
    }
    return DCCacheOpen(pPath, pMode); /* dc_cdcache.c */
}

void DCCrashFatal(const char* pMessage) {
    static char text[200];

    snprintf(text, sizeof(text), "%s", pMessage);
    gFatal = text;
}

/* First thing in main. */
void DCCrashInit(void) {
    static char text[512];
    uint32_t loader = LoaderAddress();
    size_t at = 0;

    irq_set_handler(EXC_UNHANDLED_EXC, OnException, NULL);
    irq_set_handler(EXC_DOUBLE_FAULT, OnException, NULL);
    printf("[crash] loader vector %08lx\n", (unsigned long)loader);
    text[0] = '\0';
    if (NOTE->magic == NOTE_MAGIC) {
        char file[sizeof(NOTE->file)];
        unsigned i;

        for (i = 0; i < sizeof(file); i++) {
            file[i] = NOTE->file[i];
        }
        file[sizeof(file) - 1] = '\0';
        at = snprintf(text, sizeof(text), "CARMA2: la corrida anterior se corto\na los %u ms, ultimo archivo:\n%s\n",
            (unsigned)NOTE->ms, file);
        NOTE->magic = 0;
    }
    if ((loader & 0x1fffffffu) >= (LOAD_ADDRESS & 0x1fffffffu)) {
        snprintf(text + at, sizeof(text) - at, "OJO: el loader esta en %08lx, dentro de\nla memoria del juego. Usar 8c004000.\n",
            (unsigned long)loader);
    }
    if (text[0] != '\0') {
        printf("%s", text);
        Draw(text);
        thd_sleep(15000);
    }
    NOTE->file[0] = '\0';
    gArmed = 1;
}
