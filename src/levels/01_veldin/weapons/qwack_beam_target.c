#include "common.h"
#include "structs/enemy.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/single/d_l01_001d673c.h"
#include "names/levels/single/d_l01_001eaa18.h"
#include "pvars/veldin.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/veldin_records.h"

/* localdecomp:start func_L01_0037E8F0 */
__asm__(".extern D_L01_001DDB80, 4");
__asm__(".extern D_L01_001DDB84, 4");
__asm__(".extern D_L01_001D6740, 4");
extern f32 qwack_beam_aim_cone_degrees;
extern f32 qwack_beam_range;
extern s32 gravity_cylinder_mode;
extern s32 level_custom_gravity;
extern vu0_v4 coll_hit_point_l01;
extern u8 *coll_hit_moby[];
extern u8 *target_mobys[];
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
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 unk_10;
} QwackBeamTargetBlockersUnk24;


/* Picks the Qwack-O-Ray's target for this frame: an enemy within 2.5 units in front of the hero,
   else the one closest to the aim that has a clear line of sight. Returns it and updates the yaw
   and pitch to aim at it, or returns 0. */
u8 *qwack_beam_target(struct Moby *moby, vu0_v4 *muzzle, f32 *yaw, f32 *pitch) {
    vu0_v4 origin;
    vu0_v4 *origin_ptr = &origin;
    vu0_v4 offset;
    vu0_v4 chest_pos;
    u8 *blockers[128];
    vu0_v4 center;
    vu0_v4 work;
    vu0_v4 scratch;
    vu0_v4 vertical;
    struct QwackBeamTargetVars *pvars;
    u8 *best;
    struct Moby *enemy;
    struct Moby *record;
    s32 i;
    s32 casts;
    s32 blocker_count;
    s32 state;
    s32 valid;
    f32 best_distance;
    f32 target_yaw;
    f32 target_pitch;
    f32 yaw_change;
    f32 distance;
    f32 f;
    f32 angle;
    f32 radius_angle;

    best_distance = qwack_beam_range;
    *origin_ptr = *muzzle;
    pvars = moby->pvar;
    best = 0;
    vec_scale(&offset, &hero.body_moby->matrix[2], 0.5f);
    vec_add_ba(&chest_pos, &hero.body_moby->position, &offset);
    if (coll_line(&chest_pos, origin_ptr, 6, hero.body_moby, 0) != 0) {
        *origin_ptr = coll_hit_point_l01;
        return 0;
    }
    blocker_count = 0;
    for (i = 0; (enemy = target_mobys[i]) != 0; i++) {
        vu0_v4 *z = &coll_hit_point_l01;

        state = enemy->state;
        if (state == 0xFE) {
            continue;
        }
        if (state == 0xFD) {
            continue;
        }
        if (enemy->oclass == 0x1BC3 || enemy->oclass == 0x189B || enemy->oclass == 0x1D3E ||
            enemy->oclass == 0x1A90) {
            continue;
        }
        center = *(vu0_v4 *)&enemy->position;
        record = moby_damage_record(enemy);
        if (record == 0 || ((struct DamageRecord *)record)->life_state == 3) {
            continue;
        }
        vec_scale(&work, &enemy->matrix[2], ((struct DamageRecord *)record)->aim_height);
        vec_add_ab(&center, &center, &work);
        if (enemy == 0 || enemy->pclass == 0 || enemy->pclass->kind != 5) {
            continue;
        }
        valid = 0;
        target_yaw = fast_atan2(center.x - origin_ptr->x, center.y - origin_ptr->y);
        target_pitch = fast_atan2(vec_distance_xy(origin_ptr, &center), center.z - origin_ptr->z);
        yaw_change = angle_between(*yaw, target_yaw);
        distance = vec_distance(origin_ptr, &center);
        if (level_custom_gravity != 0 || hero.gravity_boots_on != 0 || gravity_cylinder_mode != 0) {
            if (distance < 2.5f) {
                f32 height;
                vec_sub_ab(&scratch, &enemy->position, &hero.body_moby->position);
                height = vec3_dot(&scratch, &hero.body_moby->matrix[2]);
                if (__builtin_fabsf(height) < 2.0f) {
                    vec_scale(&vertical, &hero.body_moby->matrix[2], height);
                    vec_sub_ab(&scratch, &scratch, &vertical);
                    f = vec3_dot(&scratch, hero.body_moby->matrix);
                    {
                        f32 flat_distance = vec_length(&scratch);
                        if (flat_distance != 0.0f && 1.5707964f - fast_asin(f / flat_distance) < 1.0471976f) {
                            valid = 1;
                        }
                    }
                }
            }
        } else if (distance < 2.5f) {
            struct Moby *ratchet_moby = hero.body_moby;
            angle = fast_atan2(enemy->position.x - hero.pos.x, enemy->position.y - hero.pos.y);
            if (angle_between(ratchet_moby->rotation.z, angle) < 1.0471976f && __builtin_fabsf(origin_ptr->z - center.z) < 2.0f) {
                valid = 1;
            }
        }
        if (valid != 0 && coll_line(origin_ptr, &center, 6, hero.body_moby, 0) == 0) {
            best = enemy;
            *pitch = -target_pitch;
            *yaw = target_yaw;
            break;
        }
        /* The current target is kept in the running even when something nearer exists. */
        if (best_distance < distance && enemy != pvars->unk_10) {
            continue;
        }
        if (qwack_beam_range < distance) {
            continue;
        }
        dir_from_angles(&work, distance, *yaw, *pitch + hero.ground_pitch * 0.5f);
        vec_add_ab(&work, &work, origin_ptr);
        angle = fast_asin(vec_distance(&work, &center) / (distance + distance));
        angle = angle + angle;
        if (qwack_beam_aim_cone_degrees * 0.017453292f < angle) {
            record = moby_damage_record(enemy);
            if (record != 0) {
                f = (f32)((struct DamageRecord *)record)->radius;
                f = f * 0.125f;
                radius_angle = fast_asin(f / distance);
                if (f < distance) {
                    angle = angle - radius_angle;
                    if (angle < 0.0f) {
                        angle = 0.0f;
                    }
                }
            }
        }
        if (angle < qwack_beam_aim_cone_degrees * 0.017453292f) {
            valid = 1;
            scratch = *origin_ptr;
            /* Look past certain blocking classes by switching off their collision, restored
               after the search. */
            for (casts = 0; coll_line(&scratch, &center, 6, moby, 0) != 0; ) {
                if (++casts >= 7) {
                    break;
                }
                record = coll_hit_moby[0];
                if (record != 0) {
                    if (record->oclass == 0x1BC3 || record->oclass == 0x189B || record->oclass == 0x1D3E) {
                        blockers[blocker_count++] = record;
                        record->collision = 0;
                        if (blocker_count >= 0x80) {
                            break;
                        }
                        scratch = *z;
                        continue;
                    }
                    if (record == enemy) {
                        break;
                    }
                }
                valid = 0;
                break;
            }
            if (valid != 0) {
                *pitch = -target_pitch;
                best_distance = distance;
                if (yaw_change < 0.17453292f) {
                    *yaw = target_yaw;
                }
                best = enemy;
                if (enemy == pvars->unk_10) {
                    return best;
                }
            }
        }
    }
    {
        s32 k;
        for (k = 0; k < blocker_count; k++) {
            ((struct QwackBeamTargetBlockers *)blockers[k])->unk_98 = ((QwackBeamTargetBlockersUnk24 *)((struct QwackBeamTargetBlockers *)blockers[k])->unk_24)->unk_10;
        }
    }
    return best;
}
/* localdecomp:end func_L01_0037E8F0 */
