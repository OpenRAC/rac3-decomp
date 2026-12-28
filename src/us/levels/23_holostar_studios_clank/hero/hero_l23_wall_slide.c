#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/globals_gameplay.h"

/*
 * NTSC-U version of `hero_l23_wall_slide`. Constants changed from PAL to NTSC-U: 0.002 ->
 * 0.00166667.
 */

/* localdecomp:start func_L23_004CD8D8 */
#include "vu0.h"
extern struct Hero hero_us;
extern struct CollResult coll_result_holostar_us;
__asm__(".extern D_L23_001E8800, 16");
extern f32 hero_frame_length_xy(void *);
extern void hero_point_local_us(f32 *, f32, f32, f32, s32);
extern f32 vec_length_xy_us(void *);
extern void vec_set_length_us(void *, void *, f32);
extern void hero_set_up_component(void *dst, void *src, f32 k);
extern void func_0038CE20(void *, void *, f32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern s32 collision_hit_material_us(void);
extern f32 hero_frame_angle_from_up(void *);
extern f32 func_0038CE68(void *, void *);

/* Casts two short line probes from the hero's position (heights depend on the hero's state) and, on
 * hitting a steep enough surface, records the hit and pushes the hero's position out along it. */
void hero_l23_wall_slide_us(s32 force)
{
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 c;
    vu0_v4 d;
    f32 h;
    f32 k;
    f32 f;
    f32 g;
    s32 r;

    if (hero_frame_length_xy(&hero_us.intended_vel) < 0.00166666682f) {
        return;
    }
    h = 0.395f;
    k = 0.5f;
    if ((u32)(hero_us.state_type - 0x11) < 2) {
        h = 0.0f;
        k = 0.7f;
    } else if (hero_us.body_kind == 1) {
        h = 0.35f;
        k = 0.27f;
    } else if (hero_us.body_kind == 2) {
        h = 0.75f;
        k = 3.75f;
    }
    hero_point_local_us(&a.x, 0.0f, 0.0f, h, 1);
    hero_point_local_us(&c.x, 0.0f, 0.0f, h * 0.3f, 1);
    if (force != 0 || vec_length_xy_us(&hero_us.intended_vel) < 0.01f) {
        vec_set_length_us(&b, &hero_us.facing_dir, k);
        vec_set_length_us(&d, &hero_us.facing_dir, k * 1.4f);
    } else {
        hero_set_up_component(&b, &hero_us.intended_vel, 0.0f);
        vec_set_length_us(&b, &b, k);
        func_0038CE20(&d, &b, 1.4f);
    }
    vec_add_ba(&b, &b, &a);
    vec_add_ab(&d, &d, &c);
    r = -1;
    if (coll_line_us(&c, &d, 2, hero_us.body_moby, 0) != 0 && coll_result_holostar_us.surface > 0) {
        r = collision_hit_material_us();
    }
    f = 0.0f;
    if (coll_line_us(&a, &b, 2, hero_us.body_moby, 0) != 0 && coll_result_holostar_us.surface > 0) {
        f = hero_frame_angle_from_up(&coll_result_holostar_us.normal);
    }
    if (f >= DEG_TO_RAD(50.0f) || r == 8 || r == 12) {
        hero_us.moby_stood_on = coll_result_holostar_us.moby;
        hero_set_up_component(&coll_result_holostar_us.normal, &coll_result_holostar_us.normal, 0.0f);
        vec_set_length_us(&coll_result_holostar_us.normal, &coll_result_holostar_us.normal, 1.0f);
        g = func_0038CE68(&coll_result_holostar_us.normal, &hero_us.intended_vel);
        if (g < 0.0f) {
            func_0038CE20(&coll_result_holostar_us.normal, &coll_result_holostar_us.normal, -g);
            vec_add_ba(&hero_us.intended_vel, &hero_us.intended_vel, &coll_result_holostar_us.normal);
        }
    }
}
/* localdecomp:end func_L23_004CD8D8 */
