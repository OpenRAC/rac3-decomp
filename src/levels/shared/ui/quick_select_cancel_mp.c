#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_006770F8 */
extern u8 quick_select_cancel_flags_mp[8];
/* Flags that the player's pending quick select should be dropped. */
void quick_select_cancel_mp(s32 player_index) {
    quick_select_cancel_flags_mp[player_index] = 1;
}
/* localdecomp:end func_L39_006770F8 */

/* localdecomp:start func_L39_00677110 */
extern u8 quick_select_cancel_flags_mp[8];

/* Returns the player's flag that asks to drop the pending quick select. */
u8 quick_select_cancel_get_mp(s32 player_index) {
    return quick_select_cancel_flags_mp[player_index];
}
/* localdecomp:end func_L39_00677110 */

/* localdecomp:start func_L39_00677120 */
extern u8 quick_select_cancel_flags_mp[8];

/* Clears the player's flag that asks to drop the pending quick select. */
void quick_select_cancel_clear_mp(s32 player_index) {
    quick_select_cancel_flags_mp[player_index] = 0;
}
/* localdecomp:end func_L39_00677120 */

/* localdecomp:start func_L39_00677130 */
extern s32 quick_select_hold_states_mp[2];
/* Returns the player's quick select hold state to idle. */
void quick_select_hold_reset_mp(s32 player_index) {
    quick_select_hold_states_mp[player_index] = 0;
}
/* localdecomp:end func_L39_00677130 */

/* localdecomp:start func_L39_00677148 */
extern s32 quick_select_hold_states_mp[2];
/* Starts the player's quick select hold delay if it is idle. */
void quick_select_hold_start_mp(s32 player_index) {
    if (quick_select_hold_states_mp[player_index] == 0) {
        quick_select_hold_states_mp[player_index] = 1;
    }
}
/* localdecomp:end func_L39_00677148 */

/* localdecomp:start func_L39_00677170 */
extern s32 quick_select_hold_states_mp[2];

/* Returns 1 when the player has held triangle long enough for the quick select ring to show
   (state 3). */
s32 quick_select_hold_done_mp(s32 player_index) {
    return quick_select_hold_states_mp[player_index] == 3;
}
/* localdecomp:end func_L39_00677170 */

/* localdecomp:start func_L39_00677190 */
typedef struct {
    u8 pad0[0x1C0];
    u32 w1C0;
} QuickSelectHoldPad;
typedef struct {
    u8 pad0[0x2534];
    QuickSelectHoldPad *p2534;
} QuickSelectHoldHero;
extern s32 quick_select_hold_states_mp[2];
extern s32 D_L39_002465B0_00677190;
extern s32 quick_select_hold_delays_mp[] __attribute__((section(".sdata")));
extern u8 *hero_local_get(s32);
extern u8 quick_select_cancel_get_mp(s32);
extern void quick_select_cancel_clear_mp(s32);
extern void quick_select_hold_reset_mp(s32);

/* Per-frame update of the quick select hold delay: state 1 loads the delay, state 2 counts it
   down and moves to state 3 if triangle is still held at the end. Releasing triangle early
   returns to idle, and the cancel flag clears everything. */
void quick_select_hold_update_mp(s32 player_index) {
    QuickSelectHoldHero *ratchet = (QuickSelectHoldHero *)hero_local_get(player_index);
    s32 *state = &quick_select_hold_states_mp[player_index];
    switch (*state) {
    case 0:
        break;
    case 1:
        quick_select_hold_delays_mp[player_index] = D_L39_002465B0_00677190;
        *state = 2;
        break;
    case 2:
        quick_select_hold_delays_mp[player_index]--;
        if (quick_select_cancel_get_mp(player_index) != 0) {
            quick_select_cancel_clear_mp(player_index);
            quick_select_hold_reset_mp(player_index);
            return;
        }
        if (quick_select_hold_delays_mp[player_index] == 0) {
            if (ratchet->p2534->w1C0 & 0x10) {
                (*state)++;
                return;
            }
        } else if (ratchet->p2534->w1C0 & 0x10) {
            return;
        }
        quick_select_hold_states_mp[player_index] = 0;
        break;
    }
}
/* localdecomp:end func_L39_00677190 */
