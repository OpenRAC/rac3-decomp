#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/gameplay_types.h"
#include "structs/enemy.h"

extern struct Hero hero_us;
extern f32 fast_atan2_us(f32, f32);

/* localdecomp:start func_L30_004E2300 */
#include "vu0.h"


typedef struct {
    u8 pad0[0x18];
    void *moby;
    u8 pad1C[0x20 - 0x1C];
    vu0_v4 unk_20;
    u8 pad30[0x40 - 0x30];
    vu0_v4 unk_40;
} VidcomicLedgeCollResult;

extern VidcomicLedgeCollResult D_L30_001E9000_004E2300;
__asm__(".extern D_L30_001E9000_004E2300, 80");

extern void vec_set_length_us(void *, void *, f32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern s32 collision_hit_material_us(void);
extern f32 hero_frame_angle_from_up(void *);
extern f32 hero_up_component(void *);
extern void hero_set_up_component(void *, void *, f32);
extern f32 vec3_dot_us(void *, void *);
extern f32 fast_cos_us(f32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern s32 coll_sphere_push(void *, s32, f32, void *);
extern struct DamageRecord *moby_damage_record_us(void *);
extern u8 *moby_moving_collision_us(u8 *);


/* Looks for a ledge in front of the vid-comic hero: probes ahead for a grabbable surface, checks
   there is room, then steps along it to find the edge. Returns 1 and fills the ledge record (grab
   point, position and yaw) when found, else 0. */
s32 vidcomic_find_ledge_us(s8 *pos_, s8 *rot, s8 *out_) {
    vu0_v4 *pos = (vu0_v4 *)pos_;
    VidcomicLedge *out = (VidcomicLedge *)out_;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 c;
    vu0_v4 d;
    vu0_v4 tmp;
    vu0_v4 dir;
    vu0_v4 e;
    vu0_v4 g;
    vu0_v4 h;
    vu0_v4 k;
    vu0_v4 n;
    vu0_v4 m;
    vu0_v4 o;
    vu0_v4 w;
    vu0_v4 u;
    vu0_v4 t;
    vu0_v4 s;
    vu0_v4 r;
    vu0_v4 q;
    vu0_v4 x;
    s32 ok;
    s32 i;
    s32 j;
    s32 hit;
    s32 found;
    s32 t2;
    void *obj;
    f32 back;
    f32 down;
    f32 len;
    f32 dot;
    f32 step;
    f32 limit;
    f32 f;

    if (out != 0 && hero_us.state != 0xA8) {
        out->unk_28 = 0;
    }
    if (hero_us.no_grab_timer != 0) {
        return 0;
    }
    ok = 0;
    if ((hero_us.state_type == 4 && hero_us.state_timer >= 11 && (hero_us.past_jump_apex != 0 || hero_us.vel.z < 0.083333336f))
        || hero_us.state_type == 2) {
        ok = 1;
    }
    if (out != &hero_us.ledge_hang) {
        ok = 1;
    }
    if (ok) {

        a = *pos;
        vec_set_length_us(&tmp, &hero_us.facing_dir, hero_us.radius);
        down = -0.7f;
        vec_add_ba(&a, &a, &tmp);
        vec_set_length_us(&tmp, &hero_us.unk_10[16], 2.8500001f);
        back = -2.5f;
        vec_add_ba(&b, &a, &tmp);
        vec_set_length_us(&tmp, &hero_us.unk_10[16], 2.15f);
        vec_add_ab(&c, &a, &tmp);
        vec_set_length_us(&d, &hero_us.facing_dir, 0.125f);
        i = 0;
        hit = 0;
        for (; i < 4; i++) {
            vec_add_ab(&b, &b, &d);
            vec_add_ab(&c, &c, &d);
            if (coll_line_us(&b, &c, 4, hero_us.body_moby, 0)) {
                t2 = collision_hit_material_us();
                if (t2 != 9 && t2 != 12 && t2 != 0 && hero_frame_angle_from_up(&D_L30_001E9000_004E2300.unk_40) < DEG_TO_RAD(20.0f)) {
                    hit = 1;
                }
            }
            if (hit) {
                break;
            }
        }
        obj = 0;
        if (hit) {

            if (D_L30_001E9000_004E2300.moby != 0) {
                struct DamageRecord *m1;
                VidcomicFindLedgeDataView *m2;
                hit = 0;
                m1 = moby_damage_record_us(D_L30_001E9000_004E2300.moby);
                m2 = moby_moving_collision_us(D_L30_001E9000_004E2300.moby);
                if (m1 != 0 && (m1->target_flags & 1)) {
                    hit = 1;
                } else if (m2 != 0) {
                    hit = m2->unk_3C & 1;
                }
                if (!hit) {
                    return 0;
                }
                obj = D_L30_001E9000_004E2300.moby;
            }
            if (out != 0) {
                out->moby = D_L30_001E9000_004E2300.moby;
            }
            *(vu0_q *)&e = *(vu0_q *)&D_L30_001E9000_004E2300.unk_20;
            vec_sub_ba(&dir, &e, pos);
            if (hero_up_component(&dir) > 2.7f) {
                return 0;
            }
            vec_set_length_us(&g, &hero_us.unk_10[16], 0.005f);
            vec_add_ab(&g, &g, &e);
            vec_set_length_us(&h, &hero_us.facing_dir, -1.0f);
            vec_add_ab(&h, &h, &g);
            if (coll_line_us(&h, &g, 2, hero_us.body_moby, 0)) {
                if (D_L30_001E9000_004E2300.moby == 0 || D_L30_001E9000_004E2300.moby != obj) {
                    return 0;
                }
            }
            if (out != 0) {
                vec_set_length_us(&k, &hero_us.unk_10[16], 0.6f);
                vec_add_ab(&k, &k, &e);
                if (coll_sphere_push(&k, 4, hero_us.radius, hero_us.body_moby)) {
                    out->unk_34 |= 1;
                } else {
                    out->unk_34 &= ~1;
                }
            }
            len = hero_up_component(&dir);
            if (len + hero_us.ground_clearance < 4.1f) {
                return 0;
            }
            if (len < 0.5f) {
                return 0;
            }
            {
                *(vu0_q *)&m = 0;
                m.x = 1.0f;
                m.z = down;
                vec_rotate_by_matrix_us(&m, &m, (&hero_us));
                found = 0;
                vec_add_ab(&m, &m, &e);
                vec_sub_ab(&k, pos, &m);
                hero_set_up_component(&k, &k, 0.0f);
                vec_add_ab(&k, &k, &m);
                vec_set_length_us(&n, &hero_us.unk_10[16], -down / 5.0f);
                for (j = 0; j < 5; j++) {
                    if (coll_line_us(&k, &m, 2, 0, 0)) {
                        vec_set_length_us(&o, &D_L30_001E9000_004E2300.unk_40, 1.0f);
                        found = 1;
                        hero_set_up_component(&o, &o, 0.0f);
                        break;
                    }
                    vec_add_ab(&k, &k, &n);
                    vec_add_ab(&m, &m, &n);
                }
                if (!found) {
                    return 0;
                }
                dot = vec3_dot_us((&hero_us), &o);
                if (dot < fast_cos_us(DEG_TO_RAD(80.0f))) {
                } else {
                    return 0;
                }
                q = e;
                step = 0.03f;
                vec_set_length_us(&r, &hero_us.down, -0.05f);
                limit = 2.4f;
                vec_set_length_us(&s, &o, step);
                f = 0.0f;
                vec_add_ab(&t, &s, &r);
                vec_sub_ab(&s, &s, &r);
                vec_add_ab(&w, &q, &s);
                vec_add_ab(&u, &q, &t);
                do {
                    if (!coll_line_us(&u, &w, 2, hero_us.body_moby, 0)) {
                        if (out != 0) {
                            out->edge_point = q;
                            vec_set_length_us(&x, &o, 0.9f);
                            vec_set_length_us(out, &hero_us.down, -back);
                            vec_add_ab(&out->unk_00, &x, &out->unk_00);
                            vec_add_ab(&out->unk_00, &out->edge_point, &out->unk_00);
                            out->angle = fast_atan2_us(o.x, o.y);
                            out->unk_28 = 1;
                        }
                        return 1;
                    }
                    f += step;
                    *(vu0_q *)&q = *(vu0_q *)&D_L30_001E9000_004E2300.unk_20;
                    vec_add_ab(&u, &q, &t);
                    vec_add_ab(&w, &q, &s);
                } while (f < limit);
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L30_004E2300 */
