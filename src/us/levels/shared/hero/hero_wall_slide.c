#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/shared_hero_records.h"
#include "structs/hero_types.h"
/* localdecomp:start func_L01_004EB5D0 */
#include "vu0.h"
extern Hit_3A8 D_L01_001EAA00_3A8[] __asm__("D_L01_001EAA80");
extern u8 hero_intended_velocity_us[];
extern s32 collision_hit_count_us[];
extern struct Hero hero_us;


/* Probes along the direction of the hero's intended velocity and, against a surface steeper than
   50 degrees or of material 8 or 12, removes the part of the velocity that points into it. A
   nonzero force probes straight ahead even when he is barely moving. */
void hero_wall_slide_us(s32 force) {
    extern f32 hero_frame_length_xy(void *);
    extern void hero_point_local_us(void *, s32, f32, f32, f32);
    extern void hero_point_local_3A8b(void *, f32, f32, s32, f32) __asm__("func_L01_0050D110");
    extern f32 vec_length_xy_us(void *);
    extern void vec_set_length_us(void *, void *, f32);
    extern void hero_set_up_component(void *, void *, f32);
    extern void vec_scale_us(Vec4_3A8 *, Vec4_3A8 *, f32);
    extern s32 coll_line_us(void *, void *, s32, void *, void *);
    extern s32 collision_hit_material_us(void);
    extern f32 hero_frame_angle_from_up(void *);
    extern f32 vec3_dot_us(void *, void *);
    vu0_v4 origin, end, low, low_end;
    struct Hero *h;
    struct HeroWallSlideHeroBase *early;
    f32 height, distance;
    f32 slope;
    f32 zero = 0.0f;
    s32 kind;
    if (hero_frame_length_xy(hero_intended_velocity_us) < 0.00166666682f) {
        return;
    }
    early = hero_intended_velocity_us - 0xF0;
    height = 0.395f;
    distance = 0.5f;
    if ((u32)(early->state_type - 17) < 2) {
        height = 0.0f;
        distance = 0.7f;
    } else if (early->body_kind == 1) {
        height = 0.35f;
        distance = 0.27f;
    }
    hero_point_local_us(&origin, 1, 0.0f, 0.0f, height);
    hero_point_local_3A8b(&low, zero, zero, 1, height * 0.3f);
    if (force || vec_length_xy_us(hero_intended_velocity_us) < 0.01f) {
        vec_set_length_us(&end, &hero_us, distance);
        vec_set_length_us(&low_end, &hero_us, distance * 1.4f);
    } else {
        hero_set_up_component(&end, hero_intended_velocity_us, 0.0f);
        vec_set_length_us(&end, &end, distance);
        vec_scale_us((Vec4_3A8 *)&low_end, (Vec4_3A8 *)&end, 1.4f);
    }
    vec_add_ba(&end, &end, &origin);
    vec_add_ab(&low_end, &low_end, &low);
    kind = -1;
    if (coll_line_us(&low, &low_end, 2, hero_us.body_moby, 0) && collision_hit_count_us[0] > 0)
        kind = collision_hit_material_us();
    slope = 0.0f;
    if (coll_line_us(&origin, &end, 2, hero_us.body_moby, 0) && D_L01_001EAA00_3A8[0].count > 0)
        slope = hero_frame_angle_from_up(&D_L01_001EAA00_3A8[0].normal);
    if (slope >= DEG_TO_RAD(50.0f) || kind == 8 || kind == 12) {
        f32 dot;
        u8 *hit = (u8 *)D_L01_001EAA00_3A8;
        h = &hero_us;
        h->moby_stood_on = ((HeroWallSlideHit *)hit)->moby_stood_on;
        hero_set_up_component(hit + 0x40, hit + 0x40, 0.0f);
        vec_set_length_us(hit + 0x40, hit + 0x40, 1.0f);
        dot = vec3_dot_us(hit + 0x40, &h->intended_vel);
        if (dot < 0.0f) {
            vec_scale_us((Vec4_3A8 *)(hit + 0x40), (Vec4_3A8 *)(hit + 0x40), -dot);
            vec_add_ba(&h->intended_vel, &h->intended_vel, hit + 0x40);
        }
    }
}
/* localdecomp:end func_L01_004EB5D0 */
