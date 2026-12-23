#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_24.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l24_001df51c.h"

/* localdecomp:start func_L24_0043C3B0 */
typedef int q_0043C3B0 __attribute__((mode(TI)));

typedef struct AimCandidateMoby {
    u8 pad0[0x10];
    q_0043C3B0 q10;
    u8 b20;
    u8 pad21[0x34 - 0x21];
    u16 h34;
    u8 pad36[0x68 - 0x36];
    u8 *p68;
    u8 pad6C[0xAA - 0x6C];
    s16 hAA;
} AimCandidateMoby;

typedef struct SeekerTarget {
    q_0043C3B0 point;
    AimCandidateMoby *target;
    s16 found;
    u8 pad16[0x1C - 0x16];
    s16 kind;
} SeekerTarget;

typedef struct AimHeroView {
    u8 pad0[0xD0];
    q_0043C3B0 qD0;
    u8 padE0[0x25C0 - 0xE0];
    AimCandidateMoby *x25C0;
    s32 x25C4;
} AimHeroView;

typedef struct MobyDamageRecord {
    u8 pad0[0x10];
    f32 f10;
} MobyDamageRecord;

extern AimHeroView hero;
extern s32 game_mode_current;
extern s32 level_custom_gravity;
extern s32 enemy_roster_count;
extern u8 *moby_array;
extern s16 class_cb_moby_list_museum[2];
extern s16 qwack_duck_moby_list[2];
extern AimCandidateMoby *enemy_roster_mobys[];

extern AimCandidateMoby *enemy_find_target_in_zone(AimCandidateMoby *m, s32 a1, s32 *out, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, f32 scale);
extern int enemy_target_in_range(u8 *p, u8 *q, f32 f12, f32 f13);
extern f32 enemy_target_score(AimCandidateMoby *a, AimCandidateMoby *b, s32 c, s32 d, s32 e, s32 g, f32 scale);
extern MobyDamageRecord *moby_damage_record(AimCandidateMoby *m);
extern void moby_add_local_offset(void *, void *, f32, f32, f32);

/* from rac2-decomp's func_002B3BA8 */
/* Chooses what a shooter aims at and records it in the target block its pvars point to. With
   mode -1 it takes the nearest of four kinds within range and height (the hero, class 0xCB
   mobys, listed mobys, class 0x1BC3 mobys); otherwise it asks for a target in its zone. Returns
   non-zero when there is one. */
s32 enemy_select_aim_target(AimCandidateMoby *moby, f32 range, f32 height, s32 mode, q_0043C3B0 *pos, s32 force) {
    f32 at[4] __attribute__((aligned(16)));
    s32 kind;
    SeekerTarget *aim;
    AimCandidateMoby *candidate;
    AimCandidateMoby *best;
    s32 best_kind;
    f32 best_dist;
    f32 score;
    s32 i;
    MobyDamageRecord *dmg;

    if (!(moby->h34 & 0x20)) {
        return 0;
    }
    aim = *(SeekerTarget **)(moby->p68 + 0xC);
    if (pos != 0) {
        *(q_0043C3B0 *)at = *pos;
    } else {
        *(q_0043C3B0 *)at = moby->q10;
    }
    aim->target = hero.x25C0;
    aim->point = hero.qD0;
    aim->kind = 0;
    aim->found = 0;
    if (force == 0) {
        if (game_mode_current != 0) {
            return 0;
        }
        if (hero.x25C4 == 0x74) {
            return 0;
        }
    }
    if (mode != -1) {
        candidate = enemy_find_target_in_zone(moby, mode, &kind, 0, 0, 0, 0, 0, 1.0f);
        if (candidate == 0) {
            return aim->found;
        }
        aim->target = candidate;
        aim->found = 1;
        aim->kind = kind;
        if (candidate != hero.x25C0) {
            aim->point = candidate->q10;
            dmg = moby_damage_record(candidate);
            if (dmg != 0) {
                if (level_custom_gravity == 0) {
                    *(f32 *)((u8 *)aim + 8) += dmg->f10;
                } else {
                    moby_add_local_offset(candidate, aim, 0.0f, 0.0f, dmg->f10);
                }
            }
        }
        return aim->found;
    }

    best_dist = 9999999.0f;
    best = 0;
    best_kind = 0;
    candidate = hero.x25C0;
    if (enemy_target_in_range((u8 *)candidate, (u8 *)at, range, height)) {
        score = enemy_target_score(moby, candidate, 0, 0, 0, 0, 1.0f);
        if (score < best_dist) {
            best = candidate;
            best_dist = score;
            best_kind = 1;
        }
    }
    for (i = 1; i <= class_cb_moby_list_museum[0]; i++) {
        candidate = (AimCandidateMoby *)(moby_array + (class_cb_moby_list_museum[i] << 8));
        if (candidate != 0 && candidate->hAA == 0xCB && candidate->b20 != 0xFE && candidate->b20 != 0xFD && candidate->b20 == 3) {
            if (enemy_target_in_range((u8 *)candidate, (u8 *)at, range, height)) {
                score = enemy_target_score(moby, candidate, 0, 0, 0, 0, 1.0f);
                if (score < best_dist) {
                    best = candidate;
                    best_dist = score;
                    best_kind = 2;
                }
            }
        }
    }
    for (i = 0; i < enemy_roster_count; i++) {
        candidate = enemy_roster_mobys[i];
        if (enemy_target_in_range((u8 *)candidate, (u8 *)at, range, height)) {
            if (candidate != 0 && candidate->b20 != 0xFE && candidate->b20 != 0xFD && candidate != moby) {
                score = enemy_target_score(moby, candidate, 0, 0, 0, 0, 1.0f);
                if (score < best_dist) {
                    best = candidate;
                    best_dist = score;
                    best_kind = 3;
                }
            }
        }
    }
    for (i = 1; i <= qwack_duck_moby_list[0]; i++) {
        candidate = (AimCandidateMoby *)(moby_array + (qwack_duck_moby_list[i] << 8));
        if (candidate != 0 && candidate->hAA == 0x1BC3 && candidate->b20 != 0xFE && candidate->b20 != 0xFD) {
            if (enemy_target_in_range((u8 *)candidate, (u8 *)at, range, height)) {
                score = enemy_target_score(moby, candidate, 0, 0, 0, 0, 1.0f);
                if (score < best_dist) {
                    best = candidate;
                    best_dist = score;
                    best_kind = 4;
                }
            }
        }
    }
    if (best != 0) {
        aim->kind = best_kind;
        aim->found = 1;
        aim->target = best;
        if (best == hero.x25C0) {
            aim->point = hero.qD0;
        } else {
            aim->point = best->q10;
            dmg = moby_damage_record(best);
            if (dmg != 0) {
                if (level_custom_gravity != 0) {
                    moby_add_local_offset(best, aim, 0.0f, 0.0f, dmg->f10);
                } else {
                    *(f32 *)((u8 *)aim + 8) += dmg->f10;
                }
            }
        }
    }
    return aim->found;
}
/* localdecomp:end func_L24_0043C3B0 */
