#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"

extern void wheeled_boss_set_state_us(u8 *, s32);

/* localdecomp:start func_L07_003B1F10 */
typedef struct Vars_3B37D0 {
    /* 0x000 */ u8  pad0[0xA0];
    /* 0x0A0 */ struct WalkerRecord walker;
    /* 0x190 */ u8 unk_190[0x4C8];
    /* 0x658 */ f32  phase;
    /* 0x65C */ f32  unk_65C;
    /* 0x660 */ s16  unk_660;
    /* 0x662 */ u8  pad662[2];
    /* 0x664 */ s16  timer;
    /* 0x666 */ u8  pad666;
    /* 0x667 */ u8  unk_667;
    /* 0x668 */ u8  pad668[2];
    /* 0x66A */ u8  unk_66A;
} Vars_3B37D0;
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern void moby_set_triggered(void *, s32);
extern f32 rand_range_us(f32, f32);
extern void moby_set_state(void *, s32, s32);

/* Handles entering state N for a moby: per state sets animation (moby_anim_blend), random timers
 * and speeds in its vars, and flags; e.g. state 5 picks a timer and animation 3 or 1. */
void wheeled_boss_set_state_us(u8 *moby, s32 state) {
    struct Moby *obj = (struct Moby *)moby;
    Vars_3B37D0 *vars = (Vars_3B37D0 *)obj->pvar;

    switch (state) {
    case 1:
        break;
    case 2:
        if (obj->cur_seq != 1) {
            moby_anim_blend_us(obj, 1, 0, 0);
        }
        break;
    case 3:
        break;
    case 4:
        vars->walker.max_speed = 0.16666667f;
        obj->mode_flags = obj->mode_flags | 0x5000;
        break;
    case 5:
        vars->timer = rand_below_us(10) + 0x14;
        if (obj->behavior >= 2) {
            if (obj->cur_seq != 3) {
                moby_anim_blend_us(obj, 3, 0, 2);
            }
        } else {
            if (obj->cur_seq != 1) {
                moby_anim_blend_us(obj, 1, 0, 2);
            }
        }
        vars->walker.max_speed = 0.16666667f;
        vars->walker.flags = vars->walker.flags | 0x10;
        break;
    case 6:
        vars->unk_660 = rand_below_us(0x1E) + 0x3C;
        break;
    case 7:
        moby_set_triggered(obj, 0);
        vars->unk_66A = 0;
        vars->walker.max_speed = (rand_range_us(0.0f, 1.0f) + 3.0f) * 0.016666668f;
        vars->phase = rand_range_us(0.0f, 2.0f);
        vars->unk_65C = rand_range_us(0.0f, 2.0f);
        if (obj->cur_seq != 0) {
            moby_anim_blend_us(obj, 0, 0, 4);
        }
        break;
    case 8:
        vars->unk_660 = 0x32;
        break;
    case 9:
        vars->unk_667 = 1 << rand_int_us(0, 1);
        vars->unk_660 = rand_below_us(0x1E) + 0x3C;
        break;
    case 10:
        moby_set_triggered(obj, 0);
        if (obj->cur_seq != 4) {
            moby_anim_blend_us(obj, 4, 0, 0);
        }
        break;
    case 11:
        if (obj->cur_seq != 6) {
            moby_anim_blend_us(obj, 6, 0, 0);
        }
        break;
    case 12:
        vars->unk_66A = 0;
        vars->unk_667 = 3;
        if (obj->cur_seq != 2) {
            moby_anim_blend_us(obj, 2, 0, 3);
        }
        break;
    }
    moby_set_state(obj, state, -1);
}
/* localdecomp:end func_L07_003B1F10 */
