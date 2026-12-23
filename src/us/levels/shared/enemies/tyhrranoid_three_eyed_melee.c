#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L04_003652B8 (src/levels/shared/L04_00362CE0.c): 5 -> 6 */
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
extern s32 moby_state_entered();
extern void moby_set_state(void *, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern s32 moby_state_entered();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);

/* localdecomp:start func_L04_003641D0 */
extern s32 moby_state_entered();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern f32 moby_anim_frame_number(void *);
extern void func_003BDA38(void *, s32, void *);
extern s32 ball_damage_pushed(void *, f32, void *, s32, f32, f32, s32, s32, s32);

/* Plays animation 0x16 and, while the animation frame number is between 14 and 19, applies
 * ball_damage_pushed at two attached points; when the animation ends calls moby_set_state 13 and
 * returns 2, else returns 0. */
s32 tyhrranoid_three_eyed_melee(u8 *a0) {
    u8 *pv = *(u8 **)(a0 + 0x68);
    vu0_v4 b;
    vu0_v4 a;
    f32 d;
    if (moby_state_entered(a0) != 0 && a0[0x43] != 0x16) {
        func_003BE4F0(a0, 0x16, 0, 6);
    }
    d = moby_anim_frame_number(a0);
    if (14.0f <= d && d < 19.0f && a0[0x42] == 0x16) {
        func_003BDA38(*(void **)(pv + 0x2FC), 0, &a);
        func_003BDA38(a0, 0, &b);
        ball_damage_pushed(a0, 0.5f, &a, 1, pv[0x45], 1.0f, 0, 1, 0);
        ball_damage_pushed(a0, 0.5f, &b, 1, pv[0x45], 1.0f, 0, 1, 0);
    }
    if (a0[0x60] & 2) {
        moby_set_state(a0, 0xD, -1);
        return 2;
    }
    return 0;
}
/* localdecomp:end func_L04_003641D0 */
