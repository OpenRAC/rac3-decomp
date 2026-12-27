#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L01_004E4550 */
/* `hero_ledge_search` with the second hero mode (0x25E4 == 1) */


extern struct Hero hero_us;
extern struct CollResult coll_result_us;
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
extern u8 *moby_damage_record_us(void *);
extern u8 *moby_moving_collision_us(void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x1E];
    /* 0x1E */ u16 unk_1E;
} HeroDetectLedgeDataView;

typedef struct {
    /* 0x00 */ u8 pad_00[0x3C];
    /* 0x3C */ s32 unk_3C;
} HeroDetectLedgeData;



/* a += b through VU0 with the sum in a's register, loading a then b */
static __inline__ void addi_ab_004E8318(void *a, void *b) {
    vu0_q qa, qb;
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)b));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)a) : "j"(qa));
}

/* d = s, a quadword copy */
static __inline__ void vcopy_004E8318(vu0_v4 *d, vu0_v4 *s) {
    *d = *s;
}

/* a -= b through VU0 with the difference in a's register, loading a then b */
static __inline__ void subi_ab_004E8318(void *a, void *b) {
    vu0_q qa, qb;
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)b));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)a) : "j"(qa));
}

/* Looks for a ledge the hero can grab in front of pos: probes down for a flat enough top, checks
   its height and that the way up is clear, finds the wall face below it, then slides sideways
   until there is room. Returns 1 and fills out (hang point, lip point, wall yaw) when found;
   moving objects count only if marked grabbable. */
s32 hero_detect_ledge_us(vu0_v4 *pos, void *rot, HeroLedgeGrab *out) {
    struct Hero *g;
    s32 flag;
    s32 i;
    s32 j;
    s32 hit;
    s32 r;
    s32 ok;
    void *obj;
    HeroDetectLedgeDataView *m;
    HeroDetectLedgeData *c;
    f32 lo;
    f32 up;
    f32 h;
    f32 w;
    f32 z;
    f32 step;
    f32 lim;
    f32 sc;
    f32 half;
    f32 ang;

    if (out != 0) {
        out->unk_28 = 0;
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
    if (hero_us.body_kind == 1) {
        if ((hero_us.state_type == 4 && hero_us.past_jump_apex != 0) || hero_us.state_type == 2 ||
            hero_us.state == 0x4B || hero_us.state == 0x49 || hero_us.state == 0x4A) {
            flag = 1;
        }
    }
    if (out != &*(HeroLedgeGrab *)&((struct Hero *)&hero_us)->ledge_hang) {
        flag = 1;
    }
    if (flag != 0) {
        g = &(*(struct Hero *)&hero_us);
        lo = -0.7f;
        sc = 0.3f;
        up = 1.5f;
        h = 1.15f;
        z = -1.43f;
        w = 1.8f;
        half = 0.5f;
        if (g->body_kind == 1) {
            h = 0.7f;
            lo = -0.4f;
            sc = 0.25f;
            w = h;
            up = 0.725f;
            z = -0.71f;
            half = 0.32f;
        }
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

            vcopy_004E8318(&v0, pos);
            vec_set_length_us(&t40, &g->facing_dir, g->radius);
            vec_add_ba(&v0, &v0, &t40);
            vec_set_length_us(&t40, &g->unk_20, up + 0.15f);
            vec_add_ba(&v10, &v0, &t40);
            vec_set_length_us(&t40, &g->unk_20, -h);
            vec_add_ab(&v20, &v0, &t40);
            hit = 0;
            vec_set_length_us(&t30, &g->facing_dir, sc * 0.25f);
            for (i = 0; i < 4; i++) {
                addi_ab_004E8318(&v10, &t30);
                addi_ab_004E8318(&v20, &t30);
                if (coll_line_us(&v10, &v20, 4, hero_us.body_moby, 0) != 0) {
                    r = collision_hit_material_us();
                    if (r != 9 && r != 12 && r != 0 &&
                        hero_frame_angle_from_up(&coll_result_us.normal) < 0.349065840f) {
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

                if (coll_result_us.moby != 0) {
                    ok = 0;
                    m = moby_damage_record_us(coll_result_us.moby);
                    c = moby_moving_collision_us(coll_result_us.moby);
                    if (m != 0 && (m->unk_1E & 1)) {
                        ok = 1;
                    } else if (c != 0) {
                        ok = c->unk_3C & 1;
                    }
                    if (!ok) {
                        return 0;
                    }
                    obj = coll_result_us.moby;
                }
                if (out != 0) {
                    out->moby = coll_result_us.moby;
                }
                vcopy_004E8318(&v60, &coll_result_us.pos);
                vec_sub_ba(&d50, &v60, pos);
                if (up < hero_up_component(&d50)) {
                    return 0;
                }
                vec_set_length_us(&v70, &((struct Hero *)&hero_us)->unk_20, 0.005f);
                addi_ab_004E8318(&v70, &v60);
                vec_set_length_us(&v80, &hero_us.facing_dir, -1.0f);
                addi_ab_004E8318(&v80, &v70);
                if (coll_line_us(&v80, &v70, 2, hero_us.body_moby, 0) != 0 &&
                    (coll_result_us.moby == 0 || coll_result_us.moby != obj)) {
                    return 0;
                }
                if (out != 0) {
                    vec_set_length_us(&v90, &((struct Hero *)&hero_us)->unk_20, 0.6f);
                    addi_ab_004E8318(&v90, &v60);
                    if (coll_sphere_push(&v90, 4, hero_us.body_moby, 0.45f) != 0) {
                        out->unk_34 |= 1;
                    } else {
                        out->unk_34 &= ~1;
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
                    addi_ab_004E8318(&v90, &vB0);
                    vec_set_length_us(&vA0, &((struct Hero *)&hero_us)->unk_20, -lo / 5.0f);
                    for (j = 0; j < 5; j++) {
                        if (coll_line_us(&v90, &vB0, 2, 0, 0) != 0) {
                            vec_set_length_us(&vC0, &coll_result_us.normal, 1.0f);
                            found = 1;
                            hero_set_up_component(&vC0, &vC0, 0.0f);
                            break;
                        }
                        addi_ab_004E8318(&v90, &vA0);
                        addi_ab_004E8318(&vB0, &vA0);
                    }
                    if (!found) {
                        return 0;
                    }
                    if (!(vec3_dot_us(&hero_us.facing_dir, &vC0) < fast_cos_us(1.13446403f))) {
                        return 0;
                    }
                    vcopy_004E8318(&v120, &v60);
                    step = 0.03f;
                    vec_set_length_us(&v110, &hero_us.down, -0.05f);
                    vec_set_length_us(&v100, &vC0, step);
                    lim = 2.4f;
                    t = 0.0f;
                    vec_add_ba(&vF0, &v100, &v110);
                    subi_ab_004E8318(&v100, &v110);
                    vec_add_ab(&vD0, &v120, &v100);
                    vec_add_ab(&vE0, &v120, &vF0);
                    do {
                        if (coll_line_us(&vE0, &vD0, 4, hero_us.body_moby, 0) == 0) {
                            if (out != 0) {
                                vcopy_004E8318(&out->unk_10, &v120);
                                vec_set_length_us(&v130, &vC0, half);
                                vec_set_length_us(&out->unk_00, &hero_us.down, -z);
                                vec_add_ba(&out->unk_00, &v130, &out->unk_00);
                                vec_add_ab(&out->unk_00, &out->unk_10, &out->unk_00);
                                out->angle = fast_atan2_us(vC0.x, vC0.y);
                                out->unk_28 = 1;
                            }
                            return 1;
                        }
                        t += step;
                        vcopy_004E8318(&v120, &coll_result_us.pos);
                        vec_add_ab(&vE0, &v120, &vF0);
                        vec_add_ab(&vD0, &v120, &v100);
                    } while (t < lim);
                }
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L01_004E4550 */
