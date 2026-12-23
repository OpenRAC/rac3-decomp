#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L07_003AF398 (src/levels/07_annihilation_nation/L07_003AF398.c) */
/* localdecomp:start func_L07_003ADB20 */
typedef struct Obj_3AF398 {
    u8 pad0[0x20];
    u8 b20;
    u8 pad21[0x68 - 0x21];
    u8 *vars;
    u8 pad6C[0x96 - 0x6C];
    u16 h96;
} Obj_3AF398;
typedef struct Vars_3AF398 {
    u8 pad0[0xD4];
    f32 fD4;
    u8 padD8[0xE8 - 0xD8];
    s16 hE8;
} Vars_3AF398;
extern void arena_turret_init(void *);
extern void arena_turret_update_common(void *);
extern s32 arena_turret_should_fire(void *);
extern void func_0039FE80(s32, s32, void *);
extern void moby_set_state(void *, s32, s32);
extern void turret_aim_at_target(void *);
extern void arena_turret_spin(void *, f32);
extern s32 moby_state_entered(void *);
extern void turret_fire_bolt_us(void *);
extern s32 func_003883C8(void *);
extern void class_sounds_stop(s32, void *);

/* Steps a five-state turret-like moby: raises and lowers an angle (up to 0.209), plays
 * moby_play_sound and calls `turret_fire_bolt_us` every 7 ticks while firing, and uses timer_tick_short
 * and moby_set_state to move between states 1 to 5. */
void arena_turret_update(Obj_3AF398 *obj) {
    Vars_3AF398 *vars;

    arena_turret_init(obj);
    arena_turret_update_common(obj);
    vars = (Vars_3AF398 *)obj->vars;
    switch (obj->b20) {
    case 1:
        if (arena_turret_should_fire(obj) != 0) {
            func_0039FE80(1, 4, obj);
            moby_set_state(obj, 2, -1);
        }
        break;
    case 2:
        vars->fD4 = vars->fD4 + 0.0069813174f;
        if (vars->fD4 > 0.20943953f) {
            vars->fD4 = 0.20943953f;
            moby_set_state(obj, 3, -1);
        }
        turret_aim_at_target(obj);
        arena_turret_spin(obj, vars->fD4);
        if (arena_turret_should_fire(obj) == 0) {
            moby_set_state(obj, 4, -1);
        }
        break;
    case 3:
        if (moby_state_entered(obj) != 0) {
            vars->hE8 = 0x12C;
        }
        obj->h96 = obj->h96 + 1;
        if (obj->h96 >= 7) {
            func_0039FE80(0, 0, obj);
            turret_fire_bolt_us(obj);
            obj->h96 = 0;
        }
        turret_aim_at_target(obj);
        arena_turret_spin(obj, vars->fD4);
        if (func_003883C8(&vars->hE8) != 0 || arena_turret_should_fire(obj) == 0) {
            moby_set_state(obj, 4, -1);
        }
        break;
    case 4:
        vars->fD4 = vars->fD4 - 0.0069813174f;
        if (vars->fD4 <= 0.0f) {
            vars->fD4 = 0.0f;
            if (arena_turret_should_fire(obj) != 0) {
                moby_set_state(obj, 5, -1);
            } else {
                class_sounds_stop(1, obj);
                moby_set_state(obj, 1, -1);
            }
        }
        arena_turret_spin(obj, vars->fD4);
        break;
    case 5:
        if (moby_state_entered(obj) != 0) {
            vars->hE8 = 0x78;
        }
        if (arena_turret_should_fire(obj) == 0) {
            class_sounds_stop(1, obj);
            moby_set_state(obj, 1, -1);
        } else if (func_003883C8(&vars->hE8) != 0) {
            moby_set_state(obj, 2, -1);
        }
        break;
    }
}
/* localdecomp:end func_L07_003ADB20 */
