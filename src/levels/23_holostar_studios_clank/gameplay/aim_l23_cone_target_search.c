#include "common.h"
#include "structs/enemy.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_23.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_23.h"
#include "names/levels/level_36.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L23_00374F78 */
#include "vu0.h"


__asm__(".extern D_L23_001DD794, 4");
__asm__(".extern D_L23_001DD790, 4");
extern struct Hero hero;
extern f32 aim_cone_search_range;
extern f32 aim_cone_search_angle;
extern s32 level_custom_gravity;
extern s32 gravity_cylinder_mode;
extern struct Moby *aim_search_mobys[];
extern struct Moby *coll_hit_moby[];
extern vu0_v4 coll_hit_point_holostar[];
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

/* from this repo's `aim_cone_target_search` (its twin) */
/* Auto-aim search: picks the damageable moby to aim at from a point, taking a very close one in
   front of the hero at once, otherwise the nearest one inside the aim cone with a clear line.
   Writes the aim angles to *yaw and *pitch and returns the target, or 0. */
struct Moby *aim_l23_cone_target_search(struct Moby *shooter, vu0_v4 *from, f32 *yaw, f32 *pitch) {
    vu0_v4 origin;
    vu0_v4 off;
    vu0_v4 to;
    struct Moby *hidden[0x80];
    vu0_v4 aim_point;
    vu0_v4 v240;
    vu0_v4 v250;
    vu0_v4 v260;
    f32 best_distance;
    void *x68;
    struct Moby *target;
    struct Moby *candidate;
    struct Moby *blocker;
    struct DamageRecord *record;
    s32 hidden_count;
    s32 i;
    s32 j;
    s32 k;
    s32 ok;
    f32 yaw_to;
    f32 pitch_to;
    f32 yaw_difference;
    f32 distance;
    f32 d;
    f32 len;
    f32 aim_error;
    f32 radius;
    f32 c;
    vu0_v4 *origin_ptr;
    struct Hero *h1;
    struct Hero *h2;
    struct Hero *h3;
    struct Hero *h4;
    struct Hero *h5;

    origin_ptr = &origin;
    h1 = &hero;
    *origin_ptr = *from;
    best_distance = aim_cone_search_range;
    x68 = shooter->pvar;
    target = 0;
    vec_scale(&off, &h1->body_moby->matrix[2], 0.5f);
    vec_add_ba(&to, &h1->body_moby->position, &off);
    if (coll_line(&to, origin_ptr, 6, h1->body_moby, 0) != 0) {
        *origin_ptr = coll_hit_point_holostar[0];
        return 0;
    }
    hidden_count = 0;
    for (i = 0; (candidate = aim_search_mobys[i]) != 0; i++) {
        vu0_v4 *hit = coll_hit_point_holostar;

        if (candidate->state == 0xFE) {
            continue;
        }
        if (candidate->state == 0xFD) {
            continue;
        }
        if (candidate->oclass == 0x1BC3 || candidate->oclass == 0x189B || candidate->oclass == 0x1D3E || candidate->oclass == 0x1A90) {
            continue;
        }
        aim_point = candidate->position;
        record = moby_damage_record(candidate);
        if (record == 0 || record->life_state == 3) {
            continue;
        }
        vec_scale(&v240, &candidate->matrix[2], record->aim_height);
        vec_add_ab(&aim_point, &aim_point, &v240);
        if (candidate == 0 || candidate->pclass == 0 || ((AimMobyClass *)candidate->pclass)->unk_46 != 5) {
            continue;
        }
        ok = 0;
        yaw_to = fast_atan2(aim_point.x - origin_ptr->x, aim_point.y - origin_ptr->y);
        pitch_to = fast_atan2(vec_distance_xy(origin_ptr, &aim_point), aim_point.z - origin_ptr->z);
        yaw_difference = angle_between(*yaw, yaw_to);
        distance = vec_distance(origin_ptr, &aim_point);
        if (level_custom_gravity != 0 || (h2 = &hero, h2->gravity_boots_on != 0) || gravity_cylinder_mode != 0) {
            if (distance < 2.5f) {
                h3 = &hero;
                vec_sub_ab(&v250, &candidate->position, &h3->body_moby->position);
                d = vec3_dot(&v250, &h3->body_moby->matrix[2]);
                if (__builtin_fabsf(d) < 2.0f) {
                    vec_scale(&v260, &h3->body_moby->matrix[2], d);
                    vec_sub_ab(&v250, &v250, &v260);
                    radius = vec3_dot(&v250, &h3->body_moby->matrix[0]);
                    len = vec_length(&v250);
                    if (len != 0.0f) {
                        if (1.5707964f - fast_asin(radius / len) < DEG_TO_RAD(60.0f)) {
                            ok = 1;
                        }
                    }
                }
            }
        } else {
            if (distance < 2.5f) {
                if (angle_between(h2->body_moby->rotation.z,
                                  fast_atan2(candidate->position.x - h2->pos.x,
                                                candidate->position.y - h2->pos.y)) < DEG_TO_RAD(60.0f)) {
                    if (__builtin_fabsf(origin_ptr->z - aim_point.z) < 2.0f) {
                        ok = 1;
                    }
                }
            }
        }
        if (ok != 0 && (h4 = &hero, coll_line(origin_ptr, &aim_point, 6, h4->body_moby, 0) == 0)) {
            *pitch = -pitch_to;
            target = candidate;
            *yaw = yaw_to;
            break;
        }
        if (best_distance < distance && candidate != ((struct Moby **)x68)[4]) {
            continue;
        }
        if (aim_cone_search_range < distance) {
            continue;
        }
        h5 = &hero;
        dir_from_angles(&v240, distance, *yaw, *pitch + h5->ground_pitch * 0.5f);
        vec_add_ab(&v240, &v240, origin_ptr);
        aim_error = fast_asin(vec_distance(&v240, &aim_point) / (distance + distance));
        aim_error = aim_error + aim_error;
        if (aim_cone_search_angle * DEG_TO_RAD(1.0f) < aim_error) {
            record = moby_damage_record(candidate);
            if (record != 0) {
                radius = record->radius;
                radius *= 0.125f;
                c = fast_asin(radius / distance);
                if (radius < distance) {
                    aim_error -= c;
                    if (aim_error < 0.0f) {
                        aim_error = 0.0f;
                    }
                }
            }
        }
        if (aim_error < aim_cone_search_angle * DEG_TO_RAD(1.0f)) {
            ok = 1;
            v250 = *origin_ptr;
            j = 0;
            while (coll_line(&v250, &aim_point, 6, shooter, 0) != 0 && ++j < 7) {
                blocker = coll_hit_moby[0];
                if (blocker != 0) {
                    if (blocker->oclass == 0x1BC3 || blocker->oclass == 0x189B || blocker->oclass == 0x1D3E) {
                        /* Turn off the blocker's collision so the line test can be retried past it;
                           it is restored after the loop. */
                        hidden[hidden_count++] = blocker;
                        blocker->collision = 0;
                        if (hidden_count >= 0x80) {
                            break;
                        }
                        v250 = *hit;
                        continue;
                    }
                    if (blocker == candidate) {
                        break;
                    }
                }
                ok = 0;
                break;
            }
            if (ok != 0) {
                *pitch = -pitch_to;
                best_distance = distance;
                if (yaw_difference < DEG_TO_RAD(10.0f)) {
                    *yaw = yaw_to;
                }
                target = candidate;
                if (candidate == ((struct Moby **)x68)[4]) {
                    return target;
                }
            }
        }
    }
    for (k = 0; k < hidden_count; k++) {
        hidden[k]->collision = ((AimMobyClass *)hidden[k]->pclass)->collision;
    }
    return target;
}
/* localdecomp:end func_L23_00374F78 */
