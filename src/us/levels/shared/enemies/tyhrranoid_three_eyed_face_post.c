#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L04_00365818 (src/levels/shared/L04_00362CE0.c): 5 -> 6 */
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
extern s32 walker_turn_towards(void *, f32);
extern s32 moby_state_entered();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 walker_turn_towards(void *, f32);
extern s32 moby_state_entered();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);

/* localdecomp:start func_L04_00364710 */
extern s32 moby_state_entered();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 walker_turn_towards(void *, f32);
extern f32 func_00388730(void *, void *);

/* Turns the moby toward its target heading; once reached, picks the left or right turn state via
 * moby_set_state (0x13 or 0x16) and returns 2, else returns 0. */
s32 tyhrranoid_three_eyed_face_post(u8 *a0) {
    u8 *pv = *(u8 **)(a0 + 0x68);
    vu0_v4 d;
    s32 t;
    if (moby_state_entered(a0) != 0 && a0[0x43] != 3) {
        func_003BE4F0(a0, 3, 0, 6);
    }
    walker_turn_towards(a0, *(f32 *)(pv + 0x36C));
    if (*(f32 *)(a0 + 0xF8) == *(f32 *)(pv + 0x36C)) {
        t = *(s32 *)(pv + 0x308);
        if (t == 2) {
            vec_sub_ab(&d, pv + 0x220, pv + 0x320);
            t = 0.0f < func_00388730(&d, pv + 0x330) ? -1 : 1;
        }
        if (t == 1) {
            moby_set_state(a0, 0x13, -1);
        } else {
            moby_set_state(a0, 0x16, -1);
        }
        return 2;
    }
    return 0;
}
/* localdecomp:end func_L04_00364710 */
