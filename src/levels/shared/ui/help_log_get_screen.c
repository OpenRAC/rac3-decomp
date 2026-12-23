#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/help_log_get_screen.h"

typedef struct {
    u8 pad0[0x34];
    u16 f34;
    u8 pad36[0xB2 - 0x36];
    s16 fB2;
    u8 padB4[0x100 - 0xB4];
} Type_004A3A90;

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
extern s32 help_log_get_screen(void);
extern s32 gui_screen_set_next(s32);
extern s32 *list_widget_get(s32);

/* localdecomp:start func_L01_004A2240 */
extern s32 help_log_get_screen(void);

extern s32 gui_screen_init(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern s32 help_log_screen_record_ready;
extern s32 help_log_screen_record[2];
extern void help_log_enter();
extern void help_log_exit();
extern void help_log_update();
extern void help_log_pre_draw_004A2240(void);
extern void help_log_post_draw();
/* Returns the help log's screen record, constructing it with its enter, exit, update, pre-draw
   and post-draw callbacks on first use. */
s32 help_log_get_screen(void) {
    if (help_log_screen_record_ready == 0) {
        gui_screen_init(help_log_screen_record, (s32)help_log_enter, (s32)help_log_exit, (s32)help_log_update, (s32)help_log_pre_draw_004A2240, (s32)help_log_post_draw);
        help_log_screen_record_ready = 1;
    }
    return (s32)help_log_screen_record;
}
/* localdecomp:end func_L01_004A2240 */

/* localdecomp:start func_L01_004A2298 */
extern void *buffer_pool_take(s32);
extern s32 help_log_text_buffer;
extern s32 help_log_cell_buffer;
extern s32 help_log_load_state;

/* Enter callback of the help log: takes two pooled buffers and resets the loading step; the
   interface is built once the text has loaded. */
void help_log_enter(void) {
    help_log_text_buffer = ((s32 (*)(s32))buffer_pool_take)(1);
    help_log_cell_buffer = ((s32 (*)(s32))buffer_pool_take)(1);
    help_log_load_state = 0;
}
/* localdecomp:end func_L01_004A2298 */

/* localdecomp:start func_L01_004A22C8 */
extern char *hero_pad;
__asm__(".extern D_001D52FC, 16");
extern u8 D_L01_001D672C;
__asm__(".extern D_L01_001D672C, 16");
extern s32 help_log_load_step(s32);
extern s32 *list_widget_get(s32);
extern void list_widget_update(s32 *, s32);
extern void help_log_show_selected(void);
extern void help_log_handle_back(s32);
extern s32 pause_menu_close_requested(void);
extern void pause_menu_clear_close_request(void);
extern void gui_screen_set_stopped(s32);
extern s32 pause_menu_exit_screen(void);
extern s32 gui_screen_set_next(s32);

/* Update callback of the help log: advances the text load and, once it is done, moves the list,
   refreshes the selected message and handles back. Closes the screen when a close has been
   requested. */
void help_log_update(s32 screen) {
    if (help_log_load_step(screen) == 0) {
        list_widget_update(list_widget_get(0), *(s32 *)(hero_pad + 0x1C4));
        help_log_show_selected();
        help_log_handle_back(screen);
    }
    if (pause_menu_close_requested() != 0) {
        pause_menu_clear_close_request();
        gui_screen_set_stopped(screen);
        if (D_L01_001D672C == 0) {
            gui_screen_set_next(pause_menu_exit_screen());
        }
    }
}
/* localdecomp:end func_L01_004A22C8 */

/* localdecomp:start func_L01_004A2360 */
typedef struct {
    u8 pad0[0x2C];
    s32 help_saved_text_count;
    u8 pad30[0x1C];
} HelpLogTextTableView;
extern s32 help_log_message_count;
extern s32 help_log_shown_message;
extern s32 help_log_saved_text_table;
extern s32 help_log_saved_text_count;
extern s32 help_log_text_buffer;
extern s32 help_log_cell_buffer;
extern s32 help_table[] __attribute__((section(".sdata")));
extern HelpLogTextTableView help_state;
extern s32 buffer_pool_release(s32);
extern s32 gui_slot_release(s32);
extern void image_loader_1_shutdown(void);
extern s32 disc_read_update(s32);

/* Exit callback of the help log: returns the buffers, frees the GUI slots and image loader,
   waits for pending disc reads and restores the text table and count that the screen replaced. */
void help_log_exit(void) {
    help_log_shown_message = -1;
    buffer_pool_release(help_log_text_buffer);
    buffer_pool_release(help_log_cell_buffer);
    gui_slot_release(0x10);
    gui_slot_release(0x11);
    if (help_log_message_count != 0) {
        gui_slot_release(0x14);
    }
    image_loader_1_shutdown();
    disc_read_update(1);
    help_table[0] = help_log_saved_text_table;
    help_state.help_saved_text_count = help_log_saved_text_count;
}
/* localdecomp:end func_L01_004A2360 */

/* localdecomp:start func_L01_004A23D8 */
extern void pause_menu_screen_draw_empty();

/* Pre-draw callback of the menu screen: calls the shared pause menu hook `pause_menu_screen_draw_empty`,
   which is empty. */
void help_log_pre_draw(void) {
    pause_menu_screen_draw_empty();
}
/* localdecomp:end func_L01_004A23D8 */
