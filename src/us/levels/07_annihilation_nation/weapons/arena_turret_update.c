#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_003ADB20 */
typedef struct Vars_3AF398 {
    u8 pad0[0xD4];
    f32 unk_D4;
    u8 padD8[0xE8 - 0xD8];
    s16 timer;
} Vars_3AF398;
extern void arena_turret_init(void *);
extern void arena_turret_update_common(void *);
extern s32 arena_turret_should_fire(void *);
extern void moby_play_sound_us(s32, s32, void *);
extern void moby_set_state(void *, s32, s32);
extern void turret_aim_at_target_us(void *);
extern void arena_turret_spin(void *, f32);
extern s32 moby_state_entered(void *);
extern void turret_fire_bolt_us(void *);
extern s32 timer_tick_short_us(void *);
extern void class_sounds_stop(s32, void *);

/* Steps a five-state turret-like moby: raises and lowers an angle (up to 0.209), plays
 * moby_play_sound and calls `turret_fire_bolt_us` every 7 ticks while firing, and uses timer_tick_short
 * and moby_set_state to move between states 1 to 5. */
void arena_turret_update_us(struct Moby *obj) {
    Vars_3AF398 *vars;

    arena_turret_init(obj);
    arena_turret_update_common(obj);
    vars = (Vars_3AF398 *)obj->pvar;
    switch (obj->state) {
    case 1:
        if (arena_turret_should_fire(obj) != 0) {
            moby_play_sound_us(1, 4, obj);
            moby_set_state(obj, 2, -1);
        }
        break;
    case 2:
        vars->unk_D4 = vars->unk_D4 + (DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME);
        if (vars->unk_D4 > (DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME)) {
            vars->unk_D4 = DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME;
            moby_set_state(obj, 3, -1);
        }
        turret_aim_at_target_us(obj);
        arena_turret_spin(obj, vars->unk_D4);
        if (arena_turret_should_fire(obj) == 0) {
            moby_set_state(obj, 4, -1);
        }
        break;
    case 3:
        if (moby_state_entered(obj) != 0) {
            vars->timer = 0x12C;
        }
        obj->state_time = obj->state_time + 1;
        if (obj->state_time >= 7) {
            moby_play_sound_us(0, 0, obj);
            turret_fire_bolt_us(obj);
            obj->state_time = 0;
        }
        turret_aim_at_target_us(obj);
        arena_turret_spin(obj, vars->unk_D4);
        if (timer_tick_short_us(&vars->timer) != 0 || arena_turret_should_fire(obj) == 0) {
            moby_set_state(obj, 4, -1);
        }
        break;
    case 4:
        vars->unk_D4 = vars->unk_D4 - (DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME);
        if (vars->unk_D4 <= 0.0f) {
            vars->unk_D4 = 0.0f;
            if (arena_turret_should_fire(obj) != 0) {
                moby_set_state(obj, 5, -1);
            } else {
                class_sounds_stop(1, obj);
                moby_set_state(obj, 1, -1);
            }
        }
        arena_turret_spin(obj, vars->unk_D4);
        break;
    case 5:
        if (moby_state_entered(obj) != 0) {
            vars->timer = 0x78;
        }
        if (arena_turret_should_fire(obj) == 0) {
            class_sounds_stop(1, obj);
            moby_set_state(obj, 1, -1);
        } else if (timer_tick_short_us(&vars->timer) != 0) {
            moby_set_state(obj, 2, -1);
        }
        break;
    }
}
/* localdecomp:end func_L07_003ADB20 */
