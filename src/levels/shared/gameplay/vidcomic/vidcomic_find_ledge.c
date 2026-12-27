#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/vidcomic/vidcomic_find_ledge.h"
#include "structs/hero.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"
#include "structs/enemy.h"


extern struct Hero hero;


/* declared by functions of L30_004E5370.c, which this file was cut from */
extern f32 fast_atan2(f32, f32);

/* localdecomp:start func_L30_004E6200 */
#include "vu0.h"


extern struct CollResult coll_result;
__asm__(".extern D_L30_001E9000_004E6200, 80");

extern void vec_set_length(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 collision_hit_material(void);
extern f32 hero_frame_angle_from_up(void *);
extern f32 hero_up_component(void *);
extern void hero_set_up_component(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern f32 fast_cos(f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern s32 coll_sphere_push(void *, s32, f32, void *);
extern struct DamageRecord *moby_damage_record(void *);
extern u8 *moby_moving_collision(u8 *);


/* Looks for a ledge in front of the vid-comic hero: probes ahead for a grabbable surface, checks
   there is room, then steps along it to find the edge. Returns 1 and fills the ledge record
   (grab point, position and yaw) when found, else 0. */
s32 vidcomic_find_ledge(s8 *start_pos, s8 *rot, s8 *ledge_out) {
    vu0_v4 *pos = (vu0_v4 *)start_pos;
    VidcomicLedge *out = (VidcomicLedge *)ledge_out;
    vu0_v4 probe_base;
    vu0_v4 probe_from;
    vu0_v4 probe_to;
    vu0_v4 probe_step;
    vu0_v4 tmp;
    vu0_v4 to_wall;
    vu0_v4 wall_hit;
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
    vu0_v4 edge_point;
    vu0_v4 x;
    s32 may_search;
    s32 i;
    s32 j;
    s32 found_wall;
    s32 found;
    s32 t2;
    void *wall_moby;
    f32 stand_back;
    f32 drop;
    f32 rise;
    f32 dot;
    f32 slide_step;
    f32 slide_limit;
    f32 slid;

    if (out != 0 && hero.state != 0xA8) {
        out->unk_28 = 0;
    }
    if (hero.no_grab_timer != 0) {
        return 0;
    }
    may_search = 0;
    if ((hero.state_type == 4 && hero.state_timer >= 9 && (hero.past_jump_apex != 0 || hero.vel.z < 0.10000001f))
        || hero.state_type == 2) {
        may_search = 1;
    }
    if (out != &hero.ledge_hang) {
        may_search = 1;
    }
    if (may_search) {

        probe_base = *pos;
        vec_set_length(&tmp, &hero.facing_dir, hero.radius);
        drop = -0.7f;
        vec_add_ba(&probe_base, &probe_base, &tmp);
        vec_set_length(&tmp, &hero.unk_10[16], 2.8500001f);
        stand_back = -2.5f;
        vec_add_ba(&probe_from, &probe_base, &tmp);
        vec_set_length(&tmp, &hero.unk_10[16], 2.15f);
        vec_add_ab(&probe_to, &probe_base, &tmp);
        vec_set_length(&probe_step, &hero.facing_dir, 0.125f);
        i = 0;
        found_wall = 0;
        for (; i < 4; i++) {
            vec_add_ab(&probe_from, &probe_from, &probe_step);
            vec_add_ab(&probe_to, &probe_to, &probe_step);
            if (coll_line(&probe_from, &probe_to, 4, hero.body_moby, 0)) {
                t2 = collision_hit_material();
                if (t2 != 9 && t2 != 12 && t2 != 0 && hero_frame_angle_from_up(&coll_result.normal) < 0.34906584f) {
                    found_wall = 1;
                }
            }
            if (found_wall) {
                break;
            }
        }
        wall_moby = 0;
        if (found_wall) {

            if (coll_result.moby != 0) {
                struct DamageRecord *m1;
                VidcomicFindLedgeDataView *m2;
                found_wall = 0;
                m1 = moby_damage_record(coll_result.moby);
                m2 = moby_moving_collision((void *)coll_result.moby);
                if (m1 != 0 && (m1->target_flags & 1)) {
                    found_wall = 1;
                } else if (m2 != 0) {
                    found_wall = m2->unk_3C & 1;
                }
                if (!found_wall) {
                    return 0;
                }
                wall_moby = coll_result.moby;
            }
            if (out != 0) {
                out->moby = (void *)coll_result.moby;
            }
            *(vu0_q *)&wall_hit = *(vu0_q *)&coll_result.pos;
            vec_sub_ba(&to_wall, &wall_hit, pos);
            if (hero_up_component(&to_wall) > 2.7f) {
                return 0;
            }
            vec_set_length(&g, &hero.unk_10[16], 0.005f);
            vec_add_ab(&g, &g, &wall_hit);
            vec_set_length(&h, &hero.facing_dir, -1.0f);
            vec_add_ab(&h, &h, &g);
            if (coll_line(&h, &g, 2, (void *)hero.body_moby, 0)) {
                if ((void *)coll_result.moby == 0 || (void *)coll_result.moby != wall_moby) {
                    return 0;
                }
            }
            if (out != 0) {
                vec_set_length(&k, &hero.unk_10[16], 0.6f);
                vec_add_ab(&k, &k, &wall_hit);
                if (coll_sphere_push(&k, 4, hero.radius, (void *)hero.body_moby)) {
                    out->unk_34 |= 1;
                } else {
                    out->unk_34 &= ~1;
                }
            }
            rise = hero_up_component(&to_wall);
            if (rise + hero.ground_clearance < 4.1f) {
                return 0;
            }
            if (rise < 0.5f) {
                return 0;
            }
            {
                *(vu0_q *)&m = 0;
                m.x = 1.0f;
                m.z = drop;
                vec_rotate_by_matrix(&m, &m, ((struct Hero *)&hero));
                found = 0;
                vec_add_ab(&m, &m, &wall_hit);
                vec_sub_ab(&k, pos, &m);
                hero_set_up_component(&k, &k, 0.0f);
                vec_add_ab(&k, &k, &m);
                vec_set_length(&n, &hero.unk_10[16], -drop / 5.0f);
                for (j = 0; j < 5; j++) {
                    if (coll_line(&k, &m, 2, 0, 0)) {
                        vec_set_length(&o, &coll_result.normal, 1.0f);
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
                dot = vec3_dot(((struct Hero *)&hero), &o);
                if (!(dot < fast_cos(1.3962634f))) {
                    return 0;
                }
                edge_point = wall_hit;
                slide_step = 0.03f;
                vec_set_length(&r, &hero.down, -0.05f);
                slide_limit = 2.4f;
                vec_set_length(&s, &o, slide_step);
                slid = 0.0f;
                vec_add_ab(&t, &s, &r);
                vec_sub_ab(&s, &s, &r);
                vec_add_ab(&w, &edge_point, &s);
                vec_add_ab(&u, &edge_point, &t);
                do {
                    if (!coll_line(&u, &w, 2, (void *)hero.body_moby, 0)) {
                        if (out != 0) {
                            out->edge_point = edge_point;
                            vec_set_length(&x, &o, 0.9f);
                            vec_set_length(out, &hero.down, -stand_back);
                            vec_add_ab(&out->unk_00, &x, &out->unk_00);
                            vec_add_ab(&out->unk_00, &out->edge_point, &out->unk_00);
                            out->angle = fast_atan2(o.x, o.y);
                            out->unk_28 = 1;
                        }
                        return 1;
                    }
                    slid += slide_step;
                    *(vu0_q *)&edge_point = *(vu0_q *)&coll_result.pos;
                    vec_add_ab(&u, &edge_point, &t);
                    vec_add_ab(&w, &edge_point, &s);
                } while (slid < slide_limit);
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L30_004E6200 */
