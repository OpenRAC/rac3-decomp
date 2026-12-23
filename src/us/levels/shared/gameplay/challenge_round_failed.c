#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_003B3C48 (src/levels/shared/L01_003B3C48.c): 50 -> 60 */
extern u8 *moby_array_base_veldin_us;
extern s32 challenge_round_failed(u8 *, u8 *);
extern s32 D_L01_001DE674_003B2450;
extern s32 enemy_spawner_counts_for_loss(u8 *);

/* localdecomp:start func_L01_003B2450 */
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

extern s16 *moby_groups_us[];
extern s32 D_L01_001DFBC0_003B2450;
__asm__(".extern D_L01_001DFBC0_003B2450, 16");
extern u8 *D_L01_001E009C_003B2450;
__asm__(".extern D_L01_001E009C_003B2450, 16");
extern s32 moby_group_total_us;
__asm__(".extern D_L01_001E00D8, 4");
extern u8 hero_position_us[];
extern s32 point_in_shape_group(void *, s32);
extern s32 moby_is_triggered(void *);
extern s32 moby_group_count(s32, s32, s32);
extern s32 enemy_spawner_mark_counts_for_loss(u8 *);
extern f32 enemy_spawner_kill_progress(u8 *, s32, s32, s32, s32);
extern s32 func_L01_003B4388_003B2450(u8 *, s32);
extern s32 func_L01_003B4730_003B2450(u8 *, s32);
extern s32 func_L01_003B46F0_003B2450(u8 *, s32);
extern f32 func_L01_003B4760_003B2450(u8 *, s32);
extern s32 func_L01_003B47C8_003B2450(u8 *, s32);

s32 challenge_round_failed(u8 *a0, u8 *a1) {
    ChallengeFailConditions *c = (ChallengeFailConditions *)a1;
    ChallengeTrackedVars *init = c->obj->st;

    if (c->timeout != 0 && c->timeout * 60 < D_L01_001DFBC0_003B2450 - c->time) {
        return 1;
    }
    if (c->timeout2 != 0 && c->timeout2 * 60 < D_L01_001DFBC0_003B2450 - init->time) {
        return 1;
    }
    if (c->first != 0) {
        s16 *q = moby_groups_us[c->group];
        while ((c->group & 0xFF) != 0xFF && c->group <= moby_group_total_us && q != 0 &&
               (q[-1] >= 0 || q == moby_groups_us[c->group])) {
            u8 *r = D_L01_001E009C_003B2450 + ((*(u16 *)q & 0x7FFF) << 8);
            if (r == 0) break;
            if (enemy_spawner_counts_for_loss(r) && func_L01_003B4388_003B2450(r, 1)) {
                return 1;
            }
            q++;
        }
    }
    if (c->second != 0) {
        s16 *q = moby_groups_us[c->group];
        while ((c->group & 0xFF) != 0xFF && c->group <= moby_group_total_us && q != 0 &&
               (q[-1] >= 0 || q == moby_groups_us[c->group])) {
            u8 *r = D_L01_001E009C_003B2450 + ((*(u16 *)q & 0x7FFF) << 8);
            if (r == 0) break;
            if (enemy_spawner_mark_counts_for_loss(r) && func_L01_003B4730_003B2450(r, 1)) {
                return 1;
            }
            q++;
        }
    }
    if (D_L01_001DE674_003B2450 != 0) {
        u8 *o = (u8 *)D_L01_001DE674_003B2450;
        f32 sum, sum2;
        s32 n, n2, total, total2;
        sum2 = 0.0f;
        total = 0;
        total2 = 0;
        n = 0;
        n2 = 0;
        sum = sum2;
        do {
            ChallengeTrackedVars *p = ((ChallengeTrackedMoby *)o)->st;
            if (enemy_spawner_counts_for_loss(o)) {
                if (c->val >= 0.0f) {
                    f32 v = enemy_spawner_kill_progress(o, 1, 1, 0, 0);
                    if (v >= 0.0f) {
                        sum += v;
                        n++;
                    }
                } else if (c->count >= 0) {
                    total += func_L01_003B46F0_003B2450(o, 1);
                    n++;
                } else if (func_L01_003B4388_003B2450(o, 1)) {
                    return 1;
                }
            } else if (enemy_spawner_mark_counts_for_loss(o)) {
                if (c->val2 >= 0.0f) {
                    sum2 += func_L01_003B4760_003B2450(o, 1);
                    n2++;
                } else if (c->count2 < 0) {
                    if (func_L01_003B4730_003B2450(o, 1)) {
                        return 1;
                    }
                } else {
                    total2 += func_L01_003B47C8_003B2450(o, 1);
                    n2++;
                }
            }
            o = p->next;
        } while (o != 0);
        if (c->val >= 0.0f) {
            if (n >= 2) sum /= n;
            if (c->val <= sum) return 1;
        } else if (c->count >= 0 && total >= c->count) {
            return 1;
        }
        if (c->val2 >= 0.0f) {
            if (n2 >= 2) sum2 /= n2;
            if (c->val2 <= sum2) return 1;
        } else if (c->count2 >= 0 && total2 >= c->count2) {
            return 1;
        }
    }
    if (c->check != -1 && point_in_shape_group(hero_position_us, c->check)) {
        return 1;
    }
    if (c->single != -1 && moby_is_triggered(moby_array_base_veldin_us + (c->single << 8))) {
        return 1;
    }
    if (c->all != -1) {
        s32 ok = 1;
        s16 *q = moby_groups_us[c->all];
        while ((c->all & 0xFF) != 0xFF && c->all <= moby_group_total_us && q != 0 &&
               (q[-1] >= 0 || q == moby_groups_us[c->all])) {
            u8 *r = D_L01_001E009C_003B2450 + ((*(u16 *)q & 0x7FFF) << 8);
            if (r == 0) break;
            if (!moby_is_triggered(r)) {
                ok = 0;
                break;
            }
            q++;
        }
        if (ok) return 1;
    }
    if (c->dead != -1) {
        u8 *r = moby_array_base_veldin_us + (c->dead << 8);
        if (r == 0) return 1;
        if (r[0x20] == 0xFE) return 1;
        if (r[0x20] == 0xFD) return 1;
    }
    if (c->other != -1 && !moby_group_count(c->other, -1, 0)) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_003B2450 */
