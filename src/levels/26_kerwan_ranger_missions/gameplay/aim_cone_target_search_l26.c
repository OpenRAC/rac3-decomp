#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_26.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_26.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L26_003877A8 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3877A8;
__asm__(".extern D_L26_001DDC00, 4");
__asm__(".extern D_L26_001DDC04, 4");
__asm__(".extern D_L26_001D6790, 4");
extern f32 aim_cone_search_angle;
extern f32 aim_cone_search_range;
extern s32 gravity_cylinder_mode;
extern s32 level_custom_gravity;
extern V4_3877A8 coll_hit_point_l26;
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
} AimHeroViewL26;
extern AimHeroViewL26 hero;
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

/* Picks the moby to aim at from a point: a targetable one (class category 5) either right in
   front of the hero within 2.5 units, or else the nearest within range and within a cone around
   the given yaw and pitch, with a clear line. Writes the pitch, and the yaw when close to it,
   and returns the moby, or 0 (moving the start point to the obstruction if the line from the
   hero's body to it is blocked). */
u8 *aim_cone_target_search_l26(u8 *shooter, V4_3877A8 *from, f32 *yaw, f32 *pitch) {
    V4_3877A8 pos;
    V4_3877A8 *pp = &pos;
    V4_3877A8 dir;
    V4_3877A8 eye;
    u8 *skipped[128];
    V4_3877A8 target_pos;
    V4_3877A8 o;
    V4_3877A8 u;
    V4_3877A8 w;
    u8 *pvars;
    u8 *target;
    u8 *moby;
    u8 *info;
    s32 i;
    s32 n;
    s32 skipped_count;
    s32 state;
    s32 ok;
    f32 best_dist;
    f32 target_yaw;
    f32 target_pitch;
    f32 yaw_offset;
    f32 dist;
    f32 f;
    f32 a;
    f32 g;

    best_dist = aim_cone_search_range;
    *pp = *from;
    pvars = *(u8 **)(shooter + 0x68);
    target = 0;
    vec_scale(&dir, hero.x25C0 + 0xE0, 0.5f);
    vec_add_ba(&eye, hero.x25C0 + 0x10, &dir);
    if (coll_line(&eye, pp, 6, hero.x25C0, 0) != 0) {
        *pp = coll_hit_point_l26;
        return 0;
    }
    skipped_count = 0;
    for (i = 0; (moby = aim_search_mobys[i]) != 0; i++) {
        V4_3877A8 *z = &coll_hit_point_l26;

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
        target_pos = *(V4_3877A8 *)(moby + 0x10);
        info = moby_damage_record(moby);
        if (info == 0 || info[0xE] == 3) {
            continue;
        }
        vec_scale(&o, moby + 0xE0, *(f32 *)(info + 0x10));
        vec_add_ab(&target_pos, &target_pos, &o);
        if (moby == 0 || *(u8 **)(moby + 0x24) == 0 || (*(u8 **)(moby + 0x24))[0x46] != 5) {
            continue;
        }
        ok = 0;
        target_yaw = fast_atan2(target_pos.x - pp->x, target_pos.y - pp->y);
        target_pitch = fast_atan2(vec_distance_xy(pp, &target_pos), target_pos.z - pp->z);
        yaw_offset = angle_between(*yaw, target_yaw);
        dist = vec_distance(pp, &target_pos);
        if (level_custom_gravity != 0 || hero.x368 != 0 || gravity_cylinder_mode != 0) {
            if (dist < 2.5f) {
                f32 d0;
                vec_sub_ab(&u, moby + 0x10, hero.x25C0 + 0x10);
                d0 = vec3_dot(&u, hero.x25C0 + 0xE0);
                if (__builtin_fabsf(d0) < 2.0f) {
                    vec_scale(&w, hero.x25C0 + 0xE0, d0);
                    vec_sub_ab(&u, &u, &w);
                    f = vec3_dot(&u, hero.x25C0 + 0xC0);
                    {
                        f32 d1 = vec_length(&u);
                        if (d1 != 0.0f && 1.5707964f - fast_asin(f / d1) < 1.0471976f) {
                            ok = 1;
                        }
                    }
                }
            }
        } else if (dist < 2.5f) {
            u8 *c = hero.x25C0;
            a = fast_atan2(*(f32 *)(moby + 0x10) - hero.x80, *(f32 *)(moby + 0x14) - hero.x84);
            if (angle_between(*(f32 *)(c + 0xF8), a) < 1.0471976f && __builtin_fabsf(pp->z - target_pos.z) < 2.0f) {
                ok = 1;
            }
        }
        if (ok != 0 && coll_line(pp, &target_pos, 6, hero.x25C0, 0) == 0) {
            target = moby;
            *pitch = -target_pitch;
            *yaw = target_yaw;
            break;
        }
        if (best_dist < dist && moby != *(u8 **)(pvars + 0x10)) {
            continue;
        }
        if (aim_cone_search_range < dist) {
            continue;
        }
        dir_from_angles(&o, dist, *yaw, *pitch + hero.x344 * 0.5f);
        vec_add_ab(&o, &o, pp);
        a = fast_asin(vec_distance(&o, &target_pos) / (dist + dist));
        a = a + a;
        if (aim_cone_search_angle * 0.017453292f < a) {
            info = moby_damage_record(moby);
            if (info != 0) {
                f = (f32)info[0xA];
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
        if (a < aim_cone_search_angle * 0.017453292f) {
            ok = 1;
            u = *pp;
            for (n = 0; coll_line(&u, &target_pos, 6, shooter, 0) != 0; ) {
                if (++n >= 7) {
                    break;
                }
                info = coll_hit_moby[0];
                if (info != 0) {
                    if (*(s16 *)(info + 0xAA) == 0x1BC3 || *(s16 *)(info + 0xAA) == 0x189B || *(s16 *)(info + 0xAA) == 0x1D3E) {
                        skipped[skipped_count++] = info;
                        *(s32 *)(info + 0x98) = 0;
                        if (skipped_count >= 0x80) {
                            break;
                        }
                        u = *z;
                        continue;
                    }
                    if (info == moby) {
                        break;
                    }
                }
                ok = 0;
                break;
            }
            if (ok != 0) {
                *pitch = -target_pitch;
                best_dist = dist;
                if (yaw_offset < 0.17453292f) {
                    *yaw = target_yaw;
                }
                target = moby;
                if (moby == *(u8 **)(pvars + 0x10)) {
                    return target;
                }
            }
        }
    }
    {
        s32 k;
        for (k = 0; k < skipped_count; k++) {
            *(s32 *)(skipped[k] + 0x98) = *(s32 *)(*(u8 **)(skipped[k] + 0x24) + 0x10);
        }
    }
    return target;
}
/* localdecomp:end func_L26_003877A8 */
