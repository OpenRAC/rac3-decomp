#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L07_003AF398 */
extern void arena_turret_init(void *);
extern void arena_turret_update_common(u8 *);
extern s32 arena_turret_should_fire(u8 *);
extern void turret_aim_at_target(u8 *);
extern void arena_turret_spin();
extern void turret_fire_bolt(u8 *);
extern s32 moby_play_sound(s32, s32, void *);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered(void *);
extern s32 timer_tick_short(void *);
extern void class_sounds_stop(s32, void *);
/* Update of a turret, probably a gun turret: when its target is valid it spins up, fires every
   sixth frame while tracking the target, then spins down and waits before it can spin up again. */
void arena_turret_update(u8 *moby) {
    u8 *pvars;
    arena_turret_init(moby);
    arena_turret_update_common(moby);
    pvars = *(u8 **)(moby + 0x68);
    /* States: 1 idle, 2 spinning up, 3 firing, 4 spinning down, 5 pause. pvars +0xD4 is the spin
       rate in radians a frame. */
    switch (moby[0x20]) {
    case 1:
        if (arena_turret_should_fire(moby)) {
            moby_play_sound(1, 4, moby);
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        *(f32 *)(pvars + 0xD4) += 0.010053097f;
        if (*(f32 *)(pvars + 0xD4) > 0.25132743f) {
            *(f32 *)(pvars + 0xD4) = 0.25132743f;
            moby_set_state(moby, 3, -1);
        }
        turret_aim_at_target(moby);
        ((void (*)(void *, f32))arena_turret_spin)(moby, *(f32 *)(pvars + 0xD4));
        if (!arena_turret_should_fire(moby)) moby_set_state(moby, 4, -1);
        break;
    case 3:
        if (moby_state_entered(moby)) *(s16 *)(pvars + 0xE8) = 250;
        if (++*(u16 *)(moby + 0x96) >= 6) {
            moby_play_sound(0, 0, moby);
            turret_fire_bolt(moby);
            *(u16 *)(moby + 0x96) = 0;
        }
        turret_aim_at_target(moby);
        ((void (*)(void *, f32))arena_turret_spin)(moby, *(f32 *)(pvars + 0xD4));
        if (timer_tick_short(pvars + 0xE8) || !arena_turret_should_fire(moby))
            moby_set_state(moby, 4, -1);
        break;
    case 4:
        *(f32 *)(pvars + 0xD4) -= 0.010053097f;
        if (*(f32 *)(pvars + 0xD4) <= 0.0f) {
            *(f32 *)(pvars + 0xD4) = 0.0f;
            if (arena_turret_should_fire(moby)) moby_set_state(moby, 5, -1);
            else {
                class_sounds_stop(1, moby);
                moby_set_state(moby, 1, -1);
            }
        }
        ((void (*)(void *, f32))arena_turret_spin)(moby, *(f32 *)(pvars + 0xD4));
        break;
    case 5:
        if (moby_state_entered(moby)) *(s16 *)(pvars + 0xE8) = 100;
        if (!arena_turret_should_fire(moby)) {
            class_sounds_stop(1, moby);
            moby_set_state(moby, 1, -1);
        } else if (timer_tick_short(pvars + 0xE8)) moby_set_state(moby, 2, -1);
        break;
    }
}
/* localdecomp:end func_L07_003AF398 */
