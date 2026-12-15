/* Dreamcast platform: system, files, timer and screen setup (KallistiOS). */
#include <kos.h>
#include <malloc.h>
#include <unistd.h>

#include "drmem.h"
#include "errors.h"
#include "globvars.h"
#include "grafdata.h"
#include "graphics2.h"
#include "init.h"
#include "input.h"
#include "platform.h"
#include "utility.h"

#include "brdcrend.h"

#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

/* The PVR output device registered by the Dreamcast BRender driver. */
#define DC_RENDERER "DCPVR"

tGraf_spec gGraf_specs[2] = {
    { 8, 1, 0, 320, 200, 0, 0, "32X20X8", "320x200 init string", 320, 320, 200, 0 },
    { 8, 1, 0, 640, 480, 0, 0, "64X48X8", "640x480 init string", 640, 640, 480, 0 },
};
int gGraf_spec_index;
int gNbPixelBits;
void* gHWnd;
void* gPDActionReplayBuffer;
int gPDActionReplayBufferSize;

static br_diaghandler gPD_error_handler;
static int gExit_code;

/* ---- system ---- */

void C2_HOOK_FASTCALL PDInitialiseSystem(void) {
    gBack_screen = NULL;
    gScreen = NULL;
}

C2_NORETURN void C2_HOOK_FASTCALL PDShutdownSystem(void) {
    static int been_here;

    gBack_screen = NULL;
    if (!been_here) {
        been_here = 1;
        dr_dprintf("PDShutdownSystem()");
        CloseDiagnostics();
    }
    exit(gExit_code); /* KOS returns to the loader / BIOS menu */
}

C2_NORETURN void C2_HOOK_FASTCALL PDFatalError(const char* pThe_str) {
    if (pThe_str == NULL) {
        pThe_str = "NULL str1";
    }
    dr_dprintf("FATAL ERROR: %s", pThe_str);
    dbglog(DBG_CRITICAL, "carpocalypse2 fatal error: %s\n", pThe_str);
    gExit_code = 700;
    void DCCrashFatal(const char* pMessage); /* dc_crash.c */
    DCCrashFatal(pThe_str);
    if (gBr_initialized) {
        DRBrEnd();
    }
    PDShutdownSystem();
}

void C2_HOOK_FASTCALL PDEnterDebugger(const char* pStr) {
    dbglog(DBG_ERROR, "PDEnterDebugger(): %s\n", pStr);
}

static void OnWarnCallback(char* text) {
    dr_dprintf("BRender WARNING: '%s'", text);
}

static void OnErrorCallback(char* text) {
    static char message[512];

    snprintf(message, sizeof(message), "BRender error detected:\n%s", text != NULL ? text : "NULL str2");
    PDFatalError(message);
}

void C2_HOOK_FASTCALL PDInstallErrorHandlers(void) {
    gPD_error_handler.identifier = "LlantisilioBlahBlahBlahOgOgOch";
    gPD_error_handler.warning = OnWarnCallback;
    gPD_error_handler.failure = OnErrorCallback;
    BrDiagHandlerSet(&gPD_error_handler);
}

int C2_HOOK_FASTCALL PDServiceSystem(tU32 pTime_since_last_call) {
    (void)pTime_since_last_call;
    return 0;
}

int C2_HOOK_FASTCALL PDIsWindowInactive(void) {
    return 0;
}

int C2_HOOK_FASTCALL PDDoWeLeadAnAustereExistance(void) {
    return 0;
}

void C2_HOOK_FASTCALL PDPageInProcessMemory(void) {
}

char C2_HOOK_FASTCALL PDConvertToASCIILessThan128(char pChar) {
    return (unsigned char)pChar > 0x7f ? ' ' : pChar;
}

void C2_HOOK_FASTCALL MAMSLock(void** pPtr) {
    (void)pPtr;
}

/* ponytail: no action replay on Dreamcast. The PC ports reserve 8 MB for it,
 * half the RAM of the console; the game copes with a zero-sized buffer. Give
 * it a small buffer once the real memory budget is measured. */
void C2_HOOK_FASTCALL PDReallyAllocateActionReplayBuffer(void) {
    gPDActionReplayBuffer = NULL;
    gPDActionReplayBufferSize = 0;
}

void C2_HOOK_FASTCALL PDDisposeActionReplayBuffer(void) {
}

/* ---- timer ---- */

void C2_HOOK_FASTCALL PDInitTimer(void) {
}

tU32 C2_HOOK_FASTCALL PDGetTotalTime(void) {
    return (tU32)timer_ms_gettime64();
}

int C2_HOOK_FASTCALL PDGetMicroseconds(void) {
    return (int)timer_us_gettime64();
}

void C2_HOOK_FASTCALL PDGetCurrentDate(char* pTimeStr) {
    time_t now = time(NULL);
    struct tm* t = localtime(&now);
    snprintf(pTimeStr, 30, "%d-%d-%d", t->tm_mday, t->tm_mon + 1, t->tm_year + 1900);
}

void C2_HOOK_FASTCALL PDGetCurrentTime(char* pTimeStr) {
    time_t now = time(NULL);
    struct tm* t = localtime(&now);
    snprintf(pTimeStr, 30, "%d:%d", t->tm_hour, t->tm_min);
}

/* ---- files ----
 * Game data lives on the disc under /cd (see dc_main.c). The ISO9660 driver
 * of KOS matches names case-insensitively, so no case fix-up is needed.
 * /cd is read-only: OPTIONS.TXT and the saved games go to a VMU (dc_options.c). */

void C2_HOOK_FASTCALL PDSetFileVariables(void) {
    gDir_separator = "/";
}

void C2_HOOK_FASTCALL PDBuildAppPath(char* pThe_path) {
    strcpy(pThe_path, "/cd/");
}

const char* carpocalypse2_fix_path_case(const char* pPath) {
    return pPath;
}

int C2_HOOK_FASTCALL PDCheckDriveExists2(const char* pThe_path, const char* pFile_name, tU32 pMin_size) {
    char the_path[256];
    struct stat s;

    if (pFile_name != NULL) {
        PathCat(the_path, pThe_path, pFile_name);
    } else {
        strcpy(the_path, pThe_path);
    }
    return stat(the_path, &s) == 0 && S_ISREG(s.st_mode) && (tU32)s.st_size >= pMin_size;
}

static int IsDir(const char* pPath) {
    struct stat s;
    return stat(pPath, &s) == 0 && S_ISDIR(s.st_mode);
}

/* The PC ports glob "*.*" here: regular files with a dot in the name. */
int C2_HOOK_FASTCALL PDEnumPath(const char* path, tEnumPathCallback pCallback, void* data) {
    DIR* d = opendir(path);
    struct dirent* e;
    int res = 0;

    if (d == NULL) {
        return 0;
    }
    while (res == 0 && (e = readdir(d)) != NULL) {
        tPath_name found_path;
        size_t l = strlen(e->d_name);

        if (strchr(e->d_name, '.') == NULL || e->d_name[0] == '.') {
            continue;
        }
        if (l >= 4 && strcasecmp(e->d_name + l - 4, ".lnk") == 0) {
            continue;
        }
        PathCat(found_path, path, e->d_name);
        if (!IsDir(found_path)) {
            res = pCallback(found_path, data);
        }
    }
    closedir(d);
    return res;
}

void C2_HOOK_FASTCALL PDForEveryFileRecurse(const char* pThe_path, tPDForEveryFileRecurse_cbfn pAction_routine) {
    DIR* d = opendir(pThe_path);
    struct dirent* e;

    if (d == NULL) {
        return;
    }
    while ((e = readdir(d)) != NULL) {
        tPath_name found_path;

        if (e->d_name[0] == '.') {
            continue;
        }
        PathCat(found_path, pThe_path, e->d_name);
        if (IsDir(found_path)) {
            PDForEveryFileRecurse(found_path, pAction_routine);
        } else {
            pAction_routine(found_path);
        }
    }
    closedir(d);
}

/* The PC ports glob "*.???" here: names with a three-character extension. */
void C2_HOOK_FASTCALL PDForEveryFile(const char* pThe_path, tPDForEveryFile_cbfn pAction_routine) {
    DIR* d = opendir(pThe_path);
    struct dirent* e;

    if (d == NULL) {
        return;
    }
    while ((e = readdir(d)) != NULL) {
        tPath_name found_path;
        size_t l = strlen(e->d_name);

        if (l < 5 || e->d_name[l - 4] != '.') {
            continue;
        }
        PathCat(found_path, pThe_path, e->d_name);
        pAction_routine(found_path);
    }
    closedir(d);
}

int C2_HOOK_FASTCALL PDmkdir(const char* path) {
    return mkdir(path, 0755);
}

int C2_HOOK_FASTCALL PDFileUnlock(const char* pThe_path) {
    (void)pThe_path;
    return 0;
}

void C2_HOOK_FASTCALL PDFileDelete(const char* pPath, int pIgnore_read_only) {
    (void)pIgnore_read_only;
    unlink(pPath);
}

void C2_HOOK_FASTCALL PDExtractFilename(char* pDest, const char* pPath) {
    const char* slash = strrchr(pPath, '/');
    strcpy(pDest, slash != NULL ? slash + 1 : pPath);
}

void C2_HOOK_FASTCALL PDExtractDirectory(char* pDest, const char* pPath) {
    const char* slash = strrchr(pPath, '/');
    size_t l = slash != NULL ? (size_t)(slash - pPath) : 0;
    memcpy(pDest, pPath, l);
    pDest[l] = 0;
}

/* ---- screen ---- */

int C2_HOOK_FASTCALL PDInitScreenVars(int pArgc, const char** pArgv) {
    (void)pArgc;
    (void)pArgv;
    gGraf_spec_index = 1; /* 640x480, the mode the hardware (3dfx) assets target */
    gGraf_data_index = 0;
    return 1;
}

void C2_HOOK_FASTCALL PDInitScreen(void) {
}

void C2_HOOK_FASTCALL PDSaveOriginalPalette(void) {
}

void C2_HOOK_FASTCALL PDRevertPalette(void) {
}

/* Same setup as the retail 3dfx path (see sdl3.c), on the PVR device. */
void C2_HOOK_FASTCALL PDAllocateScreenAndBack(void) {
    br_error r;

    gNbPixelBits = 16;
    BrDevAddStatic(NULL, BrDrv1DCBegin, NULL);
    r = BrDevBeginVar(&gScreen, DC_RENDERER,
        BRT_WIDTH_I32, 640,
        BRT_HEIGHT_I32, 480,
        BRT_PIXEL_BITS_I32, 16,
        BRT_PIXEL_TYPE_U8, BR_PMT_RGB_565,
        BR_NULL_TOKEN);
    dr_dprintf("BrDevBeginVar('%s') -> %d", DC_RENDERER, (int)r);
    if (gScreen == NULL) {
        BrFailure("Unable to allocate Main Front Screen");
    }
    gLock_often = 1;
    gShadow_workaround = 1;
    gEnable_texture_interpolation = 1;
    gEnable_texture_antialiasing = 1;
    gTexture_power_of_2 = 1;
    gAdapt_sky_model_for_cockpit = 1;
    gNo_fog = 1;
    gRenderer_fixup_basename = "VOODOO";
    gRenderer_fixup_extension = ".TXT";
    gNo_render_indent = 1;
    gNo_2d_effects = 1;
    gEnable_perspective_maps = 1;
    gNoTransients = 1;
    gDevious_2d = 1;
    gScreen->origin_x = 0;
    gScreen->origin_y = 0;
    gBack_screen = BrPixelmapMatch(gScreen, BR_PMMATCH_OFFSCREEN);
    if (gBack_screen == NULL) {
        BrFailure("Unable to allocate Back Screen");
    }
    gPixelFlags = kPixelFlags_unknown_0x4 | kPixelFlags_16bbp;
    gDouble_back_screen = BrPixelmapMatch(gBack_screen, BR_PMMATCH_OFFSCREEN);
    gHas_double_back_screen = 1;
    BrPixelmapDoubleBuffer(gScreen, gBack_screen);
}

void C2_HOOK_FASTCALL PDScreenBufferSwap(int pRendering_area_only) {
    extern int DCLoadingOwnsScreen(void); /* dc_loading.c */

    (void)pRendering_area_only;
    if (!DCLoadingOwnsScreen()) {
        return;
    }
    BrPixelmapDoubleBuffer(gScreen, gBack_screen);
}

/* Hardware drivers convert 8-bit textures with the device CLUT, so the
 * palette goes to BRender. */
void C2_HOOK_FASTCALL PDSetPaletteEntries(br_pixelmap* pPalette, int pFirst_colour, int pCount) {
    br_colour entries[256];
    tU32* pixels = pPalette->pixels;
    int i;

    if (pCount > 256) {
        pCount = 256;
    }
    for (i = 0; i < pCount; i++) {
        tU32 c = pixels[pFirst_colour + i];
        entries[i] = BR_COLOUR_RGB(c >> 16, c >> 8, c);
    }
    BrPixelmapPaletteEntrySetMany(gScreen, pFirst_colour, pCount, entries);
}

void C2_HOOK_FASTCALL PDSetPalette(br_pixelmap* pixelmap) {
    BrPixelmapPaletteSet(gScreen, pixelmap);
}

/* RAM not in use: untouched space below the main stack, plus the holes of the heap. */
unsigned DCRamFree(void) {
    return (unsigned)(_arch_mem_top - 0x10000 - (uintptr_t)sbrk(0)) + (unsigned)mallinfo().fordblks;
}
