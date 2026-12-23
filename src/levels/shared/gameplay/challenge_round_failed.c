#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/levels/single/d_l01_001e0058.h"
#include "names/levels/single/d_l01_0021de20.h"
#include "names/variants/levels/shared/gameplay/challenge_round_failed.h"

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
extern s32 challenge_round_failed(u8 *, u8 *);
extern s32 challenge_tracked_moby_head;
extern s32 enemy_spawner_counts_for_loss(u8 *);

/* localdecomp:start func_L01_003B3C48 */
typedef struct {
    u8 p0[0x58];
    u8 *next;
    u8 p5C[4];
    s32 time;
} ChallengeTrackedVars;
typedef struct {
    u8 p0[0x68];
    ChallengeTrackedVars *st;
} ChallengeTrackedMoby;
typedef struct {
    s32 w0;
    s32 time;
    ChallengeTrackedMoby *obj;
    s32 group;
    u8 p10[0x6C];
    s32 timeout;
    s32 timeout2;
    s32 check;
    s32 first;
    s32 second;
    s32 single;
    s32 all;
    s32 dead;
    s32 other;
    f32 val;
    s32 count;
    f32 val2;
    s32 count2;
} ChallengeFailConditions;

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
extern s32 enemy_spawner_mark_counts_for_loss(u8 *);
extern f32 enemy_spawner_kill_progress(u8 *, s32, s32, s32, s32);
extern s32 enemy_spawner_kill_goal_met(u8 *, s32);
extern s32 enemy_spawner_all_marked(u8 *, s32);
extern s32 enemy_spawner_kill_count(u8 *, s32);
extern f32 enemy_spawner_marked_fraction(u8 *, s32);
extern s32 enemy_spawner_marked_count(u8 *, s32);

/* Returns 1 as soon as any of the round's failure conditions holds: a time limit passed, a
   failure member or total reaching its goal, the hero inside a shape group, or mobys triggered
   or gone. */
s32 challenge_round_failed(u8 *moby, u8 *vars) {
    ChallengeFailConditions *conditions = (ChallengeFailConditions *)vars;
    ChallengeTrackedVars *terminal_vars = conditions->obj->st;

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
            u8 *member_moby = moby_array_003B3C48 + ((*(u16 *)member & 0x7FFF) << 8);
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
            u8 *member_moby = moby_array_003B3C48 + ((*(u16 *)member & 0x7FFF) << 8);
            if (member_moby == 0) break;
            if (enemy_spawner_mark_counts_for_loss(member_moby) && enemy_spawner_all_marked(member_moby, 1)) {
                return 1;
            }
            member++;
        }
    }
    if (challenge_tracked_moby_head != 0) {
        u8 *node = (u8 *)challenge_tracked_moby_head;
        f32 ratio_sum, ratio_sum2;
        s32 ratio_count, ratio_count2, kill_total, count_total;
        ratio_sum2 = 0.0f;
        kill_total = 0;
        count_total = 0;
        ratio_count = 0;
        ratio_count2 = 0;
        ratio_sum = ratio_sum2;
        do {
            ChallengeTrackedVars *node_vars = ((ChallengeTrackedMoby *)node)->st;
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
            node = node_vars->next;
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
            u8 *member_moby = moby_array_003B3C48 + ((*(u16 *)member & 0x7FFF) << 8);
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
        u8 *member_moby = moby_array + (conditions->dead << 8);
        if (member_moby == 0) return 1;
        if (member_moby[0x20] == 0xFE) return 1;
        if (member_moby[0x20] == 0xFD) return 1;
    }
    if (conditions->other != -1 && !moby_group_count(conditions->other, -1, 0)) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_003B3C48 */
