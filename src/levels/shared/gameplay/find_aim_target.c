#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_09.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l09_001d6740.h"

/* localdecomp:start func_L09_003861F8 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003861F8;

typedef struct AimTargetMoby {
    u8 pad0[0x10];
    V4_003861F8 pos;            /* 0x10 */
    u8 f20;                     /* 0x20 */
    u8 pad21[3];
    u8 *f24;                    /* 0x24 */
    u8 pad28[0x98 - 0x28];
    s32 f98;                    /* 0x98 */
    u8 pad9C[0xAA - 0x9C];
    s16 fAA;                    /* 0xAA */
    u8 padAC[0xC0 - 0xAC];
    V4_003861F8 fC0;            /* 0xC0 */
    u8 padD0[0x10];
    V4_003861F8 fE0;            /* 0xE0 */
    u8 padF0[8];
    f32 fF8;                    /* 0xF8 */
} AimTargetMoby;

typedef struct {
    u8 pad0[0x80];
    f32 f80;                    /* 0x80 */
    f32 f84;                    /* 0x84 */
    u8 pad88[0x344 - 0x88];
    f32 f344;                   /* 0x344 */
    u8 pad348[0x368 - 0x348];
    s16 f368;                   /* 0x368 */
    u8 pad36A[0x25C0 - 0x36A];
    AimTargetMoby *f25C0;          /* 0x25C0 */
} AimHeroView;

extern AimHeroView hero;
extern AimTargetMoby *aim_target_list_tyhrranosis[];
extern AimTargetMoby *coll_hit_moby __attribute__((section(".data")));
extern V4_003861F8 coll_hit_point_tyhrranosis;
extern s32 level_custom_gravity;
__asm__(".extern D_L09_001D673C, 16");
extern s32 gravity_cylinder_mode;
__asm__(".extern D_L09_001D6740, 4");
extern f32 aim_max_distance;
__asm__(".extern D_L09_001DDD24, 4");
extern f32 aim_cone_degrees_tyhrranosis;
__asm__(".extern D_L09_001DDD20, 4");

extern s32 coll_line(void *, void *, s32, void *, s32);
extern u8 *moby_damage_record(void *);
extern void dir_from_angles(void *, f32, f32, f32);
extern void vec_scale(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern f32 vec_length(void *);
extern f32 fast_asin(f32);
extern f32 fast_atan2(f32, f32);
extern f32 vec_distance_xy(void *, void *);
extern f32 angle_between(f32, f32);
extern f32 vec_distance(void *, void *);

/* Picks a target to aim at from the level's target list: anything close in front of the hero,
   else the nearest visible one within a cone around the current aim, favoring the previous
   target. Returns it or 0, and writes the aim angles toward it. */
AimTargetMoby *find_aim_target(AimTargetMoby *self, V4_003861F8 origin, f32 *aim_yaw, f32 *aim_pitch) {
    V4_003861F8 a;
    V4_003861F8 b;
    AimTargetMoby *see_through[128];
    V4_003861F8 target_point;
    V4_003861F8 temp;
    V4_003861F8 v;
    V4_003861F8 t260;
    AimTargetMoby *candidate;
    AimTargetMoby *gun_pvars;
    AimTargetMoby *best;
    AimTargetMoby *blocker;
    u8 *damage_record;
    s32 see_through_count;
    s32 i;
    s32 j;
    s32 k;
    s32 accept;
    f32 best_distance;
    f32 yaw, pitch, yaw_change, distance, angle_off, r, d, c;

    best_distance = aim_max_distance;
    gun_pvars = *(AimTargetMoby **)((u8 *)self + 0x68);
    best = 0;
    vec_scale(&a, &hero.f25C0->fE0, 0.5f);
    vec_add_ba(&b, &hero.f25C0->pos, &a);
    if (coll_line(&b, &origin, 6, hero.f25C0, 0) != 0) {
        origin = coll_hit_point_tyhrranosis;
        return 0;
    }
    see_through_count = 0;
    for (i = 0; (candidate = aim_target_list_tyhrranosis[i]) != 0; i++) {
        V4_003861F8 *hitPos = &coll_hit_point_tyhrranosis;

        if (candidate->f20 == 0xFE) continue;
        if (candidate->f20 == 0xFD) continue;
        if (candidate->fAA == 0x1BC3 || candidate->fAA == 0x189B || candidate->fAA == 0x1D3E || candidate->fAA == 0x1A90) continue;
        target_point = candidate->pos;
        damage_record = moby_damage_record(candidate);
        if (damage_record == 0 || damage_record[0xE] == 3) continue;
        vec_scale(&temp, &candidate->fE0, *(f32 *)(damage_record + 0x10));
        vec_add_ab(&target_point, &target_point, &temp);
        if (candidate == 0 || candidate->f24 == 0 || candidate->f24[0x46] != 5) continue;
        accept = 0;
        yaw = fast_atan2(target_point.x - origin.x, target_point.y - origin.y);
        pitch = fast_atan2(vec_distance_xy(&origin, &target_point), target_point.z - origin.z);
        yaw_change = angle_between(*aim_yaw, yaw);
        distance = vec_distance(&origin, &target_point);
        if (level_custom_gravity != 0 || hero.f368 != 0 || gravity_cylinder_mode != 0) {
            if (distance < 2.5f) {
                vec_sub_ab(&v, &candidate->pos, &hero.f25C0->pos);
                d = vec3_dot(&v, &hero.f25C0->fE0);
                if (fabs_asm(d) < 2.0f) {
                    vec_scale(&t260, &hero.f25C0->fE0, d);
                    vec_sub_ab(&v, &v, &t260);
                    c = vec3_dot(&v, &hero.f25C0->fC0);
                    r = vec_length(&v);
                    if (r != 0.0f) {
                        if (1.5707964f - fast_asin(c / r) < 1.0471976f) accept = 1;
                    }
                }
            }
        } else {
            if (distance < 2.5f) {
                if (angle_between(hero.f25C0->fF8,
                                  fast_atan2(candidate->pos.x - hero.f80, candidate->pos.y - hero.f84)) < 1.0471976f) {
                    if (fabs_asm(origin.z - target_point.z) < 2.0f) accept = 1;
                }
            }
        }
        if (accept) {
            if (coll_line(&origin, &target_point, 6, hero.f25C0, 0) == 0) {
                best = candidate;
                *aim_pitch = -pitch;
                *aim_yaw = yaw;
                break;
            }
        }
        if (best_distance < distance && candidate != *(AimTargetMoby **)((u8 *)gun_pvars + 0x10)) continue;
        if (aim_max_distance < distance) continue;
        dir_from_angles(&temp, distance, *aim_yaw, *aim_pitch + hero.f344 * 0.5f);
        vec_add_ab(&temp, &temp, &origin);
        angle_off = fast_asin(vec_distance(&temp, &target_point) / (distance + distance));
        angle_off = angle_off + angle_off;
        if (aim_cone_degrees_tyhrranosis * 0.017453292f < angle_off) {
            damage_record = moby_damage_record(candidate);
            if (damage_record != 0) {
                f32 rad = (f32)damage_record[0xA] * 0.125f;
                f32 t = fast_asin(rad / distance);
                if (rad < distance) {
                    angle_off -= t;
                    if (angle_off < 0.0f) angle_off = 0.0f;
                }
            }
        }
        if (!(angle_off < aim_cone_degrees_tyhrranosis * 0.017453292f)) continue;
        accept = 1;
        v = origin;
        j = 0;
        while (coll_line(&v, &target_point, 6, self, 0) != 0 && ++j < 7) {
            blocker = coll_hit_moby;
            if (blocker != 0) {
                if (blocker->fAA == 0x1BC3 || blocker->fAA == 0x189B || blocker->fAA == 0x1D3E) {
                    see_through[see_through_count++] = blocker;
                    blocker->f98 = 0;
                    if (see_through_count >= 0x80) break;
                    v = *hitPos;
                    continue;
                }
                if (blocker == candidate) break;
            }
            accept = 0;
            break;
        }
        if (accept) {
            *aim_pitch = -pitch;
            best_distance = distance;
            if (yaw_change < 0.17453292f) *aim_yaw = yaw;
            best = candidate;
            if (candidate == *(AimTargetMoby **)((u8 *)gun_pvars + 0x10)) return best;
        }
    }
    /* Restores the collision of the mobys that were switched off so the line test could see past
       them. */
    for (k = 0; k < see_through_count; k++) {
        see_through[k]->f98 = *(s32 *)(see_through[k]->f24 + 0x10);
    }
    return best;
}
/* localdecomp:end func_L09_003861F8 */
