#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_29.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_29.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L29_003882C0 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3882C0;
__asm__(".extern D_L29_001DD880, 4");
__asm__(".extern D_L29_001DD884, 4");
__asm__(".extern D_L29_001D6790, 4");
extern f32 aim_cone_search_angle;
extern f32 aim_cone_search_range;
extern s32 gravity_cylinder_mode;
extern s32 level_custom_gravity;
extern V4_3882C0 coll_hit_point_l29;
extern u8 *coll_hit_moby[];
extern u8 *aim_search_mobys[];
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
} AimHeroViewL29;
extern AimHeroViewL29 hero;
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

/* Picks a target to aim at from the level's target list: a moby within 2.5 units and roughly in
   front of the hero, else the nearest one in line of sight inside a narrow cone around the given
   yaw and pitch (probably weapon auto-aim). Returns it and writes the yaw and pitch towards it,
   or returns 0. */
u8 *weapon_find_aim_target(u8 *shooter, V4_3882C0 *origin, f32 *yaw, f32 *pitch) {
    V4_3882C0 pos;
    V4_3882C0 *pp = &pos;
    V4_3882C0 dir;
    V4_3882C0 eye;
    u8 *hidden[128];
    V4_3882C0 target_pos;
    V4_3882C0 o;
    V4_3882C0 ray_from;
    V4_3882C0 w;
    u8 *pvars;
    u8 *best;
    u8 *target;
    u8 *record;
    s32 i;
    s32 tries;
    s32 hidden_count;
    s32 state;
    s32 visible;
    f32 best_dist;
    f32 target_yaw;
    f32 target_pitch;
    f32 yaw_off;
    f32 dist;
    f32 f;
    f32 angle;
    f32 g;

    best_dist = aim_cone_search_range;
    *pp = *origin;
    pvars = *(u8 **)(shooter + 0x68);
    best = 0;
    vec_scale(&dir, hero.x25C0 + 0xE0, 0.5f);
    vec_add_ba(&eye, hero.x25C0 + 0x10, &dir);
    if (coll_line(&eye, pp, 6, hero.x25C0, 0) != 0) {
        *pp = coll_hit_point_l29;
        return 0;
    }
    hidden_count = 0;
    for (i = 0; (target = aim_search_mobys[i]) != 0; i++) {
        V4_3882C0 *z = &coll_hit_point_l29;

        state = target[0x20];
        if (state == 0xFE) {
            continue;
        }
        if (state == 0xFD) {
            continue;
        }
        if (*(s16 *)(target + 0xAA) == 0x1BC3 || *(s16 *)(target + 0xAA) == 0x189B || *(s16 *)(target + 0xAA) == 0x1D3E ||
            *(s16 *)(target + 0xAA) == 0x1A90) {
            continue;
        }
        target_pos = *(V4_3882C0 *)(target + 0x10);
        record = moby_damage_record(target);
        if (record == 0 || record[0xE] == 3) {
            continue;
        }
        vec_scale(&o, target + 0xE0, *(f32 *)(record + 0x10));
        vec_add_ab(&target_pos, &target_pos, &o);
        if (target == 0 || *(u8 **)(target + 0x24) == 0 || (*(u8 **)(target + 0x24))[0x46] != 5) {
            continue;
        }
        visible = 0;
        target_yaw = fast_atan2(target_pos.x - pp->x, target_pos.y - pp->y);
        target_pitch = fast_atan2(vec_distance_xy(pp, &target_pos), target_pos.z - pp->z);
        yaw_off = angle_between(*yaw, target_yaw);
        dist = vec_distance(pp, &target_pos);
        if (level_custom_gravity != 0 || hero.x368 != 0 || gravity_cylinder_mode != 0) {
            if (dist < 2.5f) {
                f32 d0;
                vec_sub_ab(&ray_from, target + 0x10, hero.x25C0 + 0x10);
                d0 = vec3_dot(&ray_from, hero.x25C0 + 0xE0);
                if (__builtin_fabsf(d0) < 2.0f) {
                    vec_scale(&w, hero.x25C0 + 0xE0, d0);
                    vec_sub_ab(&ray_from, &ray_from, &w);
                    f = vec3_dot(&ray_from, hero.x25C0 + 0xC0);
                    {
                        f32 d1 = vec_length(&ray_from);
                        if (d1 != 0.0f && 1.5707964f - fast_asin(f / d1) < 1.0471976f) {
                            visible = 1;
                        }
                    }
                }
            }
        } else if (dist < 2.5f) {
            u8 *c = hero.x25C0;
            angle = fast_atan2(*(f32 *)(target + 0x10) - hero.x80, *(f32 *)(target + 0x14) - hero.x84);
            if (angle_between(*(f32 *)(c + 0xF8), angle) < 1.0471976f && __builtin_fabsf(pp->z - target_pos.z) < 2.0f) {
                visible = 1;
            }
        }
        if (visible != 0 && coll_line(pp, &target_pos, 6, hero.x25C0, 0) == 0) {
            best = target;
            *pitch = -target_pitch;
            *yaw = target_yaw;
            break;
        }
        if (best_dist < dist && target != *(u8 **)(pvars + 0x10)) {
            continue;
        }
        if (aim_cone_search_range < dist) {
            continue;
        }
        dir_from_angles(&o, dist, *yaw, *pitch + hero.x344 * 0.5f);
        vec_add_ab(&o, &o, pp);
        angle = fast_asin(vec_distance(&o, &target_pos) / (dist + dist));
        angle = angle + angle;
        if (aim_cone_search_angle * 0.017453292f < angle) {
            record = moby_damage_record(target);
            if (record != 0) {
                f = (f32)record[0xA];
                f = f * 0.125f;
                g = fast_asin(f / dist);
                if (f < dist) {
                    angle = angle - g;
                    if (angle < 0.0f) {
                        angle = 0.0f;
                    }
                }
            }
        }
        if (angle < aim_cone_search_angle * 0.017453292f) {
            visible = 1;
            ray_from = *pp;
            for (tries = 0; coll_line(&ray_from, &target_pos, 6, shooter, 0) != 0; ) {
                if (++tries >= 7) {
                    break;
                }
                record = coll_hit_moby[0];
                if (record != 0) {
                    if (*(s16 *)(record + 0xAA) == 0x1BC3 || *(s16 *)(record + 0xAA) == 0x189B || *(s16 *)(record + 0xAA) == 0x1D3E) {
                        hidden[hidden_count++] = record;
                        *(s32 *)(record + 0x98) = 0;
                        if (hidden_count >= 0x80) {
                            break;
                        }
                        ray_from = *z;
                        continue;
                    }
                    if (record == target) {
                        break;
                    }
                }
                visible = 0;
                break;
            }
            if (visible != 0) {
                *pitch = -target_pitch;
                best_dist = dist;
                if (yaw_off < 0.17453292f) {
                    *yaw = target_yaw;
                }
                best = target;
                /* The previous target is taken at once; this return skips restoring the
                   collision of the mobys in the hidden list. */
                if (target == *(u8 **)(pvars + 0x10)) {
                    return best;
                }
            }
        }
    }
    {
        s32 k;
        for (k = 0; k < hidden_count; k++) {
            *(s32 *)(hidden[k] + 0x98) = *(s32 *)(*(u8 **)(hidden[k] + 0x24) + 0x10);
        }
    }
    return best;
}
/* localdecomp:end func_L29_003882C0 */
