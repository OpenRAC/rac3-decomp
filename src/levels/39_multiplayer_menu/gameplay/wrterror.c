#include "common.h"
#include "dnas.h"

/* the first library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void func_L39_004BD350(s32, s32, s32, u32);

/* localdecomp:start func_L39_004B5950 */
/* wrterror() of phkmalloc (FreeBSD's malloc), Sony's DNAS allocator: empty in this build. Retail's
 * object starts here: ee-gcc 2.96 marks a function it has compiled TREE_NOTHROW, and the delay slots
 * of func_L39_004B6108's calls are retail's only when wrterror and wrtwarning are compiled before
 * it in the same unit. */
/* wrterror: Accept the allocator error message. This build leaves the reporting hook empty. */
void func_L39_004B5950(char *message) {
}
/* localdecomp:end func_L39_004B5950 */

/* localdecomp:start func_L39_004B5958 */
/* wrtwarning() of phkmalloc, empty in this build */
/* wrtwarning: Accept a heap warning message without printing it in this build. */
void func_L39_004B5958(char *message) {
}
/* localdecomp:end func_L39_004B5958 */

/* localdecomp:start func_L39_004B5960 */
extern u32 D_L39_003E4384[];
extern u32 D_L39_003E4388[];
extern u32 D_L39_003E4390[];
extern u32 D_L39_003E43A0[];
extern u32 D_L39_003E43A4[];
extern u32 D_L39_003E43A8[];
extern u32 D_L39_003E43B0[];

/* map_pages: Advance the arena by pages and update the last directory index. Return the old
 * break or zero on exhaustion. */
u32 func_L39_004B5960(u32 pages) {
    u32 old_break = D_L39_003E4388[0];
    u32 next_break = old_break + (pages << D_L39_003E4390[0]);
    u32 page_count;

    if (next_break > D_L39_003E4384[0]) {
        return 0;
    }
    D_L39_003E4388[0] = next_break;
    page_count = ((next_break + D_L39_003E43A0[0]) >> D_L39_003E4390[0]) - D_L39_003E43A4[0];
    D_L39_003E43A8[0] = page_count - 1;
    return page_count < D_L39_003E43B0[0] ? old_break : 0;
}
/* localdecomp:end func_L39_004B5960 */

/* localdecomp:start func_L39_004B59D8 */
typedef struct FreeRun_004B59D8 {
    struct FreeRun_004B59D8 *next;
    struct FreeRun_004B59D8 *prev;
    u32 addr;
    u32 pad;
    u32 size;
} FreeRun_004B59D8;

extern u32 D_L39_003E4394;
extern FreeRun_004B59D8 *D_L39_003E43B8;
extern s32 *D_L39_003E43AC;
extern s32 D_L39_003E43E4;
extern u32 D_L39_003E4400;
extern u32 D_L39_003E4404;
extern u32 D_L39_003E4408;
extern u32 D_L39_003E438C;
extern u32 D_L39_003E43FC;
extern FreeRun_004B59D8 *D_L39_003E43E8;
extern void func_0011D534(void *, s32, s32);
extern void func_L39_004B6808(FreeRun_004B59D8 *);

/* malloc_pages: Round size up to pages and claim a free run or extend the arena. Return the run
 * address or zero. */
u32 func_L39_004B59D8(u32 size)
{
    FreeRun_004B59D8 *node;
    FreeRun_004B59D8 *remainder;
    u32 ptr;
    u32 i;
    s32 page_index;

    size = (size + D_L39_003E4394) & ~D_L39_003E4394;
    ptr = 0;
    remainder = 0;
    for (node = D_L39_003E43B8; node != 0; node = node->next) {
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
    size >>= D_L39_003E4390[0];
    if (ptr == 0) {
        ptr = func_L39_004B5960(size);
    }
    if (ptr != 0) {
        page_index = ((ptr + D_L39_003E43A0[0]) >> D_L39_003E4390[0]) - D_L39_003E43A4[0];
        /* Directory entries mark the run head with 2 and continuation pages with 3. */
        D_L39_003E43AC[page_index] = 2;
        for (i = 1; i < size; i++) {
            D_L39_003E43AC[page_index + i] = 3;
        }
        if (D_L39_003E43E4 != 0) {
            func_0011D534((void *)ptr, 0xD0, size << D_L39_003E4390[0]);
        }
        D_L39_003E4400 += size;
        if (D_L39_003E4408 < D_L39_003E4400) {
            D_L39_003E4408 = D_L39_003E4400;
            D_L39_003E4404 = D_L39_003E4408 * D_L39_003E438C;
        }
        D_L39_003E43FC += size * D_L39_003E438C;
    }
    if (remainder != 0) {
        if (D_L39_003E43E8 == 0) {
            D_L39_003E43E8 = remainder;
        } else {
            func_L39_004B6808(remainder);
        }
    }
    return ptr;
}
/* localdecomp:end func_L39_004B59D8 */

/* localdecomp:start func_L39_004B5BE8 */
typedef struct ChunkPage_004B5BE8 {
    struct ChunkPage_004B5BE8 *next;
    u32 base;
    u32 size : 16;
    u32 shift : 16;
    u32 free : 16;
    u32 total : 16;
    u32 bitmap[1];
} ChunkPage_004B5BE8;

extern void *func_L39_004B5F68_004B5BE8(u32);

/* grow_004B5BE8: Split a page into chunks of 1 << shift bytes. Return zero if the page or its
 * bitmap cannot be allocated. */
static inline s32 grow_004B5BE8(s32 shift)
{
    ChunkPage_004B5BE8 *p;
    u32 page;
    s32 hdr;
    s32 i;
    s32 cnt;

    page = func_L39_004B59D8(D_L39_003E438C);
    if (page == 0) {
        return 0;
    }
    D_L39_003E43FC -= D_L39_003E438C;
    hdr = ((((D_L39_003E438C >> shift) + 31) >> 5) << 2) + 16;
    if ((1 << shift) <= hdr + hdr) {
        p = (ChunkPage_004B5BE8 *)page;
    } else {
        p = func_L39_004B5F68_004B5BE8(hdr);
        if (p == 0) {
            func_L39_004B6808((FreeRun_004B59D8 *)page);
            return 0;
        }
    }
    p->shift = shift;
    p->size = 1 << shift;
    i = 0;
    p->total = p->free = D_L39_003E438C >> shift;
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
    ((ChunkPage_004B5BE8 **)D_L39_003E43AC)[((page + D_L39_003E43A0[0]) >> D_L39_003E4390[0]) - D_L39_003E43A4[0]] = p;
    *(ChunkPage_004B5BE8 **)p = ((ChunkPage_004B5BE8 **)D_L39_003E43AC)[shift];
    ((ChunkPage_004B5BE8 **)D_L39_003E43AC)[shift] = p;
    return 1;
}

/* malloc_bytes: Find a free chunk in the size class for size bytes. Return its address or null
 * if the class cannot grow. */
void *func_L39_004B5BE8(u32 size)
{
    ChunkPage_004B5BE8 *page;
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
    if (((ChunkPage_004B5BE8 **)D_L39_003E43AC)[shift] == 0 && !grow_004B5BE8(shift)) {
        return 0;
    }
    page = ((ChunkPage_004B5BE8 **)D_L39_003E43AC)[shift];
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
        ((ChunkPage_004B5BE8 **)D_L39_003E43AC)[shift] = page->next;
        page->next = 0;
    }
    offset += (bitmap_word - page->bitmap) * 32;
    offset <<= page->shift;
    if (D_L39_003E43E4 != 0) {
        func_0011D534((void *)(page->base + offset), 0xD0, page->size);
    }
    D_L39_003E43FC += page->size;
    return (void *)(((u32 *)page)[1] + offset);
}
/* localdecomp:end func_L39_004B5BE8 */

/* localdecomp:start func_L39_004B5F68 */
extern s32 D_L39_003E43D0;
extern s32 D_L39_003E43CC;
extern s32 D_L39_003E43E0;
extern void *func_L39_004B5BE8_004B5F68(u32);
extern void func_L39_004B5950(char *);

/* imalloc: Allocate size bytes as a chunk up to half a page or a page run above that. Return
 * null on failure. */
void *func_L39_004B5F68(u32 size) {
    void *allocation;

    if (D_L39_003E43D0 != 0) {
        for (;;) {
        }
    }
    if (size + D_L39_003E438C < size) {
        allocation = 0;
    } else if (size <= D_L39_003E438C >> 1) {
        allocation = func_L39_004B5BE8_004B5F68(size);
    } else {
        allocation = (void *)func_L39_004B59D8(size);
    }
    if (D_L39_003E43CC != 0 && allocation == 0) {
        DNAS_BEGIN(func_L39_004B5F68, 0, func_L39_004BD350);
        func_L39_004B5950(DNAS_STRING("allocation failed."));
        DNAS_END_ONCE(func_L39_004B5F68, 0);
    }
    if (D_L39_003E43E0 != 0 && allocation != 0) {
        func_0011D534(allocation, 0, size);
    }
    return allocation;
}
/* localdecomp:end func_L39_004B5F68 */

/* localdecomp:start func_L39_004B6108 */
/* irealloc() of phkmalloc (FreeBSD's malloc), as Sony's DNAS allocator has it */
extern u32 D_L39_003E43A8[];
extern s32 D_L39_003E43D4;
extern void func_0011D380(void *, void *, u32);
extern void func_L39_004B5958(char *);

/* irealloc: Resize ptr to size bytes, copying the retained data if it moves. Return the
 * resulting address or null on failure. */
void *func_L39_004B6108(void *ptr, u32 size) {
    void *replacement;
    u32 old_size;
    u32 index;
    s32 *mp;
    u32 i;

    if (D_L39_003E43D0 != 0) {
        for (;;) {
        }
    }
    index = (((u32)ptr + D_L39_003E43A0[0]) >> D_L39_003E4390[0]) - D_L39_003E43A4[0];
    DNAS_BEGIN(func_L39_004B6108, 0, func_L39_004BD350);
    if (index < D_L39_003E4390[0]) {
        func_L39_004B5958(DNAS_STRING("junk pointer, too low to make sense."));
        return 0;
    }
    if (index > D_L39_003E43A8[0]) {
        func_L39_004B5958(DNAS_STRING("junk pointer, too high to make sense."));
        return 0;
    }
    DNAS_END_ONCE(func_L39_004B6108, 0);
    mp = &D_L39_003E43AC[index];
    if (*mp == 2) {
        if (((u32)ptr + D_L39_003E43A0[0]) & D_L39_003E4394) {
            DNAS_BEGIN(func_L39_004B6108, 1, func_L39_004BD350);
            func_L39_004B5958(DNAS_STRING("modified (page-) pointer."));
            DNAS_END_ONCE(func_L39_004B6108, 1);
            return 0;
        }
        for (old_size = D_L39_003E438C, mp++; *mp == 3; mp++) {
            old_size += D_L39_003E438C;
        }
        if (!D_L39_003E43D4 && size <= old_size && size > old_size - D_L39_003E438C) {
            return ptr;
        }
    } else if ((u32)*mp >= 4) {
        ChunkPage_004B5BE8 *info = (ChunkPage_004B5BE8 *)*mp;
        if (((u32)ptr + D_L39_003E43A0[0]) & (info->size - 1)) {
            DNAS_BEGIN(func_L39_004B6108, 2, func_L39_004BD350);
            func_L39_004B5958(DNAS_STRING("modified (page-) pointer."));
            DNAS_END_ONCE(func_L39_004B6108, 2);
            return 0;
        }
        i = (((u32)ptr + D_L39_003E43A0[0]) & D_L39_003E4394) >> info->shift;
        if (info->bitmap[i / 32] & (1 << (i % 32))) {
            DNAS_BEGIN(func_L39_004B6108, 3, func_L39_004BD350);
            func_L39_004B5958(DNAS_STRING("chunk is already free."));
            DNAS_END_ONCE(func_L39_004B6108, 3);
            return 0;
        }
        old_size = info->size;
        if (!D_L39_003E43D4 && size < old_size && (size > old_size / 2 || old_size == 16)) {
            return ptr;
        }
    } else {
        DNAS_BEGIN(func_L39_004B6108, 4, func_L39_004BD350);
        func_L39_004B5958(DNAS_STRING("pointer to wrong page."));
        DNAS_END_ONCE(func_L39_004B6108, 4);
        return 0;
    }
    replacement = func_L39_004B5F68(size);
    if (replacement) {
        if (!size || !old_size)
            ;
        else if (old_size < size)
            func_0011D380(replacement, ptr, old_size);
        else
            func_0011D380(replacement, ptr, size);
        func_L39_004B6808((FreeRun_004B59D8 *)ptr);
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
extern s32 D_L39_004646F0;
/* phkmalloc's struct pgfree, the free list's page runs (S_004B59D8 with its own types) */
typedef struct Pgfree_004B6808 {
    struct Pgfree_004B6808 *next;
    struct Pgfree_004B6808 *prev;
    void *page;
    void *end;
    u32 size;
} Pgfree_004B6808;
extern Pgfree_004B6808 *D_L39_003E43E8_004B6808;   /* px */
extern Pgfree_004B6808 *D_L39_003E43B8_004B6808;   /* free_list.next */

/* free_pages_004B6808: Return the run at ptr to the free list and merge adjacent runs. Index
 * locates its first page in the directory. */
static __inline__ void free_pages_004B6808(FreeRun_004B59D8 *ptr, u32 index, ChunkPage_004B5BE8 *info)
{
    u32 i;
    u32 l;
    void *tail;
    Pgfree_004B6808 *pf;
    Pgfree_004B6808 *pt;

    pt = 0;
    if ((u32)info == 1) {
        DNAS_BEGIN(func_L39_004B6808, 1, func_L39_004BD350);
        func_L39_004B5958(DNAS_STRING("page is already free."));
        DNAS_END_ONCE(func_L39_004B6808, 1);
        return;
    }
    if ((u32)info != 2) {
        DNAS_BEGIN(func_L39_004B6808, 2, func_L39_004BD350);
        func_L39_004B5958(DNAS_STRING("pointer to wrong page."));
        DNAS_END_ONCE(func_L39_004B6808, 2);
        return;
    }
    if (((u32)ptr + D_L39_003E43A0[0]) & D_L39_003E4394) {
        DNAS_BEGIN(func_L39_004B6808, 3, func_L39_004BD350);
        func_L39_004B5958(DNAS_STRING("modified (page-) pointer."));
        DNAS_END_ONCE(func_L39_004B6808, 3);
        return;
    }
    D_L39_003E43AC[index] = 1;
    for (i = 1; D_L39_003E43AC[index + i] == 3; i++) {
        D_L39_003E43AC[index + i] = 1;
    }
    D_L39_003E4400 -= i;
    D_L39_003E43FC -= i * D_L39_003E438C;
    l = i << D_L39_003E4390[0];
    if (D_L39_003E43E4) {
        func_0011D534(ptr, 0xD0, l);
    }
    tail = (u8 *)ptr + l;
    if (!D_L39_003E43E8_004B6808) {
        D_L39_003E43E8_004B6808 = func_L39_004B5F68(sizeof *pt);
    }
    D_L39_003E43E8_004B6808->page = ptr;
    D_L39_003E43E8_004B6808->end = tail;
    D_L39_003E43E8_004B6808->size = l;
    if (!D_L39_003E43B8_004B6808) {
        D_L39_003E43E8_004B6808->next = D_L39_003E43B8_004B6808;
        D_L39_003E43E8_004B6808->prev = (Pgfree_004B6808 *)&D_L39_003E43B8_004B6808;
        D_L39_003E43B8_004B6808 = D_L39_003E43E8_004B6808;
        pf = D_L39_003E43E8_004B6808;
        D_L39_003E43E8_004B6808 = 0;
    } else {
        tail = (u8 *)ptr + l;
        for (pf = D_L39_003E43B8_004B6808; pf->end < (void *)ptr && pf->next; pf = pf->next)
            ;
        if (pf->page > tail) {
            D_L39_003E43E8_004B6808->next = pf;
            D_L39_003E43E8_004B6808->prev = pf->prev;
            pf->prev = D_L39_003E43E8_004B6808;
            D_L39_003E43E8_004B6808->prev->next = D_L39_003E43E8_004B6808;
            pf = D_L39_003E43E8_004B6808;
            D_L39_003E43E8_004B6808 = 0;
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
            D_L39_003E43E8_004B6808->next = 0;
            D_L39_003E43E8_004B6808->prev = pf;
            pf->next = D_L39_003E43E8_004B6808;
            pf = D_L39_003E43E8_004B6808;
            D_L39_003E43E8_004B6808 = 0;
        } else {
            DNAS_BEGIN(func_L39_004B6808, 4, func_L39_004BD350);
            func_L39_004B5950(DNAS_STRING("freelist is destroyed."));
            DNAS_END_ONCE(func_L39_004B6808, 4);
        }
    }
    if (pt) {
        func_L39_004B6808((FreeRun_004B59D8 *)pt);
    }
}

/* free_bytes_004B6808: Return ptr to the bitmap for its page at index. Release the page when
 * every chunk is free. */
static __inline__ void free_bytes_004B6808(FreeRun_004B59D8 *ptr, u32 index, ChunkPage_004B5BE8 *info)
{
    u32 i;
    ChunkPage_004B5BE8 **mp;
    void *vp;

    i = (((u32)ptr + D_L39_003E43A0[0]) & D_L39_003E4394) >> info->shift;
    if (((u32)ptr + D_L39_003E43A0[0]) & (info->size - 1)) {
        DNAS_BEGIN(func_L39_004B6808, 5, func_L39_004BD350);
        func_L39_004B5958(DNAS_STRING("modified (page-) pointer."));
        DNAS_END_ONCE(func_L39_004B6808, 5);
        return;
    }
    if (info->bitmap[i / 32] & (1 << (i % 32))) {
        DNAS_BEGIN(func_L39_004B6808, 6, func_L39_004BD350);
        func_L39_004B5958(DNAS_STRING("page is already free."));
        DNAS_END_ONCE(func_L39_004B6808, 6);
        return;
    }
    if (D_L39_003E43E4) {
        func_0011D534(ptr, 0xD0, info->size);
    }
    info->bitmap[i / 32] |= 1 << (i % 32);
    info->free++;
    D_L39_003E43FC -= info->size;
    mp = (ChunkPage_004B5BE8 **)D_L39_003E43AC + info->shift;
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
    D_L39_003E43AC[index] = 2;
    vp = (void *)info->base;
    if (vp != (void *)info) {
        func_L39_004B6808((FreeRun_004B59D8 *)info);
    }
    D_L39_003E43FC += D_L39_003E438C;
    func_L39_004B6808((FreeRun_004B59D8 *)vp);
}

/* dnas_heap_release: Validate ptr against the page directory and return its chunk or page run to
 * the arena. */
void func_L39_004B6808(FreeRun_004B59D8 *ptr) {
    ChunkPage_004B5BE8 *info;
    u32 index;

    if (!ptr) {
        return;
    }
    DNAS_BEGIN(func_L39_004B6808, 0, func_L39_004BD350);
    if (!D_L39_004646F0) {
        func_L39_004B5958(DNAS_STRING("malloc() has never been called."));
        return;
    }
    if (D_L39_003E43D0) {
        return;
    }
    index = (((u32)ptr + D_L39_003E43A0[0]) >> D_L39_003E4390[0]) - D_L39_003E43A4[0];
    if (index < D_L39_003E4390[0]) {
        func_L39_004B5958(DNAS_STRING("junk pointer, too low to make sense."));
        return;
    }
    if (index > D_L39_003E43A8[0]) {
        func_L39_004B5958(DNAS_STRING("junk pointer, too high to make sense."));
        return;
    }
    DNAS_END_ONCE(func_L39_004B6808, 0);
    info = (ChunkPage_004B5BE8 *)D_L39_003E43AC[index];
    if ((u32)info < 4) {
        free_pages_004B6808(ptr, index, info);
    } else {
        free_bytes_004B6808(ptr, index, info);
    }
    return;
}
/* localdecomp:end func_L39_004B6808 */

/* localdecomp:start func_L39_004B7418 */
typedef struct HeapSemaphoreParams_004B7418 {
    s32 count;
    s32 maximum;
    s32 initial;
    s32 waiters;
    s32 attributes;
    void *option;
} HeapSemaphoreParams_004B7418;

extern s32 D_L39_004646F0;
extern u32 D_L39_004646F4;
extern s32 D_L39_003E4398;
extern s32 D_L39_003E43F0;
extern s32 D_L39_003E43F4;
extern s32 D_L39_003E43F8;
extern u8 D_L39_003E4440[];
extern s32 D_L39_003E43D4;
extern u32 D_L39_003E4380;
extern u8 D_L39_00474AE0[];
extern s32 func_00126260(HeapSemaphoreParams_004B7418 *);
/* func_0011D534 is memset; the file declares it void, but it returns its first argument in $v0 */
typedef void *(*memset_004B7418)(void *, s32, s32);

/* _sce_dnas_malloc_init: Acquire a reference to the DNAS heap. Set up its page directory and
 * lock on first use. Return zero or -1 if lock creation fails. */
s32 func_L39_004B7418(void)
{
    HeapSemaphoreParams_004B7418 params;
    s32 directory_size;
    s32 semaphore;
    u32 aligned;

    if (D_L39_004646F0 != 0) {
        D_L39_004646F0++;
        return 0;
    }
    ((memset_004B7418)func_0011D534)(D_L39_003E4440, 0, 0x5E800);
    ((memset_004B7418)func_0011D534)(&D_L39_003E43B8, 0, 0x14);
    D_L39_003E43A8[0] = 0;
    D_L39_004646F4 = 0x10;
    D_L39_003E43D0 = 0;
    D_L39_003E438C = 0x1000;
    D_L39_003E4394 = 0xFFF;
    for (D_L39_003E4390[0] = 0; (1L << D_L39_003E4390[0]) != D_L39_003E438C; D_L39_003E4390[0]++) {
    }
    D_L39_003E4380 = (u32)D_L39_003E4440;
    D_L39_003E4384[0] = (u32)D_L39_003E4440 + 0x5E800;
    D_L39_003E4388[0] = (u32)D_L39_003E4440;
    if (D_L39_003E43E0 != 0) {
        D_L39_003E43E4 = 1;
    }
    if (D_L39_003E43E4 != 0) {
        D_L39_003E43D4 = 1;
    }
    D_L39_003E43AC = (s32 *)D_L39_003E4380;
    directory_size = (u32)(0x5E800 >> D_L39_003E4390[0]) / (D_L39_003E438C >> 2) + 1;
    ((memset_004B7418)func_0011D534)((void *)D_L39_003E4380, 0, directory_size * D_L39_003E438C);
    directory_size *= D_L39_003E438C;
    D_L39_003E4388[0] += directory_size;
    aligned = (D_L39_003E4388[0] + D_L39_003E4394) & ~D_L39_003E4394;
    D_L39_003E43A0[0] = aligned - D_L39_003E4388[0];
    D_L39_003E43A4[0] = (aligned >> D_L39_003E4390[0]) - D_L39_003E4390[0];
    D_L39_003E43B0[0] = (u32)directory_size >> 2;
    if (D_L39_004646F4 == 0) {
        D_L39_004646F4 = 1;
    }
    D_L39_004646F4 <<= D_L39_003E4390[0];
    D_L39_003E43E8 = func_L39_004B5F68(0x14);
    ((memset_004B7418)func_0011D534)(&params, 0, 0x18);
    params.initial = 1;
    params.maximum = 1;
    params.option = D_L39_00474AE0;
    semaphore = func_00126260(&params);
    D_L39_003E4398 = semaphore;
    if (semaphore < 0) {
        return -1;
    }
    D_L39_004646F0++;
    D_L39_003E43F0 = 0;
    D_L39_003E43F4 = 0;
    D_L39_003E43F8 = 0;
    D_L39_003E4400 = 0;
    D_L39_003E43FC = 0;
    D_L39_003E4404 = 0;
    D_L39_003E4408 = 0;
    return 0;
}
/* localdecomp:end func_L39_004B7418 */

/* localdecomp:start func_L39_004B76F8 */
extern s32 D_L39_004646F0;
extern s32 D_L39_003E4398;
void func_00126270(s32);
/* dnas_heap_shutdown: Drop one heap reference and delete the semaphore after the last user
 * leaves. */
void func_L39_004B76F8(void) {
    if (--D_L39_004646F0 == 0) {
        func_00126270(D_L39_003E4398);
    }
}
/* localdecomp:end func_L39_004B76F8 */

/* localdecomp:start func_L39_004B7748 */
extern s32 D_L39_003E4398;
extern s32 D_L39_003E43F0;
extern char *D_L39_003E43EC;
extern s32 D_L39_003E439C;
extern s32 D_L39_004646F0;
extern s32 D_L39_003E43DC;
extern s32 D_L39_003E43D8;
extern s32 func_001262A0(s32);
extern s32 func_00126280(s32);
extern void func_L39_004B5958(char *);
extern void func_L39_004B5950(char *);
extern void *func_L39_004B5F68(u32);

/* _sce_dnas_malloc: Allocate size bytes under the DNAS heap lock. Return null for failure,
 * recursion or an inactive heap. */
void *func_L39_004B7748(u32 size) {
    void *allocation;
    s32 old;
    char *name;

    DNAS_BEGIN(func_L39_004B7748, 0, func_L39_004BD350);
    func_001262A0(D_L39_003E4398);
    D_L39_003E43F0++;
    name = DNAS_STRING(" in _sce_dnas_malloc():");
    D_L39_003E43EC = name;
    old = D_L39_003E439C;
    if (++D_L39_003E439C != 1) {
        func_L39_004B5958(DNAS_STRING("recursive call."));
        D_L39_003E439C = old;
        goto fail;
    }
    if (D_L39_004646F0 == 0) {
        func_L39_004B5958(DNAS_STRING("call _sce_dnas_malloc_init() first."));
        goto fail;
    }
    DNAS_END_ONCE(func_L39_004B7748, 0);
    if (D_L39_003E43DC != 0 && size == 0) {
        allocation = 0;
    } else {
        allocation = func_L39_004B5F68(size);
    }
    D_L39_003E439C--;
    do { func_00126280(D_L39_003E4398); } while (0);
    if (allocation == 0 && (size != 0 || D_L39_003E43DC == 0) && D_L39_003E43D8 != 0) {
        DNAS_BEGIN(func_L39_004B7748, 1, func_L39_004BD350);
        func_L39_004B5950(DNAS_STRING("out of memory."));
        DNAS_END_ONCE(func_L39_004B7748, 1);
    }
    return allocation;
fail:
    do { func_00126280(D_L39_003E4398); } while (0);
    return 0;
}
/* localdecomp:end func_L39_004B7748 */

/* localdecomp:start func_L39_004B7A80 */
extern s32 D_L39_003E4398;
extern s32 D_L39_003E43F8;
extern char *D_L39_003E43EC;
extern s32 D_L39_003E439C;
extern s32 func_001262A0(s32);
extern s32 func_00126280(s32);
extern void func_L39_004B5958(char *);

/* _sce_dnas_free: Release ptr under the heap lock after checking initialization and recursion. */
void func_L39_004B7A80(FreeRun_004B59D8 *ptr) {
    s32 old;
    char *name;

    DNAS_BEGIN(func_L39_004B7A80, 0, func_L39_004BD350);
    func_001262A0(D_L39_003E4398);
    D_L39_003E43F8++;
    name = DNAS_STRING(" in _sce_dnas_free():");
    D_L39_003E43EC = name;
    old = D_L39_003E439C;
    if (++D_L39_003E439C != 1) {
        func_L39_004B5958(DNAS_STRING("recursive call."));
        D_L39_003E439C = old;
        goto out;
    }
    func_L39_004B6808(ptr);
    D_L39_003E439C--;
    DNAS_END_ONCE(func_L39_004B7A80, 0);
out:
    do { func_00126280(D_L39_003E4398); } while (0);
}
/* localdecomp:end func_L39_004B7A80 */

/* localdecomp:start func_L39_004B7C20 */
extern s32 D_L39_003E43F4;
extern void *func_L39_004B6108(void *, u32);

/* _sce_dnas_realloc: Resize ptr to size bytes under the heap lock. Return the resulting pointer
 * or null on failure or a configured zero-size free. */
void *func_L39_004B7C20(void *ptr, u32 size) {
    void *allocation;
    s32 old;
    char *name;

    DNAS_BEGIN(func_L39_004B7C20, 0, func_L39_004BD350);
    func_001262A0(D_L39_003E4398);
    D_L39_003E43F4++;
    name = DNAS_STRING(" in _sce_dnas_realloc():");
    D_L39_003E43EC = name;
    old = D_L39_003E439C;
    if (++D_L39_003E439C != 1) {
        func_L39_004B5958(DNAS_STRING("recursive call."));
        D_L39_003E439C = old;
        goto fail;
    }
    if (ptr != 0 && D_L39_004646F0 == 0) {
        func_L39_004B5958(DNAS_STRING("malloc() has never been called."));
        ptr = 0;
    }
    if (D_L39_004646F0 == 0) {
        func_L39_004B5958(DNAS_STRING("call _sce_dnas_malloc_init() first."));
        goto fail;
    }
    DNAS_END_ONCE(func_L39_004B7C20, 0);
    if (D_L39_003E43DC != 0 && size == 0) {
        func_L39_004B6808(ptr);
        allocation = 0;
    } else if (ptr == 0) {
        allocation = func_L39_004B5F68(size);
    } else {
        allocation = func_L39_004B6108(ptr, size);
    }
    D_L39_003E439C--;
    do { func_00126280(D_L39_003E4398); } while (0);
    if (allocation == 0 && (size != 0 || D_L39_003E43DC == 0) && D_L39_003E43D8 != 0) {
        DNAS_BEGIN(func_L39_004B7C20, 1, func_L39_004BD350);
        func_L39_004B5950(DNAS_STRING("out of memory."));
        DNAS_END_ONCE(func_L39_004B7C20, 1);
    }
    return allocation;
fail:
    do { func_00126280(D_L39_003E4398); } while (0);
    return 0;
}
/* localdecomp:end func_L39_004B7C20 */

/* localdecomp:start func_L39_004B7FF0 */
extern u32 D_L39_003E438C;

/* dnas_alloc_aligned: Check the requested alignment against the page size. Allocate at least
 * that many bytes for size and return the address or zero. */
s32 func_L39_004B7FF0(u32 alignment, u32 size) {
    u32 bit;

    if (D_L39_003E438C < alignment) {
        return 0;
    }
    for (bit = 2; bit < D_L39_003E438C; bit <<= 1) {
        if (alignment & bit) {
            if (alignment & ~bit) {
                return 0;
            }
            break;
        }
    }
    return (s32)func_L39_004B7748(size < alignment ? alignment : size);
}
/* localdecomp:end func_L39_004B7FF0 */

/* localdecomp:start func_L39_004B80A0 */
extern s32 D_L39_00464688;
extern s32 D_L39_00464784_004B80A0;
extern void func_00126290(s32);

/* dnas_timeout_alarm: Signal the timeout thread from the alarm callback and mark the timer idle.
 * Return zero. */
s32 func_L39_004B80A0(void) {
    func_00126290(D_L39_00464688);
    D_L39_00464784_004B80A0 = -1;
    return 0;
}
/* localdecomp:end func_L39_004B80A0 */

/* localdecomp:start func_L39_004B80D8 */
typedef struct DnasTimeoutState_004B80D8 {
    u8 pad0[0x410];
    long timeout_ticks;
    u8 pad418[0x106F8 - 0x418];
    s32 timeout_disabled;
} DnasTimeoutState_004B80D8;
typedef struct DnasAlarm_004B80D8 {
    s32 id;
    s32 pad[3];
} DnasAlarm_004B80D8;
extern DnasTimeoutState_004B80D8 D_L39_00453FB0;
extern DnasAlarm_004B80D8 D_L39_00464784;
extern s32 D_L39_004B80A0[];
extern s32 func_0012E2B8(long, void *, s32);

/* dnas_arm_timeout: Schedule the connection timeout if enabled and idle. Return the alarm ID or
 * -1 when skipped. */
s32 func_L39_004B80D8(void) {
    DnasTimeoutState_004B80D8 *session = &D_L39_00453FB0;
    DnasAlarm_004B80D8 *alarm;

    if (session->timeout_ticks != 0) {
        alarm = &D_L39_00464784;
        if (alarm->id < 0 && session->timeout_disabled == 0) {
            return alarm->id = func_0012E2B8(session->timeout_ticks, D_L39_004B80A0, 0);
        }
    }
    return -1;
}
/* localdecomp:end func_L39_004B80D8 */

/* localdecomp:start func_L39_004B8150 */
extern s32 func_0012E4D8(s32);

/* dnas_cancel_timeout: Cancel the active timeout and mark its ID unused. Callers ignore the
 * result. */
s32 func_L39_004B8150(void) {
    DnasAlarm_004B80D8 *alarm = &D_L39_00464784;
    s32 alarm_id = alarm->id;
    if (alarm_id >= 0) {
        func_0012E4D8(alarm_id);
        alarm->id = -1;
    }
}
/* localdecomp:end func_L39_004B8150 */

/* localdecomp:start func_L39_004B8190 */
extern s32 func_L39_004B8208(void);
extern s32 func_L39_004B8A30();
extern s32 func_L39_004B9078();
extern void func_L39_004B92B8();
extern s32 func_L39_004B9350();
extern void func_L39_004B93F8();
extern void func_L39_004B9570();
extern void func_L39_004B96D0();
extern void func_L39_004B9C78();

/* dnas_init_transport_ops: Populate the nine transport callbacks in ops for the DNAS worker.
 * Return zero. */
s32 func_L39_004B8190(void **ops) {
    ops[0] = func_L39_004B8208;
    ops[1] = func_L39_004B8A30;
    ops[2] = func_L39_004B9078;
    ops[3] = func_L39_004B92B8;
    ops[4] = func_L39_004B9350;
    ops[5] = func_L39_004B93F8;
    ops[6] = func_L39_004B9570;
    ops[7] = func_L39_004B96D0;
    ops[8] = func_L39_004B9C78;
    return 0;
}
/* localdecomp:end func_L39_004B8190 */

/* localdecomp:start func_L39_004B8208 */
typedef struct DnasTrustAnchor_004B8208 {
    /* 0x00 */ u8 *name;
    /* 0x04 */ s32 name_len;
    /* 0x08 */ u8 *key;
    /* 0x0C */ s32 key_len;
    /* 0x10 */ void *x509;
} DnasTrustAnchor_004B8208;

extern s32 func_L39_004B3100(s32, s32, void *);
extern s32 func_00126150(void);
extern s32 func_L39_00518860(s32);
extern void func_L39_004BEE70(void *, void *, void *);
extern void func_L39_004CB680(void);
extern s32 func_L39_004C3278(void);
extern void *func_L39_004BEFB8(void);
extern void *func_L39_004C43D8(void *);
extern s32 func_L39_004C3F68(void *, s32, s32, s32);
extern void func_L39_004C47D0(void *, s32, s32);
extern void func_L39_004C47C0(void *, void *, s32);
extern s32 func_L39_004BAA78();
extern void *func_L39_004BBEB8(void *, u8 **, s32);
extern void *func_L39_004B7748(u32);
extern void *func_L39_004B7C20(void *, u32);
extern void func_L39_004B7A80(FreeRun_004B59D8 *);
extern s32 D_L39_00464778;
extern s32 D_L39_00464780;
extern s32 D_L39_0046477C;
extern s32 D_L39_00464788;
extern void *D_L39_0046478C;
extern void *D_L39_00442C40;
extern void *D_L39_00442C44;
extern void *D_L39_00442C48;
extern u8 D_L39_00474B00[];
extern DnasTrustAnchor_004B8208 D_L39_004646F8[];

/* dnas_transport_init: Create the resolver semaphore and save the worker thread ID. If SSL is
 * enabled, install the arena callbacks and decode six trusted names. Return zero or a negative
 * setup error. */
s32 func_L39_004B8208(void) {
    s32 ret;
    s32 semaphore;
    u32 i;
    u8 *cursor;
    u8 *der;

    ret = -0x271;
    D_L39_00464778 = 0;
    semaphore = func_L39_004B3100(0, 1, D_L39_00474B00);
    D_L39_00464780 = semaphore;
    if (semaphore < 0) {
        goto out;
    }
    /* The level 39 copy at 0x518860 is a shared stub that returns zero. */
    ret = func_L39_00518860(func_00126150());
    if (ret < 0) {
        ret = -0x271;
        goto out;
    }
    if (D_L39_00464788 != 0) {
        D_L39_00442C40 = func_L39_004B7748;
        D_L39_00442C44 = func_L39_004B7C20;
        D_L39_00442C48 = func_L39_004B7A80;
        func_L39_004BEE70(func_L39_004B7748, func_L39_004B7C20, func_L39_004B7A80);
        func_L39_004CB680();
        func_L39_004C3278();
        D_L39_0046478C = func_L39_004C43D8(func_L39_004BEFB8());
        if (D_L39_0046478C == 0) {
            ret = -0x262;
            goto out;
        }
        func_L39_004C3F68(D_L39_0046478C, 0x20, 0xFFFF, 0);
        func_L39_004C47D0(D_L39_0046478C, 5, 0);
        func_L39_004C47C0(D_L39_0046478C, func_L39_004BAA78, 0);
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
        D_L39_004646F8[0].name = der;
        DNAS_BYTES(der,
            0x30, 0x4C, 0x31, 0x0B, 0x30, 0x09, 0x06, 0x03, 0x55, 0x04, 0x06, 0x13, 0x02, 0x41, 0x55, 0x31,
            0x1A, 0x30, 0x18, 0x06, 0x03, 0x55, 0x04, 0x0A, 0x13, 0x11, 0x54, 0x45, 0x53, 0x54, 0x20, 0x4F,
            0x52, 0x47, 0x41, 0x4E, 0x49, 0x5A, 0x41, 0x54, 0x49, 0x4F, 0x4E, 0x31, 0x21, 0x30, 0x1F, 0x06,
            0x03, 0x55, 0x04, 0x03, 0x13, 0x18, 0x52, 0x4F, 0x4F, 0x54, 0x20, 0x54, 0x45, 0x53, 0x54, 0x20,
            0x43, 0x45, 0x52, 0x54, 0x20, 0x28, 0x72, 0x6F, 0x6F, 0x74, 0x35, 0x31, 0x32, 0x29
        );
        D_L39_004646F8[1].name = der;
        DNAS_BYTES(der,
            0x30, 0x5F, 0x31, 0x0B, 0x30, 0x09, 0x06, 0x03, 0x55, 0x04, 0x06, 0x13, 0x02, 0x55, 0x53, 0x31,
            0x17, 0x30, 0x15, 0x06, 0x03, 0x55, 0x04, 0x0A, 0x13, 0x0E, 0x56, 0x65, 0x72, 0x69, 0x53, 0x69,
            0x67, 0x6E, 0x2C, 0x20, 0x49, 0x6E, 0x63, 0x2E, 0x31, 0x37, 0x30, 0x35, 0x06, 0x03, 0x55, 0x04,
            0x0B, 0x13, 0x2E, 0x43, 0x6C, 0x61, 0x73, 0x73, 0x20, 0x31, 0x20, 0x50, 0x75, 0x62, 0x6C, 0x69,
            0x63, 0x20, 0x50, 0x72, 0x69, 0x6D, 0x61, 0x72, 0x79, 0x20, 0x43, 0x65, 0x72, 0x74, 0x69, 0x66,
            0x69, 0x63, 0x61, 0x74, 0x69, 0x6F, 0x6E, 0x20, 0x41, 0x75, 0x74, 0x68, 0x6F, 0x72, 0x69, 0x74,
            0x79
        );
        D_L39_004646F8[2].name = der;
        DNAS_BYTES(der,
            0x30, 0x5F, 0x31, 0x0B, 0x30, 0x09, 0x06, 0x03, 0x55, 0x04, 0x06, 0x13, 0x02, 0x55, 0x53, 0x31,
            0x17, 0x30, 0x15, 0x06, 0x03, 0x55, 0x04, 0x0A, 0x13, 0x0E, 0x56, 0x65, 0x72, 0x69, 0x53, 0x69,
            0x67, 0x6E, 0x2C, 0x20, 0x49, 0x6E, 0x63, 0x2E, 0x31, 0x37, 0x30, 0x35, 0x06, 0x03, 0x55, 0x04,
            0x0B, 0x13, 0x2E, 0x43, 0x6C, 0x61, 0x73, 0x73, 0x20, 0x32, 0x20, 0x50, 0x75, 0x62, 0x6C, 0x69,
            0x63, 0x20, 0x50, 0x72, 0x69, 0x6D, 0x61, 0x72, 0x79, 0x20, 0x43, 0x65, 0x72, 0x74, 0x69, 0x66,
            0x69, 0x63, 0x61, 0x74, 0x69, 0x6F, 0x6E, 0x20, 0x41, 0x75, 0x74, 0x68, 0x6F, 0x72, 0x69, 0x74,
            0x79
        );
        D_L39_004646F8[3].name = der;
        DNAS_BYTES(der,
            0x30, 0x5F, 0x31, 0x0B, 0x30, 0x09, 0x06, 0x03, 0x55, 0x04, 0x06, 0x13, 0x02, 0x55, 0x53, 0x31,
            0x17, 0x30, 0x15, 0x06, 0x03, 0x55, 0x04, 0x0A, 0x13, 0x0E, 0x56, 0x65, 0x72, 0x69, 0x53, 0x69,
            0x67, 0x6E, 0x2C, 0x20, 0x49, 0x6E, 0x63, 0x2E, 0x31, 0x37, 0x30, 0x35, 0x06, 0x03, 0x55, 0x04,
            0x0B, 0x13, 0x2E, 0x43, 0x6C, 0x61, 0x73, 0x73, 0x20, 0x33, 0x20, 0x50, 0x75, 0x62, 0x6C, 0x69,
            0x63, 0x20, 0x50, 0x72, 0x69, 0x6D, 0x61, 0x72, 0x79, 0x20, 0x43, 0x65, 0x72, 0x74, 0x69, 0x66,
            0x69, 0x63, 0x61, 0x74, 0x69, 0x6F, 0x6E, 0x20, 0x41, 0x75, 0x74, 0x68, 0x6F, 0x72, 0x69, 0x74,
            0x79
        );
        D_L39_004646F8[4].name = der;
        DNAS_BYTES(der,
            0x30, 0x5F, 0x31, 0x0B, 0x30, 0x09, 0x06, 0x03, 0x55, 0x04, 0x06, 0x13, 0x02, 0x55, 0x53, 0x31,
            0x20, 0x30, 0x1E, 0x06, 0x03, 0x55, 0x04, 0x0A, 0x13, 0x17, 0x52, 0x53, 0x41, 0x20, 0x44, 0x61,
            0x74, 0x61, 0x20, 0x53, 0x65, 0x63, 0x75, 0x72, 0x69, 0x74, 0x79, 0x2C, 0x20, 0x49, 0x6E, 0x63,
            0x2E, 0x31, 0x2E, 0x30, 0x2C, 0x06, 0x03, 0x55, 0x04, 0x0B, 0x13, 0x25, 0x53, 0x65, 0x63, 0x75,
            0x72, 0x65, 0x20, 0x53, 0x65, 0x72, 0x76, 0x65, 0x72, 0x20, 0x43, 0x65, 0x72, 0x74, 0x69, 0x66,
            0x69, 0x63, 0x61, 0x74, 0x69, 0x6F, 0x6E, 0x20, 0x41, 0x75, 0x74, 0x68, 0x6F, 0x72, 0x69, 0x74,
            0x79
        );
        D_L39_004646F8[5].name = der;
        for (i = 0; i < 6; i++) {
            cursor = D_L39_004646F8[i].name;
            D_L39_004646F8[i].x509 = func_L39_004BBEB8(0, &cursor, D_L39_004646F8[i].name_len);
            if (D_L39_004646F8[i].x509 == 0) {
                ret = -0x262;
                goto out;
            }
        }
        DNAS_END(func_L39_004B8208, 0, func_L39_004BD350);
    }
    D_L39_0046477C = func_00126150();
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
} DnasSocketAddress_004B87B0;

typedef struct {
    char *h_name;
    char **h_aliases;
    s32 h_addrtype;
    u32 h_length;
    char **h_addr_list;
} DnasHostEntry_004B87B0;

extern s32 D_L39_00464774;
extern s32 D_L39_00464780;
extern void func_001262B0(s32);
extern u16 func_L39_00518928(u16);
extern s32 func_L01_004127E8(char *, void *);
extern DnasHostEntry_004B87B0 *func_L01_004127C0(char *);
extern s32 *func_L01_004028B0(void);
extern s32 func_L39_004B9640(s32);
extern s32 *func_L01_003E4008(void);
extern s32 func_L39_004B95C0(s32);
extern s32 func_L01_00422FE0(s32, s32);
extern s32 func_L01_00423000(s32, s32, s32);
extern s32 func_L01_00412E30(s32, void *, s32);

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
s32 func_L39_004B87B0(char *host, u16 port) {
    DnasSocketAddress_004B87B0 address;
    DnasHostEntry_004B87B0 *entry;
    s32 numeric;
    s32 address_index;
    s32 ret;
    s32 stop;

    entry = 0;
    stop = 0;
    bzero_004B87B0(&address, 16);
    address.sin_family = 2;
    address.sin_port = func_L39_00518928(port);
    numeric = func_L01_004127E8(host, address.sin_addr);
    address_index = 0;
    if (!numeric) {
        func_00126280(D_L39_00464780);
        entry = func_L01_004127C0(host);
        func_001262B0(D_L39_00464780);
        if (entry == 0) {
            ret = func_L39_004B9640(*func_L01_004028B0());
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
        D_L39_00464774 = -1;
        D_L39_00464774 = func_L01_00423000(2, 1, 0);
        if (D_L39_00464774 < 0) {
            goto fail;
        }
        if (func_L01_00412E30(D_L39_00464774, &address, 16) == 0) {
            break;
        }
        if (func_L39_004B95C0(*func_L01_003E4008()) == -0x259 || numeric != 0 || entry->h_addr_list[++address_index] == 0) {
            stop = 1;
            break;
        }
        func_L01_00422FE0(D_L39_00464774, 0);
        bzero_004B87B0(&address, 16);
        address.sin_family = 2;
        address.sin_port = func_L39_00518928(port);
        bcopy_004B87B0(entry->h_addr_list[address_index], address.sin_addr, 4);
    }
    if (stop <= 0) {
        return 0;
    }
fail:
    ret = func_L39_004B95C0(*func_L01_003E4008());
out:
    if (D_L39_00464774 >= 0) {
        func_L01_00422FE0(D_L39_00464774, 0);
        D_L39_00464774 = -1;
    }
    return ret;
}
/* localdecomp:end func_L39_004B87B0 */

/* localdecomp:start func_L39_004B8A30 */
/* Connects to the DNAS server: through the proxy (a CONNECT request built inside DNAS block 0) or
 * straight to the host, then the SSL handshake loop. The connection record D_L39_00453FB0 is read
 * through this view (func_L39_004B80D8 declares the same global as S_004B80D8). The switch lists
 * SSL_get_error's codes 0-7, which gives retail's jump table. */
typedef struct {
    u8 pad0[0x204];
    char host[0x200];
    s32 proxy;
    u16 port;
} DnasTransportConnectView_004B8A30;

/* the first library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void func_L39_004BD350(s32, s32, s32, u32);
extern void func_00120D28(void *, void *, s32);
extern void func_001209C0(void *, void *, s32);
extern s32 func_00128BA8(char *, s32, char *, ...);
extern s32 func_00120884(char *);
extern long func_L01_0047C518(s32, u8 *, s32, s32);
extern s32 func_L39_004B9720(s32);
extern s32 func_L39_004C3F68(void *, s32, s32, s32);
extern void *func_L39_004C37E0(void *);
extern void func_L39_004C4EC0(void *, void *);
extern void func_L39_004C4EC8(void *, void *, s32);
extern void func_L39_004C4BD0(void *);
extern void *func_L39_004BB4C0(s32, s32);
extern void func_L39_004BB490(void *, void *);
extern void func_L39_004C3BB8(void *, void *, void *);
extern s32 func_L39_004C4B30(void *);
extern s32 func_L39_004C4998(void *, s32);
extern s32 *func_L01_003E4008(void);
extern s32 func_L39_004B95C0(s32);
extern s32 func_L39_004B9350(void);
extern s32 func_L39_004D0C78(void);
extern void func_L39_004B9C88(void *);
extern s32 func_L39_004BA208();
extern long func_L39_004BB1E8(void *, s32, u8 *, s32, long, long);
extern s32 D_L39_00464778;
extern s32 D_L39_00464774;
extern s32 D_L39_00464788;
extern void *D_L39_0046478C;
extern void *D_L39_00464790;
extern char D_L39_00442C50[];
extern u16 D_L39_00442E50;
extern char D_L39_00442E58[];
extern char D_L39_00474B18[];

/* wipe_004B8A30: Overwrite the temporary buffer with pseudorandom bytes. */
static __inline__ void wipe_004B8A30(u8 *buf, u32 n) {
    u32 i;

    for (i = 0; i < n; i++) {
        buf[i] = (u32)(((f32)func_L39_004D0C78() / 2147483520.0f) * 256.0f);
    }
}

/* dnas_transport_connect: Connect to the configured server, tunnelling through the proxy if
 * enabled. Complete the optional SSL handshake. Return zero or a negative error. */
s32 func_L39_004B8A30(void) {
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
    if (D_L39_00464778 != 0) {
        return -1;
    }
    alarm_id = func_L39_004B80D8();
    if (((DnasTransportConnectView_004B8A30 *)&D_L39_00453FB0)->proxy != 0) {
        ret = func_L39_004B87B0(((DnasTransportConnectView_004B8A30 *)&D_L39_00453FB0)->host, ((DnasTransportConnectView_004B8A30 *)&D_L39_00453FB0)->port);
        if (ret < 0) {
            if (alarm_id >= 0) {
                func_L39_004B8150();
            }
            return ret;
        }
        DNAS_BEGIN(func_L39_004B8A30, 0, func_L39_004BD350);
        text = DNAS_STRING("CONNECT ");
        func_00120D28(method, text, 9);
        text = DNAS_STRING(":443 HTTP/1.0");
        func_00120D28(suffix, text, 0x12);
        text = DNAS_STRING("\r\n");
        func_001209C0(suffix, text, 0x12);
        func_001209C0(suffix, text, 0x12);
        DNAS_END(func_L39_004B8A30, 0, func_L39_004BD350);
        func_00128BA8(D_L39_00442E58, 0x21A, D_L39_00474B18, method, D_L39_00442C50, suffix);
        wipe_004B8A30(method, sizeof(method));
        wipe_004B8A30(suffix, sizeof(suffix));
        request = D_L39_00442E58;
        if (func_L01_0047C518(D_L39_00464774, (u8 *)request, func_00120884(request), 0) < 0) {
            wipe_004B8A30(request, 0x21A);
            goto err;
        }
        wipe_004B8A30(request, 0x21A);
        http_status = func_L39_004B9720(D_L39_00464774);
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
        text = D_L39_00442C50;
        ret = func_L39_004B87B0(text, D_L39_00442E50);
        if (ret < 0) {
            if (alarm_id >= 0) {
                func_L39_004B8150();
            }
            return ret;
        }
    }
    D_L39_00464778 = 1;
    if (D_L39_00464788 != 0) {
        ret = -0x262;
        func_L39_004C3F68(D_L39_0046478C, 0x20, 0x40000, 0);
        D_L39_00464790 = func_L39_004C37E0(D_L39_0046478C);
        if (D_L39_00464790 == 0) {
            goto fail;
        }
        func_L39_004C4EC0(D_L39_00464790, func_L39_004B9C88);
        func_L39_004C4EC8(D_L39_00464790, func_L39_004BA208, 0);
        func_L39_004C4BD0(D_L39_00464790);
        bio = func_L39_004BB4C0(D_L39_00464774, 0);
        if (bio == 0) {
            goto fail;
        }
        func_L39_004BB490(bio, func_L39_004BB1E8);
        func_L39_004C3BB8(D_L39_00464790, bio, bio);
        do {
            switch (func_L39_004C4998(D_L39_00464790, func_L39_004C4B30(D_L39_00464790))) {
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
        func_L39_004B8150();
    }
    return 0;
err:
    ret = func_L39_004B95C0(*func_L01_003E4008());
fail:
    if (alarm_id > 0) {
        func_L39_004B8150();
    }
    func_L39_004B9350();
    return ret;
}
/* localdecomp:end func_L39_004B8A30 */

/* localdecomp:start func_L39_004B9078 */
extern s32 func_L39_004B80D8(void);
extern s32 func_L39_004B8150(void);
extern s32 func_L39_004C3D60(void *, u8 *, s32);
extern long func_L01_0047C518(s32, u8 *, s32, s32);
extern s32 D_L39_00464788;
extern void *D_L39_00464790;

/* write len bytes of buf to the connection (SSL_write on a secure one, send otherwise) */
/* dnas_transport_write: Send len bytes from buf through SSL or the raw socket. Return the write
 * count or a negative DNAS error. */
s32 func_L39_004B9078(u8 *buf, s32 len) {
    s32 alarm_id;
    s32 written;

    alarm_id = func_L39_004B80D8();
    if (D_L39_00464788 != 0) {
        written = func_L39_004C3D60(D_L39_00464790, buf, len);
        if (written < 0) {
            if (*func_L01_003E4008() == 0x71) {
                written = func_L39_004B95C0(*func_L01_003E4008());
            } else {
                written = -0x262;
            }
        }
    } else {
        written = func_L01_0047C518(D_L39_00464774, buf, len, 0);
        if (written < 0) {
            written = func_L39_004B95C0(*func_L01_003E4008());
        }
    }
    if (alarm_id >= 0) {
        func_L39_004B8150();
    }
    return written;
}
/* localdecomp:end func_L39_004B9078 */
