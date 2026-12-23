#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/help_log_show_selected.h"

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

/* localdecomp:start func_L01_004A28C8 */
typedef struct {
    u8 pad0[0xE];
    s16 fE;
} HelpMessage;
extern s32 help_log_message_count;
__asm__(".extern D_L01_001D96C0, 4");
extern s32 help_log_selected_message;
__asm__(".extern D_L01_001D96C4, 4");
extern s32 help_log_shown_message;
__asm__(".extern D_L01_001D96C8, 4");
extern char help_log_number_text[4];
__asm__(".extern D_L01_001D96D8, 4");
extern char D_L01_001D9710[8];
__asm__(".extern D_L01_001D9710, 8");
extern s32 D_L01_001E0D28;
__asm__(".extern D_L01_001E0D28, 4");
extern f32 help_log_picture_width;
__asm__(".extern D_L01_001E0D24, 4");
extern f32 gui_screen_width_l01;
extern u16 help_history[];
extern HelpMessage *const help_table;
extern void font_select(s32);
extern s32 list_widget_get(s32);
extern s32 list_widget_selected_row(s32);
extern s32 text_find(s32);
extern s32 text_get(s32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 gui_element_set_text(s32, s32);

/* Refreshes the selected help message: formats its number (newest is highest) and, when the
   selection changes, sets the text box, narrowed to make room if the message has a picture.
   Shows an empty box when there are no messages. */
void help_log_show_selected(void) {
    s32 number;
    s32 ones;
    s32 tens;
    s32 hundreds;

    font_select(1);
    if (help_log_message_count != 0) {
        number = help_log_message_count - list_widget_selected_row(list_widget_get(0));
        help_log_selected_message = number - 1;
        ones = number % 10;
        tens = number / 10 % 10;
        hundreds = number / 100 % 10;
        if (hundreds != 0) {
            help_log_number_text[0] = hundreds + '0';
            help_log_number_text[1] = tens + '0';
            help_log_number_text[2] = ones + '0';
            help_log_number_text[3] = 0;
        } else if (tens != 0) {
            help_log_number_text[2] = 0;
            help_log_number_text[0] = tens + '0';
            help_log_number_text[1] = ones + '0';
        } else {
            help_log_number_text[1] = 0;
            help_log_number_text[0] = ones + '0';
        }
        if (help_log_selected_message >= 0) {
            if (help_log_shown_message != help_log_selected_message) {
                if (D_L01_001E0D28 == 0) {
                    D_L01_001E0D28 = 1;
                    help_log_picture_width = 65.0f / gui_screen_width_l01;
                }
                if ((*(HelpMessage **)&help_table)[text_find(help_history[help_log_selected_message])].fE == 0x1DC
                    || (*(HelpMessage **)&help_table)[text_find(help_history[help_log_selected_message])].fE == 0xB0E
                    || (*(HelpMessage **)&help_table)[text_find(help_history[help_log_selected_message])].fE == 0x150E
                    || (*(HelpMessage **)&help_table)[text_find(help_history[help_log_selected_message])].fE == 0x166A
                    || (*(HelpMessage **)&help_table)[text_find(help_history[help_log_selected_message])].fE == 0x1736) {
                    gui_element_set_position(0x580003, help_log_picture_width * 0.5f + 0.500369f, 0.337772f);
                    gui_element_set_size(0x580003, 0.775758f - help_log_picture_width, 0.356964f);
                } else {
                    gui_element_set_position(0x580003, 0.500369f, 0.337772f);
                    gui_element_set_size(0x580003, 0.775758f, 0.356964f);
                }
                gui_element_set_text(0x580003, text_get(help_history[help_log_selected_message]));
            }
            help_log_shown_message = help_log_selected_message;
        }
    } else {
        help_log_number_text[0] = 0;
        gui_element_set_text(0x580003, (s32)D_L01_001D9710);
    }
}
/* localdecomp:end func_L01_004A28C8 */

/* localdecomp:start func_L01_004A2BE0 */
__asm__(".extern D_L01_001D96C0, 4");
typedef struct { s32 buffer_size; s32 cell_buffer; s32 parent_id; s32 row_count; s32 visible_rows; s32 column_count; f32 text_scale; f32 top_y; f32 row_spacing; f32 column_x[4]; f32 a34[4]; f32 a44[4]; } HelpLogListDesc;
extern s32 help_log_cell_buffer;
__asm__(".extern D_L01_001D96EC, 4");
extern f32 help_log_list_top_y;
__asm__(".extern D_L01_001D9714, 4");
extern f32 help_log_list_row_spacing;
__asm__(".extern D_L01_001D9718, 4");
extern char D_L01_001D9720[];
extern s32 font_current_index;
__asm__(".extern D_001D55E8, 16");
extern void *func_0011A264(void *, s32, s32);
extern s32 libc_sprintf(char *, char *, ...);
extern s32 list_widget_setup();
extern void list_widget_set_highlight(void *, f32, f32, f32, f32, f32, s32);
extern void list_widget_set_rect(void *, f32, f32, f32, f32);
extern void list_widget_set_panel_style(void *, s32, f32, f32, f32);
extern void list_widget_set_column_font(void *, s32, s32);
extern s32 list_widget_cell(void *, s32, s32);
extern void text_fit_width(s32, u8 *, f32, f32);

/* Creates the help log's list with one line per seen message, newest first, each holding the
   message text shortened to fit. Does nothing when none have been seen. */
void help_log_list_create(void) {
    u8 line_text[0x40];
    HelpLogListDesc desc;
    s32 i;
    s32 message_count;
    s32 saved_font;
    func_0011A264(line_text, 0, 0x40);
    help_log_message_count = 0;
    for (i = 0; i < 0x190; i++) {
        if (help_history[i] != 0) {
            help_log_message_count++;
        }
    }
    message_count = help_log_message_count;
    if (message_count == 0) {
        return;
    }
    desc.buffer_size = 0x4F000;
    desc.cell_buffer = help_log_cell_buffer;
    desc.parent_id = 0x14;
    desc.row_count = message_count;
    desc.visible_rows = message_count < 7 ? message_count : 6;
    desc.column_count = 1;
    desc.text_scale = 1.0f;
    desc.top_y = help_log_list_top_y;
    desc.row_spacing = help_log_list_row_spacing;
    desc.column_x[0] = 0.5f;
    desc.column_x[1] = 1.0f;
    desc.column_x[2] = 1.0f;
    desc.column_x[3] = 1.0f;
    desc.a34[0] = 0.79520601f;
    desc.a34[1] = 0.0f;
    desc.a34[2] = 0.0f;
    desc.a34[3] = 0.0f;
    desc.a44[0] = 0.0f;
    desc.a44[1] = 0.0f;
    desc.a44[2] = 0.0f;
    desc.a44[3] = 0.0f;
    list_widget_setup(list_widget_get(0), &desc);
    list_widget_set_highlight(list_widget_get(0), 0.5f, 0.816536009f, 0.0450000018f, 0.0425000004f, 0.349999994f, 0);
    list_widget_set_rect(list_widget_get(0), 0.500369012f, 0.700703025f, 0.816536009f, 0.312705994f);
    list_widget_set_panel_style(list_widget_get(0), 1, 0.0264999997f, 0.00665999996f, 0.0299999993f);
    list_widget_set_column_font(list_widget_get(0), 0, 1);
    saved_font = font_current_index;
    font_select(1);
    for (i = 0; i < help_log_message_count; i++) {
        text_fit_width(help_history[i], line_text, desc.text_scale, desc.a34[0] - 0.00999999978f);
        libc_sprintf((char *)list_widget_cell(list_widget_get(0), 0, help_log_message_count - i - 1), D_L01_001D9720, (char *)line_text);
    }
    font_select(saved_font);
}
/* localdecomp:end func_L01_004A2BE0 */

/* localdecomp:start func_L01_004A2E88 */
typedef struct { s32 a, b; } HelpTextDiscEntry;
typedef struct { u8 p0[0x6188]; s32 a, b; } RowB_004A2E88;
typedef struct { u8 p0[0x4954]; s32 f4954; u8 p1[0x6188 - 0x4958]; HelpTextDiscEntry f6188[1]; } HelpLogDiscToc;
typedef struct { u8 p0[0x2C]; s32 f2C; } HelpState;
extern s32 help_log_load_state;
__asm__(".extern D_L01_001D96F0, 4");
extern u32 *help_log_text_buffer;
__asm__(".extern D_L01_001D96E8, 4");
extern HelpMessage *help_log_saved_text_table;
__asm__(".extern D_L01_001D96CC, 4");
extern s32 help_log_saved_text_count;
__asm__(".extern D_L01_001D96D0, 4");
extern s16 disc_read_state[];
extern u8 movie_language[];
extern HelpLogDiscToc disc_toc;
extern HelpState help_state;
extern s32 disc_read(u32 *, s32, s32);
extern void help_log_build(void);


/* Loads the help log's text table (probably the one for the current language) in steps: starts
   the disc read, then relocates the string pointers and swaps the table in as the active text
   table, then builds the interface. Returns 1 while loading, 0 once ready. */
s32 help_log_load_step(void) {
    u32 *table;
    u32 *words;
    s32 i;
    s32 entry_count;
    s32 next_step;
    switch (help_log_load_state) {
    case 0:
        if (disc_read_state[0] != 0) {
            return 1;
        }
        {
            next_step = disc_read(help_log_text_buffer, disc_toc.f6188[movie_language[0]].a + disc_toc.f4954, disc_toc.f6188[movie_language[0]].b);
            if (next_step != 0) {
                next_step = 1;
            } else {
                next_step = 4;
            }
        }
        goto set;
    case 1:
        if (disc_read_state[0] != 0) {
            return 1;
        }
        table = help_log_text_buffer;
        entry_count = *table >> 4;
        help_log_saved_text_table = help_table;
        help_log_saved_text_count = help_state.f2C;
        *(HelpMessage **)&help_table = (HelpMessage *)table;
        help_state.f2C = entry_count;
        words = table;
        for (i = 0; i < help_state.f2C; i++) {
            words[i * 4] += (u32)help_table;
        }
        next_step = 2;
    set:
        help_log_load_state = next_step;
        return 1;
    case 2:
        help_log_build();
        help_log_load_state = 3;
        return 0;
    case 3:
    case 4:
        return 0;
    }
    return 0;
}
/* localdecomp:end func_L01_004A2E88 */

/* localdecomp:start func_L01_004A2FC0 */
__asm__(".extern D_L01_001D96C0, 4");
__asm__(".extern D_L01_001D96C4, 4");
extern f32 gui_screen_height_l01;
__asm__(".extern D_L01_001DC0EC, 16");
extern u8 help_log_number_text_004A2FC0[8];
__asm__(".extern D_L01_001D96D8_004A2FC0, 8");
extern u8 D_L01_001D9728[8];
__asm__(".extern D_L01_001D9728, 8");
extern u8 help_log_layout[];
extern void func_L01_004A2840_004A2FC0(void);
extern void help_log_layout_build(void *);
extern s32 font_string_width(s32, s32, f32);
extern f32 lerp(f32, f32, f32);
extern void gui_frame_build(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32);
extern s32 func_L01_00516B90(s32, s32, s32);
extern s32 gui_element_set_text_scale(s32, f32);
extern s32 gui_element_set_shadow_enabled(s32, s32);
extern s32 gui_element_set_shadow_offset(s32, f32, f32);
extern s32 gui_textbox_set_options(s32, s32, s32, s32, s32, s32);
extern s32 gui_textbox_set_scroll_timing(s32, s32, s32, f32);
extern s32 gui_element_set_visible(s32, s32);
extern s32 gui_slot_assign(s32, s32);
extern s32 gui_element_set_font(s32, s32);

/* Builds the help log's interface: the frame titled with text 0x1CF, the layout, the message
   text box and the list of seen messages, with the newest one shown. */
void help_log_build(void) {
    s32 title_shrunk;
    s32 newest;
    f32 max_title_width;
    f32 title_scale;
    f32 min_title_width;
    f32 max_frame_width;
    f32 min_frame_width;
    f32 title_width;
    f32 frame_width;
    title_shrunk = 0;
    func_L01_004A2840_004A2FC0();
    max_title_width = 0.49000001f;
    title_scale = 0.0f;
    font_select(0);
    min_frame_width = 6.0f;
    min_title_width = title_scale;
    max_frame_width = 11.0f;
    title_width = (f32)font_string_width(text_get(0x1CF), -1, 1.20000005f) / gui_screen_width_l01;
    if (max_title_width < title_width) {
        title_shrunk = 1;
        title_scale = 0.588000059f / title_width;
        title_width = max_title_width;
    }
    frame_width = lerp(min_frame_width, max_frame_width, (title_width - min_title_width) / max_title_width);
    if (max_frame_width < frame_width) {
        frame_width = max_frame_width;
    } else if (frame_width < min_frame_width) {
        frame_width = min_frame_width;
    }
    gui_frame_build(0x10, 0xD000B, 0xD0000, 0xD0001, 0xD0002, 0xD0003, 0xD0004, 0xD0005, 0xD0008, text_get(0x1CF), 0xD0006, 0x124, 0xD0007, 0xCD5, frame_width);
    gui_element_set_text(0xD0006, D_L01_001D9728);
    if (title_shrunk != 0) {
        gui_element_set_size(0xD0005, title_scale, title_scale);
    }
    help_log_layout_build(help_log_layout);
    gui_element_set_text(0x580004, (void *)text_get(0x1CF));
    gui_element_set_text(0x580005, help_log_number_text_004A2FC0);
    func_L01_00516B90(0x580004, 3, 3);
    func_L01_00516B90(0x580005, 3, 3);
    gui_element_set_text_scale(0x580003, 1.0f);
    gui_element_set_shadow_enabled(0x580003, 1);
    gui_element_set_shadow_offset(0x580003, 2.0f / gui_screen_width_l01, 2.0f / gui_screen_height_l01);
    gui_textbox_set_options(0x580003, 1, 1, 1, 0, 0);
    gui_textbox_set_scroll_timing(0x580003, 0xB4, 0, 0.000500000024f);
    gui_element_set_visible(0x580003, 1);
    gui_slot_assign(0x11, 0x580000);
    gui_element_set_font(0x580003, 1);
    help_log_list_create();
    newest = help_log_message_count - 1;
    help_log_selected_message = newest;
    gui_element_set_text(0x580003, (void *)text_get(help_history[newest]));
}
/* localdecomp:end func_L01_004A2FC0 */
