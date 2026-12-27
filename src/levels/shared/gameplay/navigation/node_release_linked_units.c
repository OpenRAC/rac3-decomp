#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"

/* declared by functions of L40_00420998.c, which this file was cut from */

/* localdecomp:start func_L40_00422100 */
extern u16 *moby_group_table[];
extern s32 moby_group_last_index;
extern u8 *moby_array;

/*
 * Sets every unit linked to a spawner or node (the list in `moby_group_table` for the group at
 * pVar +0, plus the eight direct indices from +0x10) that is in state 37 (0x25, waiting) to state
 * 38 (0x26, ready).
 * @param moby the group moby.
 */
void node_release_linked_units(struct Moby *moby) {
    struct NodeReleaseLinkedUnitsVars *vars;
    u16 *list;
    s32 i;
    s32 *direct;

    moby->update_dist = 255;
    vars = moby->pvar;
    if (vars->moby_group_index != -1) {
        list = moby_group_table[vars->moby_group_index];
        while ((vars->moby_group_index & 0xFF) != 255 && vars->moby_group_index <= moby_group_last_index && list != 0
               && ((s16)list[-1] >= 0 || list == moby_group_table[vars->moby_group_index])) {
            struct Moby *unit = moby_array + ((*list & 0x7FFF) << 8);
            if (unit == 0) {
                break;
            }
            list++;
            if (unit->state == 37) {
                unit->state = 38;
            }
        }
    }
    direct = (s32 *)vars + 4;
    for (i = 0; i < 8; i++) {
        s32 e = *direct++;
        if (e != -1) {
            struct Moby *unit = (u8 *)((e << 8) + (s32)moby_array);
            if (unit->state == 37) {
                unit->state = 38;
            }
        }
    }
}
/* localdecomp:end func_L40_00422100 */

/* localdecomp:start func_L40_00422208 */

typedef struct {
    /* 0x000 */ u8 pad_00[0x2B8];
    /* 0x2B8 */ s32 unk_2B8;
} NodeFindLinkedUnitVarsView;


/*
 * Finds a unit of the given class among the group's linked mobys (same list as
 * node_release_linked_units) that is waiting (state 37 or 38). For the Ranger legs class (4255) it
 * prefers a unit without a team (+0x2B8 is -1).
 * @param moby the group moby
 * @param class_id the class to look for
 * @return the unit, or 0.
 */
void *node_find_linked_unit(struct Moby *moby, s32 class_id) {
    struct NodeFindLinkedUnitVars *vars = moby->pvar;
    u8 *found = 0;
    u16 *list;
    s32 i;

    if (vars->moby_group_index != -1) {
        list = moby_group_table[vars->moby_group_index];
        while ((vars->moby_group_index & 0xFF) != 255 && vars->moby_group_index <= moby_group_last_index && list != 0
               && ((s16)list[-1] >= 0 || list == moby_group_table[vars->moby_group_index])) {
            struct Moby *unit = moby_array + ((*list & 0x7FFF) << 8);
            if (unit == 0) {
                break;
            }
            if (unit->oclass == class_id && (unit->state == 37 || unit->state == 38)) {
                if (class_id != 4255) {
                    return unit;
                }
                if (((NodeFindLinkedUnitVarsView *)unit->pvar)->unk_2B8 == -1) {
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
        s32 e = ((s32 *)vars)[i + 4];
        if (e != -1) {
            struct Moby *unit = (struct Moby *)((e << 8) + (s32)moby_array);
            if (unit->oclass == class_id && (unit->state == 37 || unit->state == 38)) {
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
