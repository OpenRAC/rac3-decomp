#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_17.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_17.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L17_0037CA28 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_37CA28;
__asm__(".extern D_L17_001DD9B0, 4");
__asm__(".extern D_L17_001DD9B4, 4");
__asm__(".extern D_L17_001D6740, 4");
extern f32 aim_cone_angle_degrees_l17;
extern f32 aim_cone_max_distance_l17;
extern s32 gravity_cylinder_mode;
extern s32 level_custom_gravity;
extern V4_37CA28 coll_hit_point_crash_site;
extern u8 *coll_hit_moby[];
extern u8 *targetable_moby_list_crash_site[];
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
} HeroAimViewL17;
extern HeroAimViewL17 hero;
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

/* Picks an auto-aim target near *yaw and *pitch as seen from the point `from`: one within 2.5
   units in front of the hero wins at once, otherwise the nearest one in range, inside the aim
   cone and in clear sight, preferring the shooter's current target (pvar +0x10). Writes the
   pitch and usually the yaw to it and returns it, or 0; 0 also when the line from the hero to
   the start point is blocked. */
u8 *aim_l17_cone_target_search(u8 *shooter, V4_37CA28 *from, f32 *yaw, f32 *pitch) {
    V4_37CA28 pos;
    V4_37CA28 *ray_origin = &pos;
    V4_37CA28 eye_offset;
    V4_37CA28 hero_eye;
    u8 *see_through[128];
    V4_37CA28 target_pos;
    V4_37CA28 aim_point;
    V4_37CA28 probe;
    V4_37CA28 up_part;
    u8 *pvars;
    u8 *best;
    u8 *moby;
    u8 *record;
    s32 i;
    s32 tries;
    s32 see_through_count;
    s32 state;
    s32 usable;
    f32 best_distance;
    f32 target_yaw;
    f32 target_pitch;
    f32 yaw_diff;
    f32 distance;
    f32 f;
    f32 a;
    f32 g;

    best_distance = aim_cone_max_distance_l17;
    *ray_origin = *from;
    pvars = *(u8 **)(shooter + 0x68);
    best = 0;
    vec_scale(&eye_offset, hero.x25C0 + 0xE0, 0.5f);
    vec_add_ba(&hero_eye, hero.x25C0 + 0x10, &eye_offset);
    if (coll_line(&hero_eye, ray_origin, 6, hero.x25C0, 0) != 0) {
        *ray_origin = coll_hit_point_crash_site;
        return 0;
    }
    see_through_count = 0;
    for (i = 0; (moby = targetable_moby_list_crash_site[i]) != 0; i++) {
        V4_37CA28 *z = &coll_hit_point_crash_site;

        state = moby[0x20];
        if (state == 0xFE) {
            continue;
        }
        if (state == 0xFD) {
            continue;
        }
        if (*(s16 *)(moby + 0xAA) == 0x1BC3 || *(s16 *)(moby + 0xAA) == 0x189B || *(s16 *)(moby + 0xAA) == 0x1D3E ||
            *(s16 *)(moby + 0xAA) == 0x1A90) {
            continue;
        }
        target_pos = *(V4_37CA28 *)(moby + 0x10);
        record = moby_damage_record(moby);
        if (record == 0 || record[0xE] == 3) {
            continue;
        }
        vec_scale(&aim_point, moby + 0xE0, *(f32 *)(record + 0x10));
        vec_add_ab(&target_pos, &target_pos, &aim_point);
        if (moby == 0 || *(u8 **)(moby + 0x24) == 0 || (*(u8 **)(moby + 0x24))[0x46] != 5) {
            continue;
        }
        usable = 0;
        target_yaw = fast_atan2(target_pos.x - ray_origin->x, target_pos.y - ray_origin->y);
        target_pitch = fast_atan2(vec_distance_xy(ray_origin, &target_pos), target_pos.z - ray_origin->z);
        yaw_diff = angle_between(*yaw, target_yaw);
        distance = vec_distance(ray_origin, &target_pos);
        if (level_custom_gravity != 0 || hero.x368 != 0 || gravity_cylinder_mode != 0) {
            if (distance < 2.5f) {
                f32 d0;
                vec_sub_ab(&probe, moby + 0x10, hero.x25C0 + 0x10);
                d0 = vec3_dot(&probe, hero.x25C0 + 0xE0);
                if (__builtin_fabsf(d0) < 2.0f) {
                    vec_scale(&up_part, hero.x25C0 + 0xE0, d0);
                    vec_sub_ab(&probe, &probe, &up_part);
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
            a = fast_atan2(*(f32 *)(moby + 0x10) - hero.x80, *(f32 *)(moby + 0x14) - hero.x84);
            if (angle_between(*(f32 *)(c + 0xF8), a) < 1.0471976f && __builtin_fabsf(ray_origin->z - target_pos.z) < 2.0f) {
                usable = 1;
            }
        }
        if (usable != 0 && coll_line(ray_origin, &target_pos, 6, hero.x25C0, 0) == 0) {
            best = moby;
            *pitch = -target_pitch;
            *yaw = target_yaw;
            break;
        }
        if (best_distance < distance && moby != *(u8 **)(pvars + 0x10)) {
            continue;
        }
        if (aim_cone_max_distance_l17 < distance) {
            continue;
        }
        dir_from_angles(&aim_point, distance, *yaw, *pitch + hero.x344 * 0.5f);
        vec_add_ab(&aim_point, &aim_point, ray_origin);
        a = fast_asin(vec_distance(&aim_point, &target_pos) / (distance + distance));
        a = a + a;
        if (aim_cone_angle_degrees_l17 * 0.017453292f < a) {
            record = moby_damage_record(moby);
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
        if (a < aim_cone_angle_degrees_l17 * 0.017453292f) {
            usable = 1;
            probe = *ray_origin;
            for (tries = 0; coll_line(&probe, &target_pos, 6, shooter, 0) != 0; ) {
                if (++tries >= 7) {
                    break;
                }
                record = coll_hit_moby[0];
                if (record != 0) {
                    if (*(s16 *)(record + 0xAA) == 0x1BC3 || *(s16 *)(record + 0xAA) == 0x189B || *(s16 *)(record + 0xAA) == 0x1D3E) {
                        see_through[see_through_count++] = record;
                        *(s32 *)(record + 0x98) = 0;
                        if (see_through_count >= 0x80) {
                            break;
                        }
                        probe = *z;
                        continue;
                    }
                    if (record == moby) {
                        break;
                    }
                }
                usable = 0;
                break;
            }
            if (usable != 0) {
                *pitch = -target_pitch;
                best_distance = distance;
                if (yaw_diff < 0.17453292f) {
                    *yaw = target_yaw;
                }
                best = moby;
                if (moby == *(u8 **)(pvars + 0x10)) {
                    return best;
                }
            }
        }
    }
    {
        s32 k;
        for (k = 0; k < see_through_count; k++) {
            /* Give back the collision of the mobys the sight line was allowed to pass through. */
            *(s32 *)(see_through[k] + 0x98) = *(s32 *)(*(u8 **)(see_through[k] + 0x24) + 0x10);
        }
    }
    return best;
}
/* localdecomp:end func_L17_0037CA28 */
