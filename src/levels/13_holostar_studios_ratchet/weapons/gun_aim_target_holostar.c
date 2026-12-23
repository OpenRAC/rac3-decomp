#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_13.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_13.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L13_00379178 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_379178;
__asm__(".extern D_L13_001DDA80, 4");
__asm__(".extern D_L13_001DDA84, 4");
__asm__(".extern D_L13_001D6740, 4");
extern f32 aim_assist_cone_degrees;
extern f32 aim_assist_max_distance;
extern s32 gravity_cylinder_mode;
extern s32 level_custom_gravity;
extern V4_379178 coll_hit_point_holostar_ratchet;
extern u8 *coll_hit_moby[];
extern u8 *aim_target_mobys_holostar[];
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
} AimHeroView;
extern AimHeroView hero;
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

/* Aim assist: picks a target near the aim line or close in front of the hero, keeping the
   previous one where it can, writes the aim yaw and pitch to it and returns it, or 0. Returns 0
   at once when the line from the hero to the aim origin is blocked. */
u8 *gun_aim_target_holostar(u8 *weapon, V4_379178 *origin, f32 *yaw, f32 *pitch) {
    V4_379178 pos;
    V4_379178 *pp = &pos;
    V4_379178 dir;
    V4_379178 eye;
    u8 *passed_blockers[128];
    V4_379178 target_point;
    V4_379178 offset;
    V4_379178 u;
    V4_379178 w;
    u8 *vars;
    u8 *best;
    u8 *candidate;
    u8 *record;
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

    best_distance = aim_assist_max_distance;
    *pp = *origin;
    vars = *(u8 **)(weapon + 0x68);
    best = 0;
    vec_scale(&dir, hero.x25C0 + 0xE0, 0.5f);
    vec_add_ba(&eye, hero.x25C0 + 0x10, &dir);
    if (coll_line(&eye, pp, 6, hero.x25C0, 0) != 0) {
        *pp = coll_hit_point_holostar_ratchet;
        return 0;
    }
    blocker_count = 0;
    for (i = 0; (candidate = aim_target_mobys_holostar[i]) != 0; i++) {
        V4_379178 *z = &coll_hit_point_holostar_ratchet;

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
        target_point = *(V4_379178 *)(candidate + 0x10);
        record = moby_damage_record(candidate);
        if (record == 0 || record[0xE] == 3) {
            continue;
        }
        vec_scale(&offset, candidate + 0xE0, *(f32 *)(record + 0x10));
        vec_add_ab(&target_point, &target_point, &offset);
        if (candidate == 0 || *(u8 **)(candidate + 0x24) == 0 || (*(u8 **)(candidate + 0x24))[0x46] != 5) {
            continue;
        }
        ok = 0;
        target_yaw = fast_atan2(target_point.x - pp->x, target_point.y - pp->y);
        target_pitch = fast_atan2(vec_distance_xy(pp, &target_point), target_point.z - pp->z);
        yaw_error = angle_between(*yaw, target_yaw);
        dist = vec_distance(pp, &target_point);
        if (level_custom_gravity != 0 || hero.x368 != 0 || gravity_cylinder_mode != 0) {
            if (dist < 2.5f) {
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
                            ok = 1;
                        }
                    }
                }
            }
        } else if (dist < 2.5f) {
            u8 *c = hero.x25C0;
            a = fast_atan2(*(f32 *)(candidate + 0x10) - hero.x80, *(f32 *)(candidate + 0x14) - hero.x84);
            if (angle_between(*(f32 *)(c + 0xF8), a) < 1.0471976f && __builtin_fabsf(pp->z - target_point.z) < 2.0f) {
                ok = 1;
            }
        }
        if (ok != 0 && coll_line(pp, &target_point, 6, hero.x25C0, 0) == 0) {
            best = candidate;
            *pitch = -target_pitch;
            *yaw = target_yaw;
            break;
        }
        if (best_distance < dist && candidate != *(u8 **)(vars + 0x10)) {
            continue;
        }
        if (aim_assist_max_distance < dist) {
            continue;
        }
        dir_from_angles(&offset, dist, *yaw, *pitch + hero.x344 * 0.5f);
        vec_add_ab(&offset, &offset, pp);
        a = fast_asin(vec_distance(&offset, &target_point) / (dist + dist));
        a = a + a;
        if (aim_assist_cone_degrees * 0.017453292f < a) {
            record = moby_damage_record(candidate);
            if (record != 0) {
                f = (f32)record[0xA];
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
        if (a < aim_assist_cone_degrees * 0.017453292f) {
            ok = 1;
            u = *pp;
            for (hits = 0; coll_line(&u, &target_point, 6, weapon, 0) != 0; ) {
                if (++hits >= 7) {
                    break;
                }
                record = coll_hit_moby[0];
                if (record != 0) {
                    if (*(s16 *)(record + 0xAA) == 0x1BC3 || *(s16 *)(record + 0xAA) == 0x189B || *(s16 *)(record + 0xAA) == 0x1D3E) {
                        passed_blockers[blocker_count++] = record;
                        *(s32 *)(record + 0x98) = 0;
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
                if (yaw_error < 0.17453292f) {
                    *yaw = target_yaw;
                }
                best = candidate;
                if (candidate == *(u8 **)(vars + 0x10)) {
                    return best;
                }
            }
        }
    }
    {
        s32 k;
        for (k = 0; k < blocker_count; k++) {
            *(s32 *)(passed_blockers[k] + 0x98) = *(s32 *)(*(u8 **)(passed_blockers[k] + 0x24) + 0x10);
        }
    }
    return best;
}
/* localdecomp:end func_L13_00379178 */
