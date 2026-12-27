#include "common.h"
#include "structs/enemy.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_31.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_31.h"
#include "names/levels/level_36.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L31_0037DBE8 */
#include "vu0.h"


__asm__(".extern D_L31_001DDFA4, 4");
__asm__(".extern D_L31_001DDFA0, 4");
extern struct Hero hero;
extern f32 aim_cone_search_range;
extern f32 aim_cone_search_angle;
extern s32 level_custom_gravity;
extern s32 gravity_cylinder_mode;
extern struct Moby *aim_search_mobys[];
extern struct Moby *coll_hit_moby[];
extern vu0_v4 coll_hit_point_vidcomic_l31[];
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
   front of the hero at once and otherwise the nearest visible one inside a narrow cone around
   the current aim. Writes the aim angles to *yaw and *pitch and returns the target, or 0. */
struct Moby *aim_l31_cone_target_search(struct Moby *shooter, vu0_v4 *origin, f32 *yaw, f32 *pitch) {
    vu0_v4 eye;
    vu0_v4 hero_offset;
    vu0_v4 hero_point;
    struct Moby *passed[0x80];
    vu0_v4 target_pos;
    vu0_v4 v240;
    vu0_v4 v250;
    vu0_v4 v260;
    f32 best_distance;
    void *x68;
    struct Moby *target;
    struct Moby *candidate;
    struct Moby *blocker;
    struct DamageRecord *damage_record;
    s32 passed_count;
    s32 i;
    s32 tries;
    s32 k;
    s32 ok;
    f32 target_yaw;
    f32 target_pitch;
    f32 yaw_error;
    f32 distance;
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

    pp = &eye;
    h1 = &hero;
    *pp = *origin;
    best_distance = aim_cone_search_range;
    x68 = shooter->pvar;
    target = 0;
    vec_scale(&hero_offset, &h1->body_moby->matrix[2], 0.5f);
    vec_add_ba(&hero_point, &h1->body_moby->position, &hero_offset);
    if (coll_line(&hero_point, pp, 6, h1->body_moby, 0) != 0) {
        *pp = coll_hit_point_vidcomic_l31[0];
        return 0;
    }
    passed_count = 0;
    for (i = 0; (candidate = aim_search_mobys[i]) != 0; i++) {
        vu0_v4 *hit = coll_hit_point_vidcomic_l31;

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
        damage_record = moby_damage_record(candidate);
        if (damage_record == 0 || damage_record->life_state == 3) {
            continue;
        }
        vec_scale(&v240, &candidate->matrix[2], damage_record->aim_height);
        vec_add_ab(&target_pos, &target_pos, &v240);
        if (candidate == 0 || candidate->pclass == 0 || ((AimMobyClass *)candidate->pclass)->unk_46 != 5) {
            continue;
        }
        ok = 0;
        target_yaw = fast_atan2(target_pos.x - pp->x, target_pos.y - pp->y);
        target_pitch = fast_atan2(vec_distance_xy(pp, &target_pos), target_pos.z - pp->z);
        yaw_error = angle_between(*yaw, target_yaw);
        distance = vec_distance(pp, &target_pos);
        if (level_custom_gravity != 0 || (h2 = &hero, h2->gravity_boots_on != 0) || gravity_cylinder_mode != 0) {
            if (distance < 2.5f) {
                h3 = &hero;
                vec_sub_ab(&v250, &candidate->position, &h3->body_moby->position);
                d = vec3_dot(&v250, &h3->body_moby->matrix[2]);
                if (__builtin_fabsf(d) < 2.0f) {
                    vec_scale(&v260, &h3->body_moby->matrix[2], d);
                    vec_sub_ab(&v250, &v250, &v260);
                    w = vec3_dot(&v250, &h3->body_moby->matrix[0]);
                    len = vec_length(&v250);
                    if (len != 0.0f) {
                        if (1.5707964f - fast_asin(w / len) < 1.0471976f) {
                            ok = 1;
                        }
                    }
                }
            }
        } else {
            if (distance < 2.5f) {
                if (angle_between(h2->body_moby->rotation.z,
                                  fast_atan2(candidate->position.x - h2->pos.x,
                                                candidate->position.y - h2->pos.y)) < 1.0471976f) {
                    if (__builtin_fabsf(pp->z - target_pos.z) < 2.0f) {
                        ok = 1;
                    }
                }
            }
        }
        if (ok != 0 && (h4 = &hero, coll_line(pp, &target_pos, 6, h4->body_moby, 0) == 0)) {
            *pitch = -target_pitch;
            target = candidate;
            *yaw = target_yaw;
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
        vec_add_ab(&v240, &v240, pp);
        cone_angle = fast_asin(vec_distance(&v240, &target_pos) / (distance + distance));
        cone_angle = cone_angle + cone_angle;
        if (aim_cone_search_angle * 0.017453292f < cone_angle) {
            damage_record = moby_damage_record(candidate);
            if (damage_record != 0) {
                w = damage_record->radius;
                w *= 0.125f;
                c = fast_asin(w / distance);
                if (w < distance) {
                    cone_angle -= c;
                    if (cone_angle < 0.0f) {
                        cone_angle = 0.0f;
                    }
                }
            }
        }
        if (!(cone_angle < aim_cone_search_angle * 0.017453292f)) {
            continue;
        }
        ok = 1;
        v250 = *pp;
        tries = 0;
        while (coll_line(&v250, &target_pos, 6, shooter, 0) != 0 && ++tries < 7) {
            blocker = coll_hit_moby[0];
            if (blocker != 0) {
                if (blocker->oclass == 0x1BC3 || blocker->oclass == 0x189B || blocker->oclass == 0x1D3E) {
                    passed[passed_count++] = blocker;
                    blocker->collision = 0;
                    if (passed_count >= 0x80) {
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
            *pitch = -target_pitch;
            best_distance = distance;
            if (yaw_error < 0.17453292f) {
                *yaw = target_yaw;
            }
            target = candidate;
            if (candidate == ((struct Moby **)x68)[4]) {
                return target;
            }
        }
    }
    /* Objects the line of sight passed through had their +0x98 field cleared; put it back. */
    for (k = 0; k < passed_count; k++) {
        passed[k]->collision = ((AimMobyClass *)passed[k]->pclass)->collision;
    }
    return target;
}
/* localdecomp:end func_L31_0037DBE8 */
