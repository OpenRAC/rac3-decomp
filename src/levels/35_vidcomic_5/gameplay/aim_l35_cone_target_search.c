#include "common.h"
#include "structs/enemy.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_35.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_28.h"
#include "names/levels/level_35.h"
#include "names/levels/level_36.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L35_0037CAB8 */
#include "vu0.h"


__asm__(".extern D_L35_001DE084, 4");
__asm__(".extern D_L35_001DE080, 4");
extern struct Hero hero;
extern f32 aim_cone_search_range;
extern f32 aim_cone_search_angle;
extern s32 level_custom_gravity;
extern s32 gravity_cylinder_mode;
extern struct Moby *aim_search_mobys[];
extern struct Moby *coll_hit_moby[];
extern vu0_v4 vidcomic_coll_hit_point[];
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

/* from its matched twin `aim_cone_target_search` (itself from the draft of `aim_l28_cone_target_search`) */
struct Moby *aim_l35_cone_target_search(struct Moby *shooter, vu0_v4 *origin, f32 *yaw, f32 *pitch) {
    vu0_v4 pos;
    vu0_v4 off;
    vu0_v4 to;
    struct Moby *passed[0x80];
    vu0_v4 moby_pos;
    vu0_v4 v240;
    vu0_v4 v250;
    vu0_v4 v260;
    f32 best_distance;
    void *pvars;
    struct Moby *target;
    struct Moby *moby;
    struct Moby *blocker;
    struct DamageRecord *record;
    s32 passed_count;
    s32 i;
    s32 tries;
    s32 k;
    s32 accept;
    f32 moby_yaw;
    f32 moby_pitch;
    f32 yaw_offset;
    f32 distance;
    f32 d;
    f32 len;
    f32 off_angle;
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
    *pp = *origin;
    best_distance = aim_cone_search_range;
    pvars = shooter->pvar;
    target = 0;
    vec_scale(&off, &h1->body_moby->matrix[2], 0.5f);
    vec_add_ba(&to, &h1->body_moby->position, &off);
    if (coll_line(&to, pp, 6, h1->body_moby, 0) != 0) {
        *pp = vidcomic_coll_hit_point[0];
        return 0;
    }
    passed_count = 0;
    for (i = 0; (moby = aim_search_mobys[i]) != 0; i++) {
        vu0_v4 *hit = vidcomic_coll_hit_point;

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
        record = moby_damage_record(moby);
        if (record == 0 || record->life_state == 3) {
            continue;
        }
        vec_scale(&v240, &moby->matrix[2], record->aim_height);
        vec_add_ab(&moby_pos, &moby_pos, &v240);
        if (moby == 0 || moby->pclass == 0 || ((AimMobyClass *)moby->pclass)->unk_46 != 5) {
            continue;
        }
        accept = 0;
        moby_yaw = fast_atan2(moby_pos.x - pp->x, moby_pos.y - pp->y);
        moby_pitch = fast_atan2(vec_distance_xy(pp, &moby_pos), moby_pos.z - pp->z);
        yaw_offset = angle_between(*yaw, moby_yaw);
        distance = vec_distance(pp, &moby_pos);
        if (level_custom_gravity != 0 || (h2 = &hero, h2->gravity_boots_on != 0) || gravity_cylinder_mode != 0) {
            if (distance < 2.5f) {
                h3 = &hero;
                vec_sub_ab(&v250, &moby->position, &h3->body_moby->position);
                d = vec3_dot(&v250, &h3->body_moby->matrix[2]);
                if (__builtin_fabsf(d) < 2.0f) {
                    vec_scale(&v260, &h3->body_moby->matrix[2], d);
                    vec_sub_ab(&v250, &v250, &v260);
                    w = vec3_dot(&v250, &h3->body_moby->matrix[0]);
                    len = vec_length(&v250);
                    if (len != 0.0f) {
                        if (1.5707964f - fast_asin(w / len) < 1.0471976f) {
                            accept = 1;
                        }
                    }
                }
            }
        } else {
            if (distance < 2.5f) {
                if (angle_between(h2->body_moby->rotation.z,
                                  fast_atan2(moby->position.x - h2->pos.x,
                                                moby->position.y - h2->pos.y)) < 1.0471976f) {
                    if (__builtin_fabsf(pp->z - moby_pos.z) < 2.0f) {
                        accept = 1;
                    }
                }
            }
        }
        if (accept != 0 && (h4 = &hero, coll_line(pp, &moby_pos, 6, h4->body_moby, 0) == 0)) {
            *pitch = -moby_pitch;
            target = moby;
            *yaw = moby_yaw;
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
        vec_add_ab(&v240, &v240, pp);
        off_angle = fast_asin(vec_distance(&v240, &moby_pos) / (distance + distance));
        off_angle = off_angle + off_angle;
        if (aim_cone_search_angle * 0.017453292f < off_angle) {
            record = moby_damage_record(moby);
            if (record != 0) {
                w = record->radius;
                w *= 0.125f;
                c = fast_asin(w / distance);
                if (w < distance) {
                    off_angle -= c;
                    if (off_angle < 0.0f) {
                        off_angle = 0.0f;
                    }
                }
            }
        }
        if (!(off_angle < aim_cone_search_angle * 0.017453292f)) {
            continue;
        }
        accept = 1;
        v250 = *pp;
        tries = 0;
        while (coll_line(&v250, &moby_pos, 6, shooter, 0) != 0 && ++tries < 7) {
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
                if (blocker == moby) {
                    break;
                }
            }
            accept = 0;
            break;
        }
        if (accept != 0) {
            *pitch = -moby_pitch;
            best_distance = distance;
            if (yaw_offset < 0.17453292f) {
                *yaw = moby_yaw;
            }
            target = moby;
            if (moby == ((struct Moby **)pvars)[4]) {
                return target;
            }
        }
    }
    /* Restore the collision switched off to trace through these mobys. */
    for (k = 0; k < passed_count; k++) {
        passed[k]->collision = ((AimMobyClass *)passed[k]->pclass)->collision;
    }
    return target;
}
/* localdecomp:end func_L35_0037CAB8 */
