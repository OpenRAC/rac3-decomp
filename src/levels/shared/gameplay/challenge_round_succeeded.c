#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/levels/single/d_l01_001e0058.h"
#include "names/levels/single/d_l01_0021de20.h"
#include "names/variants/levels/shared/gameplay/challenge_round_succeeded.h"
#include "pvars/levels.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/gameplay_types.h"

typedef void (*Fn_003B52B0)(u8 *, s32);

extern u8 *moby_array;

/* declared by functions of L01_003B2F80.c, which this file was cut from */
extern s32 challenge_round_succeeded(struct Moby *, struct Challenge2Vars *);
extern s32 challenge_tracked_moby_head;
extern s32 enemy_spawner_counts_for_win(struct Moby *);

/* localdecomp:start func_L01_003B36A8 */
extern s32 frame_counter[] __attribute__((section(".sdata")));
extern s32 moby_group_total;
extern u16 *moby_groups[];
extern u8 *moby_array_003B36A8[] __attribute__((section(".sdata")));
extern u8 hero_position[];
__asm__(".extern D_L01_001DE634, 4");
extern s32 enemy_spawner_kill_goal_met(struct Moby *, s32);
extern f32 enemy_spawner_kill_progress(struct Moby *, s32, s32, f32 *, f32 *);
extern s32 enemy_spawner_kill_count(struct Moby *, s32);
extern s32 enemy_spawner_is_mark_objective(struct Moby *);
extern s32 enemy_spawner_all_marked(struct Moby *, s32);
extern f32 enemy_spawner_marked_fraction(struct Moby *, s32);
extern s32 enemy_spawner_marked_count(struct Moby *, s32);
extern s32 enemy_pools_any_alive(void);
extern s32 point_in_shape_group(void *, s32);
extern s32 moby_is_triggered(void *);
extern s32 moby_group_count(s32, s32, s32);


/* Returns 1 if the round's success conditions all hold: minimum times elapsed, member goals and
   totals reached, the hero inside the required shape group, and the listed mobys triggered or
   gone. Unset conditions pass. */
s32 challenge_round_succeeded(struct Moby *moby, struct Challenge2Vars *round_vars) {
    ChallengeWinConditions *conditions = (ChallengeWinConditions *)round_vars;
    ChallengeRoundSucceededTerminalVars *terminal_vars = ((struct Moby *)conditions->unk_08)->pvar;
    struct Moby *member_moby;
    struct ChallengeRoundSucceededVars *member_vars;
    u8 *tracked_head;
    u16 *member;
    s32 n, kill_total, count_total;
    f32 progress, goal, ratio_total;
    f32 progress_pair[2];

    if (conditions->unk_34 && frame_counter[0] - conditions->unk_04 < conditions->unk_34 * 50) return 0;
    if (conditions->unk_38 && frame_counter[0] - terminal_vars->unk_60 < conditions->unk_38 * 50) return 0;
    if (conditions->unk_40) {
        for (member = moby_groups[conditions->moby_group_index];
             (conditions->moby_group_index & 0xFF) != 0xFF && conditions->moby_group_index <= moby_group_total && member != 0 &&
             ((s16)member[-1] >= 0 || member == moby_groups[conditions->moby_group_index]);
             member++) {
            member_moby = moby_array_003B36A8[0] + ((*member & 0x7FFF) << 8);
            if (member_moby == 0) break;
            if (enemy_spawner_counts_for_win(member_moby) && !enemy_spawner_kill_goal_met(member_moby, 0)) return 0;
        }
    }
    if (conditions->unk_44) {
        for (member = moby_groups[conditions->moby_group_index];
             (conditions->moby_group_index & 0xFF) != 0xFF && conditions->moby_group_index <= moby_group_total && member != 0 &&
             ((s16)member[-1] >= 0 || member == moby_groups[conditions->moby_group_index]);
             member++) {
            member_moby = moby_array_003B36A8[0] + ((*member & 0x7FFF) << 8);
            if (member_moby == 0) break;
            if (enemy_spawner_is_mark_objective(member_moby) && !enemy_spawner_all_marked(member_moby, 0)) return 0;
        }
    }
    tracked_head = (u8 *)challenge_tracked_moby_head;
    if (tracked_head) {
        member_moby = tracked_head;
        progress = 0.0f;
        kill_total = 0;
        count_total = 0;
        n = 0;
        goal = 0.0f;
        ratio_total = 0.0f;
        do {
            member_vars = member_moby->pvar;
            if (enemy_spawner_counts_for_win(member_moby)) {
                if (conditions->unk_58 >= 0.0f) {
                    if (enemy_spawner_kill_progress(member_moby, 0, 1, &progress_pair[0], &progress_pair[1]) >= 0.0f) {
                        progress += progress_pair[0];
                        goal += progress_pair[1];
                    }
                } else if (conditions->unk_5C >= 0) {
                    kill_total += enemy_spawner_kill_count(member_moby, 0);
                } else if (!enemy_spawner_kill_goal_met(member_moby, 0)) {
                    return 0;
                }
            } else if (enemy_spawner_is_mark_objective(member_moby)) {
                if (conditions->unk_60 >= 0.0f) {
                    ratio_total += enemy_spawner_marked_fraction(member_moby, 0);
                    n++;
                } else if (conditions->unk_64 < 0) {
                    if (!enemy_spawner_all_marked(member_moby, 0)) return 0;
                } else {
                    count_total += enemy_spawner_marked_count(member_moby, 0);
                    n++;
                }
            }
            member_moby = &member_vars->member_moby->bsphere;
        } while (member_moby);
        if (conditions->unk_58 >= 0.0f) {
            f32 ratio = 0.0f;
            if (goal > 0.0f) ratio = progress / goal;
            if (ratio < conditions->unk_58) return 0;
        } else if (conditions->unk_5C >= 0 && kill_total < conditions->unk_5C) {
            return 0;
        }
        if (conditions->unk_60 >= 0.0f) {
            if (n > 1) ratio_total /= (f32)n;
            if (ratio_total < conditions->unk_60) return 0;
        } else if (conditions->unk_64 >= 0 && count_total < conditions->unk_64) {
            return 0;
        }
    }
    if (conditions->unk_68 && enemy_pools_any_alive()) return 0;
    if (conditions->zone != -1 && !point_in_shape_group(hero_position, conditions->zone)) return 0;
    if (conditions->moby_index != -1 && !moby_is_triggered(moby_array + (conditions->moby_index << 8))) return 0;
    if (conditions->moby_group_index2 != -1) {
        u16 *q;
        for (q = moby_groups[conditions->moby_group_index2];
             (conditions->moby_group_index2 & 0xFF) != 0xFF && conditions->moby_group_index2 <= moby_group_total && q != 0 &&
             ((s16)q[-1] >= 0 || q == moby_groups[conditions->moby_group_index2]);
             q++) {
            struct Moby *e = moby_array_003B36A8[0] + ((*q & 0x7FFF) << 8);
            if (e == 0) break;
            if (!moby_is_triggered(e)) return 0;
        }
    }
    if (conditions->moby_index2 != -1) {
        struct Moby *e = moby_array + (conditions->moby_index2 << 8);
        if (e && e->state != 0xFE && e->state != 0xFD) return 0;
    }
    if (conditions->group != -1 && moby_group_count(conditions->group, -1, 0)) return 0;
    return 1;
}
/* localdecomp:end func_L01_003B36A8 */
