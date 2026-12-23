#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_0038CB78(void *, s32, s32);
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void func_0038CB78();
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003E6348();
extern void func_0038CB78(void *, int, int);
extern void func_003E6348(void **, s32, s32);
/* --- end of declarations from other files --- */

/* declarations of 3E58A8.c's earlier functions */
extern s32 func_003E6378();
extern s32 func_003E7118();
extern void *func_003E6670();
extern void func_003E5E80();
typedef struct { u8 pad[0x10]; s32 a[16]; } S_3E06A0;
extern s32 func_003E5BD0(void **p);
extern void func_003E5BF0(S_3E06A0 **p);
extern void func_003E5C20(s32 *arg0);
extern s32 func_003E5CC0(void **p);

/* localdecomp:start func_003E5DC0 */
extern s32 func_003E7118();
extern s32 func_003E5BD0();
extern s32 func_003E6518(s32);
extern s32 func_003E6EA0();
/* Releases the element in root slot idx of the page, then sweeps the element tables to free
   elements no longer referenced. Returns 0 for a slot of 35 or more. */
s32 func_003E5DC0(s32 *page, u32 slot) {
    s32 *entry;
    s32 i;
    if (slot < 0x23) {
        entry = (s32 *)((u8 *)(slot * 4) + *page);
        entry += 0x14;
        if (*entry) func_003E7118(*entry);
        *entry = 0;
        for (i = 3; i >= 0; i--) {
            func_003E6EA0(func_003E6518(func_003E5BD0(page)));
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003E5DC0 */

/* localdecomp:start func_003E5E50 */
/* Empties the 35 root slots of the page without releasing the elements. */
void func_003E5E50(s32 **page) {
    s32 i;
    for (i = 0; i < 35; i++) (*page)[i + 20] = 0;
}
/* localdecomp:end func_003E5E50 */

/* localdecomp:start func_003E5E80 */
typedef struct { u8 b[16]; } B16_003E0930;
extern B16_003E0930 D_001D9640;
extern void func_003E6638();
extern void func_003E5C20();
extern void func_003E5E50();
extern void func_003E5BF0();
/* Resets a GUI page: empties both of its element tables, its screen places and its root slots,
   restores the default header and marks no place as current. */
void func_003E5E80(u8 **page) {
    B16_003E0930 tmp;
    func_003E6638(*page + 0x1C4);
    func_003E6638(*page + 0x21CC);
    func_003E5C20(page);
    func_003E5E50(page);
    func_003E5BF0(page);
    tmp = D_001D9640;
    *(B16_003E0930 *)*page = tmp;
    *(s32 *)(*page + 0x1BC) = -1;
}
/* localdecomp:end func_003E5E80 */

/* localdecomp:start func_003E5F28 */
/* func_003E5F28: MATCH (agent, 2026-10-17). Flags: the file's own (no override).
 * Second loop: the entry is read twice through two differently built addresses, the test through
 * y = x + 0x50; *(y + o) and the argument through *(x + o + 0x50). cse1 keeps them apart; combine turns both into
 * (plus sll o), and the post-reload cse makes the later one retail's `move $v1, $a2` copy (the argument's add was
 * hoisted above the test by sched1). Same mechanism as func_003E60C8's match.
 * USES INLINE ASM: a register fence `__asm__("" : "+r"(x));` on x = j << 2 (the empty-asm barrier form listed under
 * "Forms still under review" in Matching-Patterns). Without it loop.c strength-reduces y (20-23 diffs); every
 * fence-free form tried (barrier/do-while tails, j * 4, 0x50 + x) stays at 20+ or gives func_003E60C8's
 * single-add shape instead. Flag it for review when inserting. */
typedef struct { u8 pad0[0x50]; s32 *E[35]; s32 screens[16]; s32 pending[16]; u8 pad1[0x50]; u8 close_requested[16]; s32 current_place; } O_003E09D8;
extern s32 func_003E6FE8();
extern void func_003E7040();
extern void func_003E7018();
extern void func_003E6FF0();
extern void func_003E7068();
extern s32 func_003EDBD8();
/* Per-frame update of a GUI page: in each of the 16 places drops a screen that has stopped,
   starts the pending one (or honors a close request) and runs the running screen's update; then
   updates the 35 root elements. */
void func_003E5F28(O_003E09D8 **page) {
    s32 place;
    s32 j;
    for (place = 0; place < 16; place++) {
        (*page)->current_place = place;
        if ((*page)->screens[place] != 0 && func_003E6FE8((*page)->screens[place]) == 0) {
            func_003E7040((*page)->screens[place]);
            (*page)->screens[place] = 0;
        }
        if ((*page)->pending[place] != 0 || (*page)->close_requested[place] != 0) {
            if ((*page)->screens[place] == 0) {
                if ((*page)->close_requested[place] != 0) {
                    (*page)->pending[place] = 0;
                    (*page)->close_requested[place] = 0;
                    goto L;
                }
                (*page)->screens[place] = (*page)->pending[place];
                func_003E7018((*page)->screens[place]);
                func_003E6FF0((*page)->screens[place], 1);
                (*page)->pending[place] = 0;
            } else {
                goto M;
            }
        }
L:
        if ((*page)->screens[place] != 0) {
M:
            if (func_003E6FE8((*page)->screens[place]) == 1) {
                func_003E7068((*page)->screens[place]);
            }
        }
    }
    (*page)->current_place = -1;
    for (j = 0; j < 35; j++) {
        O_003E09D8 *o = *page;
        s32 x, y;
        x = j << 2;
        __asm__("" : "+r"(x));
        y = x + 0x50;
        if (*(s32 **)(y + (s32)o) != 0) {
            func_003EDBD8(*(s32 **)(x + (s32)o + 0x50), o);
        }
    }
}
/* localdecomp:end func_003E5F28 */

/* localdecomp:start func_003E60C8 */
/* func_003E60C8: MATCH (agent, 2026-10-17). Flags: the file's own (no override).
 * Loop 2: the entry is loaded twice in the source (test through x + bb + 0x50, call argument through a separate
 * y = x + 0x50; *(y + bb)), so cse1 keeps two loads; combine then makes both addresses (plus sll bb) and the
 * post-reload cse deletes the second add and turns the second load into retail's `move $a0, $v1` in the jal slot.
 * x = j << 2 as its own statement gives the sll retail's $a0. The empty volatile asm (already in the earlier draft)
 * is still needed: without it loop.c strength-reduces y (20 diffs). It is the documented empty-asm barrier form
 * ("Forms still under review" in Matching-Patterns), so flag it for review when inserting. */
typedef struct { u8 p0[0x50]; s32 a[0x23]; s32 b[16]; u8 p1[0x1BC - 0xDC - 0x40]; s32 f1BC; u8 p2[0x41D8 - 0x1C0]; s32 skip_draw_frames; } O_3E0B78;
extern s32 func_003E6FE8();
extern void func_003E7090();
extern void func_003E70B8();
extern void func_003EDC80();
/* Draws a GUI page: runs each running screen's pre-draw callback, draws the root elements unless
   the page's skip counter is running (which it counts down), then runs the post-draw callbacks. */
void func_003E60C8(O_3E0B78 **page) {
    s32 i, j, k;
    s32 n, x, off, bb;
    for (i = 0; i < 16; i++) {
        off = i << 2;
        (*page)->f1BC = i;
        if (*(s32 *)((u8 *)*page + off + 0xDC) != 0) {
            if (func_003E6FE8(*(s32 *)((u8 *)*page + off + 0xDC)) == 1) {
                func_003E7090(*(s32 *)((u8 *)*page + off + 0xDC));
            }
        }
    }
    n = (*page)->skip_draw_frames;
    if (n <= 0) {
        (*page)->f1BC = -1;
        for (j = 0; j < 0x23; j++) {
            bb = (s32)*page;
            x = j << 2;
            if (*(s32 *)(x + bb + 0x50) != 0) {
                s32 y = x + 0x50;
                func_003EDC80(*(s32 *)(y + bb), bb);
                __asm__ __volatile__("");
                do { } while (0);
            }
        }
    } else {
        (*page)->skip_draw_frames = n - 1;
    }
    for (k = 0; k < 16; k++) {
        off = k << 2;
        (*page)->f1BC = k;
        if (*(s32 *)((u8 *)*page + off + 0xDC) != 0) {
            if (func_003E6FE8(*(s32 *)((u8 *)*page + off + 0xDC)) == 1) {
                func_003E70B8(*(s32 *)((u8 *)*page + off + 0xDC));
            }
        }
    }
    (*page)->f1BC = -1;
}
/* localdecomp:end func_003E60C8 */

/* localdecomp:start func_003E6210 */
typedef struct { u8 pad[0xDC]; s32 A[16]; s32 B[16]; } O_003E0CC0;
extern s32 func_003E6FE8();
/* Queues a screen that is not already running into the first free place of the page. Returns the
   place, or -1. */
s32 func_003E6210(O_003E0CC0 **page, s32 screen) {
    s32 place = -1;
    s32 i;
    if (func_003E6FE8(screen) == 0) {
        for (i = 0; i < 16; i++) {
            if ((*page)->A[i] == 0 && (*page)->B[i] == 0) {
                (*page)->B[i] = screen;
                place = i;
                break;
            }
        }
    }
    return place;
}
/* localdecomp:end func_003E6210 */

/* localdecomp:start func_003E62C8 */
typedef struct { u8 pad[0x11C]; s32 slots[36]; u8 used[1]; } T_3E0D78;
typedef struct { T_3E0D78 *t; } S_3E0D78;
/* Queues screen v as the next one for the place currently being run, if none is queued there and
   no close is requested. Returns 1 when queued. */
s32 func_003E62C8(S_3E0D78 *page, s32 screen) {
    s32 place = func_003E5CC0(page);
    T_3E0D78 *t;
    if (place < 0) return 0;
    t = page->t;
    if (t->slots[place] != 0) return 0;
    if (t->used[place] != 0) return 0;
    t->slots[place] = screen;
    return 1;
}
/* localdecomp:end func_003E62C8 */

LINKER_REMNANT("asm/remnants", func_003E6340);

/* localdecomp:start func_003E6348 */
extern s32 func_003E6720();
 
/* Registers an element under id b in the page's element table. */
void func_003E6348(void **page, s32 element, s32 id) {
    func_003E6720((u8 *)*page + 0x1C4, id, element);
}
/* localdecomp:end func_003E6348 */

/* localdecomp:start func_003E6378 */
extern void *func_003E66A0();
 
/* Looks up an element of the page by id (the id is passed through in a1); returns 0 when there
   is none. */
s32 func_003E6378(void **page) {
    return func_003E66A0((u8 *)*page + 0x1C4);
}
/* localdecomp:end func_003E6378 */

/* localdecomp:start func_003E6398 */
typedef struct {
    u8 pad0[0xDC];
    s32 a[16];
    s32 b[16];
    u8 pad1[0x50];
    u8 c[16];
} S_3E0E48;
/* Requests the screen in place a1 to be closed: cancels anything queued there. Returns 1 if a
   screen was running and no close was already requested. */
s32 func_003E6398(void *page_ptr, s32 place) {
    S_3E0E48 *page = *(S_3E0E48 **)page_ptr;
    s32 requested = 0;
    if (page->a[place] != 0 && page->c[place] == 0) {
        page->b[place] = 0;
        (*(S_3E0E48 **)page_ptr)->c[place] = 1;
        requested = 1;
    }
    return requested;
}
/* localdecomp:end func_003E6398 */

typedef struct { u32 key; void *val; } HE_3E0E90;
typedef struct { s32 f0; s32 n; HE_3E0E90 e[0x400]; } HT_3E0E90;
typedef struct { s32 f0; s32 f4; struct { s32 pad[2]; void (*fn)(void *, s32); } *vt; } O_3E0E90;
typedef struct { struct { s32 pad[3]; void (*fn)(void *, void *); } *vt; } M_3E0E90;
typedef struct { s32 f0; s32 x4; } G_3E0E90;
extern s32 D_001DAA08[2];
extern G_3E0E90 D_001DA938[];
extern void *func_003E67F8();
extern void *func_003E6C08();
extern s32 func_003E6CC0();
/* localdecomp:start func_003E63E0 */
extern u8 D_001DAA08_003E63E0[] __attribute__((section(".sdata")));
static __inline__ u8 ht_dead_003E63E0(void *v) {
    s32 d = v == D_001DAA08_003E63E0;
    if (v == 0) return 1;
    return d;
}
static __inline__ void *ht_val_003E63E0(HT_3E0E90 *t, s32 i) {
    if (!ht_dead_003E63E0(t->e[i].val) && i < 0x400) return t->e[i].val;
    return 0;
}
static __inline__ u32 ht_key_003E63E0(HT_3E0E90 *t, s32 i) {
    if (!ht_dead_003E63E0(t->e[i].val) && i < 0x400) return t->e[i].key;
    return 0;
}
static __inline__ G_3E0E90 *inst_003E63E0(void) {
    G_3E0E90 *p = D_001DA938;
    G_3E0E90 *q;
    if (p->x4) q = p;
    else q = func_003E6C08(p);
    return q;
}
extern void *func_003E59C8(s32);
/* Sweep callback: if entry i of page a's element table holds an element with no references,
   removes it, destroys it and returns its memory to the element pool; returns 1 then, else 0. */
s32 func_003E63E0(s32 page_index, s32 slot) {
    u8 *page = func_003E59C8(page_index);
    O_3E0E90 *element = ht_val_003E63E0((HT_3E0E90 *)(page + 0x1C4), slot);
    M_3E0E90 *pool;
    if (element == 0) return 0;
    if (element->f0 == 0) {
        u32 id = ht_key_003E63E0((HT_3E0E90 *)(page + 0x1C4), slot);
        func_003E67F8((HT_3E0E90 *)(page + 0x1C4), id);
        element->vt->fn(element, 2);
        pool = (M_3E0E90 *)func_003E6CC0(inst_003E63E0(), 1);
        pool->vt->fn(pool, element);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003E63E0 */

/* localdecomp:start func_003E6518 */
extern s32 D_001D9650_003E6518;
extern s32 D_001DA880_003E6518;
extern s32 D_001DA894_003E6518;
extern s32 D_001DA898_003E6518;
extern s32 D_001DA8AC_003E6518;
extern s32 D_001DA8B0_003E6518;
extern s32 D_001DA8C4_003E6518;
extern s32 D_001DA8C8_003E6518;
extern s32 D_001DA8DC_003E6518;
extern s32 D_001DA8E0_003E6518;
extern s32 D_001DA8F4_003E6518;

extern s32 *func_003E6E80();
extern s32 func_003E63E0();
/* Returns the sweep object of page a that frees unreferenced elements (over table entries 0 to
   0x3FF), constructing all five on first use. */
s32 func_003E6518(s32 page_index) {
    if (D_001DA894_003E6518 == 0) {
        func_003E6E80(&D_001DA880_003E6518, 0, 0x3FF, 0, func_003E63E0);
        D_001DA894_003E6518 = 1;
    }
    if (D_001DA8AC_003E6518 == 0) {
        func_003E6E80(&D_001DA898_003E6518, 0, 0x3FF, 1, func_003E63E0);
        D_001DA8AC_003E6518 = 1;
    }
    if (D_001DA8C4_003E6518 == 0) {
        func_003E6E80(&D_001DA8B0_003E6518, 0, 0x3FF, 2, func_003E63E0);
        D_001DA8C4_003E6518 = 1;
    }
    if (D_001DA8DC_003E6518 == 0) {
        func_003E6E80(&D_001DA8C8_003E6518, 0, 0x3FF, 3, func_003E63E0);
        D_001DA8DC_003E6518 = 1;
    }
    /* The fifth sweep is also built for page 3, not 4. */
    if (D_001DA8F4_003E6518 == 0) {
        func_003E6E80(&D_001DA8E0_003E6518, 0, 0x3FF, 3, func_003E63E0);
        D_001DA8F4_003E6518 = 1;
    }
    return ((s32 *)&D_001D9650_003E6518)[page_index];
}
/* localdecomp:end func_003E6518 */

/* localdecomp:start func_003E6638 */
/* Empties an element hash table. */
void func_003E6638(u8 *table) {
    func_0038CB78((s32)(table + 8), 0, 0x2000);
    *(s32 *)(table + 4) = 0;
}
/* localdecomp:end func_003E6638 */

/* localdecomp:start func_003E6670 */
extern s32 *func_003F2390(s32 *);
/* Constructs an element hash table in place and returns it. */
void *func_003E6670(void *table) {
    func_003F2390((s32 *)table);
    func_003E6638(table);
    return table;
}
/* localdecomp:end func_003E6670 */
