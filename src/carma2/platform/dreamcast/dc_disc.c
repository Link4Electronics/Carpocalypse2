/* Dreamcast: the disc's own file list (FILES.LST, written by make-cdi.ps1). The
 * game asks for hundreds of files that are not there (PIX16 before TIFFRGB, the
 * directory behind every pack), and each search reads directories off the disc.
 * Without the list, or for a path it cannot judge, the disc is asked as before. */
#include <kos.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static uint32_t* gNames; /* sorted hashes */
static size_t gCount;

/* FNV-1a over the upper-cased name up to the end of the line; 0 (never listed
 * as such) for a name outside ASCII, whose spelling on the disc is not certain */
static uint32_t Hash(const char* pName) {
    uint32_t hash = 2166136261u;

    for (; *pName != '\0' && *pName != '\r' && *pName != '\n' && !(*pName == '/' && pName[1] == '\0'); pName++) {
        unsigned char c = *pName;

        if (c >= 128) {
            return 0;
        }
        hash = (hash ^ (c >= 'a' && c <= 'z' ? c - 'a' + 'A' : c)) * 16777619u;
    }
    return hash;
}

static int Compare(const void* a, const void* b) {
    uint32_t x = *(const uint32_t*)a, y = *(const uint32_t*)b;

    return x < y ? -1 : x > y;
}

void DCDiscList(void) {
    file_t f = fs_open("/cd/FILES.LST", O_RDONLY);
    size_t size, lines = 0, i, n = 0;
    char* text;

    if (f < 0) {
        return;
    }
    size = fs_total(f);
    text = malloc(size + 1);
    if (text != NULL && fs_read(f, text, size) == (ssize_t)size) {
        text[size] = '\0';
        for (i = 0; i < size; i++) {
            lines += text[i] == '\n';
        }
        gNames = malloc(lines * sizeof(*gNames));
        if (gNames != NULL) {
            for (i = 0; n < lines; i++) {
                gNames[n++] = Hash(text + i);
                while (text[i] != '\n') {
                    i++;
                }
            }
            qsort(gNames, n, sizeof(*gNames), Compare);
            gCount = n; /* last: from here on the list answers */
        }
    }
    free(text);
    fs_close(f);
}

/* 1: the disc surely has no such file or directory. The game's directory is
 * always /cd (dc_main.c), so "./x" is judged as "/cd/x". */
int DCDiscMissing(const char* pPath) {
    const char* name;
    const char* p;
    uint32_t hash;

    if (gCount == 0) {
        return 0;
    }
    if (strncmp(pPath, "/cd/", 4) == 0) {
        name = pPath + 4;
    } else if (strncmp(pPath, "./", 2) == 0) {
        name = pPath + 2;
    } else {
        return 0;
    }
    if (name[0] == '\0' || name[0] == '.' || name[0] == '/' || strstr(name, "//") != NULL || strstr(name, "/.") != NULL) {
        return 0;
    }
    hash = Hash(name);
    return hash != 0 && bsearch(&hash, gNames, gCount, sizeof(*gNames), Compare) == NULL;
}
