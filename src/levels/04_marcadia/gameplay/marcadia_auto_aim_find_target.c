#include "common.h"
#include "structs/enemy.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_04.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/marcadia_records.h"

/* localdecomp:start func_L04_0038F7E8 */
__asm__(".extern D_L04_001DDD20, 4");
__asm__(".extern D_L04_001DDD24, 4");
__asm__(".extern D_L04_001D6740, 4");
extern f32 auto_aim_cone_degrees;
extern f32 auto_aim_max_distance;
extern s32 gravity_cylinder_mode;
extern s32 level_custom_gravity;
extern vu0_v4 coll_hit_position;
extern u8 *coll_hit_moby[];
extern u8 *targetable_moby_list_marcadia[];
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
    /* 0x10 */ u8 *unk_10;
} MarcadiaAutoAimFindTargetPvars;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 unk_10;
} MarcadiaAutoAimFindTargetIgnoredUnk24;


/* Auto-aim search: looks along the aim from a point for the best moby to shoot at among those
   with a damage record and class category 5, preferring one close in front of the hero and
   otherwise the nearest inside a narrow angle with a clear line. Updates yaw and pitch towards
   it and returns it, or 0. */
u8 *marcadia_auto_aim_find_target(struct Moby *shooter, vu0_v4 *from, f32 *yaw, f32 *pitch) {
    vu0_v4 pos;
    vu0_v4 *origin = &pos;
    vu0_v4 ahead;
    vu0_v4 muzzle;
    u8 *ignored[128];
    vu0_v4 target;
    vu0_v4 offset;
    vu0_v4 probe;
    vu0_v4 along;
    MarcadiaAutoAimFindTargetPvars *pvars;
    u8 *best;
    struct Moby *other;
    struct Moby *record;
    s32 i;
    s32 n;
    s32 ignored_count;
    s32 state;
    s32 usable;
    f32 best_distance;
    f32 target_yaw;
    f32 target_pitch;
    f32 yaw_difference;
    f32 distance;
    f32 f;
    f32 angle;
    f32 g;

    best_distance = auto_aim_max_distance;
    *origin = *from;
    pvars = shooter->pvar;
    best = 0;
    vec_scale(&ahead, &hero.body_moby->matrix[2], 0.5f);
    vec_add_ba(&muzzle, &hero.body_moby->position, &ahead);
    if (coll_line(&muzzle, origin, 6, hero.body_moby, 0) != 0) {
        *origin = coll_hit_position;
        return 0;
    }
    ignored_count = 0;
    for (i = 0; (other = targetable_moby_list_marcadia[i]) != 0; i++) {
        vu0_v4 *z = &coll_hit_position;

        state = other->state;
        if (state == 0xFE) {
            continue;
        }
        if (state == 0xFD) {
            continue;
        }
        if (other->oclass == 0x1BC3 || other->oclass == 0x189B || other->oclass == 0x1D3E ||
            other->oclass == 0x1A90) {
            continue;
        }
        target = *(vu0_v4 *)&other->position;
        record = moby_damage_record(other);
        if (record == 0 || ((struct DamageRecord *)record)->life_state == 3) {
            continue;
        }
        vec_scale(&offset, &other->matrix[2], ((struct DamageRecord *)record)->aim_height);
        vec_add_ab(&target, &target, &offset);
        if (other == 0 || other->pclass == 0 || other->pclass->kind != 5) {
            continue;
        }
        usable = 0;
        target_yaw = fast_atan2(target.x - origin->x, target.y - origin->y);
        target_pitch = fast_atan2(vec_distance_xy(origin, &target), target.z - origin->z);
        yaw_difference = angle_between(*yaw, target_yaw);
        distance = vec_distance(origin, &target);
        if (level_custom_gravity != 0 || hero.gravity_boots_on != 0 || gravity_cylinder_mode != 0) {
            if (distance < 2.5f) {
                f32 d0;
                vec_sub_ab(&probe, &other->position, &hero.body_moby->position);
                d0 = vec3_dot(&probe, &hero.body_moby->matrix[2]);
                if (__builtin_fabsf(d0) < 2.0f) {
                    vec_scale(&along, &hero.body_moby->matrix[2], d0);
                    vec_sub_ab(&probe, &probe, &along);
                    f = vec3_dot(&probe, hero.body_moby->matrix);
                    {
                        f32 d1 = vec_length(&probe);
                        if (d1 != 0.0f && 1.5707964f - fast_asin(f / d1) < 1.0471976f) {
                            usable = 1;
                        }
                    }
                }
            }
        } else if (distance < 2.5f) {
            struct Moby *c = (u8 *)hero.body_moby;
            angle = fast_atan2(other->position.x - hero.pos.x, other->position.y - hero.pos.y);
            if (angle_between(c->rotation.z, angle) < 1.0471976f && __builtin_fabsf(origin->z - target.z) < 2.0f) {
                usable = 1;
            }
        }
        if (usable != 0 && coll_line(origin, &target, 6, hero.body_moby, 0) == 0) {
            best = other;
            *pitch = -target_pitch;
            *yaw = target_yaw;
            break;
        }
        if (best_distance < distance && other != pvars->unk_10) {
            continue;
        }
        if (auto_aim_max_distance < distance) {
            continue;
        }
        dir_from_angles(&offset, distance, *yaw, *pitch + hero.ground_pitch * 0.5f);
        vec_add_ab(&offset, &offset, origin);
        angle = fast_asin(vec_distance(&offset, &target) / (distance + distance));
        angle = angle + angle;
        if (auto_aim_cone_degrees * 0.017453292f < angle) {
            record = moby_damage_record(other);
            if (record != 0) {
                f = (f32)((struct DamageRecord *)record)->radius;
                f = f * 0.125f;
                g = fast_asin(f / distance);
                if (f < distance) {
                    angle = angle - g;
                    if (angle < 0.0f) {
                        angle = 0.0f;
                    }
                }
            }
        }
        if (angle < auto_aim_cone_degrees * 0.017453292f) {
            usable = 1;
            probe = *origin;
            /* Qwack-O-Ray ducks in the way are ignored: their collision is turned off until the
               search ends. */
            for (n = 0; coll_line(&probe, &target, 6, shooter, 0) != 0; ) {
                if (++n >= 7) {
                    break;
                }
                record = coll_hit_moby[0];
                if (record != 0) {
                    if (record->oclass == 0x1BC3 || record->oclass == 0x189B || record->oclass == 0x1D3E) {
                        ignored[ignored_count++] = record;
                        record->collision = 0;
                        if (ignored_count >= 0x80) {
                            break;
                        }
                        probe = *z;
                        continue;
                    }
                    if (record == other) {
                        break;
                    }
                }
                usable = 0;
                break;
            }
            if (usable != 0) {
                *pitch = -target_pitch;
                best_distance = distance;
                if (yaw_difference < 0.17453292f) {
                    *yaw = target_yaw;
                }
                best = other;
                if (other == pvars->unk_10) {
                    return best;
                }
            }
        }
    }
    {
        s32 k;
        for (k = 0; k < ignored_count; k++) {
            ((struct MarcadiaAutoAimFindTargetIgnored *)ignored[k])->unk_98 = ((MarcadiaAutoAimFindTargetIgnoredUnk24 *)((struct MarcadiaAutoAimFindTargetIgnored *)ignored[k])->unk_24)->unk_10;
        }
    }
    return best;
}
/* localdecomp:end func_L04_0038F7E8 */
