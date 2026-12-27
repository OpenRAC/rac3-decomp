#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/hud_ammo_item.h"
#include "structs/hero.h"
#include "structs/globals_ui.h"
#include "structs/weapon.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
s32 hud_anim_find(s32);
extern void hud_gauge_show();


extern struct Hero hero;
extern u8 item_weapon_rows[];
extern struct WeaponRow weapon_table[];
/* localdecomp:start func_00396690 */
/*
 * Returns the hero's current item (at hero+0x1228) if the weapon row of its current level has a
 * nonzero field (probably its ammo use) and the hero byte is zero, otherwise 0.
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
/* localdecomp:end func_00396690 */

extern u8 D_001D5EA4;
extern s32 D_001D5E98;
extern s32 item_ammo[];
extern struct WeaponRow weapon_table_003966D8[];
extern s32 hud_ammo_item(void);
extern void set_animation_parameter_copy(s32 id, s32 v);
extern void hud_counter_init_small();
extern void hud_ammo_widget_update();
extern s32 hud_widget_draw_nothing_front(void);
extern void hud_counter_init_timed();
extern s32 hud_bar_draw();
/* localdecomp:start func_003966D8 */
/* from boot_elf's `hud_gauge_show` */
__asm__(".extern D_001D5E98, 4");
__asm__(".extern D_001D5EA4, 1");
extern s32 front_hud_widget_set();
extern void hud_counter_update();
extern s32 front_hud_gauge_item[] __attribute__((section(".sdata")));

/*
 * Keeps the gauge in HUD widget slot 0 up to date: the ammo counter for the current item if it has
 * one, or else, while the hero byte is 2, a bar for the value at hero+0x1A84 (maximum 200).
 * Otherwise releases the earlier widget so it can fade out.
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
    weapon_row = &weapon_table_003966D8[*item_level];
    label = weapon_row->icon;
    valid = weapon_row->is_weapon;
    if (item != 0 && valid != 0) {
        front_hud_gauge_item[0] = item;
        front_hud_gauge_item[1] = ((s32 (*)())front_hud_widget_set)(0x10, label,
            hud_counter_init_small, hud_ammo_widget_update, hud_widget_draw_nothing_front,
            &item_ammo[item], weapon_table_003966D8[*item_level].max_ammo);
        return;
    }
    hero_base = &hero;
    if (hero_base->body_kind == 2) {
        if (front_hud_gauge_item[1] != -1) {
            set_animation_parameter_copy(front_hud_gauge_item[1], 0);
            front_hud_gauge_item[1] = -1;
        }
        hero_base->unk_1A88 = ((s32 (*)())front_hud_widget_set)(0x10, 0xFFFF,
            hud_counter_init_timed, hud_counter_update, hud_bar_draw, &hero_base->hand_history[14][2].y, 0xC8);
    } else if (front_hud_gauge_item[1] != -1) {
        set_animation_parameter_copy(front_hud_gauge_item[1], 0);
        front_hud_gauge_item[1] = -1;
    }
}
/* localdecomp:end func_003966D8 */
