#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/vidcomic/vidcomic_find_ledge.h"

typedef struct VidcomicHeroWeaponView {
    u8 pad0[0x1B04];
    s32 x1B04;
    u8 pad1[0x1B24 - 0x1B08];
    u8 *x1B24;
    u8 pad2[0x25C0 - 0x1B28];
    u8 *x25C0;
} VidcomicHeroWeaponView;

typedef struct {
    u8 pad0[0x25C0];
    u8 *p25C0;
    s32 w25C4;
} VidcomicHeroStateView;

extern VidcomicHeroStateView hero;
extern u8 *moby_spawn(s32, s32);
extern void hero_anim_set(s32, s32, f32);
extern void hero_change_state_vidcomic(s32, s32);

typedef struct {
    u8 pad0[0x43];
    u8 b43;
} VidcomicRecoilBody;
typedef struct {
    u8 pad0[0xC08];
    s32 w_C08;
    u8 pad1[0x1AC0 - 0xC0C];
    s32 w_1AC0;
    u8 pad2[0x25C0 - 0x1AC4];
    VidcomicRecoilBody *p_25C0;
    s32 w_25C4;
    u8 pad3[0x25CC - 0x25C8];
    s32 w_25CC;
    u8 pad4[0x25E9 - 0x25D0];
    u8 b_25E9;
    u8 pad5[0x25EB - 0x25EA];
    u8 b_25EB;
} VidcomicHeroRecoilView;

typedef struct VidcomicFidgetHeroView {
    u8 pad0[0x208];
    s16 h208;
    u8 pad20A[0x1B08 - 0x20A];
    s32 w1B08;
} VidcomicFidgetHeroView;
typedef struct VidcomicFidgetSlot {
    u8 pad0[0x58];
    f32 rate;
    u8 pad5C[4];
    s32 busy;
    u8 pad64[0xC];
} VidcomicFidgetSlot;

/* declared by functions of L30_004E5370.c, which this file was cut from */
extern f32 fast_atan2(f32, f32);

/* localdecomp:start func_L30_004E6200 */
#include "vu0.h"

typedef struct {
    vu0_v4 v0;
    vu0_v4 v10;
    u8 pad20[0x24 - 0x20];
    f32 f24;
    s32 w28;
    u8 pad2C[0x34 - 0x2C];
    s32 w34;
    void *p38;
} VidcomicLedge;

typedef struct {
    vu0_v4 v0;
    u8 pad10[0x20 - 0x10];
    vu0_v4 v20;
    u8 pad30[0x118 - 0x30];
    f32 f118;
    u8 pad11C[0x1B8 - 0x11C];
    s32 w1B8;
    u8 pad1BC[0x1D0 - 0x1BC];
    s16 h1D0;
    u8 pad1D2[0x284 - 0x1D2];
    f32 f284;
    u8 pad288[0x2E0 - 0x288];
    vu0_v4 v2E0;
    u8 pad2F0[0x33C - 0x2F0];
    f32 f33C;
    u8 pad340[0x46E - 0x340];
    u8 b46E;
    u8 pad46F[0x500 - 0x46F];
    VidcomicLedge ledge;
    u8 pad540[0x25C0 - 0x540];
    void *p25C0;
    s32 w25C4;
    u8 pad25C8[0x25CC - 0x25C8];
    s32 w25CC;
} VidcomicLedgeHeroView;

typedef struct {
    u8 pad0[0x18];
    void *p18;
    u8 pad1C[0x20 - 0x1C];
    vu0_v4 v20;
    u8 pad30[0x40 - 0x30];
    vu0_v4 v40;
} VidcomicLedgeCollResult;

extern VidcomicLedgeCollResult coll_result;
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
extern u8 *moby_damage_record(void *);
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

    if (out != 0 && ((VidcomicLedgeHeroView *)&hero)->w25C4 != 0xA8) {
        out->w28 = 0;
    }
    if (((VidcomicLedgeHeroView *)&hero)->h1D0 != 0) {
        return 0;
    }
    may_search = 0;
    if ((((VidcomicLedgeHeroView *)&hero)->w25CC == 4 && ((VidcomicLedgeHeroView *)&hero)->w1B8 >= 9 && (((VidcomicLedgeHeroView *)&hero)->b46E != 0 || ((VidcomicLedgeHeroView *)&hero)->f118 < 0.10000001f))
        || ((VidcomicLedgeHeroView *)&hero)->w25CC == 2) {
        may_search = 1;
    }
    if (out != &((VidcomicLedgeHeroView *)&hero)->ledge) {
        may_search = 1;
    }
    if (may_search) {

        probe_base = *pos;
        vec_set_length(&tmp, &((VidcomicLedgeHeroView *)&hero)->v0, ((VidcomicLedgeHeroView *)&hero)->f284);
        drop = -0.7f;
        vec_add_ba(&probe_base, &probe_base, &tmp);
        vec_set_length(&tmp, &((VidcomicLedgeHeroView *)&hero)->v20, 2.8500001f);
        stand_back = -2.5f;
        vec_add_ba(&probe_from, &probe_base, &tmp);
        vec_set_length(&tmp, &((VidcomicLedgeHeroView *)&hero)->v20, 2.15f);
        vec_add_ab(&probe_to, &probe_base, &tmp);
        vec_set_length(&probe_step, &((VidcomicLedgeHeroView *)&hero)->v0, 0.125f);
        i = 0;
        found_wall = 0;
        for (; i < 4; i++) {
            vec_add_ab(&probe_from, &probe_from, &probe_step);
            vec_add_ab(&probe_to, &probe_to, &probe_step);
            if (coll_line(&probe_from, &probe_to, 4, ((VidcomicLedgeHeroView *)&hero)->p25C0, 0)) {
                t2 = collision_hit_material();
                if (t2 != 9 && t2 != 12 && t2 != 0 && hero_frame_angle_from_up(&coll_result.v40) < 0.34906584f) {
                    found_wall = 1;
                }
            }
            if (found_wall) {
                break;
            }
        }
        wall_moby = 0;
        if (found_wall) {

            if (coll_result.p18 != 0) {
                u8 *m1;
                u8 *m2;
                found_wall = 0;
                m1 = moby_damage_record(coll_result.p18);
                m2 = moby_moving_collision(coll_result.p18);
                if (m1 != 0 && (*(u16 *)(m1 + 0x1E) & 1)) {
                    found_wall = 1;
                } else if (m2 != 0) {
                    found_wall = *(s32 *)(m2 + 0x3C) & 1;
                }
                if (!found_wall) {
                    return 0;
                }
                wall_moby = coll_result.p18;
            }
            if (out != 0) {
                out->p38 = coll_result.p18;
            }
            *(vu0_q *)&wall_hit = *(vu0_q *)&coll_result.v20;
            vec_sub_ba(&to_wall, &wall_hit, pos);
            if (hero_up_component(&to_wall) > 2.7f) {
                return 0;
            }
            vec_set_length(&g, &((VidcomicLedgeHeroView *)&hero)->v20, 0.005f);
            vec_add_ab(&g, &g, &wall_hit);
            vec_set_length(&h, &((VidcomicLedgeHeroView *)&hero)->v0, -1.0f);
            vec_add_ab(&h, &h, &g);
            if (coll_line(&h, &g, 2, ((VidcomicLedgeHeroView *)&hero)->p25C0, 0)) {
                if (coll_result.p18 == 0 || coll_result.p18 != wall_moby) {
                    return 0;
                }
            }
            if (out != 0) {
                vec_set_length(&k, &((VidcomicLedgeHeroView *)&hero)->v20, 0.6f);
                vec_add_ab(&k, &k, &wall_hit);
                if (coll_sphere_push(&k, 4, ((VidcomicLedgeHeroView *)&hero)->f284, ((VidcomicLedgeHeroView *)&hero)->p25C0)) {
                    out->w34 |= 1;
                } else {
                    out->w34 &= ~1;
                }
            }
            rise = hero_up_component(&to_wall);
            if (rise + ((VidcomicLedgeHeroView *)&hero)->f33C < 4.1f) {
                return 0;
            }
            if (rise < 0.5f) {
                return 0;
            }
            {
                *(vu0_q *)&m = 0;
                m.x = 1.0f;
                m.z = drop;
                vec_rotate_by_matrix(&m, &m, ((VidcomicLedgeHeroView *)&hero));
                found = 0;
                vec_add_ab(&m, &m, &wall_hit);
                vec_sub_ab(&k, pos, &m);
                hero_set_up_component(&k, &k, 0.0f);
                vec_add_ab(&k, &k, &m);
                vec_set_length(&n, &((VidcomicLedgeHeroView *)&hero)->v20, -drop / 5.0f);
                for (j = 0; j < 5; j++) {
                    if (coll_line(&k, &m, 2, 0, 0)) {
                        vec_set_length(&o, &coll_result.v40, 1.0f);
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
                dot = vec3_dot(((VidcomicLedgeHeroView *)&hero), &o);
                if (!(dot < fast_cos(1.3962634f))) {
                    return 0;
                }
                edge_point = wall_hit;
                slide_step = 0.03f;
                vec_set_length(&r, &((VidcomicLedgeHeroView *)&hero)->v2E0, -0.05f);
                slide_limit = 2.4f;
                vec_set_length(&s, &o, slide_step);
                slid = 0.0f;
                vec_add_ab(&t, &s, &r);
                vec_sub_ab(&s, &s, &r);
                vec_add_ab(&w, &edge_point, &s);
                vec_add_ab(&u, &edge_point, &t);
                do {
                    if (!coll_line(&u, &w, 2, ((VidcomicLedgeHeroView *)&hero)->p25C0, 0)) {
                        if (out != 0) {
                            out->v10 = edge_point;
                            vec_set_length(&x, &o, 0.9f);
                            vec_set_length(out, &((VidcomicLedgeHeroView *)&hero)->v2E0, -stand_back);
                            vec_add_ab(&out->v0, &x, &out->v0);
                            vec_add_ab(&out->v0, &out->v10, &out->v0);
                            out->f24 = fast_atan2(o.x, o.y);
                            out->w28 = 1;
                        }
                        return 1;
                    }
                    slid += slide_step;
                    *(vu0_q *)&edge_point = *(vu0_q *)&coll_result.v20;
                    vec_add_ab(&u, &edge_point, &t);
                    vec_add_ab(&w, &edge_point, &s);
                } while (slid < slide_limit);
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L30_004E6200 */
