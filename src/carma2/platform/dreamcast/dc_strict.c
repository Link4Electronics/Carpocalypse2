/* Dreamcast strict test build (-DCARPOCALYPSE2_DC_STRICT=ON), after TRX's:
 * the MMU on, so that a null pointer faults instead of reading the boot ROM;
 * garbage in fresh and freed memory, as a console has; and the least free RAM,
 * VRAM and main stack on the serial line. KallistiOS reports exceptions there
 * itself. */
#include <kos.h>
#include <arch/mmu.h>
#include <malloc.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define STACK_SIZE 0x10000 /* KOS main thread */
#define STACK_WATCH 0x18000 /* painted below the top: shows an overflow too */
#define PAINT 0xa5

void* __real_malloc(size_t pSize);
void __real_free(void* pPtr);

void* __wrap_malloc(size_t pSize) {
    void* p = __real_malloc(pSize);

    if (p != NULL) {
        memset(p, 0xcd, pSize);
    } else {
        printf("[strict] malloc(%u) failed\n", (unsigned)pSize);
    }
    return p;
}

void __wrap_free(void* pPtr) {
    if (pPtr != NULL) {
        size_t size = 0;

        /* a bad pointer or a broken block header: say who, before the fill spreads it
         * (the size word is looked at first: malloc_usable_size follows it) */
        if ((uintptr_t)pPtr >= 0x8c010000u && (uintptr_t)pPtr < _arch_mem_top - STACK_SIZE
            && (((const uint32_t*)pPtr)[-1] & ~7u) > _arch_mem_top - STACK_SIZE - (uintptr_t)pPtr + 8) {
            const uint32_t* w = (const uint32_t*)pPtr - 8;
            int i;

            printf("[strict] broken header at %p, free from %p; before it:", pPtr, __builtin_return_address(0));
            for (i = 0; i < 8; i++) {
                printf(" %08lx", (unsigned long)w[i]);
            }
            putchar(10);
            arch_abort();
        }
        if ((uintptr_t)pPtr < 0x8c010000u || (uintptr_t)pPtr >= _arch_mem_top - STACK_SIZE || ((uintptr_t)pPtr & 7)
            || (size = malloc_usable_size(pPtr)) > _arch_mem_top - STACK_SIZE - (uintptr_t)pPtr) {
            printf("[strict] bad free(%p) size %u from %p\n", pPtr, (unsigned)size, __builtin_return_address(0));
            arch_abort();
        }
        memset(pPtr, 0xdd, size);
    }
    __real_free(pPtr);
}

/* The compiler's checks (-fsanitize in the top CMakeLists): each faulty source
 * line is written once on the serial line, and the game goes on. */
typedef struct {
    const char* file;
    uint32_t line, column;
} tSource_location;

static void Sanitizer(const tSource_location* pAt, const char* pWhat, long pValue) {
    static const tSource_location* seen[256];
    static unsigned count;
    unsigned i;

    for (i = 0; i < count; i++) {
        if (seen[i] == pAt) {
            return;
        }
    }
    if (count < 256) {
        seen[count++] = pAt;
        printf("[ubsan] %s:%u %s %ld (0x%lx)\n", pAt->file, (unsigned)pAt->line, pWhat, pValue, (unsigned long)pValue);
    }
}

void __ubsan_handle_out_of_bounds(const tSource_location* pData, uintptr_t pIndex) {
    Sanitizer(pData, "index out of bounds", (long)pIndex);
}

void __ubsan_handle_type_mismatch_v1(const tSource_location* pData, uintptr_t pPointer) {
    Sanitizer(pData, pPointer == 0 ? "null access" : "misaligned access", (long)pPointer);
}

static void* Watch(void* pArg) {
    unsigned least_ram = ~0u, least_vram = ~0u;
    const uint8_t* bottom = (const uint8_t*)(_arch_mem_top - STACK_WATCH);

    (void)pArg;
    for (;;) {
        unsigned ram = (unsigned)(_arch_mem_top - STACK_SIZE - (uintptr_t)sbrk(0)) + (unsigned)mallinfo().fordblks;
        unsigned vram = (unsigned)pvr_mem_available();
        const uint8_t* p = bottom;
        /* dc_crash.c's note lies in the stack area: not stack use */
        const uint8_t* note = (const uint8_t*)(_arch_mem_top - STACK_SIZE + 0x200);

        least_ram = ram < least_ram ? ram : least_ram;
        if (vram != 0) { /* 0 until the PowerVR is up */
            least_vram = vram < least_vram ? vram : least_vram;
        }
        while ((uintptr_t)p < _arch_mem_top && (*p == PAINT || (p >= note && p < note + 104))) {
            p++;
        }
        printf("[strict] t=%us ram %uK (least %uK) vram %uK (least %uK) stack %uK of %uK\n",
            (unsigned)(timer_ms_gettime64() / 1000), ram / 1024, least_ram / 1024, vram / 1024,
            least_vram == ~0u ? 0 : least_vram / 1024, (unsigned)((_arch_mem_top - (uintptr_t)p) / 1024),
            STACK_SIZE / 1024);
        thd_sleep(2000);
    }
    return NULL;
}

/* First thing in main. */
void DCStrictInit(void) {
    uint8_t* low = (uint8_t*)(_arch_mem_top - STACK_WATCH);
    uint8_t* here = (uint8_t*)__builtin_frame_address(0) - 512;
    size_t size;

    memset(low, PAINT, here - low);
    /* the biggest block the heap gives: filled by the wrapper and handed back */
    for (size = 14 * 1024 * 1024; size >= 64 * 1024; size -= 256 * 1024) {
        void* block = __real_malloc(size);

        if (block != NULL) {
            memset(block, 0xcd, size);
            __real_free(block);
            break;
        }
    }
    mmu_init_basic(); /* nothing mapped in P0, the game runs in P1 */
    printf("[strict] heap filled (%u K), MMU on\n", (unsigned)(size / 1024));
    thd_create(true, Watch, NULL);
}
