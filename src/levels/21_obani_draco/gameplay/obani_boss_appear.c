#include "common.h"
#include "names/levels/level_21.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L21_003AA068 */
/* Returns 1 when the health in the moby's pvars (+0x30) is zero or less. */
s32 obani_boss_is_defeated(void *moby) {
    s32 var_v1;

    var_v1 = 1;
    if (!((*(f32 *)((u8 *)((*(void **)((u8 *)moby + 0x68))) + 0x30)) <= 0.0f)) {
        var_v1 = 0;
    }
    return var_v1;
}
/* localdecomp:end func_L21_003AA068 */

/* localdecomp:start func_L21_003AA090 */
/* Returns 1 when the moby is in state 0x18. */
s32 obani_boss_is_hit_reacting(void *moby) {
    return (*(u8 *)((u8 *)moby + 0x20)) == 0x18;
}
/* localdecomp:end func_L21_003AA090 */

/* localdecomp:start func_L21_003AA0A0 */
extern u8 obani_boss_vtable[];

/* from rac4-decomp's func_L01_003CC6B0 */
s32 obani_boss_get_vtable(s32 arg0, s32 index, u32 *count) {
    if (!index) {
        *count = 68;
        return (u32)obani_boss_vtable;
    }
    return 0;
}
/* localdecomp:end func_L21_003AA0A0 */

/* localdecomp:start func_L21_003AA0C0 */
void moby_set_state(void *, s32, s32);

/* Unless the moby is in state 0x18 or 0x19, stores mode in pvars +0x303 and moves it to state 1,
   substate mode + 2. Returns 1 if it did, else 0. */
s32 obani_boss_start_attack(void *moby, s32 mode) {
    u8 state = *(u8 *)((u8 *)moby + 0x20);
    u8 *pvars = *(u8 **)((u8 *)moby + 0x68);

    if (state == 0x18 || state == 0x19) {
        return 0;
    }
    *(s8 *)(pvars + 0x303) = mode;
    moby_set_state(moby, 1, mode + 2);
    return 1;
}
/* localdecomp:end func_L21_003AA0C0 */

/* localdecomp:start func_L21_003AA108 */
s32 obani_boss_is_defeated(void *arg0);
void moby_set_state(void *, s32, s32);

/* If the moby is in state 1 and still has health, restarts state 1 with substate 1 and returns
   1; otherwise returns 0. */
s32 obani_boss_start_taunt(void *moby) {
    if (*(u8 *)((u8 *)moby + 0x20) == 1) {
        if (obani_boss_is_defeated(moby) == 0) {
            moby_set_state(moby, 1, 1);
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L21_003AA108 */

/* localdecomp:start func_L21_003AA160 */
void moby_set_state(void *, s32, s32);

/* Stores order in pvars +0x301, then moves the moby to state 1, substate 7 and returns 1, unless
   it is already in substate 7 or in state 0x18 or 0x19. */
s32 obani_boss_vanish(void *moby, s8 order) {
    u8 state;

    *(s8 *)((u8 *)((*(void **)((u8 *)moby + 0x68))) + 0x301) = order;
    if (((*(u8 *)((u8 *)moby + 0x95)) == 7) || (state = (*(u8 *)((u8 *)moby + 0x20)), (state == 0x18)) || (state == 0x19)) {
        return 0;
    }
    moby_set_state(moby, 1, 7);
    return 1;
}
/* localdecomp:end func_L21_003AA160 */

/* localdecomp:start func_L21_003AA1C0 */
typedef int u128_003AA1C0 __attribute__((mode(TI)));
void moby_set_state(void *, s32, s32);

/* Like the substate 7 request, but for substate 8: also clears bit 1 of the moby's mode flags
   and gives it a new position and rotation. Returns 0 if it is already in substate 8 or in state
   0x18 or 0x19. */
s32 obani_boss_appear(u8 *moby, s8 order, u8 *position, u8 *rotation) {
    *(s8 *)(*(u8 **)(moby + 0x68) + 0x301) = order;
    if (moby[0x95] == 8 || moby[0x20] == 0x18 || moby[0x20] == 0x19) {
        return 0;
    }
    *(u16 *)(moby + 0x34) &= ~2;
    moby_set_state(moby, 1, 8);
    *(u128_003AA1C0 *)(moby + 0x10) = *(u128_003AA1C0 *)position;
    *(u128_003AA1C0 *)(moby + 0xF0) = *(u128_003AA1C0 *)rotation;
    return 1;
}
/* localdecomp:end func_L21_003AA1C0 */

/* localdecomp:start func_L21_003AA258 */
/* Sets the two floats at pvars +0xEC and +0xF0 (probably movement settings) to 0.3 and 0.02 when
   enable is set, or clears both. */
void func_L21_003AA258(u8 *moby, s32 enable) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    if (enable) {
        *(f32 *)(pvars + 0xEC) = 0.3f;
        *(f32 *)(pvars + 0xF0) = 0.0200000009f;
    } else {
        *(s32 *)(pvars + 0xEC) = 0;
        *(s32 *)(pvars + 0xF0) = 0;
    }
}
/* localdecomp:end func_L21_003AA258 */

/* localdecomp:start func_L21_003AA290 */
/* Stores a halfword at pvars +0x304. */
void obani_boss_set_health_floor(void *moby, s16 value) {
    *(s16 *)((u8 *)((*(void **)((u8 *)moby + 0x68))) + 0x304) = value;
}
/* localdecomp:end func_L21_003AA290 */

/* localdecomp:start func_L21_003AA2A0 */
/* Stores the byte at pvars +0x300. */
void obani_boss_set_status(void *moby, s8 value) {
    *(s8 *)((u8 *)((*(void **)((u8 *)moby + 0x68))) + 0x300) = value;
}
/* localdecomp:end func_L21_003AA2A0 */

/* localdecomp:start func_L21_003AA2B0 */
/* Returns the byte at pvars +0x300. */
s8 obani_boss_get_status(void *moby) {
    return (*(s8 *)((u8 *)((*(void **)((u8 *)moby + 0x68))) + 0x300));
}
/* localdecomp:end func_L21_003AA2B0 */

/* localdecomp:start func_L21_003AA2C0 */
/* Stores the byte at pvars +0x301 (probably the last requested order). */
void obani_boss_set_order(void *moby, s8 order) {
    *(s8 *)((u8 *)((*(void **)((u8 *)moby + 0x68))) + 0x301) = order;
}
/* localdecomp:end func_L21_003AA2C0 */

/* localdecomp:start func_L21_003AA2D0 */
/* Returns the byte at pvars +0x301. */
s8 obani_boss_get_order(void *moby) {
    return (*(s8 *)((u8 *)((*(void **)((u8 *)moby + 0x68))) + 0x301));
}
/* localdecomp:end func_L21_003AA2D0 */

/* localdecomp:start func_L21_003AA2E0 */
/* Stores the byte at pvars +0x302. */
void obani_boss_set_spot(void *moby, s8 value) {
    *(s8 *)((u8 *)((*(void **)((u8 *)moby + 0x68))) + 0x302) = value;
}
/* localdecomp:end func_L21_003AA2E0 */

/* localdecomp:start func_L21_003AA2F0 */
/* Returns the byte at pvars +0x302. */
s8 obani_boss_get_spot(void *moby) {
    return (*(s8 *)((u8 *)((*(void **)((u8 *)moby + 0x68))) + 0x302));
}
/* localdecomp:end func_L21_003AA2F0 */

/* localdecomp:start func_L21_003AA300 */
/* Returns 1 when the moby is in substate 9. */
s32 obani_boss_is_hidden(void *moby) {
    return (*(u8 *)((u8 *)moby + 0x95)) == 9;
}
/* localdecomp:end func_L21_003AA300 */

/* localdecomp:start func_L21_003AA310 */
/* Returns 1 when the moby is in substate 7 or 8. */
s32 obani_boss_is_warping(void *moby) {
    return (u32) ((*(u8 *)((u8 *)moby + 0x95)) - 7) < 2U;
}
/* localdecomp:end func_L21_003AA310 */
