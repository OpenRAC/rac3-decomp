#include "common.h"

/* declared by functions of L40_00420998.c, which this file was cut from */
extern s32 func_L39_005F33E0(s32, s32, u8 *);

/* localdecomp:start func_L40_00422100 */
extern u16 *D_L40_0028EA20[];
extern s32 D_L40_00248498;
extern u8 *D_L40_0024845C;

/* node_release_linked_units: sets every unit linked to a spawner or node (the list in D_L40_0028EA20 for the group at pVar +0, plus the eight direct indices from +0x10) that is in state 37 (0x25, waiting) to state 38 (0x26, ready).
 * @param moby the group moby */
void func_L40_00422100(u8 *moby) {
    s32 *vars;
    u16 *list;
    s32 i;
    s32 *direct;

    moby[0x30] = 255;
    vars = *(s32 **)(moby + 0x68);
    if (vars[0] != -1) {
        list = D_L40_0028EA20[vars[0]];
        while ((vars[0] & 0xFF) != 255 && vars[0] <= D_L40_00248498 && list != 0
               && ((s16)list[-1] >= 0 || list == D_L40_0028EA20[vars[0]])) {
            u8 *unit = D_L40_0024845C + ((*list & 0x7FFF) << 8);
            if (unit == 0) {
                break;
            }
            list++;
            if (unit[0x20] == 37) {
                unit[0x20] = 38;
            }
        }
    }
    direct = vars + 4;
    for (i = 0; i < 8; i++) {
        s32 e = *direct++;
        if (e != -1) {
            u8 *unit = (u8 *)((e << 8) + (s32)D_L40_0024845C);
            if (unit[0x20] == 37) {
                unit[0x20] = 38;
            }
        }
    }
}
/* localdecomp:end func_L40_00422100 */

/* localdecomp:start func_L40_00422208 */
extern u16 *D_L40_0028EA20[];
extern s32 D_L40_00248498;
extern u8 *D_L40_0024845C;

/* node_find_linked_unit: finds a unit of the given class among the group's linked mobys (same list as node_release_linked_units) that is waiting (state 37 or 38). For the Ranger legs class (4255) it prefers a unit without a team (+0x2B8 is -1).
 * @param moby the group moby
 * @param class_id the class to look for
 * @return the unit, or 0 */
void *func_L40_00422208(void *moby, s32 class_id) {
    s32 *vars = *(s32 **)((u8 *)moby + 0x68);
    u8 *found = 0;
    u16 *list;
    s32 i;

    if (vars[0] != -1) {
        list = D_L40_0028EA20[vars[0]];
        while ((vars[0] & 0xFF) != 255 && vars[0] <= D_L40_00248498 && list != 0
               && ((s16)list[-1] >= 0 || list == D_L40_0028EA20[vars[0]])) {
            u8 *unit = D_L40_0024845C + ((*list & 0x7FFF) << 8);
            if (unit == 0) {
                break;
            }
            if (*(s16 *)(unit + 0xAA) == class_id && (unit[0x20] == 37 || unit[0x20] == 38)) {
                if (class_id != 4255) {
                    return unit;
                }
                if (*(s32 *)(*(u8 **)(unit + 0x68) + 0x2B8) == -1) {
                    return unit;
                }
                if (found == 0) {
                    found = unit;
                }
            }
            list++;
        }
    }
    for (i = 0; i < 8; i++) {
        s32 e = vars[i + 4];
        if (e != -1) {
            u8 *unit = (u8 *)((e << 8) + (s32)D_L40_0024845C);
            if (*(s16 *)(unit + 0xAA) == class_id && (unit[0x20] == 37 || unit[0x20] == 38)) {
                return unit;
            }
        }
    }
    if (class_id == 4255) {
        return found;
    }
    return 0;
}
/* localdecomp:end func_L40_00422208 */
