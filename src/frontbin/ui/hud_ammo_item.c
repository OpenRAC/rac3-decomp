#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/hud_ammo_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void hud_widgets_draw(void);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
typedef struct { u16 x0; u16 x2; u16 x4; u8 x6; u8 x7; } HudAnimDef;
extern HudAnimDef *hud_anim_defs[];
s32 hud_anim_find(s32);
extern void hud_gauge_show();


typedef struct {
    u8 pad[0x84];
    u16 f84;
    u8 pad2[0xF0 - 0x86];
} WeaponHudRow;
extern u8 hero[];
extern u8 item_weapon_rows[];
extern WeaponHudRow weapon_table[];
/* localdecomp:start func_00396690 */
/* Returns the hero's current item (at hero+0x1228) if the weapon row of its current level has a
   nonzero field at +0x84 (probably its ammo use) and the hero byte at +0x25E4 is zero, otherwise
   0. */
s32 hud_ammo_item(void) {
    u8 *hero_base = hero;
    s32 item = *(s32 *)(hero_base + 0x1228);
    u8 hero_flag = hero_base[0x25E4];
    u8 *item_level = (u8 *)item_weapon_rows + item;
    WeaponHudRow *weapons = weapon_table;
    if (weapons[*item_level].f84 == 0) {
        item = 0;
    }
    if (hero_flag != 0) {
        item = 0;
    }
    return item;
}
/* localdecomp:end func_00396690 */

typedef struct {
    u8 f0;
    u8 p1[0x37];
    u16 f38;
    u8 p3A[0x50];
    u16 max_ammo;
    u8 p8C[0xF0 - 0x8C];
} WeaponTableRow;
extern u8 D_001D5EA4;
extern s32 D_001D5E98;
extern s32 front_hud_gauge_item;
extern s32 front_hud_gauge_widget_id;
extern u8 hero[];
extern u8 item_weapon_rows[];
extern s32 item_ammo[];
extern WeaponTableRow weapon_table_003966D8[];
extern s32 hud_ammo_item(void);
extern void set_animation_parameter_copy(s32 id, s32 v);
extern void hud_counter_init_small();
extern void hud_ammo_widget_update();
extern s32 hud_widget_draw_nothing_front(void);
extern void hud_counter_init_timed();
extern s32 hud_bar_draw();
/* localdecomp:start func_003966D8 */
/* from boot_elf's func_00396AB8 */
__asm__(".extern D_001D5E98, 4");
__asm__(".extern D_001D5EA4, 1");
extern s32 front_hud_widget_set();
extern void hud_counter_update();
extern s32 front_hud_gauge_item_003966D8[] __attribute__((section(".sdata")));

/* Keeps the gauge in HUD widget slot 0 up to date: the ammo counter for the current item if it
   has one, or else, while the hero byte at +0x25E4 is 2, a bar for the value at hero+0x1A84
   (maximum 200). Otherwise releases the earlier widget so it can fade out. */
void hud_gauge_show(void)
{
    s32 item;
    u8 *hero_base;
    WeaponTableRow *weapon_row;
    s32 valid;
    u16 label;
    u8 *item_level;
    if (D_001D5EA4 != 0) return;
    if (D_001D5E98 != 0) return;
    item = hud_ammo_item();
    item_level = item_weapon_rows + item;
    weapon_row = &weapon_table_003966D8[*item_level];
    label = weapon_row->f38;
    valid = weapon_row->f0;
    if (item != 0 && valid != 0) {
        front_hud_gauge_item_003966D8[0] = item;
        front_hud_gauge_item_003966D8[1] = ((s32 (*)())front_hud_widget_set)(0x10, label,
            hud_counter_init_small, hud_ammo_widget_update, hud_widget_draw_nothing_front,
            &item_ammo[item], weapon_table_003966D8[*item_level].max_ammo);
        return;
    }
    hero_base = hero;
    if (hero_base[0x25E4] == 2) {
        if (front_hud_gauge_item_003966D8[1] != -1) {
            set_animation_parameter_copy(front_hud_gauge_item_003966D8[1], 0);
            front_hud_gauge_item_003966D8[1] = -1;
        }
        *(u16 *)(hero_base + 0x1A88) = ((s32 (*)())front_hud_widget_set)(0x10, 0xFFFF,
            hud_counter_init_timed, hud_counter_update, hud_bar_draw, hero_base + 0x1A84, 0xC8);
    } else if (front_hud_gauge_item_003966D8[1] != -1) {
        set_animation_parameter_copy(front_hud_gauge_item_003966D8[1], 0);
        front_hud_gauge_item_003966D8[1] = -1;
    }
}
/* localdecomp:end func_003966D8 */
