#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_04.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l04_001d6740.h"
#include "vu0.h"

/* localdecomp:start func_L04_0038F7E8 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_38F7E8;
__asm__(".extern D_L04_001DDD20, 4");
__asm__(".extern D_L04_001DDD24, 4");
__asm__(".extern D_L04_001D6740, 4");
extern f32 auto_aim_cone_degrees;
extern f32 auto_aim_max_distance;
extern s32 gravity_cylinder_mode;
extern s32 level_custom_gravity;
extern V4_38F7E8 coll_hit_position;
extern u8 *coll_hit_moby[];
extern u8 *targetable_moby_list_marcadia[];
typedef struct {
    u8 pad0[0x80];
    f32 x80;
    f32 x84;
    u8 pad88[0x344 - 0x88];
    f32 x344;
    u8 pad348[0x368 - 0x348];
    s16 x368;
    u8 pad36A[0x25C0 - 0x36A];
    u8 *x25C0;
} AutoAimHeroView;
extern AutoAimHeroView hero;
extern void vec_scale(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern u8 *moby_damage_record(void *);
extern f32 fast_atan2(f32, f32);
extern f32 vec_distance_xy(void *, void *);
extern f32 angle_between(f32, f32);
extern f32 vec_distance(void *, void *);
extern f32 vec3_dot(void *, void *);
extern f32 vec_length(void *);
extern f32 fast_asin(f32);
extern void dir_from_angles(void *, f32, f32, f32);

/* Auto-aim search: looks along the aim from a point for the best moby to shoot at among those
   with a damage record and class category 5, preferring one close in front of the hero and
   otherwise the nearest inside a narrow angle with a clear line. Updates yaw and pitch towards
   it and returns it, or 0. */
u8 *marcadia_auto_aim_find_target(u8 *shooter, V4_38F7E8 *from, f32 *yaw, f32 *pitch) {
    V4_38F7E8 pos;
    V4_38F7E8 *origin = &pos;
    V4_38F7E8 ahead;
    V4_38F7E8 muzzle;
    u8 *ignored[128];
    V4_38F7E8 target;
    V4_38F7E8 offset;
    V4_38F7E8 probe;
    V4_38F7E8 along;
    u8 *pvars;
    u8 *best;
    u8 *other;
    u8 *record;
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
    pvars = *(u8 **)(shooter + 0x68);
    best = 0;
    vec_scale(&ahead, hero.x25C0 + 0xE0, 0.5f);
    vec_add_ba(&muzzle, hero.x25C0 + 0x10, &ahead);
    if (coll_line(&muzzle, origin, 6, hero.x25C0, 0) != 0) {
        *origin = coll_hit_position;
        return 0;
    }
    ignored_count = 0;
    for (i = 0; (other = targetable_moby_list_marcadia[i]) != 0; i++) {
        V4_38F7E8 *z = &coll_hit_position;

        state = other[0x20];
        if (state == 0xFE) {
            continue;
        }
        if (state == 0xFD) {
            continue;
        }
        if (*(s16 *)(other + 0xAA) == 0x1BC3 || *(s16 *)(other + 0xAA) == 0x189B || *(s16 *)(other + 0xAA) == 0x1D3E ||
            *(s16 *)(other + 0xAA) == 0x1A90) {
            continue;
        }
        target = *(V4_38F7E8 *)(other + 0x10);
        record = moby_damage_record(other);
        if (record == 0 || record[0xE] == 3) {
            continue;
        }
        vec_scale(&offset, other + 0xE0, *(f32 *)(record + 0x10));
        vec_add_ab(&target, &target, &offset);
        if (other == 0 || *(u8 **)(other + 0x24) == 0 || (*(u8 **)(other + 0x24))[0x46] != 5) {
            continue;
        }
        usable = 0;
        target_yaw = fast_atan2(target.x - origin->x, target.y - origin->y);
        target_pitch = fast_atan2(vec_distance_xy(origin, &target), target.z - origin->z);
        yaw_difference = angle_between(*yaw, target_yaw);
        distance = vec_distance(origin, &target);
        if (level_custom_gravity != 0 || hero.x368 != 0 || gravity_cylinder_mode != 0) {
            if (distance < 2.5f) {
                f32 d0;
                vec_sub_ab(&probe, other + 0x10, hero.x25C0 + 0x10);
                d0 = vec3_dot(&probe, hero.x25C0 + 0xE0);
                if (__builtin_fabsf(d0) < 2.0f) {
                    vec_scale(&along, hero.x25C0 + 0xE0, d0);
                    vec_sub_ab(&probe, &probe, &along);
                    f = vec3_dot(&probe, hero.x25C0 + 0xC0);
                    {
                        f32 d1 = vec_length(&probe);
                        if (d1 != 0.0f && 1.5707964f - fast_asin(f / d1) < 1.0471976f) {
                            usable = 1;
                        }
                    }
                }
            }
        } else if (distance < 2.5f) {
            u8 *c = hero.x25C0;
            angle = fast_atan2(*(f32 *)(other + 0x10) - hero.x80, *(f32 *)(other + 0x14) - hero.x84);
            if (angle_between(*(f32 *)(c + 0xF8), angle) < 1.0471976f && __builtin_fabsf(origin->z - target.z) < 2.0f) {
                usable = 1;
            }
        }
        if (usable != 0 && coll_line(origin, &target, 6, hero.x25C0, 0) == 0) {
            best = other;
            *pitch = -target_pitch;
            *yaw = target_yaw;
            break;
        }
        if (best_distance < distance && other != *(u8 **)(pvars + 0x10)) {
            continue;
        }
        if (auto_aim_max_distance < distance) {
            continue;
        }
        dir_from_angles(&offset, distance, *yaw, *pitch + hero.x344 * 0.5f);
        vec_add_ab(&offset, &offset, origin);
        angle = fast_asin(vec_distance(&offset, &target) / (distance + distance));
        angle = angle + angle;
        if (auto_aim_cone_degrees * 0.017453292f < angle) {
            record = moby_damage_record(other);
            if (record != 0) {
                f = (f32)record[0xA];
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
                    if (*(s16 *)(record + 0xAA) == 0x1BC3 || *(s16 *)(record + 0xAA) == 0x189B || *(s16 *)(record + 0xAA) == 0x1D3E) {
                        ignored[ignored_count++] = record;
                        *(s32 *)(record + 0x98) = 0;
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
                if (other == *(u8 **)(pvars + 0x10)) {
                    return best;
                }
            }
        }
    }
    {
        s32 k;
        for (k = 0; k < ignored_count; k++) {
            *(s32 *)(ignored[k] + 0x98) = *(s32 *)(*(u8 **)(ignored[k] + 0x24) + 0x10);
        }
    }
    return best;
}
/* localdecomp:end func_L04_0038F7E8 */
