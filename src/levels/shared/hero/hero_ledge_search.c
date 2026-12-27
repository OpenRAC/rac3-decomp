#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/globals_hero.h"
#include "structs/hero_types.h"
#include "structs/enemy.h"

/* localdecomp:start func_L02_004BDFD8 */
/* follows `hero_ledge_search_mp`, the multiplayer version of the same function */
#include "vu0.h"

typedef struct {
    vu0_v4 hang_pos;
    vu0_v4 edge_pos;
    u8 pad20[4];
    f32 yaw;
    s32 found;
    u8 pad2C[8];
    s32 flags;
    void *ground_moby;
} HeroLedgeSearchHeroLedgeGrab;

typedef struct {
    vu0_v4 facing_dir;
    u8 pad10[0x10];
    vu0_v4 unk_20;
    u8 pad30[0xF0 - 0x30];
    vu0_v4 intended_vel;
    u8 pad100[0x1D0 - 0x100];
    s16 no_grab_timer;
    u8 pad1D2[0x284 - 0x1D2];
    f32 radius;
    u8 pad288[0x2E0 - 0x288];
    vu0_v4 down;
    u8 pad2F0[0x33C - 0x2F0];
    f32 ground_clearance;
    u8 pad340[0x46E - 0x340];
    u8 past_jump_apex;
    u8 pad46F[0x500 - 0x46F];
    HeroLedgeSearchHeroLedgeGrab out500;
    u8 pad540[0xC18 - 0x540];
    f32 anim_frame;
    u8 padC1C[0x25C0 - 0xC1C];
    void *body_moby;
    s32 state;
    u8 pad25C8[4];
    s32 state_type;
    u8 pad25D0[0x25E4 - 0x25D0];
    u8 body_kind;
} HeroLedgeSearchStateLocal;


extern struct Hero hero;
extern struct CollisionOutput collision_output;
extern f32 hero_up_component(void *);
extern void vec_set_length(void *, void *, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 vec3_dot(void *, void *);
extern f32 fast_cos(f32);
extern f32 fast_atan2(f32, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 collision_hit_material(void);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern void hero_set_up_component(void *, void *, f32);
extern f32 hero_frame_angle_from_up(void *);
extern struct DamageRecord *moby_damage_record(void *);
extern u8 *moby_moving_collision(void *);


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
s32 hero_ledge_search(vu0_v4 *pos, void *rot, HeroLedgeSearchHeroLedgeGrab *out) {
    s32 can_grab;
    s32 i;
    s32 j;
    s32 ground_found;
    s32 r;
    s32 ok;
    void *ground_moby;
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
    if (hero.no_grab_timer != 0) {
        return 0;
    }
    can_grab = 0;
    if (hero.body_kind == 0) {
        if ((hero.state_type == 4 &&
             (hero.past_jump_apex != 0 || hero_up_component(&hero.intended_vel) < 0.0700000077f)) ||
            hero.state_type == 2 || hero.state == 8 || hero.state == 0x19 ||
            hero.state == 0x1A) {
            can_grab = 1;
        }
        if (hero.state == 0xE && hero.anim_frame < 37.0f) {
            can_grab = 0;
        }
    }
    if (out != &(*(HeroLedgeSearchStateLocal *)&hero).out500) {
        can_grab = 1;
    }
    if (can_grab != 0) {
        lo = -0.7f;
        up = 1.5f;
        h = 1.15f;
        z = -1.43f;
        w = 1.8f;
        {
            vu0_v4 probe_center;
            vu0_v4 probe_top;
            vu0_v4 probe_bottom;
            vu0_v4 probe_step;
            vu0_v4 t40;
            vu0_v4 to_ledge;
            vu0_v4 ledge_point;
            vu0_v4 v70;
            vu0_v4 v80;
            vu0_v4 v90;
            vu0_v4 vA0;

            vcopy_004BDFD8(&probe_center, pos);
            vec_set_length(&t40, &hero.facing_dir, hero.radius);
            vec_add_ba(&probe_center, &probe_center, &t40);
            vec_set_length(&t40, &(*(HeroLedgeSearchStateLocal *)&hero).unk_20, up + 0.15f);
            vec_add_ba(&probe_top, &probe_center, &t40);
            vec_set_length(&t40, &(*(HeroLedgeSearchStateLocal *)&hero).unk_20, -h);
            vec_add_ab(&probe_bottom, &probe_center, &t40);
            ground_found = 0;
            vec_set_length(&probe_step, &hero.facing_dir, 0.075f);
            for (i = 0; i < 4; i++) {
                addi_ab_004BDFD8(&probe_top, &probe_step);
                addi_ab_004BDFD8(&probe_bottom, &probe_step);
                if (coll_line(&probe_top, &probe_bottom, 4, hero.body_moby, 0) != 0) {
                    r = collision_hit_material();
                    if (r != 9 && r != 12 && r != 0 &&
                        hero_frame_angle_from_up(&collision_output.unk_40) < 0.349065840f) {
                        ground_found = 1;
                    }
                }
                if (ground_found) {
                    break;
                }
            }
            ground_moby = 0;
            if (ground_found) {
                f32 d;

                if (collision_output.unk_18 != 0) {
                    ok = 0;
                    m = moby_damage_record(collision_output.unk_18);
                    c = moby_moving_collision(collision_output.unk_18);
                    if (m != 0 && (m->target_flags & 1)) {
                        ok = 1;
                    } else if (c != 0) {
                        ok = c->unk_3C & 1;
                    }
                    if (!ok) {
                        return 0;
                    }
                    ground_moby = collision_output.unk_18;
                }
                if (out != 0) {
                    out->ground_moby = collision_output.unk_18;
                }
                vcopy_004BDFD8(&ledge_point, &collision_output.unk_20);
                vec_sub_ba(&to_ledge, &ledge_point, pos);
                if (up < hero_up_component(&to_ledge)) {
                    return 0;
                }
                vec_set_length(&v70, &(*(HeroLedgeSearchStateLocal *)&hero).unk_20, 0.005f);
                addi_ab_004BDFD8(&v70, &ledge_point);
                vec_set_length(&v80, &hero.facing_dir, -1.0f);
                addi_ab_004BDFD8(&v80, &v70);
                if (coll_line(&v80, &v70, 2, hero.body_moby, 0) != 0 &&
                    (collision_output.unk_18 == 0 || collision_output.unk_18 != ground_moby)) {
                    return 0;
                }
                if (out != 0) {
                    vec_set_length(&v90, &(*(HeroLedgeSearchStateLocal *)&hero).unk_20, 0.6f);
                    addi_ab_004BDFD8(&v90, &ledge_point);
                    if (coll_sphere_push(&v90, 4, hero.body_moby, 0.45f) != 0) {
                        out->flags |= 1;
                    } else {
                        out->flags &= ~1;
                    }
                }
                d = hero_up_component(&to_ledge);
                if (d + hero.ground_clearance < w) {
                    return 0;
                }
                if (d < 0.5f) {
                    return 0;
                }
                {
                    vu0_v4 vB0 = {1.0f, 0.0f, lo};
                    vu0_v4 wall_normal;
                    vu0_v4 vD0;
                    vu0_v4 vE0;
                    vu0_v4 vF0;
                    vu0_v4 v100;
                    vu0_v4 v110;
                    vu0_v4 v120;
                    vu0_v4 v130;
                    s32 found;
                    f32 t;

                    vec_rotate_by_matrix(&vB0, &vB0, &hero.facing_dir);
                    found = 0;
                    vec_add_ba(&vB0, &vB0, &ledge_point);
                    vec_sub_ab(&v90, pos, &vB0);
                    hero_set_up_component(&v90, &v90, 0.0f);
                    addi_ab_004BDFD8(&v90, &vB0);
                    vec_set_length(&vA0, &(*(HeroLedgeSearchStateLocal *)&hero).unk_20, -lo / 5.0f);
                    for (j = 0; j < 5; j++) {
                        if (coll_line(&v90, &vB0, 2, 0, 0) != 0) {
                            vec_set_length(&wall_normal, &collision_output.unk_40, 1.0f);
                            found = 1;
                            hero_set_up_component(&wall_normal, &wall_normal, 0.0f);
                            break;
                        }
                        addi_ab_004BDFD8(&v90, &vA0);
                        addi_ab_004BDFD8(&vB0, &vA0);
                    }
                    if (!found) {
                        return 0;
                    }
                    if (!(vec3_dot(&hero.facing_dir, &wall_normal) < fast_cos(1.13446403f))) {
                        return 0;
                    }
                    vcopy_004BDFD8(&v120, &ledge_point);
                    step = 0.03f;
                    vec_set_length(&v110, &hero.down, -0.05f);
                    vec_set_length(&v100, &wall_normal, step);
                    lim = 2.4f;
                    t = 0.0f;
                    vec_add_ba(&vF0, &v100, &v110);
                    subi_ab_004BDFD8(&v100, &v110);
                    vec_add_ab(&vD0, &v120, &v100);
                    vec_add_ab(&vE0, &v120, &vF0);
                    do {
                        if (coll_line(&vE0, &vD0, 4, hero.body_moby, 0) == 0) {
                            if (out != 0) {
                                vcopy_004BDFD8(&out->edge_pos, &v120);
                                vec_set_length(&v130, &wall_normal, 0.5f);
                                vec_set_length(&out->hang_pos, &hero.down, -z);
                                vec_add_ba(&out->hang_pos, &v130, &out->hang_pos);
                                vec_add_ab(&out->hang_pos, &out->edge_pos, &out->hang_pos);
                                out->yaw = fast_atan2(wall_normal.x, wall_normal.y);
                                out->found = 1;
                            }
                            return 1;
                        }
                        t += step;
                        vcopy_004BDFD8(&v120, &collision_output.unk_20);
                        vec_add_ab(&vE0, &v120, &vF0);
                        vec_add_ab(&vD0, &v120, &v100);
                    } while (t < lim);
                }
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L02_004BDFD8 */
