#include "common.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L04_00363520 (src/levels/shared/L04_00362CE0.c) */
#include "vu0.h"
extern void moby_set_state(void *, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_substate_entered(void *);
extern s32 func_0037E208(s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern u8 *shape_group_table_marcadia_us;
extern s32 moby_substate_entered(void *);
extern s32 func_0037E208(s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 level_current_us;
extern u8 *shape_group_table_marcadia_us;
extern void moby_set_state(void *, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern u8 *shape_group_table_marcadia_us;

/* localdecomp:start func_L04_003624D0 */
extern s32 moby_substate_entered(void *);
extern void alert_group_e81e0(s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 func_0037E208(s32, s32);
extern s32 level_current_us;
extern u8 *shape_group_table_marcadia_us;

/* Checks whether a walking enemy should leave its current behaviour: when the walker test passes it
 * picks an animation and state (4, 6 or 7) and sets a random 0x244-0x258 timer, returning 1; for
 * level 0x1D it may switch to state 10. Otherwise returns 0. */
s32 tyhrranoid_three_eyed_check_lost_target(u8 *a0) {
    u8 *pv = *(u8 **)(a0 + 0x68);
    u8 *row;
    if (*(s16 *)(pv + 0x234) != 1 && moby_substate_entered(a0) == 0) {
        if (a0[0x21] != 0xFF) {
            alert_group_e81e0(a0[0x21], 0);
        }
        if (*(s32 *)(pv + 0x30C) == -1) {
            if (a0[0x43] != 2) {
                func_003BE4F0(a0, 2, 0, 10);
            }
            moby_set_state(a0, 4, 2);
            if (*(s32 *)(pv + 0x318) != 0) {
                moby_set_state(a0, 7, -1);
            }
            if (*(s32 *)(pv + 0x4E4) != 0) {
                if (a0[0x43] != 1) {
                    func_003BE4F0(a0, 1, 0, 10);
                }
                moby_set_state(a0, 4, 2);
            }
        } else {
            if (a0[0x43] != 0) {
                func_003BE4F0(a0, 0, 0, 10);
            }
            moby_set_state(a0, 6, 2);
        }
        *(s32 *)(pv + 0x2F0) = func_0037E208(0x244, 0x258);
        return 1;
    }
    if (level_current_us == 0x1D && *(s32 *)(pv + 0x4D8) != 0 && *(s32 *)(pv + 0x4D4) != -1
        && (row = shape_group_table_marcadia_us + *(s32 *)(pv + 0x4D4) * 0x30, *(s16 *)(row + 0x32) != 0)) {
        if (a0[0x43] != 3) {
            func_003BE4F0(a0, 3, 0, 10);
        }
        moby_set_state(a0, 10, 4);
    }
    return 0;
}
/* localdecomp:end func_L04_003624D0 */
