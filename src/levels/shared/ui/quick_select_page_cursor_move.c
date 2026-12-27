#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/quick_select_page_cursor_move.h"
#include "structs/weapon.h"
#include "structs/ui_types.h"

typedef struct ImageLoaderObject ImageLoaderObject;

/* declared by functions of L01_004838A0.c, which this file was cut from */
extern u8 item_weapon_rows[];
extern struct WeaponRow weapon_table_l01[];
extern u8 item_owned[];
extern s32 text_get(s32);
extern s32 libc_sprintf(char *, char *, ...);

/* localdecomp:start func_L01_00489060 */
extern void gui_element_set_position(s32 a, f32 x, f32 y);
extern void gui_element_set_visible_00489060(s32 a, s32 b);
extern s32 quick_select_cursor_grid_00489060;
extern s32 quick_select_cursor_column_00489060;
extern s32 quick_select_cursor_row_00489060;
extern f32 D_L01_001D8890_00489060;
extern f32 D_L01_001D8894_00489060;
extern f32 D_L01_001D8898_00489060;
extern f32 D_L01_001D889C_00489060;
extern f32 D_L01_001D88B0_00489060;
extern f32 D_L01_001D88B4_00489060;
extern f32 D_L01_001D88B8_00489060;
extern f32 D_L01_001D88BC_00489060;
__asm__(".extern D_L01_001D8894_00489060, 16");
__asm__(".extern D_L01_001D889C_00489060, 16");
__asm__(".extern D_L01_001D88B4_00489060, 16");
__asm__(".extern D_L01_001D88BC_00489060, 16");

/* Moves the quick select page's cursor over the selected cell, showing the cursor element of the
   current grid and hiding the other. */
void quick_select_page_cursor_move(void) {
    switch (quick_select_cursor_grid_00489060) {
    case 0:
        gui_element_set_position(0x19000E, D_L01_001D8890_00489060 + (f32)quick_select_cursor_column_00489060 * D_L01_001D8898_00489060, D_L01_001D8894_00489060 + (f32)quick_select_cursor_row_00489060 * D_L01_001D889C_00489060);
        gui_element_set_visible_00489060(0x19000E, 1);
        gui_element_set_visible_00489060(0x19000F, 0);
            break;
    case 1:
        gui_element_set_position(0x19000F, D_L01_001D88B0_00489060 + (f32)quick_select_cursor_column_00489060 * D_L01_001D88B8_00489060, D_L01_001D88B4_00489060 + (f32)quick_select_cursor_row_00489060 * D_L01_001D88BC_00489060);
        gui_element_set_visible_00489060(0x19000F, 1);
        gui_element_set_visible_00489060(0x19000E, 0);
        break;
    }
}
/* localdecomp:end func_L01_00489060 */

/* localdecomp:start func_L01_00489160 */
extern s32 quick_select_item_at(s32, s32, s32);
extern s32 gui_element_set_visible(s32, s32);
extern int libc_sprintf(char *, char *, ...);
extern s32 quick_select_cursor_grid;
extern s32 quick_select_cursor_column;
extern s32 quick_select_cursor_row;
extern char quick_select_ammo_text[8];
extern s32 item_ammo[];
extern char quick_select_title_text[];
extern char quick_select_hint_format[];
extern char quick_select_ammo_line_format[];
extern char quick_select_unowned_title_text[];
extern char quick_select_unowned_ammo_text[];

/* Writes the title and ammo strings for the item under the quick select cursor, with
   placeholders if it is not owned; the ammo line is hidden on the gadget grid. */
void quick_select_item_text_update(void) {
    s32 item = quick_select_item_at(quick_select_cursor_grid, quick_select_cursor_column, quick_select_cursor_row);

    if (quick_select_cursor_grid == 1) {
        gui_element_set_visible(0x190007, 0);
    } else {
        gui_element_set_visible(0x190007, 1);
    }
    if (item_owned[item]) {
        libc_sprintf(quick_select_title_text, quick_select_hint_format, text_get((((QuickSelectWeaponRow *)&weapon_table_l01) + item_weapon_rows[item])->unk_04));
        libc_sprintf(quick_select_ammo_text, quick_select_ammo_line_format, text_get(376), item_ammo[item], ((QuickSelectWeaponRow *)&weapon_table_l01)[item_weapon_rows[item]].unk_8A);
    } else {
        libc_sprintf(quick_select_title_text, quick_select_unowned_title_text);
        libc_sprintf(quick_select_ammo_text, quick_select_unowned_ammo_text);
    }
}
/* localdecomp:end func_L01_00489160 */
