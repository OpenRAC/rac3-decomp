#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L04_00364B90 (src/levels/shared/L04_00362CE0.c) */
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
extern s32 level_current_us;
extern void moby_set_state(void *, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern f32 func_00388800(void *, void *);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 func_0037E208(s32, s32);
extern s32 level_current_us;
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
extern s32 func_00388398(void *);
extern s32 moby_state_entered();
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern f32 func_00388800(void *, void *);
extern s32 level_current_us;
extern s32 moby_state_entered();
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 func_0037E208(s32, s32);
extern f32 func_00388800(void *, void *);
extern f32 func_00388A28(f32, f32);
extern f32 func_00389468(f32, f32);

/* localdecomp:start func_L04_00363AC0 */
extern s32 moby_state_entered();
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 func_0037E208(s32, s32);
extern void func_00388830(void *, void *, f32);
extern void walker_frame_move_to(void *, void *);
extern f32 func_00388800(void *, void *);
extern f32 func_00388A28(f32, f32);
extern f32 func_00389468(f32, f32);
extern s32 func_00388398(void *);
extern s32 level_current_us;

/* Walker check: if `moby_state_entered` is true, sets walker params and blends to animation 3; then
 * aims a point 2 units ahead and, if close to the stored target and facing it (or a timer expires),
 * switches to state 0xD and returns 1, else 0. */
s32 tyhrranoid_three_eyed_run_forward(u8 *a0) {
    u8 *pv = *(u8 **)(a0 + 0x68);
    vu0_v4 d;
    if (moby_state_entered(a0) != 0) {
        walker_set_params(a0, 0.004444444552063942f, 0.10000000894069672f, 0.0069813174195587635f, 0.20943953096866608f);
        if (a0[0x43] != 3) {
            func_003BE4F0(a0, 3, 0, func_0037E208(8, 0xE));
        }
    }
    *(vu0_q *)&d = *(vu0_q *)(a0 + 0xC0);
    func_00388830(&d, &d, 2.0f);
    vec_add_ab(&d, &d, a0 + 0x10);
    walker_frame_move_to(a0, &d);
    if (level_current_us != 0x16 && func_00388800(a0 + 0x10, pv + 0x220) < 15.0f
        && func_00389468(*(f32 *)(a0 + 0xF8), func_00388A28(*(f32 *)(pv + 0x220) - *(f32 *)(a0 + 0x10), *(f32 *)(pv + 0x224) - *(f32 *)(a0 + 0x14))) < 0.17453292f) {
        moby_set_state(a0, 0xD, -1);
        return 1;
    }
    if (func_00388398(pv + 0x4E8) != 0) {
        *(s32 *)(pv + 0x4E8) = 1;
        moby_set_state(a0, 0xD, -1);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L04_00363AC0 */
