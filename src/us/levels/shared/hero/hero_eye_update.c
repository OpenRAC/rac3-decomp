#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "common.h"
#include "structs/effects_types.h"
#include "structs/hero_types.h"
extern struct Hero hero_us;
/* localdecomp:start func_L01_00510000 */
#include "vu0.h"
extern f32 hero_look_eye_height_body2_us;
extern f32 hero_look_side_offset_body2_us;
__asm__(".extern D_L01_001DBD98, 4");
__asm__(".extern D_L01_001DBD9C, 4");
/* Moves the first-person camera's eye: eases its height above the hero toward the target for the
   character and camera mode, places the eye along his up, keeps it above the water height while
   swimming and shifts it forward when looking down. */
void hero_eye_update_us(void) {
    extern void hero_set_up_component(GatlingVec4 *, GatlingVec4 *, f32);
    extern f32 hero_up_component(f32 *);
    extern f32 vec_distance_us(void *, void *);
    extern void approach_eased_us(f32 *, f32 *, f32, f32, f32, f32);
    extern void vec_set_length_us(void *, void *, f32);
    extern void vec_scale_us(f32 *, f32 *, f32);
    extern void vec_rotate_by_matrix_us(void *, void *, void *);
    extern f32 fast_cos_us(f32);
    extern f32 fast_sin_us(f32);
    f32 scale;
    GatlingVec4 out;
    if (hero_us.look_eye_height == 0.0f) {
        if (hero_us.body_kind == 1) hero_us.look_eye_height = 1.1f;
        else if (hero_us.body_kind == 2) hero_us.look_eye_height = hero_look_eye_height_body2_us;
        else hero_us.look_eye_height = 1.75f;
    }
    switch (hero_us.body_kind) {
    case 1:
        scale = 1.1f;
        if (hero_us.look_eye_height > scale) hero_us.look_eye_height = scale;
        if (hero_us.look_cam_offset.x != 0.0f) hero_us.look_cam_offset.x = -3.0f;
        break;
    case 2:
        scale = hero_look_eye_height_body2_us;
        if (hero_us.look_eye_height > scale) hero_us.look_eye_height = scale;
        if (hero_us.look_cam_offset.x != 0.0f) hero_us.look_cam_offset.x = hero_look_side_offset_body2_us;
        break;
    default:
        if (hero_us.look_cam_mode == 2) {
            scale = 1.75f;
            if (hero_us.state == 4) scale = 1.0f;
        } else scale = 2.0f;
        if (hero_us.look_cam_offset.x != 0.0f) hero_us.look_cam_offset.x = -6.0f;
    }
    {
    GatlingVec4 *transformed = (GatlingVec4 *)&hero_us.unk_14BC[84];
    HeroEyeView *h = (HeroEyeView *)((u8 *)transformed - 0x1510);
    GatlingVec4 *velocity = (GatlingVec4 *)((u8 *)transformed - 0x1400);
    *transformed = *velocity;
    if (h->mode == 1) {
        if (h->state_type == 4 && h->state != 0x86) {
            if (h->distance < 3.0f && !h->blocked) {
                f32 d;
                hero_set_up_component(transformed, velocity, 0.0f);
                h->scale -= hero_up_component(velocity->f);
                d = vec_distance_us(h->point, h->origin);
                if (d > 1.0f) d = h->distance;
                scale = 2.0f - d;
            } else ((HeroEyeView *)&(*(struct Hero *)&hero_us))->blocked = 1;
        } else ((HeroEyeView *)&(*(struct Hero *)&hero_us))->blocked = 0;
    }
    }
    {
    f32 *current = &hero_us.look_eye_height;
    HeroEyeView *h = (HeroEyeView *)((u8 *)current - 0x16CC);
    approach_eased_us(current, current + 1, scale, 0.00444444455f, 0.00444444455f, 0.533333361f);
    vec_set_length_us((u8 *)current - 0x1AC, (u8 *)current - 0x22C, h->scale);
    {
        vu0_q result;
        vu0_q origin;
        __asm__("lqc2 %0, %2\n\tlqc2 %1, %3\n\tvadd.xyz %0, %0, %1"
            : "=j"(result), "=j"(origin)
            : "m"(*(GatlingVec4 *)((u8 *)current - 0x1AC)), "m"(*(GatlingVec4 *)h->origin));
        __asm__("sqc2 %1, %0" : "=m"(*(GatlingVec4 *)((u8 *)current - 0x1AC)) : "j"(result));
    }
    if (h->state_type == 25 || h->state == 107) {
        if (h->position.f[2] < h->height + 0.75f) h->position.f[2] = h->height + 0.75f;
    }
    }
    {
    HeroEyeView *h = (HeroEyeView *)&hero_us;
    if (h->angle > 0.0f) {
        GatlingVec4 zero = { 0 };
        zero.f[0] = fast_cos_us(h->angle);
        zero.f[2] = fast_sin_us(h->angle);
        out = zero;
        vec_scale_us(out.f, out.f, h->angle / 1.5707963705062866f * 0.44999998807907104f);
        vec_rotate_by_matrix_us(&out, out.f, &h->rotation);
        __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
            : "=m"(h->position) : "m"(h->position), "m"(out) : "vf1", "vf2");
    }
    }
}
/* localdecomp:end func_L01_00510000 */
