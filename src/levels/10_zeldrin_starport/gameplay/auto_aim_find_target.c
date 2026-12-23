#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_10.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_10.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L10_003831C8 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3831C8;
__asm__(".extern D_L10_001DDDA0, 4");
__asm__(".extern D_L10_001DDDA4, 4");
__asm__(".extern D_L10_001D6740, 4");
extern f32 auto_aim_cone_degrees;
extern f32 auto_aim_max_distance;
extern s32 D_L10_001D6740;
extern s32 D_L10_001D673C;
extern V4_3831C8 coll_hit_point_starport;
extern u8 *coll_line_hit_moby[];
extern u8 *auto_aim_candidate_mobys[];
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
} AutoAimHeroFields;
extern AutoAimHeroFields hero;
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

/* Picks the moby to aim at from aim_origin, starting from the angles in yaw and pitch. A visible
   target within 2.5 units in front of the hero wins at once; otherwise it takes the nearest one
   within a small angle of the aim. Returns it, updating the angles, or 0; if the hero cannot see
   aim_origin, the origin is moved to the obstruction and 0 is returned. */
u8 *auto_aim_find_target(u8 *shooter, V4_3831C8 *aim_origin, f32 *yaw, f32 *pitch) {
    V4_3831C8 origin;
    V4_3831C8 *origin_ptr = &origin;
    V4_3831C8 up_offset;
    V4_3831C8 eye_position;
    u8 *passed_mobys[128];
    V4_3831C8 target_point;
    V4_3831C8 offset;
    V4_3831C8 u;
    V4_3831C8 up_part;
    u8 *pvars;
    u8 *target;
    u8 *candidate;
    u8 *t;
    s32 i;
    s32 n;
    s32 passed_count;
    s32 state;
    s32 accepted;
    f32 best_distance;
    f32 target_yaw;
    f32 target_pitch;
    f32 yaw_error;
    f32 distance;
    f32 f;
    f32 angle;
    f32 angular_radius;

    best_distance = auto_aim_max_distance;
    *origin_ptr = *aim_origin;
    pvars = *(u8 **)(shooter + 0x68);
    target = 0;
    vec_scale(&up_offset, hero.x25C0 + 0xE0, 0.5f);
    vec_add_ba(&eye_position, hero.x25C0 + 0x10, &up_offset);
    if (coll_line(&eye_position, origin_ptr, 6, hero.x25C0, 0) != 0) {
        *origin_ptr = coll_hit_point_starport;
        return 0;
    }
    passed_count = 0;
    for (i = 0; (candidate = auto_aim_candidate_mobys[i]) != 0; i++) {
        V4_3831C8 *hit_point = &coll_hit_point_starport;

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
        target_point = *(V4_3831C8 *)(candidate + 0x10);
        t = moby_damage_record(candidate);
        if (t == 0 || t[0xE] == 3) {
            continue;
        }
        vec_scale(&offset, candidate + 0xE0, *(f32 *)(t + 0x10));
        vec_add_ab(&target_point, &target_point, &offset);
        if (candidate == 0 || *(u8 **)(candidate + 0x24) == 0 || (*(u8 **)(candidate + 0x24))[0x46] != 5) {
            continue;
        }
        accepted = 0;
        target_yaw = fast_atan2(target_point.x - origin_ptr->x, target_point.y - origin_ptr->y);
        target_pitch = fast_atan2(vec_distance_xy(origin_ptr, &target_point), target_point.z - origin_ptr->z);
        yaw_error = angle_between(*yaw, target_yaw);
        distance = vec_distance(origin_ptr, &target_point);
        if (D_L10_001D673C != 0 || hero.x368 != 0 || D_L10_001D6740 != 0) {
            if (distance < 2.5f) {
                f32 up_distance;
                vec_sub_ab(&u, candidate + 0x10, hero.x25C0 + 0x10);
                up_distance = vec3_dot(&u, hero.x25C0 + 0xE0);
                if (__builtin_fabsf(up_distance) < 2.0f) {
                    vec_scale(&up_part, hero.x25C0 + 0xE0, up_distance);
                    vec_sub_ab(&u, &u, &up_part);
                    f = vec3_dot(&u, hero.x25C0 + 0xC0);
                    {
                        f32 length = vec_length(&u);
                        if (length != 0.0f && 1.5707964f - fast_asin(f / length) < 1.0471976f) {
                            accepted = 1;
                        }
                    }
                }
            }
        } else if (distance < 2.5f) {
            u8 *ratchet_moby = hero.x25C0;
            angle = fast_atan2(*(f32 *)(candidate + 0x10) - hero.x80, *(f32 *)(candidate + 0x14) - hero.x84);
            if (angle_between(*(f32 *)(ratchet_moby + 0xF8), angle) < 1.0471976f && __builtin_fabsf(origin_ptr->z - target_point.z) < 2.0f) {
                accepted = 1;
            }
        }
        if (accepted != 0 && coll_line(origin_ptr, &target_point, 6, hero.x25C0, 0) == 0) {
            target = candidate;
            *pitch = -target_pitch;
            *yaw = target_yaw;
            break;
        }
        if (best_distance < distance && candidate != *(u8 **)(pvars + 0x10)) {
            continue;
        }
        if (auto_aim_max_distance < distance) {
            continue;
        }
        dir_from_angles(&offset, distance, *yaw, *pitch + hero.x344 * 0.5f);
        vec_add_ab(&offset, &offset, origin_ptr);
        angle = fast_asin(vec_distance(&offset, &target_point) / (distance + distance));
        angle = angle + angle;
        if (auto_aim_cone_degrees * 0.017453292f < angle) {
            t = moby_damage_record(candidate);
            if (t != 0) {
                f = (f32)t[0xA];
                f = f * 0.125f;
                angular_radius = fast_asin(f / distance);
                if (f < distance) {
                    angle = angle - angular_radius;
                    if (angle < 0.0f) {
                        angle = 0.0f;
                    }
                }
            }
        }
        if (angle < auto_aim_cone_degrees * 0.017453292f) {
            accepted = 1;
            u = *origin_ptr;
            /* Sight check that looks past up to a few mobys of three classes, switching off
               their +0x98 (probably collision) until the search ends. */
            for (n = 0; coll_line(&u, &target_point, 6, shooter, 0) != 0; ) {
                if (++n >= 7) {
                    break;
                }
                t = coll_line_hit_moby[0];
                if (t != 0) {
                    if (*(s16 *)(t + 0xAA) == 0x1BC3 || *(s16 *)(t + 0xAA) == 0x189B || *(s16 *)(t + 0xAA) == 0x1D3E) {
                        passed_mobys[passed_count++] = t;
                        *(s32 *)(t + 0x98) = 0;
                        if (passed_count >= 0x80) {
                            break;
                        }
                        u = *hit_point;
                        continue;
                    }
                    if (t == candidate) {
                        break;
                    }
                }
                accepted = 0;
                break;
            }
            if (accepted != 0) {
                *pitch = -target_pitch;
                best_distance = distance;
                if (yaw_error < 0.17453292f) {
                    *yaw = target_yaw;
                }
                target = candidate;
                /* The current target is taken at once; returning here skips the restore below. */
                if (candidate == *(u8 **)(pvars + 0x10)) {
                    return target;
                }
            }
        }
    }
    {
        s32 k;
        for (k = 0; k < passed_count; k++) {
            *(s32 *)(passed_mobys[k] + 0x98) = *(s32 *)(*(u8 **)(passed_mobys[k] + 0x24) + 0x10);
        }
    }
    return target;
}
/* localdecomp:end func_L10_003831C8 */
