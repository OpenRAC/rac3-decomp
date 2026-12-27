#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"


/* localdecomp:start func_L01_0049E380 */

extern s32 menu_1c4_selected_row;
extern s32 menu_1c4_current_picture_id;
extern struct Menu1c4Rows menu_1c4_rows[];
extern s32 text_get(s32);
extern s32 gui_element_set_text(s32, s32);
extern void gui_element_set_sprite(s32, s32);
extern void gui_element_set_visible(s32, s32);

/* Shows the description and picture of the selected row. */
void menu_1c4_show_selected_row(void)
{
    if (menu_1c4_selected_row >= 0) {
        gui_element_set_text(0x500008, text_get(menu_1c4_rows[menu_1c4_selected_row].unk_04));
        gui_element_set_sprite(0x500003, menu_1c4_rows[menu_1c4_selected_row].unk_08 + 1);
        gui_element_set_visible(menu_1c4_current_picture_id, 1);
    }
}
/* localdecomp:end func_L01_0049E380 */
