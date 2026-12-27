#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/hud_ammo_item.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/globals_ui.h"
#include "structs/pad.h"
#include "structs/weapon.h"
#include "structs/ui_types.h"
#include "structs/globals_render.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void hud_widgets_draw(void);
/* --- end of declarations from other files --- */

/* declarations of 38E1F8.c's earlier functions (tools/port_from_us.py) */
extern s32 game_mode;
extern u8 gfx_clear_packet_ref[], gfx_clear_packet_copy_ref[];
extern s32 front_hud_widget_set();
s32 hud_anim_find(s32);
extern u8 item_weapon_rows[];
extern void hud_gauge_show();

/* localdecomp:start func_00396A70 */
extern struct Hero hero;
extern struct WeaponRow weapon_table[];
/*
 * Returns the hero's current item (at hero+0x1228) if the row of its current level has a nonzero
 * field and the hero byte is zero, otherwise 0. The caller treats a nonzero result as the item
 * whose ammo to show.
 */
s32 hud_ammo_item(void) {
    struct Hero *hero_base = &hero;
    s32 item = hero_base->item_slots[0].item;
    u8 hero_flag = hero_base->body_kind;
    u8 *item_level = (u8 *)item_weapon_rows + item;
    struct WeaponRow *weapons = weapon_table;
    if (weapons[*item_level].round_price == 0) {
        item = 0;
    }
    if (hero_flag != 0) {
        item = 0;
    }
    return item;
}
/* localdecomp:end func_00396A70 */

extern u8 D_001D5EA4;
extern s32 D_001D5E98;
extern s32 item_ammo[];
extern struct WeaponRow weapon_table_00396AB8[];
extern void set_animation_parameter_copy(s32 id, s32 v);
extern void hud_counter_init_small();
extern void hud_ammo_widget_update();
extern s32 hud_widget_draw_nothing_front(void);
extern void hud_counter_init_timed();
extern s32 hud_bar_draw();
/* localdecomp:start func_00396AB8 */
__asm__(".extern D_001D5E98, 4");
__asm__(".extern D_001D5EA4, 1");
extern void hud_counter_update();
extern s32 hud_gauge_item[] __attribute__((section(".sdata")));

/*
 * Keeps the gauge in HUD widget slot 0 up to date: the ammo counter for the current item if it has
 * one, or else a second gauge (value at hero+0x1A84, maximum 200) while the hero byte is 2.
 * Otherwise releases the previous widget so it can fade out.
 */
void hud_gauge_show(void)
{
    s32 item;
    struct Hero *hero_base;
    struct WeaponRow *weapon_row;
    s32 valid;
    u16 label;
    u8 *item_level;
    if (D_001D5EA4 != 0) return;
    if (D_001D5E98 != 0) return;
    item = hud_ammo_item();
    item_level = item_weapon_rows + item;
    weapon_row = &weapon_table_00396AB8[*item_level];
    label = weapon_row->icon;
    valid = weapon_row->is_weapon;
    if (item != 0 && valid != 0) {
        hud_gauge_item[0] = item;
        hud_gauge_item[1] = ((s32 (*)())front_hud_widget_set)(0x10, label,
            hud_counter_init_small, hud_ammo_widget_update, hud_widget_draw_nothing_front,
            &item_ammo[item], weapon_table_00396AB8[*item_level].max_ammo);
        return;
    }
    hero_base = &hero;
    if (hero_base->body_kind == 2) {
        if (hud_gauge_item[1] != -1) {
            /* Clearing the widget's flags drops the keep-on-screen bit, so it fades out. */
            set_animation_parameter_copy(hud_gauge_item[1], 0);
            hud_gauge_item[1] = -1;
        }
        hero_base->unk_1A88 = ((s32 (*)())front_hud_widget_set)(0x10, 0xFFFF,
            hud_counter_init_timed, hud_counter_update, hud_bar_draw, &hero_base->hand_history[14][2].y, 0xC8);
    } else if (hud_gauge_item[1] != -1) {
        set_animation_parameter_copy(hud_gauge_item[1], 0);
        hud_gauge_item[1] = -1;
    }
}
/* localdecomp:end func_00396AB8 */

extern HudWidgetDraw hud_widget_slots[];
extern s32 front_gui_hidden;
extern s32 letterbox_active;
extern s32 hud_draw_depth;
extern s32 hud_fade_level_timer;
extern s32 hud_fade_level;
extern s32 D_001D9E00;
/* localdecomp:start func_00396C18 */
extern s32 clank_ring_choice_7_available;
/* Draws the HUD widgets by calling each of the 13 slots' draw handlers, then steps a level
   between 0 and 0x80 up while the timer `hud_fade_level_timer` runs and down afterwards. Does nothing but
   clear a flag while `front_gui_hidden` or `letterbox_active` is set. */
void hud_widgets_draw(void) {
    HudWidgetDraw *widget;
    s32 i;
    if (front_gui_hidden || letterbox_active) {
        (&clank_ring_choice_7_available)[1] = 0;
        return;
    }
    /* Depth value that the 2D drawing routines put in their vertices. */
    hud_draw_depth = 0xFFFFF0;
    widget = hud_widget_slots;
    for (i = 12; i >= 0; i--) {
        if (widget->draw) widget->draw(widget);
        widget++;
    }
    if (hud_fade_level_timer || hud_fade_level) {
        if (game_mode == 0) {
            if (hud_fade_level_timer) {
                hud_fade_level += 0x12;
                if (hud_fade_level > 0x80) hud_fade_level = 0x80;
            } else {
                hud_fade_level -= 0x12;
                if (hud_fade_level < 0) hud_fade_level = 0;
            }
            if (hud_fade_level_timer) hud_fade_level_timer = hud_fade_level_timer - 1;
            if (hud_fade_level_timer == 1000) hud_fade_level_timer = 0;
            return;
        }
    }
    D_001D9E00 = 100;
}
/* localdecomp:end func_00396C18 */
