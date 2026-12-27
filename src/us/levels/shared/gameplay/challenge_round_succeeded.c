#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/levels.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/*
 * NTSC-U version of `challenge_round_succeeded` in src/levels/shared/L01_003B36A8.c. Constants
 * changed from PAL to NTSC-U: 50 -> 60.
 */
extern u8 *moby_array_base_veldin_us;
extern s32 challenge_round_succeeded_us(u8 *, struct Challenge2Vars *);
extern s32 D_L01_001DE674_003B1EB0;
extern s32 enemy_spawner_counts_for_win(u8 *);

/* localdecomp:start func_L01_003B1EB0 */
extern s32 D_L01_001DFBC0_003B1EB0[] __attribute__((section(".sdata")));
extern s32 moby_group_total_us;
extern u16 *moby_groups_us[];
extern u8 *D_L01_001E009C_003B1EB0[] __attribute__((section(".sdata")));
extern u8 hero_position_us[];
__asm__(".extern D_L01_001DE674_003B1EB0, 4");
extern s32 func_L01_003B4388_003B1EB0(u8 *, s32);
extern f32 enemy_spawner_kill_progress(u8 *, s32, s32, f32 *, f32 *);
extern s32 func_L01_003B46F0_003B1EB0(u8 *, s32);
extern s32 enemy_spawner_is_mark_objective(u8 *);
extern s32 func_L01_003B4730_003B1EB0(u8 *, s32);
extern f32 func_L01_003B4760_003B1EB0(u8 *, s32);
extern s32 func_L01_003B47C8_003B1EB0(u8 *, s32);
extern s32 enemy_pools_any_alive(void);
extern s32 point_in_shape_group(void *, s32);
extern s32 moby_is_triggered(u8 *);
extern s32 moby_group_count(s32, s32, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x58];
    /* 0x58 */ u8 *bsphere;
} ChallengeRoundSucceededData;


/* Returns 1 if the round's success conditions all hold: minimum times elapsed, member goals and
   totals reached, the hero inside the required shape group, and the listed mobys triggered or
   gone. Unset conditions pass. */
s32 challenge_round_succeeded_us(u8 *a0, struct Challenge2Vars *a1) {
    ChallengeWinConditions *st = (ChallengeWinConditions *)a1;
    ChallengeRoundSucceededTerminalVars *vars = ((struct Moby *)st->unk_08)->pvar;
    struct Moby *m;
    ChallengeRoundSucceededData *v;
    u8 *first;
    u16 *p;
    s32 n, sum1, sum2;
    f32 sum, total, damage;
    f32 out[2];

    if (st->unk_34 && D_L01_001DFBC0_003B1EB0[0] - st->unk_04 < st->unk_34 * 60) return 0;
    if (st->unk_38 && D_L01_001DFBC0_003B1EB0[0] - vars->unk_60 < st->unk_38 * 60) return 0;
    if (st->unk_40) {
        for (p = moby_groups_us[st->moby_group_index];
             (st->moby_group_index & 0xFF) != 0xFF && st->moby_group_index <= moby_group_total_us && p != 0 &&
             ((s16)p[-1] >= 0 || p == moby_groups_us[st->moby_group_index]);
             p++) {
            m = D_L01_001E009C_003B1EB0[0] + ((*p & 0x7FFF) << 8);
            if (m == 0) break;
            if (enemy_spawner_counts_for_win(m) && !func_L01_003B4388_003B1EB0(m, 0)) return 0;
        }
    }
    if (st->unk_44) {
        for (p = moby_groups_us[st->moby_group_index];
             (st->moby_group_index & 0xFF) != 0xFF && st->moby_group_index <= moby_group_total_us && p != 0 &&
             ((s16)p[-1] >= 0 || p == moby_groups_us[st->moby_group_index]);
             p++) {
            m = D_L01_001E009C_003B1EB0[0] + ((*p & 0x7FFF) << 8);
            if (m == 0) break;
            if (enemy_spawner_is_mark_objective(m) && !func_L01_003B4730_003B1EB0(m, 0)) return 0;
        }
    }
    first = (u8 *)D_L01_001DE674_003B1EB0;
    if (first) {
        m = first;
        sum = 0.0f;
        sum1 = 0;
        sum2 = 0;
        n = 0;
        total = 0.0f;
        damage = 0.0f;
        do {
            v = m->pvar;
            if (enemy_spawner_counts_for_win(m)) {
                if (st->unk_58 >= 0.0f) {
                    if (enemy_spawner_kill_progress(m, 0, 1, &out[0], &out[1]) >= 0.0f) {
                        sum += out[0];
                        total += out[1];
                    }
                } else if (st->unk_5C >= 0) {
                    sum1 += func_L01_003B46F0_003B1EB0(m, 0);
                } else if (!func_L01_003B4388_003B1EB0(m, 0)) {
                    return 0;
                }
            } else if (enemy_spawner_is_mark_objective(m)) {
                if (st->unk_60 >= 0.0f) {
                    damage += func_L01_003B4760_003B1EB0(m, 0);
                    n++;
                } else if (st->unk_64 < 0) {
                    if (!func_L01_003B4730_003B1EB0(m, 0)) return 0;
                } else {
                    sum2 += func_L01_003B47C8_003B1EB0(m, 0);
                    n++;
                }
            }
            m = v->bsphere;
        } while (m);
        if (st->unk_58 >= 0.0f) {
            f32 ratio = 0.0f;
            if (total > 0.0f) ratio = sum / total;
            if (ratio < st->unk_58) return 0;
        } else if (st->unk_5C >= 0 && sum1 < st->unk_5C) {
            return 0;
        }
        if (st->unk_60 >= 0.0f) {
            if (n > 1) damage /= (f32)n;
            if (damage < st->unk_60) return 0;
        } else if (st->unk_64 >= 0 && sum2 < st->unk_64) {
            return 0;
        }
    }
    if (st->unk_68 && enemy_pools_any_alive()) return 0;
    if (st->zone != -1 && !point_in_shape_group(hero_position_us, st->zone)) return 0;
    if (st->moby_index != -1 && !moby_is_triggered(moby_array_base_veldin_us + (st->moby_index << 8))) return 0;
    if (st->moby_group_index2 != -1) {
        u16 *q;
        for (q = moby_groups_us[st->moby_group_index2];
             (st->moby_group_index2 & 0xFF) != 0xFF && st->moby_group_index2 <= moby_group_total_us && q != 0 &&
             ((s16)q[-1] >= 0 || q == moby_groups_us[st->moby_group_index2]);
             q++) {
            struct Moby *e = D_L01_001E009C_003B1EB0[0] + ((*q & 0x7FFF) << 8);
            if (e == 0) break;
            if (!moby_is_triggered(e)) return 0;
        }
    }
    if (st->moby_index2 != -1) {
        struct Moby *e = moby_array_base_veldin_us + (st->moby_index2 << 8);
        if (e && e->state != 0xFE && e->state != 0xFD) return 0;
    }
    if (st->group != -1 && moby_group_count(st->group, -1, 0)) return 0;
    return 1;
}
/* localdecomp:end func_L01_003B1EB0 */
