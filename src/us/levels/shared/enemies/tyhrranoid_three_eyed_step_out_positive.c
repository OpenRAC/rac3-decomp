#include "common.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L04_00365D80 (src/levels/shared/L04_00362CE0.c) */
#include "vu0.h"
extern void moby_set_state(void *, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 func_0037E208(s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern s32 func_0037E208(s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 func_0037E208(s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 func_0037E208(s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered();
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void moby_set_state(void *, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern s32 moby_state_entered();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern s32 func_0037E208(s32, s32);
extern s32 moby_state_entered();
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered();
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 func_0037E208(s32, s32);
extern s32 moby_state_entered();
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 func_0037E208(s32, s32);
extern s32 moby_state_entered();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern f32 moby_anim_frame_number(void *);
extern s32 moby_state_entered();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 func_0037E208(s32, s32);
extern s32 moby_state_entered();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered();
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 func_0037E208(s32, s32);
extern f32 moby_anim_frame_number(void *);
extern void tyhrranoid_three_eyed_guard_move(u8 *, u8 *, f32);
extern f32 tyhrranoid_three_eyed_lean_out_speed_us;
extern f32 tyhrranoid_three_eyed_lean_out_accel_us;
extern s32 moby_state_entered();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered();
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern f32 moby_anim_frame_number(void *);

/* localdecomp:start func_L04_00364C50 */
extern s32 moby_state_entered();
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 func_0037E208(s32, s32);
extern f32 moby_anim_frame_number(void *);
extern void tyhrranoid_three_eyed_guard_move(u8 *, u8 *, f32);
__asm__(".extern D_L04_001DD710, 4");
__asm__(".extern D_L04_001DD714, 4");
extern f32 tyhrranoid_three_eyed_lean_out_speed_us;
extern f32 tyhrranoid_three_eyed_lean_out_accel_us;

/* Steps a walker moby: when its anim ends sets walker params and plays animation 7 or 0xB with
 * random blend, calls `tyhrranoid_three_eyed_guard_move` when frame distance is between 3 and 12, and enters state
 * 0x17 returning 2 on flag 2. */
s32 tyhrranoid_three_eyed_step_out_positive(u8 *a0) {
    u8 *pv = *(u8 **)(a0 + 0x68);
    f32 d;
    if (moby_state_entered(a0) != 0) {
        walker_set_params(a0, tyhrranoid_three_eyed_lean_out_accel_us * 0.00027777778450399637f, tyhrranoid_three_eyed_lean_out_speed_us * 0.01666666753590107f, 0.0069813174195587635f, 0.20943953096866608f);
        if (a0[0x43] != 7) {
            func_003BE4F0(a0, 7, 0, func_0037E208(6, 0xC));
        }
        if ((*(u16 *)(a0 + 0x34) & 0x8000) && a0[0x43] != 0xB) {
            func_003BE4F0(a0, 0xB, 0, func_0037E208(6, 0xC));
        }
    }
    d = moby_anim_frame_number(a0);
    if (3.0f < d && d < 12.0f) {
        tyhrranoid_three_eyed_guard_move(a0, pv, 1.0f);
    }
    if (a0[0x60] & 2) {
        moby_set_state(a0, 0x17, -1);
        return 2;
    }
    return 0;
}
/* localdecomp:end func_L04_00364C50 */
