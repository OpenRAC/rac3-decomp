#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/gameplay/wrterror.h"
#include "dnas.h"

/* the first library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_block_driver(s32, s32, s32, u32);

/* localdecomp:start func_L39_004B5950 */
/* wrterror() of phkmalloc (FreeBSD's malloc), Sony's DNAS allocator: empty in this build. Retail's
 * object starts here: ee-gcc 2.96 marks a function it has compiled TREE_NOTHROW, and the delay slots
 * of `irealloc`'s calls are retail's only when wrterror and wrtwarning are compiled before
 * it in the same unit. */
/* wrterror: Accept the allocator error message. This build leaves the reporting hook empty. */
void wrterror(char *message) {
}
/* localdecomp:end func_L39_004B5950 */

/* localdecomp:start func_L39_004B5958 */
/* wrtwarning() of phkmalloc, empty in this build */
/* wrtwarning: Accept a heap warning message without printing it in this build. */
void wrtwarning(char *message) {
}
/* localdecomp:end func_L39_004B5958 */

/* localdecomp:start func_L39_004B5960 */
extern u32 dnas_heap_limit[];
extern u32 dnas_heap_break[];
extern u32 dnas_page_shift[];
extern u32 dnas_page_adjustment[];
extern u32 dnas_first_page_bias[];
extern u32 dnas_last_page_index[];
extern u32 dnas_page_slots[];

/* map_pages: Advance the arena by pages and update the last directory index. Return the old
 * break or zero on exhaustion. */
u32 map_pages(u32 pages) {
    u32 old_break = dnas_heap_break[0];
    u32 next_break = old_break + (pages << dnas_page_shift[0]);
    u32 page_count;

    if (next_break > dnas_heap_limit[0]) {
        return 0;
    }
    dnas_heap_break[0] = next_break;
    page_count = ((next_break + dnas_page_adjustment[0]) >> dnas_page_shift[0]) - dnas_first_page_bias[0];
    dnas_last_page_index[0] = page_count - 1;
    return page_count < dnas_page_slots[0] ? old_break : 0;
}
/* localdecomp:end func_L39_004B5960 */

/* localdecomp:start func_L39_004B59D8 */
typedef struct DnasHeapFreeRun {
    struct DnasHeapFreeRun *next;
    struct DnasHeapFreeRun *prev;
    u32 addr;
    u32 pad;
    u32 size;
} DnasHeapFreeRun;

extern u32 dnas_page_mask;
extern DnasHeapFreeRun *dnas_free_runs;
extern s32 *dnas_page_directory;
extern s32 dnas_fill_allocations;
extern u32 dnas_pages_in_use;
extern u32 dnas_peak_page_bytes;
extern u32 dnas_peak_pages;
extern u32 dnas_page_size;
extern u32 dnas_heap_bytes;
extern DnasHeapFreeRun *dnas_spare_run;
extern void mp_memset(void *, s32, s32);
extern void dnas_heap_release(DnasHeapFreeRun *);

/* malloc_pages: Round size up to pages and claim a free run or extend the arena. Return the run
 * address or zero. */
u32 malloc_pages(u32 size)
{
    DnasHeapFreeRun *node;
    DnasHeapFreeRun *remainder;
    u32 ptr;
    u32 i;
    s32 page_index;

    size = (size + dnas_page_mask) & ~dnas_page_mask;
    ptr = 0;
    remainder = 0;
    for (node = dnas_free_runs; node != 0; node = node->next) {
        if (node->size >= size) {
            if (node->size == size) {
                ptr = node->addr;
                if (node->next != 0) {
                    node->next->prev = node->prev;
                }
                node->prev->next = node->next;
                remainder = node;
            } else {
                node->size -= size;
                ptr = node->addr;
                node->addr = ptr + size;
            }
            break;
        }
    }
    size >>= dnas_page_shift[0];
    if (ptr == 0) {
        ptr = map_pages(size);
    }
    if (ptr != 0) {
        page_index = ((ptr + dnas_page_adjustment[0]) >> dnas_page_shift[0]) - dnas_first_page_bias[0];
        /* Directory entries mark the run head with 2 and continuation pages with 3. */
        dnas_page_directory[page_index] = 2;
        for (i = 1; i < size; i++) {
            dnas_page_directory[page_index + i] = 3;
        }
        if (dnas_fill_allocations != 0) {
            mp_memset((void *)ptr, 0xD0, size << dnas_page_shift[0]);
        }
        dnas_pages_in_use += size;
        if (dnas_peak_pages < dnas_pages_in_use) {
            dnas_peak_pages = dnas_pages_in_use;
            dnas_peak_page_bytes = dnas_peak_pages * dnas_page_size;
        }
        dnas_heap_bytes += size * dnas_page_size;
    }
    if (remainder != 0) {
        if (dnas_spare_run == 0) {
            dnas_spare_run = remainder;
        } else {
            dnas_heap_release(remainder);
        }
    }
    return ptr;
}
/* localdecomp:end func_L39_004B59D8 */

/* localdecomp:start func_L39_004B5BE8 */
typedef struct DnasHeapChunkPage {
    struct DnasHeapChunkPage *next;
    u32 base;
    u32 size : 16;
    u32 shift : 16;
    u32 free : 16;
    u32 total : 16;
    u32 bitmap[1];
} DnasHeapChunkPage;

extern void *imalloc_004B5BE8(u32);

/* grow_004B5BE8: Split a page into chunks of 1 << shift bytes. Return zero if the page or its
 * bitmap cannot be allocated. */
static inline s32 grow_004B5BE8(s32 shift)
{
    DnasHeapChunkPage *p;
    u32 page;
    s32 hdr;
    s32 i;
    s32 cnt;

    page = malloc_pages(dnas_page_size);
    if (page == 0) {
        return 0;
    }
    dnas_heap_bytes -= dnas_page_size;
    hdr = ((((dnas_page_size >> shift) + 31) >> 5) << 2) + 16;
    if ((1 << shift) <= hdr + hdr) {
        p = (DnasHeapChunkPage *)page;
    } else {
        p = imalloc_004B5BE8(hdr);
        if (p == 0) {
            dnas_heap_release((DnasHeapFreeRun *)page);
            return 0;
        }
    }
    p->shift = shift;
    p->size = 1 << shift;
    i = 0;
    p->total = p->free = dnas_page_size >> shift;
    p->base = page;
    cnt = p->total;
    while ((u32)(cnt - i) >= 32) {
        p->bitmap[(u32)i >> 5] = -1;
        i += 32;
    }
    for (; i < cnt; i++) {
        p->bitmap[(u32)i >> 5] |= 1 << (i & 31);
    }
    if ((u32)p == p->base) {
        for (i = 0; hdr > 0; i++) {
            hdr -= 1 << shift;
            p->bitmap[(u32)i >> 5] &= ~(1 << (i & 31));
            p->free--;
            p->total--;
        }
    }
    ((DnasHeapChunkPage **)dnas_page_directory)[((page + dnas_page_adjustment[0]) >> dnas_page_shift[0]) - dnas_first_page_bias[0]] = p;
    *(DnasHeapChunkPage **)p = ((DnasHeapChunkPage **)dnas_page_directory)[shift];
    ((DnasHeapChunkPage **)dnas_page_directory)[shift] = p;
    return 1;
}

/* malloc_bytes: Find a free chunk in the size class for size bytes. Return its address or null
 * if the class cannot grow. */
void *malloc_bytes(u32 size)
{
    DnasHeapChunkPage *page;
    u32 *bitmap_word;
    u32 bit;
    u32 rounded;
    s32 shift;
    u32 offset;

    if (size < 16) {
        size = 16;
    }
    shift = 1;
    rounded = size - 1;
    while (rounded >>= 1) {
        shift++;
    }
    if (((DnasHeapChunkPage **)dnas_page_directory)[shift] == 0 && !grow_004B5BE8(shift)) {
        return 0;
    }
    page = ((DnasHeapChunkPage **)dnas_page_directory)[shift];
    bitmap_word = page->bitmap;
    while (*bitmap_word == 0) {
        bitmap_word++;
    }
    bit = 1;
    offset = 0;
    while ((*bitmap_word & bit) == 0) {
        bit <<= 1;
        offset++;
    }
    *bitmap_word ^= bit;
    if (--page->free == 0) {
        ((DnasHeapChunkPage **)dnas_page_directory)[shift] = page->next;
        page->next = 0;
    }
    offset += (bitmap_word - page->bitmap) * 32;
    offset <<= page->shift;
    if (dnas_fill_allocations != 0) {
        mp_memset((void *)(page->base + offset), 0xD0, page->size);
    }
    dnas_heap_bytes += page->size;
    return (void *)(((u32 *)page)[1] + offset);
}
/* localdecomp:end func_L39_004B5BE8 */

/* localdecomp:start func_L39_004B5F68 */
extern s32 dnas_heap_halted;
extern s32 dnas_report_alloc_failure;
extern s32 dnas_zero_allocations;
extern void *malloc_bytes_004B5F68(u32);
extern void wrterror(char *);

/* imalloc: Allocate size bytes as a chunk up to half a page or a page run above that. Return
 * null on failure. */
void *imalloc(u32 size) {
    void *allocation;

    if (dnas_heap_halted != 0) {
        for (;;) {
        }
    }
    if (size + dnas_page_size < size) {
        allocation = 0;
    } else if (size <= dnas_page_size >> 1) {
        allocation = malloc_bytes_004B5F68(size);
    } else {
        allocation = (void *)malloc_pages(size);
    }
    if (dnas_report_alloc_failure != 0 && allocation == 0) {
        DNAS_BEGIN(func_L39_004B5F68, 0, func_L39_004BD350);
        wrterror(DNAS_STRING("allocation failed."));
        DNAS_END_ONCE(func_L39_004B5F68, 0);
    }
    if (dnas_zero_allocations != 0 && allocation != 0) {
        mp_memset(allocation, 0, size);
    }
    return allocation;
}
/* localdecomp:end func_L39_004B5F68 */

/* localdecomp:start func_L39_004B6108 */
/* irealloc() of phkmalloc (FreeBSD's malloc), as Sony's DNAS allocator has it */
extern u32 dnas_last_page_index[];
extern s32 dnas_force_realloc;
extern void mp_memcpy(void *, void *, u32);
extern void wrtwarning(char *);

/* irealloc: Resize ptr to size bytes, copying the retained data if it moves. Return the
 * resulting address or null on failure. */
void *irealloc(void *ptr, u32 size) {
    void *replacement;
    u32 old_size;
    u32 index;
    s32 *mp;
    u32 i;

    if (dnas_heap_halted != 0) {
        for (;;) {
        }
    }
    index = (((u32)ptr + dnas_page_adjustment[0]) >> dnas_page_shift[0]) - dnas_first_page_bias[0];
    DNAS_BEGIN(func_L39_004B6108, 0, func_L39_004BD350);
    if (index < dnas_page_shift[0]) {
        wrtwarning(DNAS_STRING("junk pointer, too low to make sense."));
        return 0;
    }
    if (index > dnas_last_page_index[0]) {
        wrtwarning(DNAS_STRING("junk pointer, too high to make sense."));
        return 0;
    }
    DNAS_END_ONCE(func_L39_004B6108, 0);
    mp = &dnas_page_directory[index];
    if (*mp == 2) {
        if (((u32)ptr + dnas_page_adjustment[0]) & dnas_page_mask) {
            DNAS_BEGIN(func_L39_004B6108, 1, func_L39_004BD350);
            wrtwarning(DNAS_STRING("modified (page-) pointer."));
            DNAS_END_ONCE(func_L39_004B6108, 1);
            return 0;
        }
        for (old_size = dnas_page_size, mp++; *mp == 3; mp++) {
            old_size += dnas_page_size;
        }
        if (!dnas_force_realloc && size <= old_size && size > old_size - dnas_page_size) {
            return ptr;
        }
    } else if ((u32)*mp >= 4) {
        DnasHeapChunkPage *info = (DnasHeapChunkPage *)*mp;
        if (((u32)ptr + dnas_page_adjustment[0]) & (info->size - 1)) {
            DNAS_BEGIN(func_L39_004B6108, 2, func_L39_004BD350);
            wrtwarning(DNAS_STRING("modified (page-) pointer."));
            DNAS_END_ONCE(func_L39_004B6108, 2);
            return 0;
        }
        i = (((u32)ptr + dnas_page_adjustment[0]) & dnas_page_mask) >> info->shift;
        if (info->bitmap[i / 32] & (1 << (i % 32))) {
            DNAS_BEGIN(func_L39_004B6108, 3, func_L39_004BD350);
            wrtwarning(DNAS_STRING("chunk is already free."));
            DNAS_END_ONCE(func_L39_004B6108, 3);
            return 0;
        }
        old_size = info->size;
        if (!dnas_force_realloc && size < old_size && (size > old_size / 2 || old_size == 16)) {
            return ptr;
        }
    } else {
        DNAS_BEGIN(func_L39_004B6108, 4, func_L39_004BD350);
        wrtwarning(DNAS_STRING("pointer to wrong page."));
        DNAS_END_ONCE(func_L39_004B6108, 4);
        return 0;
    }
    replacement = imalloc(size);
    if (replacement) {
        if (!size || !old_size)
            ;
        else if (old_size < size)
            mp_memcpy(replacement, ptr, old_size);
        else
            mp_memcpy(replacement, ptr, size);
        dnas_heap_release((DnasHeapFreeRun *)ptr);
    }
    return replacement;
}
/* localdecomp:end func_L39_004B6108 */

/* localdecomp:start func_L39_004B6808 */
/* ifree() of phkmalloc (FreeBSD's malloc), with its static inline free_pages() and free_bytes(), as
 * Sony's DNAS allocator has it: Sony's texts, no madvise and no return of memory to the system, and
 * it counts the pages and bytes in use. free_pages()'s `if (pt) ifree(pt)` is a sibling call
 * because it was compiled inside free_pages(), where ifree is not the current function (so no tail
 * recursion), and ifree()'s closing `return;` lets the sibling pass thread the jump to the exit. */
extern s32 dnas_heap_users;
/* phkmalloc's struct pgfree, the free list's page runs (S_004B59D8 with its own types) */
typedef struct Pgfree_004B6808 {
    struct Pgfree_004B6808 *next;
    struct Pgfree_004B6808 *prev;
    void *page;
    void *end;
    u32 size;
} Pgfree_004B6808;
extern Pgfree_004B6808 *dnas_spare_run_004B6808;   /* px */
extern Pgfree_004B6808 *dnas_free_runs_004B6808;   /* free_list.next */

/* free_pages_004B6808: Return the run at ptr to the free list and merge adjacent runs. Index
 * locates its first page in the directory. */
static __inline__ void free_pages_004B6808(DnasHeapFreeRun *ptr, u32 index, DnasHeapChunkPage *info)
{
    u32 i;
    u32 l;
    void *tail;
    Pgfree_004B6808 *pf;
    Pgfree_004B6808 *pt;

    pt = 0;
    if ((u32)info == 1) {
        DNAS_BEGIN(func_L39_004B6808, 1, func_L39_004BD350);
        wrtwarning(DNAS_STRING("page is already free."));
        DNAS_END_ONCE(func_L39_004B6808, 1);
        return;
    }
    if ((u32)info != 2) {
        DNAS_BEGIN(func_L39_004B6808, 2, func_L39_004BD350);
        wrtwarning(DNAS_STRING("pointer to wrong page."));
        DNAS_END_ONCE(func_L39_004B6808, 2);
        return;
    }
    if (((u32)ptr + dnas_page_adjustment[0]) & dnas_page_mask) {
        DNAS_BEGIN(func_L39_004B6808, 3, func_L39_004BD350);
        wrtwarning(DNAS_STRING("modified (page-) pointer."));
        DNAS_END_ONCE(func_L39_004B6808, 3);
        return;
    }
    dnas_page_directory[index] = 1;
    for (i = 1; dnas_page_directory[index + i] == 3; i++) {
        dnas_page_directory[index + i] = 1;
    }
    dnas_pages_in_use -= i;
    dnas_heap_bytes -= i * dnas_page_size;
    l = i << dnas_page_shift[0];
    if (dnas_fill_allocations) {
        mp_memset(ptr, 0xD0, l);
    }
    tail = (u8 *)ptr + l;
    if (!dnas_spare_run_004B6808) {
        dnas_spare_run_004B6808 = imalloc(sizeof *pt);
    }
    dnas_spare_run_004B6808->page = ptr;
    dnas_spare_run_004B6808->end = tail;
    dnas_spare_run_004B6808->size = l;
    if (!dnas_free_runs_004B6808) {
        dnas_spare_run_004B6808->next = dnas_free_runs_004B6808;
        dnas_spare_run_004B6808->prev = (Pgfree_004B6808 *)&dnas_free_runs_004B6808;
        dnas_free_runs_004B6808 = dnas_spare_run_004B6808;
        pf = dnas_spare_run_004B6808;
        dnas_spare_run_004B6808 = 0;
    } else {
        tail = (u8 *)ptr + l;
        for (pf = dnas_free_runs_004B6808; pf->end < (void *)ptr && pf->next; pf = pf->next)
            ;
        if (pf->page > tail) {
            dnas_spare_run_004B6808->next = pf;
            dnas_spare_run_004B6808->prev = pf->prev;
            pf->prev = dnas_spare_run_004B6808;
            dnas_spare_run_004B6808->prev->next = dnas_spare_run_004B6808;
            pf = dnas_spare_run_004B6808;
            dnas_spare_run_004B6808 = 0;
        } else if (pf->end == (void *)ptr) {
            pf->end = (u8 *)pf->end + l;
            pf->size += l;
            if (pf->next && pf->end == pf->next->page) {
                pt = pf->next;
                pf->end = pt->end;
                pf->size += pt->size;
                pf->next = pt->next;
                if (pf->next) {
                    pf->next->prev = pf;
                }
            }
        } else if (pf->page == tail) {
            pf->size += l;
            pf->page = ptr;
        } else if (!pf->next) {
            dnas_spare_run_004B6808->next = 0;
            dnas_spare_run_004B6808->prev = pf;
            pf->next = dnas_spare_run_004B6808;
            pf = dnas_spare_run_004B6808;
            dnas_spare_run_004B6808 = 0;
        } else {
            DNAS_BEGIN(func_L39_004B6808, 4, func_L39_004BD350);
            wrterror(DNAS_STRING("freelist is destroyed."));
            DNAS_END_ONCE(func_L39_004B6808, 4);
        }
    }
    if (pt) {
        dnas_heap_release((DnasHeapFreeRun *)pt);
    }
}

/* free_bytes_004B6808: Return ptr to the bitmap for its page at index. Release the page when
 * every chunk is free. */
static __inline__ void free_bytes_004B6808(DnasHeapFreeRun *ptr, u32 index, DnasHeapChunkPage *info)
{
    u32 i;
    DnasHeapChunkPage **mp;
    void *vp;

    i = (((u32)ptr + dnas_page_adjustment[0]) & dnas_page_mask) >> info->shift;
    if (((u32)ptr + dnas_page_adjustment[0]) & (info->size - 1)) {
        DNAS_BEGIN(func_L39_004B6808, 5, func_L39_004BD350);
        wrtwarning(DNAS_STRING("modified (page-) pointer."));
        DNAS_END_ONCE(func_L39_004B6808, 5);
        return;
    }
    if (info->bitmap[i / 32] & (1 << (i % 32))) {
        DNAS_BEGIN(func_L39_004B6808, 6, func_L39_004BD350);
        wrtwarning(DNAS_STRING("page is already free."));
        DNAS_END_ONCE(func_L39_004B6808, 6);
        return;
    }
    if (dnas_fill_allocations) {
        mp_memset(ptr, 0xD0, info->size);
    }
    info->bitmap[i / 32] |= 1 << (i % 32);
    info->free++;
    dnas_heap_bytes -= info->size;
    mp = (DnasHeapChunkPage **)dnas_page_directory + info->shift;
    if (info->free == 1) {
        while (*mp && (*mp)->next && (*mp)->next->base < info->base) {
            mp = &(*mp)->next;
        }
        info->next = *mp;
        *mp = info;
        return;
    }
    if (info->free != info->total) {
        return;
    }
    while (*mp != info) {
        mp = &((*mp)->next);
    }
    *mp = info->next;
    dnas_page_directory[index] = 2;
    vp = (void *)info->base;
    if (vp != (void *)info) {
        dnas_heap_release((DnasHeapFreeRun *)info);
    }
    dnas_heap_bytes += dnas_page_size;
    dnas_heap_release((DnasHeapFreeRun *)vp);
}

/* dnas_heap_release: Validate ptr against the page directory and return its chunk or page run to
 * the arena. */
void dnas_heap_release(DnasHeapFreeRun *ptr) {
    DnasHeapChunkPage *info;
    u32 index;

    if (!ptr) {
        return;
    }
    DNAS_BEGIN(func_L39_004B6808, 0, func_L39_004BD350);
    if (!dnas_heap_users) {
        wrtwarning(DNAS_STRING("malloc() has never been called."));
        return;
    }
    if (dnas_heap_halted) {
        return;
    }
    index = (((u32)ptr + dnas_page_adjustment[0]) >> dnas_page_shift[0]) - dnas_first_page_bias[0];
    if (index < dnas_page_shift[0]) {
        wrtwarning(DNAS_STRING("junk pointer, too low to make sense."));
        return;
    }
    if (index > dnas_last_page_index[0]) {
        wrtwarning(DNAS_STRING("junk pointer, too high to make sense."));
        return;
    }
    DNAS_END_ONCE(func_L39_004B6808, 0);
    info = (DnasHeapChunkPage *)dnas_page_directory[index];
    if ((u32)info < 4) {
        free_pages_004B6808(ptr, index, info);
    } else {
        free_bytes_004B6808(ptr, index, info);
    }
    return;
}
/* localdecomp:end func_L39_004B6808 */

/* localdecomp:start func_L39_004B7418 */
typedef struct DnasHeapSemaphoreParams {
    s32 count;
    s32 maximum;
    s32 initial;
    s32 waiters;
    s32 attributes;
    void *option;
} DnasHeapSemaphoreParams;

extern s32 dnas_heap_users;
extern u32 dnas_heap_cache_size;
extern s32 dnas_heap_lock;
extern s32 dnas_malloc_calls;
extern s32 dnas_realloc_calls;
extern s32 dnas_free_calls;
extern u8 dnas_heap_storage[];
extern s32 dnas_force_realloc;
extern u32 dnas_heap_base;
extern u8 dnas_heap_semaphore_option[];
extern s32 mp_create_sema(DnasHeapSemaphoreParams *);
/* `mp_memset` is memset; the file declares it void, but it returns its first argument in $v0 */
typedef void *(*memset_004B7418)(void *, s32, s32);

/* _sce_dnas_malloc_init: Acquire a reference to the DNAS heap. Set up its page directory and
 * lock on first use. Return zero or -1 if lock creation fails. */
s32 _sce_dnas_malloc_init(void)
{
    DnasHeapSemaphoreParams params;
    s32 directory_size;
    s32 semaphore;
    u32 aligned;

    if (dnas_heap_users != 0) {
        dnas_heap_users++;
        return 0;
    }
    ((memset_004B7418)mp_memset)(dnas_heap_storage, 0, 0x5E800);
    ((memset_004B7418)mp_memset)(&dnas_free_runs, 0, 0x14);
    dnas_last_page_index[0] = 0;
    dnas_heap_cache_size = 0x10;
    dnas_heap_halted = 0;
    dnas_page_size = 0x1000;
    dnas_page_mask = 0xFFF;
    for (dnas_page_shift[0] = 0; (1L << dnas_page_shift[0]) != dnas_page_size; dnas_page_shift[0]++) {
    }
    dnas_heap_base = (u32)dnas_heap_storage;
    dnas_heap_limit[0] = (u32)dnas_heap_storage + 0x5E800;
    dnas_heap_break[0] = (u32)dnas_heap_storage;
    if (dnas_zero_allocations != 0) {
        dnas_fill_allocations = 1;
    }
    if (dnas_fill_allocations != 0) {
        dnas_force_realloc = 1;
    }
    dnas_page_directory = (s32 *)dnas_heap_base;
    directory_size = (u32)(0x5E800 >> dnas_page_shift[0]) / (dnas_page_size >> 2) + 1;
    ((memset_004B7418)mp_memset)((void *)dnas_heap_base, 0, directory_size * dnas_page_size);
    directory_size *= dnas_page_size;
    dnas_heap_break[0] += directory_size;
    aligned = (dnas_heap_break[0] + dnas_page_mask) & ~dnas_page_mask;
    dnas_page_adjustment[0] = aligned - dnas_heap_break[0];
    dnas_first_page_bias[0] = (aligned >> dnas_page_shift[0]) - dnas_page_shift[0];
    dnas_page_slots[0] = (u32)directory_size >> 2;
    if (dnas_heap_cache_size == 0) {
        dnas_heap_cache_size = 1;
    }
    dnas_heap_cache_size <<= dnas_page_shift[0];
    dnas_spare_run = imalloc(0x14);
    ((memset_004B7418)mp_memset)(&params, 0, 0x18);
    params.initial = 1;
    params.maximum = 1;
    params.option = dnas_heap_semaphore_option;
    semaphore = mp_create_sema(&params);
    dnas_heap_lock = semaphore;
    if (semaphore < 0) {
        return -1;
    }
    dnas_heap_users++;
    dnas_malloc_calls = 0;
    dnas_realloc_calls = 0;
    dnas_free_calls = 0;
    dnas_pages_in_use = 0;
    dnas_heap_bytes = 0;
    dnas_peak_page_bytes = 0;
    dnas_peak_pages = 0;
    return 0;
}
/* localdecomp:end func_L39_004B7418 */

/* localdecomp:start func_L39_004B76F8 */
extern s32 dnas_heap_users;
extern s32 dnas_heap_lock;
void mp_delete_sema(s32);
/* dnas_heap_shutdown: Drop one heap reference and delete the semaphore after the last user
 * leaves. */
void dnas_heap_shutdown(void) {
    if (--dnas_heap_users == 0) {
        mp_delete_sema(dnas_heap_lock);
    }
}
/* localdecomp:end func_L39_004B76F8 */

/* localdecomp:start func_L39_004B7748 */
extern s32 dnas_heap_lock;
extern s32 dnas_malloc_calls;
extern char *dnas_allocator_label;
extern s32 dnas_heap_depth;
extern s32 dnas_heap_users;
extern s32 dnas_free_on_zero;
extern s32 dnas_heap_report_oom;
extern s32 mp_wait_sema(s32);
extern s32 mp_signal_sema(s32);
extern void wrtwarning(char *);
extern void wrterror(char *);
extern void *imalloc(u32);

/* _sce_dnas_malloc: Allocate size bytes under the DNAS heap lock. Return null for failure,
 * recursion or an inactive heap. */
void *_sce_dnas_malloc(u32 size) {
    void *allocation;
    s32 old;
    char *name;

    DNAS_BEGIN(func_L39_004B7748, 0, func_L39_004BD350);
    mp_wait_sema(dnas_heap_lock);
    dnas_malloc_calls++;
    name = DNAS_STRING(" in _sce_dnas_malloc():");
    dnas_allocator_label = name;
    old = dnas_heap_depth;
    if (++dnas_heap_depth != 1) {
        wrtwarning(DNAS_STRING("recursive call."));
        dnas_heap_depth = old;
        goto fail;
    }
    if (dnas_heap_users == 0) {
        wrtwarning(DNAS_STRING("call _sce_dnas_malloc_init() first."));
        goto fail;
    }
    DNAS_END_ONCE(func_L39_004B7748, 0);
    if (dnas_free_on_zero != 0 && size == 0) {
        allocation = 0;
    } else {
        allocation = imalloc(size);
    }
    dnas_heap_depth--;
    do { mp_signal_sema(dnas_heap_lock); } while (0);
    if (allocation == 0 && (size != 0 || dnas_free_on_zero == 0) && dnas_heap_report_oom != 0) {
        DNAS_BEGIN(func_L39_004B7748, 1, func_L39_004BD350);
        wrterror(DNAS_STRING("out of memory."));
        DNAS_END_ONCE(func_L39_004B7748, 1);
    }
    return allocation;
fail:
    do { mp_signal_sema(dnas_heap_lock); } while (0);
    return 0;
}
/* localdecomp:end func_L39_004B7748 */

/* localdecomp:start func_L39_004B7A80 */
extern s32 dnas_heap_lock;
extern s32 dnas_free_calls;
extern char *dnas_allocator_label;
extern s32 dnas_heap_depth;
extern s32 mp_wait_sema(s32);
extern s32 mp_signal_sema(s32);
extern void wrtwarning(char *);

/* _sce_dnas_free: Release ptr under the heap lock after checking initialization and recursion. */
void _sce_dnas_free(DnasHeapFreeRun *ptr) {
    s32 old;
    char *name;

    DNAS_BEGIN(func_L39_004B7A80, 0, func_L39_004BD350);
    mp_wait_sema(dnas_heap_lock);
    dnas_free_calls++;
    name = DNAS_STRING(" in _sce_dnas_free():");
    dnas_allocator_label = name;
    old = dnas_heap_depth;
    if (++dnas_heap_depth != 1) {
        wrtwarning(DNAS_STRING("recursive call."));
        dnas_heap_depth = old;
        goto out;
    }
    dnas_heap_release(ptr);
    dnas_heap_depth--;
    DNAS_END_ONCE(func_L39_004B7A80, 0);
out:
    do { mp_signal_sema(dnas_heap_lock); } while (0);
}
/* localdecomp:end func_L39_004B7A80 */

/* localdecomp:start func_L39_004B7C20 */
extern s32 dnas_realloc_calls;
extern void *irealloc(void *, u32);

/* _sce_dnas_realloc: Resize ptr to size bytes under the heap lock. Return the resulting pointer
 * or null on failure or a configured zero-size free. */
void *_sce_dnas_realloc(void *ptr, u32 size) {
    void *allocation;
    s32 old;
    char *name;

    DNAS_BEGIN(func_L39_004B7C20, 0, func_L39_004BD350);
    mp_wait_sema(dnas_heap_lock);
    dnas_realloc_calls++;
    name = DNAS_STRING(" in _sce_dnas_realloc():");
    dnas_allocator_label = name;
    old = dnas_heap_depth;
    if (++dnas_heap_depth != 1) {
        wrtwarning(DNAS_STRING("recursive call."));
        dnas_heap_depth = old;
        goto fail;
    }
    if (ptr != 0 && dnas_heap_users == 0) {
        wrtwarning(DNAS_STRING("malloc() has never been called."));
        ptr = 0;
    }
    if (dnas_heap_users == 0) {
        wrtwarning(DNAS_STRING("call _sce_dnas_malloc_init() first."));
        goto fail;
    }
    DNAS_END_ONCE(func_L39_004B7C20, 0);
    if (dnas_free_on_zero != 0 && size == 0) {
        dnas_heap_release(ptr);
        allocation = 0;
    } else if (ptr == 0) {
        allocation = imalloc(size);
    } else {
        allocation = irealloc(ptr, size);
    }
    dnas_heap_depth--;
    do { mp_signal_sema(dnas_heap_lock); } while (0);
    if (allocation == 0 && (size != 0 || dnas_free_on_zero == 0) && dnas_heap_report_oom != 0) {
        DNAS_BEGIN(func_L39_004B7C20, 1, func_L39_004BD350);
        wrterror(DNAS_STRING("out of memory."));
        DNAS_END_ONCE(func_L39_004B7C20, 1);
    }
    return allocation;
fail:
    do { mp_signal_sema(dnas_heap_lock); } while (0);
    return 0;
}
/* localdecomp:end func_L39_004B7C20 */

/* localdecomp:start func_L39_004B7FF0 */
extern u32 dnas_page_size;

/* dnas_alloc_aligned: Check the requested alignment against the page size. Allocate at least
 * that many bytes for size and return the address or zero. */
s32 dnas_alloc_aligned(u32 alignment, u32 size) {
    u32 bit;

    if (dnas_page_size < alignment) {
        return 0;
    }
    for (bit = 2; bit < dnas_page_size; bit <<= 1) {
        if (alignment & bit) {
            if (alignment & ~bit) {
                return 0;
            }
            break;
        }
    }
    return (s32)_sce_dnas_malloc(size < alignment ? alignment : size);
}
/* localdecomp:end func_L39_004B7FF0 */

/* localdecomp:start func_L39_004B80A0 */
extern s32 dnas_timeout_signal;
extern s32 dnas_alarm_id_004B80A0;
extern void mp_interrupt_signal_sema(s32);

/* dnas_timeout_alarm: Signal the timeout thread from the alarm callback and mark the timer idle.
 * Return zero. */
s32 dnas_timeout_alarm(void) {
    mp_interrupt_signal_sema(dnas_timeout_signal);
    dnas_alarm_id_004B80A0 = -1;
    return 0;
}
/* localdecomp:end func_L39_004B80A0 */

/* localdecomp:start func_L39_004B80D8 */
typedef struct DnasTimeoutState {
    u8 pad0[0x410];
    long timeout_ticks;
    u8 pad418[0x106F8 - 0x418];
    s32 timeout_disabled;
} DnasTimeoutState;
typedef struct DnasAlarm {
    s32 id;
    s32 pad[3];
} DnasAlarm;
extern DnasTimeoutState dnas_session;
extern DnasAlarm dnas_alarm_id;
extern s32 D_L39_004B80A0[];
extern s32 alarm_schedule(long, void *, s32);

/* dnas_arm_timeout: Schedule the connection timeout if enabled and idle. Return the alarm ID or
 * -1 when skipped. */
s32 dnas_arm_timeout(void) {
    DnasTimeoutState *session = &dnas_session;
    DnasAlarm *alarm;

    if (session->timeout_ticks != 0) {
        alarm = &dnas_alarm_id;
        if (alarm->id < 0 && session->timeout_disabled == 0) {
            return alarm->id = alarm_schedule(session->timeout_ticks, D_L39_004B80A0, 0);
        }
    }
    return -1;
}
/* localdecomp:end func_L39_004B80D8 */

/* localdecomp:start func_L39_004B8150 */
extern s32 alarm_cancel(s32);

/* dnas_cancel_timeout: Cancel the active timeout and mark its ID unused. Callers ignore the
 * result. */
s32 dnas_cancel_timeout(void) {
    DnasAlarm *alarm = &dnas_alarm_id;
    s32 alarm_id = alarm->id;
    if (alarm_id >= 0) {
        alarm_cancel(alarm_id);
        alarm->id = -1;
    }
}
/* localdecomp:end func_L39_004B8150 */

/* localdecomp:start func_L39_004B8190 */
extern s32 dnas_transport_init(void);
extern s32 dnas_transport_connect();
extern s32 dnas_transport_write();
extern void dnas_transport_read();
extern s32 dnas_transport_close();
extern void dnas_transport_cleanup();
extern void dnas_transport_interrupt();
extern void dnas_set_endpoint();
extern void dnas_set_ssl_enabled();

/* dnas_init_transport_ops: Populate the nine transport callbacks in ops for the DNAS worker.
 * Return zero. */
s32 dnas_init_transport_ops(void **ops) {
    ops[0] = dnas_transport_init;
    ops[1] = dnas_transport_connect;
    ops[2] = dnas_transport_write;
    ops[3] = dnas_transport_read;
    ops[4] = dnas_transport_close;
    ops[5] = dnas_transport_cleanup;
    ops[6] = dnas_transport_interrupt;
    ops[7] = dnas_set_endpoint;
    ops[8] = dnas_set_ssl_enabled;
    return 0;
}
/* localdecomp:end func_L39_004B8190 */

/* localdecomp:start func_L39_004B8208 */
typedef struct DnasTrustAnchor {
    /* 0x00 */ u8 *name;
    /* 0x04 */ s32 name_len;
    /* 0x08 */ u8 *key;
    /* 0x0C */ s32 key_len;
    /* 0x10 */ void *x509;
} DnasTrustAnchor;

extern s32 dnas_create_semaphore(s32, s32, void *);
extern s32 mp_get_thread_id(void);
extern s32 func_L39_00518860(s32);
extern void CRYPTO_set_mem_functions(void *, void *, void *);
extern void ssl_startup_stub(void);
extern s32 ssl_library_init(void);
extern void *SSLv23_client_method(void);
extern void *ssl_ctx_new(void *);
extern s32 SSL_CTX_ctrl(void *, s32, s32, s32);
extern void ssl_ctx_set_verify(void *, s32, s32);
extern void ssl_ctx_set_cert_verifier(void *, void *, s32);
extern s32 dnas_verify_chain();
extern void *ssl_dispatch_name_decode(void *, u8 **, s32);
extern void *_sce_dnas_malloc(u32);
extern void *_sce_dnas_realloc(void *, u32);
extern void _sce_dnas_free(DnasHeapFreeRun *);
extern s32 dnas_connected;
extern s32 dnas_resolver_gate;
extern s32 dnas_network_thread;
extern s32 dnas_ssl_enabled;
extern void *dnas_ssl_context;
extern void *dnas_malloc_hook;
extern void *dnas_realloc_hook;
extern void *dnas_free_hook;
extern u8 dnas_transport_semaphore_option[];
extern DnasTrustAnchor dnas_trust_anchors[];

/* dnas_transport_init: Create the resolver semaphore and save the worker thread ID. If SSL is
 * enabled, install the arena callbacks and decode six trusted names. Return zero or a negative
 * setup error. */
s32 dnas_transport_init(void) {
    s32 ret;
    s32 semaphore;
    u32 i;
    u8 *cursor;
    u8 *der;

    ret = -0x271;
    dnas_connected = 0;
    semaphore = dnas_create_semaphore(0, 1, dnas_transport_semaphore_option);
    dnas_resolver_gate = semaphore;
    if (semaphore < 0) {
        goto out;
    }
    /* The level 39 copy at 0x518860 is a shared stub that returns zero. */
    ret = func_L39_00518860(mp_get_thread_id());
    if (ret < 0) {
        ret = -0x271;
        goto out;
    }
    if (dnas_ssl_enabled != 0) {
        dnas_malloc_hook = _sce_dnas_malloc;
        dnas_realloc_hook = _sce_dnas_realloc;
        dnas_free_hook = _sce_dnas_free;
        CRYPTO_set_mem_functions(_sce_dnas_malloc, _sce_dnas_realloc, _sce_dnas_free);
        ssl_startup_stub();
        ssl_library_init();
        dnas_ssl_context = ssl_ctx_new(SSLv23_client_method());
        if (dnas_ssl_context == 0) {
            ret = -0x262;
            goto out;
        }
        SSL_CTX_ctrl(dnas_ssl_context, 0x20, 0xFFFF, 0);
        ssl_ctx_set_verify(dnas_ssl_context, 5, 0);
        ssl_ctx_set_cert_verifier(dnas_ssl_context, dnas_verify_chain, 0);
        DNAS_BEGIN(func_L39_004B8208, 0, func_L39_004BD350);
        DNAS_BYTES(der,
            0x30, 0x81, 0xA9, 0x31, 0x0B, 0x30, 0x09, 0x06, 0x03, 0x55, 0x04, 0x06, 0x13, 0x02, 0x4A, 0x50,
            0x31, 0x0E, 0x30, 0x0C, 0x06, 0x03, 0x55, 0x04, 0x08, 0x13, 0x05, 0x54, 0x6F, 0x6B, 0x79, 0x6F,
            0x31, 0x13, 0x30, 0x11, 0x06, 0x03, 0x55, 0x04, 0x07, 0x13, 0x0A, 0x3A, 0x4D, 0x69, 0x6E, 0x61,
            0x74, 0x6F, 0x2D, 0x6B, 0x75, 0x31, 0x29, 0x30, 0x27, 0x06, 0x03, 0x55, 0x04, 0x0A, 0x13, 0x20,
            0x53, 0x6F, 0x6E, 0x79, 0x20, 0x43, 0x6F, 0x6D, 0x70, 0x75, 0x74, 0x65, 0x72, 0x20, 0x45, 0x6E,
            0x74, 0x65, 0x72, 0x74, 0x61, 0x69, 0x6E, 0x6D, 0x65, 0x6E, 0x74, 0x20, 0x49, 0x6E, 0x63, 0x2E,
            0x31, 0x0D, 0x30, 0x0B, 0x06, 0x03, 0x55, 0x04, 0x0B, 0x13, 0x04, 0x44, 0x4E, 0x41, 0x53, 0x31,
            0x10, 0x30, 0x0E, 0x06, 0x03, 0x55, 0x04, 0x03, 0x13, 0x07, 0x44, 0x4E, 0x41, 0x53, 0x20, 0x43,
            0x41, 0x31, 0x29, 0x30, 0x27, 0x06, 0x09, 0x2A, 0x86, 0x48, 0x86, 0xF7, 0x0D, 0x01, 0x09, 0x01,
            0x16, 0x1A, 0x73, 0x79, 0x73, 0x74, 0x65, 0x6D, 0x32, 0x40, 0x72, 0x64, 0x2E, 0x73, 0x63, 0x65,
            0x69, 0x2E, 0x73, 0x6F, 0x6E, 0x79, 0x2E, 0x63, 0x6F, 0x2E, 0x6A, 0x70
        );
        dnas_trust_anchors[0].name = der;
        DNAS_BYTES(der,
            0x30, 0x4C, 0x31, 0x0B, 0x30, 0x09, 0x06, 0x03, 0x55, 0x04, 0x06, 0x13, 0x02, 0x41, 0x55, 0x31,
            0x1A, 0x30, 0x18, 0x06, 0x03, 0x55, 0x04, 0x0A, 0x13, 0x11, 0x54, 0x45, 0x53, 0x54, 0x20, 0x4F,
            0x52, 0x47, 0x41, 0x4E, 0x49, 0x5A, 0x41, 0x54, 0x49, 0x4F, 0x4E, 0x31, 0x21, 0x30, 0x1F, 0x06,
            0x03, 0x55, 0x04, 0x03, 0x13, 0x18, 0x52, 0x4F, 0x4F, 0x54, 0x20, 0x54, 0x45, 0x53, 0x54, 0x20,
            0x43, 0x45, 0x52, 0x54, 0x20, 0x28, 0x72, 0x6F, 0x6F, 0x74, 0x35, 0x31, 0x32, 0x29
        );
        dnas_trust_anchors[1].name = der;
        DNAS_BYTES(der,
            0x30, 0x5F, 0x31, 0x0B, 0x30, 0x09, 0x06, 0x03, 0x55, 0x04, 0x06, 0x13, 0x02, 0x55, 0x53, 0x31,
            0x17, 0x30, 0x15, 0x06, 0x03, 0x55, 0x04, 0x0A, 0x13, 0x0E, 0x56, 0x65, 0x72, 0x69, 0x53, 0x69,
            0x67, 0x6E, 0x2C, 0x20, 0x49, 0x6E, 0x63, 0x2E, 0x31, 0x37, 0x30, 0x35, 0x06, 0x03, 0x55, 0x04,
            0x0B, 0x13, 0x2E, 0x43, 0x6C, 0x61, 0x73, 0x73, 0x20, 0x31, 0x20, 0x50, 0x75, 0x62, 0x6C, 0x69,
            0x63, 0x20, 0x50, 0x72, 0x69, 0x6D, 0x61, 0x72, 0x79, 0x20, 0x43, 0x65, 0x72, 0x74, 0x69, 0x66,
            0x69, 0x63, 0x61, 0x74, 0x69, 0x6F, 0x6E, 0x20, 0x41, 0x75, 0x74, 0x68, 0x6F, 0x72, 0x69, 0x74,
            0x79
        );
        dnas_trust_anchors[2].name = der;
        DNAS_BYTES(der,
            0x30, 0x5F, 0x31, 0x0B, 0x30, 0x09, 0x06, 0x03, 0x55, 0x04, 0x06, 0x13, 0x02, 0x55, 0x53, 0x31,
            0x17, 0x30, 0x15, 0x06, 0x03, 0x55, 0x04, 0x0A, 0x13, 0x0E, 0x56, 0x65, 0x72, 0x69, 0x53, 0x69,
            0x67, 0x6E, 0x2C, 0x20, 0x49, 0x6E, 0x63, 0x2E, 0x31, 0x37, 0x30, 0x35, 0x06, 0x03, 0x55, 0x04,
            0x0B, 0x13, 0x2E, 0x43, 0x6C, 0x61, 0x73, 0x73, 0x20, 0x32, 0x20, 0x50, 0x75, 0x62, 0x6C, 0x69,
            0x63, 0x20, 0x50, 0x72, 0x69, 0x6D, 0x61, 0x72, 0x79, 0x20, 0x43, 0x65, 0x72, 0x74, 0x69, 0x66,
            0x69, 0x63, 0x61, 0x74, 0x69, 0x6F, 0x6E, 0x20, 0x41, 0x75, 0x74, 0x68, 0x6F, 0x72, 0x69, 0x74,
            0x79
        );
        dnas_trust_anchors[3].name = der;
        DNAS_BYTES(der,
            0x30, 0x5F, 0x31, 0x0B, 0x30, 0x09, 0x06, 0x03, 0x55, 0x04, 0x06, 0x13, 0x02, 0x55, 0x53, 0x31,
            0x17, 0x30, 0x15, 0x06, 0x03, 0x55, 0x04, 0x0A, 0x13, 0x0E, 0x56, 0x65, 0x72, 0x69, 0x53, 0x69,
            0x67, 0x6E, 0x2C, 0x20, 0x49, 0x6E, 0x63, 0x2E, 0x31, 0x37, 0x30, 0x35, 0x06, 0x03, 0x55, 0x04,
            0x0B, 0x13, 0x2E, 0x43, 0x6C, 0x61, 0x73, 0x73, 0x20, 0x33, 0x20, 0x50, 0x75, 0x62, 0x6C, 0x69,
            0x63, 0x20, 0x50, 0x72, 0x69, 0x6D, 0x61, 0x72, 0x79, 0x20, 0x43, 0x65, 0x72, 0x74, 0x69, 0x66,
            0x69, 0x63, 0x61, 0x74, 0x69, 0x6F, 0x6E, 0x20, 0x41, 0x75, 0x74, 0x68, 0x6F, 0x72, 0x69, 0x74,
            0x79
        );
        dnas_trust_anchors[4].name = der;
        DNAS_BYTES(der,
            0x30, 0x5F, 0x31, 0x0B, 0x30, 0x09, 0x06, 0x03, 0x55, 0x04, 0x06, 0x13, 0x02, 0x55, 0x53, 0x31,
            0x20, 0x30, 0x1E, 0x06, 0x03, 0x55, 0x04, 0x0A, 0x13, 0x17, 0x52, 0x53, 0x41, 0x20, 0x44, 0x61,
            0x74, 0x61, 0x20, 0x53, 0x65, 0x63, 0x75, 0x72, 0x69, 0x74, 0x79, 0x2C, 0x20, 0x49, 0x6E, 0x63,
            0x2E, 0x31, 0x2E, 0x30, 0x2C, 0x06, 0x03, 0x55, 0x04, 0x0B, 0x13, 0x25, 0x53, 0x65, 0x63, 0x75,
            0x72, 0x65, 0x20, 0x53, 0x65, 0x72, 0x76, 0x65, 0x72, 0x20, 0x43, 0x65, 0x72, 0x74, 0x69, 0x66,
            0x69, 0x63, 0x61, 0x74, 0x69, 0x6F, 0x6E, 0x20, 0x41, 0x75, 0x74, 0x68, 0x6F, 0x72, 0x69, 0x74,
            0x79
        );
        dnas_trust_anchors[5].name = der;
        for (i = 0; i < 6; i++) {
            cursor = dnas_trust_anchors[i].name;
            dnas_trust_anchors[i].x509 = ssl_dispatch_name_decode(0, &cursor, dnas_trust_anchors[i].name_len);
            if (dnas_trust_anchors[i].x509 == 0) {
                ret = -0x262;
                goto out;
            }
        }
        DNAS_END(func_L39_004B8208, 0, func_L39_004BD350);
    }
    dnas_network_thread = mp_get_thread_id();
out:
    return ret;
}
/* localdecomp:end func_L39_004B8208 */

/* localdecomp:start func_L39_004B87B0 */
typedef struct {
    u8 sin_len;
    u8 sin_family;
    u16 sin_port;
    u8 sin_addr[4];
    u8 sin_zero[8];
} DnasSocketAddress;

typedef struct {
    char *h_name;
    char **h_aliases;
    s32 h_addrtype;
    u32 h_length;
    char **h_addr_list;
} DnasHostEntry;

extern s32 dnas_socket;
extern s32 dnas_resolver_gate;
extern void mp_poll_sema(s32);
extern u16 byte_swap_u16_wrapper(u16);
extern s32 func_L01_004127E8(char *, void *);
extern DnasHostEntry *func_L01_004127C0(char *);
extern s32 *put_draw_buffer_large_thunk(void);
extern s32 dnas_resolver_error(s32);
extern s32 *func_L01_003E4008(void);
extern s32 dnas_socket_error(s32);
extern s32 func_L01_00422FE0(s32, s32);
extern s32 func_L01_00423000(s32, s32, s32);
extern s32 font_textures_upload_thunk(s32, void *, s32);

/* bzero_004B87B0: Zero n bytes starting at p. */
static __inline__ void bzero_004B87B0(void *p, u32 n) {
    u8 *c = p;
    u32 k;
    for (k = 0; k < n; k++) {
        c[k] = 0;
    }
}

/* bcopy_004B87B0: Copy n bytes from the source to the destination. */
static __inline__ void bcopy_004B87B0(void *src, void *dst, u32 n) {
    u8 *s = src;
    u8 *d = dst;
    u32 k;
    for (k = 0; k < n; k++) {
        d[k] = s[k];
    }
}

/* dnas_tcp_connect: Connect to host on port, trying resolved IPv4 addresses in order. Return
 * zero with a live socket or a negative DNAS error. */
s32 dnas_tcp_connect(char *host, u16 port) {
    DnasSocketAddress address;
    DnasHostEntry *entry;
    s32 numeric;
    s32 address_index;
    s32 ret;
    s32 stop;

    entry = 0;
    stop = 0;
    bzero_004B87B0(&address, 16);
    address.sin_family = 2;
    address.sin_port = byte_swap_u16_wrapper(port);
    numeric = func_L01_004127E8(host, address.sin_addr);
    address_index = 0;
    if (!numeric) {
        mp_signal_sema(dnas_resolver_gate);
        entry = func_L01_004127C0(host);
        mp_poll_sema(dnas_resolver_gate);
        if (entry == 0) {
            ret = dnas_resolver_error(*put_draw_buffer_large_thunk());
            goto out;
        }
        if (entry->h_length > 4) {
            ret = -0x267;
            goto out;
        }
        bcopy_004B87B0(entry->h_addr_list[0], address.sin_addr, 4);
        address_index = 0;
    }
    for (;;) {
        dnas_socket = -1;
        dnas_socket = func_L01_00423000(2, 1, 0);
        if (dnas_socket < 0) {
            goto fail;
        }
        if (font_textures_upload_thunk(dnas_socket, &address, 16) == 0) {
            break;
        }
        if (dnas_socket_error(*func_L01_003E4008()) == -0x259 || numeric != 0 || entry->h_addr_list[++address_index] == 0) {
            stop = 1;
            break;
        }
        func_L01_00422FE0(dnas_socket, 0);
        bzero_004B87B0(&address, 16);
        address.sin_family = 2;
        address.sin_port = byte_swap_u16_wrapper(port);
        bcopy_004B87B0(entry->h_addr_list[address_index], address.sin_addr, 4);
    }
    if (stop <= 0) {
        return 0;
    }
fail:
    ret = dnas_socket_error(*func_L01_003E4008());
out:
    if (dnas_socket >= 0) {
        func_L01_00422FE0(dnas_socket, 0);
        dnas_socket = -1;
    }
    return ret;
}
/* localdecomp:end func_L39_004B87B0 */

/* localdecomp:start func_L39_004B8A30 */
/* Connects to the DNAS server: through the proxy (a CONNECT request built inside DNAS block 0) or
 * straight to the host, then the SSL handshake loop. The connection record `dnas_session` is read
 * through this view (`dnas_arm_timeout` declares the same global as S_004B80D8). The switch lists
 * SSL_get_error's codes 0-7, which gives retail's jump table. */
typedef struct {
    u8 pad0[0x204];
    char host[0x200];
    s32 proxy;
    u16 port;
} DnasTransportConnectView;

/* the first library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_block_driver(s32, s32, s32, u32);
extern void mp_strncpy(void *, void *, s32);
extern void mp_strncat(void *, void *, s32);
extern s32 debug_snprintf(char *, s32, char *, ...);
extern s32 mp_strlen(char *);
extern long hud_gauges_stop(s32, u8 *, s32, s32);
extern s32 dnas_read_proxy_response(s32);
extern s32 SSL_CTX_ctrl(void *, s32, s32, s32);
extern void *ssl_connection_new(void *);
extern void ssl_set_info_callback(void *, void *);
extern void ssl_set_message_callback(void *, void *, s32);
extern void ssl_set_connect_state(void *);
extern void *bio_wrap_socket(s32, s32);
extern void bio_install_callback(void *, void *);
extern void SSL_set_bio(void *, void *, void *);
extern s32 ssl_do_handshake(void *);
extern s32 SSL_get_error(void *, s32);
extern s32 *func_L01_003E4008(void);
extern s32 dnas_socket_error(s32);
extern s32 dnas_transport_close(void);
extern s32 dnas_random(void);
extern void dnas_trace_handshake(void *);
extern s32 dnas_trace_alert();
extern long dnas_capture_bio(void *, s32, u8 *, s32, long, long);
extern s32 dnas_connected;
extern s32 dnas_socket;
extern s32 dnas_ssl_enabled;
extern void *dnas_ssl_context;
extern void *dnas_ssl_connection;
extern char dnas_remote_host[];
extern u16 dnas_remote_port;
extern char dnas_connect_request[];
extern char dnas_proxy_request_format[];

/* wipe_004B8A30: Overwrite the temporary buffer with pseudorandom bytes. */
static __inline__ void wipe_004B8A30(u8 *buf, u32 n) {
    u32 i;

    for (i = 0; i < n; i++) {
        buf[i] = (u32)(((f32)dnas_random() / 2147483520.0f) * 256.0f);
    }
}

/* dnas_transport_connect: Connect to the configured server, tunnelling through the proxy if
 * enabled. Complete the optional SSL handshake. Return zero or a negative error. */
s32 dnas_transport_connect(void) {
    char method[9];
    char suffix[0x12];
    char *text;
    s32 alarm_id;
    s32 ret;
    s32 done;
    void *bio;
    s32 http_status;
    char *request;

    done = 0;
    if (dnas_connected != 0) {
        return -1;
    }
    alarm_id = dnas_arm_timeout();
    if (((DnasTransportConnectView *)&dnas_session)->proxy != 0) {
        ret = dnas_tcp_connect(((DnasTransportConnectView *)&dnas_session)->host, ((DnasTransportConnectView *)&dnas_session)->port);
        if (ret < 0) {
            if (alarm_id >= 0) {
                dnas_cancel_timeout();
            }
            return ret;
        }
        DNAS_BEGIN(func_L39_004B8A30, 0, func_L39_004BD350);
        text = DNAS_STRING("CONNECT ");
        mp_strncpy(method, text, 9);
        text = DNAS_STRING(":443 HTTP/1.0");
        mp_strncpy(suffix, text, 0x12);
        text = DNAS_STRING("\r\n");
        mp_strncat(suffix, text, 0x12);
        mp_strncat(suffix, text, 0x12);
        DNAS_END(func_L39_004B8A30, 0, func_L39_004BD350);
        debug_snprintf(dnas_connect_request, 0x21A, dnas_proxy_request_format, method, dnas_remote_host, suffix);
        wipe_004B8A30(method, sizeof(method));
        wipe_004B8A30(suffix, sizeof(suffix));
        request = dnas_connect_request;
        if (hud_gauges_stop(dnas_socket, (u8 *)request, mp_strlen(request), 0) < 0) {
            wipe_004B8A30(request, 0x21A);
            goto err;
        }
        wipe_004B8A30(request, 0x21A);
        http_status = dnas_read_proxy_response(dnas_socket);
        /* The proxy must acknowledge CONNECT before SSL starts. */
        if (http_status != 200) {
            if (http_status > 0) {
                ret = -0x25A;
            } else {
                ret = http_status;
            }
            goto fail;
        }
    } else {
        text = dnas_remote_host;
        ret = dnas_tcp_connect(text, dnas_remote_port);
        if (ret < 0) {
            if (alarm_id >= 0) {
                dnas_cancel_timeout();
            }
            return ret;
        }
    }
    dnas_connected = 1;
    if (dnas_ssl_enabled != 0) {
        ret = -0x262;
        SSL_CTX_ctrl(dnas_ssl_context, 0x20, 0x40000, 0);
        dnas_ssl_connection = ssl_connection_new(dnas_ssl_context);
        if (dnas_ssl_connection == 0) {
            goto fail;
        }
        ssl_set_info_callback(dnas_ssl_connection, dnas_trace_handshake);
        ssl_set_message_callback(dnas_ssl_connection, dnas_trace_alert, 0);
        ssl_set_connect_state(dnas_ssl_connection);
        bio = bio_wrap_socket(dnas_socket, 0);
        if (bio == 0) {
            goto fail;
        }
        bio_install_callback(bio, dnas_capture_bio);
        SSL_set_bio(dnas_ssl_connection, bio, bio);
        do {
            switch (SSL_get_error(dnas_ssl_connection, ssl_do_handshake(dnas_ssl_connection))) {
            case 0:
                done = 1;
                break;
            case 6:
                break;
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 7:
            default:
                if (*func_L01_003E4008() == 0x71) {
                    goto err;
                }
                ret = -0x262;
                goto fail;
            }
        } while (!done);
    }
    if (alarm_id >= 0) {
        dnas_cancel_timeout();
    }
    return 0;
err:
    ret = dnas_socket_error(*func_L01_003E4008());
fail:
    if (alarm_id > 0) {
        dnas_cancel_timeout();
    }
    dnas_transport_close();
    return ret;
}
/* localdecomp:end func_L39_004B8A30 */

/* localdecomp:start func_L39_004B9078 */
extern s32 dnas_arm_timeout(void);
extern s32 dnas_cancel_timeout(void);
extern s32 SSL_write(void *, u8 *, s32);
extern long hud_gauges_stop(s32, u8 *, s32, s32);
extern s32 dnas_ssl_enabled;
extern void *dnas_ssl_connection;

/* write len bytes of buf to the connection (SSL_write on a secure one, send otherwise) */
/* dnas_transport_write: Send len bytes from buf through SSL or the raw socket. Return the write
 * count or a negative DNAS error. */
s32 dnas_transport_write(u8 *buf, s32 len) {
    s32 alarm_id;
    s32 written;

    alarm_id = dnas_arm_timeout();
    if (dnas_ssl_enabled != 0) {
        written = SSL_write(dnas_ssl_connection, buf, len);
        if (written < 0) {
            if (*func_L01_003E4008() == 0x71) {
                written = dnas_socket_error(*func_L01_003E4008());
            } else {
                written = -0x262;
            }
        }
    } else {
        written = hud_gauges_stop(dnas_socket, buf, len, 0);
        if (written < 0) {
            written = dnas_socket_error(*func_L01_003E4008());
        }
    }
    if (alarm_id >= 0) {
        dnas_cancel_timeout();
    }
    return written;
}
/* localdecomp:end func_L39_004B9078 */
