#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L04_003649B8 (src/levels/shared/L04_00362CE0.c) */
#include "vu0.h"
extern void moby_set_state(void *, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 func_0037E208(s32, s32);
extern f32 func_00388800(void *, void *);
extern void moby_set_state(void *, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern s32 func_0037E208(s32, s32);
extern f32 func_00388800(void *, void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern f32 func_00388800(void *, void *);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 func_0037E208(s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 func_0037E208(s32, s32);
extern f32 func_00388800(void *, void *);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered();
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void moby_set_state(void *, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern s32 moby_state_entered();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern f32 func_00388800(void *, void *);
extern s32 moby_state_entered();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern s32 func_0037E208(s32, s32);
extern f32 func_00388A28(f32, f32);
extern f32 func_00388800(void *, void *);
extern s32 moby_state_entered();
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern f32 func_00388800(void *, void *);

/* localdecomp:start func_L04_00363900 */
extern s32 moby_state_entered();
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 func_0037E208(s32, s32);
extern void nav_goal_set_moby(void *, s32, void *);
extern void nav_goal_update_us(void *, void *, s32, s32);
extern void walker_step_facing_point(void *, void *);
extern f32 func_00388800(void *, void *);
extern f32 func_00388A28(f32, f32);
extern f32 func_00389468(f32, f32);

/* Walker chase step: when an animation ends it sets walker params and blends to animation 3 with a
 * random speed, and updates its path; returns 1 after calling moby_set_state 13 when it is within
 * 15 units of its target and facing it, else 0. */
s32 tyhrranoid_three_eyed_chase(u8 *a0) {
    u8 *pv = *(u8 **)(a0 + 0x68);
    if (moby_state_entered(a0) != 0) {
        walker_set_params(a0, 0.004444444552063942f, 0.10000000894069672f, 0.0069813174195587635f, 0.20943953096866608f);
        if (a0[0x43] != 3) {
            func_003BE4F0(a0, 3, 0, func_0037E208(8, 14));
        }
        nav_goal_set_moby(a0, *(s32 *)(pv + 0x230), pv + 0x410);
    }
    if (*(s32 *)(pv + 0x4E4) == 0) {
        *(s32 *)(pv + 0x460) = *(s32 *)(pv + 0x230);
        nav_goal_update_us(a0, pv + 0x410, 0, 0);
        walker_step_facing_point(a0, pv + 0x410);
    }
    if (*(f32 *)(pv + 0x120) < *(f32 *)(pv + 0x98) * 0.8f) {
        (*(s32 *)(pv + 0x450))++;
    }
    if (*(s32 *)(pv + 0x230) != *(s32 *)(pv + 0x460)) {
        nav_goal_set_moby(a0, *(s32 *)(pv + 0x230), pv + 0x410);
    }
    if (func_00388800(a0 + 0x10, pv + 0x220) < 15.0f
        && func_00389468(*(f32 *)(a0 + 0xF8), func_00388A28(*(f32 *)(pv + 0x220) - *(f32 *)(a0 + 0x10), *(f32 *)(pv + 0x224) - *(f32 *)(a0 + 0x14))) < 0.17453292f) {
        moby_set_state(a0, 0xD, -1);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L04_00363900 */
