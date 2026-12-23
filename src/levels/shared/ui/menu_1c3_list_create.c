#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/menu_1c3_list_create.h"

typedef struct {
    u8 pad0[0x4954];
    s32 f4954;
    u8 pad1[0x6F78 - 0x4958];
    u8 f6F78[1];
} Menu1c3DiscToc;
typedef struct Obj Obj;
typedef struct {
    s32 pad[3];
    void (*fn)(Obj *);
} ObjVt;
struct Obj {
    s32 pad;
    ObjVt *vt;
};
typedef struct { s32 w0; s32 w4; s32 w8; s32 *list; s32 state; u8 flag; u8 pad15[3]; } Menu1c3Row;

/* localdecomp:start func_L01_0049CF68 */
extern void pause_menu_set_exit_action(s32);
extern s32 pause_menu_exit_screen(void);
extern void gui_screen_set_next(s32);
extern s32 menu_1c3_screen_get(void);
extern void gui_screen_set_stopped_0049CF68(s32);
/* Leaves the menu titled with text 0x1C3 through the pause menu's exit screen, after storing 8
   with `pause_menu_set_exit_action`. */
void menu_1c3_leave(void) {
    pause_menu_set_exit_action(8);
    gui_screen_set_next(pause_menu_exit_screen());
    gui_screen_set_stopped_0049CF68(menu_1c3_screen_get());
}
/* localdecomp:end func_L01_0049CF68 */

/* localdecomp:start func_L01_0049CFA8 */
__asm__(".extern D_L01_001D9474, 4");
__asm__(".extern D_L01_001D9478, 4");
extern s32 menu_1c3_saved_selection;
extern s32 menu_1c3_selected_row;
extern u8 popup_queue[];
extern Menu1c3Row menu_1c3_rows[];
extern s32 list_widget_get(s32);
extern s32 list_widget_selected_row(s32);
extern s32 popup_queue_push(u8 *, s32);
/* Activates the selected row of the menu titled with text 0x1C3, if it is unlocked: queues its
   one entry (type 0) or its zero-terminated list of entries (type 1), remembers the list
   position and leaves the menu. */
void menu_1c3_activate_row(void) {
    s32 i = 0;
    s32 row_type;
    if (menu_1c3_rows[menu_1c3_selected_row].flag != 0) {
        row_type = menu_1c3_rows[menu_1c3_selected_row].state;
        if (row_type != 1) {
            if (row_type < 2) {
                if (row_type == 0) {
                    menu_1c3_saved_selection = list_widget_selected_row(list_widget_get(0));
                    popup_queue_push(popup_queue, (s32)menu_1c3_rows[menu_1c3_selected_row].list);
                    menu_1c3_leave();
                }
            }
        } else {
            menu_1c3_saved_selection = list_widget_selected_row(list_widget_get(0));
            if (menu_1c3_rows[menu_1c3_selected_row].list[0] != 0) {
                do {
                    popup_queue_push(popup_queue, menu_1c3_rows[menu_1c3_selected_row].list[i]);
                    i++;
                } while (menu_1c3_rows[menu_1c3_selected_row].list[i] != 0);
            }
            menu_1c3_leave();
        }
    }
}
/* localdecomp:end func_L01_0049CFA8 */

/* localdecomp:start func_L01_0049D0F8 */
__asm__(".extern D_L01_001D947C, 4");
__asm__(".extern D_L01_001D9480, 4");
extern Menu1c3DiscToc disc_toc[];
extern void *menu_1c3_image_buffer_a;
extern void *menu_1c3_image_buffer_b;
extern void *buffer_pool_take(s32);
extern void *image_loader_get(s32);
extern s32 image_loader_configure(void *, s32, s32, s32, s32);
/* Takes two pooled buffers and gives them, with the level's disc table, to image loader 1. */
void menu_1c3_image_loader_start(void) {
    menu_1c3_image_buffer_a = buffer_pool_take(0);
    menu_1c3_image_buffer_b = buffer_pool_take(0);
    image_loader_configure(image_loader_get(1), (s32)menu_1c3_image_buffer_a, (s32)menu_1c3_image_buffer_b, disc_toc->f4954, (s32)disc_toc->f6F78);
}
/* localdecomp:end func_L01_0049D0F8 */

/* localdecomp:start func_L01_0049D150 */
extern void *image_loader_get(s32);
extern void *menu_1c3_image_buffer_b;
extern void *menu_1c3_image_buffer_a;

extern void buffer_pool_release(s32);

/* Shuts down image loader 1 and returns its two buffers to the pool. */
void menu_1c3_image_loader_stop(void) {
    Obj *loader = ((Obj * (*)(s32))image_loader_get)(1);
    loader->vt->fn(loader);
    buffer_pool_release((*(s32 *)&menu_1c3_image_buffer_a));
    buffer_pool_release((*(s32 *)&menu_1c3_image_buffer_b));
}
/* localdecomp:end func_L01_0049D150 */

/* localdecomp:start func_L01_0049D190 */
typedef struct { u8 pad0[0x1C4]; u32 w1C4; } MenuPadButtons;
extern MenuPadButtons *hero_pad;
extern void menu_1c3_activate_row(void);
extern s32 unlock_menu_screen_get(void);
extern void gui_screen_set_next(s32);
extern void gui_screen_set_stopped_0049D190(void *);

/* Input handling of the menu titled with text 0x1C3: cross activates the selected row; triangle,
   select or start goes to the screen from `unlock_menu_screen_get`. */
void menu_1c3_handle_input(void *screen) {
    if (hero_pad->w1C4 & 0x40) {
        menu_1c3_activate_row();
    }
    if (hero_pad->w1C4 & 0x910) {
        gui_screen_set_next(unlock_menu_screen_get());
        gui_screen_set_stopped_0049D190(screen);
    }
}
/* localdecomp:end func_L01_0049D190 */

/* localdecomp:start func_L01_0049D200 */
__asm__(".extern D_L01_001D946C, 4");
__asm__(".extern D_L01_001D9478, 4");
__asm__(".extern D_L01_001D9468, 4");
__asm__(".extern D_L01_001D94B4, 4");
extern s32 menu_1c3_unlocked_row_count;
extern s32 menu_1c3_selected_row;
extern s32 menu_1c3_shown_row;
extern s32 menu_1c3_picture_delay;
extern s32 menu_1c3_line_rows[];
extern Menu1c3Row menu_1c3_rows[];
extern s32 list_widget_get(s32);
extern s32 list_widget_selected_row(s32);
extern s32 text_get(s32);
extern s32 gui_element_set_text(s32, s32);
extern void gui_element_set_sprite(s32, s32);
extern void gui_element_set_visible(s32, s32);
/* Follows the list selection: shows the selected row's label at once and, after it has stayed
   selected for 30 frames, shows its picture. */
void menu_1c3_follow_selection(void) {
    s32 *row_of_list_line;
    if (menu_1c3_unlocked_row_count != 0) {
        row_of_list_line = menu_1c3_line_rows;
        menu_1c3_selected_row = row_of_list_line[list_widget_selected_row(list_widget_get(0))];
    }
    if (menu_1c3_selected_row < 0) {
        return;
    }
    if (menu_1c3_shown_row != menu_1c3_selected_row) {
        gui_element_set_text(0x4E0006, text_get(((Menu1c3Row *)(menu_1c3_selected_row * 24 + (s32)menu_1c3_rows))->w0));
        menu_1c3_picture_delay = 30;
    }
    if (menu_1c3_picture_delay != 0 && --menu_1c3_picture_delay == 0) {
        gui_element_set_sprite(0x4E0003, menu_1c3_rows[menu_1c3_selected_row].w8 + 1);
        gui_element_set_visible(0x4E0003, 1);
    }
    menu_1c3_shown_row = menu_1c3_selected_row;
}
/* localdecomp:end func_L01_0049D200 */

/* localdecomp:start func_L01_0049D2E8 */
typedef struct { s32 buffer_size; s32 cell_buffer; s32 parent_id; s32 row_count; s32 visible_rows; s32 column_count; f32 text_scale; f32 top_y; f32 row_spacing; f32 column_x[4]; f32 a34[4]; f32 a44[4]; } ListWidgetDesc;
__asm__(".extern D_L01_001D946C, 4");
extern s32 menu_1c3_unlocked_row_count;
extern s32 menu_1c3_line_rows[];
extern Menu1c3Row menu_1c3_rows[];
extern char menu_1c3_label_format[];
extern s32 pause_menu_list_buffer_size(void);
extern s32 save_screen_text_buffer(s32);
extern s32 list_widget_get(s32);
extern s32 list_widget_setup();
extern void list_widget_set_highlight(void *, f32, f32, f32, f32, f32, s32);
extern void list_widget_set_rect(void *, f32, f32, f32, f32);
extern void list_widget_set_panel_style(void *, s32, f32, f32, f32);
extern s32 list_widget_cell(void *, s32, s32);
extern s32 text_get(s32);
extern void libc_sprintf();

/* Counts the unlocked rows and, if there are any, creates the list widget with one line per
   unlocked row, recording which table row each line stands for. */
void menu_1c3_list_create(void) {
    ListWidgetDesc desc;
    s32 row_count = 0;
    s32 line_count = 0;
    s32 row;
    f32 center_x = 0.500369f;
    f32 list_width = 0.816536f;
    f32 top_y = 0.572f;
    f32 row_spacing = 0.06356f;

    menu_1c3_unlocked_row_count = 0;
    for (; menu_1c3_rows[row_count].w0 > 0; row_count++) {
        if (menu_1c3_rows[row_count].flag) {
            menu_1c3_unlocked_row_count++;
        }
    }
    if (menu_1c3_unlocked_row_count == 0) {
        return;
    }
    desc.buffer_size = pause_menu_list_buffer_size();
    desc.cell_buffer = save_screen_text_buffer(0);
    desc.parent_id = 0x14;
    desc.row_count = menu_1c3_unlocked_row_count;
    desc.visible_rows = menu_1c3_unlocked_row_count < 6 ? menu_1c3_unlocked_row_count : 5;
    desc.column_count = 1;
    desc.text_scale = 1.0f;
    desc.top_y = top_y;
    desc.row_spacing = row_spacing;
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
    list_widget_set_highlight(list_widget_get(0), center_x, list_width, 0.045f, 0.0425f, 0.35f, 0);
    list_widget_set_rect(list_widget_get(0), center_x, 0.698703f, list_width, 0.314706f);
    list_widget_set_panel_style(list_widget_get(0), 1, 0.033f, 0.00666f, 0.03f);
    for (row = 0; row < row_count; row++) {
        if (menu_1c3_rows[row].flag) {
            menu_1c3_line_rows[line_count] = row;
            libc_sprintf(list_widget_cell(list_widget_get(0), 0, line_count++), menu_1c3_label_format, text_get(menu_1c3_rows[row].w0));
        }
    }
}
/* localdecomp:end func_L01_0049D2E8 */

/* localdecomp:start func_L01_0049D590 */
__asm__(".extern D_L01_001E0C30, 4");
__asm__(".extern D_L01_001E0C18, 8");
extern s32 menu_1c4_screen_get(void);

extern s32 gui_screen_init(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern s32 menu_1c4_screen_ready;
extern s32 menu_1c4_screen[2];
extern void menu_1c4_start();
extern void menu_1c4_stop();
extern void menu_1c4_update();
extern void menu_1c4_pre_draw(void);
extern void menu_1c4_post_draw();
/* Returns the screen record of the menu titled with text 0x1C4, constructing it with its enter,
   exit, update, pre-draw and post-draw callbacks on first use. */
s32 menu_1c4_screen_get(void) {
    if (menu_1c4_screen_ready == 0) {
        gui_screen_init(menu_1c4_screen, (s32)menu_1c4_start, (s32)menu_1c4_stop, (s32)menu_1c4_update, (s32)menu_1c4_pre_draw, (s32)menu_1c4_post_draw);
        menu_1c4_screen_ready = 1;
    }
    return (s32)menu_1c4_screen;
}
/* localdecomp:end func_L01_0049D590 */
