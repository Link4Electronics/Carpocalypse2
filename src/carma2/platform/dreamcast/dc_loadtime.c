/* Dreamcast measurement build (-DCARPOCALYPSE2_DC_LOADTIME=ON): where a load
 * spends its time. The linker routes the calls below through here (--wrap);
 * each [mem] line of PrintMemoryDump is followed by what the stretch before it
 * took, each kind without what it called of the others. Main thread only. */
#include <kos.h>
#include <stdint.h>
#include <stdio.h>

enum { SEEK, READ, MODEL_FILE, ACTOR_FILE, MATERIAL_FILE, PIXEL_FILE, IMAGE, MODEL_PREP, MAP_UPLOAD, VQ, PEDSPECS, COLUMNS, PEDFINISH, BOUNDS, SHADES, GRID, POSITIONS, HEADUPS, DEPTH, SKY, CUEING, SPAWN, SMASHQ, FIND, CHARINST, MAPFIND, MATFIND, MATUPD, CALLBACKS, CHARDIR, SERVICE, LOADBAR, MUNGE, TREESURG, DODGY, SMOOTHMAT, ACTLOAD, SMASHENV, PVSLOAD, AIWORLD, DRONES, FARMERGE, BOOTSKID, BOOTPED, BOOTHEAD, BOOTGAME, KINDS };
static const char* const kName[KINDS] = { "seek", "read", "dat", "act", "mat", "pix", "img", "prepmodel", "upload", "vq", "pedspecs", "columns", "pedfinish", "bounds", "shadesave", "grid", "positions", "raceheadups", "depthchange", "sky", "cueing", "spawnpeds", "smashquery", "modelfind", "charinstance", "mapfind", "matfind", "matupdate", "callbacks", "chardir", "service", "loadbar", "munge", "treesurgery", "dodgyupdate", "smoothmat", "actload", "smashenv", "pvsload", "aiworld", "drones", "farmerge", "initskids", "initpeds", "headupimgs", "initgame" };

static char gText[24 * 1024];
static size_t gText_len;
static uint64_t gSelf[KINDS], gChildren, gLast;
static unsigned gCalls[KINDS], gKbytes;
static kthread_t* gMain;

#define TIMED(kind, call)                                  \
    do {                                                   \
        if (gMain != NULL && thd_get_current() != gMain) { \
            call;                                          \
        } else {                                           \
            const uint64_t outer = gChildren;              \
            const uint64_t from = timer_us_gettime64();    \
            uint64_t took;                                 \
            gChildren = 0;                                 \
            call;                                          \
            took = timer_us_gettime64() - from;            \
            gSelf[kind] += took - gChildren;               \
            gCalls[kind]++;                                \
            gChildren = outer + took;                      \
        }                                                  \
    } while (0)

#define WRAP(kind, type, name, params, args) \
    type __real_##name params;               \
    type __wrap_##name params {              \
        type r;                              \
        TIMED(kind, r = __real_##name args); \
        return r;                            \
    }
#define WRAP_VOID(kind, name, params, args) \
    void __real_##name params;              \
    void __wrap_##name params { TIMED(kind, __real_##name args); }

off_t DCCachedSeek(file_t f, off_t o, int w); /* dc_cdcache.c */
ssize_t DCCachedRead(file_t f, void* buf, size_t n);
off_t __wrap_fs_seek(file_t f, off_t o, int w) {
    off_t r;

    TIMED(SEEK, r = DCCachedSeek(f, o, w));
    return r;
}
WRAP(MODEL_FILE, unsigned long, BrModelLoadMany, (char* f, void** p, unsigned short n), (f, p, n))
WRAP(ACTOR_FILE, unsigned long, BrActorLoadMany, (char* f, void** p, unsigned short n), (f, p, n))
WRAP(MATERIAL_FILE, unsigned long, BrMaterialLoadMany, (char* f, void** p, unsigned short n), (f, p, n))
WRAP(PIXEL_FILE, unsigned long, BrPixelmapLoadMany, (const char* f, void** p, unsigned short n), (f, p, n))
WRAP(IMAGE, void*, DRLdImg, (const char* d, const char* n, void* pal, int fl, int* e), (d, n, pal, fl, e))
WRAP_VOID(MODEL_PREP, BrModelUpdate, (void* m, unsigned short f), (m, f))
WRAP_VOID(MAP_UPLOAD, BrMapUpdate, (void* m, unsigned short f), (m, f))
WRAP_VOID(VQ, BufferStoredDCCompressTexture, (void* m), (m))

WRAP_VOID(PEDSPECS, ReadPedSpecs, (void* f), (f))
WRAP_VOID(COLUMNS, ExtractColumns, (void* t), (t))
WRAP_VOID(PEDFINISH, FinishUpLoadingPeds, (void), ())
WRAP(BOUNDS, void*, BrActorToBounds, (void* b, void* a), (b, a))
WRAP_VOID(SHADES, SaveShadeTables, (void), ())
WRAP_VOID(GRID, DoGridPosition, (void), ())
WRAP_VOID(POSITIONS, SetInitialPositions, (void* r), (r))

WRAP_VOID(HEADUPS, InitRaceHeadups, (void), ())
WRAP_VOID(DEPTH, InstantDepthChange, (int t, void* s, float a, float b, int r, int g, int bl, int f), (t, s, a, b, r, g, bl, f))
WRAP_VOID(SKY, ToggleSkyQuietly, (void), ())
WRAP_VOID(CUEING, ToggleDepthCueingQuietly, (void), ())

WRAP_VOID(SPAWN, SpawnPedsOnFace, (void* f, void* m), (f, m))
WRAP(SMASHQ, int, SmashFaceMustBeUpdateable, (void* m), (m))
WRAP(FIND, void*, BrModelFind, (const char* n), (n))

WRAP(CHARINST, void*, BuildCharacterInstance, (const char* n, void* m), (n, m))
WRAP(MAPFIND, void*, BrMapFind, (const char* n), (n))
WRAP(MATFIND, void*, BrMaterialFind, (const char* n), (n))
WRAP_VOID(MATUPD, BrMaterialUpdate, (void* m, unsigned short f), (m, f))
WRAP_VOID(CALLBACKS, SetModelCallbacks, (void* c), (c))
WRAP_VOID(CHARDIR, SetCharacterDirectionAR, (void* c, void* d, void* u), (c, d, u))
WRAP_VOID(SERVICE, PossibleService, (void), ())
WRAP_VOID(LOADBAR, DrawLoadingBar, (int p), (p))
WRAP_VOID(MUNGE, MungeTrackModel, (void* m), (m))
WRAP_VOID(TREESURG, PossibleTreeSurgery, (void* m), (m))
WRAP_VOID(DODGY, DodgyModelUpdate, (void* m), (m))
WRAP_VOID(SMOOTHMAT, SmoothificateWorldMaterial, (void* m), (m))
WRAP(ACTLOAD, void*, BrActorLoad, (char* f), (f))
WRAP_VOID(SMASHENV, ReadSmashableEnvironment, (void* f, const char* p), (f, p))
WRAP_VOID(PVSLOAD, DCPvsLoad, (const void* s, const char* p), (s, p))
WRAP_VOID(AIWORLD, LoadAIWorldTrackInfo, (void* f), (f))
WRAP_VOID(DRONES, LoadPerRaceDroneStuff, (void), ())
WRAP_VOID(FARMERGE, DCFarModelsMerge, (void), ())
WRAP_VOID(BOOTSKID, InitSkids, (void), ())
WRAP_VOID(BOOTPED, InitPolyPedSystem, (void), ())
WRAP_VOID(BOOTHEAD, LoadHeadupImages, (void), ())
WRAP_VOID(BOOTGAME, InitGame, (int s), (s))

ssize_t __real_fs_read(file_t f, void* buf, size_t n);
ssize_t __wrap_fs_read(file_t f, void* buf, size_t n) {
    ssize_t r;

    TIMED(READ, r = DCCachedRead(f, buf, n));
    if (r > 0 && thd_get_current() == gMain) {
        gKbytes += (r + 512) / 1024;
    }
    return r;
}

/* Where the program is 500 times a second: TMU1 interrupts and the PC they interrupt.
 * Printed as [pc] lines at the 80th report (tools/dreamcast/pcprofile.py reads them). */
#define SAMPLES 16384
static uint32_t gPc[SAMPLES];
static unsigned gPcs, gPc_stop;

static void Tick(irq_t pCode, irq_context_t* pContext, void* pData) {
    timer_clear(TMU1);
    if (gPcs < SAMPLES && !gPc_stop) {
        gPc[gPcs++] = pContext->pc;
    }
}

static void PcReport(void) {
    unsigned i;

    gPc_stop = 1;
    timer_stop(TMU1);
    for (i = 0; i < gPcs; i++) {
        printf("[pc] %08x\n", (unsigned)gPc[i]);
    }
    gPcs = 0;
}

void DCLoadTimeReport(void) {
    const uint64_t now = timer_us_gettime64();
    int i;

    if (gMain == NULL) {
        gMain = thd_get_current();
#ifdef CARPOCALYPSE2_DC_PCSAMPLE /* the interrupts slow the run: only when asked */
        irq_set_handler(EXC_TMU1_TUNI1, Tick, NULL);
        timer_prime(TMU1, 500, 1);
        timer_start(TMU1);
#endif
    }
    /* the lines wait in memory: a serial line costs a thousandth of the load it measures */
    gText_len += snprintf(gText + gText_len, sizeof(gText) - gText_len, "[time] at %u ms, +%u ms, %u KB:", (unsigned)(now / 1000), (unsigned)((now - gLast) / 1000), gKbytes);
    for (i = 0; i < KINDS; i++) {
        if (gCalls[i] != 0 && gText_len < sizeof(gText) - 80) {
            gText_len += snprintf(gText + gText_len, sizeof(gText) - gText_len, " %s %u/%u", kName[i], (unsigned)(gSelf[i] / 1000), gCalls[i]);
        }
        gSelf[i] = 0;
        gCalls[i] = 0;
    }
    gText_len += snprintf(gText + gText_len, sizeof(gText) - gText_len, "\n");
    { extern void DCCacheReport(void); static int n; if (++n == 80) { fputs(gText, stdout); DCCacheReport(); PcReport(); } }
    gKbytes = 0;
    gLast = now;
}

unsigned long long DCLoadTimeUs(void) {
    return timer_us_gettime64();
}
