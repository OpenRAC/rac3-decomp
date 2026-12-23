#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/quick_select_fill_slots.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 392F68.c's earlier functions */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void hud_widget_set_anim();
typedef struct { s32 pad0; s32 f4; s32 pad8[7]; s32 f24; s32 pad28[15]; s32 id; s32 f68; s32 pad6C[9]; } HudWidgetSlot;
extern HudWidgetSlot front_hud_widget_slots[];
extern s32 hud_anim_find(s32 key);

typedef struct { u8 pad[0x38]; u16 h38; u8 pad2[0xF0 - 0x3A]; } WeaponLabelRow;
typedef struct { s32 w0; u8 pad[0x14]; s32 w18; } QuickSelectSlotEntry;
extern s32 front_ring_slot_count;
extern s32 *ring_slot_tables;
extern s32 front_quick_select_slot_pages;
extern s32 quick_select_page;
extern s32 front_quick_select_items[2];
extern s32 front_quick_select_items_second[2];
extern u8 item_weapon_rows[];
extern WeaponLabelRow weapon_table[];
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
    WeaponLabelRow *row;

    front_ring_slot_count = 8;
    ring_slot_tables = &front_quick_select_slot_pages;
    items = ring ? front_quick_select_items_second : front_quick_select_items;
    quick_select_page = 0;
    for (i = 0; i < 8; i++) {
        row = &weapon_table[item_weapon_rows[items[i]]];
        front_quick_select_slots[i].w0 = row->h38;
        front_quick_select_slots[i].w18 = items[i];
    }
}
/* localdecomp:end func_00393B58 */
