#include "common.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L04_00366200 (src/levels/shared/L04_00362CE0.c) */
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
extern s32 anim_frame_reached_us(void *, f32);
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
extern void func_00388830(void *, void *, f32);
extern s32 moby_state_entered();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void func_00388830(void *, void *, f32);
extern s32 moby_state_entered();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void func_00388830(void *, void *, f32);
extern s32 anim_frame_reached_us(void *, f32);
extern s32 moby_state_entered();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern f32 moby_anim_frame_number(void *);
extern s32 moby_state_entered();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 anim_frame_reached_us(void *, f32);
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
extern s32 anim_frame_reached_us(void *, f32);
extern s32 moby_state_entered();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern f32 moby_anim_frame_number(void *);
extern s32 moby_state_entered();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern f32 moby_anim_frame_number(void *);
extern s32 moby_state_entered();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 anim_frame_reached_us(void *, f32);
extern s32 moby_state_entered();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern f32 moby_anim_frame_number(void *);

/* localdecomp:start func_L04_003650A8 */
extern s32 moby_state_entered();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void func_00388830(void *, void *, f32);
extern s32 walker_jump_step(void *, f32, f32, f32);
extern void walker_step_in_place(void *);
extern f32 moby_anim_frame_number(void *);
extern s32 anim_frame_reached_us(void *, f32);
__asm__(".extern D_L04_001DD778, 4");
__asm__(".extern D_L04_001DD77C, 4");
__asm__(".extern D_L04_001DD780, 4");
__asm__(".extern D_L04_001DD784, 4");
__asm__(".extern D_L04_001DD794, 4");
__asm__(".extern D_L04_001DD798, 4");
__asm__(".extern D_L04_001DD79C, 4");
__asm__(".extern D_L04_001DD7A0, 4");
extern s32 tyhrranoid_three_eyed_leap_sequence_us;
extern f32 tyhrranoid_three_eyed_leap_takeoff_frame_us;
extern f32 tyhrranoid_three_eyed_leap_apex_frame_us;
extern f32 tyhrranoid_three_eyed_leap_land_frame_us;
extern f32 tyhrranoid_three_eyed_air_grow_rate_us;
extern f32 tyhrranoid_three_eyed_air_drag_us;
extern f32 tyhrranoid_three_eyed_air_gravity_switch_speed_us;
extern f32 tyhrranoid_three_eyed_air_fade_in_rate_us;

/* Per-frame update of a moby with a growth scale and fade-in: eases its size field and alpha toward
 * full, damps its velocity, runs `walker_jump_step`, and on its hit result sets animations and
 * returns 1; else may snap its height and returns 0. */
s32 tyhrranoid_three_eyed_airborne(u8 *a0) {
    u8 *pv = *(u8 **)(a0 + 0x68);
    u8 *c;
    u8 *c1;
    u8 *c2;
    u8 a;
    f32 lim;
    s32 t;
    f32 y;
    f32 s;
    if (moby_state_entered(a0) != 0) {
        *(f32 *)(pv + 0x1BC) = *(f32 *)(pv + 0x1B8) = 2.0f;
    }
    if (*(f32 *)(pv + 0x37C) < 1.0f) {
        *(f32 *)(pv + 0x37C) += tyhrranoid_three_eyed_air_grow_rate_us * 0.0166666675f;
        if (1.0f < *(f32 *)(pv + 0x37C)) {
            *(f32 *)(pv + 0x37C) = 1.0f;
        }
        *(f32 *)(a0 + 0x2C) = *(f32 *)(*(u8 **)(a0 + 0x24) + 0x24) * *(f32 *)(pv + 0x37C);
        c1 = *(u8 **)(pv + 0x2FC);
        if (c1 != 0) {
            *(f32 *)(c1 + 0x2C) = *(f32 *)(*(u8 **)(c1 + 0x24) + 0x24) * *(f32 *)(pv + 0x37C);
        }
    }
    a = a0[0x23];
    if (a < 0x7F) {
        t = a + (s32)(tyhrranoid_three_eyed_air_fade_in_rate_us * 0.0166666675f * 127.0f);
        *(s8 *)(a0 + 0x23) = t;
        if (*(s8 *)(a0 + 0x23) < 0) {
            a0[0x23] = 0x7F;
        }
        if (a0[0x23] == 0x7F) {
            *(u16 *)(a0 + 0x34) &= 0xD7FF;
        }
        c2 = *(u8 **)(pv + 0x2FC);
        if (c2 != 0) {
            c2[0x23] = a0[0x23];
            c2 = *(u8 **)(pv + 0x2FC);
            if (c2[0x23] == 0x7F) {
                *(u16 *)(c2 + 0x34) &= 0xD7FF;
            }
        }
    }
    s = tyhrranoid_three_eyed_air_drag_us;
    y = *(f32 *)(pv + 0x118);
    *(f32 *)(pv + 0x118) = 0.0f;
    *(f32 *)(pv + 0x120) *= s;
    func_00388830(pv + 0x110, pv + 0x110, *(f32 *)(pv + 0x120));
    lim = tyhrranoid_three_eyed_air_gravity_switch_speed_us * 0.0166666675f;
    *(f32 *)(pv + 0x118) = y;
    *(f32 *)(pv + 0x9C) = 0.0111111114f;
    if (lim < y) {
        *(f32 *)(pv + 0x9C) = 0.00277777785f;
    }
    if (*(u8 **)(pv + 0x378) != 0) {
        *(s32 *)(*(u8 **)(pv + 0x378) + 0x98) = 0;
    }
    if (walker_jump_step(a0, tyhrranoid_three_eyed_leap_takeoff_frame_us, tyhrranoid_three_eyed_leap_apex_frame_us, tyhrranoid_three_eyed_leap_land_frame_us) != 0) {
        *(f32 *)(a0 + 0x48) = 1.0f;
        walker_step_in_place(a0);
        *(f32 *)(pv + 0x1BC) = 0.75f;
        *(f32 *)(pv + 0x1B8) = 0.200000003f;
        *(f32 *)(pv + 0x9C) = 0.0055555557f;
        if (*(s32 *)(pv + 0x380) != 0) {
            moby_set_state(a0, 0xA, -1);
        } else {
            moby_set_state(a0, 1, 1);
            if (a0[0x43] != 0) {
                func_003BE4F0(a0, 0, 0, 10);
            }
            if (*(s32 *)(pv + 0x310) != -1) {
                moby_set_state(a0, 5, 6);
            } else if (*(s32 *)(pv + 0x300) != -1) {
                moby_set_state(a0, 2, -1);
            } else if (*(s32 *)(pv + 0x318) == 0) {
                moby_set_state(a0, 4, -1);
            }
        }
        if (*(s32 *)(pv + 0x30C) != -1) {
            moby_set_state(a0, 9, -1);
        }
        c = *(u8 **)(pv + 0x378);
        if (c != 0) {
            *(s32 *)(c + 0x98) = *(s32 *)(*(u8 **)(c + 0x24) + 0x10);
        }
        return 1;
    }
    if (tyhrranoid_three_eyed_leap_land_frame_us < moby_anim_frame_number(a0)) {
        *(f32 *)(pv + 0x1BC) = 0.75f;
        *(f32 *)(pv + 0x1B8) = 0.200000003f;
    }
    c = *(u8 **)(pv + 0x378);
    if (c != 0) {
        *(s32 *)(c + 0x98) = *(s32 *)(*(u8 **)(c + 0x24) + 0x10);
    }
    if (anim_frame_reached_us(a0, 18.0f) != 0 && a0[0x42] == tyhrranoid_three_eyed_leap_sequence_us) {
        *(f32 *)(a0 + 0x18) = *(f32 *)(pv + 0x100);
        qzero(pv + 0x110);
    }
    return 0;
}
/* localdecomp:end func_L04_003650A8 */
