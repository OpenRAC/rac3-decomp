#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/save/save_load_done_in_game.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_save.h"
#include "structs/save_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3B6828.c's earlier functions (tools/port_from_us.py) */
extern s32 save_card_message_active(void);
extern void save_data_restore(s32);
extern s32 save_data_buffer;
extern u8 save_load_from_new_game;

/* localdecomp:start func_003B6AA8 */
__asm__(".extern D_001D545C_gp_003B1210, 4");
__asm__(".extern D_001D8A9C, 4");
__asm__(".extern D_001D8A40_003B6AA8, 4");
extern s32 level_1_requested[];
extern s32 D_00143958[];
extern s32 level_current_gp_003B1210;
extern s32 level_current_003B6AA8;
extern u8 level_1_visited;
extern s32 boot_front_end_done;
extern s32 level_pending;
extern u8 save_load_just_completed;
extern s32 D_0022CF90[];
extern s32 save_card_next_step_003B6AA8;
extern s32 save_card_message_active();
extern void save_data_restore();
extern void sound_group_volumes_rebuild(void);
extern s32 disc_read_update(s32);
extern void snd_queue_command_0b(s32);
extern void request_level_1(void);
/* Finishes a load in one flow (the screen probably opened from the pause menu): on a card error
   restores the old data; otherwise applies the settings and travels to the loaded level, or
   starts a new game if the data is that of a fresh one. */
void save_screen_load_done_front_end(void) {
    s32 level;
    if (save_card_message_active()) {
        save_data_restore(save_data_buffer);
        save_card_next_step_003B6AA8 = 5;
        return;
    }
    level_1_requested[0] = 1;
    sound_group_volumes_rebuild();
    disc_read_update(1);
    snd_queue_command_0b(D_00143958[0] == 0);
    level = level_current_gp_003B1210;
    if (level_current_003B6AA8 < 2 && level_1_visited == 0) {
        request_level_1();
    } else {
        *(volatile s32 *)&boot_front_end_done = 1;
        *(volatile s32 *)&level_pending = level;
    }
    save_load_just_completed = 1;
    D_0022CF90[0] = 0;
}
/* localdecomp:end func_003B6AA8 */

/* localdecomp:start func_003B6B60 */
__asm__(".extern D_001D8A9C, 4");
__asm__(".extern D_001D8A40_003B6B60, 4");
__asm__(".extern D_001D8AB9, 1");
__asm__(".extern D_001D545C_003B6B60, 4");
extern void save_screen_request_set_7(void);
extern void save_screen_request_level(s32);
extern s32 save_card_next_step_003B6B60;
extern s32 level_current_003B6B60;
extern s8 save_load_just_completed_003B6B60;
/* Finishes a load in the other flow (the screen probably not opened from the pause menu): on a
   card error restores the old data; otherwise applies the settings, passes the choice on to the
   front end and moves the screen to state 6 so it closes. */
void save_screen_load_done_in_game(void) {
    if (save_card_message_active() != 0) {
        save_data_restore(save_data_buffer);
        save_card_next_step_003B6B60 = 5;
        return;
    }
    level_1_requested[0] = 1;
    sound_group_volumes_rebuild();
    ((s32 (*)(s32))disc_read_update)(1);
    snd_queue_command_0b(D_00143958[0] == 0);
    if (save_load_from_new_game != 0) {
        save_screen_request_set_7();
    } else {
        save_screen_request_level(level_current_003B6B60);
    }
    save_card_next_step_003B6B60 = 6;
    save_load_just_completed_003B6B60 = 1;
    D_0022CF90[0] = 0;
}
/* localdecomp:end func_003B6B60 */
