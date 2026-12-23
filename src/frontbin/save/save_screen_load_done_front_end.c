#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/save/save_screen_load_done_front_end.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);


extern s32 level_1_requested[];
extern s32 D_00143958[];
extern s32 level_current_gp_003B66F0;
extern s32 level_current_003B66F0;
extern u8 level_1_visited;
extern s32 front_end_exit_requested;
extern s32 level_requested;
extern u8 save_load_just_completed;
extern s32 D_0022CF90[];
extern s32 save_data_buffer;
extern s32 save_card_next_step_003B66F0;
extern s32 save_card_message_active();
extern void save_data_restore();
extern void sound_group_volumes_rebuild(void);
extern s32 disc_read_update(s32);
extern void snd_queue_command_0b(s32);
extern void request_level_1(void);
/* localdecomp:start func_003B66F0 */
/* from boot_elf's func_003B6AA8 (its twin), without its volatile casts */
extern u8 level_visited_flags[8];
/* Load completion callback used when `front_end_active` is set: applies the sound settings and starts
   level 1 for a new game, else sets the saved level as the next one. With card flag 0x40 set it
   instead restores the game from the card buffer. */
void save_screen_load_done_front_end(void) {
    if (save_card_message_active()) {
        save_data_restore(save_data_buffer);
        save_card_next_step_003B66F0 = 5;
        return;
    }
    level_1_requested[0] = 1;
    sound_group_volumes_rebuild();
    disc_read_update(1);
    snd_queue_command_0b(D_00143958[0] == 0);
    if (level_current_003B66F0 < 2 && level_visited_flags[1] == 0) {
        request_level_1();
    } else {
        front_end_exit_requested = 1;
        level_requested = level_current_003B66F0;
    }
    save_load_just_completed = 1;
    D_0022CF90[0] = 0;
}
/* localdecomp:end func_003B66F0 */

/* `save_screen_load_done_in_game`: from the US C of func_003B12C8 (rac3-uya-decomp, commit 13cf5c5), matched here with
   this file's flags. */


/* localdecomp:start func_003B67A8 */
extern u8 save_load_just_completed_003B67A8_lui;
__asm__(".extern D_001D5638_003B67A8_lui, 16");
__asm__(".extern D_001D8A9C, 4");
__asm__(".extern D_001D8A40_003B67A8, 4");
__asm__(".extern D_001D8AB9, 1");
__asm__(".extern D_001D545C_003B67A8, 4");
extern s32 save_card_message_active(void);
extern void save_data_restore(s32);
extern void func_003BB0D8(void);
extern void save_screen_request_level(s32);
extern void sound_group_volumes_rebuild(void);
extern void snd_queue_command_0b(s32);
extern s32 save_data_buffer;
extern s32 save_card_next_step_003B67A8;
extern u8 save_load_from_new_game;
extern s32 level_current_003B67A8;
extern s32 level_1_requested[];
extern s32 D_00143958[];
extern s8 save_load_just_completed_003B67A8;
extern s32 D_0022CF90[];
/* Load completion callback used when `front_end_active` is clear: applies the sound settings, leaves for
   the loaded level and sets the screen to its closing state. With card flag 0x40 set it instead
   restores the game from the card buffer. */
void save_screen_load_done_in_game(void) {
    if (save_card_message_active() != 0) {
        save_data_restore(save_data_buffer);
        save_card_next_step_003B67A8 = 5;
        return;
    }
    level_1_requested[0] = 1;
    sound_group_volumes_rebuild();
    ((s32 (*)(s32))disc_read_update)(1);
    snd_queue_command_0b(D_00143958[0] == 0);
    if (save_load_from_new_game != 0) {
        func_003BB0D8();
    } else {
        save_screen_request_level(level_current_003B67A8);
    }
    save_card_next_step_003B67A8 = 6;
    /* Retail reaches 0x001D5638 with a lui/lo pair, not through $gp: a sized
       global is small data and would be stored through $gp. An alias declared
       sized with an `.extern X, 16` hint
       (docs/wiki/Matching-Patterns.md) keeps the lui + offset form (as in `save_screen_load_start`'s `level_1_visited`). */
    save_load_just_completed_003B67A8_lui = 1;
    D_0022CF90[0] = 0;
}
/* localdecomp:end func_003B67A8 */
