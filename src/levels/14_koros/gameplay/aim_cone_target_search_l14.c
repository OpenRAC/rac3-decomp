#include "common.h"
#include "structs/enemy.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_14.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_14.h"
#include "names/levels/level_36.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L14_0038B940 */
#include "vu0.h"


__asm__(".extern D_L14_001DDF54, 4");
__asm__(".extern D_L14_001DDF50, 4");
extern struct Hero hero;
extern f32 aim_max_distance;
extern f32 aim_max_angle_degrees_koros;
extern s32 D_L14_001D673C;
extern s32 D_L14_001D6740;
extern struct Moby *aim_candidate_mobys_koros[];
extern struct Moby *coll_hit_moby[];
extern vu0_v4 coll_hit_point_koros[];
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
struct Moby *aim_cone_target_search_l14(struct Moby *shooter, vu0_v4 *from, f32 *yaw, f32 *pitch) {
    vu0_v4 origin;
    vu0_v4 half_up;
    vu0_v4 hero_center;
    struct Moby *ignored[0x80];
    vu0_v4 target_pos;
    vu0_v4 v240;
    vu0_v4 v250;
    vu0_v4 v260;
    f32 best_distance;
    void *pvars;
    struct Moby *found;
    struct Moby *candidate;
    struct Moby *blocker;
    struct DamageRecord *record;
    s32 ignored_count;
    s32 i;
    s32 j;
    s32 k;
    s32 accept;
    f32 target_yaw;
    f32 target_pitch;
    f32 yaw_error;
    f32 distance;
    f32 d;
    f32 len;
    f32 angle;
    f32 w;
    f32 c;
    vu0_v4 *pp;
    struct Hero *h1;
    struct Hero *h2;
    struct Hero *h3;
    struct Hero *h4;
    struct Hero *h5;

    pp = &origin;
    h1 = &hero;
    *pp = *from;
    best_distance = aim_max_distance;
    pvars = shooter->pvar;
    found = 0;
    vec_scale(&half_up, &h1->body_moby->matrix[2], 0.5f);
    vec_add_ba(&hero_center, &h1->body_moby->position, &half_up);
    if (coll_line(&hero_center, pp, 6, h1->body_moby, 0) != 0) {
        *pp = coll_hit_point_koros[0];
        return 0;
    }
    ignored_count = 0;
    for (i = 0; (candidate = aim_candidate_mobys_koros[i]) != 0; i++) {
        vu0_v4 *hit = coll_hit_point_koros;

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
        vec_scale(&v240, &candidate->matrix[2], record->aim_height);
        vec_add_ab(&target_pos, &target_pos, &v240);
        if (candidate == 0 || candidate->pclass == 0 || ((AutoAimMobyClass *)candidate->pclass)->unk_46 != 5) {
            continue;
        }
        accept = 0;
        target_yaw = fast_atan2(target_pos.x - pp->x, target_pos.y - pp->y);
        target_pitch = fast_atan2(vec_distance_xy(pp, &target_pos), target_pos.z - pp->z);
        yaw_error = angle_between(*yaw, target_yaw);
        distance = vec_distance(pp, &target_pos);
        if (D_L14_001D673C != 0 || (h2 = &hero, h2->gravity_boots_on != 0) || D_L14_001D6740 != 0) {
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
                        if (1.5707964f - fast_asin(w / len) < DEG_TO_RAD(60.0f)) {
                            accept = 1;
                        }
                    }
                }
            }
        } else {
            if (distance < 2.5f) {
                if (angle_between(h2->body_moby->rotation.z,
                                  fast_atan2(candidate->position.x - h2->pos.x,
                                                candidate->position.y - h2->pos.y)) < DEG_TO_RAD(60.0f)) {
                    if (__builtin_fabsf(pp->z - target_pos.z) < 2.0f) {
                        accept = 1;
                    }
                }
            }
        }
        if (accept != 0 && (h4 = &hero, coll_line(pp, &target_pos, 6, h4->body_moby, 0) == 0)) {
            *pitch = -target_pitch;
            found = candidate;
            *yaw = target_yaw;
            break;
        }
        if (best_distance < distance && candidate != ((struct Moby **)pvars)[4]) {
            continue;
        }
        if (aim_max_distance < distance) {
            continue;
        }
        h5 = &hero;
        dir_from_angles(&v240, distance, *yaw, *pitch + h5->ground_pitch * 0.5f);
        vec_add_ab(&v240, &v240, pp);
        angle = fast_asin(vec_distance(&v240, &target_pos) / (distance + distance));
        angle = angle + angle;
        if (aim_max_angle_degrees_koros * DEG_TO_RAD(1.0f) < angle) {
            record = moby_damage_record(candidate);
            if (record != 0) {
                w = record->radius;
                w *= 0.125f;
                c = fast_asin(w / distance);
                if (w < distance) {
                    angle -= c;
                    if (angle < 0.0f) {
                        angle = 0.0f;
                    }
                }
            }
        }
        if (angle < aim_max_angle_degrees_koros * DEG_TO_RAD(1.0f)) {
            accept = 1;
            v250 = *pp;
            j = 0;
            while (coll_line(&v250, &target_pos, 6, shooter, 0) != 0 && ++j < 7) {
                blocker = coll_hit_moby[0];
                if (blocker != 0) {
                    if (blocker->oclass == 0x1BC3 || blocker->oclass == 0x189B || blocker->oclass == 0x1D3E) {
                        ignored[ignored_count++] = blocker;
                        blocker->collision = 0;
                        if (ignored_count >= 0x80) {
                            break;
                        }
                        v250 = *hit;
                        continue;
                    }
                    if (blocker == candidate) {
                        break;
                    }
                }
                accept = 0;
                break;
            }
            if (accept != 0) {
                *pitch = -target_pitch;
                best_distance = distance;
                if (yaw_error < DEG_TO_RAD(10.0f)) {
                    *yaw = target_yaw;
                }
                found = candidate;
                if (candidate == ((struct Moby **)pvars)[4]) {
                    return found;
                }
            }
        }
    }
    for (k = 0; k < ignored_count; k++) {
        ignored[k]->collision = ((AutoAimMobyClass *)ignored[k]->pclass)->collision;
    }
    return found;
}
/* localdecomp:end func_L14_0038B940 */
