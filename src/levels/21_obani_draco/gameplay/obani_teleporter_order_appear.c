#include "common.h"
#include "names/levels/level_21.h"
#include "names/levels/shared.h"
#include "pvars/obani_draco.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/obani_draco_records.h"


/* localdecomp:start func_L21_003AFED0 */
extern u8 obani_teleporter_vtable[];

typedef struct {
    /* 0x000 */ u8 pad_00[0x301];
    /* 0x301 */ u8 order;
} ObaniTeleporterOrderAppearVars;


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
s32 obani_teleporter_order_attack(struct Moby *moby, s32 mode) {
    struct ObaniTeleporterOrderAttackVars *pvars = moby->pvar;
    if (moby->state == 9) {
        return 0;
    }
    if (moby->behavior == 2) {
        return 1;
    }
    pvars->mode = mode;
    moby_set_state((s32)moby, 4, 2);
    return 1;
}
/* localdecomp:end func_L21_003AFEF0 */

/* localdecomp:start func_L21_003AFF40 */
void moby_set_state(s32, s32, s32);
/* Moves the enemy to state 3, substate 1 unless it is already in that substate or dying. Returns
   1 if it did. */
s32 obani_teleporter_order_idle(struct Moby *moby) {
    if (((moby->behavior) != 1) && ((moby->state) != 9)) {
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
s32 obani_teleporter_order_vanish(struct Moby *moby, s8 order) {
    struct Moby *moby_bytes = moby;
    ((struct ObaniTeleporterGetSpotVars *)moby_bytes->pvar)->order = order;
    if (moby_bytes->state == 9) {
        return 0;
    }
    if (moby_bytes->behavior != 3) {
        moby_set_state((s32)moby_bytes, 7, 3);
    }
    return 1;
}
/* localdecomp:end func_L21_003AFF88 */

/* localdecomp:start func_L21_003AFFE0 */
/* Records order in pvars +0x301 and, unless already in substate 3, moves the enemy to the given
   position and rotation and makes it teleport in (state 8). Returns 0 if it is dying. */
s32 obani_teleporter_order_appear(struct Moby *moby, u8 order, u8 *position, u8 *rotation) {
    ((ObaniTeleporterOrderAppearVars *)moby->pvar)->order = order;
    if (moby->state == 9) {
        return 0;
    }
    if (moby->behavior != 3) {
        moby_set_state(moby, 8, 3);
        *(vu0_q *)&moby->position = *(vu0_q *)position;
        *(vu0_q *)&moby->rotation = *(vu0_q *)rotation;
    }
    return 1;
}
/* localdecomp:end func_L21_003AFFE0 */

/* localdecomp:start func_L21_003B0068 */
/* Sets the two floats at pvars +0xEC and +0xF0 (probably movement settings) to 0.3 and 0.02 when
   enable is set, or clears both. */
void obani_teleporter_set_movement(struct Moby *moby, s32 enable) {
    struct ObaniTeleporterVars *pvars = moby->pvar;
    if (enable != 0) {
        pvars->reaction.hit_speed = 0.3f;
        pvars->reaction.hit_up_speed = 0.0200000014f;
    } else {
        *(s32 *)&pvars->reaction.hit_speed = 0;
        *(s32 *)&pvars->reaction.hit_up_speed = 0;
    }
}
/* localdecomp:end func_L21_003B0068 */

/* localdecomp:start func_L21_003B00A0 */
/* Stores the byte at pvars +0x300 (probably the last completed order). */
void obani_teleporter_set_status(struct Moby *moby, s8 value) {
    ((struct ObaniTeleporterGetSpotVars *)moby->pvar)->unk_300 = value;
}
/* localdecomp:end func_L21_003B00A0 */

/* localdecomp:start func_L21_003B00B0 */
/* Returns the byte at pvars +0x300. */
s8 obani_teleporter_get_status(struct Moby *moby) {
    return (((struct ObaniTeleporterGetSpotVars *)moby->pvar)->unk_300);
}
/* localdecomp:end func_L21_003B00B0 */

/* localdecomp:start func_L21_003B00C0 */
/* Stores the byte at pvars +0x301 (probably the requested order). */
void obani_teleporter_set_wanted_status(struct Moby *moby, s8 order) {
    ((struct ObaniTeleporterGetSpotVars *)moby->pvar)->order = order;
}
/* localdecomp:end func_L21_003B00C0 */

/* localdecomp:start func_L21_003B00D0 */
/* Returns the byte at pvars +0x301. */
s8 obani_teleporter_get_wanted_status(struct Moby *moby) {
    return (((struct ObaniTeleporterGetSpotVars *)moby->pvar)->order);
}
/* localdecomp:end func_L21_003B00D0 */

/* localdecomp:start func_L21_003B00E0 */
/* Stores the byte at pvars +0x302. */
void obani_teleporter_set_spot(struct Moby *moby, s8 value) {
    ((struct ObaniTeleporterGetSpotVars *)moby->pvar)->unk_302 = value;
}
/* localdecomp:end func_L21_003B00E0 */

/* localdecomp:start func_L21_003B00F0 */
/* Returns the byte at pvars +0x302. */
s8 obani_teleporter_get_spot(struct Moby *moby) {
    return (((struct ObaniTeleporterGetSpotVars *)moby->pvar)->unk_302);
}
/* localdecomp:end func_L21_003B00F0 */

/* localdecomp:start func_L21_003B0100 */
void moby_set_state(s32, s32, s32);
/* Returns 1 when the enemy is in substate 4; if it is also in state 9, moves it back to state 1. */
s32 obani_teleporter_is_hidden(struct Moby *moby) {
    if ((moby->behavior) == 4) {
        if ((moby->state) == 9) {
            moby_set_state((s32) moby, 1, -1);
        }
    }
    return (moby->behavior) == 4;
}
/* localdecomp:end func_L21_003B0100 */

/* localdecomp:start func_L21_003B0158 */
/* Returns 1 when the enemy is in substate 3. */
s32 obani_teleporter_is_teleporting(struct Moby *moby) {
    return (moby->behavior) == 3;
}
/* localdecomp:end func_L21_003B0158 */

/* localdecomp:start func_L21_003B0168 */
/* Returns 1 when the enemy is in substate 1. */
s32 obani_teleporter_is_idle(struct Moby *moby) {
    return (moby->behavior) == 1;
}
/* localdecomp:end func_L21_003B0168 */

/* localdecomp:start func_L21_003B0178 */
/* Returns 1 when the enemy is in substate 2. */
s32 obani_teleporter_is_attacking(struct Moby *moby) {
    return (moby->behavior) == 2;
}
/* localdecomp:end func_L21_003B0178 */

/* localdecomp:start func_L21_003B0188 */
/* Returns 1 when the enemy is in substate 0. */
s32 obani_teleporter_is_ready(struct Moby *moby) {
    return (moby->behavior) == 0;
}
/* localdecomp:end func_L21_003B0188 */
