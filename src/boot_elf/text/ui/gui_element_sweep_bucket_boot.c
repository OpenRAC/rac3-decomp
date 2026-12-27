#include "common.h"
#include "names/boot_elf.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3E5C60.c's earlier functions */
extern void *gui_page_get(s32 idx);

extern s32 gui_table_removed_marker[2];
extern CardScreenRecheckGuiManager gui_manager[];
extern void *gui_element_table_remove();
extern void *gui_manager_init();
extern s32 gui_manager_pool();
/* localdecomp:start func_003E6798 */
static __inline__ u8 ht_dead_003E6798(void *v) {
    s32 d = v == gui_table_removed_marker;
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
static __inline__ CardScreenRecheckGuiManager *inst_003E6798(void) {
    CardScreenRecheckGuiManager *p = gui_manager;
    CardScreenRecheckGuiManager *q;
    if (p->unk_04) q = p;
    else q = gui_manager_init(p);
    return q;
}
/* Sweep step for one element table bucket of a context: if the element in the bucket has no
   references left, removes it from the table, destroys it and returns its memory to GUI heap 1.
   Returns 1 when it freed one. */
s32 gui_element_free_if_unused(s32 context_index, s32 bucket) {
    u8 *context = gui_page_get(context_index);
    GuiElementTable *table = (GuiElementTable *)(context + 0x1C4);
    GuiPageReleaseRootView *element = ht_val_003E6798(table, bucket);
    GuiElementSweepBucketBootView *heap;
    if (element == 0) return 0;
    if (element->unk_00 == 0) {
        u32 id = ht_key_003E6798((GuiElementTable *)(context + 0x1C4), bucket);
        gui_element_table_remove((context + 0x1C4), id);
        element->vt->fn(element, 2);
        heap = (GuiElementSweepBucketBootView *)gui_manager_pool(inst_003E6798(), 1);
        heap->vt->fn(heap, element);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003E6798 */
