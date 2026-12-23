#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/text/mp_text_buffer_clear.h"

/* localdecomp:start func_L39_005E3A10 */
extern u8 mp_gui_text_buffers[];
extern s32 mp_memset(s32, s32, s32);
/* Clears the 512 byte GUI text buffer of a context. */
void mp_text_buffer_clear(s32 context) {
    mp_memset((s32)mp_gui_text_buffers + (context << 9), 0, 0x200);
}
/* localdecomp:end func_L39_005E3A10 */

/* localdecomp:start func_L39_005E3A40 */
extern u8 mp_gui_text_buffers[];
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
extern void func_L01_00353C80(s32);
/* Closes the current player's menu: clears the menu flags and closes the options screen. */
void mp_l39_menu_close(void) {
    s32 context = gui_context_index();
    mp_request_slot_hold(context, 10);
    mp_screen_fade_set(context, 0);
    mp_player_menu_open_set(context, 0);
    func_L01_00353C80(options_screen_get(context));
}
/* localdecomp:end func_L39_005E3A58 */

/* localdecomp:start func_L39_005E3AB8 */
extern s32 gui_context_index(void);
extern s32 pause_options_menu_get(s32 a0);
extern void gui_screen_set_next(s32 a0);
extern s32 options_screen_get(s32 a0);
extern void func_L01_00353C80(s32 a0);
/* Leaves the options screen for the pause options menu: queues that screen and closes the
   options screen. */
void mp_options_back(void) {
    gui_screen_set_next(pause_options_menu_get(gui_context_index()));
    func_L01_00353C80(options_screen_get(gui_context_index()));
}
/* localdecomp:end func_L39_005E3AB8 */

/* localdecomp:start func_L39_005E3B00 */
extern s32 gui_context_index(void);
typedef struct { u8 pad[0x4500]; } D_002FB100_t;
extern D_002FB100_t *hero_local_get(s32 i);
extern void rumble_stop(s32, void *);
extern void pad_update_mp(void *);
extern void rumble_stop_all(void *);
extern void mp_request_slot_hold(s32, s32);
extern void mp_player_menu_open_set(s32, s32);
extern s32 options_screen_get(s32);
extern void func_L01_00353C80(s32);
extern void level_request_mp(s32, s32);
extern s32 *mp_local_player_count;
__asm__(".extern D_L39_00241120, 16");
extern s32 mp_menu_entry_mode;
__asm__(".extern D_L39_00241440, 16");
extern s32 mp_last_local_player_index;
typedef struct { u8 pad0[0x78]; s32 w78; u8 pad7C[0x174 - 0x7C]; s32 w174; } MpQuitNetworkState;
extern MpQuitNetworkState mp_network_state;
typedef struct { u8 pad[0x2534]; u8 *q; } MpQuitHero;

/* Quits the match to the multiplayer menu: stops rumble for every player, closes the menu, picks
   which menu screen to open from the network state and loads level 39. */
void mp_quit_to_menu(void) {
    s32 i;
    MpQuitHero *ratchet;
    for (i = 0; i < *mp_local_player_count; ) {
        ratchet = (MpQuitHero *)hero_local_get(i++);
        rumble_stop(0, ratchet->q);
        ratchet->q[0x188] = 0;
        ratchet->q[0x189] = 0;
        pad_update_mp(ratchet->q);
        rumble_stop_all(ratchet->q);
    }
    mp_request_slot_hold(gui_context_index(), 10);
    mp_player_menu_open_set(gui_context_index(), 0);
    func_L01_00353C80(options_screen_get(gui_context_index()));
    if (mp_network_state.w174 != 0) {
        mp_menu_entry_mode = 5;
    } else if (mp_network_state.w78 == -1) {
        mp_menu_entry_mode = 9;
    } else {
        mp_menu_entry_mode = 6;
    }
    mp_last_local_player_index = 0;
    level_request_mp(0x27, 1);
}
/* localdecomp:end func_L39_005E3B00 */
