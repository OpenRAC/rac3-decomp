#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/gui_element_table_find.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 gui_manager_set_image_source();
extern void gui_manager_update_image_sources(void *);
extern void gui_manager_update();
extern void gui_manager_run_deferred_calls();
extern void gui_manager_run_deferred_calls_2(void *);
extern void gui_manager_draw();
extern s32 gui_element_table_insert();
extern void *gui_element_table_find();
extern void *gui_element_table_remove();
/* --- end of declarations from other files --- */

/* localdecomp:start func_003E66A0 */
extern u8 gui_element_removed_marker_003E66A0[];
/* Looks up key in a 0x400-entry hash table with double hashing; returns its value or 0. The
   marker `gui_element_removed_marker` stands for a removed entry. */
void *gui_element_table_find(GuiElementTableFindBootView *table, u32 key) {
    s32 i;
    for (i = 0; i < 0x400; i++) {
        s32 slot = ((key & 0x3FF) + ((key % 0x3FF) * i + i)) & 0x3FF;
        void *value = table->e[slot].val;
        if (value == 0) return 0;
        if (table->e[slot].key == key && value != gui_element_removed_marker_003E66A0) return value;
    }
    return 0;
}
/* localdecomp:end func_003E66A0 */

/* localdecomp:start func_003E6720 */
extern u8 gui_element_removed_marker_003E6720[];
/* Inserts val under key into the hash table, reusing removed entries. Returns 0 if the table is
   full or the key already exists. */
s32 gui_element_table_insert(GuiElementTableFindBootView *table, u32 key, void *value) {
    s32 i;
    s32 slot;
    if (table->timer >= 0x400) return 0;
    if (((void *(*)(void))gui_element_table_find)()) return 0;
    for (i = 0; i < 0x400; i++) {
        slot = ((key & 0x3FF) + ((key % 0x3FF) * i + i)) & 0x3FF;
        if (table->e[slot].val == 0 || table->e[slot].val == gui_element_removed_marker_003E6720) {
            table->e[slot].val = value;
            table->e[slot].key = key;
            table->timer++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_003E6720 */

/* localdecomp:start func_003E67F8 */
extern u8 gui_element_removed_marker;
/* Removes key from the hash table, leaving the removed-entry marker, and returns the value it
   had (0 if absent). */
void *gui_element_table_remove(GuiElementTableFindBootView *table, u32 key) {
    s32 i;
    for (i = 0; i < 0x400; i++) {
        s32 slot = ((key & 0x3FF) + ((key % 0x3FF) * i + i)) & 0x3FF;
        void *value = table->e[slot].val;
        if (value == 0) return 0;
        if (value != &gui_element_removed_marker && table->e[slot].key == key) {
            table->e[slot].val = &gui_element_removed_marker;
            table->timer--;
            return value;
        }
    }
    return 0;
}
/* localdecomp:end func_003E67F8 */

LINKER_REMNANT("asm/remnants", func_003E6888);

/* localdecomp:start func_003E68C0 */
typedef struct O {
    /* 0x00 */ struct VT *vt;
    /* 0x04 */ u8 pad[0x18];
} O;
struct VT {
    /* 0x00 */ u8 pad[0x10];
    /* 0x10 */ void (*fn)(O *, s32);
};
extern u8 gui_static_pools;
extern u8 gui_static_pools_constructed[];
/* Exit handler: destroys the two GUI memory pool objects, last first. */
void gui_pools_destruct(void) {
    O *pools = (O *)&gui_static_pools;
    O *pool;
    if (pools != 0) {
        pool = (O *)gui_static_pools_constructed;
        if (pool != pools) {
            do {
                pool--;
                pool->vt->fn(pool, 0);
            } while (pool != pools);
        }
    }
}
/* localdecomp:end func_003E68C0 */

/* localdecomp:start func_003E6920 */
extern s32 gui_static_pools_003E6920;
extern s32 gui_static_pools_constructed_003E6920;
extern void **block_pool_construct(void **);
extern void libc_atexit();
/* Returns GUI memory pool object idx (0 or 1), constructing both and registering their exit
   handler on first use. */
s32 gui_pool_get(s32 index) {
    s32 i;
    GuiStaticPool *pool;
    if (gui_static_pools_constructed_003E6920 == 0) {
        pool = (GuiStaticPool *)&gui_static_pools_003E6920;
        i = 1;
        do {
            block_pool_construct((void **)pool);
            i--;
            pool++;
        } while (i != -1);
        gui_static_pools_constructed_003E6920 = 1;
        libc_atexit(gui_pools_destruct);
    }
    return (s32)&((GuiStaticPool *)&gui_static_pools_003E6920)[index];
}
/* localdecomp:end func_003E6920 */

/* localdecomp:start func_003E69B0 */
typedef struct {
    /* 0x00 */ u8 pad0[0x20];
    /* 0x20 */ s32 *slots[12];
} S_003E1460_inner;
typedef struct {
    /* 0x00 */ u8 pad0[4];
    /* 0x04 */ S_003E1460_inner *unk_04;
} S_003E1460_outer;

/*
 * Puts object arg2 into slot arg1 (below 12) of the GUI manager's object table if the slot is
 * empty or the object there does not start with 4. Returns 1 when stored.
 */
s32 gui_manager_set_image_source(S_003E1460_outer *manager, u32 index, s32 *object) {
    s32 **slot;

    if (index < 12) {
        { s32 **b = manager->unk_04->slots; slot = &b[index]; }
        if (*slot == 0 || (**slot ^ 4) != 0) {
            *slot = object;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_003E69B0 */

/* localdecomp:start func_003E69F8 */
/* Calls the method at vtable offset 0x10 of every object in the GUI manager's 12-slot table. */
void gui_manager_update_image_sources(void *manager) {
    int index;
    GuiElementTableFindGuiManager *gui = manager;
    GuiImageSource *entry;
    register GuiImageSourceVtable *vtable __asm__("$3");
    register void (*callback)(void *) __asm__("$2");

    for (index = 0; index < 12; index++) {
        entry = gui->container->slots[index];
        if (entry != 0) {
            vtable = entry->vtable;
            callback = vtable->callback;
            callback(entry);
        }
    }
}
/* localdecomp:end func_003E69F8 */

/* localdecomp:start func_003E6A60 */
extern void gui_page_update(void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ void *pages;
} GuiElementTableFindManager;

 
 
/* Updates the GUI manager's current page, if there is one. */
void gui_manager_update(GuiElementTableFindManager *manager) {
    GuiPageList *pages = (manager->pages);
    void *page = pages->arr[pages->idx];
    if (page != 0) {
        gui_page_update(page);
    }
}
/* localdecomp:end func_003E6A60 */

/* localdecomp:start func_003E6A98 */
typedef struct {
    /* 0x00 */ s32 pad;
    /* 0x04 */ GuiDeferredCalls *q;
} S_3E1548;
/*
 * Runs and clears the callbacks queued of the GUI manager's data (up to 4) and resets their count.
 */
void gui_manager_run_deferred_calls(S_3E1548 *manager) {
    s32 i;
    for (i = 0; i < manager->q->count; i++) {
        if (manager->q->fn[i]) {
            manager->q->fn[i]();
            manager->q->fn[i] = 0;
        }
    }
    manager->q->count = 0;
}
/* localdecomp:end func_003E6A98 */

/* localdecomp:start func_003E6B28 */
typedef struct {
    /* 0x00 */ s32 pad;
    /* 0x04 */ GuiDeferredCalls2 *q;
} S_3E15D8;
/*
 * Runs and clears the callbacks queued of the GUI manager's data (up to 4) and resets their count.
 */
void gui_manager_run_deferred_calls_2(void *manager) {
    S_3E15D8 *gui = manager;
    s32 i;
    for (i = 0; i < gui->q->count; i++) {
        if (gui->q->fn[i]) {
            gui->q->fn[i]();
            gui->q->fn[i] = 0;
        }
    }
    gui->q->count = 0;
}
/* localdecomp:end func_003E6B28 */

/* localdecomp:start func_003E6BB8 */
extern void gui_draw_begin_front();
extern void gui_page_draw(s32);
extern void gui_draw_end_front(void);
typedef struct {
    /* 0x00 */ s32 a[5];
    /* 0x14 */ s32 idx;
} Q_3E1668;
typedef struct {
    /* 0x00 */ s32 pad;
    /* 0x04 */ Q_3E1668 *q;
} S_3E1668;
/* Draws the GUI manager's current page, between its setup and teardown calls. */
void gui_manager_draw(S_3E1668 *manager) {
    s32 page; gui_draw_begin_front(manager); page = manager->q->a[manager->q->idx]; if (page) gui_page_draw(page); gui_draw_end_front();
}
/* localdecomp:end func_003E6BB8 */
