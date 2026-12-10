#include "common.h"
#include "dnas.h"

/* the first library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void func_L39_004BD350(s32, s32, s32, u32);

/* localdecomp:start func_L39_004B5950 */
/* wrterror() of phkmalloc (FreeBSD's malloc), Sony's DNAS allocator: empty in this build. Retail's
 * object starts here: ee-gcc 2.96 marks a function it has compiled TREE_NOTHROW, and the delay slots
 * of func_L39_004B6108's calls are retail's only when wrterror and wrtwarning are compiled before
 * it in the same unit. */
void func_L39_004B5950(char *p) {
}
/* localdecomp:end func_L39_004B5950 */

/* localdecomp:start func_L39_004B5958 */
/* wrtwarning() of phkmalloc, empty in this build */
void func_L39_004B5958(char *p) {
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

u32 func_L39_004B5960(u32 arg0) {
    u32 cur = D_L39_003E4388[0];
    u32 next = cur + (arg0 << D_L39_003E4390[0]);
    u32 t;

    if (next > D_L39_003E4384[0]) {
        return 0;
    }
    D_L39_003E4388[0] = next;
    t = ((next + D_L39_003E43A0[0]) >> D_L39_003E4390[0]) - D_L39_003E43A4[0];
    D_L39_003E43A8[0] = t - 1;
    return t < D_L39_003E43B0[0] ? cur : 0;
}
/* localdecomp:end func_L39_004B5960 */

/* localdecomp:start func_L39_004B59D8 */
typedef struct S_004B59D8 {
    struct S_004B59D8 *next;
    struct S_004B59D8 *prev;
    u32 addr;
    u32 pad;
    u32 size;
} S_004B59D8;

extern u32 D_L39_003E4394;
extern S_004B59D8 *D_L39_003E43B8;
extern s32 *D_L39_003E43AC;
extern s32 D_L39_003E43E4;
extern u32 D_L39_003E4400;
extern u32 D_L39_003E4404;
extern u32 D_L39_003E4408;
extern u32 D_L39_003E438C;
extern u32 D_L39_003E43FC;
extern S_004B59D8 *D_L39_003E43E8;
extern void func_0011D534(void *, s32, s32);
extern void func_L39_004B6808(S_004B59D8 *);

u32 func_L39_004B59D8(u32 size)
{
    S_004B59D8 *node;
    S_004B59D8 *found;
    u32 ptr;
    u32 i;
    s32 idx;

    size = (size + D_L39_003E4394) & ~D_L39_003E4394;
    ptr = 0;
    found = 0;
    for (node = D_L39_003E43B8; node != 0; node = node->next) {
        if (node->size >= size) {
            if (node->size == size) {
                ptr = node->addr;
                if (node->next != 0) {
                    node->next->prev = node->prev;
                }
                node->prev->next = node->next;
                found = node;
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
        idx = ((ptr + D_L39_003E43A0[0]) >> D_L39_003E4390[0]) - D_L39_003E43A4[0];
        D_L39_003E43AC[idx] = 2;
        for (i = 1; i < size; i++) {
            D_L39_003E43AC[idx + i] = 3;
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
    if (found != 0) {
        if (D_L39_003E43E8 == 0) {
            D_L39_003E43E8 = found;
        } else {
            func_L39_004B6808(found);
        }
    }
    return ptr;
}
/* localdecomp:end func_L39_004B59D8 */

/* localdecomp:start func_L39_004B5BE8 */
typedef struct P_004B5BE8 {
    struct P_004B5BE8 *next;
    u32 base;
    u32 size : 16;
    u32 shift : 16;
    u32 free : 16;
    u32 total : 16;
    u32 bitmap[1];
} P_004B5BE8;

extern void *func_L39_004B5F68_004B5BE8(u32);

static inline s32 grow_004B5BE8(s32 shift)
{
    P_004B5BE8 *p;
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
        p = (P_004B5BE8 *)page;
    } else {
        p = func_L39_004B5F68_004B5BE8(hdr);
        if (p == 0) {
            func_L39_004B6808((S_004B59D8 *)page);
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
    ((P_004B5BE8 **)D_L39_003E43AC)[((page + D_L39_003E43A0[0]) >> D_L39_003E4390[0]) - D_L39_003E43A4[0]] = p;
    *(P_004B5BE8 **)p = ((P_004B5BE8 **)D_L39_003E43AC)[shift];
    ((P_004B5BE8 **)D_L39_003E43AC)[shift] = p;
    return 1;
}

void *func_L39_004B5BE8(u32 size)
{
    P_004B5BE8 *p;
    u32 *w;
    u32 bit;
    u32 n;
    s32 shift;
    u32 j;

    if (size < 16) {
        size = 16;
    }
    shift = 1;
    n = size - 1;
    while (n >>= 1) {
        shift++;
    }
    if (((P_004B5BE8 **)D_L39_003E43AC)[shift] == 0 && !grow_004B5BE8(shift)) {
        return 0;
    }
    p = ((P_004B5BE8 **)D_L39_003E43AC)[shift];
    w = p->bitmap;
    while (*w == 0) {
        w++;
    }
    bit = 1;
    j = 0;
    while ((*w & bit) == 0) {
        bit <<= 1;
        j++;
    }
    *w ^= bit;
    if (--p->free == 0) {
        ((P_004B5BE8 **)D_L39_003E43AC)[shift] = p->next;
        p->next = 0;
    }
    j += (w - p->bitmap) * 32;
    j <<= p->shift;
    if (D_L39_003E43E4 != 0) {
        func_0011D534((void *)(p->base + j), 0xD0, p->size);
    }
    D_L39_003E43FC += p->size;
    return (void *)(((u32 *)p)[1] + j);
}
/* localdecomp:end func_L39_004B5BE8 */

/* localdecomp:start func_L39_004B5F68 */
extern s32 D_L39_003E43D0;
extern s32 D_L39_003E43CC;
extern s32 D_L39_003E43E0;
extern void *func_L39_004B5BE8_004B5F68(u32);
extern void func_L39_004B5950(char *);

void *func_L39_004B5F68(u32 size) {
    void *r;

    if (D_L39_003E43D0 != 0) {
        for (;;) {
        }
    }
    if (size + D_L39_003E438C < size) {
        r = 0;
    } else if (size <= D_L39_003E438C >> 1) {
        r = func_L39_004B5BE8_004B5F68(size);
    } else {
        r = (void *)func_L39_004B59D8(size);
    }
    if (D_L39_003E43CC != 0 && r == 0) {
        DNAS_BEGIN(func_L39_004B5F68, 0, func_L39_004BD350);
        func_L39_004B5950(DNAS_STRING("allocation failed."));
        DNAS_END_ONCE(func_L39_004B5F68, 0);
    }
    if (D_L39_003E43E0 != 0 && r != 0) {
        func_0011D534(r, 0, size);
    }
    return r;
}
/* localdecomp:end func_L39_004B5F68 */

/* localdecomp:start func_L39_004B6108 */
/* irealloc() of phkmalloc (FreeBSD's malloc), as Sony's DNAS allocator has it */
extern u32 D_L39_003E43A8[];
extern s32 D_L39_003E43D4;
extern void func_0011D380(void *, void *, u32);
extern void func_L39_004B5958(char *);

void *func_L39_004B6108(void *ptr, u32 size) {
    void *p;
    u32 osize;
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
        for (osize = D_L39_003E438C, mp++; *mp == 3; mp++) {
            osize += D_L39_003E438C;
        }
        if (!D_L39_003E43D4 && size <= osize && size > osize - D_L39_003E438C) {
            return ptr;
        }
    } else if ((u32)*mp >= 4) {
        P_004B5BE8 *info = (P_004B5BE8 *)*mp;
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
        osize = info->size;
        if (!D_L39_003E43D4 && size < osize && (size > osize / 2 || osize == 16)) {
            return ptr;
        }
    } else {
        DNAS_BEGIN(func_L39_004B6108, 4, func_L39_004BD350);
        func_L39_004B5958(DNAS_STRING("pointer to wrong page."));
        DNAS_END_ONCE(func_L39_004B6108, 4);
        return 0;
    }
    p = func_L39_004B5F68(size);
    if (p) {
        if (!size || !osize)
            ;
        else if (osize < size)
            func_0011D380(p, ptr, osize);
        else
            func_0011D380(p, ptr, size);
        func_L39_004B6808((S_004B59D8 *)ptr);
    }
    return p;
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

static __inline__ void free_pages_004B6808(S_004B59D8 *ptr, u32 index, P_004B5BE8 *info)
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
        func_L39_004B6808((S_004B59D8 *)pt);
    }
}

static __inline__ void free_bytes_004B6808(S_004B59D8 *ptr, u32 index, P_004B5BE8 *info)
{
    u32 i;
    P_004B5BE8 **mp;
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
    mp = (P_004B5BE8 **)D_L39_003E43AC + info->shift;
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
        func_L39_004B6808((S_004B59D8 *)info);
    }
    D_L39_003E43FC += D_L39_003E438C;
    func_L39_004B6808((S_004B59D8 *)vp);
}

void func_L39_004B6808(S_004B59D8 *ptr) {
    P_004B5BE8 *info;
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
    info = (P_004B5BE8 *)D_L39_003E43AC[index];
    if ((u32)info < 4) {
        free_pages_004B6808(ptr, index, info);
    } else {
        free_bytes_004B6808(ptr, index, info);
    }
    return;
}
/* localdecomp:end func_L39_004B6808 */

/* localdecomp:start func_L39_004B7418 */
typedef struct S_004B7418 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    void *f14;
} S_004B7418;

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
extern s32 func_00126260(S_004B7418 *);
/* func_0011D534 is memset; the file declares it void, but it returns its first argument in $v0 */
typedef void *(*memset_004B7418)(void *, s32, s32);

s32 func_L39_004B7418(void)
{
    S_004B7418 s;
    s32 n;
    s32 r;
    u32 a;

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
    n = (u32)(0x5E800 >> D_L39_003E4390[0]) / (D_L39_003E438C >> 2) + 1;
    ((memset_004B7418)func_0011D534)((void *)D_L39_003E4380, 0, n * D_L39_003E438C);
    n *= D_L39_003E438C;
    D_L39_003E4388[0] += n;
    a = (D_L39_003E4388[0] + D_L39_003E4394) & ~D_L39_003E4394;
    D_L39_003E43A0[0] = a - D_L39_003E4388[0];
    D_L39_003E43A4[0] = (a >> D_L39_003E4390[0]) - D_L39_003E4390[0];
    D_L39_003E43B0[0] = (u32)n >> 2;
    if (D_L39_004646F4 == 0) {
        D_L39_004646F4 = 1;
    }
    D_L39_004646F4 <<= D_L39_003E4390[0];
    D_L39_003E43E8 = func_L39_004B5F68(0x14);
    ((memset_004B7418)func_0011D534)(&s, 0, 0x18);
    s.f8 = 1;
    s.f4 = 1;
    s.f14 = D_L39_00474AE0;
    r = func_00126260(&s);
    D_L39_003E4398 = r;
    if (r < 0) {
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

void *func_L39_004B7748(u32 size) {
    void *r;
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
        r = 0;
    } else {
        r = func_L39_004B5F68(size);
    }
    D_L39_003E439C--;
    do { func_00126280(D_L39_003E4398); } while (0);
    if (r == 0 && (size != 0 || D_L39_003E43DC == 0) && D_L39_003E43D8 != 0) {
        DNAS_BEGIN(func_L39_004B7748, 1, func_L39_004BD350);
        func_L39_004B5950(DNAS_STRING("out of memory."));
        DNAS_END_ONCE(func_L39_004B7748, 1);
    }
    return r;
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

void func_L39_004B7A80(S_004B59D8 *ptr) {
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

void *func_L39_004B7C20(void *ptr, u32 size) {
    void *r;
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
        r = 0;
    } else if (ptr == 0) {
        r = func_L39_004B5F68(size);
    } else {
        r = func_L39_004B6108(ptr, size);
    }
    D_L39_003E439C--;
    do { func_00126280(D_L39_003E4398); } while (0);
    if (r == 0 && (size != 0 || D_L39_003E43DC == 0) && D_L39_003E43D8 != 0) {
        DNAS_BEGIN(func_L39_004B7C20, 1, func_L39_004BD350);
        func_L39_004B5950(DNAS_STRING("out of memory."));
        DNAS_END_ONCE(func_L39_004B7C20, 1);
    }
    return r;
fail:
    do { func_00126280(D_L39_003E4398); } while (0);
    return 0;
}
/* localdecomp:end func_L39_004B7C20 */

/* localdecomp:start func_L39_004B7FF0 */
extern u32 D_L39_003E438C;

s32 func_L39_004B7FF0(u32 x, u32 y) {
    u32 m;

    if (D_L39_003E438C < x) {
        return 0;
    }
    for (m = 2; m < D_L39_003E438C; m <<= 1) {
        if (x & m) {
            if (x & ~m) {
                return 0;
            }
            break;
        }
    }
    return (s32)func_L39_004B7748(y < x ? x : y);
}
/* localdecomp:end func_L39_004B7FF0 */

/* localdecomp:start func_L39_004B80A0 */
extern s32 D_L39_00464688;
extern s32 D_L39_00464784_004B80A0;
extern void func_00126290(s32);

s32 func_L39_004B80A0(void) {
    func_00126290(D_L39_00464688);
    D_L39_00464784_004B80A0 = -1;
    return 0;
}
/* localdecomp:end func_L39_004B80A0 */

/* localdecomp:start func_L39_004B80D8 */
typedef struct S_004B80D8 {
    u8 pad0[0x410];
    long x410;
    u8 pad418[0x106F8 - 0x418];
    s32 x106F8;
} S_004B80D8;
typedef struct S2_004B80D8 {
    s32 id;
    s32 pad[3];
} S2_004B80D8;
extern S_004B80D8 D_L39_00453FB0;
extern S2_004B80D8 D_L39_00464784;
extern s32 D_L39_004B80A0[];
extern s32 func_0012E2B8(long, void *, s32);

s32 func_L39_004B80D8(void) {
    S_004B80D8 *g = &D_L39_00453FB0;
    S2_004B80D8 *p;

    if (g->x410 != 0) {
        p = &D_L39_00464784;
        if (p->id < 0 && g->x106F8 == 0) {
            return p->id = func_0012E2B8(g->x410, D_L39_004B80A0, 0);
        }
    }
    return -1;
}
/* localdecomp:end func_L39_004B80D8 */

/* localdecomp:start func_L39_004B8150 */
extern s32 func_0012E4D8(s32);

s32 func_L39_004B8150(void) {
    S2_004B80D8 *p = &D_L39_00464784;
    s32 v = p->id;
    if (v >= 0) {
        func_0012E4D8(v);
        p->id = -1;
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

s32 func_L39_004B8190(void **tbl) {
    tbl[0] = func_L39_004B8208;
    tbl[1] = func_L39_004B8A30;
    tbl[2] = func_L39_004B9078;
    tbl[3] = func_L39_004B92B8;
    tbl[4] = func_L39_004B9350;
    tbl[5] = func_L39_004B93F8;
    tbl[6] = func_L39_004B9570;
    tbl[7] = func_L39_004B96D0;
    tbl[8] = func_L39_004B9C78;
    return 0;
}
/* localdecomp:end func_L39_004B8190 */

/* localdecomp:start func_L39_004B8208 */
typedef struct S_004B8208 {
    /* 0x00 */ u8 *name;
    /* 0x04 */ s32 name_len;
    /* 0x08 */ u8 *key;
    /* 0x0C */ s32 key_len;
    /* 0x10 */ void *x509;
} S_004B8208;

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
extern void func_L39_004B7A80(S_004B59D8 *);
extern s32 D_L39_00464778;
extern s32 D_L39_00464780;
extern s32 D_L39_0046477C;
extern s32 D_L39_00464788;
extern void *D_L39_0046478C;
extern void *D_L39_00442C40;
extern void *D_L39_00442C44;
extern void *D_L39_00442C48;
extern u8 D_L39_00474B00[];
extern S_004B8208 D_L39_004646F8[];

s32 func_L39_004B8208(void) {
    s32 ret;
    s32 r;
    u32 i;
    u8 *p;
    u8 *t;

    ret = -0x271;
    D_L39_00464778 = 0;
    r = func_L39_004B3100(0, 1, D_L39_00474B00);
    D_L39_00464780 = r;
    if (r < 0) {
        goto out;
    }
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
        DNAS_BYTES(t,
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
        D_L39_004646F8[0].name = t;
        DNAS_BYTES(t,
            0x30, 0x4C, 0x31, 0x0B, 0x30, 0x09, 0x06, 0x03, 0x55, 0x04, 0x06, 0x13, 0x02, 0x41, 0x55, 0x31,
            0x1A, 0x30, 0x18, 0x06, 0x03, 0x55, 0x04, 0x0A, 0x13, 0x11, 0x54, 0x45, 0x53, 0x54, 0x20, 0x4F,
            0x52, 0x47, 0x41, 0x4E, 0x49, 0x5A, 0x41, 0x54, 0x49, 0x4F, 0x4E, 0x31, 0x21, 0x30, 0x1F, 0x06,
            0x03, 0x55, 0x04, 0x03, 0x13, 0x18, 0x52, 0x4F, 0x4F, 0x54, 0x20, 0x54, 0x45, 0x53, 0x54, 0x20,
            0x43, 0x45, 0x52, 0x54, 0x20, 0x28, 0x72, 0x6F, 0x6F, 0x74, 0x35, 0x31, 0x32, 0x29
        );
        D_L39_004646F8[1].name = t;
        DNAS_BYTES(t,
            0x30, 0x5F, 0x31, 0x0B, 0x30, 0x09, 0x06, 0x03, 0x55, 0x04, 0x06, 0x13, 0x02, 0x55, 0x53, 0x31,
            0x17, 0x30, 0x15, 0x06, 0x03, 0x55, 0x04, 0x0A, 0x13, 0x0E, 0x56, 0x65, 0x72, 0x69, 0x53, 0x69,
            0x67, 0x6E, 0x2C, 0x20, 0x49, 0x6E, 0x63, 0x2E, 0x31, 0x37, 0x30, 0x35, 0x06, 0x03, 0x55, 0x04,
            0x0B, 0x13, 0x2E, 0x43, 0x6C, 0x61, 0x73, 0x73, 0x20, 0x31, 0x20, 0x50, 0x75, 0x62, 0x6C, 0x69,
            0x63, 0x20, 0x50, 0x72, 0x69, 0x6D, 0x61, 0x72, 0x79, 0x20, 0x43, 0x65, 0x72, 0x74, 0x69, 0x66,
            0x69, 0x63, 0x61, 0x74, 0x69, 0x6F, 0x6E, 0x20, 0x41, 0x75, 0x74, 0x68, 0x6F, 0x72, 0x69, 0x74,
            0x79
        );
        D_L39_004646F8[2].name = t;
        DNAS_BYTES(t,
            0x30, 0x5F, 0x31, 0x0B, 0x30, 0x09, 0x06, 0x03, 0x55, 0x04, 0x06, 0x13, 0x02, 0x55, 0x53, 0x31,
            0x17, 0x30, 0x15, 0x06, 0x03, 0x55, 0x04, 0x0A, 0x13, 0x0E, 0x56, 0x65, 0x72, 0x69, 0x53, 0x69,
            0x67, 0x6E, 0x2C, 0x20, 0x49, 0x6E, 0x63, 0x2E, 0x31, 0x37, 0x30, 0x35, 0x06, 0x03, 0x55, 0x04,
            0x0B, 0x13, 0x2E, 0x43, 0x6C, 0x61, 0x73, 0x73, 0x20, 0x32, 0x20, 0x50, 0x75, 0x62, 0x6C, 0x69,
            0x63, 0x20, 0x50, 0x72, 0x69, 0x6D, 0x61, 0x72, 0x79, 0x20, 0x43, 0x65, 0x72, 0x74, 0x69, 0x66,
            0x69, 0x63, 0x61, 0x74, 0x69, 0x6F, 0x6E, 0x20, 0x41, 0x75, 0x74, 0x68, 0x6F, 0x72, 0x69, 0x74,
            0x79
        );
        D_L39_004646F8[3].name = t;
        DNAS_BYTES(t,
            0x30, 0x5F, 0x31, 0x0B, 0x30, 0x09, 0x06, 0x03, 0x55, 0x04, 0x06, 0x13, 0x02, 0x55, 0x53, 0x31,
            0x17, 0x30, 0x15, 0x06, 0x03, 0x55, 0x04, 0x0A, 0x13, 0x0E, 0x56, 0x65, 0x72, 0x69, 0x53, 0x69,
            0x67, 0x6E, 0x2C, 0x20, 0x49, 0x6E, 0x63, 0x2E, 0x31, 0x37, 0x30, 0x35, 0x06, 0x03, 0x55, 0x04,
            0x0B, 0x13, 0x2E, 0x43, 0x6C, 0x61, 0x73, 0x73, 0x20, 0x33, 0x20, 0x50, 0x75, 0x62, 0x6C, 0x69,
            0x63, 0x20, 0x50, 0x72, 0x69, 0x6D, 0x61, 0x72, 0x79, 0x20, 0x43, 0x65, 0x72, 0x74, 0x69, 0x66,
            0x69, 0x63, 0x61, 0x74, 0x69, 0x6F, 0x6E, 0x20, 0x41, 0x75, 0x74, 0x68, 0x6F, 0x72, 0x69, 0x74,
            0x79
        );
        D_L39_004646F8[4].name = t;
        DNAS_BYTES(t,
            0x30, 0x5F, 0x31, 0x0B, 0x30, 0x09, 0x06, 0x03, 0x55, 0x04, 0x06, 0x13, 0x02, 0x55, 0x53, 0x31,
            0x20, 0x30, 0x1E, 0x06, 0x03, 0x55, 0x04, 0x0A, 0x13, 0x17, 0x52, 0x53, 0x41, 0x20, 0x44, 0x61,
            0x74, 0x61, 0x20, 0x53, 0x65, 0x63, 0x75, 0x72, 0x69, 0x74, 0x79, 0x2C, 0x20, 0x49, 0x6E, 0x63,
            0x2E, 0x31, 0x2E, 0x30, 0x2C, 0x06, 0x03, 0x55, 0x04, 0x0B, 0x13, 0x25, 0x53, 0x65, 0x63, 0x75,
            0x72, 0x65, 0x20, 0x53, 0x65, 0x72, 0x76, 0x65, 0x72, 0x20, 0x43, 0x65, 0x72, 0x74, 0x69, 0x66,
            0x69, 0x63, 0x61, 0x74, 0x69, 0x6F, 0x6E, 0x20, 0x41, 0x75, 0x74, 0x68, 0x6F, 0x72, 0x69, 0x74,
            0x79
        );
        D_L39_004646F8[5].name = t;
        for (i = 0; i < 6; i++) {
            p = D_L39_004646F8[i].name;
            D_L39_004646F8[i].x509 = func_L39_004BBEB8(0, &p, D_L39_004646F8[i].name_len);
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
} S_004B87B0_sa;

typedef struct {
    char *h_name;
    char **h_aliases;
    s32 h_addrtype;
    u32 h_length;
    char **h_addr_list;
} S_004B87B0_he;

extern s32 D_L39_00464774;
extern s32 D_L39_00464780;
extern void func_001262B0(s32);
extern u16 func_L39_00518928(u16);
extern s32 func_L01_004127E8(char *, void *);
extern S_004B87B0_he *func_L01_004127C0(char *);
extern s32 *func_L01_004028B0(void);
extern s32 func_L39_004B9640(s32);
extern s32 *func_L01_003E4008(void);
extern s32 func_L39_004B95C0(s32);
extern s32 func_L01_00422FE0(s32, s32);
extern s32 func_L01_00423000(s32, s32, s32);
extern s32 func_L01_00412E30(s32, void *, s32);

static __inline__ void bzero_004B87B0(void *p, u32 n) {
    u8 *c = p;
    u32 k;
    for (k = 0; k < n; k++) {
        c[k] = 0;
    }
}

static __inline__ void bcopy_004B87B0(void *src, void *dst, u32 n) {
    u8 *s = src;
    u8 *d = dst;
    u32 k;
    for (k = 0; k < n; k++) {
        d[k] = s[k];
    }
}

s32 func_L39_004B87B0(char *host, u16 port) {
    S_004B87B0_sa sa;
    S_004B87B0_he *h;
    s32 numeric;
    s32 i;
    s32 ret;
    s32 giveup;

    h = 0;
    giveup = 0;
    bzero_004B87B0(&sa, 16);
    sa.sin_family = 2;
    sa.sin_port = func_L39_00518928(port);
    numeric = func_L01_004127E8(host, sa.sin_addr);
    i = 0;
    if (!numeric) {
        func_00126280(D_L39_00464780);
        h = func_L01_004127C0(host);
        func_001262B0(D_L39_00464780);
        if (h == 0) {
            ret = func_L39_004B9640(*func_L01_004028B0());
            goto out;
        }
        if (h->h_length > 4) {
            ret = -0x267;
            goto out;
        }
        bcopy_004B87B0(h->h_addr_list[0], sa.sin_addr, 4);
        i = 0;
    }
    for (;;) {
        D_L39_00464774 = -1;
        D_L39_00464774 = func_L01_00423000(2, 1, 0);
        if (D_L39_00464774 < 0) {
            goto fail;
        }
        if (func_L01_00412E30(D_L39_00464774, &sa, 16) == 0) {
            break;
        }
        if (func_L39_004B95C0(*func_L01_003E4008()) == -0x259 || numeric != 0 || h->h_addr_list[++i] == 0) {
            giveup = 1;
            break;
        }
        func_L01_00422FE0(D_L39_00464774, 0);
        bzero_004B87B0(&sa, 16);
        sa.sin_family = 2;
        sa.sin_port = func_L39_00518928(port);
        bcopy_004B87B0(h->h_addr_list[i], sa.sin_addr, 4);
    }
    if (giveup <= 0) {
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
} S_004B8A30_cfg;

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

static __inline__ void wipe_004B8A30(u8 *buf, u32 n) {
    u32 i;

    for (i = 0; i < n; i++) {
        buf[i] = (u32)(((f32)func_L39_004D0C78() / 2147483520.0f) * 256.0f);
    }
}

s32 func_L39_004B8A30(void) {
    char req[9];
    char tail[0x12];
    char *s;
    s32 lock;
    s32 ret;
    s32 done;
    void *bio;
    s32 st;
    char *buf;

    done = 0;
    if (D_L39_00464778 != 0) {
        return -1;
    }
    lock = func_L39_004B80D8();
    if (((S_004B8A30_cfg *)&D_L39_00453FB0)->proxy != 0) {
        ret = func_L39_004B87B0(((S_004B8A30_cfg *)&D_L39_00453FB0)->host, ((S_004B8A30_cfg *)&D_L39_00453FB0)->port);
        if (ret < 0) {
            if (lock >= 0) {
                func_L39_004B8150();
            }
            return ret;
        }
        DNAS_BEGIN(func_L39_004B8A30, 0, func_L39_004BD350);
        s = DNAS_STRING("CONNECT ");
        func_00120D28(req, s, 9);
        s = DNAS_STRING(":443 HTTP/1.0");
        func_00120D28(tail, s, 0x12);
        s = DNAS_STRING("\r\n");
        func_001209C0(tail, s, 0x12);
        func_001209C0(tail, s, 0x12);
        DNAS_END(func_L39_004B8A30, 0, func_L39_004BD350);
        func_00128BA8(D_L39_00442E58, 0x21A, D_L39_00474B18, req, D_L39_00442C50, tail);
        wipe_004B8A30(req, sizeof(req));
        wipe_004B8A30(tail, sizeof(tail));
        buf = D_L39_00442E58;
        if (func_L01_0047C518(D_L39_00464774, (u8 *)buf, func_00120884(buf), 0) < 0) {
            wipe_004B8A30(buf, 0x21A);
            goto err;
        }
        wipe_004B8A30(buf, 0x21A);
        st = func_L39_004B9720(D_L39_00464774);
        if (st != 200) {
            if (st > 0) {
                ret = -0x25A;
            } else {
                ret = st;
            }
            goto fail;
        }
    } else {
        s = D_L39_00442C50;
        ret = func_L39_004B87B0(s, D_L39_00442E50);
        if (ret < 0) {
            if (lock >= 0) {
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
    if (lock >= 0) {
        func_L39_004B8150();
    }
    return 0;
err:
    ret = func_L39_004B95C0(*func_L01_003E4008());
fail:
    if (lock > 0) {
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
s32 func_L39_004B9078(u8 *buf, s32 len) {
    s32 lock;
    s32 r;

    lock = func_L39_004B80D8();
    if (D_L39_00464788 != 0) {
        r = func_L39_004C3D60(D_L39_00464790, buf, len);
        if (r < 0) {
            if (*func_L01_003E4008() == 0x71) {
                r = func_L39_004B95C0(*func_L01_003E4008());
            } else {
                r = -0x262;
            }
        }
    } else {
        r = func_L01_0047C518(D_L39_00464774, buf, len, 0);
        if (r < 0) {
            r = func_L39_004B95C0(*func_L01_003E4008());
        }
    }
    if (lock >= 0) {
        func_L39_004B8150();
    }
    return r;
}
/* localdecomp:end func_L39_004B9078 */
