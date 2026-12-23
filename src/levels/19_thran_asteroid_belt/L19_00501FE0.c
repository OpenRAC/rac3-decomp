#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L19_00501FE0 */
extern u8 D_001A4BE0[];
typedef struct { f32 x68; u8 pad6C[0x80 - 0x6C]; u8 x80[1]; } S_501FE0;
extern S_501FE0 D_L19_001E8E68;
extern vu0_v4 D_L19_001E8E60;
extern void func_0038CE20(void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_0044A850(void *, void *);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern f32 func_L01_00511848(void *);
extern f32 func_L01_005114B0(void *);
extern s32 func_L01_004461B8(f32 *, f32 *, f32, f32, f32);

/* Predicts how many frames the airborne hero has left before reaching a height or surface under
   the given gravity, and returns frames unchanged when it cannot tell. In normal gravity
   target_z is the height to reach; a negative value means probe along the path over the next
   frames for ground flatter than 50 degrees. With the other two gravity modes (+0x25F4 = 1 or 2)
   target_z is ignored and the probe's hit point is used. */
f32 func_L19_00501FE0(f32 frames, f32 gravity, f32 target_z) {
    vu0_v4 predicted_pos;
    vu0_v4 d;
    vu0_v4 s;
    vu0_v4 ray_start;
    u8 *hero;
    u8 *h2;
    f32 quad_b;

    hero = D_001A4BE0;
    switch (hero[0x25F4]) {
    case 0: {
        f32 root, other_root;
        if (target_z < 0.0f) {
            func_0038CE20(&predicted_pos, hero + 0xF0, frames);
            predicted_pos.z -= (frames * frames + frames) * 0.5f * gravity;
            vec_add_ba(&predicted_pos, &predicted_pos, hero + 0x80);
            d = *(vu0_v4 *)(hero + 0x80);
            func_L01_0044A850(&d, &predicted_pos);
            d = *(vu0_v4 *)(hero + 0x80);
            if (func_003D3CB0(&d, &predicted_pos, 0xD22, 0, 0) != 0 && func_L01_00511848(D_L19_001E8E68.x80) <= 0.87266463f) {
                target_z = D_L19_001E8E68.x68;
            }
        }
        if (0.0f < target_z) {
            h2 = D_001A4BE0;
            if (func_L01_004461B8(&root, &other_root, gravity * -0.5f, *(f32 *)(h2 + 0xF8) - gravity * -0.5f, *(f32 *)(h2 + 0x88) - target_z) > 0 && 0.0f < root) {
                return root;
            }
        }
        break;
    }
    case 1: {
        f32 root, other_root, quad_a, quad_c, hero_height;
        d = *(vu0_v4 *)(hero + 0x2C0);
        func_0038CF68(&d, &d, gravity);
        func_0038CE20(&d, &d, -1.0f);
        func_0038CE20(&predicted_pos, hero + 0xF0, frames);
        func_0038CE20(&s, &d, (frames * frames + frames) * 0.5f * gravity);
        vec_add_ba(&predicted_pos, &s, &predicted_pos);
        vec_add_ab(&predicted_pos, hero + 0x80, &predicted_pos);
        ray_start = *(vu0_v4 *)(hero + 0x80);
        func_L01_0044A850(&ray_start, &predicted_pos);
        if (func_003D3CB0(hero + 0x80, &predicted_pos, 0xD22, 0, 0) != 0) {
            quad_a = gravity * -0.5f;
            quad_b = func_L01_005114B0(hero + 0xF0) - quad_a;
            hero_height = func_L01_005114B0(hero + 0x80);
            quad_c = hero_height - func_L01_005114B0(&D_L19_001E8E60);
            if (func_L01_004461B8(&root, &other_root, quad_a, quad_b, quad_c) > 0 && 0.0f < root) {
                return root;
            }
        }
        break;
    }
    /* Down points from the hero toward (100, 100, 100), probably the center of a small planet. */
    case 2: {
        f32 root, other_root, quad_a, quad_c, hero_height;
        s.x = s.y = s.z = 100.0f;
        vec_sub_ab(&d, hero + 0x80, &s);
        func_0038CF68(&d, &d, gravity);
        func_0038CE20(&d, &d, -1.0f);
        func_0038CE20(&predicted_pos, hero + 0xF0, frames);
        func_0038CE20(&s, &d, (frames * frames + frames) * 0.5f * gravity);
        vec_add_ba(&predicted_pos, &s, &predicted_pos);
        vec_add_ab(&predicted_pos, hero + 0x80, &predicted_pos);
        ray_start = *(vu0_v4 *)(hero + 0x80);
        func_L01_0044A850(&ray_start, &predicted_pos);
        if (func_003D3CB0(hero + 0x80, &predicted_pos, 0xD22, 0, 0) != 0) {
            quad_a = gravity * -0.5f;
            quad_b = func_L01_005114B0(hero + 0xF0) - quad_a;
            hero_height = func_L01_005114B0(hero + 0x80);
            quad_c = hero_height - func_L01_005114B0(&D_L19_001E8E60);
            if (func_L01_004461B8(&root, &other_root, quad_a, quad_b, quad_c) > 0 && 0.0f < root) {
                return root;
            }
        }
        break;
    }
    }
    return frames;
}
/* localdecomp:end func_L19_00501FE0 */
