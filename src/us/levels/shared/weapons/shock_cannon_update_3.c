#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "common.h"
#include "version.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/particle.h"
extern void vec_scale_us(void *, void *, f32);
extern void vec_set_length_us(void *, void *, f32);
extern s32 rand_int_us(s32, s32);
extern f32 rand_range_signed_us(f32, f32);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/globals_render.h"
#include "structs/weapons_types.h"
#include "structs/globals_network.h"
extern u8 *particle_type_textures_us[];


/* localdecomp:start func_L01_00387BF0 */
typedef struct {
    u8 pad_0[0x8];
    s16 core_frames;
    s16 ribbon_frames;
    u8 pad_C[4];
    vu0_v4 pos;
    f32 core_frames_inv;
    f32 ribbon_frames_inv;
    f32 angle;
    f32 angle2;
    vu0_v4 aim_dir;
    s32 glow_frames;
    f32 glow_frames_inv;
    u8 pad_48[0x68 - 0x48];
    f32 burst_angle;
} Vars;
extern struct ScreenState screen_state_us;
extern struct Hero hero_us;
extern struct GameCameraMp game_camera_us;
extern vu0_v4 camera_transform_us;
extern f32 D_L01_001DDE04_00387BF0, D_L01_001DDE08_00387BF0, D_L01_001DDE0C_00387BF0, D_L01_001DDE10_00387BF0, D_L01_001DDE14_00387BF0;
extern f32 shock_cannon_ribbon_spin_degrees_us, shock_cannon_cross_ribbon_spin_degrees_us, shock_cannon_glow_half_size_us, shock_cannon_screen_flash_alpha_us;
__asm__(".extern D_L01_001DDE04_00387BF0, 4");
__asm__(".extern D_L01_001DDE08_00387BF0, 4");
__asm__(".extern D_L01_001DDE0C_00387BF0, 4");
__asm__(".extern D_L01_001DDE10_00387BF0, 4");
__asm__(".extern D_L01_001DDE14_00387BF0, 4");
__asm__(".extern D_L01_001DDE18, 4");
__asm__(".extern D_L01_001DDE1C, 4");
__asm__(".extern D_L01_001DDE20, 4");
__asm__(".extern D_L01_001DDE28, 4");

/* the four corners of a ribbon quad: centre +/- a (along) +/- b (across), through t */
static __inline__ void ribbon_00388EE0(FxQuad *q, vu0_v4 *c, vu0_v4 *a, vu0_v4 *b, vu0_v4 *t) {
    vec_add_ab(t, c, a);
    vec_add_ab(&q->pos[0], t, b);
    vec_sub_ab(&q->pos[1], t, b);
    vec_sub_ab(t, c, a);
    vec_add_ab(&q->pos[2], t, b);
    vec_sub_ab(&q->pos[3], t, b);
}

/* the beam moby's draw: an 8-way starburst core of quads, 40 sparks around the hero (unless in state 7),
   two rotating cross ribbons and, when vars->w40 is set, a glow ribbon and the screen flash */
void shock_cannon_shot_draw_us(struct Moby *moby) {
    extern void gravity_direction_us(void *, void *, s32);
    extern void vec_set_length_us(void *, void *, f32);
    extern void fx_quad_setup_us(void *, s32, s32, s32);
    extern void quaternion_from_axis_angle_us(void *, void *, f32);
    extern void quat_rotate_vec_us(void *, void *, void *);
    extern void vec3_cross_us(void *, void *, void *);
    extern void fx_quad_draw_us(void *, s32, s32);
    extern f32 fast_atan2_us(f32, f32);
    extern f32 rand_range_signed_us(f32, f32);
    extern f32 angle_add_us(f32, f32);
    extern f32 fast_cos_us(f32);
    extern f32 fast_sin_us(f32);
    extern s32 rand_int_us(s32, s32);
    extern struct Particle *particle_spawn_sprite_us(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
    extern void fx_screen_rect_us(s32, s32, s32, s32, s32);
    extern void vec_scale_us(void *, void *, f32);
    extern void random_point_near_us(s32, s32);
    extern u8 *particle_type_textures_us[];
    FxQuad quad;
    vu0_v4 pos, hit, dir, c, d, e, f, h100, h110, h120, h130, h140, h150;
    Vars *vars = moby->pvar;
    s32 i, j, life, spin, colour;
    f32 k, k1, angle, lerp;
    struct Particle *p;

    pos = vars->pos;
    gravity_direction_us(&pos, &hit, 1);
    vec_sub_ba(&dir, &camera_transform_us, &pos);
    vec_set_length_us(&dir, &dir, 1.0f);
    if (vars->core_frames != 0) {
        k1 = (f32)vars->core_frames * vars->core_frames_inv;
        fx_quad_setup_us(&quad, 0x1A, 1, 0x80);
        colour = ((s32)(k1 * 255.0f) << 24) | 0xFF4020;
        quad.colour[0] = quad.colour[1] = quad.colour[2] = quad.colour[3] = colour;
        quad.uv[0][0] = 0.5f; quad.uv[0][1] = 0.0f;
        quad.uv[1][0] = 0.5f; quad.uv[1][1] = 1.0f;
        quad.uv[2][0] = 1.0f; quad.uv[2][1] = 0.0f;
        quad.uv[3][0] = 1.0f; quad.uv[3][1] = 1.0f;

        vec_scale_us(&c, &hit, D_L01_001DDE04_00387BF0);
        vec_add_ab(&d, &pos, &c);
        quaternion_from_axis_angle_us(&e, &dir, vars->burst_angle);
        quat_rotate_vec_us(&c, &c, &e);
        for (i = 0; i < 8; i++) {
            vec3_cross_us(&f, &dir, &c);
            vec_set_length_us(&f, &f, D_L01_001DDE08_00387BF0);
            vec_add_ab(&quad.pos[0], &pos, &f);
            vec_sub_ab(&quad.pos[1], &pos, &f);
            vec_scale_us(&f, &f, D_L01_001DDE0C_00387BF0 / D_L01_001DDE08_00387BF0);
            vec_add_ab(&h100, &pos, &c);
            vec_add_ab(&quad.pos[2], &h100, &f);
            vec_sub_ab(&quad.pos[3], &h100, &f);
            fx_quad_draw_us(&quad, 0, 0);
            if (i < 7) {
                quaternion_from_axis_angle_us(&e, &dir, 0.7853982f);
                quat_rotate_vec_us(&c, &c, &e);
            }
        }
        if (hero_us.state != 7) {
            for (j = 39; j >= 0; j--) {
                angle = fast_atan2_us(hero_us.pos.x - game_camera_us.x, hero_us.pos.y - game_camera_us.y);
                rand_range_signed_us(1.0f, 2.0f);
                f.x = moby->position.x + rand_range_signed_us(0.0f, 0.15f);
                f.y = moby->position.y + rand_range_signed_us(0.0f, 0.15f);
                f.z = moby->position.z - 0.3f;
                angle = angle_add_us(angle, rand_range_signed_us(0.0f, -DEG_TO_RAD(360.0f)));
#ifdef VERSION_KR
                {
                    f32 speed = 10.0f;
                    f32 part = fast_cos_us(angle) * NTSC_FRAME_TIME;
                    h100.x = part * speed;
                    part = fast_sin_us(angle) * NTSC_FRAME_TIME;
                    h100.y = part * speed;
                }
#else
                h100.x = fast_cos_us(angle) * 0.166666672f;
                h100.y = fast_sin_us(angle) * 0.166666672f;
#endif
                h100.z = 0.0f;
                life = (rand_int_us(10, 30));
                /* BUG: the limits are the wrong way round, so this is always -2. */
                spin = rand_int_us(-2, -4);
                p = particle_spawn_sprite_us(&f, &h100, life, 0x707070, spin, 0x40, 0, 63000.004f, 168000.0f, 0.0f, 0);
                if (p != 0) {
                    p->texture = particle_type_textures_us[23][0];
                }
            }
        }
    }
    k = (f32)vars->ribbon_frames * vars->ribbon_frames_inv;
    vars->angle = angle_add_us(vars->angle, shock_cannon_ribbon_spin_degrees_us * DEG_TO_RAD(1.0f));
    vars->angle2 = angle_add_us(vars->angle2, shock_cannon_cross_ribbon_spin_degrees_us * DEG_TO_RAD(1.0f));
    fx_quad_setup_us(&quad, 0x3D, 1, 0x80);
    colour = ((s32)(k * 20.0f) << 24) | 0xFF8080;
    quad.uv[0][0] = 0.0f; quad.uv[0][1] = 0.0f;
    quad.uv[1][0] = 0.0f; quad.uv[1][1] = 1.0f;
    quad.uv[2][0] = 1.0f; quad.uv[2][1] = 0.0f;
    quad.uv[3][0] = 1.0f; quad.uv[3][1] = 1.0f;
    quad.colour[0] = quad.colour[1] = quad.colour[2] = quad.colour[3] = colour;
    vec_scale_us(&c, &vars->aim_dir, k * -16.0f + 16.0f);
    vec_add_ba(&d, &pos, &c);
    vec_sub_ab(&e, &camera_transform_us, &d);
    vec_set_length_us(&e, &e, 1.0f);
    quaternion_from_axis_angle_us(&f, &e, vars->angle);
    vec3_cross_us(&h100, &e, &hit);
    vec3_cross_us(&h110, &h100, &e);
    quat_rotate_vec_us(&h120, &h110, &f);
    lerp = D_L01_001DDE14_00387BF0 + (D_L01_001DDE10_00387BF0 - D_L01_001DDE14_00387BF0) * k;
    vec_set_length_us(&h120, &h120, lerp);
    vec3_cross_us(&h130, &e, &h120);
    vec_set_length_us(&h130, &h130, lerp);
    ribbon_00388EE0(&quad, &d, &h120, &h130, &h140);
    fx_quad_draw_us(&quad, 0, 0);
    quaternion_from_axis_angle_us(&f, &e, vars->angle2);
    quat_rotate_vec_us(&h120, &h110, &f);
    vec_scale_us(&h120, &h120, lerp);
    vec3_cross_us(&h130, &e, &h120);
    vec_set_length_us(&h130, &h130, lerp);
    ribbon_00388EE0(&quad, &d, &h120, &h130, &h140);
    fx_quad_draw_us(&quad, 0, 0);
    if (vars->glow_frames != 0) {
        k = (f32)vars->glow_frames * vars->glow_frames_inv;
        fx_quad_setup_us(&quad, 0xB, 4, 0x80);
        colour = ((s32)(k * 255.0f) << 24) | 0x808080;
        quad.colour[0] = quad.colour[1] = quad.colour[2] = quad.colour[3] = colour;
        vec_scale_us(&h150, &dir, -0.1f);
        vec_add_ba(&d, &camera_transform_us, &h150);
        vec3_cross_us(&h130, &dir, &hit);
        vec_set_length_us(&h130, &h130, shock_cannon_glow_half_size_us);
        vec3_cross_us(&h120, &h130, &dir);
        vec_set_length_us(&h120, &h120, shock_cannon_glow_half_size_us);
        ribbon_00388EE0(&quad, &d, &h120, &h130, &h140);
        fx_quad_draw_us(&quad, 0, 0);
        colour = ((s32)(shock_cannon_screen_flash_alpha_us * k) << 24) | 0x808080;
        quad.colour[0] = quad.colour[1] = quad.colour[2] = quad.colour[3] = colour;
        random_point_near_us(0x42, 0x48);
        fx_screen_rect_us(0, screen_state_us.height, 0, screen_state_us.width, quad.colour[0]);
    }
}
/* localdecomp:end func_L01_00387BF0 */
