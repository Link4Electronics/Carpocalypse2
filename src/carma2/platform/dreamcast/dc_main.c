/* Dreamcast (KallistiOS) entry point. Platform glue stays C; the
 * performance-critical paths live in the .S files next to this one. */
#include <kos.h>

#include "globvars.h"
#include "main.h"
#include "pedestrn.h"

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;

    gAFE = 0;
    SetDefaultPedFolderNames();
    /* Game data is read from the disc; PDBuildAppPath appends DATA. */
    fs_chdir("/cd");
    GameMain(0, NULL);
    return 0;
}
