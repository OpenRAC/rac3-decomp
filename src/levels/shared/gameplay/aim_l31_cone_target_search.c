#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_31.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_31.h"
#include "names/levels/level_36.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L31_0037DBE8 */
#include "vu0.h"
typedef struct {
    u8 pad0[0xA];
    u8 xA;
    u8 padB[0xE - 0xB];
    u8 xE;
    u8 padF;
    f32 x10;
} S_372D20r;

typedef struct {
    u8 pad0[0x10];
    void *x10;
    u8 pad14[0x46 - 0x14];
    u8 x46;
} AimMobyClass;

typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 x20;
    u8 pad21[0x24 - 0x21];
    AimMobyClass *x24;
    u8 pad28[0x68 - 0x28];
    void *x68;
    u8 pad6C[0x98 - 0x6C];
    void *x98;
    u8 pad9C[0xAA - 0x9C];
    s16 xAA;
    u8 padAC[0xC0 - 0xAC];
    vu0_v4 xC0;
    vu0_v4 xD0;
    vu0_v4 xE0;
    f32 xF0;
    f32 xF4;
    f32 xF8;
} S_372D20m;

__asm__(".extern D_L31_001DDFA4, 4");
__asm__(".extern D_L31_001DDFA0, 4");
extern u8 hero[];
extern f32 aim_cone_search_range;
extern f32 aim_cone_search_angle;
extern s32 level_custom_gravity;
extern s32 gravity_cylinder_mode;
extern S_372D20m *aim_search_mobys[];
extern S_372D20m *coll_hit_moby[];
extern vu0_v4 coll_hit_point_vidcomic_l31[];
extern void vec_scale(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern S_372D20r *moby_damage_record(void *);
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
S_372D20m *aim_l31_cone_target_search(S_372D20m *shooter, vu0_v4 *origin, f32 *yaw, f32 *pitch) {
    vu0_v4 eye;
    vu0_v4 hero_offset;
    vu0_v4 hero_point;
    S_372D20m *passed[0x80];
    vu0_v4 target_pos;
    vu0_v4 v240;
    vu0_v4 v250;
    vu0_v4 v260;
    f32 best_distance;
    void *x68;
    S_372D20m *target;
    S_372D20m *candidate;
    S_372D20m *blocker;
    S_372D20r *damage_record;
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
    u8 *h1;
    u8 *h2;
    u8 *h3;
    u8 *h4;
    u8 *h5;

    pp = &eye;
    h1 = hero;
    *pp = *origin;
    best_distance = aim_cone_search_range;
    x68 = shooter->x68;
    target = 0;
    vec_scale(&hero_offset, &(*(S_372D20m **)(h1 + 0x25C0))->xE0, 0.5f);
    vec_add_ba(&hero_point, &(*(S_372D20m **)(h1 + 0x25C0))->pos, &hero_offset);
    if (coll_line(&hero_point, pp, 6, *(S_372D20m **)(h1 + 0x25C0), 0) != 0) {
        *pp = coll_hit_point_vidcomic_l31[0];
        return 0;
    }
    passed_count = 0;
    for (i = 0; (candidate = aim_search_mobys[i]) != 0; i++) {
        vu0_v4 *hit = coll_hit_point_vidcomic_l31;

        if (candidate->x20 == 0xFE) {
            continue;
        }
        if (candidate->x20 == 0xFD) {
            continue;
        }
        if (candidate->xAA == 0x1BC3 || candidate->xAA == 0x189B || candidate->xAA == 0x1D3E || candidate->xAA == 0x1A90) {
            continue;
        }
        target_pos = candidate->pos;
        damage_record = moby_damage_record(candidate);
        if (damage_record == 0 || damage_record->xE == 3) {
            continue;
        }
        vec_scale(&v240, &candidate->xE0, damage_record->x10);
        vec_add_ab(&target_pos, &target_pos, &v240);
        if (candidate == 0 || candidate->x24 == 0 || candidate->x24->x46 != 5) {
            continue;
        }
        ok = 0;
        target_yaw = fast_atan2(target_pos.x - pp->x, target_pos.y - pp->y);
        target_pitch = fast_atan2(vec_distance_xy(pp, &target_pos), target_pos.z - pp->z);
        yaw_error = angle_between(*yaw, target_yaw);
        distance = vec_distance(pp, &target_pos);
        if (level_custom_gravity != 0 || (h2 = hero, *(s16 *)(h2 + 0x368) != 0) || gravity_cylinder_mode != 0) {
            if (distance < 2.5f) {
                h3 = hero;
                vec_sub_ab(&v250, &candidate->pos, &(*(S_372D20m **)(h3 + 0x25C0))->pos);
                d = vec3_dot(&v250, &(*(S_372D20m **)(h3 + 0x25C0))->xE0);
                if (__builtin_fabsf(d) < 2.0f) {
                    vec_scale(&v260, &(*(S_372D20m **)(h3 + 0x25C0))->xE0, d);
                    vec_sub_ab(&v250, &v250, &v260);
                    w = vec3_dot(&v250, &(*(S_372D20m **)(h3 + 0x25C0))->xC0);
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
                if (angle_between((*(S_372D20m **)(h2 + 0x25C0))->xF8,
                                  fast_atan2(candidate->pos.x - *(f32 *)(h2 + 0x80),
                                                candidate->pos.y - *(f32 *)(h2 + 0x84))) < 1.0471976f) {
                    if (__builtin_fabsf(pp->z - target_pos.z) < 2.0f) {
                        ok = 1;
                    }
                }
            }
        }
        if (ok != 0 && (h4 = hero, coll_line(pp, &target_pos, 6, *(S_372D20m **)(h4 + 0x25C0), 0) == 0)) {
            *pitch = -target_pitch;
            target = candidate;
            *yaw = target_yaw;
            break;
        }
        if (best_distance < distance && candidate != ((S_372D20m **)x68)[4]) {
            continue;
        }
        if (aim_cone_search_range < distance) {
            continue;
        }
        h5 = hero;
        dir_from_angles(&v240, distance, *yaw, *pitch + *(f32 *)(h5 + 0x344) * 0.5f);
        vec_add_ab(&v240, &v240, pp);
        cone_angle = fast_asin(vec_distance(&v240, &target_pos) / (distance + distance));
        cone_angle = cone_angle + cone_angle;
        if (aim_cone_search_angle * 0.017453292f < cone_angle) {
            damage_record = moby_damage_record(candidate);
            if (damage_record != 0) {
                w = damage_record->xA;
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
                if (blocker->xAA == 0x1BC3 || blocker->xAA == 0x189B || blocker->xAA == 0x1D3E) {
                    passed[passed_count++] = blocker;
                    blocker->x98 = 0;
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
            if (candidate == ((S_372D20m **)x68)[4]) {
                return target;
            }
        }
    }
    /* Objects the line of sight passed through had their +0x98 field cleared; put it back. */
    for (k = 0; k < passed_count; k++) {
        passed[k]->x98 = passed[k]->x24->x10;
    }
    return target;
}
/* localdecomp:end func_L31_0037DBE8 */
