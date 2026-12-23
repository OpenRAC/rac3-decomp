#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L40_00422358 */
typedef struct {
    u8 p0[0x20]; u8 state;
    u8 p21[0x68 - 0x21]; u8 *vars;
} NodeLinkedMoby;

extern NodeLinkedMoby *node_find_linked_unit(NodeLinkedMoby *, s32);

/* node_assign_defenders: hands a captured node's defenders to the new team: for the counts in pVar +0x30 (Siege Rangers, class 4255), +0x38 (Ball Bot spawners, 6646) and +0x34 (Shock Droids, 6683) it finds waiting linked units
 * (node_find_linked_unit), sets them to state 39 (0x27, go) and gives them the team (and the respawn delay or health they carry).
 * @param moby the node
 * @param team 0 Blue or 1 Red */
void node_assign_defenders(NodeLinkedMoby *moby, s32 team) {
    u8 *node_vars = moby->vars;
    s32 ranger_count = *(s32 *)(node_vars + 0x30);
    s32 ball_bot_count = *(s32 *)(node_vars + 0x38);
    s32 droid_count = *(s32 *)(node_vars + 0x34);
    s32 i;
    NodeLinkedMoby *unit;

    if (ranger_count > 0) {
        i = 0;
        while (i < ranger_count) {
            unit = node_find_linked_unit(moby, 4255);
            if (unit == 0) break;
            {
                NodeLinkedMoby *defender = unit;
                u8 *defender_pvar;
                defender->state = 39;
                defender_pvar = defender->vars;
                *(s32 *)(defender_pvar + 0x2B8) = team;
                *(s32 *)(defender_pvar + 0x34C) = *(s32 *)(defender_pvar + 0x3D8);
            }
            i++;
        }
    }
    if (ball_bot_count > 0) {
        i = 0;
        while (i < ball_bot_count) {
            unit = node_find_linked_unit(moby, 6646);
            if (unit == 0) break;
            {
                NodeLinkedMoby *defender = unit;
                u8 *defender_pvar;
                defender->state = 39;
                defender_pvar = defender->vars;
                *(s32 *)(defender_pvar + 0x1C0) = 500;
                *(s32 *)(defender_pvar + 0x1A0) = team;
            }
            i++;
        }
    }
    if (droid_count > 0) {
        i = 0;
        while (i < droid_count) {
            unit = node_find_linked_unit(moby, 6683);
            if (unit == 0) break;
            {
                NodeLinkedMoby *defender = unit;
                u8 *defender_pvar;
                defender->state = 39;
                defender_pvar = defender->vars;
                *(s32 *)(defender_pvar + 0x2AC) = team;
                *(s32 *)(defender_pvar + 0x2E8) = *(s32 *)(defender_pvar + 0x308);
            }
            i++;
        }
    }
}
/* localdecomp:end func_L40_00422358 */

/* localdecomp:start func_L40_004224A0 */
extern u8 moby_type_by_class_id[];
extern s32 moby_class_data_by_type[];

/* moby_set_class: gives a moby another class: stores the id (+0xAA), its type byte from `moby_type_by_class_id` (+0x22) and the class pointer from `moby_class_data_by_type` (+0x24). */
void moby_set_class_mp(u8 *moby, s32 class_id) {
    u8 b;
    *(s16 *)(moby + 170) = class_id;
    b = moby_type_by_class_id[(s16)class_id];
    moby[34] = b;
    *(s32 *)(moby + 36) = moby_class_data_by_type[moby[34]];
}
/* localdecomp:end func_L40_004224A0 */

/* localdecomp:start func_L40_004224E0 */
/* moby_has_attachment: 1 when the moby's pVar +0x7C (the attached child, as an index) is not -1. */
int moby_has_attachment(u8 *moby) {
    u8 *p = *(u8 **)(moby + 104);
    return *(s32 *)(p + 124) != -1;
}
/* localdecomp:end func_L40_004224E0 */

/* localdecomp:start func_L40_004224F8 */
/* moby_class_in_group_1aba: 1 when the moby's class is one of 0x1ABA..0x1ABE, 0x1AC0 and 0x1AC1 (a family of seven structure classes). */
s32 moby_class_in_group_1aba(u8 *moby) {
    switch (*(s16 *)(moby + 170)) {
    case 6842:
    case 6843:
    case 6844:
    case 6845:
    case 6846:
    case 6848:
    case 6849:
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L40_004224F8 */

/* localdecomp:start func_L40_00422530 */
/* moby_class_in_range_1aba: 1 when the moby's class is in 0x1ABA..0x1AC1 (eight classes). */
s32 moby_class_in_range_1aba(u8 *moby) {
    return (u32)(*(u16 *)(moby + 0xAA) - 6842) < 8;
}
/* localdecomp:end func_L40_00422530 */

/* localdecomp:start func_L40_00422540 */
/* moby_is_class_1f1e: 1 when the moby's class is 0x1F1E. */
s32 moby_is_class_1f1e(u8 *moby) {
    return *(s16 *)(moby + 0xAA) == 0x1f1e;
}
/* localdecomp:end func_L40_00422540 */

/* localdecomp:start func_L40_00422550 */
/* moby_is_class_1af2: 1 when the moby's class is 0x1AF2. */
s32 moby_is_class_1af2(u8 *moby) {
    return *(s16 *)(moby + 0xAA) == 0x1af2;
}
/* localdecomp:end func_L40_00422550 */

/* localdecomp:start func_L40_00422560 */
/* moby_is_class_1b0b: 1 when the moby's class is 0x1B0B. */
s32 moby_is_class_1b0b(u8 *moby) {
    return *(s16 *)(moby + 0xAA) == 0x1b0b;
}
/* localdecomp:end func_L40_00422560 */

/* localdecomp:start func_L40_00422570 */
extern s32 moby_has_attachment(u8 *a0);
extern s32 moby_is_class_1b0b(u8 *a0);
extern s32 moby_is_class_1f1e(u8 *a0);
extern void moby_remove(u8 *a0);
extern void glow_destroy(u8 *a0);
/* moby_remove_attached: removes the child moby kept at pVar +0x78: classes 0x1F1E, 0x1B0B or a moby with +0x7C set just remove it; a glow (class 0x1AF3) is released with glow_destroy. Clears the pointer.
 * @param moby the parent */
void moby_remove_attached(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 104);
    u8 *child;
    if (*(u8 **)(vars + 120) != 0) {
        if (moby_has_attachment(moby) || moby_is_class_1b0b(moby) || moby_is_class_1f1e(moby)) {
            moby_remove(*(u8 **)(vars + 120));
            *(u8 **)(vars + 120) = 0;
        } else {
            child = *(u8 **)(vars + 120);
            if (*(s16 *)(child + 170) == 6899) {
                glow_destroy(child);
            }
            *(u8 **)(vars + 120) = 0;
        }
    }
}
/* localdecomp:end func_L40_00422570 */
