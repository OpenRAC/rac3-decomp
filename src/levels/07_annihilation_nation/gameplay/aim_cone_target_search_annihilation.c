#include "common.h"
#include "structs/enemy.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_0037F620 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x10];
    void *collision;
    u8 pad14[0x46 - 0x14];
    u8 unk_46;
} AimTargetClassView;


__asm__(".extern D_L07_001DDBF4, 4");
__asm__(".extern D_L07_001DDBF0, 4");
extern struct Hero hero;
extern f32 aim_search_range_annihilation;
extern f32 aim_search_cone_angle_annihilation;
extern s32 level_custom_gravity_annihilation;
extern s32 gravity_cylinder_mode_annihilation;
extern struct Moby *attack_target_mobys[];
extern struct Moby *annihilation_line_hit_moby[];
extern vu0_v4 annihilation_collision_hit_position[];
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

/* Adapted from the level 20 sibling, `auto_l20_aim_find_target`. */
/* Auto-aim: from a point and a yaw and pitch, picks the best visible target moby, preferring one
   right beside the hero, otherwise the nearest near the aim direction. Writes the yaw and pitch
   towards it and returns it, or 0; if the start point is behind a wall it moves the point to the
   wall and returns 0. */
struct Moby *aim_cone_target_search_annihilation(struct Moby *shooter, vu0_v4 *start, f32 *yaw, f32 *pitch) {
    vu0_v4 pos;
    vu0_v4 off;
    vu0_v4 to;
    struct Moby *ignored[0x80];
    vu0_v4 mpos;
    vu0_v4 v240;
    vu0_v4 v250;
    vu0_v4 v260;
    f32 best;
    void *vars;
    struct Moby *best_target;
    struct Moby *m;
    struct Moby *o;
    struct DamageRecord *r;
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
    struct Hero *h1;
    struct Hero *h2;
    struct Hero *h3;
    struct Hero *h4;
    struct Hero *h5;

    pp = &pos;
    h1 = &hero;
    *pp = *start;
    best = aim_search_range_annihilation;
    vars = shooter->pvar;
    best_target = 0;
    vec_scale(&off, &h1->body_moby->matrix[2], 0.5f);
    vec_add_ba(&to, &h1->body_moby->position, &off);
    if (coll_line(&to, pp, 6, h1->body_moby, 0) != 0) {
        *pp = annihilation_collision_hit_position[0];
        return 0;
    }
    n = 0;
    for (i = 0; (m = attack_target_mobys[i]) != 0; i++) {
        vu0_v4 *hit = annihilation_collision_hit_position;

        if (m->state == 0xFE) {
            continue;
        }
        if (m->state == 0xFD) {
            continue;
        }
        if (m->oclass == 0x1BC3 || m->oclass == 0x189B || m->oclass == 0x1D3E || m->oclass == 0x1A90) {
            continue;
        }
        mpos = m->position;
        r = moby_damage_record(m);
        if (r == 0 || r->life_state == 3) {
            continue;
        }
        vec_scale(&v240, &m->matrix[2], r->aim_height);
        vec_add_ab(&mpos, &mpos, &v240);
        if (m == 0 || m->pclass == 0 || ((AimTargetClassView *)m->pclass)->unk_46 != 5) {
            continue;
        }
        flag = 0;
        target_yaw = fast_atan2(mpos.x - pp->x, mpos.y - pp->y);
        target_pitch = fast_atan2(vec_distance_xy(pp, &mpos), mpos.z - pp->z);
        yaw_error = angle_between(*yaw, target_yaw);
        distance = vec_distance(pp, &mpos);
        if (level_custom_gravity_annihilation != 0 || (h2 = &hero, h2->gravity_boots_on != 0) || gravity_cylinder_mode_annihilation != 0) {
            if (distance < 2.5f) {
                h3 = &hero;
                vec_sub_ab(&v250, &m->position, &h3->body_moby->position);
                d = vec3_dot(&v250, &h3->body_moby->matrix[2]);
                if (fabs_asm(d) < 2.0f) {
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
                                  fast_atan2(m->position.x - h2->pos.x,
                                                m->position.y - h2->pos.y)) < DEG_TO_RAD(60.0f)) {
                    if (fabs_asm(pp->z - mpos.z) < 2.0f) {
                        flag = 1;
                    }
                }
            }
        }
        if (flag != 0 && (h4 = &hero, coll_line(pp, &mpos, 6, h4->body_moby, 0) == 0)) {
            *pitch = -target_pitch;
            best_target = m;
            *yaw = target_yaw;
            break;
        }
        if (best < distance && m != ((struct Moby **)vars)[4]) {
            continue;
        }
        if (aim_search_range_annihilation < distance) {
            continue;
        }
        h5 = &hero;
        dir_from_angles(&v240, distance, *yaw, *pitch + h5->ground_pitch * 0.5f);
        vec_add_ab(&v240, &v240, pp);
        a = fast_asin(vec_distance(&v240, &mpos) / (distance + distance));
        a = a + a;
        if (aim_search_cone_angle_annihilation * DEG_TO_RAD(1.0f) < a) {
            r = moby_damage_record(m);
            if (r != 0) {
                w = r->radius;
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
        if (a < aim_search_cone_angle_annihilation * DEG_TO_RAD(1.0f)) {
            flag = 1;
            v250 = *pp;
            j = 0;
            while (coll_line(&v250, &mpos, 6, shooter, 0) != 0 && ++j < 7) {
                o = annihilation_line_hit_moby[0];
                if (o != 0) {
                    if (o->oclass == 0x1BC3 || o->oclass == 0x189B || o->oclass == 0x1D3E) {
                        ignored[n++] = o;
                        o->collision = 0;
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
                if (yaw_error < DEG_TO_RAD(10.0f)) {
                    *yaw = target_yaw;
                }
                best_target = m;
                if (m == ((struct Moby **)vars)[4]) {
                    goto done;
                }
            }
        }
    }
    if (n > 0) {
        s32 remaining = n;
        struct Moby **slot = ignored;
        do {
            struct Moby *entry = *slot++;
            entry->collision = ((AimTargetClassView *)entry->pclass)->collision;
        } while (--remaining != 0);
    }
done:
    return best_target;
}
/* localdecomp:end func_L07_0037F620 */
