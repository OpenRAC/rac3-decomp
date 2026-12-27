#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/globals_hero.h"


/* localdecomp:start func_L02_004C4938 */
#include "vu0.h"

extern struct Hero hero;
extern struct CollisionOutput collision_output;
__asm__(".extern D_L02_001E8040, 16");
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

/* While the hero moves, probes ahead at two heights for a steep wall (50 degrees or more) and
   removes the part of his velocity going into it. use_facing probes along his facing instead of
   his velocity. */
void hero_wall_push_out(s32 use_facing)
{
    vu0_v4 probe_from;
    vu0_v4 probe_to;
    vu0_v4 low_from;
    vu0_v4 low_to;
    f32 probe_height;
    f32 probe_length;
    f32 wall_angle;
    f32 into_wall;
    s32 low_material;

    if (hero_frame_length_xy(&hero.intended_vel) < 0.002f) {
        return;
    }
    probe_height = 0.395f;
    probe_length = 0.5f;
    if ((u32)(hero.state_type - 0x11) < 2) {
        probe_height = 0.0f;
        probe_length = 0.7f;
    }
    hero_point_local(&probe_from.x, 0.0f, 0.0f, probe_height, 1);
    hero_point_local(&low_from.x, 0.0f, 0.0f, probe_height * 0.3f, 1);
    if (use_facing != 0 || vec_length_xy(&hero.intended_vel) < 0.01f) {
        vec_set_length(&probe_to, &hero.facing_dir, probe_length);
        vec_set_length(&low_to, &hero.facing_dir, probe_length * 1.4f);
    } else {
        hero_set_up_component(&probe_to, &hero.intended_vel, 0.0f);
        vec_set_length(&probe_to, &probe_to, probe_length);
        vec_scale(&low_to, &probe_to, 1.4f);
    }
    vec_add_ba(&probe_to, &probe_to, &probe_from);
    vec_add_ab(&low_to, &low_to, &low_from);
    low_material = -1;
    if (coll_line(&low_from, &low_to, 2, hero.body_moby, 0) != 0 && collision_output.unk_1C > 0) {
        low_material = collision_hit_material();
    }
    wall_angle = 0.0f;
    if (coll_line(&probe_from, &probe_to, 2, hero.body_moby, 0) != 0 && collision_output.unk_1C > 0) {
        wall_angle = hero_frame_angle_from_up(&collision_output.unk_40);
    }
    if (wall_angle >= 0.87266463f || low_material == 8 || low_material == 12) {
        hero.moby_stood_on = collision_output.unk_18;
        hero_set_up_component(&collision_output.unk_40, &collision_output.unk_40, 0.0f);
        vec_set_length(&collision_output.unk_40, &collision_output.unk_40, 1.0f);
        into_wall = vec3_dot(&collision_output.unk_40, &hero.intended_vel);
        if (into_wall < 0.0f) {
            vec_scale(&collision_output.unk_40, &collision_output.unk_40, -into_wall);
            vec_add_ba(&hero.intended_vel, &hero.intended_vel, &collision_output.unk_40);
        }
    }
}
/* localdecomp:end func_L02_004C4938 */
