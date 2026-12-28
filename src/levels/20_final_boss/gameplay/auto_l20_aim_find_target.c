#include "common.h"
#include "structs/enemy.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_20.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/level_35.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L20_00388080 */
#include "vu0.h"


__asm__(".extern D_L20_001DDAC4, 4");
__asm__(".extern D_L20_001DDAC0, 4");
extern struct Hero hero;
extern f32 auto_aim_max_distance;
extern f32 auto_aim_cone_degrees;
extern s32 D_L20_001D673C;
extern s32 D_L20_001D6740;
extern struct Moby *auto_aim_candidate_mobys[];
extern struct Moby *final_boss_coll_hit_moby[];
extern vu0_v4 final_boss_coll_hit_point[];
extern void vec_scale(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern struct DamageRecord *moby_damage_record(void *);
extern f32 fast_atan2(f32, f32);
extern f32 vec_distance_xy(void *, void *);
extern f32 angle_between(f32, f32);
extern f32 vec_distance(void *, void *);
extern f32 vec3_dot(void *, void *);
extern f32 vec_length(void *);
extern f32 fast_asin(f32);
extern void dir_from_angles(void *, f32, f32, f32);

/* from its matched twin `aim_l35_cone_target_search` (level 35) */
/* Picks an auto-aim target as seen from origin, updates yaw and pitch toward it and returns it,
   or 0. An enemy within 2.5 units in front of the hero wins at once if it is in line of sight;
   otherwise the nearest visible one in range and inside the aim cone is taken, and the current
   target (pvar +0x10) is preferred. Returns 0 at once if a wall separates the hero from origin. */
struct Moby *auto_l20_aim_find_target(struct Moby *moby, vu0_v4 *origin, f32 *yaw, f32 *pitch) {
    vu0_v4 pos;
    vu0_v4 eye_offset;
    vu0_v4 hero_eye;
    struct Moby *see_through[0x80];
    vu0_v4 target_pos;
    vu0_v4 aim_point;
    vu0_v4 delta;
    vu0_v4 vertical_part;
    f32 best_distance;
    void *pvars;
    struct Moby *found;
    struct Moby *candidate;
    struct Moby *blocker;
    struct DamageRecord *record;
    s32 see_through_count;
    s32 i;
    s32 j;
    s32 k;
    s32 usable;
    f32 target_yaw;
    f32 target_pitch;
    f32 yaw_diff;
    f32 distance;
    f32 height_diff;
    f32 len;
    f32 aim_angle;
    f32 w;
    f32 radius_angle;
    vu0_v4 *origin_copy;
    struct Hero *h1;
    struct Hero *h2;
    struct Hero *h3;
    struct Hero *h4;
    struct Hero *h5;

    origin_copy = &pos;
    h1 = &hero;
    *origin_copy = *origin;
    best_distance = auto_aim_max_distance;
    pvars = moby->pvar;
    found = 0;
    vec_scale(&eye_offset, &h1->body_moby->matrix[2], 0.5f);
    vec_add_ba(&hero_eye, &h1->body_moby->position, &eye_offset);
    if (coll_line(&hero_eye, origin_copy, 6, h1->body_moby, 0) != 0) {
        *origin_copy = final_boss_coll_hit_point[0];
        return 0;
    }
    see_through_count = 0;
    for (i = 0; (candidate = auto_aim_candidate_mobys[i]) != 0; i++) {
        vu0_v4 *hit = final_boss_coll_hit_point;

        if (candidate->state == 0xFE) {
            continue;
        }
        if (candidate->state == 0xFD) {
            continue;
        }
        if (candidate->oclass == 0x1BC3 || candidate->oclass == 0x189B || candidate->oclass == 0x1D3E || candidate->oclass == 0x1A90) {
            continue;
        }
        target_pos = candidate->position;
        record = moby_damage_record(candidate);
        if (record == 0 || record->life_state == 3) {
            continue;
        }
        vec_scale(&aim_point, &candidate->matrix[2], record->aim_height);
        vec_add_ab(&target_pos, &target_pos, &aim_point);
        if (candidate == 0 || candidate->pclass == 0 || ((AutoAimMobyClass *)candidate->pclass)->unk_46 != 5) {
            continue;
        }
        usable = 0;
        target_yaw = fast_atan2(target_pos.x - origin_copy->x, target_pos.y - origin_copy->y);
        target_pitch = fast_atan2(vec_distance_xy(origin_copy, &target_pos), target_pos.z - origin_copy->z);
        yaw_diff = angle_between(*yaw, target_yaw);
        distance = vec_distance(origin_copy, &target_pos);
        if (D_L20_001D673C != 0 || (h2 = &hero, h2->gravity_boots_on != 0) || D_L20_001D6740 != 0) {
            if (distance < 2.5f) {
                h3 = &hero;
                vec_sub_ab(&delta, &candidate->position, &h3->body_moby->position);
                height_diff = vec3_dot(&delta, &h3->body_moby->matrix[2]);
                if (__builtin_fabsf(height_diff) < 2.0f) {
                    vec_scale(&vertical_part, &h3->body_moby->matrix[2], height_diff);
                    vec_sub_ab(&delta, &delta, &vertical_part);
                    w = vec3_dot(&delta, &h3->body_moby->matrix[0]);
                    len = vec_length(&delta);
                    if (len != 0.0f) {
                        if (1.5707964f - fast_asin(w / len) < DEG_TO_RAD(60.0f)) {
                            usable = 1;
                        }
                    }
                }
            }
        } else {
            if (distance < 2.5f) {
                if (angle_between(h2->body_moby->rotation.z,
                                  fast_atan2(candidate->position.x - h2->pos.x,
                                                candidate->position.y - h2->pos.y)) < DEG_TO_RAD(60.0f)) {
                    if (__builtin_fabsf(origin_copy->z - target_pos.z) < 2.0f) {
                        usable = 1;
                    }
                }
            }
        }
        if (usable != 0 && (h4 = &hero, coll_line(origin_copy, &target_pos, 6, h4->body_moby, 0) == 0)) {
            *pitch = -target_pitch;
            found = candidate;
            *yaw = target_yaw;
            break;
        }
        if (best_distance < distance && candidate != ((struct Moby **)pvars)[4]) {
            continue;
        }
        if (auto_aim_max_distance < distance) {
            continue;
        }
        h5 = &hero;
        dir_from_angles(&aim_point, distance, *yaw, *pitch + h5->ground_pitch * 0.5f);
        vec_add_ab(&aim_point, &aim_point, origin_copy);
        aim_angle = fast_asin(vec_distance(&aim_point, &target_pos) / (distance + distance));
        aim_angle = aim_angle + aim_angle;
        if (auto_aim_cone_degrees * DEG_TO_RAD(1.0f) < aim_angle) {
            record = moby_damage_record(candidate);
            if (record != 0) {
                w = record->radius;
                w *= 0.125f;
                radius_angle = fast_asin(w / distance);
                if (w < distance) {
                    aim_angle -= radius_angle;
                    if (aim_angle < 0.0f) {
                        aim_angle = 0.0f;
                    }
                }
            }
        }
        if (aim_angle < auto_aim_cone_degrees * DEG_TO_RAD(1.0f)) {
            usable = 1;
            delta = *origin_copy;
            j = 0;
            while (coll_line(&delta, &target_pos, 6, moby, 0) != 0 && ++j < 7) {
                blocker = final_boss_coll_hit_moby[0];
                if (blocker != 0) {
                    if (blocker->oclass == 0x1BC3 || blocker->oclass == 0x189B || blocker->oclass == 0x1D3E) {
                        see_through[see_through_count++] = blocker;
                        blocker->collision = 0;
                        if (see_through_count >= 0x80) {
                            break;
                        }
                        delta = *hit;
                        continue;
                    }
                    if (blocker == candidate) {
                        break;
                    }
                }
                usable = 0;
                break;
            }
            if (usable != 0) {
                *pitch = -target_pitch;
                best_distance = distance;
                if (yaw_diff < DEG_TO_RAD(10.0f)) {
                    *yaw = target_yaw;
                }
                found = candidate;
                if (candidate == ((struct Moby **)pvars)[4]) {
                    return found;
                }
            }
        }
    }
    /* Give back the collision taken from see-through mobys; the early return for the current
       target skips this. */
    for (k = 0; k < see_through_count; k++) {
        see_through[k]->collision = ((AutoAimMobyClass *)see_through[k]->pclass)->collision;
    }
    return found;
}
/* localdecomp:end func_L20_00388080 */
