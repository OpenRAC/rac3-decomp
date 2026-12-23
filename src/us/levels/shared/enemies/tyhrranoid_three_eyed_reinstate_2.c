#include "common.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L04_003631D0 (src/levels/shared/L04_00362CE0.c) */
#include "vu0.h"
extern void moby_set_state(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_substate_entered(void *);
extern s32 func_0037E208(s32, s32);
extern s32 func_003883C8(void *);
extern f32 func_00388800(void *, void *);
extern s32 tyhrranoid_three_eyed_target_behind_post(u8 *, u8 *);
extern void moby_set_state(void *, s32, s32);
extern u8 *shape_group_table_marcadia_us;

/* localdecomp:start func_L04_00362198 */
extern s32 moby_substate_entered(void *);
extern s32 func_0037E208(s32, s32);
extern s32 func_003883C8(void *);
extern f32 func_00388800(void *, void *);
extern s32 tyhrranoid_three_eyed_target_behind_post(u8 *, u8 *);
extern void moby_set_state(void *, s32, s32);
extern s32 level_current_us;
extern u8 *shape_group_table_marcadia_us;

/* Moby AI check: sometimes arms a random 0-40 timer, and when the timer fires picks the next state
 * via moby_set_state (9, 10, 0x12 or 0xD) from the target fields; returns 1 when a transition was
 * made. */
s32 tyhrranoid_three_eyed_check_combat_start_no_alert_us(u8 *a0) {
    u8 *pv = *(u8 **)(a0 + 0x68);
    u8 *row;
    if (moby_substate_entered(a0) != 0 && *(s32 *)(pv + 0x374) == 0 && *(s16 *)(pv + 0x2F6) == 0) {
        if (level_current_us == 0x1D) {
            *(s32 *)(pv + 0x30C) = -1;
        }
        *(s16 *)(pv + 0x2F6) = func_0037E208(0, 40);
    }
    if (*(s16 *)(pv + 0x234) != 1) {
        return 0;
    }
    if (func_003883C8(pv + 0x2F6) != 0) {
        if (level_current_us != 0x1D || *(s32 *)(pv + 0x4D8) == 0) {
            moby_set_state(a0, 0xB, 3);
            if (*(s32 *)(pv + 0x30C) != -1) {
                moby_set_state(a0, 9, -1);
            } else if (*(s32 *)(pv + 0x304) != -1 || (*(s32 *)(pv + 0x38C) != -1 && (row = shape_group_table_marcadia_us + *(s32 *)(pv + 0x38C) * 0x30, *(s16 *)(row + 0x32) != 0))) {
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
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L04_00362198 */
