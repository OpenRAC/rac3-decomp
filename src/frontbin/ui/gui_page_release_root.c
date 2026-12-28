#include "common.h"
#include "version.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/gui_page_release_root.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void fill_words(void *, s32, s32);
extern void fill_words();
extern void gui_page_add_element();
extern void fill_words(void *, int, int);
extern void gui_page_add_element(void **, s32, s32);
/* --- end of declarations from other files --- */

/* declarations of 3E58A8.c's earlier functions */
extern s32 gui_page_find_element();
extern s32 gui_object_release();
extern void *gui_element_table_construct();
extern void gui_page_reset();
extern s32 gui_page_index(void **p);
extern void gui_context_clear_word_table(GuiContextWordTable **p);
extern void gui_page_clear_screens(s32 *arg0);
extern s32 gui_page_current_place(void **p);

/* localdecomp:start func_003E5DC0 */
extern s32 gui_page_index();
extern s32 gui_page_element_sweep(s32);
extern s32 gui_sweep_all();
/* Releases the element in root slot idx of the page, then sweeps the element tables to free
   elements no longer referenced. Returns 0 for a slot of 35 or more. */
s32 gui_page_release_root(s32 *page, u32 slot) {
    s32 *entry;
    s32 i;
    if (slot < 0x23) {
        entry = (s32 *)((u8 *)(slot * 4) + *page);
        entry += 0x14;
        if (*entry) gui_object_release(*entry);
        *entry = 0;
        for (i = 3; i >= 0; i--) {
            gui_sweep_all(gui_page_element_sweep(gui_page_index(page)));
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003E5DC0 */

/* localdecomp:start func_003E5E50 */
/* Empties the 35 root slots of the page without releasing the elements. */
void gui_page_clear_roots(s32 **page) {
    s32 i;
    for (i = 0; i < 35; i++) (*page)[i + 20] = 0;
}
/* localdecomp:end func_003E5E50 */

/* localdecomp:start func_003E5E80 */
extern GuiContextHeader gui_context_default_header;
extern void gui_element_table_clear();
extern void gui_page_clear_screens();
extern void gui_page_clear_roots();
extern void gui_context_clear_word_table();

typedef struct {
    /* 0x000 */ u8 pad_00[0x1BC];
    /* 0x1BC */ s32 unk_1BC;
} GuiPageReleaseRootPage;

/* Resets a GUI page: empties both of its element tables, its screen places and its root slots,
   restores the default header and marks no place as current. */
void gui_page_reset(u8 **page) {
    GuiContextHeader tmp;
    gui_element_table_clear(*page + 0x1C4);
    gui_element_table_clear(*page + 0x21CC);
    gui_page_clear_screens(page);
    gui_page_clear_roots(page);
    gui_context_clear_word_table(page);
    tmp = gui_context_default_header;
    *(GuiContextHeader *)*page = tmp;
    ((GuiPageReleaseRootPage *)(*page))->unk_1BC = -1;
}
/* localdecomp:end func_003E5E80 */

/* localdecomp:start func_003E5F28 */
/*
 * Second loop: the entry is read twice through two differently built addresses, the test through y
 * = x + 0x50; *(y + o) and the argument through *(x + o + 0x50). cse1 keeps them apart; combine
 * turns both into (plus sll o), and the post-reload cse makes the later one retail's `move $v1,
 * $a2` copy (the argument's add was hoisted above the test by sched1). USES INLINE ASM: a register
 * fence `__asm__("" : "+r"(x));` on x = j << 2 (the empty-asm barrier form listed under "Forms
 * still under review" in Matching-Patterns).
 */
typedef struct {
    /* 0x000 */ u8 pad0[0x50];
    /* 0x050 */ s32 *E[35];
    /* 0x0DC */ s32 screens[16];
    /* 0x11C */ s32 pending[16];
    /* 0x15C */ u8 pad1[0x50];
    /* 0x1AC */ u8 close_requested[16];
    /* 0x1BC */ s32 current_place;
} GuiContext;
extern s32 gui_screen_state();
extern void gui_screen_run_stop();
extern void gui_screen_run_start();
extern void gui_screen_set_state();
extern void gui_screen_run_update();
extern s32 gui_element_update_if_visible();

typedef struct {
    /* 0x00 */ u8 pad_00[0x50];
    /* 0x50 */ s32 *unk_50;
} GuiPageReleaseRootDataView;

/*
 * Per-frame update of a GUI page: in each of the 16 places drops a screen that has stopped, starts
 * the pending one (or honors a close request) and runs the running screen's update; then updates
 * the 35 root elements. Flags: the file's own (no override). Same mechanism as `gui_page_draw`'s
 * match.
 */
void gui_page_update(GuiContext **page) {
    s32 place;
    s32 j;
    for (place = 0; place < 16; place++) {
        (*page)->current_place = place;
        if ((*page)->screens[place] != 0 && gui_screen_state((*page)->screens[place]) == 0) {
            gui_screen_run_stop((*page)->screens[place]);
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
                gui_screen_run_start((*page)->screens[place]);
                gui_screen_set_state((*page)->screens[place], 1);
                (*page)->pending[place] = 0;
            } else {
                goto M;
            }
        }
L:
        if ((*page)->screens[place] != 0) {
M:
            if (gui_screen_state((*page)->screens[place]) == 1) {
                gui_screen_run_update((*page)->screens[place]);
            }
        }
    }
    (*page)->current_place = -1;
    for (j = 0; j < 35; j++) {
        GuiContext *o = *page;
        s32 x, y;
        x = j << 2;
        __asm__("" : "+r"(x));
        y = x + 0x50;
        if (*(s32 **)(y + (s32)o) != 0) {
            gui_element_update_if_visible(((GuiPageReleaseRootDataView *)(x + (s32)o))->unk_50, o);
        }
    }
}
/* localdecomp:end func_003E5F28 */

/* localdecomp:start func_003E60C8 */
/*
 * Loop 2: the entry is loaded twice in the source (test through x + bb + 0x50, call argument
 * through a separate y = x + 0x50; *(y + bb)), so cse1 keeps two loads; combine then makes both
 * addresses (plus sll bb) and the post-reload cse deletes the second add and turns the second load
 * into retail's `move $a0, $v1` in the jal slot. x = j << 2 as its own statement gives the sll
 * retail's $a0. It is the documented empty-asm barrier form ("Forms still under review" in
 * Matching-Patterns), so flag it for review when inserting.
 */
typedef struct {
    /* 0x0000 */ u8 unk_00[0x50];
    /* 0x0050 */ s32 a[0x23];
    /* 0x00DC */ s32 b[16];
    /* 0x011C */ u8 p1[0x1BC - 0xDC - 0x40];
    /* 0x01BC */ s32 unk_1BC;
    /* 0x01C0 */ u8 p2[0x41D8 - 0x1C0];
    /* 0x41D8 */ s32 skip_draw_frames;
#ifdef VERSION_ASIA
    /* 0x41DC */ u8 wide_correction;
#endif
} GuiPageDrawView;
extern void widget3d_set_wide_correction(s32);
extern void gui_screen_run_pre_draw();
extern void gui_screen_run_post_draw();
extern void gui_element_draw_if_visible();

typedef struct {
    /* 0x00 */ u8 pad_00[0x50];
    /* 0x50 */ s32 unk_50;
} GuiPageReleaseRootData;

typedef struct {
    /* 0x00 */ u8 pad_00[0xDC];
    /* 0xDC */ s32 screen;
} GuiPageReleaseRootOff;


/*
 * Draws a GUI page: runs each running screen's pre-draw callback, draws the root elements unless
 * the page's skip counter is running (which it counts down), then runs the post-draw callbacks.
 * Flags: the file's own (no override).
 */
void gui_page_draw(GuiPageDrawView **page) {
    s32 i, j, k;
    s32 n, x, off, bb;
    for (i = 0; i < 16; i++) {
        off = i << 2;
        (*page)->unk_1BC = i;
        if (((GuiPageReleaseRootOff *)((u8 *)*page + off))->screen != 0) {
            if (gui_screen_state(((GuiPageReleaseRootOff *)((u8 *)*page + off))->screen) == 1) {
                gui_screen_run_pre_draw(((GuiPageReleaseRootOff *)((u8 *)*page + off))->screen);
            }
        }
    }
#ifdef VERSION_ASIA
    widget3d_set_wide_correction((*page)->wide_correction);
#endif
    n = (*page)->skip_draw_frames;
    if (n <= 0) {
        (*page)->unk_1BC = -1;
        for (j = 0; j < 0x23; j++) {
            bb = (s32)*page;
            x = j << 2;
            if (((GuiPageReleaseRootData *)(x + bb))->unk_50 != 0) {
                s32 y = x + 0x50;
                gui_element_draw_if_visible(*(s32 *)(y + bb), bb);
                __asm__ __volatile__("");
                do { } while (0);
            }
        }
    } else {
        (*page)->skip_draw_frames = n - 1;
    }
    for (k = 0; k < 16; k++) {
        off = k << 2;
        (*page)->unk_1BC = k;
        if (((GuiPageReleaseRootOff *)((u8 *)*page + off))->screen != 0) {
            if (gui_screen_state(((GuiPageReleaseRootOff *)((u8 *)*page + off))->screen) == 1) {
                gui_screen_run_post_draw(((GuiPageReleaseRootOff *)((u8 *)*page + off))->screen);
            }
        }
    }
    (*page)->unk_1BC = -1;
}
/* localdecomp:end func_003E60C8 */

/* localdecomp:start func_003E6210 */
typedef struct {
    /* 0x000 */ u8 pad[0xDC];
    /* 0x0DC */ s32 A[16];
    /* 0x11C */ s32 B[16];
} GuiPageScreens;
/* Queues a screen that is not already running into the first free place of the page. Returns the
   place, or -1. */
s32 gui_page_queue_screen(GuiPageScreens **page, s32 screen) {
    s32 place = -1;
    s32 i;
    if (gui_screen_state(screen) == 0) {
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
typedef struct {
    /* 0x000 */ u8 pad[0x11C];
    /* 0x11C */ s32 slots[36];
    /* 0x1AC */ u8 used[1];
} GuiPageQueue;
typedef struct {
    /* 0x00 */ GuiPageQueue *t;
} GuiPageHandle;
/* Queues screen v as the next one for the place currently being run, if none is queued there and
   no close is requested. Returns 1 when queued. */
s32 gui_page_set_next_screen(GuiPageHandle *page, s32 screen) {
    s32 place = gui_page_current_place(page);
    GuiPageQueue *t;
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
extern s32 gui_element_table_insert();
 
/* Registers an element under id b in the page's element table. */
void gui_page_add_element(void **page, s32 element, s32 id) {
    gui_element_table_insert((u8 *)*page + 0x1C4, id, element);
}
/* localdecomp:end func_003E6348 */

/* localdecomp:start func_003E6378 */
extern void *gui_element_table_find();
 
/* Looks up an element of the page by id (the id is passed through in a1); returns 0 when there
   is none. */
s32 gui_page_find_element(void **page) {
    return gui_element_table_find((u8 *)*page + 0x1C4);
}
/* localdecomp:end func_003E6378 */

/* localdecomp:start func_003E6398 */
typedef struct {
    u8 pad0[0xDC];
    s32 a[16];
    s32 b[16];
    u8 pad1[0x50];
    u8 c[16];
} GuiPageCloseView;
/* Requests the screen in place a1 to be closed: cancels anything queued there. Returns 1 if a
   screen was running and no close was already requested. */
s32 gui_page_close_screen(void *page_ptr, s32 place) {
    GuiPageCloseView *page = *(GuiPageCloseView **)page_ptr;
    s32 requested = 0;
    if (page->a[place] != 0 && page->c[place] == 0) {
        page->b[place] = 0;
        (*(GuiPageCloseView **)page_ptr)->c[place] = 1;
        requested = 1;
    }
    return requested;
}
/* localdecomp:end func_003E6398 */

extern CardScreenRecheckGuiManager gui_manager[];
extern void *gui_element_table_remove();
extern void *gui_manager_init();
extern s32 gui_manager_pool();
/* localdecomp:start func_003E63E0 */
extern u8 gui_element_removed_marker[] __attribute__((section(".sdata")));
static __inline__ u8 ht_dead_003E63E0(void *v) {
    s32 d = v == gui_element_removed_marker;
    if (v == 0) return 1;
    return d;
}
static __inline__ void *ht_val_003E63E0(GuiElementTable *t, s32 i) {
    if (!ht_dead_003E63E0(t->e[i].val) && i < 0x400) return t->e[i].val;
    return 0;
}
static __inline__ u32 ht_key_003E63E0(GuiElementTable *t, s32 i) {
    if (!ht_dead_003E63E0(t->e[i].val) && i < 0x400) return t->e[i].key;
    return 0;
}
static __inline__ CardScreenRecheckGuiManager *inst_003E63E0(void) {
    CardScreenRecheckGuiManager *p = gui_manager;
    CardScreenRecheckGuiManager *q;
    if (p->unk_04) q = p;
    else q = gui_manager_init(p);
    return q;
}
extern void *gui_page_get(s32);
/* Sweep callback: if entry i of page a's element table holds an element with no references,
   removes it, destroys it and returns its memory to the element pool; returns 1 then, else 0. */
s32 gui_element_free_if_unused(s32 page_index, s32 slot) {
    u8 *page = gui_page_get(page_index);
    GuiPageReleaseRootView *element = ht_val_003E63E0((GuiElementTable *)(page + 0x1C4), slot);
    GuiElementSweepBucketBootView *pool;
    if (element == 0) return 0;
    if (element->unk_00 == 0) {
        u32 id = ht_key_003E63E0((GuiElementTable *)(page + 0x1C4), slot);
        gui_element_table_remove((page + 0x1C4), id);
        element->vt->fn(element, 2);
        pool = (GuiElementSweepBucketBootView *)gui_manager_pool(inst_003E63E0(), 1);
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

extern s32 *gui_sweep_init();
extern s32 gui_element_free_if_unused();

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
} GuiPageReleaseRootTable;

/* Returns the sweep object of page a that frees unreferenced elements (over table entries 0 to
   0x3FF), constructing all five on first use. */
s32 gui_page_element_sweep(s32 page_index) {
    if (D_001DA894_003E6518 == 0) {
        gui_sweep_init(&D_001DA880_003E6518, 0, 0x3FF, 0, gui_element_free_if_unused);
        D_001DA894_003E6518 = 1;
    }
    if (D_001DA8AC_003E6518 == 0) {
        gui_sweep_init(&D_001DA898_003E6518, 0, 0x3FF, 1, gui_element_free_if_unused);
        D_001DA8AC_003E6518 = 1;
    }
    if (D_001DA8C4_003E6518 == 0) {
        gui_sweep_init(&D_001DA8B0_003E6518, 0, 0x3FF, 2, gui_element_free_if_unused);
        D_001DA8C4_003E6518 = 1;
    }
    if (D_001DA8DC_003E6518 == 0) {
        gui_sweep_init(&D_001DA8C8_003E6518, 0, 0x3FF, 3, gui_element_free_if_unused);
        D_001DA8DC_003E6518 = 1;
    }
    /* The fifth sweep is also built for page 3, not 4. */
    if (D_001DA8F4_003E6518 == 0) {
        gui_sweep_init(&D_001DA8E0_003E6518, 0, 0x3FF, 3, gui_element_free_if_unused);
        D_001DA8F4_003E6518 = 1;
    }
    return ((s32 *)&D_001D9650_003E6518)[page_index];
}
/* localdecomp:end func_003E6518 */

/* localdecomp:start func_003E6638 */
/* Empties an element hash table. */
void gui_element_table_clear(u8 *table) {
    fill_words((s32)(table + 8), 0, 0x2000);
    ((GuiPageReleaseRootTable *)table)->unk_04 = 0;
}
/* localdecomp:end func_003E6638 */

/* localdecomp:start func_003E6670 */
extern s32 *word_slot_clear(s32 *);
/* Constructs an element hash table in place and returns it. */
void *gui_element_table_construct(void *table) {
    word_slot_clear(table);
    gui_element_table_clear(table);
    return table;
}
/* localdecomp:end func_003E6670 */
