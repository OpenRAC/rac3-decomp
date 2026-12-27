#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/ui_types.h"

typedef struct ImageLoaderObject ImageLoaderObject;

/* declared by functions of L01_004838A0.c, which this file was cut from */
extern u8 item_owned[];
extern s32 gui_element_set_flags(s32, s32, s32);
extern void hud_weapon_xp_bar_set(s32, s32, f32, f32);
extern s32 text_get(s32);
extern s32 libc_sprintf(char *, char *, ...);
extern s32 quick_select_item_at(s32, s32, s32);
extern int libc_sprintf(char *, char *, ...);
extern s32 quick_select_cursor_grid;
extern s32 quick_select_cursor_column;
extern s32 quick_select_cursor_row;

/* localdecomp:start func_L01_004892C0 */
extern s32 weapon_menu_damage_stat(s32);
extern char quick_select_stat_text[8];
extern char quick_select_stat_format[];
extern char quick_select_stat_blank_format[];
extern f32 quick_select_info_box_width;
extern f32 quick_select_info_box_height;
extern f32 quick_select_box_corner_height;
__asm__(".extern D_L01_001D8848, 4");
__asm__(".extern D_L01_001D8838, 4");
__asm__(".extern D_L01_001D883C, 4");
__asm__(".extern D_L01_001D8818, 8");
__asm__(".extern D_L01_001D884C, 4");
__asm__(".extern D_L01_001D8850, 4");
__asm__(".extern D_L01_001D8878, 4");

/* Fills the quick select page's extra stat line (text 0x1604 and the figure from
   `weapon_menu_damage_stat`) and draws the progress bar of the selected weapon; both are left blank or
   hidden for gadgets and items not owned. */
void quick_select_stat_line_update(void) {
    s32 item;

    item = quick_select_item_at(quick_select_cursor_grid, quick_select_cursor_column, quick_select_cursor_row);
    if (quick_select_cursor_grid == 0 && item_owned[item] != 0) {
        libc_sprintf(quick_select_stat_text, quick_select_stat_format, text_get(0x1604), weapon_menu_damage_stat(item));
    } else {
        libc_sprintf(quick_select_stat_text, quick_select_stat_blank_format, text_get(0x1604));
    }
    item = quick_select_item_at(0, quick_select_cursor_column, quick_select_cursor_row);
    if (quick_select_cursor_grid == 0 && item_owned[item] != 0) {
        gui_element_set_flags(0x190009, 1, 1);
        hud_weapon_xp_bar_set(item, 0x190009, quick_select_info_box_width - 0.007f, quick_select_info_box_height - quick_select_box_corner_height * 2.0f);
    } else {
        gui_element_set_flags(0x190009, 1, 0);
    }
}
/* localdecomp:end func_L01_004892C0 */
