#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/menu_106_list_create.h"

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
} Ent_0049AB20;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    u8 f14;
    u8 pad[3];
} S_2EC7A8;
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
} S_2EC760_0049E648;

/* declared by functions of L01_004A1910.c, which this file was cut from */
extern UnlockMenuRow menu_106_rows[];
extern s32 *list_widget_get(s32);
extern s32 text_get(s32);

/* localdecomp:start func_L01_004A1F78 */
typedef struct { s32 buffer_size; s32 cell_buffer; s32 parent_id; s32 row_count; s32 visible_rows; s32 column_count; f32 text_scale; f32 top_y; f32 row_spacing; f32 column_x[4]; f32 a34[4]; f32 a44[4]; } ListWidgetDesc;
extern UnlockMenuRow menu_106_rows[];
extern char menu_106_label_format[];
extern s32 pause_menu_list_buffer_size(void);
extern s32 save_screen_text_buffer(s32);
extern s32 *list_widget_get(s32);
extern s32 list_widget_setup();
extern void list_widget_set_highlight(void *, f32, f32, f32, f32, f32, s32);
extern void list_widget_set_rect(void *, f32, f32, f32, f32);
extern void list_widget_set_panel_style(void *, s32, f32, f32, f32);
extern void list_widget_set_row_state(void *, s32, s32);
extern s32 list_widget_cell(void *, s32, s32);
extern s32 text_get(s32);
extern void libc_sprintf();

/* Creates the list widget of the menu titled with text 0x106 with a line per table row; locked
   rows are disabled and show text 0x1C8. */
void menu_106_list_create(void) {
    ListWidgetDesc desc;
    s32 row_count;
    s32 row;

    for (row_count = 0; menu_106_rows[row_count].x0 > 0; row_count++);
    desc.buffer_size = pause_menu_list_buffer_size();
    desc.cell_buffer = save_screen_text_buffer(0);
    desc.parent_id = 0x14;
    desc.row_count = row_count;
    desc.visible_rows = row_count < 6 ? row_count : 5;
    desc.column_count = 1;
    desc.text_scale = 1.0f;
    desc.row_spacing = 0.09534f;
    desc.top_y = 0.722955f;
    desc.column_x[0] = 0.5f;
    desc.column_x[1] = 1.0f;
    desc.column_x[2] = 1.0f;
    desc.column_x[3] = 1.0f;
    desc.a34[0] = 0.795206f;
    desc.a34[1] = 0.0f;
    desc.a34[2] = 0.0f;
    desc.a34[3] = 0.0f;
    desc.a44[0] = 0.0f;
    desc.a44[1] = 0.0f;
    desc.a44[2] = 0.0f;
    desc.a44[3] = 0.0f;
    list_widget_setup(list_widget_get(0), &desc);
    list_widget_set_highlight(list_widget_get(0), 0.5f, 0.816536f, 0.045f, 0.0425f, 0.35f, 0);
    list_widget_set_rect(list_widget_get(0), 0.500369f, 0.764263f, 0.816536f, 0.165586f);
    list_widget_set_panel_style(list_widget_get(0), 1, 0.04767f, 0.00666f, 0.03f);
    for (row = 0; row < row_count; row++) {
        if (menu_106_rows[row].x14) {
            list_widget_set_row_state(list_widget_get(0), row, 0);
            libc_sprintf(list_widget_cell(list_widget_get(0), 0, row), menu_106_label_format, text_get(menu_106_rows[row].x0));
        } else {
            list_widget_set_row_state(list_widget_get(0), row, 1);
            libc_sprintf(list_widget_cell(list_widget_get(0), 0, row), menu_106_label_format, text_get(0x1C8));
        }
    }
}
/* localdecomp:end func_L01_004A1F78 */
