#include "common.h"
#include "structs/enemy.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_03.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/level_36.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L03_00372D20 */
#include "vu0.h"


__asm__(".extern D_L03_001DDBA4, 4");
__asm__(".extern D_L03_001DDBA0, 4");
extern struct Hero hero;
extern f32 aim_search_range_l03;
extern f32 aim_search_cone_degrees_l03;
extern s32 level_custom_gravity;
extern s32 D_L03_001D6740;
extern struct Moby *targetable_moby_list_phoenix[];
extern struct Moby *coll_hit_moby[];
extern vu0_v4 coll_hit_point_starship_phoenix[];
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
/* Picks the moby the hero's aim should lock on to: the nearest one inside an aim cone with a
   clear line from the start point, or one at very close range. Writes the yaw and pitch towards
   it and returns it, or 0. */
struct Moby *aim_cone_target_search_l03(struct Moby *shooter, vu0_v4 *from, f32 *yaw, f32 *pitch) {
    vu0_v4 pos;
    vu0_v4 off;
    vu0_v4 to;
    struct Moby *skipped[0x80];
    vu0_v4 mpos;
    vu0_v4 v240;
    vu0_v4 v250;
    vu0_v4 v260;
    f32 best_distance;
    void *shooter_pvars;
    struct Moby *target;
    struct Moby *candidate;
    struct Moby *blocker;
    struct DamageRecord *damage;
    s32 skipped_count;
    s32 i;
    s32 j;
    s32 k;
    s32 flag;
    f32 yaw_to;
    f32 pitch_to;
    f32 yaw_error;
    f32 distance;
    f32 d;
    f32 len;
    f32 a;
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
    best_distance = aim_search_range_l03;
    shooter_pvars = shooter->pvar;
    target = 0;
    vec_scale(&off, &h1->body_moby->matrix[2], 0.5f);
    vec_add_ba(&to, &h1->body_moby->position, &off);
    if (coll_line(&to, pp, 6, h1->body_moby, 0) != 0) {
        *pp = coll_hit_point_starship_phoenix[0];
        return 0;
    }
    skipped_count = 0;
    for (i = 0; (candidate = targetable_moby_list_phoenix[i]) != 0; i++) {
        vu0_v4 *hit = coll_hit_point_starship_phoenix;

        if (candidate->state == 0xFE) {
            continue;
        }
        if (candidate->state == 0xFD) {
            continue;
        }
        if (candidate->oclass == 0x1BC3 || candidate->oclass == 0x189B || candidate->oclass == 0x1D3E || candidate->oclass == 0x1A90) {
            continue;
        }
        mpos = candidate->position;
        damage = moby_damage_record(candidate);
        if (damage == 0 || damage->life_state == 3) {
            continue;
        }
        vec_scale(&v240, &candidate->matrix[2], damage->aim_height);
        vec_add_ab(&mpos, &mpos, &v240);
        if (candidate == 0 || candidate->pclass == 0 || ((AutoAimMobyClass *)candidate->pclass)->unk_46 != 5) {
            continue;
        }
        flag = 0;
        yaw_to = fast_atan2(mpos.x - pp->x, mpos.y - pp->y);
        pitch_to = fast_atan2(vec_distance_xy(pp, &mpos), mpos.z - pp->z);
        yaw_error = angle_between(*yaw, yaw_to);
        distance = vec_distance(pp, &mpos);
        if (level_custom_gravity != 0 || (h2 = &hero, h2->gravity_boots_on != 0) || D_L03_001D6740 != 0) {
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
                            flag = 1;
                        }
                    }
                }
            }
        } else {
            if (distance < 2.5f) {
                if (angle_between(h2->body_moby->rotation.z,
                                  fast_atan2(candidate->position.x - h2->pos.x,
                                                candidate->position.y - h2->pos.y)) < DEG_TO_RAD(60.0f)) {
                    if (__builtin_fabsf(pp->z - mpos.z) < 2.0f) {
                        flag = 1;
                    }
                }
            }
        }
        if (flag != 0 && (h4 = &hero, coll_line(pp, &mpos, 6, h4->body_moby, 0) == 0)) {
            *pitch = -pitch_to;
            target = candidate;
            *yaw = yaw_to;
            break;
        }
        if (best_distance < distance && candidate != ((struct Moby **)shooter_pvars)[4]) {
            continue;
        }
        if (aim_search_range_l03 < distance) {
            continue;
        }
        h5 = &hero;
        dir_from_angles(&v240, distance, *yaw, *pitch + h5->ground_pitch * 0.5f);
        vec_add_ab(&v240, &v240, pp);
        a = fast_asin(vec_distance(&v240, &mpos) / (distance + distance));
        a = a + a;
        if (aim_search_cone_degrees_l03 * DEG_TO_RAD(1.0f) < a) {
            damage = moby_damage_record(candidate);
            if (damage != 0) {
                w = damage->radius;
                w *= 0.125f;
                c = fast_asin(w / distance);
                if (w < distance) {
                    a -= c;
                    if (a < 0.0f) {
                        a = 0.0f;
                    }
                }
            }
        }
        if (a < aim_search_cone_degrees_l03 * DEG_TO_RAD(1.0f)) {
            flag = 1;
            v250 = *pp;
            j = 0;
            while (coll_line(&v250, &mpos, 6, shooter, 0) != 0 && ++j < 7) {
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
                    if (blocker == candidate) {
                        break;
                    }
                }
                flag = 0;
                break;
            }
            if (flag != 0) {
                *pitch = -pitch_to;
                best_distance = distance;
                if (yaw_error < DEG_TO_RAD(10.0f)) {
                    *yaw = yaw_to;
                }
                target = candidate;
                if (candidate == ((struct Moby **)shooter_pvars)[4]) {
                    return target;
                }
            }
        }
    }
    /* Gives back the collision of the mobys that were switched off so the line test could pass
       through them. */
    for (k = 0; k < skipped_count; k++) {
        skipped[k]->collision = ((AutoAimMobyClass *)skipped[k]->pclass)->collision;
    }
    return target;
}
/* localdecomp:end func_L03_00372D20 */
