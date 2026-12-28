#include "common.h"
#include "structs/enemy.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_19.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L19_00385E00 */
#include "vu0.h"


__asm__(".extern D_L19_001DDE14, 4");
__asm__(".extern D_L19_001DDE10, 4");
extern struct Hero hero;
extern f32 auto_aim_max_range_thran;
extern f32 auto_aim_cone_degrees;
extern s32 level_custom_gravity;
extern s32 D_L19_001D6780;
extern struct Moby *auto_aim_candidates[];
extern struct Moby *coll_hit_moby[];
extern vu0_v4 coll_hit_point_thran[];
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

/* Picks the moby to aim at from a point: one close in front of the hero with a clear line,
   otherwise the nearest one within the range and cone limits. Returns it (or 0) and writes the
   pitch to it, and the yaw in most cases. */
struct Moby *auto_aim_find_target_thran(struct Moby *shooter, vu0_v4 *from, f32 *yaw, f32 *pitch) {
    vu0_v4 eye;
    vu0_v4 half_up;
    vu0_v4 hero_centre;
    struct Moby *ducks[0x80];
    vu0_v4 aim_point;
    vu0_v4 probe;
    vu0_v4 delta;
    vu0_v4 up_part;
    f32 best_distance;
    void *pvars;
    struct Moby *found;
    struct Moby *moby;
    struct Moby *blocker;
    struct DamageRecord *record;
    s32 duck_count;
    s32 i;
    s32 tries;
    s32 k;
    s32 ok;
    f32 aim_yaw;
    f32 aim_pitch;
    f32 yaw_error;
    f32 distance;
    f32 height;
    f32 length;
    f32 angle_error;
    f32 w;
    f32 size_angle;
    vu0_v4 *eye_ptr;
    struct Hero *h1;
    struct Hero *h2;
    struct Hero *h3;
    struct Hero *h4;
    struct Hero *h5;

    eye_ptr = &eye;
    h1 = &hero;
    *eye_ptr = *from;
    best_distance = auto_aim_max_range_thran;
    pvars = shooter->pvar;
    found = 0;
    vec_scale(&half_up, &h1->body_moby->matrix[2], 0.5f);
    vec_add_ba(&hero_centre, &h1->body_moby->position, &half_up);
    if (coll_line(&hero_centre, eye_ptr, 6, h1->body_moby, 0) != 0) {
        *eye_ptr = coll_hit_point_thran[0];
        return 0;
    }
    duck_count = 0;
    for (i = 0; (moby = auto_aim_candidates[i]) != 0; i++) {
        vu0_v4 *hit = coll_hit_point_thran;

        if (moby->state == 0xFE) {
            continue;
        }
        if (moby->state == 0xFD) {
            continue;
        }
        if (moby->oclass == 0x1BC3 || moby->oclass == 0x189B || moby->oclass == 0x1D3E || moby->oclass == 0x1A90) {
            continue;
        }
        aim_point = moby->position;
        record = moby_damage_record(moby);
        if (record == 0 || record->life_state == 3) {
            continue;
        }
        vec_scale(&probe, &moby->matrix[2], record->aim_height);
        vec_add_ab(&aim_point, &aim_point, &probe);
        if (moby == 0 || moby->pclass == 0 || ((AutoAimMobyClass *)moby->pclass)->unk_46 != 5) {
            continue;
        }
        ok = 0;
        aim_yaw = fast_atan2(aim_point.x - eye_ptr->x, aim_point.y - eye_ptr->y);
        aim_pitch = fast_atan2(vec_distance_xy(eye_ptr, &aim_point), aim_point.z - eye_ptr->z);
        yaw_error = angle_between(*yaw, aim_yaw);
        distance = vec_distance(eye_ptr, &aim_point);
        if (level_custom_gravity != 0 || (h2 = &hero, h2->gravity_boots_on != 0) || D_L19_001D6780 != 0) {
            if (distance < 2.5f) {
                h3 = &hero;
                vec_sub_ab(&delta, &moby->position, &h3->body_moby->position);
                height = vec3_dot(&delta, &h3->body_moby->matrix[2]);
                if (__builtin_fabsf(height) < 2.0f) {
                    vec_scale(&up_part, &h3->body_moby->matrix[2], height);
                    vec_sub_ab(&delta, &delta, &up_part);
                    w = vec3_dot(&delta, &h3->body_moby->matrix[0]);
                    length = vec_length(&delta);
                    if (length != 0.0f) {
                        if (1.5707964f - fast_asin(w / length) < DEG_TO_RAD(60.0f)) {
                            ok = 1;
                        }
                    }
                }
            }
        } else {
            if (distance < 2.5f) {
                if (angle_between(h2->body_moby->rotation.z,
                                  fast_atan2(moby->position.x - h2->pos.x,
                                                moby->position.y - h2->pos.y)) < DEG_TO_RAD(60.0f)) {
                    if (__builtin_fabsf(eye_ptr->z - aim_point.z) < 2.0f) {
                        ok = 1;
                    }
                }
            }
        }
        if (ok != 0 && (h4 = &hero, coll_line(eye_ptr, &aim_point, 6, h4->body_moby, 0) == 0)) {
            *pitch = -aim_pitch;
            found = moby;
            *yaw = aim_yaw;
            break;
        }
        if (best_distance < distance && moby != ((struct Moby **)pvars)[4]) {
            continue;
        }
        if (auto_aim_max_range_thran < distance) {
            continue;
        }
        h5 = &hero;
        dir_from_angles(&probe, distance, *yaw, *pitch + h5->ground_pitch * 0.5f);
        vec_add_ab(&probe, &probe, eye_ptr);
        angle_error = fast_asin(vec_distance(&probe, &aim_point) / (distance + distance));
        angle_error = angle_error + angle_error;
        if (auto_aim_cone_degrees * DEG_TO_RAD(1.0f) < angle_error) {
            record = moby_damage_record(moby);
            if (record != 0) {
                w = record->radius;
                w *= 0.125f;
                size_angle = fast_asin(w / distance);
                if (w < distance) {
                    angle_error -= size_angle;
                    if (angle_error < 0.0f) {
                        angle_error = 0.0f;
                    }
                }
            }
        }
        if (angle_error < auto_aim_cone_degrees * DEG_TO_RAD(1.0f)) {
            ok = 1;
            delta = *eye_ptr;
            tries = 0;
            while (coll_line(&delta, &aim_point, 6, shooter, 0) != 0 && ++tries < 7) {
                blocker = coll_hit_moby[0];
                if (blocker != 0) {
                    if (blocker->oclass == 0x1BC3 || blocker->oclass == 0x189B || blocker->oclass == 0x1D3E) {
                        ducks[duck_count++] = blocker;
                        blocker->collision = 0;
                        if (duck_count >= 0x80) {
                            break;
                        }
                        delta = *hit;
                        continue;
                    }
                    if (blocker == moby) {
                        break;
                    }
                }
                ok = 0;
                break;
            }
            if (ok != 0) {
                *pitch = -aim_pitch;
                best_distance = distance;
                if (yaw_error < DEG_TO_RAD(10.0f)) {
                    *yaw = aim_yaw;
                }
                found = moby;
                if (moby == ((struct Moby **)pvars)[4]) {
                    return found;
                }
            }
        }
    }
    /* Ducks in the way had their collision cleared so that the line test passes through them;
       put it back. */
    for (k = 0; k < duck_count; k++) {
        ducks[k]->collision = ((AutoAimMobyClass *)ducks[k]->pclass)->collision;
    }
    return found;
}
/* localdecomp:end func_L19_00385E00 */
