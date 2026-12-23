#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/gui_element_sweep_bucket_boot.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 3E5C60.c's earlier functions */
extern void *gui_page_get(s32 idx);

typedef struct { u32 key; void *val; } GuiElementTableEntry;
typedef struct { s32 f0; s32 n; GuiElementTableEntry e[0x400]; } GuiElementTable;
typedef struct { s32 f0; s32 f4; struct { s32 pad[2]; void (*fn)(void *, s32); } *vt; } O_3E0E90;
typedef struct { struct { s32 pad[3]; void (*fn)(void *, void *); } *vt; } M_3E0E90;
typedef struct { s32 f0; s32 x4; } GuiManager;
extern s32 gui_table_removed_marker[2];
extern GuiManager gui_manager[];
extern void *gui_element_table_remove();
extern void *gui_manager_init();
extern s32 gui_manager_pool();
/* localdecomp:start func_003E6798 */
static __inline__ u8 ht_dead_003E6798(void *v) {
    s32 d = v == (void *)gui_table_removed_marker;
    if (v == 0) return 1;
    return d;
}
static __inline__ void *ht_val_003E6798(GuiElementTable *t, s32 i) {
    if (!ht_dead_003E6798(t->e[i].val) && i < 0x400) return t->e[i].val;
    return 0;
}
static __inline__ u32 ht_key_003E6798(GuiElementTable *t, s32 i) {
    if (!ht_dead_003E6798(t->e[i].val) && i < 0x400) return t->e[i].key;
    return 0;
}
static __inline__ GuiManager *inst_003E6798(void) {
    GuiManager *p = gui_manager;
    GuiManager *q;
    if (p->x4) q = p;
    else q = gui_manager_init(p);
    return q;
}
/* Sweep step for one element table bucket of a context: if the element in the bucket has no
   references left, removes it from the table, destroys it and returns its memory to GUI heap 1.
   Returns 1 when it freed one. */
s32 gui_element_free_if_unused(s32 context_index, s32 bucket) {
    u8 *context = gui_page_get(context_index);
    GuiElementTable *table = (GuiElementTable *)(context + 0x1C4);
    O_3E0E90 *element = ht_val_003E6798(table, bucket);
    M_3E0E90 *heap;
    if (element == 0) return 0;
    if (element->f0 == 0) {
        u32 id = ht_key_003E6798((GuiElementTable *)(context + 0x1C4), bucket);
        gui_element_table_remove((GuiElementTable *)(context + 0x1C4), id);
        element->vt->fn(element, 2);
        heap = (M_3E0E90 *)gui_manager_pool(inst_003E6798(), 1);
        heap->vt->fn(heap, element);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003E6798 */
