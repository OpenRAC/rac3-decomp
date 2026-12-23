#include "common.h"
#include "names/levels/data_07.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L07_003CAF20 */
#include "vu0.h"
extern s32 moby_state_entered(void *);
extern s32 timer_tick(void *);
extern void moby_remove(void *);
extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void moby_list_coll_on(void);
extern void moby_list_coll_off(void);
extern s32 coll_line(void *, void *, s32, void *, void *);
extern f32 vec_distance(void *, void *);
extern void laser_bolt_impact_fx(void *);
extern void tracer_impact_embers(void *);
extern void draw_callback_add(void *, void *);
extern void laser_bolt_draw(void *);
extern u8 zero_vector[8];
typedef struct { u8 *g; s32 pad; f32 v[4]; } LaserBoltLineHit;
extern LaserBoltLineHit annihilation_line_hit_moby;

static __inline__ void step_003CAF20(vu0_v4 *out, u8 *pos, u8 *vel) {
    if (*(f32 *)(vel + 0x20) < vec_length(vel)) {
        vec_add_ab(out, pos, vel);
    } else {
        vec_set_length(out, vel, *(f32 *)(vel + 0x20));
        vec_add_ab(out, out, pos);
    }
}

/* Update of the bolt: moves it, tests the path ahead for a hit (with damage and impact effects,
   timing its remaining life to the hit point), queues its ribbon draw and removes it when its
   time is up or it leaves the world. */
void laser_bolt_update(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    vu0_v4 old;
    vu0_v4 next_pos;
    u8 damage[0x30] __attribute__((aligned(16)));
    void *owner;
    u8 *hit_moby;
    s32 hit;
    s32 frames;
    f32 travel_time;

    old = *(vu0_v4 *)(moby + 0x10);
    if (moby[0x20] == 0) {
        if (moby_state_entered(moby) == 0) {
            vec_add_ab(moby + 0x10, moby + 0x10, vars);
        }
        if (timer_tick(vars + 0x24) != 0) {
            moby_remove(moby);
            return;
        }
        if (*(s32 *)(vars + 0x30) == 0) {
            step_003CAF20(&next_pos, moby + 0x10, vars);
            damage_info_fill(damage, moby, 0x10001, *(f32 *)(vars + 0x34), zero_vector);
            *(s32 *)(damage + 0x28) = *(s32 *)(vars + 0x44);
            owner = *(void **)(moby + 0xB8);
            moby_list_coll_on();
            hit = coll_line(moby + 0x10, &next_pos, 0x10, owner, damage);
            if (hit != 0) {
                hit_moby = annihilation_line_hit_moby.g;
                if (hit_moby != 0 && *(s16 *)(hit_moby + 0xAA) == 0x186D && hit_moby[0x20] != 2 && hit_moby[0x20] != 5) {
                    hit_moby[0x20] = 4;
                }
            }
            moby_list_coll_off();
            if (hit != 0) {
                *(s32 *)(vars + 0x30) = 1;
                *(vu0_v4 *)(vars + 0x10) = *(vu0_v4 *)annihilation_line_hit_moby.v;
                travel_time = vec_distance(moby + 0x10, vars + 0x10) / vec_length(vars);
                frames = ((s32)travel_time * 5 + 2) / 6;
                *(s32 *)(vars + 0x24) = frames;
                *(f32 *)(vars + 0x28) = 1.0f / frames;
                if (annihilation_line_hit_moby.g == 0) {
                    laser_bolt_impact_fx(moby);
                } else {
                    tracer_impact_embers(vars + 0x10);
                }
            }
        }
        draw_callback_add(laser_bolt_draw, moby);
    }
    if (*(f32 *)(moby + 0x10) < 2.0f || 1021.0f < *(f32 *)(moby + 0x10) ||
        *(f32 *)(moby + 0x14) < 2.0f || 1021.0f < *(f32 *)(moby + 0x14) ||
        *(f32 *)(moby + 0x18) < 2.0f || 1021.0f < *(f32 *)(moby + 0x18)) {
        moby_remove(moby);
    }
}
/* localdecomp:end func_L07_003CAF20 */

/* localdecomp:start func_L07_003CB1F8 */
#include "vu0.h"

typedef struct { f32 u, v; } LaserBoltUv;
typedef struct { vu0_v4 p[4]; s32 c[4]; LaserBoltUv uv[4]; u8 p70[0x20]; } LaserBoltQuad;
typedef struct {
    vu0_v4 velocity;
    vu0_v4 hit_point;
    f32 len;
    s32 frames_left;
    f32 alpha_per_frame;
    f32 scroll;
    s32 has_hit;
} LaserBoltVars;
typedef struct {
    vu0_v4 pos;
    u8 pad[0x460 - 0x10];
} LaserBoltCamera;

extern s32 view_index_annihilation;
__asm__(".extern D_L07_001D52F0, 16");
extern LaserBoltCamera annihilation_camera[];
__asm__(".extern D_L07_001DE668, 4");
__asm__(".extern D_L07_001DE66C, 4");
__asm__(".extern D_L07_001DE670, 4");
__asm__(".extern D_L07_001DE674, 4");
__asm__(".extern D_L07_001DE678, 4");
__asm__(".extern D_L07_001DE67C, 4");
__asm__(".extern D_L07_001DE680, 4");
__asm__(".extern D_L07_001DE684, 4");
__asm__(".extern D_L07_001DE688, 4");
extern s32 laser_bolt_outer_red;
extern s32 laser_bolt_outer_green;
extern s32 laser_bolt_outer_blue;
extern s32 laser_bolt_outer_alpha;
extern f32 laser_bolt_end_fraction;
extern s32 laser_bolt_core_red;
extern s32 laser_bolt_core_green;
extern s32 laser_bolt_core_blue;
extern s32 laser_bolt_core_alpha;

extern void fx_quad_setup(void *, s32, s32, s32);
extern void fx_quad_draw(void *, s32, s32);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void vec_scale(void *, void *, f32);

/* Draw callback of the bolt: draws it as scrolling camera-facing ribbon quads in two layers,
   fading as its life runs out and ending at the hit point once it has hit. */
void laser_bolt_draw(void *moby_ptr)
{
    u8 *moby = moby_ptr;
    LaserBoltVars *vars = *(LaserBoltVars **)(moby + 0x68);
    LaserBoltQuad quad;
    vu0_v4 start;
    vu0_v4 tip;
    vu0_v4 along;
    vu0_v4 t0, t1, t2, t3, t4, t5, t6, t7;
    vu0_v4 from_camera;
    vu0_v4 side;
    vu0_v4 g;
    vu0_v4 h;
    vu0_v4 k;
    f32 alpha;
    s32 i;

    if (moby == 0) return;
    if (moby[0x20] == 0xFE) return;
    if (moby[0x20] == 0xFD) return;
    if (vars == 0) return;

    start = *(vu0_v4 *)(moby + 0x10);
    if (vars->has_hit != 0) {
        tip = vars->hit_point;
        vec_sub_ab(&along, &tip, &start);
    } else {
        vec_set_length(&along, vars, vars->len);
        vec_add_ab(&tip, &start, &along);
    }

    alpha = vars->frames_left * vars->alpha_per_frame;
    fx_quad_setup(&quad, 0x17, 0, 0x80);
    quad.c[1] = ((s32)(alpha * 64.0f) << 24) | 0x108080;
    quad.c[0] = ((s32)(alpha * 64.0f) << 24) | 0x108080;
    quad.c[3] = ((s32)(alpha * 64.0f) << 24) | 0x101080;
    quad.c[2] = ((s32)(alpha * 64.0f) << 24) | 0x101080;
    quad.uv[0].u = 0.0f;
    quad.uv[0].v = 0.0f;
    quad.uv[1].u = 0.0f;
    quad.uv[1].v = 1.0f;
    quad.uv[2].u = 1.0f;
    quad.uv[2].v = 0.0f;
    quad.uv[3].u = 1.0f;
    quad.uv[3].v = 1.0f;
    for (i = 0; i < 4; i++) {
        quad.uv[i].u -= vars->scroll;
        if (quad.uv[i].u <= 7.0f) {
            quad.uv[i].u += 7.0f;
        }
    }
    vars->scroll += 0.1f;
    if (4.0f <= vars->scroll) {
        vars->scroll -= 4.0f;
    }

    vec_sub_ab(&from_camera, moby + 0x10, &annihilation_camera[view_index_annihilation]);
    vec3_cross(&side, &from_camera, &along);
    vec_set_length(&side, &side, 0.1f);
    vec_scale(&g, &along, laser_bolt_end_fraction);
    vec_scale(&h, &along, 1.0f - laser_bolt_end_fraction);
    vec_scale(&k, &along, 0.5f);
    vec_add_ba(&g, &g, &start);
    vec_add_ab(&h, &h, &start);
    vec_add_ab(&k, &k, &start);
    vec_add_ab(&t0, &start, &side);
    vec_sub_ba(&t1, &start, &side);
    vec_add_ab(&t2, &g, &side);
    vec_sub_ba(&t3, &g, &side);
    vec_add_ab(&t4, &h, &side);
    vec_sub_ba(&t5, &h, &side);
    vec_add_ab(&t6, &tip, &side);
    vec_sub_ba(&t7, &tip, &side);

    quad.p[0] = t0;
    quad.p[1] = t1;
    quad.p[2] = t2;
    quad.p[3] = t3;
    quad.c[0] = (laser_bolt_outer_blue << 16) | (laser_bolt_outer_green << 8) | laser_bolt_outer_red;
    quad.c[1] = (laser_bolt_outer_blue << 16) | (laser_bolt_outer_green << 8) | laser_bolt_outer_red;
    quad.c[2] = (laser_bolt_outer_alpha << 24) | (laser_bolt_outer_blue << 16) | (laser_bolt_outer_green << 8) | laser_bolt_outer_red;
    quad.c[3] = (laser_bolt_outer_alpha << 24) | (laser_bolt_outer_blue << 16) | (laser_bolt_outer_green << 8) | laser_bolt_outer_red;
    fx_quad_draw(&quad, 0, 0);

    quad.p[0] = t4;
    quad.p[1] = t5;
    quad.c[0] = (laser_bolt_outer_alpha << 24) | (laser_bolt_outer_blue << 16) | (laser_bolt_outer_green << 8) | laser_bolt_outer_red;
    quad.c[1] = (laser_bolt_outer_alpha << 24) | (laser_bolt_outer_blue << 16) | (laser_bolt_outer_green << 8) | laser_bolt_outer_red;
    fx_quad_draw(&quad, 0, 0);

    quad.p[2] = t6;
    quad.p[3] = t7;
    quad.c[2] = (laser_bolt_outer_blue << 16) | (laser_bolt_outer_green << 8) | laser_bolt_outer_red;
    quad.c[3] = (laser_bolt_outer_blue << 16) | (laser_bolt_outer_green << 8) | laser_bolt_outer_red;
    fx_quad_draw(&quad, 0, 0);

    fx_quad_setup(&quad, 0xE, 1, 0x80);
    quad.c[3] = ((s32)(alpha * 64.0f) << 24) | 0x40FF;
    quad.c[2] = ((s32)(alpha * 64.0f) << 24) | 0x40FF;
    quad.c[1] = ((s32)(alpha * 64.0f) << 24) | 0x40FF;
    quad.c[0] = ((s32)(alpha * 64.0f) << 24) | 0x40FF;
    quad.uv[0].u = 0.0f;
    quad.uv[0].v = 0.0f;
    quad.uv[1].u = 0.0f;
    quad.uv[1].v = 1.0f;
    quad.uv[2].u = 1.0f;
    quad.uv[2].v = 0.0f;
    quad.uv[3].u = 1.0f;
    quad.uv[3].v = 1.0f;
    vec_set_length(&side, &side, 0.6f);
    vec_add_ba(&t0, &start, &side);
    vec_sub_ba(&t1, &start, &side);
    vec_add_ba(&t2, &k, &side);
    vec_sub_ba(&t3, &k, &side);
    vec_add_ba(&t4, &tip, &side);
    vec_sub_ab(&t5, &tip, &side);

    quad.p[0] = t0;
    quad.p[1] = t1;
    quad.p[2] = t2;
    quad.p[3] = t3;
    quad.c[0] = (laser_bolt_core_blue << 16) | (laser_bolt_core_green << 8) | laser_bolt_core_red;
    quad.c[1] = (laser_bolt_core_blue << 16) | (laser_bolt_core_green << 8) | laser_bolt_core_red;
    quad.c[2] = (laser_bolt_core_alpha << 24) | (laser_bolt_core_blue << 16) | (laser_bolt_core_green << 8) | laser_bolt_core_red;
    quad.c[3] = (laser_bolt_core_alpha << 24) | (laser_bolt_core_blue << 16) | (laser_bolt_core_green << 8) | laser_bolt_core_red;
    fx_quad_draw(&quad, 0, 0);

    quad.p[0] = t4;
    quad.p[1] = t5;
    fx_quad_draw(&quad, 0, 0);
}
/* localdecomp:end func_L07_003CB1F8 */
