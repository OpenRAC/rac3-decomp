#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L07_0037F620 */
#include "vu0.h"
typedef struct {
    u8 pad0[0xA];
    u8 xA;
    u8 padB[0xE - 0xB];
    u8 xE;
    u8 padF;
    f32 x10;
} S_37F620r;

typedef struct {
    u8 pad0[0x10];
    void *x10;
    u8 pad14[0x46 - 0x14];
    u8 x46;
} AimTargetClassView;

typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 x20;
    u8 pad21[0x24 - 0x21];
    AimTargetClassView *x24;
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
} S_37F620m;

__asm__(".extern D_L07_001DDBF4, 4");
__asm__(".extern D_L07_001DDBF0, 4");
extern u8 hero[];
extern f32 aim_search_range_annihilation;
extern f32 aim_search_cone_angle_annihilation;
extern s32 level_custom_gravity_annihilation;
extern s32 gravity_cylinder_mode_annihilation;
extern S_37F620m *attack_target_mobys[];
extern S_37F620m *annihilation_line_hit_moby[];
extern vu0_v4 annihilation_collision_hit_position[];
extern void vec_scale(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern S_37F620r *moby_damage_record(void *);
extern f32 fast_atan2(f32, f32);
extern f32 vec_distance_xy(void *, void *);
extern f32 angle_between(f32, f32);
extern f32 vec_distance(void *, void *);
extern f32 vec3_dot(void *, void *);
extern f32 vec_length(void *);
extern f32 fast_asin(f32);
extern void dir_from_angles(void *, f32, f32, f32);

/* Adapted from the level 20 sibling, `auto_l20_aim_find_target`. */
/* Auto-aim: from a point and a yaw and pitch, picks the best visible target moby, preferring one
   right beside the hero, otherwise the nearest near the aim direction. Writes the yaw and pitch
   towards it and returns it, or 0; if the start point is behind a wall it moves the point to the
   wall and returns 0. */
S_37F620m *aim_cone_target_search_annihilation(S_37F620m *shooter, vu0_v4 *start, f32 *yaw, f32 *pitch) {
    vu0_v4 pos;
    vu0_v4 off;
    vu0_v4 to;
    S_37F620m *ignored[0x80];
    vu0_v4 mpos;
    vu0_v4 v240;
    vu0_v4 v250;
    vu0_v4 v260;
    f32 best;
    void *vars;
    S_37F620m *best_target;
    S_37F620m *m;
    S_37F620m *o;
    S_37F620r *r;
    s32 n;
    s32 i;
    s32 j;
    s32 flag;
    f32 target_yaw;
    f32 target_pitch;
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
    *pp = *start;
    best = aim_search_range_annihilation;
    vars = shooter->x68;
    best_target = 0;
    vec_scale(&off, &(*(S_37F620m **)(h1 + 0x25C0))->xE0, 0.5f);
    vec_add_ba(&to, &(*(S_37F620m **)(h1 + 0x25C0))->pos, &off);
    if (coll_line(&to, pp, 6, *(S_37F620m **)(h1 + 0x25C0), 0) != 0) {
        *pp = annihilation_collision_hit_position[0];
        return 0;
    }
    n = 0;
    for (i = 0; (m = attack_target_mobys[i]) != 0; i++) {
        vu0_v4 *hit = annihilation_collision_hit_position;

        if (m->x20 == 0xFE) {
            continue;
        }
        if (m->x20 == 0xFD) {
            continue;
        }
        if (m->xAA == 0x1BC3 || m->xAA == 0x189B || m->xAA == 0x1D3E || m->xAA == 0x1A90) {
            continue;
        }
        mpos = m->pos;
        r = moby_damage_record(m);
        if (r == 0 || r->xE == 3) {
            continue;
        }
        vec_scale(&v240, &m->xE0, r->x10);
        vec_add_ab(&mpos, &mpos, &v240);
        if (m == 0 || m->x24 == 0 || m->x24->x46 != 5) {
            continue;
        }
        flag = 0;
        target_yaw = fast_atan2(mpos.x - pp->x, mpos.y - pp->y);
        target_pitch = fast_atan2(vec_distance_xy(pp, &mpos), mpos.z - pp->z);
        yaw_error = angle_between(*yaw, target_yaw);
        distance = vec_distance(pp, &mpos);
        if (level_custom_gravity_annihilation != 0 || (h2 = hero, *(s16 *)(h2 + 0x368) != 0) || gravity_cylinder_mode_annihilation != 0) {
            if (distance < 2.5f) {
                h3 = hero;
                vec_sub_ab(&v250, &m->pos, &(*(S_37F620m **)(h3 + 0x25C0))->pos);
                d = vec3_dot(&v250, &(*(S_37F620m **)(h3 + 0x25C0))->xE0);
                if (fabs_asm(d) < 2.0f) {
                    vec_scale(&v260, &(*(S_37F620m **)(h3 + 0x25C0))->xE0, d);
                    vec_sub_ab(&v250, &v250, &v260);
                    w = vec3_dot(&v250, &(*(S_37F620m **)(h3 + 0x25C0))->xC0);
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
                if (angle_between((*(S_37F620m **)(h2 + 0x25C0))->xF8,
                                  fast_atan2(m->pos.x - *(f32 *)(h2 + 0x80),
                                                m->pos.y - *(f32 *)(h2 + 0x84))) < 1.0471976f) {
                    if (fabs_asm(pp->z - mpos.z) < 2.0f) {
                        flag = 1;
                    }
                }
            }
        }
        if (flag != 0 && (h4 = hero, coll_line(pp, &mpos, 6, *(S_37F620m **)(h4 + 0x25C0), 0) == 0)) {
            *pitch = -target_pitch;
            best_target = m;
            *yaw = target_yaw;
            break;
        }
        if (best < distance && m != ((S_37F620m **)vars)[4]) {
            continue;
        }
        if (aim_search_range_annihilation < distance) {
            continue;
        }
        h5 = hero;
        dir_from_angles(&v240, distance, *yaw, *pitch + *(f32 *)(h5 + 0x344) * 0.5f);
        vec_add_ab(&v240, &v240, pp);
        a = fast_asin(vec_distance(&v240, &mpos) / (distance + distance));
        a = a + a;
        if (aim_search_cone_angle_annihilation * 0.017453292f < a) {
            r = moby_damage_record(m);
            if (r != 0) {
                w = r->xA;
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
        if (!(a < aim_search_cone_angle_annihilation * 0.017453292f)) {
            continue;
        }
        flag = 1;
        v250 = *pp;
        j = 0;
        while (coll_line(&v250, &mpos, 6, shooter, 0) != 0 && ++j < 7) {
            o = annihilation_line_hit_moby[0];
            if (o != 0) {
                if (o->xAA == 0x1BC3 || o->xAA == 0x189B || o->xAA == 0x1D3E) {
                    ignored[n++] = o;
                    o->x98 = 0;
                    if (n >= 0x80) {
                        break;
                    }
                    v250 = *hit;
                    continue;
                }
                if (o == m) {
                    break;
                }
            }
            flag = 0;
            break;
        }
        if (flag != 0) {
            *pitch = -target_pitch;
            best = distance;
            if (yaw_error < 0.17453292f) {
                *yaw = target_yaw;
            }
            best_target = m;
            if (m == ((S_37F620m **)vars)[4]) {
                goto done;
            }
        }
    }
    if (n > 0) {
        s32 remaining = n;
        S_37F620m **slot = ignored;
        do {
            S_37F620m *entry = *slot++;
            entry->x98 = entry->x24->x10;
        } while (--remaining != 0);
    }
done:
    return best_target;
}
/* localdecomp:end func_L07_0037F620 */
