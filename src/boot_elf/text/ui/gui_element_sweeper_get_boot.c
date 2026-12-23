#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/gui_element_sweeper_get_boot.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void fill_words(void *, s32, s32);
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void fill_words();
extern void fill_words(void *, int, int);
/* --- end of declarations from other files --- */

/* declarations of 3E5C60.c's earlier functions */
extern void *gui_element_table_construct();
extern s32 gui_page_element_sweep(s32);
extern void gui_element_table_clear();

/* localdecomp:start func_003E68D0 */
extern s32 D_001D9650_003E68D0;
extern s32 D_001DA880_003E68D0;
extern s32 D_001DA894_003E68D0;
extern s32 D_001DA898_003E68D0;
extern s32 D_001DA8AC_003E68D0;
extern s32 D_001DA8B0_003E68D0;
extern s32 D_001DA8C4_003E68D0;
extern s32 D_001DA8C8_003E68D0;
extern s32 D_001DA8DC_003E68D0;
extern s32 D_001DA8E0_003E68D0;
extern s32 D_001DA8F4_003E68D0;

extern s32 *gui_sweep_init();
extern s32 gui_element_free_if_unused();
/* Returns the element sweep cursor at the given index from a four-entry table, building the five
   static cursors on first use (each covers all 0x400 buckets of one context). */
s32 gui_page_element_sweep(s32 index) {
    if (D_001DA894_003E68D0 == 0) {
        gui_sweep_init(&D_001DA880_003E68D0, 0, 0x3FF, 0, gui_element_free_if_unused);
        D_001DA894_003E68D0 = 1;
    }
    if (D_001DA8AC_003E68D0 == 0) {
        gui_sweep_init(&D_001DA898_003E68D0, 0, 0x3FF, 1, gui_element_free_if_unused);
        D_001DA8AC_003E68D0 = 1;
    }
    if (D_001DA8C4_003E68D0 == 0) {
        gui_sweep_init(&D_001DA8B0_003E68D0, 0, 0x3FF, 2, gui_element_free_if_unused);
        D_001DA8C4_003E68D0 = 1;
    }
    if (D_001DA8DC_003E68D0 == 0) {
        gui_sweep_init(&D_001DA8C8_003E68D0, 0, 0x3FF, 3, gui_element_free_if_unused);
        D_001DA8DC_003E68D0 = 1;
    }
    if (D_001DA8F4_003E68D0 == 0) {
        gui_sweep_init(&D_001DA8E0_003E68D0, 0, 0x3FF, 3, gui_element_free_if_unused);
        D_001DA8F4_003E68D0 = 1;
    }
    return ((s32 *)&D_001D9650_003E68D0)[index];
}
/* localdecomp:end func_003E68D0 */

/* localdecomp:start func_003E69F0 */
/* Empties an element hash table: zeroes its 0x400 entries and its count. */
void gui_element_table_clear(u8 *table) {
    fill_words((s32)(table + 8), 0, 0x2000);
    *(s32 *)(table + 4) = 0;
}
/* localdecomp:end func_003E69F0 */

/* localdecomp:start func_003E6A28 */
extern s32 *word_slot_clear(s32 *);
/* Constructs an element hash table and returns it. */
void *gui_element_table_construct(void *table) {
    word_slot_clear((s32 *)table);
    gui_element_table_clear(table);
    return table;
}
/* localdecomp:end func_003E6A28 */
