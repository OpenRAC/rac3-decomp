#include "common.h"

/* localdecomp:start func_L40_0053DAE8 */
typedef struct { s32 id; s32 b; s32 c; } S_0053DAE8;
extern S_0053DAE8 D_L40_003478D0_0053DAE8[];
extern u8 *func_L39_0066C1F0(s32);

/* target_registry_add: Adds a unit (UID, team code) to the 40-entry target registry; the team sets the unit's +0xBE bits (0x10 for team 0, 0x08 for team 1, none otherwise). Returns -1 when the registry is full or the UID is unknown.
 * @param id the unit's UID.
 * @param team the team code.
 */
s32 func_L40_0053DAE8(s32 uid, s32 team) {
    s32 i;
    u8 *unit;

    for (i = 0; i < 40; i++) {
        if (D_L40_003478D0_0053DAE8[i].id == 0) {
            break;
        }
    }
    if (i == 40) {
        return -1;
    }
    unit = func_L39_0066C1F0(uid);
    D_L40_003478D0_0053DAE8[i].c = (s32)unit;
    if (unit == 0) {
        return -1;
    }
    if (team == 0) {
        (*(u8 **)(unit + 0x1C))[0xBE] |= 0x10;
        (*(u8 **)(*(u8 **)&D_L40_003478D0_0053DAE8[i].c + 0x1C))[0xBE] &= ~8;
    } else if (team == 1) {
        (*(u8 **)(unit + 0x1C))[0xBE] |= 8;
        (*(u8 **)(*(u8 **)&D_L40_003478D0_0053DAE8[i].c + 0x1C))[0xBE] &= ~0x10;
    } else {
        (*(u8 **)(unit + 0x1C))[0xBE] &= ~8;
        (*(u8 **)(*(u8 **)&D_L40_003478D0_0053DAE8[i].c + 0x1C))[0xBE] &= ~0x10;
    }
    D_L40_003478D0_0053DAE8[i].b = team;
    D_L40_003478D0_0053DAE8[i].id = uid;
    return 1;
}
/* localdecomp:end func_L40_0053DAE8 */

/* localdecomp:start func_L40_0053DC18 */
typedef struct { s32 id; s32 b; s32 c; } S_0053B368;
extern S_0053B368 D_L40_003478D0[];

/* target_registry_remove: Removes a UID from the target registry.
 * @param id the UID.
 * @return 1 when removed, -1 when it was not there.
 */
s32 func_L40_0053DC18(s32 uid) {
    s32 i;
    for (i = 0; i < 40; i++) {
        if (D_L40_003478D0[i].id == uid) {
            D_L40_003478D0[i].id = 0;
            return 1;
        }
    }
    return -1;
}
/* localdecomp:end func_L40_0053DC18 */
