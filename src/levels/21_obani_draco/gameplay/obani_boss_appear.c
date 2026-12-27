#include "common.h"
#include "names/levels/level_21.h"
#include "names/levels/shared.h"
#include "pvars/obani_draco.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/obani_draco_records.h"

/* localdecomp:start func_L21_003AA068 */
/* Returns 1 when the health in the moby's pvars is zero or less. */
s32 obani_boss_is_defeated(struct Moby *moby) {
    s32 var_v1;

    var_v1 = 1;
    if (!((((struct ObaniBossAppearVars2 *)moby->pvar)->unk_30) <= 0.0f)) {
        var_v1 = 0;
    }
    return var_v1;
}
/* localdecomp:end func_L21_003AA068 */

/* localdecomp:start func_L21_003AA090 */
/* Returns 1 when the moby is in state 0x18. */
s32 obani_boss_is_hit_reacting(struct Moby *moby) {
    return (moby->state) == 0x18;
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
s32 obani_boss_start_attack(struct Moby *moby, s32 mode) {
    u8 state = moby->state;
    struct ObaniBossStartAttackVars *pvars = moby->pvar;

    if (state == 0x18 || state == 0x19) {
        return 0;
    }
    pvars->mode = mode;
    moby_set_state(moby, 1, mode + 2);
    return 1;
}
/* localdecomp:end func_L21_003AA0C0 */

/* localdecomp:start func_L21_003AA108 */
s32 obani_boss_is_defeated(struct Moby *arg0);
void moby_set_state(void *, s32, s32);

/* If the moby is in state 1 and still has health, restarts state 1 with substate 1 and returns
   1; otherwise returns 0. */
s32 obani_boss_start_taunt(struct Moby *moby) {
    if (moby->state == 1) {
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
s32 obani_boss_vanish(struct Moby *moby, s8 order) {
    u8 state;

    ((struct ObaniBossAppearVars2 *)moby->pvar)->order = order;
    if (((moby->behavior) == 7) || (state = (moby->state), (state == 0x18)) || (state == 0x19)) {
        return 0;
    }
    moby_set_state(moby, 1, 7);
    return 1;
}
/* localdecomp:end func_L21_003AA160 */

/* localdecomp:start func_L21_003AA1C0 */
void moby_set_state(void *, s32, s32);

/* Like the substate 7 request, but for substate 8: also clears bit 1 of the moby's mode flags
   and gives it a new position and rotation. Returns 0 if it is already in substate 8 or in state
   0x18 or 0x19. */
s32 obani_boss_appear(struct Moby *moby, s8 order, u8 *position, u8 *rotation) {
    ((struct ObaniBossAppearVars2 *)moby->pvar)->order = order;
    if (moby->behavior == 8 || moby->state == 0x18 || moby->state == 0x19) {
        return 0;
    }
    moby->mode_flags &= ~2;
    moby_set_state(moby, 1, 8);
    *(vu0_q *)&moby->position = *(vu0_q *)position;
    *(vu0_q *)&moby->rotation = *(vu0_q *)rotation;
    return 1;
}
/* localdecomp:end func_L21_003AA1C0 */

/* localdecomp:start func_L21_003AA258 */
/* Sets the two floats at pvars +0xEC and +0xF0 (probably movement settings) to 0.3 and 0.02 when
   enable is set, or clears both. */
void obani_boss_set_movement_enabled(struct Moby *moby, s32 enable) {
    struct ClassL21_003aa258Vars *pvars = moby->pvar;
    if (enable) {
        pvars->unk_EC = 0.3f;
        pvars->unk_F0 = 0.0200000009f;
    } else {
        *(s32 *)&pvars->unk_EC = 0;
        *(s32 *)&pvars->unk_F0 = 0;
    }
}
/* localdecomp:end func_L21_003AA258 */

/* localdecomp:start func_L21_003AA290 */
/* Stores a halfword at pvars +0x304. */
void obani_boss_set_health_floor(struct Moby *moby, s16 value) {
    ((struct ObaniBossAppearVars2 *)moby->pvar)->unk_304 = value;
}
/* localdecomp:end func_L21_003AA290 */

/* localdecomp:start func_L21_003AA2A0 */
/* Stores the byte at pvars +0x300. */
void obani_boss_set_status(struct Moby *moby, s8 value) {
    ((struct ObaniBossAppearVars2 *)moby->pvar)->unk_300 = value;
}
/* localdecomp:end func_L21_003AA2A0 */

/* localdecomp:start func_L21_003AA2B0 */
/* Returns the byte at pvars +0x300. */
s8 obani_boss_get_status(struct Moby *moby) {
    return (((struct ObaniBossAppearVars2 *)moby->pvar)->unk_300);
}
/* localdecomp:end func_L21_003AA2B0 */

/* localdecomp:start func_L21_003AA2C0 */
/* Stores the byte at pvars +0x301 (probably the last requested order). */
void obani_boss_set_order(struct Moby *moby, s8 order) {
    ((struct ObaniBossAppearVars2 *)moby->pvar)->order = order;
}
/* localdecomp:end func_L21_003AA2C0 */

/* localdecomp:start func_L21_003AA2D0 */
/* Returns the byte at pvars +0x301. */
s8 obani_boss_get_order(struct Moby *moby) {
    return (((struct ObaniBossAppearVars2 *)moby->pvar)->order);
}
/* localdecomp:end func_L21_003AA2D0 */

/* localdecomp:start func_L21_003AA2E0 */
/* Stores the byte at pvars +0x302. */
void obani_boss_set_spot(struct Moby *moby, s8 value) {
    ((struct ObaniBossAppearVars2 *)moby->pvar)->unk_302 = value;
}
/* localdecomp:end func_L21_003AA2E0 */

/* localdecomp:start func_L21_003AA2F0 */
/* Returns the byte at pvars +0x302. */
s8 obani_boss_get_spot(struct Moby *moby) {
    return (((struct ObaniBossAppearVars2 *)moby->pvar)->unk_302);
}
/* localdecomp:end func_L21_003AA2F0 */

/* localdecomp:start func_L21_003AA300 */
/* Returns 1 when the moby is in substate 9. */
s32 obani_boss_is_hidden(struct Moby *moby) {
    return (moby->behavior) == 9;
}
/* localdecomp:end func_L21_003AA300 */

/* localdecomp:start func_L21_003AA310 */
/* Returns 1 when the moby is in substate 7 or 8. */
s32 obani_boss_is_warping(struct Moby *moby) {
    return (u32) ((moby->behavior) - 7) < 2U;
}
/* localdecomp:end func_L21_003AA310 */
