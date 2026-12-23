#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L30_004BD6C0 */
#include "vu0.h"
#include "structs/hero.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_004BD6C0;

extern struct Hero hero;
typedef struct {
    u8 pad0[0x18];
    struct Moby *moby;
    s32 count;
    u8 pad20[0x20];
    V4_004BD6C0 normal;
} HeroWallProbeCollResult;

extern HeroWallProbeCollResult coll_result;
extern f32 hero_frame_length_xy(void *);
extern void hero_point_local(void *, f32, f32, f32, s32);
extern f32 vec_length_xy(void *);
extern void vec_set_length(void *, void *, f32);
extern void hero_set_up_component(void *, void *, f32);
extern void vec_scale(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 collision_hit_material(void);
extern f32 hero_frame_angle_from_up(void *);
extern f32 vec3_dot(void *, void *);

/* Probes ahead along the hero's intended velocity and, when it meets a surface steeper than 50
   degrees or of material 8 or 12, removes the part of the velocity going into it. force probes
   along his facing instead. */
void hero_wall_slide_vidcomic(s32 force) {
    V4_004BD6C0 probe_start;
    V4_004BD6C0 probe_end;
    V4_004BD6C0 low_start;
    V4_004BD6C0 low_end;
    f32 slope;
    f32 height;
    f32 reach;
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
    } else if (hero.body_kind == 5) {
        height = 0.4f;
        reach = 0.9f;
    }
    hero_point_local(&probe_start, 0.0f, 0.0f, height, 1);
    hero_point_local(&low_start, 0.0f, 0.0f, height * 0.3f, 1);
    if (force != 0 || vec_length_xy(&hero.intended_vel) < 0.01f) {
        vec_set_length(&probe_end, &hero, reach);
        vec_set_length(&low_end, &hero, reach * 1.4f);
    } else {
        hero_set_up_component(&probe_end, &hero.intended_vel, 0.0f);
        vec_set_length(&probe_end, &probe_end, reach);
        vec_scale(&low_end, &probe_end, 1.4f);
    }
    vec_add_ba(&probe_end, &probe_end, &probe_start);
    vec_add_ab(&low_end, &low_end, &low_start);
    material = -1;
    if (coll_line(&low_start, &low_end, 2, hero.body_moby, 0) && coll_result.count > 0) {
        material = collision_hit_material();
    }
    slope = 0.0f;
    if (coll_line(&probe_start, &probe_end, 2, hero.body_moby, 0) && coll_result.count > 0) {
        slope = hero_frame_angle_from_up(&coll_result.normal);
    }
    if (slope >= 0.87266463f || material == 8 || material == 12) {
        f32 into_wall;
        hero.moby_stood_on = coll_result.moby;
        hero_set_up_component(&coll_result.normal, &coll_result.normal, 0.0f);
        vec_set_length(&coll_result.normal, &coll_result.normal, 1.0f);
        into_wall = vec3_dot(&coll_result.normal, &hero.intended_vel);
        if (into_wall < 0.0f) {
            vec_scale(&coll_result.normal, &coll_result.normal, -into_wall);
            vec_add_ba(&hero.intended_vel, &hero.intended_vel, &coll_result.normal);
        }
    }
}
/* localdecomp:end func_L30_004BD6C0 */
