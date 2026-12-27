#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/effects_types.h"
#include "structs/hero_types.h"


/* declared by functions of L01_0050F9E8.c, which this file was cut from */
extern struct Hero hero;

/* localdecomp:start func_L01_00513FD8 */
#include "vu0.h"
extern f32 hero_look_eye_height_body2;
extern f32 hero_look_side_offset_body2;
__asm__(".extern D_L01_001DBD58, 4");
__asm__(".extern D_L01_001DBD5C, 4");
/* Moves the first-person camera's eye: eases its height above the hero toward the target for the
   character and camera mode, places the eye along his up, keeps it above the water height while
   swimming and shifts it forward when looking down. */
void hero_eye_update(void) {
    extern void hero_set_up_component(GatlingVec4 *, GatlingVec4 *, f32);
    extern f32 hero_up_component(f32 *);
    extern f32 vec_distance(void *, void *);
    extern void approach_eased(f32 *, f32 *, f32, f32, f32, f32);
    extern void vec_set_length(void *, void *, f32);
    extern void vec_scale(f32 *, f32 *, f32);
    extern void vec_rotate_by_matrix(void *, void *, void *);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    f32 target_height;
    GatlingVec4 out;
    if (hero.look_eye_height == 0.0f) {
        if (hero.body_kind == 1) hero.look_eye_height = 1.1f;
        else if (hero.body_kind == 2) hero.look_eye_height = hero_look_eye_height_body2;
        else hero.look_eye_height = 1.75f;
    }
    switch (hero.body_kind) {
    case 1:
        target_height = 1.1f;
        if (hero.look_eye_height > target_height) hero.look_eye_height = target_height;
        if (hero.look_cam_offset.x != 0.0f) hero.look_cam_offset.x = -3.0f;
        break;
    case 2:
        target_height = hero_look_eye_height_body2;
        if (hero.look_eye_height > target_height) hero.look_eye_height = target_height;
        if (hero.look_cam_offset.x != 0.0f) hero.look_cam_offset.x = hero_look_side_offset_body2;
        break;
    default:
        if (hero.look_cam_mode == 2) {
            target_height = 1.75f;
            if (hero.state == 4) target_height = 1.0f;
        } else target_height = 2.0f;
        if (hero.look_cam_offset.x != 0.0f) hero.look_cam_offset.x = -6.0f;
    }
    {
    GatlingVec4 *transformed = (GatlingVec4 *)&hero.unk_14BC[84];
    HeroEyeView *h = (HeroEyeView *)((u8 *)transformed - 0x1510);
    GatlingVec4 *velocity = (GatlingVec4 *)((u8 *)transformed - 0x1400);
    *transformed = *velocity;
    if (h->mode == 1) {
        if (h->state_type == 4 && h->state != 0x86) {
            if (h->distance < 3.0f && !h->blocked) {
                f32 clearance;
                hero_set_up_component(transformed, velocity, 0.0f);
                h->scale -= hero_up_component(velocity->f);
                clearance = vec_distance(h->point, h->origin);
                if (clearance > 1.0f) clearance = h->distance;
                target_height = 2.0f - clearance;
            } else ((HeroEyeView *)&(*(struct Hero *)&hero))->blocked = 1;
        } else ((HeroEyeView *)&(*(struct Hero *)&hero))->blocked = 0;
    }
    }
    {
    f32 *eye_height = &hero.look_eye_height;
    HeroEyeView *h = (HeroEyeView *)((u8 *)eye_height - 0x16CC);
    approach_eased(eye_height, eye_height + 1, target_height, 0.006400000303983688f, 0.006400000303983688f, 0.64000004529953f);
    vec_set_length((u8 *)eye_height - 0x1AC, (u8 *)eye_height - 0x22C, h->scale);
    {
        vu0_q result;
        vu0_q origin;
        __asm__("lqc2 %0, %2\n\tlqc2 %1, %3\n\tvadd.xyz %0, %0, %1"
            : "=j"(result), "=j"(origin)
            : "m"(*(GatlingVec4 *)((u8 *)eye_height - 0x1AC)), "m"(*(GatlingVec4 *)h->origin));
        __asm__("sqc2 %1, %0" : "=m"(*(GatlingVec4 *)((u8 *)eye_height - 0x1AC)) : "j"(result));
    }
    if (h->state_type == 25 || h->state == 107) {
        if (h->position.f[2] < h->height + 0.75f) h->position.f[2] = h->height + 0.75f;
    }
    }
    {
    HeroEyeView *h = (HeroEyeView *)&hero;
    if (h->angle > 0.0f) {
        GatlingVec4 zero = { 0 };
        zero.f[0] = fast_cos(h->angle);
        zero.f[2] = fast_sin(h->angle);
        out = zero;
        vec_scale(out.f, out.f, h->angle / 1.5707963705062866f * 0.44999998807907104f);
        vec_rotate_by_matrix(&out, out.f, &h->rotation);
        __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
            : "=m"(h->position) : "m"(h->position), "m"(out) : "vf1", "vf2");
    }
    }
}
/* localdecomp:end func_L01_00513FD8 */
