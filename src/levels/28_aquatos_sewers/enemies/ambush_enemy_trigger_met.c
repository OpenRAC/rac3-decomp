#include "common.h"
#include "names/levels/level_28.h"
#include "names/levels/shared.h"
#include "pvars/aquatos_sewers.h"
#include "structs/moby.h"

/* localdecomp:start func_L28_00394890 */
extern u8 *moby_table_base_aquatos_sewers;
extern s32 point_in_shape_group(u8 *, s32);
extern s32 moby_is_triggered(u8 *);

/* Returns 1 when any of the moby's selected conditions is met: the point at pvars +0x220 is
   inside a shape group, a named moby has been triggered, or a named moby is gone (that reference
   is then cleared to -1). `which` picks one of two sets of three references; -1 means unused. */
s32 ambush_enemy_trigger_met(struct Moby *moby, s32 which) {
    struct AmbushEnemyVars *pvars = moby->pvar;
    s32 shape_group;
    s32 signal_index;
    s32 watched_index;
    struct Moby *watched;

    if (which != 0) {
        shape_group = pvars->shape_group_30C;
    } else {
        shape_group = pvars->shape_group_2F4;
    }
    if (which != 0) {
        signal_index = pvars->signal_index_314;
    } else {
        signal_index = pvars->signal_index_2FC;
    }
    if (which != 0) {
        watched_index = pvars->watched_index_31C;
    } else {
        watched_index = pvars->watched_index_304;
    }
    if (shape_group != -1) {
        if (point_in_shape_group(&pvars->target_info.position, shape_group) != 0) {
            return 1;
        }
    }
    if (signal_index != -1) {
        if (moby_is_triggered(moby_table_base_aquatos_sewers + (signal_index << 8)) != 0) {
            return 1;
        }
    }
    if (watched_index != -1) {
        watched = moby_table_base_aquatos_sewers + (watched_index << 8);
        if (watched == 0 || watched->state == 0xFE || watched->state == 0xFD) {
            if (which != 0) {
                pvars->watched_index_31C = -1;
            } else {
                pvars->watched_index_304 = -1;
            }
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L28_00394890 */

/* localdecomp:start func_L28_00394988 */

/* Returns 1 if the point at pvars +0x220 is inside the shape group named at pvars +0x310
   (`which` non-zero) or +0x2F8 (zero); -1 means no group. */
s32 ambush_enemy_point_in_wake_area(struct Moby *moby, s32 which) {
    struct AmbushEnemyVars *pvars = moby->pvar;
    s32 shape_group;
    if (which != 0) {
        shape_group = pvars->shape_group_310;
    } else {
        shape_group = pvars->shape_group_2F8;
    }
    if (shape_group != -1) {
        if (point_in_shape_group(&pvars->target_info.position, shape_group) != 0) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L28_00394988 */
