#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/save/save_slot_action_new_game.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 3B6828.c's earlier functions (tools/port_from_us.py) */
extern s32 save_backup_buffer;
extern s32 save_card_message_active(void);
extern void save_data_restore(s32);
extern s32 save_card_next_step[];
extern s32 save_card_next_step_003B6930;
typedef struct { u8 b[8]; } SaveClockStamp;
typedef struct { s32 f0, f4, f8, fC; SaveClockStamp f10; s32 f18; } SaveSlotSummary;
typedef struct { u8 p0[0x30]; SaveSlotSummary e[11]; u8 p1[0x17C - 0x30 - 11 * 0x1C]; s32 f17C; } SaveCardSummaryView;
typedef struct { s32 f0; u8 p[0x2E]; u8 f32; } SaveSummaryBoltsView;
extern SaveCardSummaryView memory_card_state;
extern SaveSummaryBoltsView player_bolts;
extern SaveClockStamp memcard_save_clock;
extern s32 level_current_003B6940;
extern s32 D_001D5528;
extern s32 save_data_buffer;
extern s32 save_slot_selected;
extern u8 save_write_started;
extern void save_card_write_game(s32, s32);
extern s32 save_data_buffer;
extern u8 save_write_started;
extern void save_card_write_game(s32, s32);
extern void game_reset_to_new(void);
extern s32 save_data_buffer;
extern u8 save_write_started;
extern void save_card_write_game(s32, s32);
extern s32 save_data_buffer;
extern s32 save_slot_selected;
extern u8 save_load_from_new_game;
extern s32 level_current[];
extern u8 level_1_visited[];
extern void save_data_build(s32);
extern void save_card_read_game(s16);
extern s32 level_1_requested[];
extern s32 D_00143958[];
extern s32 level_current_gp_003B1210;
extern s32 level_current_003B6AA8;
extern u8 level_1_visited_003B6AA8;
extern s32 boot_front_end_done;
extern s32 level_pending;
extern u8 save_load_just_completed;
extern s32 D_0022CF90[];
extern s32 save_data_buffer;
extern s32 save_card_next_step_003B6AA8;
extern s32 save_card_message_active();
extern void save_data_restore();
extern void sound_group_volumes_rebuild(void);
extern s32 disc_read_update(s32);
extern s32 snd_queue_command_0b(s32);
extern void request_level_1(void);
extern s32 save_card_message_active(void);
extern void save_data_restore(s32);
extern void func_003BB490(void);
extern void save_screen_request_level(s32);
extern void sound_group_volumes_rebuild(void);
extern s32 snd_queue_command_0b(s32);
extern s32 save_data_buffer;
extern s32 save_card_next_step_003B6B60;
extern u8 save_load_from_new_game;
extern s32 level_current_003B6B60;
extern s32 level_1_requested[];
extern s32 D_00143958[];
extern s8 save_load_just_completed_003B6B60;
extern s32 D_0022CF90[];

/* localdecomp:start func_003B6C00 */
extern s32 save_data_buffer;
extern s32 save_slot_selected;
extern s32 save_card_next_step_g;
extern void card_set_buffer(void *); // Ensure this prototype matches exactly
extern void save_card_request_save(void (*)(), s32, void (*)());
extern void save_screen_write_new_game();
extern void save_screen_new_game_done();

/* Slot action of mode 2: starts a card operation that writes a new game to the chosen slot. */
void save_slot_new_game(void) {
    card_set_buffer((void *)(s32)save_data_buffer);
    
    // Explicit sequence point
    *(volatile s32 *)&save_card_next_step_g = 1; 
    
    save_card_request_save(save_screen_write_new_game, save_slot_selected, save_screen_new_game_done);
}
/* localdecomp:end func_003B6C00 */

/* localdecomp:start func_003B6C40 */
extern void save_card_request_recheck(void);
extern s32 save_card_next_step_g;
/* Calls `save_card_request_recheck` to raise a card request flag and sets the save screen to state 1. */
void save_screen_recheck_card(void) {
    save_card_request_recheck();
    save_card_next_step_g = 1;
}
/* localdecomp:end func_003B6C40 */

/* localdecomp:start func_003B6C68 */
extern s32 save_card_request_create(s32, void *);
extern void save_screen_restart();
extern s32 save_card_next_step_g;
/* Starts a memory card check that ends in `save_screen_restart`, sets the save screen to state 1 and
   returns whether the check could start (`save_card_request_create`'s result). */
s32 save_screen_create_data(void) {
    s32 started = save_card_request_create(0, save_screen_restart);
    save_card_next_step_g = 1;
    return started;
}
/* localdecomp:end func_003B6C68 */

/* localdecomp:start func_003B6C98 */
extern s32 save_card_request_create(s32, void *);
extern void save_screen_restart();
extern s32 save_card_next_step_g;
/* Same as `save_screen_create_data`: starts a memory card check, sets the save screen to state 1 and returns
   the result. */
s32 save_screen_create_data_alt(void) {
    s32 started = save_card_request_create(0, save_screen_restart);
    save_card_next_step_g = 1;
    return started;
}
/* localdecomp:end func_003B6C98 */

extern unsigned char front_end_active;
extern int save_slot_selected;
extern int save_card_next_step_g;
extern void save_card_request_load(int, int, int);
extern void save_screen_load_start(void);
extern void save_screen_load_done_front_end(void);
extern void save_screen_load_done_in_game(void);
/* localdecomp:start func_003B6CC8 */
extern unsigned char front_end_active __attribute__((section(".data")));
extern int save_slot_selected;
extern int save_card_next_step_g;
__asm__(".extern D_001D8AB4, 4");
__asm__(".extern D_001D8A40_g, 4");
/* Slot action of mode 1 (load): starts reading the chosen slot, with the completion handler that
   matches where the screen was opened from. */
void save_slot_load(void) {
    extern void save_card_request_load(int,int,int);
    extern void save_screen_load_start(void);
    extern void save_screen_load_done_front_end(void);
    extern void save_screen_load_done_in_game(void);
    if(front_end_active) save_card_request_load((int)save_screen_load_start,save_slot_selected,(int)save_screen_load_done_front_end);
    else save_card_request_load((int)save_screen_load_start,save_slot_selected,(int)save_screen_load_done_in_game);
    save_card_next_step_g=1;
}
/* localdecomp:end func_003B6CC8 */

/* localdecomp:start func_003B6D28 */
extern s32 save_data_buffer;
extern s32 save_slot_selected;
extern s32 save_card_next_step_g;
extern void card_set_buffer(void *);
extern void save_card_request_save();
extern void save_screen_write_game();
/* Slot action of mode 0 (save): starts a card operation that writes the current game to the
   chosen slot. */
void save_slot_save(void) {
    card_set_buffer((void *)save_data_buffer);
    save_card_request_save(save_screen_write_game, save_slot_selected, 0);
    save_card_next_step_g = 1;
}
/* localdecomp:end func_003B6D28 */

/* localdecomp:start func_003B6D68 */
extern s32 save_data_buffer;
extern s32 save_slot_selected;
extern s32 save_card_next_step_g;
extern void card_set_buffer(void *);
extern void challenge_mode_reset(s32);
extern void save_card_request_save();
extern void save_screen_write_level_1();
extern void save_screen_restore_after_save();
/* Slot action of mode 3: calls `challenge_mode_reset` for the chosen slot, then starts a card operation
   that writes the current data to it as level 1, restoring the backup on a card error. */
void save_slot_save_level_1(void) {
    card_set_buffer((void *)save_data_buffer);
    challenge_mode_reset(save_slot_selected);
    save_card_request_save(save_screen_write_level_1, save_slot_selected, save_screen_restore_after_save);
    save_card_next_step_g = 1;
}
/* localdecomp:end func_003B6D68 */
