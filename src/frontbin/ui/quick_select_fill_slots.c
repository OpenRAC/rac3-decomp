#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/quick_select_fill_slots.h"
#include "structs/globals_ui.h"
#include "structs/weapon.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 392F68.c's earlier functions */

extern s32 front_ring_slot_count;
extern s32 *ring_slot_tables;
extern s32 front_quick_select_slot_pages;
extern s32 quick_select_page;
extern s32 front_quick_select_items[2];
extern s32 front_quick_select_items_second[2];
extern u8 item_weapon_rows[];
extern struct WeaponRow weapon_table[];
extern QuickSelectSlotEntry front_quick_select_slots[];
/* localdecomp:start func_00393B58 */
__asm__(".extern D_001D9EE8_00393B58, 16");
__asm__(".extern D_001D9EF0_00393B58, 16");
__asm__(".extern D_1D4C60, 16");
__asm__(".extern D_1D4C80, 16");
__asm__(".extern D_001D5D40, 4");
__asm__(".extern D_001D5CAC, 4");
/* Fills the eight quick-select slots from one of the two item rings (the second if ring is
   nonzero), with each item's icon from its weapon table row, and selects the first page. */
void quick_select_fill_slots(s32 ring) {
    s32 *items;
    s32 i;
    struct WeaponRow *row;

    front_ring_slot_count = 8;
    ring_slot_tables = &front_quick_select_slot_pages;
    items = ring ? front_quick_select_items_second : front_quick_select_items;
    quick_select_page = 0;
    for (i = 0; i < 8; i++) {
        row = &weapon_table[item_weapon_rows[items[i]]];
        front_quick_select_slots[i].icon = row->icon;
        front_quick_select_slots[i].unk_18 = items[i];
    }
}
/* localdecomp:end func_00393B58 */
