#include "common.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/target_registry_add.h"

/* localdecomp:start func_L40_0053DAE8 */
typedef struct {
    /* 0x00 */ s32 uid;
    /* 0x04 */ s32 b;
    /* 0x08 */ s32 unit;
} TargetRegistryEntry;
extern TargetRegistryEntry target_registry_0053DAE8[];
extern u8 *guber_find_unit(s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ u8 *unk_1C;
} TargetRegistryAddUnit;

typedef struct {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ u8 *unk_1C;
} TargetRegistryAddUnitView;



/*
 * Adds a unit (UID, team code) to the 40-entry target registry; the team sets the unit's +0xBE
 * bits (0x10 for team 0, 0x08 for team 1, none otherwise). Returns -1 when the registry is full or
 * the UID is unknown.
 * @param id the unit's UID.
 * @param team the team code.
 */
s32 target_registry_add(s32 uid, s32 team) {
    s32 i;
    TargetRegistryAddUnit *unit;

    for (i = 0; i < 40; i++) {
        if (target_registry_0053DAE8[i].uid == 0) {
            break;
        }
    }
    if (i == 40) {
        return -1;
    }
    unit = guber_find_unit(uid);
    target_registry_0053DAE8[i].unit = (s32)unit;
    if (unit == 0) {
        return -1;
    }
    if (team == 0) {
        (unit->unk_1C)[0xBE] |= 0x10;
        (((TargetRegistryAddUnitView *)(target_registry_0053DAE8[i].unit))->unk_1C)[0xBE] &= ~8;
    } else if (team == 1) {
        (unit->unk_1C)[0xBE] |= 8;
        (((TargetRegistryAddUnitView *)(target_registry_0053DAE8[i].unit))->unk_1C)[0xBE] &= ~0x10;
    } else {
        (unit->unk_1C)[0xBE] &= ~8;
        (((TargetRegistryAddUnitView *)(target_registry_0053DAE8[i].unit))->unk_1C)[0xBE] &= ~0x10;
    }
    target_registry_0053DAE8[i].b = team;
    target_registry_0053DAE8[i].uid = uid;
    return 1;
}
/* localdecomp:end func_L40_0053DAE8 */

/* localdecomp:start func_L40_0053DC18 */
extern TargetRegistryEntry target_registry[];

/*
 * Removes a UID from the target registry.
 * @param id the UID.
 * @return 1 when removed, -1 when it was not there.
 */
s32 target_registry_remove(s32 uid) {
    s32 i;
    for (i = 0; i < 40; i++) {
        if (target_registry[i].uid == uid) {
            target_registry[i].uid = 0;
            return 1;
        }
    }
    return -1;
}
/* localdecomp:end func_L40_0053DC18 */
