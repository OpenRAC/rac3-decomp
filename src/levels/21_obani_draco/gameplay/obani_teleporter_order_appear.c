#include "common.h"
#include "names/levels/level_21.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L21_003AFED0 */
extern u8 obani_teleporter_vtable[];

/* from rac4-decomp's func_L01_003CC6B0 */
s32 obani_teleporter_get_vtable(s32 arg0, s32 index, u32 *count) {
    if (index == 0) {
        *count = 68;
        return (u32)obani_teleporter_vtable;
    }
    return 0;
}
/* localdecomp:end func_L21_003AFED0 */

/* localdecomp:start func_L21_003AFEF0 */
void moby_set_state(s32, s32, s32);

/* Orders the enemy to attack (state 4, substate 2), storing mode in pvars +0x303. Returns 0 if
   it is dying (state 9), 1 otherwise. */
s32 obani_teleporter_order_attack(void *moby, s32 mode) {
    u8 *pvars = *(u8 **)((u8 *)moby + 0x68);
    if (*(u8 *)((u8 *)moby + 0x20) == 9) {
        return 0;
    }
    if (*(u8 *)((u8 *)moby + 0x95) == 2) {
        return 1;
    }
    *(s8 *)(pvars + 0x303) = mode;
    moby_set_state((s32)moby, 4, 2);
    return 1;
}
/* localdecomp:end func_L21_003AFEF0 */

/* localdecomp:start func_L21_003AFF40 */
void moby_set_state(s32, s32, s32);
/* Moves the enemy to state 3, substate 1 unless it is already in that substate or dying. Returns
   1 if it did. */
s32 obani_teleporter_order_idle(void *moby) {
    if (((*(u8 *)((u8 *)moby + 0x95)) != 1) && ((*(u8 *)((u8 *)moby + 0x20)) != 9)) {
        moby_set_state((s32) moby, 3, 1);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L21_003AFF40 */

/* localdecomp:start func_L21_003AFF88 */
void moby_set_state(s32, s32, s32);
/* Records order in pvars +0x301 and makes the enemy teleport out (state 7, substate 3). Returns
   0 if it is dying. */
s32 obani_teleporter_order_vanish(void *moby, s8 order) {
    u8 *moby_bytes = (u8 *)moby;
    *(s8 *)(*(u8 **)(moby_bytes + 0x68) + 0x301) = order;
    if (moby_bytes[0x20] == 9) {
        return 0;
    }
    if (moby_bytes[0x95] != 3) {
        moby_set_state((s32)moby_bytes, 7, 3);
    }
    return 1;
}
/* localdecomp:end func_L21_003AFF88 */

/* localdecomp:start func_L21_003AFFE0 */
/* Records order in pvars +0x301 and, unless already in substate 3, moves the enemy to the given
   position and rotation and makes it teleport in (state 8). Returns 0 if it is dying. */
s32 obani_teleporter_order_appear(u8 *moby, u8 order, u8 *position, u8 *rotation) {
    *(u8 *)(*(u8 **)(moby + 0x68) + 0x301) = order;
    if (moby[0x20] == 9) {
        return 0;
    }
    if (moby[0x95] != 3) {
        moby_set_state(moby, 8, 3);
        *(u128_t *)(moby + 0x10) = *(u128_t *)position;
        *(u128_t *)(moby + 0xF0) = *(u128_t *)rotation;
    }
    return 1;
}
/* localdecomp:end func_L21_003AFFE0 */

/* localdecomp:start func_L21_003B0068 */
/* Sets the two floats at pvars +0xEC and +0xF0 (probably movement settings) to 0.3 and 0.02 when
   enable is set, or clears both. */
void obani_teleporter_set_movement(void *moby, s32 enable) {
    u8 *pvars = *(u8 **)((u8 *)moby + 0x68);
    if (enable != 0) {
        *(f32 *)(pvars + 0xEC) = 0.3f;
        *(f32 *)(pvars + 0xF0) = 0.0200000014f;
    } else {
        *(s32 *)(pvars + 0xEC) = 0;
        *(s32 *)(pvars + 0xF0) = 0;
    }
}
/* localdecomp:end func_L21_003B0068 */

/* localdecomp:start func_L21_003B00A0 */
/* Stores the byte at pvars +0x300 (probably the last completed order). */
void obani_teleporter_set_status(void *moby, s8 value) {
    *(s8 *)((u8 *)((*(void **)((u8 *)moby + 0x68))) + 0x300) = value;
}
/* localdecomp:end func_L21_003B00A0 */

/* localdecomp:start func_L21_003B00B0 */
/* Returns the byte at pvars +0x300. */
s8 obani_teleporter_get_status(void *moby) {
    return (*(s8 *)((u8 *)((*(void **)((u8 *)moby + 0x68))) + 0x300));
}
/* localdecomp:end func_L21_003B00B0 */

/* localdecomp:start func_L21_003B00C0 */
/* Stores the byte at pvars +0x301 (probably the requested order). */
void obani_teleporter_set_wanted_status(void *moby, s8 order) {
    *(s8 *)((u8 *)((*(void **)((u8 *)moby + 0x68))) + 0x301) = order;
}
/* localdecomp:end func_L21_003B00C0 */

/* localdecomp:start func_L21_003B00D0 */
/* Returns the byte at pvars +0x301. */
s8 obani_teleporter_get_wanted_status(void *moby) {
    return (*(s8 *)((u8 *)((*(void **)((u8 *)moby + 0x68))) + 0x301));
}
/* localdecomp:end func_L21_003B00D0 */

/* localdecomp:start func_L21_003B00E0 */
/* Stores the byte at pvars +0x302. */
void obani_teleporter_set_spot(void *moby, s8 value) {
    *(s8 *)((u8 *)((*(void **)((u8 *)moby + 0x68))) + 0x302) = value;
}
/* localdecomp:end func_L21_003B00E0 */

/* localdecomp:start func_L21_003B00F0 */
/* Returns the byte at pvars +0x302. */
s8 obani_teleporter_get_spot(void *moby) {
    return (*(s8 *)((u8 *)((*(void **)((u8 *)moby + 0x68))) + 0x302));
}
/* localdecomp:end func_L21_003B00F0 */

/* localdecomp:start func_L21_003B0100 */
void moby_set_state(s32, s32, s32);
/* Returns 1 when the enemy is in substate 4; if it is also in state 9, moves it back to state 1. */
s32 obani_teleporter_is_hidden(void *moby) {
    if ((*(u8 *)((u8 *)moby + 0x95)) == 4) {
        if ((*(u8 *)((u8 *)moby + 0x20)) == 9) {
            moby_set_state((s32) moby, 1, -1);
        }
    }
    return (*(u8 *)((u8 *)moby + 0x95)) == 4;
}
/* localdecomp:end func_L21_003B0100 */

/* localdecomp:start func_L21_003B0158 */
/* Returns 1 when the enemy is in substate 3. */
s32 obani_teleporter_is_teleporting(void *moby) {
    return (*(u8 *)((u8 *)moby + 0x95)) == 3;
}
/* localdecomp:end func_L21_003B0158 */

/* localdecomp:start func_L21_003B0168 */
/* Returns 1 when the enemy is in substate 1. */
s32 obani_teleporter_is_idle(void *moby) {
    return (*(u8 *)((u8 *)moby + 0x95)) == 1;
}
/* localdecomp:end func_L21_003B0168 */

/* localdecomp:start func_L21_003B0178 */
/* Returns 1 when the enemy is in substate 2. */
s32 obani_teleporter_is_attacking(void *moby) {
    return (*(u8 *)((u8 *)moby + 0x95)) == 2;
}
/* localdecomp:end func_L21_003B0178 */

/* localdecomp:start func_L21_003B0188 */
/* Returns 1 when the enemy is in substate 0. */
s32 obani_teleporter_is_ready(void *moby) {
    return (*(u8 *)((u8 *)moby + 0x95)) == 0;
}
/* localdecomp:end func_L21_003B0188 */
