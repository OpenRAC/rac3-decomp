#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L04_00363AA0 (src/levels/shared/L04_00362CE0.c): 0.0024 -> 0.00166667; 0.04 -> 0.0333333; 0.0100531 -> 0.00698132; 0.251327 -> 0.20944; 8 -> 10 */
#include "vu0.h"
extern void moby_set_state(void *, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);

/* localdecomp:start func_L04_00362A20 */
extern s32 moby_state_entered();
extern void walker_set_params(void *, f32, f32, f32, f32);
extern s32 walker_follow_path_by_index(void *, s32);
extern void moby_set_state(void *, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);

/* If `moby_state_entered` passes, sets walker_set_params and switches the animation to 2 via
 * moby_anim_blend; when `walker_follow_path_by_index` finishes it, sets moby state 3 and returns 1, else 0. */
s32 tyhrranoid_three_eyed_patrol_walk(u8 *a0) {
    u8 *pv = *(u8 **)(a0 + 0x68);
    if (moby_state_entered(a0) != 0) {
        walker_set_params(a0, 0.00166666671f, 0.0333333351f, 0.00698131742f, 0.209439531f);
        if (a0[0x43] != 2) {
            func_003BE4F0(a0, 2, 0, 10);
        }
    }
    if (walker_follow_path_by_index(a0, *(s32 *)(pv + 0x300)) != 0) {
        moby_set_state(a0, 3, -1);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L04_00362A20 */
