#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/mp_hero.h"
#include "structs/hero_types.h"

extern u8 hero_value_decode_table_us[];
extern s32 coll_line_us(void *, void *, s32, void *, s32);

/* localdecomp:start func_L39_00620BD8 */
#include "vu0.h"


typedef struct {
    u8 pad0[0x18];
    void *unk_18;
    u8 pad1C[4];
    vu0_v4 unk_20;
} LedgeCollHitMp;


extern LedgeCollHitMp D_L39_0025F840_00620BD8;
extern vu0_v4 coll_hit_point_mp_us;
extern vu0_v4 coll_hit_normal_mp_us;
extern f32 hero_up_component_mp(struct MpHero *, f32 *);
extern void vec_set_length_us(void *, void *, f32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern f32 vec3_dot_us(void *, void *);
extern f32 fast_cos_us(f32);
extern f32 fast_atan2_us(f32, f32);
extern s32 collision_hit_material_us(void);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
extern void hero_set_up_component_mp(void *, void *, void *, f32);
extern f32 hero_slope_angle_mp(void *, void *);

/* A slot of 0 reads as 0. */
static __inline__ u32 Dec_006233A8(u8 *q) {
    HeroLedgeSearchView buf;
    u32 a;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*q == 0) {
        return 0;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)q;
    buf.w[0] = a;
    buf.w[1] ^= a;
    return buf.w[1];
}

/* a += b through VU0 with the sum in a's register, loading a then b (the vu0.h helpers
 * put the sum in a fresh register, which allocates vf1/vf2 the other way round) */
static __inline__ void addi_ab_006233A8(void *d, void *a, void *b) {
    vu0_q qa, qb;
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)b));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)d) : "j"(qa));
}

/* Looks for a ledge the hero can grab, probably: finds a walkable top ahead, checks the room
   above and the wall in front, then follows the edge. On success returns 1 and, when `ledge` is
   given, fills the grab point, hang position and facing. */
s32 hero_ledge_search_mp_us(struct MpHero *g, vu0_v4 *pos, void *rotation, HeroLedgeGrabMp *out) {
    s32 flag;
    s32 n;
    s32 i;
    s32 j;
    s32 hit;
    s32 r;
    f32 lo;
    f32 up;
    f32 h;
    f32 c;
    f32 step;
    f32 lim;
    u32 mode;
    f32 z;
    f32 w;

    if (out != 0 && (Dec_006233A8(&g->state) ^ 0x17) != 0) {
        out->found = 0;
    }
    if (g->timer_308 != 0) {
        return 0;
    }
    flag = 0;
    if (((Dec_006233A8(g->state_type) ^ 4) == 0 &&
         (g->past_jump_apex != 0 || hero_up_component_mp(g, &g->velocity.x) < 0.05833333730697632f)) ||
        (Dec_006233A8(g->state_type) ^ 2) == 0 || (Dec_006233A8(&g->state) ^ 8) == 0 ||
        (Dec_006233A8(&g->state) ^ 0x19) == 0 || (Dec_006233A8(&g->state) ^ 0x1A) == 0) {
        flag = 1;
    }
    if ((Dec_006233A8(&g->state) ^ 0xE) == 0 && g->anim_frame < 37.0f) {
        flag = 0;
    }
    if (out != (HeroLedgeGrabMp *)&g->ledge_hang) {
        flag = 1;
    }
    if (flag != 0) {
        if (g->is_local != 0 || (Dec_006233A8(g->state_type) ^ 4) == 0) {
            n = 1;
            lo = -0.7f;
            c = 0.3f;
            up = 1.5f;
            h = 1.15f;
            z = -1.43f;
            w = 1.8f;
        } else {
            n = 4;
            lo = -0.7f;
            c = 0.3f;
            up = 2.25f;
            h = 1.9f;
            z = -1.43f;
            w = 1.8f;
        }
        mode = Dec_006233A8(g->state_type);
        {
            vu0_v4 v0;
            vu0_v4 v10;
            vu0_v4 v20;
            vu0_v4 t30;
            vu0_v4 t40;
            vu0_v4 d50;
            vu0_v4 v60;
            vu0_v4 v70;
            vu0_v4 v80;
            vu0_v4 v90;
            vu0_v4 vA0;

            v0 = *pos;
            hit = 0;
            vec_set_length_us(&t30, &g->matrix_x, g->radius + c);
            vec_add_ba(&v0, &v0, &t30);
            vec_set_length_us(&t30, &g->matrix_z, up + 0.15f);
            vec_add_ba(&v10, &v0, &t30);
            vec_set_length_us(&t30, &g->matrix_z, -h);
            vec_add_ab(&v20, &v0, &t30);
            vec_set_length_us(&t40, &g->matrix_x, 0.3f);
            for (i = 0; i < n; i++) {
                addi_ab_006233A8(&v10, &v10, &t40);
                addi_ab_006233A8(&v20, &v20, &t40);
                if (coll_line_us(&v10, &v20, 4, g->body_moby, 0) != 0) {
                    r = collision_hit_material_us();
                    if (r != 9 && r != 12 && r != 0 &&
                        hero_slope_angle_mp(g, &coll_hit_normal_mp_us) < DEG_TO_RAD(20.0f)) {
                        hit = 1;
                    }
                }
                if (hit) {
                    break;
                }
            }
            if (hit) {
                f32 d;

                if (D_L39_0025F840_00620BD8.unk_18 != 0) {
                    return 0;
                }
                if (out != 0) {
                    out->unk_38 = 0;
                }
                v60 = D_L39_0025F840_00620BD8.unk_20;
                vec_sub_ba(&d50, &v60, pos);
                if (up < hero_up_component_mp(g, (f32 *)&d50)) {
                    return 0;
                }
                vec_set_length_us(&v70, &g->matrix_z, 0.005f);
                addi_ab_006233A8(&v70, &v70, &v60);
                vec_set_length_us(&v80, &g->matrix_x, -1.0f);
                vec_add_ab(&v80, &v80, &v70);
                if (coll_line_us(&v80, &v70, 2, g->body_moby, 0) != 0) {
                    return 0;
                }
                if (out != 0) {
                    vec_set_length_us(&v90, &g->matrix_z, 0.6f);
                    addi_ab_006233A8(&v90, &v90, &v60);
                    if (coll_sphere_push(&v90, 4, (u8 *)g->body_moby, 0.45f) != 0) {
                        out->flags |= 1;
                    } else {
                        out->flags &= ~1;
                    }
                }
                d = hero_up_component_mp(g, (f32 *)&d50);
                if (d + g->ground_distance < w) {
                    return 0;
                }
                if (d < 0.5f) {
                    return 0;
                }
                {
                    vu0_v4 vB0 = {1.0f, 0.0f, lo};
                    vu0_v4 vC0;
                    vu0_v4 vD0;
                    vu0_v4 vE0;
                    vu0_v4 vF0;
                    vu0_v4 v100;
                    vu0_v4 v110;
                    vu0_v4 v120;
                    vu0_v4 v130;
                    s32 found;
                    f32 t;

                    vec_rotate_by_matrix_us(&vB0, &vB0, &g->matrix_x);
                    found = 0;
                    vec_add_ba(&vB0, &vB0, &v60);
                    vec_sub_ba(&v90, pos, &vB0);
                    hero_set_up_component_mp(g, &v90, &v90, 0.0f);
                    addi_ab_006233A8(&v90, &v90, &vB0);
                    vec_set_length_us(&vA0, &g->matrix_z, -lo / 5.0f);
                    for (j = 0; j < 5; j++) {
                        if (coll_line_us(&v90, &vB0, 2, 0, 0) != 0) {
                            vec_set_length_us(&vC0, &coll_hit_normal_mp_us, 1.0f);
                            found = 1;
                            hero_set_up_component_mp(g, &vC0, &vC0, 0.0f);
                            break;
                        }
                        vec_add_ab(&v90, &v90, &vA0);
                        vec_add_ab(&vB0, &vB0, &vA0);
                    }
                    if (!found) {
                        return 0;
                    }
                    if (vec3_dot_us(&g->matrix_x, &vC0) < fast_cos_us(DEG_TO_RAD(65.0f))) {
                    } else {
                        return 0;
                    }
                    v120 = v60;
                    step = 0.03f;
                    vec_set_length_us(&v110, &g->gravity_dir, -0.05f);
                    vec_set_length_us(&v100, &vC0, step);
                    lim = 2.4f;
                    t = 0.0f;
                    vec_add_ba(&vF0, &v100, &v110);
                    vec_sub_ba(&v100, &v100, &v110);
                    vec_add_ab(&vD0, &v120, &v100);
                    vec_add_ab(&vE0, &v120, &vF0);
                    do {
                        if (coll_line_us(&vE0, &vD0, 4, (void *)g->body_moby, 0) == 0) {
                            if (out != 0) {
                                out->edge_pos = v120;
                                vec_set_length_us(&v130, &vC0, 0.5f);
                                vec_set_length_us(&out->hang_pos, &g->gravity_dir, -z);
                                vec_add_ba(&out->hang_pos, &v130, &out->hang_pos);
                                vec_add_ab(&out->hang_pos, &out->edge_pos, &out->hang_pos);
                                out->angle = fast_atan2_us(vC0.x, vC0.y);
                                if (g->is_local != 0 ||
                                    ((HeroLedgeVtableMp *)g->vtable)->unk_48(g) != 0) {
                                    out->found = 1;
                                }
                            }
                            return 1;
                        }
                        t += step;
                        v120 = coll_hit_point_mp_us;
                        vec_add_ab(&vE0, &v120, &vF0);
                        vec_add_ab(&vD0, &v120, &v100);
                    } while (t < lim);
                }
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L39_00620BD8 */
