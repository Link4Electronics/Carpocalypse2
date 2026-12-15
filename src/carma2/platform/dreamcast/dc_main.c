/* Dreamcast (KallistiOS) entry point. Platform glue stays C; the
 * performance-critical paths live in the .S files next to this one. */
#include <kos.h>

#include "globvars.h"
#include "main.h"
#include "pedestrn.h"

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;

    void DCCrashInit(void); /* dc_crash.c */
    DCCrashInit();
#ifdef CARPOCALYPSE2_DC_STRICT
    void DCStrictInit(void); /* dc_strict.c */
    DCStrictInit();
#endif
    gAFE = 0;
    SetDefaultPedFolderNames();
    /* Game data is read from the disc; PDBuildAppPath appends DATA. */
    fs_chdir("/cd");
    void DCDiscList(void); /* dc_disc.c */
    DCDiscList();
    void DCCacheInit(void); /* dc_cdcache.c */
    DCCacheInit();
    GameMain(0, NULL);
    return 0;
}
