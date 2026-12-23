#include "common.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L04_00362F18 (src/levels/shared/L04_00362CE0.c) */
#include "vu0.h"
extern void moby_set_state(void *, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);

/* localdecomp:start func_L04_00361F10 */
extern s32 moby_substate_entered(void *);
extern s32 func_0037E208(s32, s32);
extern s32 func_003883C8(void *);
extern f32 func_00388800(void *, void *);
extern s32 tyhrranoid_three_eyed_target_behind_post(u8 *, u8 *);
extern void moby_set_state(void *, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern s32 moby_is_triggered(void *);
extern void func_0039FE80(s32, s32, void *);
extern u8 *shape_group_table_marcadia_us;
extern u8 *moby_array_base_marcadia_us;

/* Decides the next state of a moby with a data block: sets a random delay, then on timer expiry
 * picks moby_set_state targets from its flags and distance to a target; returns 1 if it changed
 * state, else 0. */
s32 tyhrranoid_three_eyed_check_combat_start_us(u8 *a0) {
    u8 *pv = *(u8 **)(a0 + 0x68);
    u8 *row;
    u8 *nav;
    s32 ok;
    if (moby_substate_entered(a0) != 0 && *(s32 *)(pv + 0x374) == 0 && *(s16 *)(pv + 0x2F6) == 0) {
        *(s16 *)(pv + 0x2F6) = func_0037E208(0, 40);
    }
    ok = 1;
    if (*(s32 *)(pv + 0x4F4) != -1 && moby_is_triggered(moby_array_base_marcadia_us + (*(s32 *)(pv + 0x4F4) << 8)) == 0) {
        ok = 0;
    }
    if (*(s16 *)(pv + 0x234) == 1 && ok != 0 && func_003883C8(pv + 0x2F6) != 0) {
        if (*(s32 *)(pv + 0x504) != 0) {
            func_0039FE80(2, 0, a0);
        }
        moby_set_state(a0, 0xB, 3);
        if (*(s32 *)(pv + 0x30C) != -1) {
            moby_set_state(a0, 9, -1);
        } else if (*(s32 *)(pv + 0x304) != -1) {
            moby_set_state(a0, 10, -1);
        } else if (*(s32 *)(pv + 0x38C) != -1 && (row = shape_group_table_marcadia_us + *(s32 *)(pv + 0x38C) * 0x30, *(s16 *)(row + 0x32) != 0)) {
            moby_set_state(a0, 10, -1);
        } else if (*(s32 *)(pv + 0x308) != 0 && pv[0x5F] == 0) {
            if (0.5f < func_00388800(a0 + 0x10, pv + 0x320)) {
                moby_set_state(a0, 10, -1);
            } else if (tyhrranoid_three_eyed_target_behind_post(a0, pv) != 0) {
                moby_set_state(a0, 0x12, -1);
            } else {
                moby_set_state(a0, 0xD, -1);
            }
        }
        if (*(s32 *)(pv + 0x4E8) != 0) {
            moby_set_state(a0, 0xC, -1);
        }
        return 1;
    }
    if (*(s32 *)(pv + 0x4D8) != 0) {
        if (*(s32 *)(pv + 0x4D4) != -1 && (nav = shape_group_table_marcadia_us + *(s32 *)(pv + 0x4D4) * 0x30, *(s16 *)(nav + 0x32) != 0)) {
            if (a0[0x43] != 3) {
                func_003BE4F0(a0, 3, 0, 10);
            }
            moby_set_state(a0, 10, 4);
        }
        return 0;
    }
    if (*(s32 *)(pv + 0x2F8) != 0 && func_003883C8(pv + 0x2F6) != 0) {
        moby_set_state(a0, 6, 2);
        *(s32 *)(pv + 0x2F8) = 0;
        if (*(s32 *)(pv + 0x2F0) < 0x12C) {
            *(s32 *)(pv + 0x2F0) = func_0037E208(0x1E0, 0x258);
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L04_00361F10 */
