/* Dreamcast: OPTIONS.TXT and the saved games live on a VMU, a file each. The game
 * writes and reads its options in /ram (loading2.c) and reads its list of games
 * there (loadsave.c); here they are packed onto the memory card and back. The
 * disc's OPTIONS.TXT is the default while no card holds one. */
#include <kos.h>
#include <dc/vmu_pkg.h>
#include <dc/vmufs.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "carpocalypse2_types.h"

#define VMU_NAME "CARMA2.OPT"
#define RAM_PATH "/ram/OPTIONS.TXT"
#define SAVES_NAME "CARMA2.SAV"
#define SAVES_PATH "/ram/SAVEDGAMES.ARS"
/* the card's file always holds this many, the unused ones zeroed: 14 blocks */
#define SLOTS 8
#define SAVE_MAGIC 0x12345678

int DCRaceActive(void); /* dc_stats.c */
int DCInMenu(void);     /* dc_input.c */
void* DCNoticeBegin(const char* pPath); /* dc_loading.c */
void DCNoticeEnd(void* pUnder);

#define NOTICE(name) "/cd/SCREENS/VMU" name ".A8"
#define SAVING_MS 800 /* long enough to be read, however fast the card */
#define FAILED_MS 2500

/* A notice that stays until pUntil, taken down again. */
static void Hold(void* pNotice, uint64_t pUntil) {
    while (pNotice != NULL && timer_ms_gettime64() < pUntil) {
        thd_sleep(20);
    }
    DCNoticeEnd(pNotice);
}

/* what the card holds, so unchanged options are not written again */
static char* gStored;
static size_t gStored_size;

static void Remember(const void* pText, size_t pSize) {
    free(gStored);
    gStored = malloc(pSize);
    gStored_size = gStored != NULL ? pSize : 0;
    if (gStored != NULL) {
        memcpy(gStored, pText, pSize);
    }
}

/* The first card holding the file, or NULL. Gives its contents if asked. */
static maple_device_t* FindFile(const char* pName, void** pData, int* pSize) {
    maple_device_t* dev;
    int i;

    for (i = 0; (dev = maple_enum_type(i, MAPLE_FUNC_MEMCARD)) != NULL; i++) {
        void* data;
        int size;

        if (vmufs_read(dev, pName, &data, &size) == 0) {
            if (pData != NULL) {
                *pData = data;
                *pSize = size;
            } else {
                free(data);
            }
            return dev;
        }
    }
    return NULL;
}

/* Copies the card's options to /ram. Returns the path to read, or NULL. */
const char* DCOptionsLoad(void) {
    void* data;
    int size;
    vmu_pkg_t pkg;
    FILE* f;
    int ok = 0;

    if (FindFile(VMU_NAME, &data, &size) == NULL) {
        return NULL;
    }
    /* the parser checks the CRC: a damaged file is left for the next save */
    if (vmu_pkg_parse(data, size, &pkg) == 0 && pkg.data_len > 0 && (f = fopen(RAM_PATH, "wb")) != NULL) {
        ok = fwrite(pkg.data, 1, pkg.data_len, f) == (size_t)pkg.data_len;
        ok = fclose(f) == 0 && ok;
        if (ok) {
            Remember(pkg.data, pkg.data_len);
        }
    }
    free(data);
    return ok ? RAM_PATH : NULL;
}

/* NULL: saved. Else the notice that says why not. */
static const char* WriteCard(const char* pName, const char* pDesc, const void* pData, int pSize) {
    static uint8_t icon[512]; /* 32x32, 4 bits a pixel: a red square in a black frame */
    vmu_pkg_t pkg = { .desc_short = "CARMAGEDDON 2", .app_id = "CARPOCALYPSE2",
        .icon_cnt = 1, .icon_pal = { 0xf000, 0xfc00 }, .icon_data = icon, .data_len = pSize, .data = pData };
    maple_device_t* dev;
    uint8_t* package;
    int size;
    int blocks;
    uint8_t* padded;
    int y;
    int result;
    int flags = VMUFS_OVERWRITE;

    snprintf(pkg.desc_long, sizeof(pkg.desc_long), "%s", pDesc);
    for (y = 4; y < 28; y++) {
        memset(icon + y * 16 + 2, 0x11, 12);
    }
    if (vmu_pkg_build(&pkg, &package, &size) < 0) {
        return NOTICE("ERR");
    }
    /* whole blocks: vmufs_write reads up to the next one */
    blocks = (size + 511) / 512;
    padded = calloc(blocks, 512);
    if (padded != NULL) {
        memcpy(padded, package, size);
    }
    free(package);
    if (padded == NULL) {
        return NOTICE("ERR");
    }
    dev = FindFile(pName, NULL, NULL);
    if (dev == NULL) {
        int i;

        flags = 0; /* a file that could not be read is not written over */

        for (i = 0; (dev = maple_enum_type(i, MAPLE_FUNC_MEMCARD)) != NULL; i++) {
            if (vmufs_free_blocks(dev) >= blocks) {
                break;
            }
        }
    }
    if (dev == NULL) {
        free(padded);
        return maple_enum_type(0, MAPLE_FUNC_MEMCARD) == NULL ? NOTICE("NONE") : NOTICE("FULL");
    }
    {
        void* notice = DCNoticeBegin(NOTICE("SAVE"));
        uint64_t until = timer_ms_gettime64() + SAVING_MS;

        result = vmufs_write(dev, pName, padded, blocks * 512, flags);
        Hold(notice, until);
    }
    free(padded);
    if (result < 0) {
        printf("%s: not saved to the VMU (%d)\n", pName, result);
        return result == -7 ? NOTICE("FULL") : NOTICE("ERR");
    }
    return NULL;
}

/* Called after the game has written RAM_PATH.
 * shortcut: a change made while driving (minimap, map) waits for the next save
 * from a menu, as writing a card would stall the race. */
void DCOptionsStore(void) {
    static const char* reported; /* a failure is told once, not at every menu */
    FILE* f;
    uint8_t* text;
    long size;

    if (DCRaceActive() && !DCInMenu()) {
        return;
    }
    f = fopen(RAM_PATH, "rb");
    if (f == NULL) {
        return;
    }
    fseek(f, 0, SEEK_END);
    size = ftell(f);
    rewind(f);
    text = size > 0 ? malloc(size) : NULL;
    if (text != NULL && fread(text, 1, size, f) == (size_t)size
            && ((size_t)size != gStored_size || memcmp(text, gStored, size) != 0)) {
        const char* failure = WriteCard(VMU_NAME, "Carmageddon 2 options", text, size);

        if (failure == NULL) {
            Remember(text, size);
        } else if (reported == NULL || strcmp(reported, failure) != 0) {
            Hold(DCNoticeBegin(failure), timer_ms_gettime64() + FAILED_MS);
        }
        reported = failure;
    }
    free(text);
    fclose(f);
}

/* The game's file: the used slots only, the oldest first. */
static int ReadList(tSave_game* pSlots) {
    FILE* f = fopen(SAVES_PATH, "rb");
    int count;

    if (f == NULL) {
        return 0;
    }
    count = fread(pSlots, sizeof(*pSlots), SLOTS, f);
    fclose(f);
    return count;
}

static void WriteList(const tSave_game* pSlots, int pCount) {
    FILE* f = fopen(SAVES_PATH, "wb");

    if (f != NULL) {
        fwrite(pSlots, sizeof(*pSlots), pCount, f);
        fclose(f);
    }
}

/* One slot a player: the new game takes the place of the one with that name, or of
 * the oldest when all are taken, and goes last. Returns the new count. */
static int AddSlot(tSave_game* pSlots, int pCount, const tSave_game* pNew) {
    int i = 0;

    while (i < pCount && strncmp(pSlots[i].player_name, pNew->player_name, sizeof(pNew->player_name)) != 0) {
        i++;
    }
    if (i == pCount && pCount == SLOTS) {
        i = 0;
    }
    if (i < pCount) {
        pCount--;
        memmove(&pSlots[i], &pSlots[i + 1], (pCount - i) * sizeof(*pSlots));
    }
    pSlots[pCount] = *pNew;
    return pCount + 1;
}

static tSave_game gSlots[SLOTS];

/* Brings the card's games to /ram if a card holds any, else what this session
 * saved stays. Returns the path the game reads. */
const char* DCSavesLoad(void) {
    void* data;
    int size;
    vmu_pkg_t pkg;

    if (FindFile(SAVES_NAME, &data, &size) != NULL) {
        if (vmu_pkg_parse(data, size, &pkg) == 0 && pkg.data_len == sizeof(gSlots)) {
            int count = 0;
            int i;

            for (i = 0; i < SLOTS; i++) {
                memcpy(&gSlots[count], pkg.data + i * sizeof(*gSlots), sizeof(*gSlots));
                count += gSlots[count].magic == SAVE_MAGIC;
            }
            WriteList(gSlots, count);
        }
        free(data);
    }
    return SAVES_PATH;
}

/* The game saves after each race it counts as completed. */
void DCSavesStore(const tSave_game* pSave) {
    const char* failure;
    int count;

    DCSavesLoad();
    count = AddSlot(gSlots, ReadList(gSlots), pSave);
    WriteList(gSlots, count);
    memset(&gSlots[count], 0, (SLOTS - count) * sizeof(*gSlots));
    failure = WriteCard(SAVES_NAME, "Carmageddon 2 saved games", gSlots, sizeof(gSlots));
    if (failure != NULL) {
        Hold(DCNoticeBegin(failure), timer_ms_gettime64() + FAILED_MS);
    }
}
