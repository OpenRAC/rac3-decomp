#include "common.h"
#include "structs/enemy.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_06.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_06.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l06_001e8458.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L06_00382410 */
#include "vu0.h"


__asm__(".extern D_L06_001DD944, 4");
__asm__(".extern D_L06_001DD940, 4");
extern struct Hero hero;
extern f32 auto_aim_max_distance;
extern f32 auto_aim_max_angle_degrees;
extern s32 D_L06_001D673C;
extern s32 D_L06_001D6740;
extern struct Moby *auto_aim_candidate_mobys[];
extern struct Moby *coll_hit_moby[];
extern vu0_v4 coll_hit_point_phoenix_attack[];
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

/* Auto-aim target search: looks for the best enemy to aim at from the point from, within a
   maximum distance and angle and with a clear line of sight. Returns the target or 0, and on
   success writes its direction to *yaw and *pitch. */
struct Moby *auto_l06_aim_find_target(struct Moby *self, vu0_v4 *from, f32 *yaw, f32 *pitch) {
    vu0_v4 pos;
    vu0_v4 half_height;
    vu0_v4 to;
    struct Moby *skipped[0x80];
    vu0_v4 moby_pos;
    vu0_v4 v240;
    vu0_v4 v250;
    vu0_v4 v260;
    f32 best_distance;
    void *x68;
    struct Moby *target;
    struct Moby *moby;
    struct Moby *blocker;
    struct DamageRecord *damage_record;
    s32 skipped_count;
    s32 i;
    s32 j;
    s32 k;
    s32 usable;
    f32 target_yaw;
    f32 target_pitch;
    f32 yaw_diff;
    f32 dist;
    f32 d;
    f32 len;
    f32 aim_error;
    f32 w;
    f32 c;
    vu0_v4 *origin;
    struct Hero *h1;
    struct Hero *h2;
    struct Hero *h3;
    struct Hero *h4;
    struct Hero *h5;

    origin = &pos;
    h1 = &hero;
    *origin = *from;
    best_distance = auto_aim_max_distance;
    x68 = self->pvar;
    target = 0;
    vec_scale(&half_height, &h1->body_moby->matrix[2], 0.5f);
    vec_add_ba(&to, &h1->body_moby->position, &half_height);
    if (coll_line(&to, origin, 6, h1->body_moby, 0) != 0) {
        *origin = coll_hit_point_phoenix_attack[0];
        return 0;
    }
    skipped_count = 0;
    for (i = 0; (moby = auto_aim_candidate_mobys[i]) != 0; i++) {
        vu0_v4 *hit = coll_hit_point_phoenix_attack;

        if (moby->state == 0xFE) {
            continue;
        }
        if (moby->state == 0xFD) {
            continue;
        }
        if (moby->oclass == 0x1BC3 || moby->oclass == 0x189B || moby->oclass == 0x1D3E || moby->oclass == 0x1A90) {
            continue;
        }
        moby_pos = moby->position;
        damage_record = moby_damage_record(moby);
        if (damage_record == 0 || damage_record->life_state == 3) {
            continue;
        }
        vec_scale(&v240, &moby->matrix[2], damage_record->aim_height);
        vec_add_ab(&moby_pos, &moby_pos, &v240);
        if (moby == 0 || moby->pclass == 0 || ((AutoAimMobyClass *)moby->pclass)->unk_46 != 5) {
            continue;
        }
        usable = 0;
        target_yaw = fast_atan2(moby_pos.x - origin->x, moby_pos.y - origin->y);
        target_pitch = fast_atan2(vec_distance_xy(origin, &moby_pos), moby_pos.z - origin->z);
        yaw_diff = angle_between(*yaw, target_yaw);
        dist = vec_distance(origin, &moby_pos);
        if (D_L06_001D673C != 0 || (h2 = &hero, h2->gravity_boots_on != 0) || D_L06_001D6740 != 0) {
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
                            usable = 1;
                        }
                    }
                }
            }
        } else {
            if (dist < 2.5f) {
                if (angle_between(h2->body_moby->rotation.z,
                                  fast_atan2(moby->position.x - h2->pos.x,
                                                moby->position.y - h2->pos.y)) < DEG_TO_RAD(60.0f)) {
                    if (__builtin_fabsf(origin->z - moby_pos.z) < 2.0f) {
                        usable = 1;
                    }
                }
            }
        }
        if (usable != 0 && (h4 = &hero, coll_line(origin, &moby_pos, 6, h4->body_moby, 0) == 0)) {
            *pitch = -target_pitch;
            target = moby;
            *yaw = target_yaw;
            break;
        }
        if (best_distance < dist && moby != ((struct Moby **)x68)[4]) {
            continue;
        }
        if (auto_aim_max_distance < dist) {
            continue;
        }
        h5 = &hero;
        dir_from_angles(&v240, dist, *yaw, *pitch + h5->ground_pitch * 0.5f);
        vec_add_ab(&v240, &v240, origin);
        aim_error = fast_asin(vec_distance(&v240, &moby_pos) / (dist + dist));
        aim_error = aim_error + aim_error;
        if (auto_aim_max_angle_degrees * DEG_TO_RAD(1.0f) < aim_error) {
            damage_record = moby_damage_record(moby);
            if (damage_record != 0) {
                w = damage_record->radius;
                w *= 0.125f;
                c = fast_asin(w / dist);
                if (w < dist) {
                    aim_error -= c;
                    if (aim_error < 0.0f) {
                        aim_error = 0.0f;
                    }
                }
            }
        }
        if (aim_error < auto_aim_max_angle_degrees * DEG_TO_RAD(1.0f)) {
            usable = 1;
            v250 = *origin;
            j = 0;
            while (coll_line(&v250, &moby_pos, 6, self, 0) != 0 && ++j < 7) {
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
                usable = 0;
                break;
            }
            if (usable != 0) {
                *pitch = -target_pitch;
                best_distance = dist;
                if (yaw_diff < DEG_TO_RAD(10.0f)) {
                    *yaw = target_yaw;
                }
                target = moby;
                if (moby == ((struct Moby **)x68)[4]) {
                    return target;
                }
            }
        }
    }
    for (k = 0; k < skipped_count; k++) {
        skipped[k]->collision = ((AutoAimMobyClass *)skipped[k]->pclass)->collision;
    }
    return target;
}
/* localdecomp:end func_L06_00382410 */
