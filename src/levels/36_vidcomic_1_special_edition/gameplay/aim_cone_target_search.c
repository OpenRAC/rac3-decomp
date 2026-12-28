#include "common.h"
#include "structs/enemy.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_36.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_28.h"
#include "names/levels/level_36.h"
#include "structs/hero.h"
#include "structs/moby.h"

/* localdecomp:start func_L36_00384358 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x10];
    void *coll;
    u8 pad14[0x46 - 0x14];
    u8 category;
} AimMobyClass;


__asm__(".extern D_L36_001DE284, 4");
__asm__(".extern D_L36_001DE280, 4");
extern struct Hero hero;
extern f32 aim_cone_search_range;
extern f32 aim_cone_search_angle;
extern s32 level_custom_gravity;
extern s32 gravity_cylinder_mode;
extern struct Moby *aim_search_mobys[];
extern struct Moby *coll_hit_moby[];
extern vu0_v4 coll_contact_point_vidcomic_l36[];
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

/* from this repo's nonmatching draft of its twin `aim_l28_cone_target_search` */
/* Finds the object for the shooter to aim at from a point: one close in front of the hero at
   once, else the nearest one near the given yaw and pitch with a clear line of sight. Sets yaw
   and pitch towards it and returns it, or 0. */
struct Moby *aim_cone_target_search(struct Moby *shooter, vu0_v4 *from, f32 *yaw, f32 *pitch) {
    vu0_v4 eye;
    vu0_v4 half_up;
    vu0_v4 hero_point;
    struct Moby *ignored[0x80];
    vu0_v4 target_pos;
    vu0_v4 point;
    vu0_v4 delta;
    vu0_v4 along;
    f32 best_distance;
    void *pvars;
    struct Moby *found;
    struct Moby *moby;
    struct Moby *blocker;
    struct DamageRecord *record;
    s32 ignored_count;
    s32 i;
    s32 j;
    s32 k;
    s32 flag;
    f32 target_yaw;
    f32 target_pitch;
    f32 yaw_error;
    f32 dist;
    f32 height;
    f32 flat_length;
    f32 angle;
    f32 w;
    f32 angular_size;
    vu0_v4 *eye_ptr;
    struct Hero *hero_base;
    struct Hero *hero_base2;
    struct Hero *hero_base3;
    struct Hero *hero_base4;
    struct Hero *hero_base5;

    eye_ptr = &eye;
    hero_base = &hero;
    *eye_ptr = *from;
    best_distance = aim_cone_search_range;
    pvars = shooter->pvar;
    found = 0;
    vec_scale(&half_up, &hero_base->body_moby->matrix[2], 0.5f);
    vec_add_ba(&hero_point, &hero_base->body_moby->position, &half_up);
    if (coll_line(&hero_point, eye_ptr, 6, hero_base->body_moby, 0) != 0) {
        *eye_ptr = coll_contact_point_vidcomic_l36[0];
        return 0;
    }
    ignored_count = 0;
    for (i = 0; (moby = aim_search_mobys[i]) != 0; i++) {
        vu0_v4 *hit = coll_contact_point_vidcomic_l36;

        if (moby->state == 0xFE) {
            continue;
        }
        if (moby->state == 0xFD) {
            continue;
        }
        if (moby->oclass == 0x1BC3 || moby->oclass == 0x189B || moby->oclass == 0x1D3E || moby->oclass == 0x1A90) {
            continue;
        }
        target_pos = moby->position;
        record = moby_damage_record(moby);
        if (record == 0 || record->life_state == 3) {
            continue;
        }
        vec_scale(&point, &moby->matrix[2], record->aim_height);
        vec_add_ab(&target_pos, &target_pos, &point);
        if (moby == 0 || moby->pclass == 0 || ((AimMobyClass *)moby->pclass)->category != 5) {
            continue;
        }
        flag = 0;
        target_yaw = fast_atan2(target_pos.x - eye_ptr->x, target_pos.y - eye_ptr->y);
        target_pitch = fast_atan2(vec_distance_xy(eye_ptr, &target_pos), target_pos.z - eye_ptr->z);
        yaw_error = angle_between(*yaw, target_yaw);
        dist = vec_distance(eye_ptr, &target_pos);
        if (level_custom_gravity != 0 || (hero_base2 = &hero, hero_base2->gravity_boots_on != 0) || gravity_cylinder_mode != 0) {
            if (dist < 2.5f) {
                hero_base3 = &hero;
                vec_sub_ab(&delta, &moby->position, &hero_base3->body_moby->position);
                height = vec3_dot(&delta, &hero_base3->body_moby->matrix[2]);
                if (__builtin_fabsf(height) < 2.0f) {
                    vec_scale(&along, &hero_base3->body_moby->matrix[2], height);
                    vec_sub_ab(&delta, &delta, &along);
                    w = vec3_dot(&delta, &hero_base3->body_moby->matrix[0]);
                    flat_length = vec_length(&delta);
                    if (flat_length != 0.0f) {
                        if (1.5707964f - fast_asin(w / flat_length) < DEG_TO_RAD(60.0f)) {
                            flag = 1;
                        }
                    }
                }
            }
        } else {
            if (dist < 2.5f) {
                if (angle_between(hero_base2->body_moby->rotation.z,
                                  fast_atan2(moby->position.x - hero_base2->pos.x,
                                                moby->position.y - hero_base2->pos.y)) < DEG_TO_RAD(60.0f)) {
                    if (__builtin_fabsf(eye_ptr->z - target_pos.z) < 2.0f) {
                        flag = 1;
                    }
                }
            }
        }
        if (flag != 0 && (hero_base4 = &hero, coll_line(eye_ptr, &target_pos, 6, hero_base4->body_moby, 0) == 0)) {
            *pitch = -target_pitch;
            found = moby;
            *yaw = target_yaw;
            break;
        }
        if (best_distance < dist && moby != ((struct Moby **)pvars)[4]) {
            continue;
        }
        if (aim_cone_search_range < dist) {
            continue;
        }
        hero_base5 = &hero;
        dir_from_angles(&point, dist, *yaw, *pitch + hero_base5->ground_pitch * 0.5f);
        vec_add_ab(&point, &point, eye_ptr);
        angle = fast_asin(vec_distance(&point, &target_pos) / (dist + dist));
        angle = angle + angle;
        if (aim_cone_search_angle * DEG_TO_RAD(1.0f) < angle) {
            record = moby_damage_record(moby);
            if (record != 0) {
                w = record->radius;
                w *= 0.125f;
                angular_size = fast_asin(w / dist);
                if (w < dist) {
                    angle -= angular_size;
                    if (angle < 0.0f) {
                        angle = 0.0f;
                    }
                }
            }
        }
        if (angle < aim_cone_search_angle * DEG_TO_RAD(1.0f)) {
            flag = 1;
            delta = *eye_ptr;
            j = 0;
            /* Up to six blocking mobys of the three skipped classes are stepped past, with their
               collision switched off until the end. */
            while (coll_line(&delta, &target_pos, 6, shooter, 0) != 0 && ++j < 7) {
                blocker = coll_hit_moby[0];
                if (blocker != 0) {
                    if (blocker->oclass == 0x1BC3 || blocker->oclass == 0x189B || blocker->oclass == 0x1D3E) {
                        ignored[ignored_count++] = blocker;
                        blocker->collision = 0;
                        if (ignored_count >= 0x80) {
                            break;
                        }
                        delta = *hit;
                        continue;
                    }
                    if (blocker == moby) {
                        break;
                    }
                }
                flag = 0;
                break;
            }
            if (flag != 0) {
                *pitch = -target_pitch;
                best_distance = dist;
                if (yaw_error < DEG_TO_RAD(10.0f)) {
                    *yaw = target_yaw;
                }
                found = moby;
                if (moby == ((struct Moby **)pvars)[4]) {
                    return found;
                }
            }
        }
    }
    for (k = 0; k < ignored_count; k++) {
        ignored[k]->collision = ((AimMobyClass *)ignored[k]->pclass)->coll;
    }
    return found;
}
/* localdecomp:end func_L36_00384358 */
