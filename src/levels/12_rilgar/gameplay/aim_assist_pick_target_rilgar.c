#include "common.h"
#include "structs/enemy.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_12.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_12.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/rilgar_records.h"

/* localdecomp:start func_L12_00381578 */
__asm__(".extern D_L12_001DDAA0, 4");
__asm__(".extern D_L12_001DDAA4, 4");
__asm__(".extern D_L12_001D6790, 4");
extern f32 aim_assist_cone_degrees;
extern f32 aim_assist_max_range_rilgar;
extern s32 D_L12_001D6790;
extern s32 D_L12_001D678C;
extern vu0_v4 coll_hit_position;
extern u8 *coll_hit_moby[];
extern u8 *gun_aim_candidates[];
extern struct Hero hero;
extern void vec_scale(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern struct Moby *moby_damage_record(void *);
extern f32 fast_atan2(f32, f32);
extern f32 vec_distance_xy(void *, void *);
extern f32 angle_between(f32, f32);
extern f32 vec_distance(void *, void *);
extern f32 vec3_dot(void *, void *);
extern f32 vec_length(void *);
extern f32 fast_asin(f32);
extern void dir_from_angles(void *, f32, f32, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0xF8];
    /* 0xF8 */ f32 angle_a;
} AimAssistPickTargetRilgarData;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ u8 *unk_10;
} AimAssistPickTargetRilgarVars;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 unk_10;
} AimAssistPickTargetRilgarPassedBlockersUnk24;




/* Aim assist: picks a target near the aim line or close in front of the hero, keeping the
   previous one where it can, writes the aim yaw and pitch to it and returns it, or 0. Returns 0
   at once when the line from the hero to the aim origin is blocked. */
u8 *aim_assist_pick_target_rilgar(struct Moby *weapon, vu0_v4 *origin, f32 *yaw, f32 *pitch) {
    vu0_v4 pos;
    vu0_v4 *pp = &pos;
    vu0_v4 dir;
    vu0_v4 eye;
    u8 *passed_blockers[128];
    vu0_v4 target_point;
    vu0_v4 offset;
    vu0_v4 u;
    vu0_v4 w;
    AimAssistPickTargetRilgarVars *vars;
    u8 *best;
    struct Moby *candidate;
    struct Moby *record;
    s32 i;
    s32 hits;
    s32 blocker_count;
    s32 state;
    s32 ok;
    f32 best_distance;
    f32 target_yaw;
    f32 target_pitch;
    f32 yaw_error;
    f32 dist;
    f32 f;
    f32 a;
    f32 g;

    best_distance = aim_assist_max_range_rilgar;
    *pp = *origin;
    vars = weapon->pvar;
    best = 0;
    vec_scale(&dir, &hero.body_moby->matrix[2], 0.5f);
    vec_add_ba(&eye, &hero.body_moby->position, &dir);
    if (coll_line(&eye, pp, 6, hero.body_moby, 0) != 0) {
        *pp = coll_hit_position;
        return 0;
    }
    blocker_count = 0;
    for (i = 0; (candidate = gun_aim_candidates[i]) != 0; i++) {
        vu0_v4 *z = &coll_hit_position;

        state = candidate->state;
        if (state == 0xFE) {
            continue;
        }
        if (state == 0xFD) {
            continue;
        }
        if (candidate->oclass == 0x1BC3 || candidate->oclass == 0x189B || candidate->oclass == 0x1D3E ||
            candidate->oclass == 0x1A90) {
            continue;
        }
        target_point = *(vu0_v4 *)&candidate->position;
        record = moby_damage_record(candidate);
        if (record == 0 || ((struct DamageRecord *)record)->life_state == 3) {
            continue;
        }
        vec_scale(&offset, &candidate->matrix[2], ((struct DamageRecord *)record)->aim_height);
        vec_add_ab(&target_point, &target_point, &offset);
        if (candidate == 0 || candidate->pclass == 0 || candidate->pclass->kind != 5) {
            continue;
        }
        ok = 0;
        target_yaw = fast_atan2(target_point.x - pp->x, target_point.y - pp->y);
        target_pitch = fast_atan2(vec_distance_xy(pp, &target_point), target_point.z - pp->z);
        yaw_error = angle_between(*yaw, target_yaw);
        dist = vec_distance(pp, &target_point);
        if (D_L12_001D678C != 0 || hero.gravity_boots_on != 0 || D_L12_001D6790 != 0) {
            if (dist < 2.5f) {
                f32 d0;
                vec_sub_ab(&u, &candidate->position, &hero.body_moby->position);
                d0 = vec3_dot(&u, &hero.body_moby->matrix[2]);
                if (__builtin_fabsf(d0) < 2.0f) {
                    vec_scale(&w, &hero.body_moby->matrix[2], d0);
                    vec_sub_ab(&u, &u, &w);
                    f = vec3_dot(&u, hero.body_moby->matrix);
                    {
                        f32 d1 = vec_length(&u);
                        if (d1 != 0.0f && 1.5707964f - fast_asin(f / d1) < DEG_TO_RAD(60.0f)) {
                            ok = 1;
                        }
                    }
                }
            }
        } else if (dist < 2.5f) {
            AimAssistPickTargetRilgarData *c = (u8 *)hero.body_moby;
            a = fast_atan2(candidate->position.x - hero.pos.x, candidate->position.y - hero.pos.y);
            if (angle_between(c->angle_a, a) < DEG_TO_RAD(60.0f) && __builtin_fabsf(pp->z - target_point.z) < 2.0f) {
                ok = 1;
            }
        }
        if (ok != 0 && coll_line(pp, &target_point, 6, hero.body_moby, 0) == 0) {
            best = candidate;
            *pitch = -target_pitch;
            *yaw = target_yaw;
            break;
        }
        if (best_distance < dist && candidate != vars->unk_10) {
            continue;
        }
        if (aim_assist_max_range_rilgar < dist) {
            continue;
        }
        dir_from_angles(&offset, dist, *yaw, *pitch + hero.ground_pitch * 0.5f);
        vec_add_ab(&offset, &offset, pp);
        a = fast_asin(vec_distance(&offset, &target_point) / (dist + dist));
        a = a + a;
        if (aim_assist_cone_degrees * DEG_TO_RAD(1.0f) < a) {
            record = moby_damage_record(candidate);
            if (record != 0) {
                f = (f32)((struct DamageRecord *)record)->radius;
                f = f * 0.125f;
                g = fast_asin(f / dist);
                if (f < dist) {
                    a = a - g;
                    if (a < 0.0f) {
                        a = 0.0f;
                    }
                }
            }
        }
        if (a < aim_assist_cone_degrees * DEG_TO_RAD(1.0f)) {
            ok = 1;
            u = *pp;
            for (hits = 0; coll_line(&u, &target_point, 6, weapon, 0) != 0; ) {
                if (++hits >= 7) {
                    break;
                }
                record = coll_hit_moby[0];
                if (record != 0) {
                    if (record->oclass == 0x1BC3 || record->oclass == 0x189B || record->oclass == 0x1D3E) {
                        passed_blockers[blocker_count++] = record;
                        record->collision = 0;
                        if (blocker_count >= 0x80) {
                            break;
                        }
                        u = *z;
                        continue;
                    }
                    if (record == candidate) {
                        break;
                    }
                }
                ok = 0;
                break;
            }
            if (ok != 0) {
                *pitch = -target_pitch;
                best_distance = dist;
                if (yaw_error < DEG_TO_RAD(10.0f)) {
                    *yaw = target_yaw;
                }
                best = candidate;
                if (candidate == vars->unk_10) {
                    return best;
                }
            }
        }
    }
    {
        s32 k;
        for (k = 0; k < blocker_count; k++) {
            ((struct AimAssistPickTargetRilgarPassedBlockers *)passed_blockers[k])->unk_98 = ((AimAssistPickTargetRilgarPassedBlockersUnk24 *)((struct AimAssistPickTargetRilgarPassedBlockers *)passed_blockers[k])->unk_24)->unk_10;
        }
    }
    return best;
}
/* localdecomp:end func_L12_00381578 */
