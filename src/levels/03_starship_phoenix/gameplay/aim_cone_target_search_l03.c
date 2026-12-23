#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_03.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/level_36.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L03_00372D20 */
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
} AutoAimMobyClass;

typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 x20;
    u8 pad21[0x24 - 0x21];
    AutoAimMobyClass *x24;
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

__asm__(".extern D_L03_001DDBA4, 4");
__asm__(".extern D_L03_001DDBA0, 4");
extern u8 hero[];
extern f32 aim_search_range_l03;
extern f32 aim_search_cone_degrees_l03;
extern s32 level_custom_gravity;
extern s32 D_L03_001D6740;
extern S_372D20m *targetable_moby_list_phoenix[];
extern S_372D20m *coll_hit_moby[];
extern vu0_v4 coll_hit_point_starship_phoenix[];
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
/* Picks the moby the hero's aim should lock on to: the nearest one inside an aim cone with a
   clear line from the start point, or one at very close range. Writes the yaw and pitch towards
   it and returns it, or 0. */
S_372D20m *aim_cone_target_search_l03(S_372D20m *shooter, vu0_v4 *from, f32 *yaw, f32 *pitch) {
    vu0_v4 pos;
    vu0_v4 off;
    vu0_v4 to;
    S_372D20m *skipped[0x80];
    vu0_v4 mpos;
    vu0_v4 v240;
    vu0_v4 v250;
    vu0_v4 v260;
    f32 best_distance;
    void *shooter_pvars;
    S_372D20m *target;
    S_372D20m *candidate;
    S_372D20m *blocker;
    S_372D20r *damage;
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
    u8 *h1;
    u8 *h2;
    u8 *h3;
    u8 *h4;
    u8 *h5;

    pp = &pos;
    h1 = hero;
    *pp = *from;
    best_distance = aim_search_range_l03;
    shooter_pvars = shooter->x68;
    target = 0;
    vec_scale(&off, &(*(S_372D20m **)(h1 + 0x25C0))->xE0, 0.5f);
    vec_add_ba(&to, &(*(S_372D20m **)(h1 + 0x25C0))->pos, &off);
    if (coll_line(&to, pp, 6, *(S_372D20m **)(h1 + 0x25C0), 0) != 0) {
        *pp = coll_hit_point_starship_phoenix[0];
        return 0;
    }
    skipped_count = 0;
    for (i = 0; (candidate = targetable_moby_list_phoenix[i]) != 0; i++) {
        vu0_v4 *hit = coll_hit_point_starship_phoenix;

        if (candidate->x20 == 0xFE) {
            continue;
        }
        if (candidate->x20 == 0xFD) {
            continue;
        }
        if (candidate->xAA == 0x1BC3 || candidate->xAA == 0x189B || candidate->xAA == 0x1D3E || candidate->xAA == 0x1A90) {
            continue;
        }
        mpos = candidate->pos;
        damage = moby_damage_record(candidate);
        if (damage == 0 || damage->xE == 3) {
            continue;
        }
        vec_scale(&v240, &candidate->xE0, damage->x10);
        vec_add_ab(&mpos, &mpos, &v240);
        if (candidate == 0 || candidate->x24 == 0 || candidate->x24->x46 != 5) {
            continue;
        }
        flag = 0;
        yaw_to = fast_atan2(mpos.x - pp->x, mpos.y - pp->y);
        pitch_to = fast_atan2(vec_distance_xy(pp, &mpos), mpos.z - pp->z);
        yaw_error = angle_between(*yaw, yaw_to);
        distance = vec_distance(pp, &mpos);
        if (level_custom_gravity != 0 || (h2 = hero, *(s16 *)(h2 + 0x368) != 0) || D_L03_001D6740 != 0) {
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
                            flag = 1;
                        }
                    }
                }
            }
        } else {
            if (distance < 2.5f) {
                if (angle_between((*(S_372D20m **)(h2 + 0x25C0))->xF8,
                                  fast_atan2(candidate->pos.x - *(f32 *)(h2 + 0x80),
                                                candidate->pos.y - *(f32 *)(h2 + 0x84))) < 1.0471976f) {
                    if (__builtin_fabsf(pp->z - mpos.z) < 2.0f) {
                        flag = 1;
                    }
                }
            }
        }
        if (flag != 0 && (h4 = hero, coll_line(pp, &mpos, 6, *(S_372D20m **)(h4 + 0x25C0), 0) == 0)) {
            *pitch = -pitch_to;
            target = candidate;
            *yaw = yaw_to;
            break;
        }
        if (best_distance < distance && candidate != ((S_372D20m **)shooter_pvars)[4]) {
            continue;
        }
        if (aim_search_range_l03 < distance) {
            continue;
        }
        h5 = hero;
        dir_from_angles(&v240, distance, *yaw, *pitch + *(f32 *)(h5 + 0x344) * 0.5f);
        vec_add_ab(&v240, &v240, pp);
        a = fast_asin(vec_distance(&v240, &mpos) / (distance + distance));
        a = a + a;
        if (aim_search_cone_degrees_l03 * 0.017453292f < a) {
            damage = moby_damage_record(candidate);
            if (damage != 0) {
                w = damage->xA;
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
        if (!(a < aim_search_cone_degrees_l03 * 0.017453292f)) {
            continue;
        }
        flag = 1;
        v250 = *pp;
        j = 0;
        while (coll_line(&v250, &mpos, 6, shooter, 0) != 0 && ++j < 7) {
            blocker = coll_hit_moby[0];
            if (blocker != 0) {
                if (blocker->xAA == 0x1BC3 || blocker->xAA == 0x189B || blocker->xAA == 0x1D3E) {
                    skipped[skipped_count++] = blocker;
                    blocker->x98 = 0;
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
            if (yaw_error < 0.17453292f) {
                *yaw = yaw_to;
            }
            target = candidate;
            if (candidate == ((S_372D20m **)shooter_pvars)[4]) {
                return target;
            }
        }
    }
    /* Gives back the collision of the mobys that were switched off so the line test could pass
       through them. */
    for (k = 0; k < skipped_count; k++) {
        skipped[k]->x98 = skipped[k]->x24->x10;
    }
    return target;
}
/* localdecomp:end func_L03_00372D20 */
