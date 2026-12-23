#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/quick_select_fill_slots.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */


typedef struct { u8 pad[0x38]; u16 h38; u8 pad2[0xF0 - 0x3A]; } WeaponLabelRow;
typedef struct { s32 w0; u8 pad[0x14]; s32 w18; } QuickSelectSlotEntry;
extern s32 ring_slot_count;
extern s32 *ring_slot_tables;
extern s32 quick_select_slot_pages;
extern s32 quick_select_page;
extern s32 quick_select_rings[2];
extern s32 front_quick_select_items_second[2];
extern u8 item_weapon_rows[];
extern WeaponLabelRow weapon_table[];
extern QuickSelectSlotEntry quick_select_slots[];
/* localdecomp:start func_00393F38 */
/* the copy of func_00393B58 */
__asm__(".extern D_001D9EE8_00393F38, 16");
__asm__(".extern D_001D9EF0_00393F38, 16");
__asm__(".extern D_001D4C60, 16");
__asm__(".extern D_001D4C80, 16");
__asm__(".extern D_001D5D40, 4");
__asm__(".extern D_001D5CAC, 4");
extern s32 front_quick_select_items_second_a00393F38[2] __asm__("D_001D4C80");
extern s32 quick_select_rings_a00393F38[2] __asm__("D_001D4C60");
/* Fills the eight quick-select slots from one of the two item rings (the second if ring is
   nonzero), with each item's icon from its weapon table row, and selects the first page. */
void quick_select_fill_slots(s32 ring) {
    s32 *items;
    s32 i;
    WeaponLabelRow *row;

    ring_slot_count = 8;
    ring_slot_tables = &quick_select_slot_pages;
    items = ring ? front_quick_select_items_second_a00393F38 : quick_select_rings_a00393F38;
    quick_select_page = 0;
    for (i = 0; i < 8; i++) {
        row = &weapon_table[item_weapon_rows[items[i]]];
        quick_select_slots[i].w0 = row->h38;
        quick_select_slots[i].w18 = items[i];
    }
}
/* localdecomp:end func_00393F38 */
