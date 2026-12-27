#include "common.h"
#include "structs/enemy.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_24.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l24_001df51c.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L24_0043C3B0 */


typedef struct SeekerTarget {
    vu0_q point;
    struct Moby *target;
    s16 found;
    u8 pad16[0x1C - 0x16];
    s16 kind;
} SeekerTarget;


extern struct Hero hero;
extern s32 game_mode_current;
extern s32 level_custom_gravity;
extern s32 enemy_roster_count;
extern u8 *moby_array;
extern s16 class_cb_moby_list_museum[2];
extern s16 qwack_duck_moby_list[2];
extern struct Moby *enemy_roster_mobys[];

extern struct Moby *enemy_find_target_in_zone(struct Moby *m, s32 a1, s32 *out, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, f32 scale);
extern int enemy_target_in_range(u8 *p, u8 *q, f32 f12, f32 f13);
extern f32 enemy_target_score(struct Moby *a, struct Moby *b, s32 c, s32 d, s32 e, s32 g, f32 scale);
extern struct DamageRecord *moby_damage_record(struct Moby *m);
extern void moby_add_local_offset(void *, void *, f32, f32, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
} EnemySelectAimTargetAim;

typedef struct {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ void *aim;
} AimCandidateMobyUnk68;


/* from rac2-decomp's func_002B3BA8 */
/* Chooses what a shooter aims at and records it in the target block its pvars point to. With
   mode -1 it takes the nearest of four kinds within range and height (the hero, class 0xCB
   mobys, listed mobys, class 0x1BC3 mobys); otherwise it asks for a target in its zone. Returns
   non-zero when there is one. */
s32 enemy_select_aim_target(struct Moby *moby, f32 range, f32 height, s32 mode, vu0_q *pos, s32 force) {
    f32 at[4] __attribute__((aligned(16)));
    s32 kind;
    SeekerTarget *aim;
    struct Moby *candidate;
    struct Moby *best;
    s32 best_kind;
    f32 best_dist;
    f32 score;
    s32 i;
    struct DamageRecord *dmg;

    if (!(moby->mode_flags & 0x20)) {
        return 0;
    }
    aim = (((AimCandidateMobyUnk68 *)*(u8 **)&moby->pvar)->aim);
    if (pos != 0) {
        *(vu0_q *)at = *pos;
    } else {
        *(vu0_q *)at = *(vu0_q *)&moby->position;
    }
    aim->target = (struct Moby *)hero.body_moby;
    aim->point = *(vu0_q *)&hero.body_center;
    aim->kind = 0;
    aim->found = 0;
    if (force == 0) {
        if (game_mode_current != 0) {
            return 0;
        }
        if (hero.state == 0x74) {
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
        if (candidate != (struct Moby *)hero.body_moby) {
            aim->point = *(vu0_q *)&candidate->position;
            dmg = moby_damage_record(candidate);
            if (dmg != 0) {
                if (level_custom_gravity == 0) {
                    ((EnemySelectAimTargetAim *)aim)->unk_08 += dmg->aim_height;
                } else {
                    moby_add_local_offset(candidate, aim, 0.0f, 0.0f, dmg->aim_height);
                }
            }
        }
        return aim->found;
    }

    best_dist = 9999999.0f;
    best = 0;
    best_kind = 0;
    candidate = (struct Moby *)hero.body_moby;
    if (enemy_target_in_range((u8 *)candidate, (u8 *)at, range, height)) {
        score = enemy_target_score(moby, candidate, 0, 0, 0, 0, 1.0f);
        if (score < best_dist) {
            best = candidate;
            best_dist = score;
            best_kind = 1;
        }
    }
    for (i = 1; i <= class_cb_moby_list_museum[0]; i++) {
        candidate = (struct Moby *)(moby_array + (class_cb_moby_list_museum[i] << 8));
        if (candidate != 0 && candidate->oclass == 0xCB && candidate->state != 0xFE && candidate->state != 0xFD && candidate->state == 3) {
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
            if (candidate != 0 && candidate->state != 0xFE && candidate->state != 0xFD && candidate != moby) {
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
        candidate = (struct Moby *)(moby_array + (qwack_duck_moby_list[i] << 8));
        if (candidate != 0 && candidate->oclass == 0x1BC3 && candidate->state != 0xFE && candidate->state != 0xFD) {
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
        if (best == (struct Moby *)hero.body_moby) {
            aim->point = *(vu0_q *)&hero.body_center;
        } else {
            aim->point = *(vu0_q *)&best->position;
            dmg = moby_damage_record(best);
            if (dmg != 0) {
                if (level_custom_gravity != 0) {
                    moby_add_local_offset(best, aim, 0.0f, 0.0f, dmg->aim_height);
                } else {
                    ((EnemySelectAimTargetAim *)aim)->unk_08 += dmg->aim_height;
                }
            }
        }
    }
    return aim->found;
}
/* localdecomp:end func_L24_0043C3B0 */
