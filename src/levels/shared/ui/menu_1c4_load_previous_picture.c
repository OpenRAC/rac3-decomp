#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

typedef struct {
    u8 pad0[0x34];
    u16 f34;
    u8 pad36[0xB2 - 0x36];
    s16 fB2;
    u8 padB4[0x100 - 0xB4];
} GameModeHandlerLeaveMoby;

typedef struct {
    u8 pad0[0x4954];
    s32 f4954;
    u8 pad1[0x4B90 - 0x4958];
    u8 f4B90[1];
    u8 pad2[0x6D28 - 0x4B91];
    u8 fX[1];
} MenuDiscTableView;
typedef struct ImageLoader ImageLoader;
typedef struct { u8 p0[0xC]; void (*fn)(ImageLoader *); } ImageLoaderVtable;
struct ImageLoader { s32 w0; ImageLoaderVtable *vt; };
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 pad[3];
} Menu1c4RowText;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    u8 f14;
    u8 pad[3];
} Menu1c4RowView;
typedef struct { u8 b[16]; } PauseOptionsScreenTable;
typedef struct {
    s32 v[12][3];
} OptionsButtonLabels;
typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 xC;
    s32 x10;
    u8 x14;
    u8 pad[3];
} UnlockMenuRow;
typedef struct {
    s32 offset;
    s32 data;
    u16 size;
    s16 kind;
    s16 arg1;
    s16 arg0;
} GuiLayoutEntry;
typedef struct {
    s32 count;
    GuiLayoutEntry entries[1];
} GuiLayoutTable;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    u8 fC;
    u8 pad[11];
} Menu1c4RowPictureView;

/* declared by functions of L01_0049E000.c, which this file was cut from */
extern s32 menu_1c4_selected_row;
extern Menu1c4RowText menu_1c4_rows[];
extern void gui_element_set_sprite(s32, s32);

/* localdecomp:start func_L01_0049E5C0 */
extern Menu1c4RowText menu_1c4_rows[];

extern s32 menu_1c4_selected_row;
extern s32 menu_1c4_locked_rows_browsable;
extern s32 menu_1c4_next_picture_id;
extern void gui_element_set_sprite(s32, s32);

/* Finds the next row after the selected one that can be shown and gives its picture to the
   next-picture element. */
void menu_1c4_load_next_picture(void) {
    Menu1c4RowView *row;
    s32 searching;

    row = &((Menu1c4RowView *)&menu_1c4_rows)[menu_1c4_selected_row];
    searching = 1;
    do {
        row++;
        if (row->f0 == 0) {
            searching = 0;
        } else if (row->f14 != 0 || menu_1c4_locked_rows_browsable != 0) {
            searching = 0;
            gui_element_set_sprite(menu_1c4_next_picture_id, row->f8 + 1);
        }
    } while (searching);
}
/* localdecomp:end func_L01_0049E5C0 */

/* localdecomp:start func_L01_0049E648 */
extern s32 menu_1c4_locked_rows_browsable;
extern s32 menu_1c4_selected_row;
extern s32 menu_1c4_previous_picture_id;
extern void gui_element_set_sprite(s32, s32);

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
            if (((Menu1c4RowView *)((u8 *)&menu_1c4_rows_picture_field + row_offset - 8))->f14 != 0 || menu_1c4_locked_rows_browsable != 0) {
                searching = 0;
                gui_element_set_sprite(menu_1c4_previous_picture_id, ((Menu1c4RowPictureView *)((u8 *)&menu_1c4_rows_picture_field + row_offset))->f0 + 1);
            }
        }
        row_offset -= 24;
    } while (searching);
}
/* localdecomp:end func_L01_0049E648 */

LINKER_REMNANT("asm/levels", func_L01_0049E6F0);
