#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_network.h"
#include "structs/text_types.h"
#include "structs/mp_hero.h"

extern s32 gui_context_index(void);
extern void mp_request_slot_hold(s32, s32);
extern void mp_player_menu_open_set(s32, s32);
extern s32 options_screen_get(s32);
extern void tyhrranoid_one_eyed_remove_quiet(s32);
extern s32 options_screen_get(s32 a0);
extern void tyhrranoid_one_eyed_remove_quiet(s32 a0);

/* localdecomp:start func_L39_005E1590 */
extern MpQuitToMenuView *hero_local_get_us(s32 i);
extern void rumble_stop(s32, void *);
extern void pad_update_mp(void *);
extern void rumble_stop_all(void *);
extern void level_request_mp_us(s32, s32);
extern s32 *mp_local_player_count_us;
__asm__(".extern D_L39_002412A0, 16");
extern s32 mp_profiles_start_state_us;
__asm__(".extern D_L39_002415C0, 16");
extern s32 D_001D7204_sda_005E1590;
extern struct MpNetworkState mp_network_state_us;

/* Resets each player's controller record (stops rumble, clears two bytes, calls helpers), then sets
 * a menu state of 5, 9 or 6 from the stored flags and calls `level_request_mp_us` with 0x27. */
void mp_quit_to_menu_us(void) {
    s32 i;
    struct MpHero *p;
    for (i = 0; i < *mp_local_player_count_us; ) {
        p = (struct MpHero *)hero_local_get_us(i++);
        rumble_stop(0, *(u8 **)&p->pad);
        (*(u8 **)&p->pad)[0x188] = 0;
        (*(u8 **)&p->pad)[0x189] = 0;
        pad_update_mp(*(u8 **)&p->pad);
        rumble_stop_all(*(u8 **)&p->pad);
    }
    mp_request_slot_hold(gui_context_index(), 10);
    mp_player_menu_open_set(gui_context_index(), 0);
    tyhrranoid_one_eyed_remove_quiet(options_screen_get(gui_context_index()));
    if (mp_network_state_us.game_type != 0) {
        mp_profiles_start_state_us = 5;
    } else if (mp_network_state_us.channel_id == -1) {
        mp_profiles_start_state_us = 9;
    } else {
        mp_profiles_start_state_us = 6;
    }
    D_001D7204_sda_005E1590 = 0;
    level_request_mp_us(0x27, 1);
}
/* localdecomp:end func_L39_005E1590 */
