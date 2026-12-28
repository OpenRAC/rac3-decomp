#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/globals_hero.h"
#include "structs/hero_types.h"
#include "structs/enemy.h"

/*
 * NTSC-U version of `hero_ledge_search`. Constants changed from PAL to NTSC-U: 0.07 -> 0.0583333.
 */
/* localdecomp:start func_L02_004B9D90 */
/* follows `hero_ledge_search_mp`, the multiplayer version of the same function */
#include "vu0.h"


extern struct Hero hero_us;
extern struct CollisionOutput collision_output_us;
extern f32 hero_up_component(void *);
extern void vec_set_length_us(void *, void *, f32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern f32 vec3_dot_us(void *, void *);
extern f32 fast_cos_us(f32);
extern f32 fast_atan2_us(f32, f32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern s32 collision_hit_material_us(void);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern void hero_set_up_component(void *, void *, f32);
extern f32 hero_frame_angle_from_up(void *);
extern struct DamageRecord *moby_damage_record_us(void *);
extern u8 *moby_moving_collision_us(void *);


/* a += b through VU0 with the sum in a's register, loading a then b */
static __inline__ void addi_ab_004BDFD8(void *a, void *b) {
    vu0_q qa, qb;
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)b));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)a) : "j"(qa));
}

/* d = s, a quadword copy */
static __inline__ void vcopy_004BDFD8(vu0_v4 *d, vu0_v4 *s) {
    *d = *s;
}

/* a -= b through VU0 with the difference in a's register, loading a then b */
static __inline__ void subi_ab_004BDFD8(void *a, void *b) {
    vu0_q qa, qb;
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)b));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)a) : "j"(qa));
}

/* Looks for a ledge the hero can grab: probes ahead for walkable ground, checks its height and
   the wall below it, then sweeps along for the edge. Returns 1 and fills out with the hang
   position, edge point and facing. */
s32 hero_ledge_search_us(vu0_v4 *pos, void *rot, HeroLedgeGrab *out) {
    s32 flag;
    s32 i;
    s32 j;
    s32 hit;
    s32 r;
    s32 ok;
    void *obj;
    struct DamageRecord *m;
    HeroLedgeSearchData *c;
    f32 lo;
    f32 up;
    f32 h;
    f32 w;
    f32 z;
    f32 step;
    f32 lim;

    if (out != 0) {
        out->found = 0;
    }
    if (hero_us.no_grab_timer != 0) {
        return 0;
    }
    flag = 0;
    if (hero_us.body_kind == 0) {
        if ((hero_us.state_type == 4 &&
             (hero_us.past_jump_apex != 0 || hero_up_component(&hero_us.intended_vel) < 0.0583333373f)) ||
            hero_us.state_type == 2 || hero_us.state == 8 || hero_us.state == 0x19 ||
            hero_us.state == 0x1A) {
            flag = 1;
        }
        if (hero_us.state == 0xE && hero_us.anim_frame < 37.0f) {
            flag = 0;
        }
    }
    if (out != &*(HeroLedgeGrab *)&((struct Hero *)&hero_us)->ledge_hang) {
        flag = 1;
    }
    if (flag != 0) {
        lo = -0.7f;
        up = 1.5f;
        h = 1.15f;
        z = -1.43f;
        w = 1.8f;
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

            vcopy_004BDFD8(&v0, pos);
            vec_set_length_us(&t40, &hero_us.facing_dir, hero_us.radius);
            vec_add_ba(&v0, &v0, &t40);
            vec_set_length_us(&t40, &((struct Hero *)&hero_us)->unk_20, up + 0.15f);
            vec_add_ba(&v10, &v0, &t40);
            vec_set_length_us(&t40, &((struct Hero *)&hero_us)->unk_20, -h);
            vec_add_ab(&v20, &v0, &t40);
            hit = 0;
            vec_set_length_us(&t30, &hero_us.facing_dir, 0.075f);
            for (i = 0; i < 4; i++) {
                addi_ab_004BDFD8(&v10, &t30);
                addi_ab_004BDFD8(&v20, &t30);
                if (coll_line_us(&v10, &v20, 4, hero_us.body_moby, 0) != 0) {
                    r = collision_hit_material_us();
                    if (r != 9 && r != 12 && r != 0 &&
                        hero_frame_angle_from_up(&collision_output_us.unk_40) < DEG_TO_RAD(20.0f)) {
                        hit = 1;
                    }
                }
                if (hit) {
                    break;
                }
            }
            obj = 0;
            if (hit) {
                f32 d;

                if (collision_output_us.unk_18 != 0) {
                    ok = 0;
                    m = moby_damage_record_us(collision_output_us.unk_18);
                    c = moby_moving_collision_us(collision_output_us.unk_18);
                    if (m != 0 && (m->target_flags & 1)) {
                        ok = 1;
                    } else if (c != 0) {
                        ok = c->unk_3C & 1;
                    }
                    if (!ok) {
                        return 0;
                    }
                    obj = collision_output_us.unk_18;
                }
                if (out != 0) {
                    out->moby = collision_output_us.unk_18;
                }
                vcopy_004BDFD8(&v60, &collision_output_us.unk_20);
                vec_sub_ba(&d50, &v60, pos);
                if (up < hero_up_component(&d50)) {
                    return 0;
                }
                vec_set_length_us(&v70, &((struct Hero *)&hero_us)->unk_20, 0.005f);
                addi_ab_004BDFD8(&v70, &v60);
                vec_set_length_us(&v80, &hero_us.facing_dir, -1.0f);
                addi_ab_004BDFD8(&v80, &v70);
                if (coll_line_us(&v80, &v70, 2, hero_us.body_moby, 0) != 0 &&
                    (collision_output_us.unk_18 == 0 || collision_output_us.unk_18 != obj)) {
                    return 0;
                }
                if (out != 0) {
                    vec_set_length_us(&v90, &((struct Hero *)&hero_us)->unk_20, 0.6f);
                    addi_ab_004BDFD8(&v90, &v60);
                    if (coll_sphere_push(&v90, 4, hero_us.body_moby, 0.45f) != 0) {
                        out->flags |= 1;
                    } else {
                        out->flags &= ~1;
                    }
                }
                d = hero_up_component(&d50);
                if (d + hero_us.ground_clearance < w) {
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

                    vec_rotate_by_matrix_us(&vB0, &vB0, &hero_us.facing_dir);
                    found = 0;
                    vec_add_ba(&vB0, &vB0, &v60);
                    vec_sub_ab(&v90, pos, &vB0);
                    hero_set_up_component(&v90, &v90, 0.0f);
                    addi_ab_004BDFD8(&v90, &vB0);
                    vec_set_length_us(&vA0, &((struct Hero *)&hero_us)->unk_20, -lo / 5.0f);
                    for (j = 0; j < 5; j++) {
                        if (coll_line_us(&v90, &vB0, 2, 0, 0) != 0) {
                            vec_set_length_us(&vC0, &collision_output_us.unk_40, 1.0f);
                            found = 1;
                            hero_set_up_component(&vC0, &vC0, 0.0f);
                            break;
                        }
                        addi_ab_004BDFD8(&v90, &vA0);
                        addi_ab_004BDFD8(&vB0, &vA0);
                    }
                    if (!found) {
                        return 0;
                    }
                    if (vec3_dot_us(&hero_us.facing_dir, &vC0) < fast_cos_us(DEG_TO_RAD(65.0f))) {
                    } else {
                        return 0;
                    }
                    vcopy_004BDFD8(&v120, &v60);
                    step = 0.03f;
                    vec_set_length_us(&v110, &hero_us.down, -0.05f);
                    vec_set_length_us(&v100, &vC0, step);
                    lim = 2.4f;
                    t = 0.0f;
                    vec_add_ba(&vF0, &v100, &v110);
                    subi_ab_004BDFD8(&v100, &v110);
                    vec_add_ab(&vD0, &v120, &v100);
                    vec_add_ab(&vE0, &v120, &vF0);
                    do {
                        if (coll_line_us(&vE0, &vD0, 4, hero_us.body_moby, 0) == 0) {
                            if (out != 0) {
                                vcopy_004BDFD8(&out->unk_10, &v120);
                                vec_set_length_us(&v130, &vC0, 0.5f);
                                vec_set_length_us(&out->hang_pos, &hero_us.down, -z);
                                vec_add_ba(&out->hang_pos, &v130, &out->hang_pos);
                                vec_add_ab(&out->hang_pos, &out->unk_10, &out->hang_pos);
                                out->angle = fast_atan2_us(vC0.x, vC0.y);
                                out->found = 1;
                            }
                            return 1;
                        }
                        t += step;
                        vcopy_004BDFD8(&v120, &collision_output_us.unk_20);
                        vec_add_ab(&vE0, &v120, &vF0);
                        vec_add_ab(&vD0, &v120, &v100);
                    } while (t < lim);
                }
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L02_004B9D90 */
