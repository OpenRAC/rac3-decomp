#include "common.h"
#include "structs/enemy.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_35.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L35_0037B7C8 */
#include "vu0.h"


__asm__(".extern D_L35_001DE0C4, 4");
__asm__(".extern D_L35_001DE0C0, 4");
extern struct Hero hero_us;
extern f32 aim_cone_search_range_l35_us;
extern f32 aim_cone_search_angle_l35_us;
extern s32 D_L35_001D673C_0037B7C8;
extern s32 D_L35_001D6740_0037B7C8;
extern struct Moby *aim_search_mobys_l35_us[];
extern struct Moby *coll_hit_moby_l35_us[];
extern vu0_v4 vidcomic_coll_hit_point_us[];
extern void vec_scale_us(void *, void *, f32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern struct DamageRecord *moby_damage_record_us(void *);
extern f32 fast_atan2_us(f32, f32);
extern f32 vec_distance_xy_us(void *, void *);
extern f32 angle_between_us(f32, f32);
extern f32 vec_distance_us(void *, void *);
extern f32 vec3_dot_us(void *, void *);
extern f32 vec_length_us(void *);
extern f32 fast_asin_us(f32);
extern void dir_from_angles_us(void *, f32, f32, f32);

/* from its matched twin `aim_cone_target_search` (itself from the draft of `aim_l28_cone_target_search`) */
struct Moby *aim_l35_cone_target_search_us(struct Moby *self, vu0_v4 *from, f32 *yaw, f32 *pitch) {
    vu0_v4 pos;
    vu0_v4 off;
    vu0_v4 to;
    struct Moby *list[0x80];
    vu0_v4 mpos;
    vu0_v4 v240;
    vu0_v4 v250;
    vu0_v4 v260;
    f32 best;
    void *x68;
    struct Moby *found;
    struct Moby *m;
    struct Moby *o;
    struct DamageRecord *r;
    s32 n;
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
    h1 = &hero_us;
    *pp = *from;
    best = aim_cone_search_range_l35_us;
    x68 = self->pvar;
    found = 0;
    vec_scale_us(&off, &h1->body_moby->matrix[2], 0.5f);
    vec_add_ba(&to, &h1->body_moby->position, &off);
    if (coll_line_us(&to, pp, 6, h1->body_moby, 0) != 0) {
        *pp = vidcomic_coll_hit_point_us[0];
        return 0;
    }
    n = 0;
    for (i = 0; (m = aim_search_mobys_l35_us[i]) != 0; i++) {
        vu0_v4 *hit = vidcomic_coll_hit_point_us;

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
        r = moby_damage_record_us(m);
        if (r == 0 || r->life_state == 3) {
            continue;
        }
        vec_scale_us(&v240, &m->matrix[2], r->aim_height);
        vec_add_ab(&mpos, &mpos, &v240);
        if (m == 0 || m->pclass == 0 || ((AimMobyClass *)m->pclass)->unk_46 != 5) {
            continue;
        }
        flag = 0;
        ay = fast_atan2_us(mpos.x - pp->x, mpos.y - pp->y);
        ap = fast_atan2_us(vec_distance_xy_us(pp, &mpos), mpos.z - pp->z);
        dy = angle_between_us(*yaw, ay);
        dist = vec_distance_us(pp, &mpos);
        if (D_L35_001D673C_0037B7C8 != 0 || (h2 = &hero_us, h2->gravity_boots_on != 0) || D_L35_001D6740_0037B7C8 != 0) {
            if (dist < 2.5f) {
                h3 = &hero_us;
                vec_sub_ab(&v250, &m->position, &h3->body_moby->position);
                d = vec3_dot_us(&v250, &h3->body_moby->matrix[2]);
                if (__builtin_fabsf(d) < 2.0f) {
                    vec_scale_us(&v260, &h3->body_moby->matrix[2], d);
                    vec_sub_ab(&v250, &v250, &v260);
                    w = vec3_dot_us(&v250, &h3->body_moby->matrix[0]);
                    len = vec_length_us(&v250);
                    if (len != 0.0f) {
                        if (1.5707964f - fast_asin_us(w / len) < DEG_TO_RAD(60.0f)) {
                            flag = 1;
                        }
                    }
                }
            }
        } else {
            if (dist < 2.5f) {
                if (angle_between_us(h2->body_moby->rotation.z,
                                  fast_atan2_us(m->position.x - h2->pos.x,
                                                m->position.y - h2->pos.y)) < DEG_TO_RAD(60.0f)) {
                    if (__builtin_fabsf(pp->z - mpos.z) < 2.0f) {
                        flag = 1;
                    }
                }
            }
        }
        if (flag != 0 && (h4 = &hero_us, coll_line_us(pp, &mpos, 6, h4->body_moby, 0) == 0)) {
            *pitch = -ap;
            found = m;
            *yaw = ay;
            break;
        }
        if (best < dist && m != ((struct Moby **)x68)[4]) {
            continue;
        }
        if (aim_cone_search_range_l35_us < dist) {
            continue;
        }
        h5 = &hero_us;
        dir_from_angles_us(&v240, dist, *yaw, *pitch + h5->ground_pitch * 0.5f);
        vec_add_ab(&v240, &v240, pp);
        a = fast_asin_us(vec_distance_us(&v240, &mpos) / (dist + dist));
        a = a + a;
        if (aim_cone_search_angle_l35_us * DEG_TO_RAD(1.0f) < a) {
            r = moby_damage_record_us(m);
            if (r != 0) {
                w = r->radius;
                w *= 0.125f;
                c = fast_asin_us(w / dist);
                if (w < dist) {
                    a -= c;
                    if (a < 0.0f) {
                        a = 0.0f;
                    }
                }
            }
        }
        if (a < aim_cone_search_angle_l35_us * DEG_TO_RAD(1.0f)) {
            flag = 1;
            v250 = *pp;
            j = 0;
            while (coll_line_us(&v250, &mpos, 6, self, 0) != 0 && ++j < 7) {
                o = coll_hit_moby_l35_us[0];
                if (o != 0) {
                    if (o->oclass == 0x1BC3 || o->oclass == 0x189B || o->oclass == 0x1D3E) {
                        list[n++] = o;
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
                *pitch = -ap;
                best = dist;
                if (dy < DEG_TO_RAD(10.0f)) {
                    *yaw = ay;
                }
                found = m;
                if (m == ((struct Moby **)x68)[4]) {
                    return found;
                }
            }
        }
    }
    for (k = 0; k < n; k++) {
        list[k]->collision = ((AimMobyClass *)list[k]->pclass)->collision;
    }
    return found;
}
/* localdecomp:end func_L35_0037B7C8 */
