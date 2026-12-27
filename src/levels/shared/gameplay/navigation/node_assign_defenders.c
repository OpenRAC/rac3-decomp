#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"

/* localdecomp:start func_L40_00422358 */

extern struct Moby *node_find_linked_unit(struct Moby *, s32);

/*
 * Hands a captured node's defenders to the new team: for the counts in pVar +0x30 (Siege Rangers,
 * class 4255), +0x38 (Ball Bot spawners, 6646) and +0x34 (Shock Droids, 6683) it finds waiting
 * linked units (node_find_linked_unit), sets them to state 39 (0x27, go) and gives them the team
 * (and the respawn delay or health they carry).
 * @param moby the node
 * @param team 0 Blue or 1 Red.
 */
void node_assign_defenders(struct Moby *moby, s32 team) {
    struct NodeAssignDefendersNodeVars *node_vars = moby->pvar;
    s32 ranger_count = node_vars->ranger_count;
    s32 ball_bot_count = node_vars->ball_bot_count;
    s32 droid_count = node_vars->droid_count;
    s32 i;
    struct Moby *unit;

    if (ranger_count > 0) {
        i = 0;
        while (i < ranger_count) {
            unit = node_find_linked_unit(moby, 4255);
            if (unit == 0) break;
            {
                struct Moby *defender = unit;
                struct NodeAssignDefendersDefenderPvar *defender_pvar;
                defender->state = 39;
                defender_pvar = defender->pvar;
                defender_pvar->team_2B8 = team;
                defender_pvar->unk_34C = defender_pvar->unk_3D8;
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
                struct Moby *defender = unit;
                struct NodeAssignDefendersDefenderPvar *defender_pvar;
                defender->state = 39;
                defender_pvar = defender->pvar;
                defender_pvar->unk_1C0 = 500;
                defender_pvar->team_1A0 = team;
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
                struct Moby *defender = unit;
                struct NodeAssignDefendersDefenderPvar *defender_pvar;
                defender->state = 39;
                defender_pvar = defender->pvar;
                defender_pvar->team_2AC = team;
                defender_pvar->unk_2E8 = defender_pvar->unk_308;
            }
            i++;
        }
    }
}
/* localdecomp:end func_L40_00422358 */

/* localdecomp:start func_L40_004224A0 */
extern u8 moby_type_by_class_id[];
extern s32 moby_class_data_by_type[];

/*
 * moby_set_class: gives a moby another class: stores the id, its type byte from
 * `moby_type_by_class_id` and the class pointer from `moby_class_data_by_type`.
 */
void moby_set_class_mp(struct Moby *moby, s32 class_id) {
    u8 b;
    moby->oclass = class_id;
    b = moby_type_by_class_id[(s16)class_id];
    moby->class_slot = b;
    *(s32 *)&moby->pclass = moby_class_data_by_type[moby->class_slot];
}
/* localdecomp:end func_L40_004224A0 */

/* localdecomp:start func_L40_004224E0 */
/* 1 when the moby's pVar +0x7C (the attached child, as an index) is not -1. */
int moby_has_attachment(struct Moby *moby) {
    struct MobyHasAttachmentVars *p = moby->pvar;
    return p->unk_7C != -1;
}
/* localdecomp:end func_L40_004224E0 */

/* localdecomp:start func_L40_004224F8 */
/*
 * 1 when the moby's class is one of 0x1ABA..0x1ABE, 0x1AC0 and 0x1AC1 (a family of seven structure
 * classes).
 */
s32 moby_class_in_group_1aba(struct Moby *moby) {
    switch (moby->oclass) {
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
/* 1 when the moby's class is in 0x1ABA..0x1AC1 (eight classes). */
s32 moby_class_in_range_1aba(struct Moby *moby) {
    return (u32)((u16)moby->oclass - 6842) < 8;
}
/* localdecomp:end func_L40_00422530 */

/* localdecomp:start func_L40_00422540 */
/* 1 when the moby's class is 0x1F1E. */
s32 moby_is_class_1f1e(struct Moby *moby) {
    return moby->oclass == 0x1f1e;
}
/* localdecomp:end func_L40_00422540 */

/* localdecomp:start func_L40_00422550 */
/* 1 when the moby's class is 0x1AF2. */
s32 moby_is_class_1af2(struct Moby *moby) {
    return moby->oclass == 0x1af2;
}
/* localdecomp:end func_L40_00422550 */

/* localdecomp:start func_L40_00422560 */
/* 1 when the moby's class is 0x1B0B. */
s32 moby_is_class_1b0b(struct Moby *moby) {
    return moby->oclass == 0x1b0b;
}
/* localdecomp:end func_L40_00422560 */

/* localdecomp:start func_L40_00422570 */
extern s32 moby_has_attachment(struct Moby *a0);
extern s32 moby_is_class_1b0b(struct Moby *a0);
extern s32 moby_is_class_1f1e(struct Moby *a0);
extern void moby_remove(u8 *a0);
extern void glow_destroy(struct Moby *a0);
/* moby_remove_attached: removes the child moby kept at pVar +0x78: classes 0x1F1E, 0x1B0B or a moby with +0x7C set just remove it; a glow (class 0x1AF3) is released with glow_destroy. Clears the pointer.
 * @param moby the parent */
void moby_remove_attached(struct Moby *moby) {
    struct MobyRemoveAttachedVars *vars = moby->pvar;
    struct Moby *child;
    if (&vars->child->bsphere != 0) {
        if (moby_has_attachment(moby) || moby_is_class_1b0b(moby) || moby_is_class_1f1e(moby)) {
            moby_remove(&vars->child->bsphere);
            vars->child = 0;
        } else {
            child = &vars->child->bsphere;
            if (child->oclass == 6899) {
                glow_destroy(child);
            }
            vars->child = 0;
        }
    }
}
/* localdecomp:end func_L40_00422570 */
