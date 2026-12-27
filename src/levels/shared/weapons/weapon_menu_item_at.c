#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/weapons/weapon_menu_item_at.h"
#include "structs/globals_weapons.h"
#include "structs/weapon.h"
#include "structs/ui_types.h"

typedef struct ImageLoaderObject ImageLoaderObject;

/* localdecomp:start func_L01_00485A10 */
/* Returns the element id for grid index: even indices count up from even_base and odd ones from
   odd_base, one step per pair. */
s32 weapon_menu_element_id(s32 index, s32 even_base, s32 odd_base) {
    s32 is_odd = index % 2;
    if (is_odd) {
        even_base = odd_base;
    }
    return even_base + index / 2;
}
/* localdecomp:end func_L01_00485A10 */

/* localdecomp:start func_L01_00485A38 */
extern struct WeaponMenuGrid weapon_menu_grid[];

/* Returns the item in the weapon grid at column and row. */
int weapon_menu_item_at(int column, int row)
{
    return weapon_menu_grid[column * 2 + row].item;
}
/* localdecomp:end func_L01_00485A38 */

/* localdecomp:start func_L01_00485A60 */
/* Returns the grid index of column and row (column * 2 + row). */
s32 weapon_menu_grid_index(s32 column, s32 row) {
    return column * 2 + row;
}
/* localdecomp:end func_L01_00485A60 */

/* localdecomp:start func_L01_00485A70 */
extern u8 item_weapon_rows[];
extern struct WeaponRow weapon_table_l01[];
extern s32 weapon_menu_element_id(s32, s32, s32);
extern s32 gui_element_set_sprite(s32, s32);

/* Gives each of the 20 grid icons the sprite of its item's current weapon table row. */
void weapon_menu_set_icons(void) {
    s32 i;
    struct WeaponMenuGrid *entry = weapon_menu_grid;
    for (i = 0; i < 20; i++) {
        s32 element_id = weapon_menu_element_id(i, 0xE002D, 0xE0038);
        gui_element_set_sprite(element_id, (&weapon_table_l01[item_weapon_rows[entry->item]])->icon);
        entry++;
    }
}
/* localdecomp:end func_L01_00485A70 */

/* localdecomp:start func_L01_00485B18 */
extern s32 weapon_menu_row;
extern s32 weapon_menu_column;
extern f32 weapon_menu_grid_x;
extern f32 weapon_menu_column_step;
extern f32 weapon_menu_top_row_y;
extern f32 weapon_menu_bottom_row_y;
extern void gui_element_set_position(s32 a0, f32 a1, f32 a2);
/* Moves the cursor model over the selected grid cell. */
void weapon_menu_move_cursor(void) {
    f32 y;
    if (weapon_menu_row == 0) y = weapon_menu_top_row_y; else y = weapon_menu_bottom_row_y;
    gui_element_set_position(0xE000B, weapon_menu_grid_x + (f32)weapon_menu_column * weapon_menu_column_step, y);
}
/* localdecomp:end func_L01_00485B18 */

/* localdecomp:start func_L01_00485B68 */
extern struct WeaponRow weapon_table_l01_00485B68[];

/*
 * Returns the number the weapon menu shows for an item's strength (probably damage): the row's
 * float times 20, with further factors for some items that depend on the level.
 */
s32 weapon_menu_damage_stat(s32 item) {
    struct WeaponRow *row = &weapon_table_l01_00485B68[item_weapon_rows[item]];
    f32 damage = row->damage * 20.0f;
    s32 level = row->level;

    switch (item) {
    case 0x57:
        switch (level) {
        case 0:
            break;
        case 1:
            damage *= 1.25f;
            break;
        case 2:
            damage *= 1.5f;
            break;
        case 3:
            damage *= 4.0f;
            break;
        case 4: case 5: case 6: case 7:
            damage *= 10.0f;
            break;
        }
        break;
    case 0x15:
        switch (level) {
        case 0: case 1: case 2: case 3:
            damage *= 20.0f;
            break;
        case 4: case 5: case 6: case 7:
            damage *= 13.0f;
            break;
        }
        break;
    case 0x4F:
        switch (level) {
        case 0: case 1:
            break;
        case 2:
            damage += damage;
            break;
        case 3:
            damage *= 3.0f;
            break;
        case 4: case 5: case 6: case 7:
            damage *= 4.0f;
            break;
        }
        break;
    case 0x2F:
        damage *= 5.0f;
        break;
    case 0x10:
        switch (level) {
        case 4: case 5: case 6: case 7:
            damage += damage;
            break;
        }
        break;
    case 0x13:
        damage += damage;
        break;
    }
    return damage;
}
/* localdecomp:end func_L01_00485B68 */
