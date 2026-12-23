#include "common.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/target_registry_add.h"

/* localdecomp:start func_L40_0053DAE8 */
typedef struct { s32 id; s32 b; s32 c; } TargetRegistryEntry;
extern TargetRegistryEntry target_registry_0053DAE8[];
extern u8 *guber_find_unit(s32);

/* target_registry_add: Adds a unit (UID, team code) to the 40-entry target registry; the team sets the unit's +0xBE bits (0x10 for team 0, 0x08 for team 1, none otherwise). Returns -1 when the registry is full or the UID is unknown.
 * @param id the unit's UID.
 * @param team the team code.
 */
s32 target_registry_add(s32 uid, s32 team) {
    s32 i;
    u8 *unit;

    for (i = 0; i < 40; i++) {
        if (target_registry_0053DAE8[i].id == 0) {
            break;
        }
    }
    if (i == 40) {
        return -1;
    }
    unit = guber_find_unit(uid);
    target_registry_0053DAE8[i].c = (s32)unit;
    if (unit == 0) {
        return -1;
    }
    if (team == 0) {
        (*(u8 **)(unit + 0x1C))[0xBE] |= 0x10;
        (*(u8 **)(*(u8 **)&target_registry_0053DAE8[i].c + 0x1C))[0xBE] &= ~8;
    } else if (team == 1) {
        (*(u8 **)(unit + 0x1C))[0xBE] |= 8;
        (*(u8 **)(*(u8 **)&target_registry_0053DAE8[i].c + 0x1C))[0xBE] &= ~0x10;
    } else {
        (*(u8 **)(unit + 0x1C))[0xBE] &= ~8;
        (*(u8 **)(*(u8 **)&target_registry_0053DAE8[i].c + 0x1C))[0xBE] &= ~0x10;
    }
    target_registry_0053DAE8[i].b = team;
    target_registry_0053DAE8[i].id = uid;
    return 1;
}
/* localdecomp:end func_L40_0053DAE8 */

/* localdecomp:start func_L40_0053DC18 */
typedef struct { s32 id; s32 b; s32 c; } S_0053B368;
extern S_0053B368 target_registry[];

/* target_registry_remove: Removes a UID from the target registry.
 * @param id the UID.
 * @return 1 when removed, -1 when it was not there.
 */
s32 target_registry_remove(s32 uid) {
    s32 i;
    for (i = 0; i < 40; i++) {
        if (target_registry[i].id == uid) {
            target_registry[i].id = 0;
            return 1;
        }
    }
    return -1;
}
/* localdecomp:end func_L40_0053DC18 */
