#include "common.h"
#include "structs/enemy.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_26.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"

#include "vu0.h"
#include "structs/kerwan_ranger_missions_records.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L26_003863A8 */
__asm__(".extern D_L26_001DDC40, 4");
__asm__(".extern D_L26_001DDC44, 4");
__asm__(".extern D_L26_001D6790_003863A8, 4");
extern f32 aim_cone_search_angle_l26_us;
extern f32 aim_cone_search_range_l26_us;
extern s32 D_L26_001D6790_003863A8;
extern s32 D_L26_001D678C_003863A8;
extern vu0_v4 coll_hit_point_l26_us;
extern u8 *coll_hit_moby_l26_us[];
extern u8 *aim_search_mobys_l26_us[];
extern struct Hero hero_us;
extern void vec_scale_us(void *, void *, f32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern struct Moby *moby_damage_record_us(void *);
extern f32 fast_atan2_us(f32, f32);
extern f32 vec_distance_xy_us(void *, void *);
extern f32 angle_between_us(f32, f32);
extern f32 vec_distance_us(void *, void *);
extern f32 vec3_dot_us(void *, void *);
extern f32 vec_length_us(void *);
extern f32 fast_asin_us(f32);
extern void dir_from_angles_us(void *, f32, f32, f32);


/* Picks the moby to aim at from a point: a targetable one (class category 5) either right in
   front of the hero within 2.5 units, or else the nearest within range and within a cone around
   the given yaw and pitch, with a clear line. Writes the pitch, and the yaw when close to it, and
   returns the moby, or 0 (moving the start point to the obstruction if the line from the hero's
   body to it is blocked). */
u8 *aim_cone_target_search_l26_us(struct Moby *m, vu0_v4 *in, f32 *yaw, f32 *pitch) {
    vu0_v4 pos;
    vu0_v4 *pp = &pos;
    vu0_v4 dir;
    vu0_v4 eye;
    u8 *list[128];
    vu0_v4 q;
    vu0_v4 o;
    vu0_v4 u;
    vu0_v4 w;
    AimConeTargetSearchL26Pvars *v;
    u8 *res;
    struct Moby *e;
    struct Moby *t;
    s32 i;
    s32 n;
    s32 cnt;
    s32 st;
    s32 ok;
    f32 range;
    f32 ay;
    f32 ap;
    f32 dy;
    f32 dist;
    f32 f;
    f32 a;
    f32 g;

    range = aim_cone_search_range_l26_us;
    *pp = *in;
    v = m->pvar;
    res = 0;
    vec_scale_us(&dir, &hero_us.body_moby->matrix[2], 0.5f);
    vec_add_ba(&eye, &hero_us.body_moby->position, &dir);
    if (coll_line_us(&eye, pp, 6, hero_us.body_moby, 0) != 0) {
        *pp = coll_hit_point_l26_us;
        return 0;
    }
    cnt = 0;
    for (i = 0; (e = aim_search_mobys_l26_us[i]) != 0; i++) {
        vu0_v4 *z = &coll_hit_point_l26_us;

        st = e->state;
        if (st == 0xFE) {
            continue;
        }
        if (st == 0xFD) {
            continue;
        }
        if (e->oclass == 0x1BC3 || e->oclass == 0x189B || e->oclass == 0x1D3E ||
            e->oclass == 0x1A90) {
            continue;
        }
        q = *(vu0_v4 *)&e->position;
        t = moby_damage_record_us(e);
        if (t == 0 || ((struct DamageRecord *)t)->life_state == 3) {
            continue;
        }
        vec_scale_us(&o, &e->matrix[2], ((struct DamageRecord *)t)->aim_height);
        vec_add_ab(&q, &q, &o);
        if (e == 0 || e->pclass == 0 || e->pclass->kind != 5) {
            continue;
        }
        ok = 0;
        ay = fast_atan2_us(q.x - pp->x, q.y - pp->y);
        ap = fast_atan2_us(vec_distance_xy_us(pp, &q), q.z - pp->z);
        dy = angle_between_us(*yaw, ay);
        dist = vec_distance_us(pp, &q);
        if (D_L26_001D678C_003863A8 != 0 || hero_us.gravity_boots_on != 0 || D_L26_001D6790_003863A8 != 0) {
            if (dist < 2.5f) {
                f32 d0;
                vec_sub_ab(&u, &e->position, &hero_us.body_moby->position);
                d0 = vec3_dot_us(&u, &hero_us.body_moby->matrix[2]);
                if (__builtin_fabsf(d0) < 2.0f) {
                    vec_scale_us(&w, &hero_us.body_moby->matrix[2], d0);
                    vec_sub_ab(&u, &u, &w);
                    f = vec3_dot_us(&u, hero_us.body_moby->matrix);
                    {
                        f32 d1 = vec_length_us(&u);
                        if (d1 != 0.0f && 1.5707964f - fast_asin_us(f / d1) < DEG_TO_RAD(60.0f)) {
                            ok = 1;
                        }
                    }
                }
            }
        } else if (dist < 2.5f) {
            AimConeTargetSearchL26Data *c = (u8 *)hero_us.body_moby;
            a = fast_atan2_us(e->position.x - hero_us.pos.x, e->position.y - hero_us.pos.y);
            if (angle_between_us(c->unk_F8, a) < DEG_TO_RAD(60.0f) && __builtin_fabsf(pp->z - q.z) < 2.0f) {
                ok = 1;
            }
        }
        if (ok != 0 && coll_line_us(pp, &q, 6, hero_us.body_moby, 0) == 0) {
            res = e;
            *pitch = -ap;
            *yaw = ay;
            break;
        }
        if (range < dist && e != v->unk_10) {
            continue;
        }
        if (aim_cone_search_range_l26_us < dist) {
            continue;
        }
        dir_from_angles_us(&o, dist, *yaw, *pitch + hero_us.ground_pitch * 0.5f);
        vec_add_ab(&o, &o, pp);
        a = fast_asin_us(vec_distance_us(&o, &q) / (dist + dist));
        a = a + a;
        if (aim_cone_search_angle_l26_us * DEG_TO_RAD(1.0f) < a) {
            t = moby_damage_record_us(e);
            if (t != 0) {
                f = (f32)((struct DamageRecord *)t)->radius;
                f = f * 0.125f;
                g = fast_asin_us(f / dist);
                if (f < dist) {
                    a = a - g;
                    if (a < 0.0f) {
                        a = 0.0f;
                    }
                }
            }
        }
        if (a < aim_cone_search_angle_l26_us * DEG_TO_RAD(1.0f)) {
            ok = 1;
            u = *pp;
            for (n = 0; coll_line_us(&u, &q, 6, m, 0) != 0; ) {
                if (++n >= 7) {
                    break;
                }
                t = coll_hit_moby_l26_us[0];
                if (t != 0) {
                    if (t->oclass == 0x1BC3 || t->oclass == 0x189B || t->oclass == 0x1D3E) {
                        list[cnt++] = t;
                        t->collision = 0;
                        if (cnt >= 0x80) {
                            break;
                        }
                        u = *z;
                        continue;
                    }
                    if (t == e) {
                        break;
                    }
                }
                ok = 0;
                break;
            }
            if (ok != 0) {
                *pitch = -ap;
                range = dist;
                if (dy < DEG_TO_RAD(10.0f)) {
                    *yaw = ay;
                }
                res = e;
                if (e == v->unk_10) {
                    return res;
                }
            }
        }
    }
    {
        s32 k;
        for (k = 0; k < cnt; k++) {
            ((struct AimConeTargetSearchL26List *)list[k])->unk_98 = ((AimConeTargetSearchL26SkippedUnk24 *)((struct AimConeTargetSearchL26List *)list[k])->unk_24)->unk_10;
        }
    }
    return res;
}
/* localdecomp:end func_L26_003863A8 */
