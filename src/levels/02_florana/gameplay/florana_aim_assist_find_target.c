#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_02.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L02_0037A910 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_37A910;
__asm__(".extern D_L02_001DD530, 4");
__asm__(".extern D_L02_001DD534, 4");
__asm__(".extern D_L02_001D6740, 4");
extern f32 aim_assist_cone_degrees;
extern f32 aim_assist_max_distance;
extern s32 level_cylinder_gravity_florana;
extern s32 level_custom_gravity;
extern V4_37A910 coll_hit_point_florana;
extern u8 *collision_hit_moby[];
extern u8 *targetable_mobys[];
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
} AimAssistHeroView;
extern AimAssistHeroView hero;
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

/* Aim assist: searches the level's targetable mobys for the one to aim at from `from`, inside a
   cone around the given yaw and pitch (or close in front of the hero) with a clear line of fire.
   Writes the yaw and pitch to it and returns it, or returns 0. */
u8 *florana_aim_assist_find_target(u8 *shooter, V4_37A910 *from, f32 *yaw, f32 *pitch) {
    V4_37A910 pos;
    V4_37A910 *pp = &pos;
    V4_37A910 dir;
    V4_37A910 eye;
    u8 *skipped[128];
    V4_37A910 aim_point;
    V4_37A910 o;
    V4_37A910 u;
    V4_37A910 w;
    u8 *pvars;
    u8 *best;
    u8 *candidate;
    u8 *record;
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
    pvars = *(u8 **)(shooter + 0x68);
    best = 0;
    vec_scale(&dir, hero.x25C0 + 0xE0, 0.5f);
    vec_add_ba(&eye, hero.x25C0 + 0x10, &dir);
    if (coll_line(&eye, pp, 6, hero.x25C0, 0) != 0) {
        *pp = coll_hit_point_florana;
        return 0;
    }
    skipped_count = 0;
    for (i = 0; (candidate = targetable_mobys[i]) != 0; i++) {
        V4_37A910 *z = &coll_hit_point_florana;

        state = candidate[0x20];
        if (state == 0xFE) {
            continue;
        }
        if (state == 0xFD) {
            continue;
        }
        if (*(s16 *)(candidate + 0xAA) == 0x1BC3 || *(s16 *)(candidate + 0xAA) == 0x189B || *(s16 *)(candidate + 0xAA) == 0x1D3E ||
            *(s16 *)(candidate + 0xAA) == 0x1A90) {
            continue;
        }
        aim_point = *(V4_37A910 *)(candidate + 0x10);
        record = moby_damage_record(candidate);
        if (record == 0 || record[0xE] == 3) {
            continue;
        }
        vec_scale(&o, candidate + 0xE0, *(f32 *)(record + 0x10));
        vec_add_ab(&aim_point, &aim_point, &o);
        if (candidate == 0 || *(u8 **)(candidate + 0x24) == 0 || (*(u8 **)(candidate + 0x24))[0x46] != 5) {
            continue;
        }
        aimable = 0;
        candidate_yaw = fast_atan2(aim_point.x - pp->x, aim_point.y - pp->y);
        candidate_pitch = fast_atan2(vec_distance_xy(pp, &aim_point), aim_point.z - pp->z);
        yaw_error = angle_between(*yaw, candidate_yaw);
        distance = vec_distance(pp, &aim_point);
        if (level_custom_gravity != 0 || hero.x368 != 0 || level_cylinder_gravity_florana != 0) {
            if (distance < 2.5f) {
                f32 d0;
                vec_sub_ab(&u, candidate + 0x10, hero.x25C0 + 0x10);
                d0 = vec3_dot(&u, hero.x25C0 + 0xE0);
                if (__builtin_fabsf(d0) < 2.0f) {
                    vec_scale(&w, hero.x25C0 + 0xE0, d0);
                    vec_sub_ab(&u, &u, &w);
                    f = vec3_dot(&u, hero.x25C0 + 0xC0);
                    {
                        f32 d1 = vec_length(&u);
                        if (d1 != 0.0f && 1.5707964f - fast_asin(f / d1) < 1.0471976f) {
                            aimable = 1;
                        }
                    }
                }
            }
        } else if (distance < 2.5f) {
            u8 *c = hero.x25C0;
            a = fast_atan2(*(f32 *)(candidate + 0x10) - hero.x80, *(f32 *)(candidate + 0x14) - hero.x84);
            if (angle_between(*(f32 *)(c + 0xF8), a) < 1.0471976f && __builtin_fabsf(pp->z - aim_point.z) < 2.0f) {
                aimable = 1;
            }
        }
        if (aimable != 0 && coll_line(pp, &aim_point, 6, hero.x25C0, 0) == 0) {
            best = candidate;
            *pitch = -candidate_pitch;
            *yaw = candidate_yaw;
            break;
        }
        if (best_distance < distance && candidate != *(u8 **)(pvars + 0x10)) {
            continue;
        }
        if (aim_assist_max_distance < distance) {
            continue;
        }
        dir_from_angles(&o, distance, *yaw, *pitch + hero.x344 * 0.5f);
        vec_add_ab(&o, &o, pp);
        a = fast_asin(vec_distance(&o, &aim_point) / (distance + distance));
        a = a + a;
        if (aim_assist_cone_degrees * 0.017453292f < a) {
            record = moby_damage_record(candidate);
            if (record != 0) {
                f = (f32)record[0xA];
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
                    if (*(s16 *)(record + 0xAA) == 0x1BC3 || *(s16 *)(record + 0xAA) == 0x189B || *(s16 *)(record + 0xAA) == 0x1D3E) {
                        skipped[skipped_count++] = record;
                        *(s32 *)(record + 0x98) = 0;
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
                if (candidate == *(u8 **)(pvars + 0x10)) {
                    return best;
                }
            }
        }
    }
    {
        s32 k;
        /* Give back the collision of the ducks that were switched off to see past them. */
        for (k = 0; k < skipped_count; k++) {
            *(s32 *)(skipped[k] + 0x98) = *(s32 *)(*(u8 **)(skipped[k] + 0x24) + 0x10);
        }
    }
    return best;
}
/* localdecomp:end func_L02_0037A910 */
