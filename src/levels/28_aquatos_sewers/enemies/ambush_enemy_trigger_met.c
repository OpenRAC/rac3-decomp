#include "common.h"
#include "names/levels/level_28.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L28_00394890 */
extern u8 *moby_table_base_aquatos_sewers;
extern s32 point_in_shape_group(u8 *, s32);
extern s32 moby_is_triggered(u8 *);

/* Returns 1 when any of the moby's selected conditions is met: the point at pvars +0x220 is
   inside a shape group, a named moby has been triggered, or a named moby is gone (that reference
   is then cleared to -1). `which` picks one of two sets of three references; -1 means unused. */
s32 ambush_enemy_trigger_met(u8 *moby, s32 which) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 shape_group;
    s32 signal_index;
    s32 watched_index;
    u8 *watched;

    if (which != 0) {
        shape_group = *(s32 *)(pvars + 0x30C);
    } else {
        shape_group = *(s32 *)(pvars + 0x2F4);
    }
    if (which != 0) {
        signal_index = *(s32 *)(pvars + 0x314);
    } else {
        signal_index = *(s32 *)(pvars + 0x2FC);
    }
    if (which != 0) {
        watched_index = *(s32 *)(pvars + 0x31C);
    } else {
        watched_index = *(s32 *)(pvars + 0x304);
    }
    if (shape_group != -1) {
        if (point_in_shape_group(pvars + 0x220, shape_group) != 0) {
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
        if (watched == 0 || watched[0x20] == 0xFE || watched[0x20] == 0xFD) {
            if (which != 0) {
                *(s32 *)(pvars + 0x31C) = -1;
            } else {
                *(s32 *)(pvars + 0x304) = -1;
            }
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L28_00394890 */

/* localdecomp:start func_L28_00394988 */
extern s32 point_in_shape_group(u8 *, s32);

/* Returns 1 if the point at pvars +0x220 is inside the shape group named at pvars +0x310
   (`which` non-zero) or +0x2F8 (zero); -1 means no group. */
s32 ambush_enemy_point_in_wake_area(u8 *moby, s32 which) {
    u8 *pvars = *(u8 **)(moby + 104);
    s32 shape_group;
    if (which != 0) {
        shape_group = *(s32 *)(pvars + 784);
    } else {
        shape_group = *(s32 *)(pvars + 760);
    }
    if (shape_group != -1) {
        if (point_in_shape_group(pvars + 544, shape_group) != 0) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L28_00394988 */
