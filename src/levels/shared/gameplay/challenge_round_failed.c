#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/levels/single/d_l01_001e0058.h"
#include "names/levels/single/d_l01_0021de20.h"
#include "names/variants/levels/shared/gameplay/challenge_round_failed.h"
#include "pvars/levels.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/gameplay_types.h"

typedef void (*Fn_003B52B0)(u8 *, s32);

extern u8 *moby_array;

/* declared by functions of L01_003B2F80.c, which this file was cut from */
extern s32 challenge_round_failed(struct Moby *, struct Challenge2Vars *);
extern s32 challenge_tracked_moby_head;
extern s32 enemy_spawner_counts_for_loss(struct Moby *);

/* localdecomp:start func_L01_003B3C48 */

extern s16 *moby_groups[];
extern s32 frame_counter;
__asm__(".extern D_L01_001DFB40_003B3C48, 16");
extern u8 *moby_array_003B3C48;
__asm__(".extern D_L01_001E001C_003B3C48, 16");
extern s32 moby_group_total;
__asm__(".extern D_L01_001E0058, 4");
extern u8 hero_position[];
extern s32 point_in_shape_group(void *, s32);
extern s32 moby_is_triggered(void *);
extern s32 moby_group_count(s32, s32, s32);
extern s32 enemy_spawner_mark_counts_for_loss(struct Moby *);
extern f32 enemy_spawner_kill_progress(struct Moby *, s32, s32, s32, s32);
extern s32 enemy_spawner_kill_goal_met(struct Moby *, s32);
extern s32 enemy_spawner_all_marked(struct Moby *, s32);
extern s32 enemy_spawner_kill_count(struct Moby *, s32);
extern f32 enemy_spawner_marked_fraction(struct Moby *, s32);
extern s32 enemy_spawner_marked_count(struct Moby *, s32);

/* Returns 1 as soon as any of the round's failure conditions holds: a time limit passed, a
   failure member or total reaching its goal, the hero inside a shape group, or mobys triggered
   or gone. */
s32 challenge_round_failed(struct Moby *moby, struct Challenge2Vars *vars) {
    ChallengeFailConditions *conditions = (ChallengeFailConditions *)vars;
    ChallengeTrackedVars *terminal_vars = conditions->obj->pvar;

    if (conditions->timeout != 0 && conditions->timeout * 50 < frame_counter - conditions->time) {
        return 1;
    }
    if (conditions->timeout2 != 0 && conditions->timeout2 * 50 < frame_counter - terminal_vars->time) {
        return 1;
    }
    if (conditions->first != 0) {
        s16 *member = moby_groups[conditions->group];
        while ((conditions->group & 0xFF) != 0xFF && conditions->group <= moby_group_total && member != 0 &&
               (member[-1] >= 0 || member == moby_groups[conditions->group])) {
            struct Moby *member_moby = moby_array_003B3C48 + ((*(u16 *)member & 0x7FFF) << 8);
            if (member_moby == 0) break;
            if (enemy_spawner_counts_for_loss(member_moby) && enemy_spawner_kill_goal_met(member_moby, 1)) {
                return 1;
            }
            member++;
        }
    }
    if (conditions->second != 0) {
        s16 *member = moby_groups[conditions->group];
        while ((conditions->group & 0xFF) != 0xFF && conditions->group <= moby_group_total && member != 0 &&
               (member[-1] >= 0 || member == moby_groups[conditions->group])) {
            struct Moby *member_moby = moby_array_003B3C48 + ((*(u16 *)member & 0x7FFF) << 8);
            if (member_moby == 0) break;
            if (enemy_spawner_mark_counts_for_loss(member_moby) && enemy_spawner_all_marked(member_moby, 1)) {
                return 1;
            }
            member++;
        }
    }
    if (challenge_tracked_moby_head != 0) {
        struct Moby *node = (struct Moby *)challenge_tracked_moby_head;
        f32 ratio_sum, ratio_sum2;
        s32 ratio_count, ratio_count2, kill_total, count_total;
        ratio_sum2 = 0.0f;
        kill_total = 0;
        count_total = 0;
        ratio_count = 0;
        ratio_count2 = 0;
        ratio_sum = ratio_sum2;
        do {
            struct ChallengeRoundFailedVars *node_vars = node->pvar;
            if (enemy_spawner_counts_for_loss(node)) {
                if (conditions->val >= 0.0f) {
                    f32 v = enemy_spawner_kill_progress(node, 1, 1, 0, 0);
                    if (v >= 0.0f) {
                        ratio_sum += v;
                        ratio_count++;
                    }
                } else if (conditions->count >= 0) {
                    kill_total += enemy_spawner_kill_count(node, 1);
                    ratio_count++;
                } else if (enemy_spawner_kill_goal_met(node, 1)) {
                    return 1;
                }
            } else if (enemy_spawner_mark_counts_for_loss(node)) {
                if (conditions->val2 >= 0.0f) {
                    ratio_sum2 += enemy_spawner_marked_fraction(node, 1);
                    ratio_count2++;
                } else if (conditions->count2 < 0) {
                    if (enemy_spawner_all_marked(node, 1)) {
                        return 1;
                    }
                } else {
                    count_total += enemy_spawner_marked_count(node, 1);
                    ratio_count2++;
                }
            }
            node = &node_vars->next->bsphere;
        } while (node != 0);
        if (conditions->val >= 0.0f) {
            if (ratio_count >= 2) ratio_sum /= ratio_count;
            if (conditions->val <= ratio_sum) return 1;
        } else if (conditions->count >= 0 && kill_total >= conditions->count) {
            return 1;
        }
        if (conditions->val2 >= 0.0f) {
            if (ratio_count2 >= 2) ratio_sum2 /= ratio_count2;
            if (conditions->val2 <= ratio_sum2) return 1;
        } else if (conditions->count2 >= 0 && count_total >= conditions->count2) {
            return 1;
        }
    }
    if (conditions->check != -1 && point_in_shape_group(hero_position, conditions->check)) {
        return 1;
    }
    if (conditions->single != -1 && moby_is_triggered(moby_array + (conditions->single << 8))) {
        return 1;
    }
    if (conditions->all != -1) {
        s32 ok = 1;
        s16 *member = moby_groups[conditions->all];
        while ((conditions->all & 0xFF) != 0xFF && conditions->all <= moby_group_total && member != 0 &&
               (member[-1] >= 0 || member == moby_groups[conditions->all])) {
            struct Moby *member_moby = moby_array_003B3C48 + ((*(u16 *)member & 0x7FFF) << 8);
            if (member_moby == 0) break;
            if (!moby_is_triggered(member_moby)) {
                ok = 0;
                break;
            }
            member++;
        }
        if (ok) return 1;
    }
    if (conditions->dead != -1) {
        struct Moby *member_moby = moby_array + (conditions->dead << 8);
        if (member_moby == 0) return 1;
        if (member_moby->state == 0xFE) return 1;
        if (member_moby->state == 0xFD) return 1;
    }
    if (conditions->other != -1 && !moby_group_count(conditions->other, -1, 0)) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_003B3C48 */
