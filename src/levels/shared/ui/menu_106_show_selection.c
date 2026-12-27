#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"


/* declared by functions of L01_004A1910.c, which this file was cut from */
extern struct Menu106Rows menu_106_rows[];
extern s32 menu_106_selected_row;

/* localdecomp:start func_L01_004A1E18 */
extern void gui_element_set_sprite(s32, s32);
extern void gui_element_set_visible(s32, s32);
extern s32 *list_widget_get(s32);
extern s32 list_widget_selected_row(s32 *);
extern s32 text_get(s32);
extern s32 gui_element_set_text(s32, s32);
extern s32 menu_106_shown_row;
extern s32 menu_106_picture_delay;
extern char menu_106_locked_description[];

/* Follows the list selection: shows the row's label and description, or a locked placeholder,
   and after 30 frames on the same row shows its picture (hidden when locked). */
void menu_106_show_selection(void) {
    menu_106_selected_row = list_widget_selected_row(list_widget_get(0));
    if (menu_106_selected_row < 0) {
        return;
    }
    if (menu_106_shown_row != menu_106_selected_row) {
        if (menu_106_rows[menu_106_selected_row].enabled) {
            gui_element_set_text(0x570005, text_get(menu_106_rows[menu_106_selected_row].state));
            gui_element_set_text(0x570006, text_get(menu_106_rows[menu_106_selected_row].unk_04));
        } else {
            gui_element_set_text(0x570005, text_get(456));
            gui_element_set_text(0x570006, (s32)menu_106_locked_description);
        }
        menu_106_picture_delay = 30;
    }
    if (menu_106_picture_delay != 0) {
        if (--menu_106_picture_delay == 0) {
            if (menu_106_rows[menu_106_selected_row].enabled) {
                ((s32 (*)(s32, s32))gui_element_set_sprite)(0x570009, menu_106_rows[menu_106_selected_row].unk_08 + 1);
                ((s32 (*)(s32, s32))gui_element_set_visible)(0x570009, 1);
            } else {
                ((s32 (*)(s32, s32))gui_element_set_visible)(0x570009, 0);
            }
        }
    }
    menu_106_shown_row = menu_106_selected_row;
}
/* localdecomp:end func_L01_004A1E18 */
