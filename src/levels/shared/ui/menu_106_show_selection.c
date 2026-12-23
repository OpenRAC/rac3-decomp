#include "common.h"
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

/* declared by functions of L01_004A1910.c, which this file was cut from */
extern UnlockMenuRow menu_106_rows[];
extern s32 menu_106_selected_row;

/* localdecomp:start func_L01_004A1E18 */
extern void gui_element_set_sprite(s32, s32);
extern void gui_element_set_visible(s32, s32);
extern s32 *list_widget_get(s32);
extern s32 list_widget_selected_row(s32 *);
extern s32 text_get(s32);
extern s32 gui_element_set_text(s32, s32);
extern s32 menu_106_selected_row;
extern s32 menu_106_shown_row;
extern s32 menu_106_picture_delay;
extern UnlockMenuRow menu_106_rows[];
extern char menu_106_locked_description[];

/* Follows the list selection: shows the row's label and description, or a locked placeholder,
   and after 30 frames on the same row shows its picture (hidden when locked). */
void menu_106_show_selection(void) {
    menu_106_selected_row = list_widget_selected_row(list_widget_get(0));
    if (menu_106_selected_row < 0) {
        return;
    }
    if (menu_106_shown_row != menu_106_selected_row) {
        if (menu_106_rows[menu_106_selected_row].x14) {
            gui_element_set_text(0x570005, text_get(menu_106_rows[menu_106_selected_row].x0));
            gui_element_set_text(0x570006, text_get(menu_106_rows[menu_106_selected_row].x4));
        } else {
            gui_element_set_text(0x570005, text_get(456));
            gui_element_set_text(0x570006, (s32)menu_106_locked_description);
        }
        menu_106_picture_delay = 30;
    }
    if (menu_106_picture_delay != 0) {
        if (--menu_106_picture_delay == 0) {
            if (menu_106_rows[menu_106_selected_row].x14) {
                ((s32 (*)(s32, s32))gui_element_set_sprite)(0x570009, menu_106_rows[menu_106_selected_row].x8 + 1);
                ((s32 (*)(s32, s32))gui_element_set_visible)(0x570009, 1);
            } else {
                ((s32 (*)(s32, s32))gui_element_set_visible)(0x570009, 0);
            }
        }
    }
    menu_106_shown_row = menu_106_selected_row;
}
/* localdecomp:end func_L01_004A1E18 */
