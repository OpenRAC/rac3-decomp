#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_23.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_23.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L23_004D1678 */
#include "vu0.h"
extern struct Hero hero;
extern struct CollResult coll_hit_result;
__asm__(".extern D_L23_001E8780, 16");
extern f32 hero_frame_length_xy(void *);
extern void hero_point_local(f32 *, f32, f32, f32, s32);
extern f32 vec_length_xy(void *);
extern void vec_set_length(void *, void *, f32);
extern void hero_set_up_component(void *dst, void *src, f32 k);
extern void vec_scale(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 collision_hit_material(void);
extern f32 hero_frame_angle_from_up(void *);
extern f32 vec3_dot(void *, void *);

/* Stops the hero moving into walls: casts two lines ahead at different heights and, on a steep
   hit or material 8 or 12, removes the part of the velocity that points into the surface. With
   `force` set, or when nearly still, the lines follow the facing direction. */
void hero_l23_wall_slide(s32 force)
{
    vu0_v4 upper_start;
    vu0_v4 upper_end;
    vu0_v4 lower_start;
    vu0_v4 lower_end;
    f32 height;
    f32 reach;
    f32 surface_angle;
    f32 into_wall;
    s32 material;

    if (hero_frame_length_xy(&hero.intended_vel) < 0.002f) {
        return;
    }
    height = 0.395f;
    reach = 0.5f;
    if ((u32)(hero.state_type - 0x11) < 2) {
        height = 0.0f;
        reach = 0.7f;
    } else if (hero.body_kind == 1) {
        height = 0.35f;
        reach = 0.27f;
    } else if (hero.body_kind == 2) {
        height = 0.75f;
        reach = 3.75f;
    }
    hero_point_local(&upper_start.x, 0.0f, 0.0f, height, 1);
    hero_point_local(&lower_start.x, 0.0f, 0.0f, height * 0.3f, 1);
    if (force != 0 || vec_length_xy(&hero.intended_vel) < 0.01f) {
        vec_set_length(&upper_end, &hero.facing_dir, reach);
        vec_set_length(&lower_end, &hero.facing_dir, reach * 1.4f);
    } else {
        hero_set_up_component(&upper_end, &hero.intended_vel, 0.0f);
        vec_set_length(&upper_end, &upper_end, reach);
        vec_scale(&lower_end, &upper_end, 1.4f);
    }
    vec_add_ba(&upper_end, &upper_end, &upper_start);
    vec_add_ab(&lower_end, &lower_end, &lower_start);
    material = -1;
    if (coll_line(&lower_start, &lower_end, 2, hero.body_moby, 0) != 0 && coll_hit_result.surface > 0) {
        material = collision_hit_material();
    }
    surface_angle = 0.0f;
    if (coll_line(&upper_start, &upper_end, 2, hero.body_moby, 0) != 0 && coll_hit_result.surface > 0) {
        surface_angle = hero_frame_angle_from_up(&coll_hit_result.normal);
    }
    if (surface_angle >= 0.87266463f || material == 8 || material == 12) {
        hero.moby_stood_on = coll_hit_result.moby;
        hero_set_up_component(&coll_hit_result.normal, &coll_hit_result.normal, 0.0f);
        vec_set_length(&coll_hit_result.normal, &coll_hit_result.normal, 1.0f);
        into_wall = vec3_dot(&coll_hit_result.normal, &hero.intended_vel);
        if (into_wall < 0.0f) {
            vec_scale(&coll_hit_result.normal, &coll_hit_result.normal, -into_wall);
            vec_add_ba(&hero.intended_vel, &hero.intended_vel, &coll_hit_result.normal);
        }
    }
}
/* localdecomp:end func_L23_004D1678 */
