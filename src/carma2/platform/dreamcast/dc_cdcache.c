/* Dreamcast: the game reads its data files a kilobyte at a time (stdio's buffer),
 * and the disc driver turns each of those into a command to the GD-ROM for one
 * sector: on a real drive every command costs a seek and a turn of the disc, so a
 * load of 13 MB is thousands of them. Here the files of /cd/DATA are read through
 * a window of 8 to 64 KB, in whole sectors into an aligned buffer, which is what lets
 * the driver stream. A cached file's position is kept here (the driver's follows
 * the window), so seeks and tells are answered here too.
 *
 * make-cdi.ps1 stores most of those files deflated in blocks of 32 KB (tools/dreamcast/
 * dcz.py), a third of their size: a file starts with "DCZ1", its size, the block size,
 * the number of blocks and the start of each block (and the end of the last). They are
 * recognised on opening, and read as above, a block of the file at a time. Only the
 * game's thread opens files of DATA: one inflater serves all.
 *
 * A load opens hundreds of small files, and a drive seeks to each. bundle.py joins
 * those (the ones of bootorder.txt, up to 256 KB) into LOAD.BIN, in the order they
 * are opened; opening one of them gives a handle of LOAD.BIN, and its bytes come
 * from a window of 128 KB of that file shared by all, which a load moves through
 * in one run. */
#include <kos.h>
#include <errno.h>
#include <malloc.h>
#include <zlib.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#define WINDOW_MIN (8 * 1024)
#define WINDOW_MAX (64 * 1024)
#define MAX_FDS 64
#define BUNDLE_WINDOW (32 * 1024)
#define BLOCK (32 * 1024) /* of a deflated file, as in dcz.py */
#define CBUF (32 * 1024) /* of its deflated bytes */

typedef struct {
    int on;
    off_t pos, size;
    off_t start; /* of the window in the file */
    size_t len;  /* what the window holds; 0: nothing */
    size_t size_now, room; /* the next window, the buffer */
    uint8_t* data;
    int shared;      /* data is a small file's copy in gSmall: the whole file is the window */
    int virt;        /* a file of LOAD.BIN, from base */
    off_t base;
    int comp;        /* deflated on the disc: size is the file's, csize the disc's */
    off_t csize;
    uint32_t* offs;  /* where each block starts on the disc, and the end */
    uint8_t* cbuf;   /* what was last read of it, from cstart */
    off_t cstart;
    size_t clen;
#ifdef CARPOCALYPSE2_DC_LOADTIME
    char path[64]; unsigned refills, bytes;
#endif
} cached_file;

static cached_file gFile[MAX_FDS];

/* LOAD.BIN: its index (hash, offset, size, name), the names, and the window */
typedef struct {
    uint32_t hash, offset, size, name;
} bundled;
static file_t gBundle = -1;
static off_t gBundle_size;
static uint8_t* gBundle_head;
static uint32_t gBundle_count;
static uint8_t* gWindow;
static off_t gWindow_start;
static size_t gWindow_len;
#ifdef CARPOCALYPSE2_DC_LOADTIME
static unsigned gBundle_fills, gBundle_kb, gBundle_files;
#endif
int DCRaceActive(void); /* dc_stats.c */
file_t __real_fs_open(const char* path, int mode);

static z_stream gInflate;
static int gInflate_ready;

ssize_t __real_fs_read(file_t f, void* buf, size_t n);
off_t __real_fs_seek(file_t f, off_t offset, int whence);
off_t __real_fs_tell(file_t f);
int __real_fs_close(file_t f);
ssize_t __real_fs_total(file_t f);
int64_t __real_fs_total64(file_t f);
int __real_fs_fstat(file_t f, struct stat* st);

/* The drones' texture packs (40-60 KB) are opened once per drone and each time read 8-16 KB
 * from a disc that has to seek: kept whole, they are read once. They go when the race starts. */
#define SMALL_SLOTS 6
#define SMALL_MAX (64 * 1024)
static struct { char path[48]; uint8_t* data; size_t size; } gSmall[SMALL_SLOTS];

static int gSmall_open; /* files using them now */

void DCCacheSmallFree(void) {
    int i;

    if (gSmall_open != 0) {
        return;
    }

    for (i = 0; i < SMALL_SLOTS; i++) {
        free(gSmall[i].data);
        memset(&gSmall[i], 0, sizeof(gSmall[i]));
    }
}

/* the whole file in memory, or NULL */
static uint8_t* SmallGet(file_t pFile, const char* pPath, size_t pSize) {
    int i;

    if (pSize > SMALL_MAX || strlen(pPath) >= sizeof(gSmall[0].path) || strncasecmp(pPath, "/cd/DATA/DRONES/", 16) != 0) {
        return NULL;
    }
    for (i = 0; i < SMALL_SLOTS; i++) {
        if (gSmall[i].data != NULL && strcasecmp(gSmall[i].path, pPath) == 0) {
            return gSmall[i].data;
        }
    }
    for (i = 0; i < SMALL_SLOTS && gSmall[i].data != NULL; i++) {
    }
    if (i == SMALL_SLOTS || (gSmall[i].data = memalign(32, pSize)) == NULL) {
        return NULL;
    }
    if (__real_fs_seek(pFile, 0, SEEK_SET) != 0 || __real_fs_read(pFile, gSmall[i].data, pSize) != (ssize_t)pSize) {
        free(gSmall[i].data);
        gSmall[i].data = NULL;
        return NULL;
    }
    strcpy(gSmall[i].path, pPath);
    gSmall[i].size = pSize;
    return gSmall[i].data;
}

#ifdef CARPOCALYPSE2_DC_LOADTIME
#define CLOSED_MAX 1200
static struct { unsigned kb, refills, disc_kb; int comp; char path[48]; } gClosedFile[CLOSED_MAX];
static unsigned gClosed;

void DCCacheReport(void) {
    int i, n = 0;
    unsigned kb = 0;

    for (i = 0; i < (int)gClosed; i++) {
        printf("[file] %u KB in %u refills of %u KB%s: %s\n", gClosedFile[i].kb, gClosedFile[i].refills, gClosedFile[i].disc_kb, gClosedFile[i].comp ? " (deflated)" : "", gClosedFile[i].path);
    }
    gClosed = 0;

    for (i = 0; i < MAX_FDS; i++) {
        if (gFile[i].on && gFile[i].data != NULL) {
            n++;
            kb += gFile[i].room / 1024;
            printf("[open] %zu KB window: %s\n", gFile[i].room / 1024, gFile[i].path);
        }
    }
    printf("[open] %d files hold %u KB\n", n, kb);
    printf("[bundle] %u files from it, %u reads of the disc, %u KB\n", gBundle_files, gBundle_fills, gBundle_kb);
}
#endif

static uint32_t Word(const uint8_t* pBytes) {
    uint32_t w;

    memcpy(&w, pBytes, 4);
    return w;
}

/* Opens LOAD.BIN and reads its index; without it nothing is bundled. */
void DCCacheInit(void) {
    uint8_t* first = memalign(32, 2048);
    size_t header;
    uint8_t* head;
    file_t f = first != NULL ? __real_fs_open("/cd/LOAD.BIN", O_RDONLY) : -1;

    if (f >= 0 && __real_fs_read(f, first, 2048) == 2048 && memcmp(first, "DCB1", 4) == 0) {
        gBundle_count = Word(first + 4);
        header = Word(first + 8);
        head = memalign(32, (header + 2047) & ~(size_t)2047);
        if (head != NULL && __real_fs_seek(f, 0, SEEK_SET) == 0 && __real_fs_read(f, head, (header + 2047) & ~(size_t)2047) >= (ssize_t)header) {
            gBundle_head = head;
            gBundle_size = __real_fs_total(f);
            gBundle = f;
            gWindow = memalign(32, BUNDLE_WINDOW); /* now, at the bottom of the heap, so it leaves no hole later */
            free(first);
            return;
        }
        free(head);
    }
    if (f >= 0) {
        __real_fs_close(f);
    }
    free(first);
}

/* the entry of a path "/cd/DATA/...", or NULL */
static const uint8_t* Bundled(const char* pPath) {
    const char* name = pPath + 4;
    uint32_t hash = 2166136261u;
    int lo = 0, hi = (int)gBundle_count - 1;
    const char* p;

    if (gBundle < 0) {
        return NULL;
    }
    for (p = name; *p != '\0'; p++) {
        unsigned char ch = *p;

        hash = (hash ^ (ch >= 'a' && ch <= 'z' ? ch - 'a' + 'A' : ch)) * 16777619u;
    }
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        const uint8_t* e = gBundle_head + 12 + 16 * mid;

        if (Word(e) == hash) {
            return strcasecmp((const char*)gBundle_head + Word(e + 12), name) == 0 ? e : NULL;
        }
        if (Word(e) < hash) {
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    return NULL;
}

/* A stretch of a file as it lies on the disc: from the file itself, or from the window of LOAD.BIN. */
static ssize_t ImageRead(file_t pFile, const cached_file* c, off_t pOffset, void* pTo, size_t pBytes) {
    uint8_t* to = pTo;
    size_t done = 0;

    if (!c->virt) {
        return __real_fs_seek(pFile, pOffset, SEEK_SET) < 0 ? -1 : __real_fs_read(pFile, pTo, pBytes);
    }
    while (done < pBytes) {
        off_t at = c->base + pOffset + done;
        size_t have, take;

        if (gWindow == NULL || at < gWindow_start || at >= gWindow_start + (off_t)gWindow_len) {
            /* the next run of the disc: in a load it starts where the last one ended */
            off_t start = at & ~(off_t)2047;
            size_t want = gBundle_size - start < BUNDLE_WINDOW ? (size_t)(gBundle_size - start) : BUNDLE_WINDOW;
            ssize_t got;

            if (gWindow == NULL && (gWindow = memalign(32, BUNDLE_WINDOW)) == NULL) {
                return done > 0 ? (ssize_t)done : -1;
            }
            gWindow_len = 0;
            if (__real_fs_seek(gBundle, start, SEEK_SET) < 0 || (got = __real_fs_read(gBundle, gWindow, want)) <= 0) {
                return done > 0 ? (ssize_t)done : -1;
            }
            gWindow_start = start;
            gWindow_len = got;
#ifdef CARPOCALYPSE2_DC_LOADTIME
            gBundle_fills++;
            gBundle_kb += got / 1024;
#endif
        }
        have = gWindow_start + gWindow_len - at;
        take = pBytes - done < have ? pBytes - done : have;
        memcpy(to + done, gWindow + (at - gWindow_start), take);
        done += take;
    }
    return done;
}

/* Reads the start of the file, which is the first window of a plain one and the
 * header of a deflated one. 0 if the disc will not give it. */
static int Probe(file_t pFile, cached_file* c) {
    size_t want = c->size < WINDOW_MIN ? (size_t)c->size : WINDOW_MIN;
    uint8_t* head = memalign(32, WINDOW_MIN);
    ssize_t got;

    if (head == NULL || (got = ImageRead(pFile, c, 0, head, want)) <= 0) {
        free(head);
        return 0;
    }
#ifdef CARPOCALYPSE2_DC_LOADTIME
    c->refills++;
    c->bytes += got;
#endif
    if (got >= 16 && memcmp(head, "DCZ1", 4) == 0) {
        uint32_t size = Word(head + 4), blocks = Word(head + 12);
        size_t table = 16 + 4 * ((size_t)blocks + 1);

        if (Word(head + 8) != BLOCK || blocks != (size + BLOCK - 1) / BLOCK || table > (size_t)c->csize) {
            free(head);
            return 0;
        }
        c->offs = malloc(table);
        c->cbuf = memalign(32, CBUF);
        c->data = memalign(32, BLOCK);
        if (c->offs == NULL || c->cbuf == NULL || c->data == NULL) {
            free(head);
            return 0;
        }
        c->comp = 1;
        c->size = size;
        c->room = BLOCK;
        memcpy(c->cbuf, head, (size_t)got < CBUF ? (size_t)got : CBUF);
        c->clen = (size_t)got < CBUF ? (size_t)got : CBUF;
        if (table <= (size_t)got) {
            memcpy(c->offs, head + 16, table - 16);
        } else { /* a long file: its table is more than the first window */
            uint8_t* all = memalign(32, (table + 2047) & ~(size_t)2047);

            if (all == NULL || ImageRead(pFile, c, 0, all, (table + 2047) & ~(size_t)2047 < (size_t)c->csize ? (table + 2047) & ~(size_t)2047 : (size_t)c->csize) < (ssize_t)table) {
                free(all);
                free(head);
                return 0;
            }
            memcpy(c->offs, all + 16, table - 16);
            free(all);
        }
        free(head);
        return 1;
    }
    c->data = head; /* a plain file: what was read is its first window */
    c->room = WINDOW_MIN;
    c->size_now = WINDOW_MIN;
    c->len = got;
    return 1;
}

/* Opens a file of the disc. A file of DATA is read through the window or the
 * bundle (and found deflated if it is). */
file_t DCCacheOpen(const char* pPath, int pMode) {
    file_t file;
    cached_file* c;
    const uint8_t* entry;

    if ((pMode & O_MODE_MASK) != O_RDONLY || (pMode & O_DIR) || strncasecmp(pPath, "/cd/DATA/", 9) != 0) {
        return __real_fs_open(pPath, pMode);
    }
    entry = Bundled(pPath);
    file = __real_fs_open(entry != NULL ? "/cd/LOAD.BIN" : pPath, pMode);
    if (file < 0 || file >= MAX_FDS) {
        return file;
    }
    c = &gFile[file];
    memset(c, 0, sizeof(*c));
    if (entry != NULL) {
        c->virt = 1;
        c->base = Word(entry + 4);
        c->size = c->csize = Word(entry + 8);
#ifdef CARPOCALYPSE2_DC_LOADTIME
        gBundle_files++;
#endif
    } else {
        c->size = c->csize = __real_fs_total(file);
    }
    c->on = c->size > 0;
#ifdef CARPOCALYPSE2_DC_LOADTIME
    strncpy(c->path, pPath, sizeof(c->path) - 1);
#endif
    if (c->on && !c->virt) { /* a drone's pack: whole in memory, so the disc is not asked again */
        uint8_t* whole = SmallGet(file, pPath, (size_t)c->size);

        if (whole != NULL && memcmp(whole, "DCZ1", 4) != 0) {
            c->data = whole;
            c->shared = 1;
            gSmall_open++;
            c->start = 0;
            c->len = c->room = c->size_now = (size_t)c->size;
            return file;
        }
    }
    if (c->on && !Probe(file, c)) {
        free(c->data);
        free(c->cbuf);
        free(c->offs);
        memset(c, 0, sizeof(*c));
    }
    return file;
}

/* The block that holds the position, inflated into the window. */
static ssize_t FillBlock(file_t pFile, cached_file* c) {
    const uint32_t block = c->pos / BLOCK;
    const off_t from = c->offs[block], to = c->offs[block + 1];
    const size_t raw = c->size - (off_t)block * BLOCK < BLOCK ? (size_t)(c->size - (off_t)block * BLOCK) : BLOCK;
    const int stored = to - from == (off_t)raw;
    off_t at;

    c->len = 0;
    if (from < 0 || to <= from || to > c->csize || to - from > (off_t)raw) {
        return -1;
    }
    if (!stored) {
        if (!gInflate_ready) {
            gInflate_ready = inflateInit2(&gInflate, -15) == Z_OK;
        }
        if (!gInflate_ready || inflateReset(&gInflate) != Z_OK) {
            return -1;
        }
        gInflate.next_out = c->data;
        gInflate.avail_out = raw;
    }
    for (at = from; at < to; ) {
        size_t n;

        if (at < c->cstart || at >= c->cstart + (off_t)c->clen) {
            /* the next stretch of the disc; in a file read in order this starts
             * where the last one ended, and the driver's stream goes on */
            off_t start = at & ~(off_t)2047;
            size_t want = c->csize - start < CBUF ? (size_t)(c->csize - start) : CBUF;
            ssize_t got;

            c->clen = 0;
            if ((got = ImageRead(pFile, c, start, c->cbuf, want)) <= 0) {
                return -1;
            }
            c->cstart = start;
            c->clen = got;
#ifdef CARPOCALYPSE2_DC_LOADTIME
            c->refills++;
            c->bytes += got;
#endif
        }
        n = (to < c->cstart + (off_t)c->clen ? to : c->cstart + (off_t)c->clen) - at;
        if (stored) {
            memcpy(c->data + (at - from), c->cbuf + (at - c->cstart), n);
        } else {
            gInflate.next_in = c->cbuf + (at - c->cstart);
            gInflate.avail_in = n;
            if (inflate(&gInflate, Z_NO_FLUSH) < 0) {
                return -1;
            }
        }
        at += n;
    }
    if (!stored && gInflate.avail_out != 0) {
        return -1;
    }
    c->start = (off_t)block * BLOCK;
    c->len = raw;
    return raw;
}

static ssize_t Fill(file_t pFile, cached_file* c) {
    if (c->comp) {
        return FillBlock(pFile, c);
    }
    off_t start = c->pos & ~(off_t)2047;
    size_t want;
    ssize_t got;

    /* a file read in order gets longer windows; a jump brings it back to the
     * short one, so a pack read here and there is not read whole */
    if (c->len != 0 && start == c->start + (off_t)c->len) {
        c->size_now = c->size_now * 2 > WINDOW_MAX ? WINDOW_MAX : c->size_now * 2;
    } else {
        c->size_now = WINDOW_MIN;
    }
    want = c->size - start < (off_t)c->size_now ? (size_t)(c->size - start) : c->size_now;
    if (c->room < want) {
        free(c->data);
        c->room = 0;
        if ((c->data = memalign(32, c->size_now)) == NULL) {
            return -1;
        }
        c->room = c->size_now;
    }
    c->len = 0;
    /* the driver's position is already here when the file is read in order,
     * and the stream it is running then goes on */
    if ((got = ImageRead(pFile, c, start, c->data, want)) < 0) {
        return -1;
    }
    c->start = start;
    c->len = got;
#ifdef CARPOCALYPSE2_DC_LOADTIME
    c->refills++;
    c->bytes += got;
#endif
    return got;
}

ssize_t DCCachedRead(file_t pFile, void* pBuffer, size_t pBytes) {
    cached_file* c = pFile >= 0 && pFile < MAX_FDS ? &gFile[pFile] : NULL;
    uint8_t* out = pBuffer;
    size_t done = 0;

    if (c == NULL || !c->on) {
        return __real_fs_read(pFile, pBuffer, pBytes);
    }
    if (pBytes > (size_t)(c->size - c->pos)) {
        pBytes = c->size - c->pos;
    }
    while (done < pBytes) {
        size_t have, take;

        if (c->len == 0 || c->pos < c->start || c->pos >= c->start + (off_t)c->len) {
            if (Fill(pFile, c) <= 0) {
                return done > 0 ? (ssize_t)done : -1;
            }
        }
        have = c->start + c->len - c->pos;
        take = pBytes - done < have ? pBytes - done : have;
        memcpy(out + done, c->data + (c->pos - c->start), take);
        c->pos += take;
        done += take;
    }
    return done;
}

off_t DCCachedSeek(file_t pFile, off_t pOffset, int pWhence) {
    cached_file* c = pFile >= 0 && pFile < MAX_FDS ? &gFile[pFile] : NULL;
    off_t to;

    if (c == NULL || !c->on) {
        return __real_fs_seek(pFile, pOffset, pWhence);
    }
    to = pWhence == SEEK_SET ? pOffset : pWhence == SEEK_CUR ? c->pos + pOffset : c->size + pOffset;
    if (pWhence > SEEK_END || to < 0) {
        errno = EINVAL;
        return -1;
    }
    c->pos = to > c->size ? c->size : to;
    return c->pos;
}

#ifndef CARPOCALYPSE2_DC_LOADTIME /* dc_loadtime.c times these, then calls the two above */
ssize_t __wrap_fs_read(file_t pFile, void* pBuffer, size_t pBytes) {
    return DCCachedRead(pFile, pBuffer, pBytes);
}

off_t __wrap_fs_seek(file_t pFile, off_t pOffset, int pWhence) {
    return DCCachedSeek(pFile, pOffset, pWhence);
}
#endif

off_t __wrap_fs_tell(file_t pFile) {
    return pFile >= 0 && pFile < MAX_FDS && gFile[pFile].on ? gFile[pFile].pos : __real_fs_tell(pFile);
}

int __wrap_fs_close(file_t pFile) {
    if (DCRaceActive()) {
        DCCacheSmallFree(); /* no open file uses them: the race began after they were closed */
    }
    if (gWindow != NULL && DCRaceActive()) { /* nothing more is read from the bundle */
        free(gWindow);
        gWindow = NULL;
    }
    if (pFile >= 0 && pFile < MAX_FDS && gFile[pFile].on) {
#ifdef CARPOCALYPSE2_DC_LOADTIME
        /* kept and printed with the report: a serial line costs more than the close */
        if (gClosed < CLOSED_MAX) {
            gClosedFile[gClosed].kb = gFile[pFile].bytes / 1024;
            gClosedFile[gClosed].refills = gFile[pFile].refills;
            gClosedFile[gClosed].disc_kb = (unsigned)(gFile[pFile].csize / 1024);
            gClosedFile[gClosed].comp = gFile[pFile].comp;
            strncpy(gClosedFile[gClosed++].path, gFile[pFile].path, 47);
        }
#endif
        if (gFile[pFile].shared) {
            gSmall_open--;
        } else {
            free(gFile[pFile].data);
        }
        free(gFile[pFile].cbuf);
        free(gFile[pFile].offs);
        memset(&gFile[pFile], 0, sizeof(gFile[pFile]));
    }
    return __real_fs_close(pFile);
}

/* what others ask of a file in the bundle is about the file, not LOAD.BIN (libtiff asks its size) */
ssize_t __wrap_fs_total(file_t pFile) {
    return pFile >= 0 && pFile < MAX_FDS && gFile[pFile].on ? (ssize_t)gFile[pFile].size : __real_fs_total(pFile);
}

int64_t __wrap_fs_total64(file_t pFile) {
    return pFile >= 0 && pFile < MAX_FDS && gFile[pFile].on ? (int64_t)gFile[pFile].size : __real_fs_total64(pFile);
}

int __wrap_fs_fstat(file_t pFile, struct stat* pStat) {
    int r = __real_fs_fstat(pFile, pStat);

    if (r == 0 && pFile >= 0 && pFile < MAX_FDS && gFile[pFile].on) {
        pStat->st_size = gFile[pFile].size;
    }
    return r;
}
