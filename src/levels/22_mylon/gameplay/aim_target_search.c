#include "common.h"
#include "structs/enemy.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_22.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_22.h"
#include "names/levels/level_36.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L22_00384320 */
#include "vu0.h"


__asm__(".extern D_L22_001DDAB4, 4");
__asm__(".extern D_L22_001DDAB0, 4");
extern struct Hero hero;
extern f32 aim_target_max_distance_mylon;
extern f32 aim_target_max_angle_degrees_mylon;
extern s32 D_L22_001D673C;
extern s32 D_L22_001D6740;
extern struct Moby *targetable_moby_list_mylon[];
extern struct Moby *coll_hit_moby[];
extern vu0_v4 coll_hit_point_mylon[];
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
struct Moby *aim_target_search(struct Moby *shooter, vu0_v4 *from, f32 *yaw, f32 *pitch) {
    vu0_v4 pos;
    vu0_v4 off;
    vu0_v4 to;
    struct Moby *passed_through[0x80];
    vu0_v4 target_pos;
    vu0_v4 v240;
    vu0_v4 v250;
    vu0_v4 v260;
    f32 best_dist;
    void *x68;
    struct Moby *found;
    struct Moby *candidate;
    struct Moby *o;
    struct DamageRecord *damage_record;
    s32 passed_count;
    s32 i;
    s32 j;
    s32 k;
    s32 flag;
    f32 ay;
    f32 ap;
    f32 dy;
    f32 dist;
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
    best_dist = aim_target_max_distance_mylon;
    x68 = shooter->pvar;
    found = 0;
    vec_scale(&off, &h1->body_moby->matrix[2], 0.5f);
    vec_add_ba(&to, &h1->body_moby->position, &off);
    if (coll_line(&to, pp, 6, h1->body_moby, 0) != 0) {
        *pp = coll_hit_point_mylon[0];
        return 0;
    }
    passed_count = 0;
    for (i = 0; (candidate = targetable_moby_list_mylon[i]) != 0; i++) {
        vu0_v4 *hit = coll_hit_point_mylon;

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
        if (candidate == 0 || candidate->pclass == 0 || ((AutoAimMobyClass *)candidate->pclass)->unk_46 != 5) {
            continue;
        }
        flag = 0;
        ay = fast_atan2(target_pos.x - pp->x, target_pos.y - pp->y);
        ap = fast_atan2(vec_distance_xy(pp, &target_pos), target_pos.z - pp->z);
        dy = angle_between(*yaw, ay);
        dist = vec_distance(pp, &target_pos);
        if (D_L22_001D673C != 0 || (h2 = &hero, h2->gravity_boots_on != 0) || D_L22_001D6740 != 0) {
            if (dist < 2.5f) {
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
            if (dist < 2.5f) {
                if (angle_between(h2->body_moby->rotation.z,
                                  fast_atan2(candidate->position.x - h2->pos.x,
                                                candidate->position.y - h2->pos.y)) < DEG_TO_RAD(60.0f)) {
                    if (__builtin_fabsf(pp->z - target_pos.z) < 2.0f) {
                        flag = 1;
                    }
                }
            }
        }
        if (flag != 0 && (h4 = &hero, coll_line(pp, &target_pos, 6, h4->body_moby, 0) == 0)) {
            *pitch = -ap;
            found = candidate;
            *yaw = ay;
            break;
        }
        if (best_dist < dist && candidate != ((struct Moby **)x68)[4]) {
            continue;
        }
        if (aim_target_max_distance_mylon < dist) {
            continue;
        }
        h5 = &hero;
        dir_from_angles(&v240, dist, *yaw, *pitch + h5->ground_pitch * 0.5f);
        vec_add_ab(&v240, &v240, pp);
        a = fast_asin(vec_distance(&v240, &target_pos) / (dist + dist));
        a = a + a;
        if (aim_target_max_angle_degrees_mylon * DEG_TO_RAD(1.0f) < a) {
            damage_record = moby_damage_record(candidate);
            if (damage_record != 0) {
                w = damage_record->radius;
                w *= 0.125f;
                c = fast_asin(w / dist);
                if (w < dist) {
                    a -= c;
                    if (a < 0.0f) {
                        a = 0.0f;
                    }
                }
            }
        }
        if (a < aim_target_max_angle_degrees_mylon * DEG_TO_RAD(1.0f)) {
            flag = 1;
            v250 = *pp;
            j = 0;
            while (coll_line(&v250, &target_pos, 6, shooter, 0) != 0 && ++j < 7) {
                o = coll_hit_moby[0];
                if (o != 0) {
                    if (o->oclass == 0x1BC3 || o->oclass == 0x189B || o->oclass == 0x1D3E) {
                        passed_through[passed_count++] = o;
                        o->collision = 0;
                        if (passed_count >= 0x80) {
                            break;
                        }
                        v250 = *hit;
                        continue;
                    }
                    if (o == candidate) {
                        break;
                    }
                }
                flag = 0;
                break;
            }
            if (flag != 0) {
                *pitch = -ap;
                best_dist = dist;
                if (dy < DEG_TO_RAD(10.0f)) {
                    *yaw = ay;
                }
                found = candidate;
                if (candidate == ((struct Moby **)x68)[4]) {
                    return found;
                }
            }
        }
    }
    for (k = 0; k < passed_count; k++) {
        passed_through[k]->collision = ((AutoAimMobyClass *)passed_through[k]->pclass)->collision;
    }
    return found;
}
/* localdecomp:end func_L22_00384320 */
