/* Dreamcast measurement build (-DCARPOCALYPSE2_DC_LOADTIME=ON): where a load
 * spends its time. The linker routes the calls below through here (--wrap);
 * each [mem] line of PrintMemoryDump is followed by what the stretch before it
 * took, each kind without what it called of the others. Main thread only. */
#include <kos.h>
#include <stdint.h>
#include <stdio.h>

enum { SEEK, READ, MODEL_FILE, ACTOR_FILE, MATERIAL_FILE, PIXEL_FILE, IMAGE, MODEL_PREP, MAP_UPLOAD, VQ, PEDSPECS, COLUMNS, PEDFINISH, BOUNDS, SHADES, GRID, POSITIONS, HEADUPS, DEPTH, SKY, CUEING, SPAWN, SMASHQ, FIND, CHARINST, MAPFIND, MATFIND, MATUPD, CALLBACKS, CHARDIR, KINDS };
static const char* const kName[KINDS] = { "seek", "read", "dat", "act", "mat", "pix", "img", "prepmodel", "upload", "vq", "pedspecs", "columns", "pedfinish", "bounds", "shadesave", "grid", "positions", "raceheadups", "depthchange", "sky", "cueing", "spawnpeds", "smashquery", "modelfind", "charinstance", "mapfind", "matfind", "matupdate", "callbacks", "chardir" };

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

WRAP(SEEK, off_t, fs_seek, (file_t f, off_t o, int w), (f, o, w))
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

ssize_t __real_fs_read(file_t f, void* buf, size_t n);
ssize_t __wrap_fs_read(file_t f, void* buf, size_t n) {
    ssize_t r;

    TIMED(READ, r = __real_fs_read(f, buf, n));
    if (r > 0 && thd_get_current() == gMain) {
        gKbytes += (r + 512) / 1024;
    }
    return r;
}

void DCLoadTimeReport(void) {
    const uint64_t now = timer_us_gettime64();
    int i;

    if (gMain == NULL) {
        gMain = thd_get_current();
    }
    printf("[time] at %u ms, +%u ms, %u KB:", (unsigned)(now / 1000), (unsigned)((now - gLast) / 1000), gKbytes);
    for (i = 0; i < KINDS; i++) {
        if (gCalls[i] != 0) {
            printf(" %s %u/%u", kName[i], (unsigned)(gSelf[i] / 1000), gCalls[i]);
        }
        gSelf[i] = 0;
        gCalls[i] = 0;
    }
    putchar('\n');
    gKbytes = 0;
    gLast = now;
}

unsigned long long DCLoadTimeUs(void) {
    return timer_us_gettime64();
}
