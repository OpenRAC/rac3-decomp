#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/save/save_slot_action_new_game.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_save.h"
#include "structs/save_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3B6828.c's earlier functions (tools/port_from_us.py) */
extern s32 save_data_buffer;
extern s32 save_slot_selected;

/* localdecomp:start func_003B6C00 */
extern s32 save_card_next_step_g;
extern void card_set_buffer(void *); // Ensure this prototype matches exactly
extern void save_card_request_save(void (*)(), s32, void (*)());
extern void save_screen_write_new_game();
extern void save_screen_new_game_done();

/* Slot action of mode 2: starts a card operation that writes a new game to the chosen slot. */
void save_slot_new_game(void) {
    card_set_buffer((void *)save_data_buffer);
    
    // Explicit sequence point
    *(volatile s32 *)&save_card_next_step_g = 1; 
    
    save_card_request_save(save_screen_write_new_game, save_slot_selected, save_screen_new_game_done);
}
/* localdecomp:end func_003B6C00 */

/* localdecomp:start func_003B6C40 */
extern void save_card_request_recheck(void);
/* Calls `save_card_request_recheck` to raise a card request flag and sets the save screen to state 1. */
void save_screen_recheck_card(void) {
    save_card_request_recheck();
    save_card_next_step_g = 1;
}
/* localdecomp:end func_003B6C40 */

/* localdecomp:start func_003B6C68 */
extern s32 save_card_request_create(s32, void *);
extern void save_screen_restart();
/* Starts a memory card check that ends in `save_screen_restart`, sets the save screen to state 1 and
   returns whether the check could start (`save_card_request_create`'s result). */
s32 save_screen_create_data(void) {
    s32 started = save_card_request_create(0, save_screen_restart);
    save_card_next_step_g = 1;
    return started;
}
/* localdecomp:end func_003B6C68 */

/* localdecomp:start func_003B6C98 */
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
extern void challenge_mode_reset(s32);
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
