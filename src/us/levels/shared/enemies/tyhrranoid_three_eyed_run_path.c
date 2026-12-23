#include "common.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L04_00363F80 (src/levels/shared/L04_00362CE0.c): 0.0064 -> 0.00444444; 0.12 -> 0.1; 0.0100531 -> 0.00698132; 0.251327 -> 0.20944; 8 -> 10 */
#include "vu0.h"
extern void moby_set_state(void *, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern f32 func_00388800(void *, void *);
extern s32 tyhrranoid_three_eyed_target_behind_post(u8 *, u8 *);
extern void moby_set_state(void *, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern u8 *shape_group_table_marcadia_us;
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
extern s32 level_current_us;
extern u8 *shape_group_table_marcadia_us;
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 tyhrranoid_three_eyed_target_behind_post(u8 *, u8 *);
extern f32 func_00388800(void *, void *);
extern u8 *shape_group_table_marcadia_us;
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered();
extern void walker_set_params(void *, f32, f32, f32, f32);
extern s32 walker_follow_path_by_index(void *, s32);
extern void moby_set_state(void *, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern s32 moby_state_entered();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern f32 func_00388800(void *, void *);
extern s32 *map_path_table_marcadia_us[];
extern s32 moby_state_entered();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern f32 func_00388800(void *, void *);

/* localdecomp:start func_L04_00362ED8 */
extern s32 moby_state_entered();
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 walker_l04_follow_path(u8 *, s32 *);
extern s32 walker_follow_path_by_index(void *, s32);
extern f32 func_00388800(void *, void *);
extern s32 tyhrranoid_three_eyed_target_behind_post(u8 *, u8 *);
extern void func_003BF360(void *, void *);
extern s32 *map_path_table_marcadia_us[];
extern u8 *shape_group_table_marcadia_us;
extern s32 level_current_us;

/* Picks the walker's next state after its current move ends: sets walker_set_params and a blend
 * when stuck, then returns 0 to keep going or, once the target is reached, chooses moby_set_state
 * 0xA, 0xB, 0xD or 0x12 from its fields and returns 1. */
s32 tyhrranoid_three_eyed_run_path(u8 *a0) {
    u8 *pv = *(u8 **)(a0 + 0x68);
    u8 *row;
    u8 *nav;
    if (moby_state_entered(a0) != 0) {
        walker_set_params(a0, 0.00444444455f, 0.100000009f, 0.00698131742f, 0.209439531f);
        if (a0[0x43] != 3) {
            func_003BE4F0(a0, 3, 0, 10);
        }
    }
    if (*(s32 *)(pv + 0x4E4) != 0) {
        if (walker_l04_follow_path(a0, map_path_table_marcadia_us[*(s32 *)(pv + 0x30C)]) == 0
            && (!(func_00388800(a0 + 0x10, pv + 0x220) < 6.0f) || *(s32 *)(pv + 0x4A4) != 0)) {
            return 0;
        }
        if (*(s32 *)(pv + 0x508) != 0) {
            *(u16 *)(a0 + 0x34) &= ~0x100;
            func_003BF360(a0 + 0xC0, a0 + 0xF0);
            *(s32 *)(pv + 0x4E4) = 0;
        }
        *(s32 *)(pv + 0x30C) = -1;
        if (*(s32 *)(pv + 0x304) != -1) {
            moby_set_state(a0, 0xA, -1);
        } else if (*(s32 *)(pv + 0x38C) != -1 && (row = shape_group_table_marcadia_us + *(s32 *)(pv + 0x38C) * 0x30, *(s16 *)(row + 0x32) != 0)) {
            moby_set_state(a0, 0xA, -1);
        } else if (*(s32 *)(pv + 0x308) != 0 && pv[0x5F] == 0) {
            if (0.5f < func_00388800(a0 + 0x10, pv + 0x320)) {
                moby_set_state(a0, 0xA, -1);
            } else if (tyhrranoid_three_eyed_target_behind_post(a0, pv) != 0) {
                moby_set_state(a0, 0x12, -1);
            } else {
                moby_set_state(a0, 0xD, -1);
            }
        } else {
            moby_set_state(a0, 0xB, -1);
        }
        if (level_current_us == 0x10 && *(s32 *)(pv + 0x4E4) != 0) {
            moby_set_state(a0, 0xD, -1);
        }
        return 1;
    }
    if (walker_follow_path_by_index(a0, *(s32 *)(pv + 0x30C)) == 0
        && (!(func_00388800(a0 + 0x10, pv + 0x220) < 6.0f) || *(s32 *)(pv + 0x4A4) != 0)) {
        return 0;
    }
    if (*(s32 *)(pv + 0x508) != 0) {
        *(s32 *)(pv + 0x4E4) = 0;
    }
    *(s32 *)(pv + 0x30C) = -1;
    if (*(s32 *)(pv + 0x304) != -1) {
        moby_set_state(a0, 0xA, -1);
    } else if (*(s32 *)(pv + 0x38C) != -1 && (nav = shape_group_table_marcadia_us + *(s32 *)(pv + 0x38C) * 0x30, *(s16 *)(nav + 0x32) != 0)) {
        moby_set_state(a0, 0xA, -1);
    } else if (*(s32 *)(pv + 0x308) != 0 && pv[0x5F] == 0) {
        if (0.5f < func_00388800(a0 + 0x10, pv + 0x320)) {
            moby_set_state(a0, 0xA, -1);
        } else if (tyhrranoid_three_eyed_target_behind_post(a0, pv) != 0) {
            moby_set_state(a0, 0x12, -1);
        } else {
            moby_set_state(a0, 0xD, -1);
        }
    } else {
        moby_set_state(a0, 0xB, -1);
    }
    return 1;
}
/* localdecomp:end func_L04_00362ED8 */
