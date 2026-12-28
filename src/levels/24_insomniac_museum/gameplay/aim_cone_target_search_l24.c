#include "common.h"
#include "structs/enemy.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_24.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "names/levels/level_36.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L24_00383038 */
#include "vu0.h"


__asm__(".extern D_L24_001DDBA4, 4");
__asm__(".extern D_L24_001DDBA0, 4");
extern struct Hero hero;
extern f32 aim_cone_search_range;
extern f32 aim_cone_search_angle;
extern s32 level_custom_gravity;
extern s32 gravity_cylinder_mode;
extern struct Moby *aim_search_mobys[];
extern struct Moby *coll_hit_moby[];
extern vu0_v4 collision_hit_point[];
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
/* Picks the moby to aim at from a point: a targetable one (class category 5) either right in
   front of the hero within 2.5 units, or else the nearest within range and within a cone around
   the given yaw and pitch, with a clear line. Writes the pitch, and the yaw when close to it,
   and returns the moby, or 0 (moving the start point to the obstruction if the line from the
   hero's body to it is blocked). */
struct Moby *aim_cone_target_search_l24(struct Moby *shooter, vu0_v4 *from, f32 *yaw, f32 *pitch) {
    vu0_v4 pos;
    vu0_v4 off;
    vu0_v4 to;
    struct Moby *skipped[0x80];
    vu0_v4 target_pos;
    vu0_v4 v240;
    vu0_v4 v250;
    vu0_v4 v260;
    f32 best_dist;
    void *pvars;
    struct Moby *target;
    struct Moby *moby;
    struct Moby *blocker;
    struct DamageRecord *damage_record;
    s32 skipped_count;
    s32 i;
    s32 j;
    s32 k;
    s32 flag;
    f32 target_yaw;
    f32 target_pitch;
    f32 yaw_offset;
    f32 dist;
    f32 d;
    f32 len;
    f32 cone_angle;
    f32 w;
    f32 c;
    vu0_v4 *pp;
    struct Hero *h1;
    struct Hero *h2;
    struct Hero *h3;
    struct Hero *h4;
    struct Hero *h5;

    pp = &pos;
    h1 = &hero;
    *pp = *from;
    best_dist = aim_cone_search_range;
    pvars = shooter->pvar;
    target = 0;
    vec_scale(&off, &h1->body_moby->matrix[2], 0.5f);
    vec_add_ba(&to, &h1->body_moby->position, &off);
    if (coll_line(&to, pp, 6, h1->body_moby, 0) != 0) {
        *pp = collision_hit_point[0];
        return 0;
    }
    skipped_count = 0;
    for (i = 0; (moby = aim_search_mobys[i]) != 0; i++) {
        vu0_v4 *hit = collision_hit_point;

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
        damage_record = moby_damage_record(moby);
        if (damage_record == 0 || damage_record->life_state == 3) {
            continue;
        }
        vec_scale(&v240, &moby->matrix[2], damage_record->aim_height);
        vec_add_ab(&target_pos, &target_pos, &v240);
        if (moby == 0 || moby->pclass == 0 || ((AimMobyClass *)moby->pclass)->unk_46 != 5) {
            continue;
        }
        flag = 0;
        target_yaw = fast_atan2(target_pos.x - pp->x, target_pos.y - pp->y);
        target_pitch = fast_atan2(vec_distance_xy(pp, &target_pos), target_pos.z - pp->z);
        yaw_offset = angle_between(*yaw, target_yaw);
        dist = vec_distance(pp, &target_pos);
        if (level_custom_gravity != 0 || (h2 = &hero, h2->gravity_boots_on != 0) || gravity_cylinder_mode != 0) {
            if (dist < 2.5f) {
                h3 = &hero;
                vec_sub_ab(&v250, &moby->position, &h3->body_moby->position);
                d = vec3_dot(&v250, &h3->body_moby->matrix[2]);
                if (__builtin_fabsf(d) < 2.0f) {
                    vec_scale(&v260, &h3->body_moby->matrix[2], d);
                    vec_sub_ab(&v250, &v250, &v260);
                    w = vec3_dot(&v250, &h3->body_moby->matrix[0]);
                    len = vec_length(&v250);
                    if (len != 0.0f) {
                        if (1.5707964f - fast_asin(w / len) < DEG_TO_RAD(60.0f)) {
                            flag = 1;
                        }
                    }
                }
            }
        } else {
            if (dist < 2.5f) {
                if (angle_between(h2->body_moby->rotation.z,
                                  fast_atan2(moby->position.x - h2->pos.x,
                                                moby->position.y - h2->pos.y)) < DEG_TO_RAD(60.0f)) {
                    if (__builtin_fabsf(pp->z - target_pos.z) < 2.0f) {
                        flag = 1;
                    }
                }
            }
        }
        if (flag != 0 && (h4 = &hero, coll_line(pp, &target_pos, 6, h4->body_moby, 0) == 0)) {
            *pitch = -target_pitch;
            target = moby;
            *yaw = target_yaw;
            break;
        }
        if (best_dist < dist && moby != ((struct Moby **)pvars)[4]) {
            continue;
        }
        if (aim_cone_search_range < dist) {
            continue;
        }
        h5 = &hero;
        dir_from_angles(&v240, dist, *yaw, *pitch + h5->ground_pitch * 0.5f);
        vec_add_ab(&v240, &v240, pp);
        cone_angle = fast_asin(vec_distance(&v240, &target_pos) / (dist + dist));
        cone_angle = cone_angle + cone_angle;
        if (aim_cone_search_angle * DEG_TO_RAD(1.0f) < cone_angle) {
            damage_record = moby_damage_record(moby);
            if (damage_record != 0) {
                w = damage_record->radius;
                w *= 0.125f;
                c = fast_asin(w / dist);
                if (w < dist) {
                    cone_angle -= c;
                    if (cone_angle < 0.0f) {
                        cone_angle = 0.0f;
                    }
                }
            }
        }
        if (cone_angle < aim_cone_search_angle * DEG_TO_RAD(1.0f)) {
            flag = 1;
            v250 = *pp;
            j = 0;
            while (coll_line(&v250, &target_pos, 6, shooter, 0) != 0 && ++j < 7) {
                blocker = coll_hit_moby[0];
                if (blocker != 0) {
                    if (blocker->oclass == 0x1BC3 || blocker->oclass == 0x189B || blocker->oclass == 0x1D3E) {
                        skipped[skipped_count++] = blocker;
                        blocker->collision = 0;
                        if (skipped_count >= 0x80) {
                            break;
                        }
                        v250 = *hit;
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
                best_dist = dist;
                if (yaw_offset < DEG_TO_RAD(10.0f)) {
                    *yaw = target_yaw;
                }
                target = moby;
                if (moby == ((struct Moby **)pvars)[4]) {
                    return target;
                }
            }
        }
    }
    /* Give the mobys taken out of the line test their collision back. */
    for (k = 0; k < skipped_count; k++) {
        skipped[k]->collision = ((AimMobyClass *)skipped[k]->pclass)->collision;
    }
    return target;
}
/* localdecomp:end func_L24_00383038 */
