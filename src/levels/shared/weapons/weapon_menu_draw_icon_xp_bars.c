#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/weapons/weapon_menu_draw_icon_xp_bars.h"
#include "structs/globals_weapons.h"
#include "structs/ui_types.h"

typedef struct ImageLoaderObject ImageLoaderObject;

/* declared by functions of L01_004838A0.c, which this file was cut from */
extern struct WeaponMenuGrid weapon_menu_grid[];
extern s32 weapon_menu_element_id(s32, s32, s32);
extern s32 weapon_menu_row;
extern s32 weapon_menu_column;

/* localdecomp:start func_L01_004861C0 */
extern f32 weapon_menu_xp_bar_width;
extern f32 weapon_menu_xp_bar_height;
extern u8 item_owned[];
extern int weapon_menu_item_at(int, int);
extern void gui_element_set_flags(s32, s32, s32);
extern void hud_weapon_xp_bar_set(s32, s32, f32, f32);

/* Draws the experience bar of the selected weapon in the info panel, or hides it when the item
   is not owned. */
void weapon_menu_draw_xp_bar(void) {
    s32 item;

    item = weapon_menu_item_at(weapon_menu_column, weapon_menu_row);
    if (item_owned[item] != 0) {
        gui_element_set_flags(0xE0009, 1, 1);
        hud_weapon_xp_bar_set(item, 0xE0009, weapon_menu_xp_bar_width, weapon_menu_xp_bar_height);
    } else {
        gui_element_set_flags(0xE0009, 1, 0);
    }
}
/* localdecomp:end func_L01_004861C0 */

/* localdecomp:start func_L01_00486248 */
extern f32 weapon_menu_icon_bar_width;
extern f32 weapon_menu_icon_bar_height;
extern int weapon_menu_item_at_00486248(int, int);
extern void gui_element_set_flags_00486248(s32, s32, s32);
extern void hud_weapon_xp_bar_set_00486248(s32, s32, f32, f32);

/* Draws the experience bar under each owned item in the 10 by 2 grid and hides the others. */
void weapon_menu_draw_icon_xp_bars(void) {
    int row;
    int column;
    int item;
    int first_id;
    int element_id;

    for (row = 0; row < 2; row++) {
        first_id = 0xE004E;
        if (row == 0) {
            first_id = 0xE0043;
        }
        for (column = 0; column < 10; column++) {
            element_id = first_id + column;
            item = weapon_menu_item_at_00486248(column, row);
            if (item_owned[item] != 0) {
                gui_element_set_flags_00486248(element_id, 1, 1);
                hud_weapon_xp_bar_set_00486248(item, element_id, weapon_menu_icon_bar_width, weapon_menu_icon_bar_height);
            } else {
                gui_element_set_flags_00486248(element_id, 1, 0);
            }
        }
    }
}
/* localdecomp:end func_L01_00486248 */

/* localdecomp:start func_L01_00486340 */


/* Shows the grid icons of owned items and hides the rest. */
void weapon_menu_show_owned_icons(void) {
    s32 i;
    for (i = 0; i < 20; i++) {
        s32 element_id = weapon_menu_element_id(i, 0xE002D, 0xE0038);
        if (item_owned[((struct WeaponMenuGrid *)&weapon_menu_grid)[i].item]) {
            gui_element_set_flags(element_id, 1, 1);
        } else {
            gui_element_set_flags(element_id, 1, 0);
        }
    }
}
/* localdecomp:end func_L01_00486340 */
