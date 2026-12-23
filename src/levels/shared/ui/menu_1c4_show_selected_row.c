#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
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

/* localdecomp:start func_L01_0049E380 */

extern s32 menu_1c4_selected_row;
extern s32 menu_1c4_current_picture_id;
extern Menu1c4RowText menu_1c4_rows[];
extern s32 text_get(s32);
extern s32 gui_element_set_text(s32, s32);
extern void gui_element_set_sprite(s32, s32);
extern void gui_element_set_visible(s32, s32);

/* Shows the description and picture of the selected row. */
void menu_1c4_show_selected_row(void)
{
    if (menu_1c4_selected_row >= 0) {
        gui_element_set_text(0x500008, text_get(menu_1c4_rows[menu_1c4_selected_row].f4));
        gui_element_set_sprite(0x500003, menu_1c4_rows[menu_1c4_selected_row].f8 + 1);
        gui_element_set_visible(menu_1c4_current_picture_id, 1);
    }
}
/* localdecomp:end func_L01_0049E380 */
