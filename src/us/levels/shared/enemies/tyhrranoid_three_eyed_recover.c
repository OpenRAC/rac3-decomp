#include "common.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L04_003655E8 (src/levels/shared/L04_00362CE0.c) */
#include "vu0.h"
extern void moby_set_state(void *, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 func_0037E208(s32, s32);
extern f32 func_00388800(void *, void *);
extern s32 tyhrranoid_three_eyed_target_behind_post(u8 *, u8 *);
extern void moby_set_state(void *, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern u8 *shape_group_table_marcadia_us;
extern s32 func_0037E208(s32, s32);
extern f32 func_00388800(void *, void *);
extern s32 tyhrranoid_three_eyed_target_behind_post(u8 *, u8 *);
extern void moby_set_state(void *, s32, s32);
extern s32 level_current_us;
extern u8 *shape_group_table_marcadia_us;
extern void moby_set_state(void *, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern f32 func_00388800(void *, void *);
extern s32 tyhrranoid_three_eyed_target_behind_post(u8 *, u8 *);
extern u8 *shape_group_table_marcadia_us;
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 func_0037E208(s32, s32);
extern s32 level_current_us;
extern u8 *shape_group_table_marcadia_us;
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 func_0037E208(s32, s32);
extern s32 anim_frame_reached_us(void *, f32);
extern s32 tyhrranoid_three_eyed_target_behind_post(u8 *, u8 *);
extern f32 func_00388800(void *, void *);
extern u8 *shape_group_table_marcadia_us;
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered();
extern void moby_set_state(void *, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern s32 moby_state_entered();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern f32 func_0037E250(f32, f32);
extern f32 func_00388800(void *, void *);
extern s32 moby_state_entered();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 func_0037E208(s32, s32);
extern f32 func_0037E250(f32, f32);
extern f32 func_00388800(void *, void *);
extern s32 moby_state_entered();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern f32 func_00388800(void *, void *);
extern s32 tyhrranoid_three_eyed_target_behind_post(u8 *, u8 *);
extern u8 *shape_group_table_marcadia_us;
extern s32 level_current_us;
extern s32 moby_state_entered();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 func_0037E208(s32, s32);
extern f32 func_00388800(void *, void *);
extern s32 moby_state_entered();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 func_0037E208(s32, s32);
extern f32 func_00388800(void *, void *);
extern s32 level_current_us;
extern s32 moby_state_entered();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 level_current_us;
extern s32 moby_state_entered();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 anim_frame_reached_us(void *, f32);
extern f32 func_00388800(void *, void *);
extern s32 level_current_us;
extern s32 moby_state_entered();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);

/* localdecomp:start func_L04_003644F0 */
extern s32 moby_state_entered();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 func_0037E208(s32, s32);
extern f32 func_0037E250(f32, f32);
extern s32 anim_frame_reached_us(void *, f32);
extern s32 tyhrranoid_three_eyed_target_behind_post(u8 *, u8 *);
extern f32 func_00388800(void *, void *);
extern u8 *shape_group_table_marcadia_us;
extern s32 level_current_us;

/* Per-frame behavior check for an enemy moby: when its random-timed animation test fires, picks
 * state 0xA, 0xB or 0xD from its pathing data and distance to targets, switches animation and
 * returns 2, else returns 0. */
s32 tyhrranoid_three_eyed_recover(u8 *a0) {
    u8 *pv = *(u8 **)(a0 + 0x68);
    u8 *row;
    if (moby_state_entered(a0) != 0) {
        if (a0[0x43] != 0x13) {
            func_003BE4F0(a0, 0x13, 0, func_0037E208(6, 10));
        }
        *(f32 *)(a0 + 0x48) = func_0037E250(0.899999976f, 1.5f);
    }
    if (anim_frame_reached_us(a0, 50.0f) != 0) {
        if (*(s32 *)(pv + 0x304) != -1 || tyhrranoid_three_eyed_target_behind_post(a0, pv) != 0) {
            moby_set_state(a0, 0xA, -1);
            if (func_00388800(a0 + 0x10, pv + 0x320) != 0.0f) {
                if (a0[0x43] != 4) {
                    func_003BE4F0(a0, 4, 0, 0xF);
                }
                moby_set_state(a0, 0xD, -1);
            }
        } else if (*(s32 *)(pv + 0x38C) != -1
            && (row = shape_group_table_marcadia_us + *(s32 *)(pv + 0x38C) * 0x30, *(s16 *)(row + 0x32) != 0)) {
            moby_set_state(a0, 0xA, -1);
        } else {
            moby_set_state(a0, 0xB, -1);
            if (func_00388800(a0 + 0x10, pv + 0x220) < 17.0f) {
                if (a0[0x43] != 4) {
                    func_003BE4F0(a0, 4, 0, 10);
                }
                moby_set_state(a0, 0xD, -1);
            }
        }
        if (a0[0x95] == 4) {
            moby_set_state(a0, 0xA, -1);
        }
        if (*(s32 *)(pv + 0x4E8) != 0 || (level_current_us == 0x10 && *(s32 *)(pv + 0x4E4) != 0)) {
            moby_set_state(a0, 0xD, -1);
        }
        return 2;
    }
    return 0;
}
/* localdecomp:end func_L04_003644F0 */
