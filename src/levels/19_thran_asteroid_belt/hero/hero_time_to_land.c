#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_19.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L19_00501FE0 */
extern u8 hero[];
typedef struct { f32 x68; u8 pad6C[0x80 - 0x6C]; u8 x80[1]; } ThranCollHitZView;
extern ThranCollHitZView coll_hit_point_z;
extern vu0_v4 coll_hit_point_thran;
extern void vec_scale(void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern void coll_segment_clip_positive(void *, void *);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern f32 hero_frame_angle_from_up(void *);
extern f32 hero_up_component(void *);
extern s32 quadratic_solve(f32 *, f32 *, f32, f32, f32);

/* Predicts how many frames the airborne hero has left before reaching a height or surface under
   the given gravity, and returns frames unchanged when it cannot tell. In normal gravity
   target_z is the height to reach; a negative value means probe along the path over the next
   frames for ground flatter than 50 degrees. With the other two gravity modes (+0x25F4 = 1 or 2)
   target_z is ignored and the probe's hit point is used. */
f32 hero_time_to_land(f32 frames, f32 gravity, f32 target_z) {
    vu0_v4 predicted_pos;
    vu0_v4 d;
    vu0_v4 s;
    vu0_v4 ray_start;
    u8 *ratchet;
    u8 *h2;
    f32 quad_b;

    ratchet = hero;
    switch (ratchet[0x25F4]) {
    case 0: {
        f32 root, other_root;
        if (target_z < 0.0f) {
            vec_scale(&predicted_pos, ratchet + 0xF0, frames);
            predicted_pos.z -= (frames * frames + frames) * 0.5f * gravity;
            vec_add_ba(&predicted_pos, &predicted_pos, ratchet + 0x80);
            d = *(vu0_v4 *)(ratchet + 0x80);
            coll_segment_clip_positive(&d, &predicted_pos);
            d = *(vu0_v4 *)(ratchet + 0x80);
            if (coll_line(&d, &predicted_pos, 0xD22, 0, 0) != 0 && hero_frame_angle_from_up(coll_hit_point_z.x80) <= 0.87266463f) {
                target_z = coll_hit_point_z.x68;
            }
        }
        if (0.0f < target_z) {
            h2 = hero;
            if (quadratic_solve(&root, &other_root, gravity * -0.5f, *(f32 *)(h2 + 0xF8) - gravity * -0.5f, *(f32 *)(h2 + 0x88) - target_z) > 0 && 0.0f < root) {
                return root;
            }
        }
        break;
    }
    case 1: {
        f32 root, other_root, quad_a, quad_c, hero_height;
        d = *(vu0_v4 *)(ratchet + 0x2C0);
        vec_set_length(&d, &d, gravity);
        vec_scale(&d, &d, -1.0f);
        vec_scale(&predicted_pos, ratchet + 0xF0, frames);
        vec_scale(&s, &d, (frames * frames + frames) * 0.5f * gravity);
        vec_add_ba(&predicted_pos, &s, &predicted_pos);
        vec_add_ab(&predicted_pos, ratchet + 0x80, &predicted_pos);
        ray_start = *(vu0_v4 *)(ratchet + 0x80);
        coll_segment_clip_positive(&ray_start, &predicted_pos);
        if (coll_line(ratchet + 0x80, &predicted_pos, 0xD22, 0, 0) != 0) {
            quad_a = gravity * -0.5f;
            quad_b = hero_up_component(ratchet + 0xF0) - quad_a;
            hero_height = hero_up_component(ratchet + 0x80);
            quad_c = hero_height - hero_up_component(&coll_hit_point_thran);
            if (quadratic_solve(&root, &other_root, quad_a, quad_b, quad_c) > 0 && 0.0f < root) {
                return root;
            }
        }
        break;
    }
    /* Down points from the hero toward (100, 100, 100), probably the center of a small planet. */
    case 2: {
        f32 root, other_root, quad_a, quad_c, hero_height;
        s.x = s.y = s.z = 100.0f;
        vec_sub_ab(&d, ratchet + 0x80, &s);
        vec_set_length(&d, &d, gravity);
        vec_scale(&d, &d, -1.0f);
        vec_scale(&predicted_pos, ratchet + 0xF0, frames);
        vec_scale(&s, &d, (frames * frames + frames) * 0.5f * gravity);
        vec_add_ba(&predicted_pos, &s, &predicted_pos);
        vec_add_ab(&predicted_pos, ratchet + 0x80, &predicted_pos);
        ray_start = *(vu0_v4 *)(ratchet + 0x80);
        coll_segment_clip_positive(&ray_start, &predicted_pos);
        if (coll_line(ratchet + 0x80, &predicted_pos, 0xD22, 0, 0) != 0) {
            quad_a = gravity * -0.5f;
            quad_b = hero_up_component(ratchet + 0xF0) - quad_a;
            hero_height = hero_up_component(ratchet + 0x80);
            quad_c = hero_height - hero_up_component(&coll_hit_point_thran);
            if (quadratic_solve(&root, &other_root, quad_a, quad_b, quad_c) > 0 && 0.0f < root) {
                return root;
            }
        }
        break;
    }
    }
    return frames;
}
/* localdecomp:end func_L19_00501FE0 */
