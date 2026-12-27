#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/text/mp_text_buffer_clear.h"
#include "structs/globals_network.h"
#include "structs/text_types.h"
#include "structs/mp_hero.h"

/* localdecomp:start func_L39_005E3A10 */
extern u8 mp_gui_text_buffers[];
extern s32 mp_memset(s32, s32, s32);
/* Clears the 512 byte GUI text buffer of a context. */
void mp_text_buffer_clear(s32 context) {
    mp_memset((s32)mp_gui_text_buffers + (context << 9), 0, 0x200);
}
/* localdecomp:end func_L39_005E3A10 */

/* localdecomp:start func_L39_005E3A40 */
/* Returns the 512 byte GUI text buffer of a context. */
void *mp_text_buffer_get(s32 context) {
    return mp_gui_text_buffers + (context << 9);
}
/* localdecomp:end func_L39_005E3A40 */

/* localdecomp:start func_L39_005E3A58 */
extern s32 gui_context_index(void);
extern void mp_request_slot_hold(s32, s32);
extern void mp_screen_fade_set(s32, s32);
extern void mp_player_menu_open_set(s32, s32);
extern s32 options_screen_get(s32);
extern void tyhrranoid_one_eyed_remove_quiet(s32);
/* Closes the current player's menu: clears the menu flags and closes the options screen. */
void mp_l39_menu_close(void) {
    s32 context = gui_context_index();
    mp_request_slot_hold(context, 10);
    mp_screen_fade_set(context, 0);
    mp_player_menu_open_set(context, 0);
    tyhrranoid_one_eyed_remove_quiet(options_screen_get(context));
}
/* localdecomp:end func_L39_005E3A58 */

/* localdecomp:start func_L39_005E3AB8 */
extern s32 pause_options_menu_get(s32 a0);
extern void gui_screen_set_next(s32 a0);
extern s32 options_screen_get(s32 a0);
extern void tyhrranoid_one_eyed_remove_quiet(s32 a0);
/* Leaves the options screen for the pause options menu: queues that screen and closes the
   options screen. */
void mp_options_back(void) {
    gui_screen_set_next(pause_options_menu_get(gui_context_index()));
    tyhrranoid_one_eyed_remove_quiet(options_screen_get(gui_context_index()));
}
/* localdecomp:end func_L39_005E3AB8 */

/* localdecomp:start func_L39_005E3B00 */
extern MpQuitToMenuView *hero_local_get(s32 i);
extern void rumble_stop(s32, void *);
extern void pad_update_mp(void *);
extern void rumble_stop_all(void *);
extern void level_request_mp(s32, s32);
extern s32 *mp_local_player_count;
__asm__(".extern D_L39_00241120, 16");
extern s32 mp_menu_entry_mode;
__asm__(".extern D_L39_00241440, 16");
extern s32 mp_last_local_player_index;
extern struct MpNetworkState mp_network_state;

/* Quits the match to the multiplayer menu: stops rumble for every player, closes the menu, picks
   which menu screen to open from the network state and loads level 39. */
void mp_quit_to_menu(void) {
    s32 i;
    struct MpHero *ratchet;
    for (i = 0; i < *mp_local_player_count; ) {
        ratchet = (struct MpHero *)hero_local_get(i++);
        rumble_stop(0, *(u8 **)&ratchet->pad);
        (*(u8 **)&ratchet->pad)[0x188] = 0;
        (*(u8 **)&ratchet->pad)[0x189] = 0;
        pad_update_mp(*(u8 **)&ratchet->pad);
        rumble_stop_all(*(u8 **)&ratchet->pad);
    }
    mp_request_slot_hold(gui_context_index(), 10);
    mp_player_menu_open_set(gui_context_index(), 0);
    tyhrranoid_one_eyed_remove_quiet(options_screen_get(gui_context_index()));
    if (mp_network_state.game_type != 0) {
        mp_menu_entry_mode = 5;
    } else if (mp_network_state.channel_id == -1) {
        mp_menu_entry_mode = 9;
    } else {
        mp_menu_entry_mode = 6;
    }
    mp_last_local_player_index = 0;
    level_request_mp(0x27, 1);
}
/* localdecomp:end func_L39_005E3B00 */
