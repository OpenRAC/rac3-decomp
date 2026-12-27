#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "vu0.h"
#include "structs/globals_moby.h"


/* declared by functions of L07_003CC2B0.c, which this file was cut from */
void blade_bot_set_state(void *, s32);

/* localdecomp:start func_L07_003CD2E8 */
extern void moby_anim_blend(void *, s32, s32, s32);
extern void blade_trail_reset(void *);
extern void moby_set_state(void *, s32, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x68];
    /* 0x68 */ u8 *pvar;
} BladeBotSetStateMoby;


/* Changes the bladed robot's state, setting the walker speeds or animation that go with it. */
void blade_bot_set_state(void *moby_ptr, s32 state) {
    u8 *moby = moby_ptr;
    struct BladeVars *vars = ((BladeBotSetStateMoby *)moby)->pvar;

    switch (state) {
    case 1:
    case 2:
    case 4:
        break;
    case 3:
        if (moby[0x43] != 0) {
            moby_anim_blend(moby, 0, 0, 0);
        }
        break;
    case 5:
    case 6:
        if (moby[0x43] != 0) {
            moby_anim_blend(moby, 0, 0, 4);
        }
        break;
    case 7:
        vars->accel = 0.00320000015f;
        vars->max_speed = 0.0500000045f;
        vars->brake = 0.00320000015f;
        if (moby[0x43] != 2) {
            moby_anim_blend(moby, 2, 0, 2);
        }
        break;
    case 8:
        vars->accel = 0.00800000038f;
        vars->max_speed = 0.100000009f;
        vars->brake = 0.00800000038f;
        if (moby[0x43] != 3) {
            moby_anim_blend(moby, 3, 0, 2);
        }
        break;
    case 9:
        vars->accel = 0.00720000034f;
        vars->max_speed = 0.160000011f;
        vars->brake = 0.00720000034f;
        if (moby[0x43] != 4) {
            moby_anim_blend(moby, 4, 0, 2);
        }
        break;
    case 10:
        if (moby[0x43] != 5) {
            moby_anim_blend(moby, 5, 0, 2);
        }
        break;
    case 11:
        if (moby[0x43] != 6) {
            moby_anim_blend(moby, 6, 0, 7);
        }
        break;
    case 12:
        if (moby[0x43] != 0xA) {
            moby_anim_blend(moby, 0xA, 0, 2);
        }
        break;
    case 13:
        if (moby[0x43] != 0xB) {
            moby_anim_blend(moby, 0xB, 0, 2);
        }
        break;
    case 14:
        blade_trail_reset(moby);
        vars->unk_407 = 1;
        if (moby[0x43] != 0xC) {
            moby_anim_blend(moby, 0xC, 0, 2);
        }
        break;
    case 15:
        blade_trail_reset(moby);
        vars->unk_407 = 1;
        if (moby[0x43] != 0xD) {
            moby_anim_blend(moby, 0xD, 0, 2);
        }
        break;
    case 16:
        blade_trail_reset(moby);
        vars->unk_407 = 1;
        if (moby[0x43] != 0xD) {
            moby_anim_blend(moby, 0xD, 0, 2);
        }
        break;
    case 17:
        if (moby[0x43] != 0xE) {
            moby_anim_blend(moby, 0xE, 0, 2);
        }
        break;
    case 18:
        if (moby[0x43] != 8) {
            moby_anim_blend(moby, 8, 0, 2);
        }
        break;
    case 19:
        if (moby[0x43] != 7) {
            moby_anim_blend(moby, 7, 0, 2);
        }
        break;
    case 20:
        if (moby[0x43] != 9) {
            moby_anim_blend(moby, 9, 0, 2);
        }
        break;
    case 21:
        blade_trail_reset(moby);
        vars->unk_407 = 1;
        if (moby[0x43] != 0xF) {
            moby_anim_blend(moby, 0xF, 0, 2);
        }
        break;
    case 22:
        if (moby[0x43] != 0x10) {
            moby_anim_blend(moby, 0x10, 0, 2);
        }
        break;
    case 23:
        if (moby[0x43] != 0x11) {
            moby_anim_blend(moby, 0x11, 0, 2);
        }
        break;
    }
    moby_set_state(moby, state, -1);
}
/* localdecomp:end func_L07_003CD2E8 */

/* localdecomp:start func_L07_003CD610 */
#include "structs/moby.h"
extern struct BladeBotAttackMaxRange blade_bot_attack_max_range[1];

/* Walks the robot around its target toward its assigned angle, at just inside the current
   attack's maximum range. */
void blade_bot_circle_step(struct Moby *moby) {
    extern void point_on_circle(f32 *, f32 *, f32, f32);
    extern f32 angle_sub(f32, f32);
    extern s32 walker_step_weaving(void *, f32 *, f32);
    extern void attack_spread_angle(void *);
    vu0_q goal[2];
    struct BladeBotVars *vars = moby->pvar;
    f32 weave;
    point_on_circle((f32 *)goal, &vars->target_info.position.x, vars->unk_410, blade_bot_attack_max_range[vars->attack].unk_00 - 0.5f);
    weave = angle_sub(vars->unk_414, vars->unk_410) * 0.15f;
    goal[1] = *(vu0_q *)&moby->position;
    walker_step_weaving(moby, (f32 *)goal, weave);
    attack_spread_angle(moby);
}
/* localdecomp:end func_L07_003CD610 */
