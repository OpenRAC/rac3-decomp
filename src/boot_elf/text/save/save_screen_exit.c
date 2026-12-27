#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/save/save_screen_exit.h"
#include "structs/save_types.h"
#include "structs/gui.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 disc_read_update(s32);
extern void font_select(s32);
extern s32 disc_read_update();
extern s32 gui_slot_release_current_page();
extern s32 func_00381C50(void);
/* --- end of declarations from other files --- */

/* declarations of 3B7ED8.c's earlier functions */
extern void temp_buffer_set_override(s32);
extern s32 save_data_block;
extern s32 save_temp_block;
extern s32 save_backup_block;
extern u8 front_end_active[];
extern s32 save_preview_blocks[2];
extern void *image_loader_get(s32);

/* localdecomp:start func_003B81F0 */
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
        player = image_loader_get(i);
        (((struct ImageLoaderMethods *) player->vt)->disable)(player);
    }
    disc_read_update(1);
    buffer_pool_release(save_data_block);
    for (j = 0; j < 4; j++) {
        buffer_pool_release(save_preview_blocks[j]);
    }
    if (front_end_active[0] == 0) {
        buffer_pool_release(save_temp_block);
        buffer_pool_release(save_backup_block);
    }
    font_select(0);
    temp_buffer_set_override(0);
}
/* localdecomp:end func_003B81F0 */

/* localdecomp:start func_003B82C0 */

/* First draw callback of the save slot screen; calls the empty func_00381C48 when `front_end_active` is
   clear. */
void save_screen_draw_first(void) {
    if (front_end_active[0] == 0) {
        func_00381C48();
    }
}
/* localdecomp:end func_003B82C0 */

/* localdecomp:start func_003B82E8 */
extern s32 save_card_next_step;
extern void fill_screen_rgba(s32, s32, s32, s32);
extern void save_screen_draw_card_dialog(void);
/* Second draw callback of the save slot screen: in any state but 0, draws a translucent dark
   rectangle over the screen and then the card dialog. */
void save_screen_draw(void) {
    if (front_end_active[0] == 0) func_00381C50();
    if (save_card_next_step != 0) {
        fill_screen_rgba(0, 0, 0, 0x30);
        save_screen_draw_card_dialog();
    }
}
/* localdecomp:end func_003B82E8 */
