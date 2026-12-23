#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/gui_element_table_find_boot.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
void func_00389D60(void (*callback)(s32), s32 argument);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
void func_00389F18(void (*callback)(s32), s32 argument);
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

/* localdecomp:start func_003E6A58 */
typedef struct { u32 key; void *val; } HE_400;
typedef struct { s32 f0; s32 n; HE_400 e[0x400]; } HT_400;
extern u8 gui_table_removed_marker_003E6A58[];
/* Looks up id key in a 0x400-entry open-addressed hash table with double hashing. Returns the
   stored value, or 0 if absent; removed entries are skipped. */
void *gui_element_table_find(HT_400 *table, u32 id) {
    s32 i;
    for (i = 0; i < 0x400; i++) {
        s32 slot = ((id & 0x3FF) + ((id % 0x3FF) * i + i)) & 0x3FF;
        void *value = table->e[slot].val;
        if (value == 0) return 0;
        if (table->e[slot].key == id && value != gui_table_removed_marker_003E6A58) return value;
    }
    return 0;
}
/* localdecomp:end func_003E6A58 */

/* localdecomp:start func_003E6AD8 */
extern void *gui_element_table_find();
typedef struct { u32 key; void *val; } GuiElementTableEntry;
typedef struct { s32 f0; s32 n; GuiElementTableEntry e[0x400]; } GuiElementTable;
extern u8 gui_table_removed_marker_003E6AD8[];
/* Inserts val under id key into the hash table. Returns 0 if the table is full or the id is
   already there, else 1. */
s32 gui_element_table_insert(GuiElementTable *table, u32 id, void *element) {
    s32 i;
    s32 slot;
    if (table->n >= 0x400) return 0;
    if (((void *(*)(void))gui_element_table_find)()) return 0;
    for (i = 0; i < 0x400; i++) {
        slot = ((id & 0x3FF) + ((id % 0x3FF) * i + i)) & 0x3FF;
        if (table->e[slot].val == 0 || table->e[slot].val == gui_table_removed_marker_003E6AD8) {
            table->e[slot].val = element;
            table->e[slot].key = id;
            table->n++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_003E6AD8 */

/* localdecomp:start func_003E6BB0 */
extern u8 gui_table_removed_marker;
/* Removes id key from the hash table, leaving a removed-entry marker. Returns the value that was
   stored, or 0. */
void *gui_element_table_remove(HT_400 *table, u32 id) {
    s32 i;
    for (i = 0; i < 0x400; i++) {
        s32 slot = ((id & 0x3FF) + ((id % 0x3FF) * i + i)) & 0x3FF;
        void *value = table->e[slot].val;
        if (value == 0) return 0;
        if (value != &gui_table_removed_marker && table->e[slot].key == id) {
            table->e[slot].val = &gui_table_removed_marker;
            table->n--;
            return value;
        }
    }
    return 0;
}
/* localdecomp:end func_003E6BB0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003E6C40);

/* localdecomp:start func_003E6C78 */
typedef struct O { struct VT *vt; u8 pad[0x18]; } O;
struct VT { u8 pad[0x10]; void (*fn)(O *, s32); };
extern u8 gui_static_heaps;
extern u8 gui_static_heaps_built[];
/* Exit handler: destroys the two static GUI heap objects, last first. */
void gui_pools_destruct(void) {
    O *heaps = (O *)&gui_static_heaps;
    O *heap;
    if (heaps != 0) {
        heap = (O *)gui_static_heaps_built;
        if (heap != heaps) {
            do {
                heap--;
                heap->vt->fn(heap, 0);
            } while (heap != heaps);
        }
    }
}
/* localdecomp:end func_003E6C78 */

/* localdecomp:start func_003E6CD8 */
extern s32 gui_static_heaps_003E6CD8;
extern s32 gui_static_heaps_built_003E6CD8;
typedef struct { u8 p[0x1C]; } GuiStaticPool;
extern void **block_pool_construct(void **);
extern void libc_atexit();
/* Returns static GUI heap object idx (of two, 0x1C bytes each), constructing both and
   registering the exit handler on first use. */
s32 gui_pool_get(s32 index) {
    s32 i;
    GuiStaticPool *heap;
    if (gui_static_heaps_built_003E6CD8 == 0) {
        heap = (GuiStaticPool *)&gui_static_heaps_003E6CD8;
        i = 1;
        do {
            block_pool_construct((void **)heap);
            i--;
            heap++;
        } while (i != -1);
        gui_static_heaps_built_003E6CD8 = 1;
        libc_atexit(gui_pools_destruct);
    }
    return (s32)&((GuiStaticPool *)&gui_static_heaps_003E6CD8)[index];
}
/* localdecomp:end func_003E6CD8 */

/* localdecomp:start func_003E6D68 */
typedef struct { u8 pad0[0x20]; s32 *slots[12]; } S_003E1460_inner;
typedef struct { u8 pad0[4]; S_003E1460_inner *f4; } S_003E1460_outer;

/* Stores the object in entry number index (under 12) of the object table at +0x20 of the
   manager's data, unless the slot holds an object whose first word is 4. Returns 1 if stored. */
s32 gui_manager_set_image_source(S_003E1460_outer *manager, u32 index, s32 *object) {
    s32 **entry;

    if (index < 12) {
        { s32 **slots = manager->f4->slots; entry = &slots[index]; }
        if (*entry == 0 || (**entry ^ 4) != 0) {
            *entry = object;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_003E6D68 */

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
/* localdecomp:start func_003E6DB0 */
/* Calls the virtual method at vtable +0x10 on each of the 12 objects registered in the manager's
   table. */
void gui_manager_update_image_sources(void *manager) {
    int i;
    GuiManager *gui = manager;
    GuiImageSource *entry;
    register GuiImageSourceVtable *vtable __asm__("$3");
    register void (*callback)(void *) __asm__("$2");

    for (i = 0; i < 12; i++) {
        entry = gui->container->slots[i];
        if (entry != 0) {
            vtable = entry->vtable;
            callback = vtable->callback;
            callback(entry);
        }
    }
}
/* localdecomp:end func_003E6DB0 */

/* localdecomp:start func_003E6E18 */
extern void gui_page_update(void *);
 
typedef struct { void *arr[5]; s32 idx; } GuiPageList;
 
/* Updates the manager's current context, if there is one. */
void gui_manager_update(void *manager) {
    GuiPageList *data = *(GuiPageList **)((u8 *)manager + 0x4);
    void *context = data->arr[data->idx];
    if (context != 0) {
        gui_page_update(context);
    }
}
/* localdecomp:end func_003E6E18 */

/* localdecomp:start func_003E6E50 */
typedef struct { u8 pad[0x64]; void (*fn[4])(void); s32 count; } GuiDeferredCalls;
typedef struct { s32 pad; GuiDeferredCalls *q; } GuiDeferredOwner;
/* Runs and clears the callbacks queued in the list at +0x64 of the manager's data. */
void gui_manager_run_deferred_calls(GuiDeferredOwner *manager) {
    s32 i;
    for (i = 0; i < manager->q->count; i++) {
        if (manager->q->fn[i]) {
            manager->q->fn[i]();
            manager->q->fn[i] = 0;
        }
    }
    manager->q->count = 0;
}
/* localdecomp:end func_003E6E50 */

/* localdecomp:start func_003E6EE0 */
typedef struct { u8 pad[0x50]; void (*fn[4])(void); s32 count; } GuiDeferredCalls2;
typedef struct { s32 pad; GuiDeferredCalls2 *q; } GuiDeferredOwner2;
/* Runs and clears the callbacks queued in the list at +0x50 of the manager's data. */
void gui_manager_run_deferred_calls_2(void *manager) {
    GuiDeferredOwner2 *gui = (GuiDeferredOwner2 *)manager;
    s32 i;
    for (i = 0; i < gui->q->count; i++) {
        if (gui->q->fn[i]) {
            gui->q->fn[i]();
            gui->q->fn[i] = 0;
        }
    }
    gui->q->count = 0;
}
/* localdecomp:end func_003E6EE0 */

/* localdecomp:start func_003E6F70 */
extern void gui_draw_begin_front();
extern void gui_page_draw(s32);
extern void gui_draw_end_front(void);
typedef struct { s32 a[5]; s32 idx; } GuiContextArray;
typedef struct { s32 pad; GuiContextArray *q; } GuiManagerContextRef;
/* Draws the manager's current context between the GUI draw begin and end routines. */
void gui_manager_draw(GuiManagerContextRef *manager) {
    s32 context; gui_draw_begin_front(manager); context = manager->q->a[manager->q->idx]; if (context) gui_page_draw(context); gui_draw_end_front();
}
/* localdecomp:end func_003E6F70 */
