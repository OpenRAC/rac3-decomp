#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"



typedef struct {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    u8 unk_0C;
    u8 pad[11];
} Menu1c4RowPictureView;

/* declared by functions of L01_0049E000.c, which this file was cut from */
extern s32 menu_1c4_selected_row;
extern struct Menu1c4Rows menu_1c4_rows[];
extern void gui_element_set_sprite(s32, s32);

/* localdecomp:start func_L01_0049E5C0 */

extern s32 menu_1c4_locked_rows_browsable;
extern s32 menu_1c4_next_picture_id;

/* Finds the next row after the selected one that can be shown and gives its picture to the
   next-picture element. */
void menu_1c4_load_next_picture(void) {
    struct Menu1c4Rows *row;
    s32 searching;

    row = &((struct Menu1c4Rows *)&menu_1c4_rows)[menu_1c4_selected_row];
    searching = 1;
    do {
        row++;
        if (row->label_id == 0) {
            searching = 0;
        } else if (row->flag != 0 || menu_1c4_locked_rows_browsable != 0) {
            searching = 0;
            gui_element_set_sprite(menu_1c4_next_picture_id, row->unk_08 + 1);
        }
    } while (searching);
}
/* localdecomp:end func_L01_0049E5C0 */

/* localdecomp:start func_L01_0049E648 */
extern s32 menu_1c4_previous_picture_id;

extern Menu1c4RowPictureView menu_1c4_rows_picture_field[];

/* Finds the nearest row before the selected one that can be shown and gives its picture to the
   previous-picture element. */
void menu_1c4_load_previous_picture(void) {
    s32 searching = 1;
    s32 i = menu_1c4_selected_row;
    s32 row_offset = i * 24;

    row_offset -= 24;

    do {
        i--;
        if (i < 0) {
            searching = 0;
        } else {
            if (((struct Menu1c4Rows *)((u8 *)&menu_1c4_rows_picture_field + row_offset - 8))->flag != 0 || menu_1c4_locked_rows_browsable != 0) {
                searching = 0;
                gui_element_set_sprite(menu_1c4_previous_picture_id, ((Menu1c4RowPictureView *)((u8 *)&menu_1c4_rows_picture_field + row_offset))->unk_00 + 1);
            }
        }
        row_offset -= 24;
    } while (searching);
}
/* localdecomp:end func_L01_0049E648 */

LINKER_REMNANT("asm/levels", func_L01_0049E6F0);
