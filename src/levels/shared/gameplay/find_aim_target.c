#include "common.h"
#include "structs/enemy.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_09.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/shared_gameplay_records.h"
#include "structs/moby.h"

/* localdecomp:start func_L09_003861F8 */
#include "vu0.h"




extern struct Hero hero;
extern struct Moby *aim_target_list_tyhrranosis[];
extern struct Moby *coll_hit_moby __attribute__((section(".data")));
extern vu0_v4 coll_hit_point_tyhrranosis;
extern s32 level_custom_gravity;
__asm__(".extern D_L09_001D673C, 16");
extern s32 gravity_cylinder_mode;
__asm__(".extern D_L09_001D6740, 4");
extern f32 aim_max_distance;
__asm__(".extern D_L09_001DDD24, 4");
extern f32 aim_cone_degrees_tyhrranosis;
__asm__(".extern D_L09_001DDD20, 4");

extern s32 coll_line(void *, void *, s32, void *, s32);
extern struct DamageRecord *moby_damage_record(void *);
extern void dir_from_angles(void *, f32, f32, f32);
extern void vec_scale(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern f32 vec_length(void *);
extern f32 fast_asin(f32);
extern f32 fast_atan2(f32, f32);
extern f32 vec_distance_xy(void *, void *);
extern f32 angle_between(f32, f32);
extern f32 vec_distance(void *, void *);

/* The start of a gun's pvars. */
struct AimTargetGunVars {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ struct Moby *target;     /* what it aimed at before */
};

/* Picks a target to aim at from the level's target list: anything close in front of the hero,
   else the nearest visible one within a cone around the current aim, favoring the previous
   target. Returns it or 0, and writes the aim angles toward it. */
struct Moby *find_aim_target(struct Moby *self, vu0_v4 origin, f32 *aim_yaw, f32 *aim_pitch) {
    vu0_v4 a;
    vu0_v4 b;
    struct Moby *see_through[128];
    vu0_v4 target_point;
    vu0_v4 temp;
    vu0_v4 v;
    vu0_v4 t260;
    struct Moby *candidate;
    struct AimTargetGunVars *gun_pvars;
    struct Moby *best;
    struct Moby *blocker;
    struct DamageRecord *damage_record;
    s32 see_through_count;
    s32 i;
    s32 j;
    s32 k;
    s32 accept;
    f32 best_distance;
    f32 yaw, pitch, yaw_change, distance, angle_off, r, d, c;

    best_distance = aim_max_distance;
    gun_pvars = self->pvar;
    best = 0;
    vec_scale(&a, &hero.body_moby->matrix[2], 0.5f);
    vec_add_ba(&b, &hero.body_moby->position, &a);
    if (coll_line(&b, &origin, 6, hero.body_moby, 0) != 0) {
        origin = coll_hit_point_tyhrranosis;
        return 0;
    }
    see_through_count = 0;
    for (i = 0; (candidate = aim_target_list_tyhrranosis[i]) != 0; i++) {
        vu0_v4 *hitPos = &coll_hit_point_tyhrranosis;

        if (candidate->state == 0xFE) continue;
        if (candidate->state == 0xFD) continue;
        if (candidate->oclass == 0x1BC3 || candidate->oclass == 0x189B || candidate->oclass == 0x1D3E || candidate->oclass == 0x1A90) continue;
        target_point = candidate->position;
        damage_record = moby_damage_record(candidate);
        if (damage_record == 0 || damage_record->life_state == 3) continue;
        vec_scale(&temp, &candidate->matrix[2], damage_record->aim_height);
        vec_add_ab(&target_point, &target_point, &temp);
        if (candidate == 0 || candidate->pclass == 0 || candidate->pclass->kind != 5) continue;
        accept = 0;
        yaw = fast_atan2(target_point.x - origin.x, target_point.y - origin.y);
        pitch = fast_atan2(vec_distance_xy(&origin, &target_point), target_point.z - origin.z);
        yaw_change = angle_between(*aim_yaw, yaw);
        distance = vec_distance(&origin, &target_point);
        if (level_custom_gravity != 0 || hero.gravity_boots_on != 0 || gravity_cylinder_mode != 0) {
            if (distance < 2.5f) {
                vec_sub_ab(&v, &candidate->position, &hero.body_moby->position);
                d = vec3_dot(&v, &hero.body_moby->matrix[2]);
                if (fabs_asm(d) < 2.0f) {
                    vec_scale(&t260, &hero.body_moby->matrix[2], d);
                    vec_sub_ab(&v, &v, &t260);
                    c = vec3_dot(&v, &hero.body_moby->matrix[0]);
                    r = vec_length(&v);
                    if (r != 0.0f) {
                        if (1.5707964f - fast_asin(c / r) < DEG_TO_RAD(60.0f)) accept = 1;
                    }
                }
            }
        } else {
            if (distance < 2.5f) {
                if (angle_between(hero.body_moby->rotation.z,
                                  fast_atan2(candidate->position.x - hero.pos.x, candidate->position.y - hero.pos.y)) < DEG_TO_RAD(60.0f)) {
                    if (fabs_asm(origin.z - target_point.z) < 2.0f) accept = 1;
                }
            }
        }
        if (accept) {
            if (coll_line(&origin, &target_point, 6, hero.body_moby, 0) == 0) {
                best = candidate;
                *aim_pitch = -pitch;
                *aim_yaw = yaw;
                break;
            }
        }
        if (best_distance < distance && candidate != gun_pvars->target) continue;
        if (aim_max_distance < distance) continue;
        dir_from_angles(&temp, distance, *aim_yaw, *aim_pitch + hero.ground_pitch * 0.5f);
        vec_add_ab(&temp, &temp, &origin);
        angle_off = fast_asin(vec_distance(&temp, &target_point) / (distance + distance));
        angle_off = angle_off + angle_off;
        if (aim_cone_degrees_tyhrranosis * DEG_TO_RAD(1.0f) < angle_off) {
            damage_record = moby_damage_record(candidate);
            if (damage_record != 0) {
                f32 rad = (f32)damage_record->radius * 0.125f;
                f32 t = fast_asin(rad / distance);
                if (rad < distance) {
                    angle_off -= t;
                    if (angle_off < 0.0f) angle_off = 0.0f;
                }
            }
        }
        if (angle_off < aim_cone_degrees_tyhrranosis * DEG_TO_RAD(1.0f)) {
            accept = 1;
            v = origin;
            j = 0;
            while (coll_line(&v, &target_point, 6, self, 0) != 0 && ++j < 7) {
                blocker = coll_hit_moby;
                if (blocker != 0) {
                    if (blocker->oclass == 0x1BC3 || blocker->oclass == 0x189B || blocker->oclass == 0x1D3E) {
                        see_through[see_through_count++] = blocker;
                        blocker->collision = 0;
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
                if (yaw_change < DEG_TO_RAD(10.0f)) *aim_yaw = yaw;
                best = candidate;
                if (candidate == gun_pvars->target) return best;
            }
        }
    }
    /* Restores the collision of the mobys that were switched off so the line test could see past
       them. */
    for (k = 0; k < see_through_count; k++) {
        see_through[k]->collision = see_through[k]->pclass->collision;
    }
    return best;
}
/* localdecomp:end func_L09_003861F8 */
