#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"

extern void wheeled_boss_set_state_us(u8 *, s32);

/* localdecomp:start func_L07_003B1F10 */
typedef struct Obj_3B37D0 {
    u8 pad0[0x34];
    u16 mode_flags;
    u8 pad36[0x43 - 0x36];
    u8 cur_seq;
    u8 pad44[0x68 - 0x44];
    u8 *vars;
    u8 pad6C[0x95 - 0x6C];
    u8 behavior;
} Obj_3B37D0;
typedef struct Vars_3B37D0 {
    u8 pad0[0xC8];
    f32 unk_C8;
    u8 padCC[0xD8 - 0xCC];
    s32 unk_D8;
    u8 padDC[0x658 - 0xDC];
    f32 unk_658;
    f32 unk_65C;
    s16 unk_660;
    u8 pad662[2];
    s16 unk_664;
    u8 pad666;
    u8 unk_667;
    u8 pad668[2];
    u8 unk_66A;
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
    Obj_3B37D0 *obj = (Obj_3B37D0 *)moby;
    Vars_3B37D0 *vars = (Vars_3B37D0 *)obj->vars;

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
        vars->unk_C8 = 0.16666667f;
        obj->mode_flags = obj->mode_flags | 0x5000;
        break;
    case 5:
        vars->unk_664 = rand_below_us(10) + 0x14;
        if (obj->behavior >= 2) {
            if (obj->cur_seq != 3) {
                moby_anim_blend_us(obj, 3, 0, 2);
            }
        } else {
            if (obj->cur_seq != 1) {
                moby_anim_blend_us(obj, 1, 0, 2);
            }
        }
        vars->unk_C8 = 0.16666667f;
        vars->unk_D8 = vars->unk_D8 | 0x10;
        break;
    case 6:
        vars->unk_660 = rand_below_us(0x1E) + 0x3C;
        break;
    case 7:
        moby_set_triggered(obj, 0);
        vars->unk_66A = 0;
        vars->unk_C8 = (rand_range_us(0.0f, 1.0f) + 3.0f) * 0.016666668f;
        vars->unk_658 = rand_range_us(0.0f, 2.0f);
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
