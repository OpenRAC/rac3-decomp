#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/hero/hero_ledge_search_mp.h"
#include "structs/mp_hero.h"
#include "structs/globals_gameplay.h"
#include "structs/hero_types.h"


/* declared by functions of L39_00622990.c, which this file was cut from */
extern u8 hero_value_decode_table[];
extern s32 coll_line(void *, void *, s32, void *, s32);

/* localdecomp:start func_L39_006233A8 */
#include "vu0.h"


extern struct CollResult coll_result;
extern vu0_v4 coll_hit_point_mp;
extern vu0_v4 coll_hit_normal;
extern f32 hero_up_component_mp(struct MpHero *, f32 *);
extern void vec_set_length(void *, void *, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 vec3_dot(void *, void *);
extern f32 fast_cos(f32);
extern f32 fast_atan2(f32, f32);
extern s32 collision_hit_material(void);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
extern void hero_set_up_component_mp(void *, void *, void *, f32);
extern f32 hero_slope_angle_mp(void *, void *);

/* Reads a protected 32-bit value: the byte at `slot` picks a slot in the scattered table
   `hero_value_decode_table`, whose bytes are gathered and unscrambled with a key made from the byte's
   address. A slot of 0 reads as 0. */
static __inline__ u32 Dec_006233A8(u8 *slot) {
    HeroLedgeSearchView raw;
    u32 a;
    s32 index;
    s32 phase;
    s32 column;
    s32 i;
    u8 *dst;

    if (*slot == 0) {
        return 0;
    }
    index = *slot;
    phase = ((u32)slot - index) & 7;
    column = index + 1;
    dst = raw.b;
    for (i = 0; i < 40; i += 5) {
        *dst++ = hero_value_decode_table[column + ((phase + i) & 7) * 255];
    }
    a = raw.w[0] ^ (u32)slot;
    raw.w[0] = a;
    raw.w[1] ^= a;
    return raw.w[1];
}

/* a += b through VU0 with the sum in a's register, loading a then b (the vu0.h helpers
 * put the sum in a fresh register, which allocates vf1/vf2 the other way round) */
static __inline__ void addi_ab_006233A8(void *out, void *a, void *b) {
    vu0_q qa, qb;
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)b));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)out) : "j"(qa));
}

/* Looks for a ledge the hero can grab, probably: finds a walkable top ahead, checks the room
   above and the wall in front, then follows the edge. On success returns 1 and, when `ledge` is
   given, fills the grab point, hang position and facing. */
s32 hero_ledge_search_mp(struct MpHero *ratchet, vu0_v4 *search_origin, void *rotation, HeroLedgeGrabMp *ledge) {
    s32 allowed;
    s32 probe_count;
    s32 i;
    s32 j;
    s32 hit;
    s32 r;
    f32 wall_depth;
    f32 max_height;
    f32 drop;
    f32 reach;
    f32 edge_step;
    f32 edge_limit;
    u32 state2;
    f32 z;
    f32 min_headroom;

    if (ledge != 0 && (Dec_006233A8(&ratchet->state) ^ 0x17) != 0) {
        ledge->found = 0;
    }
    if (ratchet->timer_308 != 0) {
        return 0;
    }
    allowed = 0;
    if (((Dec_006233A8(ratchet->state_type) ^ 4) == 0 &&
         (ratchet->past_jump_apex != 0 || hero_up_component_mp(ratchet, &ratchet->velocity.x) < 0.0700000077f)) ||
        (Dec_006233A8(ratchet->state_type) ^ 2) == 0 || (Dec_006233A8(&ratchet->state) ^ 8) == 0 ||
        (Dec_006233A8(&ratchet->state) ^ 0x19) == 0 || (Dec_006233A8(&ratchet->state) ^ 0x1A) == 0) {
        allowed = 1;
    }
    if ((Dec_006233A8(&ratchet->state) ^ 0xE) == 0 && ratchet->anim_frame < 37.0f) {
        allowed = 0;
    }
    if (ledge != (HeroLedgeGrabMp *)&ratchet->ledge_hang) {
        allowed = 1;
    }
    if (allowed != 0) {
        if (ratchet->is_local != 0 || (Dec_006233A8(ratchet->state_type) ^ 4) == 0) {
            probe_count = 1;
            wall_depth = -0.7f;
            reach = 0.3f;
            max_height = 1.5f;
            drop = 1.15f;
            z = -1.43f;
            min_headroom = 1.8f;
        } else {
            probe_count = 4;
            wall_depth = -0.7f;
            reach = 0.3f;
            max_height = 2.25f;
            drop = 1.9f;
            z = -1.43f;
            min_headroom = 1.8f;
        }
        state2 = Dec_006233A8(ratchet->state_type);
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

            v0 = *search_origin;
            hit = 0;
            vec_set_length(&t30, &ratchet->matrix_x, ratchet->radius + reach);
            vec_add_ba(&v0, &v0, &t30);
            vec_set_length(&t30, &ratchet->matrix_z, max_height + 0.15f);
            vec_add_ba(&v10, &v0, &t30);
            vec_set_length(&t30, &ratchet->matrix_z, -drop);
            vec_add_ab(&v20, &v0, &t30);
            vec_set_length(&t40, &ratchet->matrix_x, 0.3f);
            for (i = 0; i < probe_count; i++) {
                addi_ab_006233A8(&v10, &v10, &t40);
                addi_ab_006233A8(&v20, &v20, &t40);
                if (coll_line(&v10, &v20, 4, ratchet->body_moby, 0) != 0) {
                    r = collision_hit_material();
                    if (r != 9 && r != 12 && r != 0 &&
                        hero_slope_angle_mp(ratchet, &coll_hit_normal) < 0.349065840f) {
                        hit = 1;
                    }
                }
                if (hit) {
                    break;
                }
            }
            if (hit) {
                f32 d;

                if (coll_result.moby != 0) {
                    return 0;
                }
                if (ledge != 0) {
                    ledge->unk_38 = 0;
                }
                v60 = coll_result.pos;
                vec_sub_ba(&d50, &v60, search_origin);
                if (max_height < hero_up_component_mp(ratchet, (f32 *)&d50)) {
                    return 0;
                }
                vec_set_length(&v70, &ratchet->matrix_z, 0.005f);
                addi_ab_006233A8(&v70, &v70, &v60);
                vec_set_length(&v80, &ratchet->matrix_x, -1.0f);
                vec_add_ab(&v80, &v80, &v70);
                if (coll_line(&v80, &v70, 2, (void *)ratchet->body_moby, 0) != 0) {
                    return 0;
                }
                if (ledge != 0) {
                    vec_set_length(&v90, &ratchet->matrix_z, 0.6f);
                    addi_ab_006233A8(&v90, &v90, &v60);
                    if (coll_sphere_push(&v90, 4, (u8 *)ratchet->body_moby, 0.45f) != 0) {
                        ledge->flags |= 1;
                    } else {
                        ledge->flags &= ~1;
                    }
                }
                d = hero_up_component_mp(ratchet, (f32 *)&d50);
                if (d + ratchet->ground_distance < min_headroom) {
                    return 0;
                }
                if (d < 0.5f) {
                    return 0;
                }
                {
                    vu0_v4 vB0 = {1.0f, 0.0f, wall_depth};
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

                    vec_rotate_by_matrix(&vB0, &vB0, &ratchet->matrix_x);
                    found = 0;
                    vec_add_ba(&vB0, &vB0, &v60);
                    vec_sub_ba(&v90, search_origin, &vB0);
                    hero_set_up_component_mp(ratchet, &v90, &v90, 0.0f);
                    addi_ab_006233A8(&v90, &v90, &vB0);
                    vec_set_length(&vA0, &ratchet->matrix_z, -wall_depth / 5.0f);
                    for (j = 0; j < 5; j++) {
                        if (coll_line(&v90, &vB0, 2, 0, 0) != 0) {
                            vec_set_length(&vC0, &coll_hit_normal, 1.0f);
                            found = 1;
                            hero_set_up_component_mp(ratchet, &vC0, &vC0, 0.0f);
                            break;
                        }
                        vec_add_ab(&v90, &v90, &vA0);
                        vec_add_ab(&vB0, &vB0, &vA0);
                    }
                    if (!found) {
                        return 0;
                    }
                    if (!(vec3_dot(&ratchet->matrix_x, &vC0) < fast_cos(1.13446403f))) {
                        return 0;
                    }
                    v120 = v60;
                    edge_step = 0.03f;
                    vec_set_length(&v110, &ratchet->gravity_dir, -0.05f);
                    vec_set_length(&v100, &vC0, edge_step);
                    edge_limit = 2.4f;
                    t = 0.0f;
                    vec_add_ba(&vF0, &v100, &v110);
                    vec_sub_ba(&v100, &v100, &v110);
                    vec_add_ab(&vD0, &v120, &v100);
                    vec_add_ab(&vE0, &v120, &vF0);
                    do {
                        if (coll_line(&vE0, &vD0, 4, (void *)ratchet->body_moby, 0) == 0) {
                            if (ledge != 0) {
                                ledge->edge_pos = v120;
                                vec_set_length(&v130, &vC0, 0.5f);
                                vec_set_length(&ledge->hang_pos, &ratchet->gravity_dir, -z);
                                vec_add_ba(&ledge->hang_pos, &v130, &ledge->hang_pos);
                                vec_add_ab(&ledge->hang_pos, &ledge->edge_pos, &ledge->hang_pos);
                                ledge->angle = fast_atan2(vC0.x, vC0.y);
                                if (ratchet->is_local != 0 ||
                                    ((HeroLedgeVtableMp *)ratchet->vtable)->unk_48(ratchet) != 0) {
                                    ledge->found = 1;
                                }
                            }
                            return 1;
                        }
                        t += edge_step;
                        v120 = coll_hit_point_mp;
                        vec_add_ab(&vE0, &v120, &vF0);
                        vec_add_ab(&vD0, &v120, &v100);
                    } while (t < edge_limit);
                }
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L39_006233A8 */
