#include "common.h"
#include "structs/enemy.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_02.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/florana_records.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L02_0037A910 */
__asm__(".extern D_L02_001DD530, 4");
__asm__(".extern D_L02_001DD534, 4");
__asm__(".extern D_L02_001D6740, 4");
extern f32 aim_assist_cone_degrees;
extern f32 aim_assist_max_distance;
extern s32 level_cylinder_gravity_florana;
extern s32 level_custom_gravity;
extern vu0_v4 coll_hit_point_florana;
extern u8 *collision_hit_moby[];
extern u8 *targetable_mobys[];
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


/* Aim assist: searches the level's targetable mobys for the one to aim at from `from`, inside a
   cone around the given yaw and pitch (or close in front of the hero) with a clear line of fire.
   Writes the yaw and pitch to it and returns it, or returns 0. */
u8 *florana_aim_assist_find_target(struct Moby *shooter, vu0_v4 *from, f32 *yaw, f32 *pitch) {
    vu0_v4 pos;
    vu0_v4 *pp = &pos;
    vu0_v4 dir;
    vu0_v4 eye;
    u8 *skipped[128];
    vu0_v4 aim_point;
    vu0_v4 o;
    vu0_v4 u;
    vu0_v4 w;
    FloranaAimAssistFindTargetPvars *pvars;
    u8 *best;
    struct Moby *candidate;
    struct Moby *record;
    s32 i;
    s32 tries;
    s32 skipped_count;
    s32 state;
    s32 aimable;
    f32 best_distance;
    f32 candidate_yaw;
    f32 candidate_pitch;
    f32 yaw_error;
    f32 distance;
    f32 f;
    f32 a;
    f32 g;

    best_distance = aim_assist_max_distance;
    *pp = *from;
    pvars = shooter->pvar;
    best = 0;
    vec_scale(&dir, &hero.body_moby->matrix[2], 0.5f);
    vec_add_ba(&eye, &hero.body_moby->position, &dir);
    if (coll_line(&eye, pp, 6, hero.body_moby, 0) != 0) {
        *pp = coll_hit_point_florana;
        return 0;
    }
    skipped_count = 0;
    for (i = 0; (candidate = targetable_mobys[i]) != 0; i++) {
        vu0_v4 *z = &coll_hit_point_florana;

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
        aim_point = *(vu0_v4 *)&candidate->position;
        record = moby_damage_record(candidate);
        if (record == 0 || ((struct DamageRecord *)record)->life_state == 3) {
            continue;
        }
        vec_scale(&o, &candidate->matrix[2], ((struct DamageRecord *)record)->aim_height);
        vec_add_ab(&aim_point, &aim_point, &o);
        if (candidate == 0 || candidate->pclass == 0 || candidate->pclass->kind != 5) {
            continue;
        }
        aimable = 0;
        candidate_yaw = fast_atan2(aim_point.x - pp->x, aim_point.y - pp->y);
        candidate_pitch = fast_atan2(vec_distance_xy(pp, &aim_point), aim_point.z - pp->z);
        yaw_error = angle_between(*yaw, candidate_yaw);
        distance = vec_distance(pp, &aim_point);
        if (level_custom_gravity != 0 || hero.gravity_boots_on != 0 || level_cylinder_gravity_florana != 0) {
            if (distance < 2.5f) {
                f32 d0;
                vec_sub_ab(&u, &candidate->position, &hero.body_moby->position);
                d0 = vec3_dot(&u, &hero.body_moby->matrix[2]);
                if (__builtin_fabsf(d0) < 2.0f) {
                    vec_scale(&w, &hero.body_moby->matrix[2], d0);
                    vec_sub_ab(&u, &u, &w);
                    f = vec3_dot(&u, hero.body_moby->matrix);
                    {
                        f32 d1 = vec_length(&u);
                        if (d1 != 0.0f && 1.5707964f - fast_asin(f / d1) < 1.0471976f) {
                            aimable = 1;
                        }
                    }
                }
            }
        } else if (distance < 2.5f) {
            struct Moby *c = (u8 *)hero.body_moby;
            a = fast_atan2(candidate->position.x - hero.pos.x, candidate->position.y - hero.pos.y);
            if (angle_between(c->rotation.z, a) < 1.0471976f && __builtin_fabsf(pp->z - aim_point.z) < 2.0f) {
                aimable = 1;
            }
        }
        if (aimable != 0 && coll_line(pp, &aim_point, 6, hero.body_moby, 0) == 0) {
            best = candidate;
            *pitch = -candidate_pitch;
            *yaw = candidate_yaw;
            break;
        }
        if (best_distance < distance && candidate != pvars->unk_10) {
            continue;
        }
        if (aim_assist_max_distance < distance) {
            continue;
        }
        dir_from_angles(&o, distance, *yaw, *pitch + hero.ground_pitch * 0.5f);
        vec_add_ab(&o, &o, pp);
        a = fast_asin(vec_distance(&o, &aim_point) / (distance + distance));
        a = a + a;
        if (aim_assist_cone_degrees * 0.017453292f < a) {
            record = moby_damage_record(candidate);
            if (record != 0) {
                f = (f32)((struct DamageRecord *)record)->radius;
                f = f * 0.125f;
                g = fast_asin(f / distance);
                if (f < distance) {
                    a = a - g;
                    if (a < 0.0f) {
                        a = 0.0f;
                    }
                }
            }
        }
        if (a < aim_assist_cone_degrees * 0.017453292f) {
            aimable = 1;
            u = *pp;
            for (tries = 0; coll_line(&u, &aim_point, 6, shooter, 0) != 0; ) {
                if (++tries >= 7) {
                    break;
                }
                record = collision_hit_moby[0];
                if (record != 0) {
                    if (record->oclass == 0x1BC3 || record->oclass == 0x189B || record->oclass == 0x1D3E) {
                        skipped[skipped_count++] = record;
                        record->collision = 0;
                        if (skipped_count >= 0x80) {
                            break;
                        }
                        u = *z;
                        continue;
                    }
                    if (record == candidate) {
                        break;
                    }
                }
                aimable = 0;
                break;
            }
            if (aimable != 0) {
                *pitch = -candidate_pitch;
                best_distance = distance;
                if (yaw_error < 0.17453292f) {
                    *yaw = candidate_yaw;
                }
                best = candidate;
                if (candidate == pvars->unk_10) {
                    return best;
                }
            }
        }
    }
    {
        s32 k;
        /* Give back the collision of the ducks that were switched off to see past them. */
        for (k = 0; k < skipped_count; k++) {
            ((struct FloranaAimAssistFindTargetSkipped *)skipped[k])->unk_98 = ((FloranaAimAssistFindTargetSkippedUnk24 *)((struct FloranaAimAssistFindTargetSkipped *)skipped[k])->unk_24)->unk_10;
        }
    }
    return best;
}
/* localdecomp:end func_L02_0037A910 */
