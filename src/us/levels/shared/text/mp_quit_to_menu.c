#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_005E3B00 (src/levels/shared/L39_005E31D8.c) */
extern s32 gui_context_index(void);
extern void mp_request_slot_hold(s32, s32);
extern void mp_player_menu_open_set(s32, s32);
extern s32 options_screen_get(s32);
extern void func_L01_00353138(s32);
extern s32 gui_context_index(void);
extern s32 options_screen_get(s32 a0);
extern void func_L01_00353138(s32 a0);

/* localdecomp:start func_L39_005E1590 */
extern s32 gui_context_index(void);
typedef struct { u8 pad[0x4500]; } D_002FB100_t;
extern D_002FB100_t *hero_local_get(s32 i);
extern void rumble_stop(s32, void *);
extern void pad_update_mp(void *);
extern void rumble_stop_all(void *);
extern void mp_request_slot_hold(s32, s32);
extern void mp_player_menu_open_set(s32, s32);
extern s32 options_screen_get(s32);
extern void func_L01_00353138(s32);
extern void level_request_mp(s32, s32);
extern s32 *mp_local_player_count_us;
__asm__(".extern D_L39_002412A0, 16");
extern s32 mp_profiles_start_state_us;
__asm__(".extern D_L39_002415C0, 16");
extern s32 D_001D7204_sda_005E1590;
typedef struct { u8 pad0[0x78]; s32 w78; u8 pad7C[0x174 - 0x7C]; s32 w174; } MpQuitNetworkState;
extern MpQuitNetworkState mp_network_state_us;
typedef struct { u8 pad[0x2534]; u8 *q; } MpQuitHero;

/* Resets each player's controller record (stops rumble, clears two bytes, calls helpers), then sets
 * a menu state of 5, 9 or 6 from the stored flags and calls `level_request_mp` with 0x27. */
void mp_quit_to_menu_us(void) {
    s32 i;
    MpQuitHero *p;
    for (i = 0; i < *mp_local_player_count_us; ) {
        p = (MpQuitHero *)hero_local_get(i++);
        rumble_stop(0, p->q);
        p->q[0x188] = 0;
        p->q[0x189] = 0;
        pad_update_mp(p->q);
        rumble_stop_all(p->q);
    }
    mp_request_slot_hold(gui_context_index(), 10);
    mp_player_menu_open_set(gui_context_index(), 0);
    func_L01_00353138(options_screen_get(gui_context_index()));
    if (mp_network_state_us.w174 != 0) {
        mp_profiles_start_state_us = 5;
    } else if (mp_network_state_us.w78 == -1) {
        mp_profiles_start_state_us = 9;
    } else {
        mp_profiles_start_state_us = 6;
    }
    D_001D7204_sda_005E1590 = 0;
    level_request_mp(0x27, 1);
}
/* localdecomp:end func_L39_005E1590 */
