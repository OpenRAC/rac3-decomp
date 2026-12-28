#include "common.h"
#include "structs/enemy.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/level_36.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L30_0037E5D0 */
#include "vu0.h"


__asm__(".extern D_L30_001DE144, 4");
__asm__(".extern D_L30_001DE140, 4");
extern struct Hero hero;
extern f32 aim_cone_search_range;
extern f32 aim_cone_search_angle;
extern s32 level_custom_gravity;
extern s32 gravity_cylinder_mode;
extern struct Moby *aim_search_mobys[];
extern struct Moby *vidcomic_coll_hit_moby[];
extern vu0_v4 crawler_coll_hit_point[];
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
struct Moby *aim_l30_cone_target_search(struct Moby *shooter, vu0_v4 *origin, f32 *yaw, f32 *pitch) {
    vu0_v4 pos;
    vu0_v4 hero_offset;
    vu0_v4 hero_point;
    struct Moby *see_through[0x80];
    vu0_v4 target_pos;
    vu0_v4 v240;
    vu0_v4 v250;
    vu0_v4 v260;
    f32 best_distance;
    void *pvars;
    struct Moby *found;
    struct Moby *moby;
    struct Moby *blocker;
    struct DamageRecord *record;
    s32 see_through_count;
    s32 i;
    s32 j;
    s32 k;
    s32 accept;
    f32 target_yaw;
    f32 target_pitch;
    f32 yaw_diff;
    f32 distance;
    f32 d;
    f32 length;
    f32 angle;
    f32 w;
    f32 angular_radius;
    vu0_v4 *ray_origin;
    struct Hero *h1;
    struct Hero *h2;
    struct Hero *h3;
    struct Hero *h4;
    struct Hero *h5;

    /* Picks an auto-aim target near *yaw and *pitch as seen from the point from: one within 2.5
       units in front of the hero wins at once, otherwise the nearest one in range, inside the
       aim cone and in clear sight, preferring the shooter's current target (pvar +0x10). Writes
       the pitch and usually the yaw to it and returns it, or 0; also 0 when the line from the
       hero to the start point is blocked. */
    ray_origin = &pos;
    h1 = &hero;
    *ray_origin = *origin;
    best_distance = aim_cone_search_range;
    pvars = shooter->pvar;
    found = 0;
    vec_scale(&hero_offset, &h1->body_moby->matrix[2], 0.5f);
    vec_add_ba(&hero_point, &h1->body_moby->position, &hero_offset);
    if (coll_line(&hero_point, ray_origin, 6, h1->body_moby, 0) != 0) {
        *ray_origin = crawler_coll_hit_point[0];
        return 0;
    }
    see_through_count = 0;
    for (i = 0; (moby = aim_search_mobys[i]) != 0; i++) {
        vu0_v4 *hit = crawler_coll_hit_point;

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
        vec_scale(&v240, &moby->matrix[2], record->aim_height);
        vec_add_ab(&target_pos, &target_pos, &v240);
        if (moby == 0 || moby->pclass == 0 || ((AimMobyClass *)moby->pclass)->unk_46 != 5) {
            continue;
        }
        accept = 0;
        target_yaw = fast_atan2(target_pos.x - ray_origin->x, target_pos.y - ray_origin->y);
        target_pitch = fast_atan2(vec_distance_xy(ray_origin, &target_pos), target_pos.z - ray_origin->z);
        yaw_diff = angle_between(*yaw, target_yaw);
        distance = vec_distance(ray_origin, &target_pos);
        if (level_custom_gravity != 0 || (h2 = &hero, h2->gravity_boots_on != 0) || gravity_cylinder_mode != 0) {
            if (distance < 2.5f) {
                h3 = &hero;
                vec_sub_ab(&v250, &moby->position, &h3->body_moby->position);
                d = vec3_dot(&v250, &h3->body_moby->matrix[2]);
                if (__builtin_fabsf(d) < 2.0f) {
                    vec_scale(&v260, &h3->body_moby->matrix[2], d);
                    vec_sub_ab(&v250, &v250, &v260);
                    w = vec3_dot(&v250, &h3->body_moby->matrix[0]);
                    length = vec_length(&v250);
                    if (length != 0.0f) {
                        if (1.5707964f - fast_asin(w / length) < DEG_TO_RAD(60.0f)) {
                            accept = 1;
                        }
                    }
                }
            }
        } else {
            if (distance < 2.5f) {
                if (angle_between(h2->body_moby->rotation.z,
                                  fast_atan2(moby->position.x - h2->pos.x,
                                                moby->position.y - h2->pos.y)) < DEG_TO_RAD(60.0f)) {
                    if (__builtin_fabsf(ray_origin->z - target_pos.z) < 2.0f) {
                        accept = 1;
                    }
                }
            }
        }
        if (accept != 0 && (h4 = &hero, coll_line(ray_origin, &target_pos, 6, h4->body_moby, 0) == 0)) {
            *pitch = -target_pitch;
            found = moby;
            *yaw = target_yaw;
            break;
        }
        if (best_distance < distance && moby != ((struct Moby **)pvars)[4]) {
            continue;
        }
        if (aim_cone_search_range < distance) {
            continue;
        }
        h5 = &hero;
        dir_from_angles(&v240, distance, *yaw, *pitch + h5->ground_pitch * 0.5f);
        vec_add_ab(&v240, &v240, ray_origin);
        angle = fast_asin(vec_distance(&v240, &target_pos) / (distance + distance));
        angle = angle + angle;
        if (aim_cone_search_angle * DEG_TO_RAD(1.0f) < angle) {
            record = moby_damage_record(moby);
            if (record != 0) {
                w = record->radius;
                w *= 0.125f;
                angular_radius = fast_asin(w / distance);
                if (w < distance) {
                    angle -= angular_radius;
                    if (angle < 0.0f) {
                        angle = 0.0f;
                    }
                }
            }
        }
        if (angle < aim_cone_search_angle * DEG_TO_RAD(1.0f)) {
            accept = 1;
            v250 = *ray_origin;
            j = 0;
            while (coll_line(&v250, &target_pos, 6, shooter, 0) != 0 && ++j < 7) {
                blocker = vidcomic_coll_hit_moby[0];
                if (blocker != 0) {
                    if (blocker->oclass == 0x1BC3 || blocker->oclass == 0x189B || blocker->oclass == 0x1D3E) {
                        see_through[see_through_count++] = blocker;
                        blocker->collision = 0;
                        if (see_through_count >= 0x80) {
                            break;
                        }
                        v250 = *hit;
                        continue;
                    }
                    if (blocker == moby) {
                        break;
                    }
                }
                accept = 0;
                break;
            }
            if (accept != 0) {
                *pitch = -target_pitch;
                best_distance = distance;
                if (yaw_diff < DEG_TO_RAD(10.0f)) {
                    *yaw = target_yaw;
                }
                found = moby;
                if (moby == ((struct Moby **)pvars)[4]) {
                    return found;
                }
            }
        }
    }
    for (k = 0; k < see_through_count; k++) {
        /* Give back the collision of the mobys the sight line was allowed to pass through. */
        see_through[k]->collision = ((AimMobyClass *)see_through[k]->pclass)->collision;
    }
    return found;
}
/* localdecomp:end func_L30_0037E5D0 */
