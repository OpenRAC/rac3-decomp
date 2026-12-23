#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/gui_element_table_find.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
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
typedef struct { u32 key; void *val; } HE_400;
typedef struct { s32 f0; s32 n; HE_400 e[0x400]; } HT_400;
extern u8 gui_element_removed_marker_003E66A0[];
/* Looks up key in a 0x400-entry hash table with double hashing; returns its value or 0. The
   marker `gui_element_removed_marker` stands for a removed entry. */
void *gui_element_table_find(HT_400 *table, u32 key) {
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
extern void *gui_element_table_find();
typedef struct { u32 key; void *val; } GuiElementTableEntry;
typedef struct { s32 f0; s32 n; GuiElementTableEntry e[0x400]; } GuiElementTable;
extern u8 gui_element_removed_marker_003E6720[];
/* Inserts val under key into the hash table, reusing removed entries. Returns 0 if the table is
   full or the key already exists. */
s32 gui_element_table_insert(GuiElementTable *table, u32 key, void *value) {
    s32 i;
    s32 slot;
    if (table->n >= 0x400) return 0;
    if (((void *(*)(void))gui_element_table_find)()) return 0;
    for (i = 0; i < 0x400; i++) {
        slot = ((key & 0x3FF) + ((key % 0x3FF) * i + i)) & 0x3FF;
        if (table->e[slot].val == 0 || table->e[slot].val == gui_element_removed_marker_003E6720) {
            table->e[slot].val = value;
            table->e[slot].key = key;
            table->n++;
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
void *gui_element_table_remove(HT_400 *table, u32 key) {
    s32 i;
    for (i = 0; i < 0x400; i++) {
        s32 slot = ((key & 0x3FF) + ((key % 0x3FF) * i + i)) & 0x3FF;
        void *value = table->e[slot].val;
        if (value == 0) return 0;
        if (value != &gui_element_removed_marker && table->e[slot].key == key) {
            table->e[slot].val = &gui_element_removed_marker;
            table->n--;
            return value;
        }
    }
    return 0;
}
/* localdecomp:end func_003E67F8 */

LINKER_REMNANT("asm/remnants", func_003E6888);

/* localdecomp:start func_003E68C0 */
typedef struct O { struct VT *vt; u8 pad[0x18]; } O;
struct VT { u8 pad[0x10]; void (*fn)(O *, s32); };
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
typedef struct { u8 p[0x1C]; } GuiStaticPool;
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
typedef struct { u8 pad0[0x20]; s32 *slots[12]; } S_003E1460_inner;
typedef struct { u8 pad0[4]; S_003E1460_inner *f4; } S_003E1460_outer;

/* Puts object arg2 into slot arg1 (below 12) of the GUI manager's object table at +0x20 if the
   slot is empty or the object there does not start with 4. Returns 1 when stored. */
s32 gui_manager_set_image_source(S_003E1460_outer *manager, u32 index, s32 *object) {
    s32 **slot;

    if (index < 12) {
        { s32 **b = manager->f4->slots; slot = &b[index]; }
        if (*slot == 0 || (**slot ^ 4) != 0) {
            *slot = object;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_003E69B0 */

typedef struct GuiImageSourceVtable {
    unsigned char padding[0x10];
    void (*callback)(void *);
} GuiImageSourceVtable;
typedef struct GuiImageSource {
    unsigned char padding[4];
    GuiImageSourceVtable *vtable;
} GuiImageSource;
typedef struct GuiManagerData {
    unsigned char padding[0x20];
    GuiImageSource *slots[12];
} GuiManagerData;
typedef struct GuiManager {
    unsigned char padding[4];
    GuiManagerData *container;
} GuiManager;
/* localdecomp:start func_003E69F8 */
/* Calls the method at vtable offset 0x10 of every object in the GUI manager's 12-slot table. */
void gui_manager_update_image_sources(void *manager) {
    int index;
    GuiManager *gui = manager;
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
 
typedef struct { void *arr[5]; s32 idx; } GuiPageList;
 
/* Updates the GUI manager's current page, if there is one. */
void gui_manager_update(void *manager) {
    GuiPageList *pages = *(GuiPageList **)((u8 *)manager + 0x4);
    void *page = pages->arr[pages->idx];
    if (page != 0) {
        gui_page_update(page);
    }
}
/* localdecomp:end func_003E6A60 */

/* localdecomp:start func_003E6A98 */
typedef struct { u8 pad[0x64]; void (*fn[4])(void); s32 count; } GuiDeferredCalls;
typedef struct { s32 pad; GuiDeferredCalls *q; } S_3E1548;
/* Runs and clears the callbacks queued at +0x64 of the GUI manager's data (up to 4) and resets
   their count. */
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
typedef struct { u8 pad[0x50]; void (*fn[4])(void); s32 count; } GuiDeferredCalls2;
typedef struct { s32 pad; GuiDeferredCalls2 *q; } S_3E15D8;
/* Runs and clears the callbacks queued at +0x50 of the GUI manager's data (up to 4) and resets
   their count. */
void gui_manager_run_deferred_calls_2(void *manager) {
    S_3E15D8 *gui = (S_3E15D8 *)manager;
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
typedef struct { s32 a[5]; s32 idx; } Q_3E1668;
typedef struct { s32 pad; Q_3E1668 *q; } S_3E1668;
/* Draws the GUI manager's current page, between its setup and teardown calls. */
void gui_manager_draw(S_3E1668 *manager) {
    s32 page; gui_draw_begin_front(manager); page = manager->q->a[manager->q->idx]; if (page) gui_page_draw(page); gui_draw_end_front();
}
/* localdecomp:end func_003E6BB8 */
