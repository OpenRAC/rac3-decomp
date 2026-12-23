#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/save/save_screen_exit.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3B7B20.c's earlier functions */
extern s32 disc_read_update(s32);
extern void font_select(s32);
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern s32 disc_read_update();
extern s32 gui_slot_release_current_page();
extern s32 func_00381D40(void);
extern void temp_buffer_set_override(s32);
extern void *image_loader_get(s32);

/* localdecomp:start func_003B7E38 */
typedef struct { s32 p0; void *vt; } SaveGuiObject;
extern s32 save_data_block;
extern s32 save_backup_block;
extern s32 save_temp_block;
extern s32 save_preview_pool_blocks[2];
extern u8 front_end_active[];
/* Exit callback of the save slot screen: releases its GUI slots, shuts down the four preview
   players, waits for disc work and returns the buffers to the pool. */
void save_screen_exit(void) {
    s32 i;
    s32 j;
    s32 *p;
    SaveGuiObject *player;
    gui_slot_release_current_page(0x10);
    gui_slot_release_current_page(0x11);
    for (i = 0; i < 4; i++) {
        player = (SaveGuiObject *)image_loader_get(i);
        (*(void (**)(SaveGuiObject *))((u8 *)player->vt + 0xC))(player);
    }
    disc_read_update(1);
    buffer_pool_release(save_data_block);
    for (j = 0; j < 4; j++) {
        buffer_pool_release(save_preview_pool_blocks[j]);
    }
    if (front_end_active[0] == 0) {
        buffer_pool_release(save_temp_block);
        buffer_pool_release(save_backup_block);
    }
    font_select(0);
    temp_buffer_set_override(0);
}
/* localdecomp:end func_003B7E38 */

/* localdecomp:start func_003B7F08 */
extern u8 front_end_active[];

/* First draw callback of the save slot screen; calls func_00381D38, which is empty, when
   `front_end_active` is clear. */
void save_screen_draw_first(void) {
    if (front_end_active[0] == 0) {
        func_00381D38();
    }
}
/* localdecomp:end func_003B7F08 */

/* localdecomp:start func_003B7F30 */
extern u8 front_end_active[];
extern s32 save_card_next_step;
extern void fill_screen_rgba(s32, s32, s32, s32);
extern void save_screen_draw_card_dialog(void);
/* Second draw callback of the save slot screen: calls func_00381D40, which is empty, when
   `front_end_active` is clear. In any state but 0 it also draws a translucent dark rectangle over the
   screen and then the card dialog. */
void save_screen_draw(void) {
    if (front_end_active[0] == 0) func_00381D40();
    if (save_card_next_step != 0) {
        fill_screen_rgba(0, 0, 0, 0x30);
        save_screen_draw_card_dialog();
    }
}
/* localdecomp:end func_003B7F30 */
