#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"

/* localdecomp:start func_L24_0035AB58 */
s32 timer_tick_short(void *);
void hover_enemy_end_charge(void *, s32);
s32 hover_enemy_can_change_mode(void *);
void hover_enemy_enter_mode(void *, u8);

/* When a different behavior is wanted, the delay timer has run out and the animation allows it,
   ends any charge and switches to the wanted behavior. */
void hover_enemy_try_change_mode(void *moby) {
    void *pvars;

    pvars = *(void **)((u8 *)moby + 0x68);
    if (((*(u8 *)((u8 *)moby + 0x95)) != (*(u8 *)((u8 *)pvars + 0x198))) && (timer_tick_short(pvars + 0x194) != 0) && (hover_enemy_can_change_mode(moby) != 0)) {
        hover_enemy_end_charge(moby, 0);
        hover_enemy_enter_mode(moby, (*(u8 *)((u8 *)pvars + 0x198)));
    }
}
/* localdecomp:end func_L24_0035AB58 */

/* localdecomp:start func_L24_0035ABD0 */
/* m2c3 */
s32 hover_enemy_reset_attack_timers(void *);                      /* extern */
s32 museum_enemy_set_state(void *, s32, s32);            /* extern */
s32 pick_random_reachable_point(void *);                          /* extern */
s32 rand_int(s32, s32);                /* extern */

void hover_enemy_enter_mode_0035ABD0(void *arg0, s32 arg1) __asm__("func_L24_0035ABD0");
/* Picks the opening state for a new behavior (random for behaviors 1 and 2) and enters it,
   unless the enemy is in mode 5. */
void hover_enemy_enter_mode_0035ABD0(void *moby, s32 mode) {
    s32 state;

    state = -1;
    switch (mode) {                                 /* irregular */
    case 1:
        if ((*(u8 *)((u8 *)(moby) + 0x95)) != mode) {
            hover_enemy_reset_attack_timers(moby);
        }
        state = rand_int(1, 3);
        break;
    case 3:
        state = 7;
        break;
    case 2:
        state = rand_int(4, 6);
        if (state == 6) {
            state = (pick_random_reachable_point(moby) == 0) ? 4 : state;
        }
        break;
    }
    if ((*(u8 *)((u8 *)(moby) + 0x95)) != 5) {
        museum_enemy_set_state(moby, state, mode);
    }
}
/* localdecomp:end func_L24_0035ABD0 */
