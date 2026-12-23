#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/levels/single/d_l01_001e0058.h"
#include "names/levels/single/d_l01_0021de20.h"
#include "names/variants/levels/shared/l01_003b36a8.h"

typedef struct {
    u8 pad[0x34];
    u16 h34;
    u8 pad36[0x32];
    s32 *w68;
} MissionResultMoby;
typedef struct {
    u8 pad0[0x10];
    s32 w10;
    u8 pad14[0x1C - 0x14];
    s32 w1C;
    u8 pad20[0x30 - 0x20];
    s32 w30;
} EnemySpawnerCounts;
typedef struct {
    u8 pad0[0x68];
    EnemySpawnerCounts *p68;
} EnemySpawnerMoby;
typedef int u128_3B5048 __attribute__((mode(TI)));
typedef struct { u8 p0[0x10]; s32 w10; u8 p14[0x30]; u16 h44; } PoolMobyClass;
typedef struct { u8 p0[0x81]; u8 b81; u16 h82; } PoolMobySourceVars;
typedef struct {
    u8 p0[0x10]; u128_3B5048 pos; u8 b20; u8 b21; u8 p22[2]; PoolMobyClass *w24; u8 p28[8];
    u8 b30; u8 b31; u16 h32; u16 h34; u8 p36[0x32]; PoolMobySourceVars *w68; u8 p6C[0x13]; u8 b7F; u8 p80[0x15]; u8 b95;
    u8 p96[2]; s32 w98; u8 p9C[0x24]; u8 vC0[0x30]; u128_3B5048 vF0;
} PoolMoby;
typedef struct { f32 f0; s16 h4; } PoolMobyHealth;
typedef struct { s16 h0; s16 h2; u8 b4; u8 b5; u8 b6; u8 p7[0x13]; u8 b1A; u8 p1B[0x1D]; s16 h38; } PoolMobyTint;
typedef struct { u8 p0[8]; void *w8; } E_3B5048;
typedef struct UpdatableMoby {
    u8 pad[0x24];
    s32 w24;
    u8 pad28[0x3C];
    void (*fn64)(struct UpdatableMoby *);
} UpdatableMoby;
typedef void (*Fn_003B52B0)(u8 *, s32);

extern void moby_set_state(s32, s32, s32);
extern u8 *moby_array;
extern void challenge_round_release_carriers(u8 *a0);
extern u8 *challenge_next_round(u8 *a0);
extern u8 *level_cuboids_l01[];
extern void hero_teleport(u8 *, u8 *, s32, s32);
extern void camera_fixed_reset(s32);
extern s32 challenge_round_enemy_total(u8 *);

/* declared by functions of L01_003B2F80.c, which this file was cut from */
extern s32 challenge_round_succeeded(u8 *, u8 *);
extern s32 challenge_tracked_moby_head;
extern s32 enemy_spawner_counts_for_win(u8 *);

/* localdecomp:start func_L01_003B36A8 */
typedef struct {
    s32 w0; s32 w4; u8 *w8; s32 wC; u8 pad10[0x24]; s32 w34; s32 w38; s32 w3C; s32 w40; s32 w44;
    s32 w48; s32 w4C; s32 w50; s32 w54; f32 f58; s32 w5C; f32 f60; s32 w64; s32 w68;
} ChallengeWinConditions;
extern s32 frame_counter[] __attribute__((section(".sdata")));
extern s32 moby_group_total;
extern u16 *moby_groups[];
extern u8 *moby_array_003B36A8[] __attribute__((section(".sdata")));
extern u8 hero_position[];
__asm__(".extern D_L01_001DE634, 4");
extern s32 enemy_spawner_kill_goal_met(u8 *, s32);
extern f32 enemy_spawner_kill_progress(u8 *, s32, s32, f32 *, f32 *);
extern s32 enemy_spawner_kill_count(u8 *, s32);
extern s32 enemy_spawner_is_mark_objective(u8 *);
extern s32 enemy_spawner_all_marked(u8 *, s32);
extern f32 enemy_spawner_marked_fraction(u8 *, s32);
extern s32 enemy_spawner_marked_count(u8 *, s32);
extern s32 enemy_pools_any_alive(void);
extern s32 point_in_shape_group(void *, s32);
extern s32 moby_is_triggered(u8 *);
extern s32 moby_group_count(s32, s32, s32);

/* Returns 1 if the round's success conditions all hold: minimum times elapsed, member goals and
   totals reached, the hero inside the required shape group, and the listed mobys triggered or
   gone. Unset conditions pass. */
s32 challenge_round_succeeded(u8 *moby, u8 *round_vars) {
    ChallengeWinConditions *conditions = (ChallengeWinConditions *)round_vars;
    u8 *terminal_vars = *(u8 **)(conditions->w8 + 0x68);
    u8 *member_moby;
    u8 *member_vars;
    u8 *tracked_head;
    u16 *member;
    s32 n, kill_total, count_total;
    f32 progress, goal, ratio_total;
    f32 progress_pair[2];

    if (conditions->w34 && frame_counter[0] - conditions->w4 < conditions->w34 * 50) return 0;
    if (conditions->w38 && frame_counter[0] - *(s32 *)(terminal_vars + 0x60) < conditions->w38 * 50) return 0;
    if (conditions->w40) {
        for (member = moby_groups[conditions->wC];
             (conditions->wC & 0xFF) != 0xFF && conditions->wC <= moby_group_total && member != 0 &&
             ((s16)member[-1] >= 0 || member == moby_groups[conditions->wC]);
             member++) {
            member_moby = moby_array_003B36A8[0] + ((*member & 0x7FFF) << 8);
            if (member_moby == 0) break;
            if (enemy_spawner_counts_for_win(member_moby) && !enemy_spawner_kill_goal_met(member_moby, 0)) return 0;
        }
    }
    if (conditions->w44) {
        for (member = moby_groups[conditions->wC];
             (conditions->wC & 0xFF) != 0xFF && conditions->wC <= moby_group_total && member != 0 &&
             ((s16)member[-1] >= 0 || member == moby_groups[conditions->wC]);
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
            member_vars = *(u8 **)(member_moby + 0x68);
            if (enemy_spawner_counts_for_win(member_moby)) {
                if (conditions->f58 >= 0.0f) {
                    if (enemy_spawner_kill_progress(member_moby, 0, 1, &progress_pair[0], &progress_pair[1]) >= 0.0f) {
                        progress += progress_pair[0];
                        goal += progress_pair[1];
                    }
                } else if (conditions->w5C >= 0) {
                    kill_total += enemy_spawner_kill_count(member_moby, 0);
                } else if (!enemy_spawner_kill_goal_met(member_moby, 0)) {
                    return 0;
                }
            } else if (enemy_spawner_is_mark_objective(member_moby)) {
                if (conditions->f60 >= 0.0f) {
                    ratio_total += enemy_spawner_marked_fraction(member_moby, 0);
                    n++;
                } else if (conditions->w64 < 0) {
                    if (!enemy_spawner_all_marked(member_moby, 0)) return 0;
                } else {
                    count_total += enemy_spawner_marked_count(member_moby, 0);
                    n++;
                }
            }
            member_moby = *(u8 **)(member_vars + 0x58);
        } while (member_moby);
        if (conditions->f58 >= 0.0f) {
            f32 ratio = 0.0f;
            if (goal > 0.0f) ratio = progress / goal;
            if (ratio < conditions->f58) return 0;
        } else if (conditions->w5C >= 0 && kill_total < conditions->w5C) {
            return 0;
        }
        if (conditions->f60 >= 0.0f) {
            if (n > 1) ratio_total /= (f32)n;
            if (ratio_total < conditions->f60) return 0;
        } else if (conditions->w64 >= 0 && count_total < conditions->w64) {
            return 0;
        }
    }
    if (conditions->w68 && enemy_pools_any_alive()) return 0;
    if (conditions->w3C != -1 && !point_in_shape_group(hero_position, conditions->w3C)) return 0;
    if (conditions->w48 != -1 && !moby_is_triggered(moby_array + (conditions->w48 << 8))) return 0;
    if (conditions->w4C != -1) {
        u16 *q;
        for (q = moby_groups[conditions->w4C];
             (conditions->w4C & 0xFF) != 0xFF && conditions->w4C <= moby_group_total && q != 0 &&
             ((s16)q[-1] >= 0 || q == moby_groups[conditions->w4C]);
             q++) {
            u8 *e = moby_array_003B36A8[0] + ((*q & 0x7FFF) << 8);
            if (e == 0) break;
            if (!moby_is_triggered(e)) return 0;
        }
    }
    if (conditions->w50 != -1) {
        u8 *e = moby_array + (conditions->w50 << 8);
        if (e && e[0x20] != 0xFE && e[0x20] != 0xFD) return 0;
    }
    if (conditions->w54 != -1 && moby_group_count(conditions->w54, -1, 0)) return 0;
    return 1;
}
/* localdecomp:end func_L01_003B36A8 */
