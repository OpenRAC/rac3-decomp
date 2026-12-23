#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/save/save_slot_new_game.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);


/* localdecomp:start func_003B6848 */
extern s32 save_data_buffer;
extern s32 save_slot_selected;
extern s32 save_card_next_step_g;
extern void card_set_buffer(void *); // Ensure this prototype matches exactly
extern void save_card_request_save(void (*)(), s32, void (*)());
extern void save_screen_write_new_game();
extern void save_screen_new_game_done();

/* Slot action for a new game (mode 2): requests a save of a fresh game to the chosen slot. */
void save_slot_new_game(void) {
    card_set_buffer((void *)(s32)save_data_buffer);
    
    // Explicit sequence point
    *(volatile s32 *)&save_card_next_step_g = 1; 
    
    save_card_request_save(save_screen_write_new_game, save_slot_selected, save_screen_new_game_done);
}
/* localdecomp:end func_003B6848 */

/* localdecomp:start func_003B6888 */
extern void save_card_request_recheck(void);
extern s32 save_card_next_step_g;
/* Asks for the memory card to be checked again and moves the save screen to state 1. */
void save_screen_recheck_card(void) {
    save_card_request_recheck();
    save_card_next_step_g = 1;
}
/* localdecomp:end func_003B6888 */

/* localdecomp:start func_003B68B0 */
extern s32 save_card_request_create(s32, void *);
extern void save_screen_restart();
extern s32 save_card_next_step_g;
/* Asks for save data to be created on the card, restarting the screen when done. */
s32 save_screen_create_data(void) {
    s32 ok = save_card_request_create(0, save_screen_restart);
    save_card_next_step_g = 1;
    return ok;
}
/* localdecomp:end func_003B68B0 */

/* localdecomp:start func_003B68E0 */
extern s32 save_card_request_create(s32, void *);
extern void save_screen_restart();
extern s32 save_card_next_step_g;
/* Same as `save_screen_create_data`: asks for save data to be created on the card. */
s32 save_screen_create_data_alt(void) {
    s32 ok = save_card_request_create(0, save_screen_restart);
    save_card_next_step_g = 1;
    return ok;
}
/* localdecomp:end func_003B68E0 */

extern unsigned char front_end_active;
extern int save_slot_selected;
extern int save_card_next_step_g;
extern void save_card_request_load(int, int, int);
extern void save_screen_load_start(void);
extern void save_screen_load_done_front_end(void);
extern void save_screen_load_done_in_game(void);
/* localdecomp:start func_003B6910 */
/* from boot_elf's twin func_003B6CC8 */
extern unsigned char front_end_active_003B6910;
__asm__(".extern D_001D5BDC_003B6910, 16");
/* Slot action in load mode: requests a load from the chosen slot, with the completion callback
   that suits `front_end_active`. */
void save_slot_load(void) {
    if (front_end_active_003B6910) save_card_request_load((int)save_screen_load_start, save_slot_selected, (int)save_screen_load_done_front_end);
    else save_card_request_load((int)save_screen_load_start, save_slot_selected, (int)save_screen_load_done_in_game);
    save_card_next_step_g = 1;
}
/* localdecomp:end func_003B6910 */

/* localdecomp:start func_003B6970 */
extern s32 save_data_buffer;
extern s32 save_slot_selected;
extern s32 save_card_next_step_g;
extern void card_set_buffer(void *);
extern void save_card_request_save();
extern void save_screen_write_game();
/* Slot action in save mode: requests a save to the chosen slot. */
void save_slot_save(void) {
    card_set_buffer((void *)save_data_buffer);
    save_card_request_save(save_screen_write_game, save_slot_selected, 0);
    save_card_next_step_g = 1;
}
/* localdecomp:end func_003B6970 */

/* localdecomp:start func_003B69B0 */
extern s32 save_data_buffer;
extern s32 save_slot_selected;
extern s32 save_card_next_step_g;
extern void card_set_buffer(void *);
extern void challenge_mode_reset(s32);
extern void save_card_request_save();
extern void save_screen_write_level_1();
extern void save_screen_restore_after_save();
/* Slot action for mode 3: prepares the slot (`challenge_mode_reset`) and requests a save with the level
   set to 1. */
void save_slot_save_level_1(void) {
    card_set_buffer((void *)save_data_buffer);
    challenge_mode_reset(save_slot_selected);
    save_card_request_save(save_screen_write_level_1, save_slot_selected, save_screen_restore_after_save);
    save_card_next_step_g = 1;
}
/* localdecomp:end func_003B69B0 */
