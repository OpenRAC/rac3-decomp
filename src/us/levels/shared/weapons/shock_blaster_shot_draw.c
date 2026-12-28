#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "common.h"
#include "version.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/globals_render.h"
#include "structs/globals_weapons.h"
#include "structs/weapons_types.h"
#include "structs/particle.h"
extern void vec_scale_us(void *, void *, f32);
extern f32 angle_add_us(f32, f32);
extern f32 rand_range_signed_us(f32, f32);
extern void quaternion_from_axis_angle_us(void *, void *, f32);
extern void quat_rotate_vec_us(void *, void *, void *);
extern s32 rand_int_us(s32, s32);


/* localdecomp:start func_L01_0036C078 */
extern struct Hero hero_us;
extern struct ScreenState screen_state_us;
extern vu0_v4 camera_transform_us;
extern f32 game_camera_us[];
extern struct ParticleTypeTextures particle_type_textures_us;
extern f32 shock_shot_spoke_length_us;
__asm__(".extern D_L01_001DD864, 4");
extern f32 D_L01_001DD868_0036C078;
__asm__(".extern D_L01_001DD868_0036C078, 4");
extern f32 D_L01_001DD86C_0036C078;
__asm__(".extern D_L01_001DD86C_0036C078, 4");
extern f32 D_L01_001DD870_0036C078;
__asm__(".extern D_L01_001DD870_0036C078, 4");
extern f32 shock_shot_swirl_size_faded_us;
__asm__(".extern D_L01_001DD874, 4");
extern f32 D_L01_001DD878_0036C078;
__asm__(".extern D_L01_001DD878_0036C078, 4");
extern f32 D_L01_001DD87C_0036C078;
__asm__(".extern D_L01_001DD87C_0036C078, 4");
extern f32 D_L01_001DD880_0036C078;
__asm__(".extern D_L01_001DD880_0036C078, 4");
extern f32 D_L01_001DD888_0036C078;
__asm__(".extern D_L01_001DD888_0036C078, 4");
/* Draw callback for a fired Shock Blaster shot: spokes and two squares at the muzzle, the fading
   swirl out along the shot, and for a time a glow over the view with a full-screen flash. A
   charged shot also throws sparks. */
void shock_blaster_shot_draw_us(struct Moby *moby) {
    extern void gravity_direction_us(void *, void *, s32);
    extern void vec_set_length_us(void *, void *, f32);
    extern void fx_quad_setup_us(void *, s32, s32, long);
    extern void vec3_cross_us(void *, void *, void *);
    extern void fx_quad_draw_us(void *, s32, s32);
    extern f32 fast_atan2_us(f32, f32);
    extern f32 fast_cos_us(f32);
    extern f32 fast_sin_us(f32);
    extern struct Particle *particle_spawn_sprite_us(void *a, void *b, s32 life, s32 colour, s32 c, s32 d, s32 e, f32 g, f32 h, f32 i, s32 f);
    extern void random_point_near_us(s32 code, long value);
    extern void fx_screen_rect_us(s32, s32, s32, s32, s32);
    SpriteQuad q;
    vu0_v4 V90, VA0, VB0, VC0, VD0, VE0, VF0, V100, V110, V120, V130, V140, V150;
    struct ShockBlasterShotVars *vars;
#ifdef VERSION_ASIA
    void *swirl_offset;
#endif
    f32 a, yaw, t, scale;
    s32 i, j, col, life;
    struct Particle *spark;


    RETURN_IF_REMOVED(moby);
    vars = moby->pvar;
#ifdef VERSION_ASIA
    swirl_offset = &vars->unk_30;
#endif
    V90 = *(vu0_v4 *)&vars->muzzle_pos;
    gravity_direction_us(&V90, &VA0, 1);
    vec_sub_ba(&VB0, &camera_transform_us, &V90);
    vec_set_length_us(&VB0, &VB0, 1.0f);
    if (vars->count) {
        a = (f32)vars->count * vars->unk_20;
        fx_quad_setup_us(&q, 0x1A, 1, 0x80);
        a = a * 255.0f;
        col = ((s32)a << 24) | 0x2040FF;
        q.c[3] = col; q.c[2] = col; q.c[1] = col; q.c[0] = col;
        q.uv[0] = 0.5f; q.uv[1] = 0.0f; q.uv[2] = 0.5f; q.uv[3] = 1.0f;
        q.uv[4] = 1.0f; q.uv[5] = 0.0f; q.uv[6] = 1.0f; q.uv[7] = 1.0f;
        vec_scale_us(&VC0, &VA0, shock_shot_spoke_length_us);
        vec_add_ab(&VD0, &V90, &VC0);
        quaternion_from_axis_angle_us(&VE0, &VB0, vars->angle0_c);
        quat_rotate_vec_us(&VC0, &VC0, &VE0);
        for (i = 0; i < 8; i++) {
            vec3_cross_us(&VF0, &VB0, &VC0);
            vec_set_length_us(&VF0, &VF0, D_L01_001DD868_0036C078);
            t = D_L01_001DD86C_0036C078 / D_L01_001DD868_0036C078;
            vec_add_ab(&q.p[0], &V90, &VF0);
            vec_sub_ab(&q.p[1], &V90, &VF0);
            vec_scale_us(&VF0, &VF0, t);
            vec_add_ab(&V100, &V90, &VC0);
            vec_add_ab(&q.p[2], &V100, &VF0);
            vec_sub_ab(&q.p[3], &V100, &VF0);
            fx_quad_draw_us(&q, 0, 0);
            if (i < 7) {
                quaternion_from_axis_angle_us(&VE0, &VB0, 0.7853982f);
                quat_rotate_vec_us(&VC0, &VC0, &VE0);
            }
        }
        if (vars->unk_54) {
            for (j = 39; j >= 0; j--) {
                yaw = fast_atan2_us(hero_us.pos.x - game_camera_us[0x50], hero_us.pos.y - game_camera_us[0x51]);
                rand_range_signed_us(1.0f, 2.0f);
                VF0.x = moby->position.x + rand_range_signed_us(0.0f, 0.15000000596046448f);
                VF0.y = moby->position.y + rand_range_signed_us(0.0f, 0.15000000596046448f);
                VF0.z = moby->position.z - 0.30000001192092896f;
                yaw = angle_add_us(yaw, rand_range_signed_us(0.0f, -DEG_TO_RAD(360.0f)));
#ifdef VERSION_KR
                {
                    f32 speed = 10.0f;
                    f32 part = fast_cos_us(yaw) * NTSC_FRAME_TIME;
                    V100.x = part * speed;
                    part = fast_sin_us(yaw) * NTSC_FRAME_TIME;
                    V100.y = part * speed;
                }
#else
                V100.x = fast_cos_us(yaw) * 0.166666672f;
                V100.y = fast_sin_us(yaw) * 0.166666672f;
#endif
                V100.z = 0.0f;
                life = (rand_int_us(10, 30));
                /* BUG: the limits are the wrong way round, so this is always -2. */
                spark = particle_spawn_sprite_us(&VF0, &V100, life, 0x707070, rand_int_us(-2, -4), 0x30, 0,
                                          63000.00390625f, 168000.0f, 0.0f, 0);
                if (spark)
                    spark->texture = *particle_type_textures_us.id;
            }
        }
    }
    scale = (f32)vars->unk_0A * vars->unk_24;
    vars->angle = angle_add_us(vars->angle, D_L01_001DD878_0036C078 * DEG_TO_RAD(1.0f));
    vars->angle2 = angle_add_us(vars->angle2, D_L01_001DD87C_0036C078 * DEG_TO_RAD(1.0f));
    fx_quad_setup_us(&q, 0x3D, 1, 0x80);
    q.uv[0] = 0.0f; q.uv[1] = 0.0f; q.uv[2] = 0.0f; q.uv[3] = 1.0f;
    q.uv[4] = 1.0f; q.uv[5] = 0.0f; q.uv[6] = 1.0f; q.uv[7] = 1.0f;
    col = ((s32)(scale * 20.0f) << 24) | 0x8080FF;
    q.c[3] = col; q.c[2] = col; q.c[1] = col; q.c[0] = col;
    vec_scale_us(&VC0, ASIA_OR(swirl_offset, &vars->unk_30), scale * -16.0f + 16.0f);
    vec_add_ba(&VD0, &V90, &VC0);
    vec_sub_ab(&VE0, &camera_transform_us, &VD0);
    vec_set_length_us(&VE0, &VE0, 1.0f);
    quaternion_from_axis_angle_us(&VF0, &VE0, vars->angle);
    vec3_cross_us(&V100, &VE0, &VA0);
    vec3_cross_us(&V110, &V100, &VE0);
    quat_rotate_vec_us(&V120, &V110, &VF0);
    t = shock_shot_swirl_size_faded_us + (D_L01_001DD870_0036C078 - shock_shot_swirl_size_faded_us) * scale;
    vec_set_length_us(&V120, &V120, t);
    vec3_cross_us(&V130, &VE0, &V120);
    vec_set_length_us(&V130, &V130, t);
    vec_add_ba(&V140, &VD0, &V120);
    vec_add_ab(&q.p[0], &V140, &V130);
    vec_sub_ab(&q.p[1], &V140, &V130);
    vec_sub_ab(&V140, &VD0, &V120);
    vec_add_ba(&q.p[2], &V140, &V130);
    vec_sub_ab(&q.p[3], &V140, &V130);
    fx_quad_draw_us(&q, 0, 0);
    quaternion_from_axis_angle_us(&VF0, &VE0, vars->angle2);
    quat_rotate_vec_us(&V120, &V110, &VF0);
    vec_scale_us(&V120, &V120, t);
    vec3_cross_us(&V130, &VE0, &V120);
    vec_set_length_us(&V130, &V130, t);
    vec_add_ba(&V140, &VD0, &V120);
    vec_add_ab(&q.p[0], &V140, &V130);
    vec_sub_ab(&q.p[1], &V140, &V130);
    vec_sub_ab(&V140, &VD0, &V120);
    vec_add_ba(&q.p[2], &V140, &V130);
    vec_sub_ab(&q.p[3], &V140, &V130);
    fx_quad_draw_us(&q, 0, 0);
    if (vars->unk_40) {
        scale = (f32)vars->unk_40 * vars->unk_44;
        fx_quad_setup_us(&q, 0xB, 4, 0x80);
        col = ((s32)(scale * 255.0f) << 24) | 0x808080;
        q.c[3] = col; q.c[2] = col; q.c[1] = col; q.c[0] = col;
        vec_scale_us(&V150, &VB0, -0.10000000149011612f);
        vec_add_ba(&VD0, &camera_transform_us, &V150);
        vec3_cross_us(&V130, &VB0, &VA0);
        vec_set_length_us(&V130, &V130, D_L01_001DD880_0036C078);
        vec3_cross_us(&V120, &V130, &VB0);
        vec_set_length_us(&V120, &V120, D_L01_001DD880_0036C078);
        vec_add_ba(&V140, &VD0, &V120);
        vec_add_ab(&q.p[0], &V140, &V130);
        vec_sub_ab(&q.p[1], &V140, &V130);
        vec_sub_ab(&V140, &VD0, &V120);
        vec_add_ba(&q.p[2], &V140, &V130);
        vec_sub_ab(&q.p[3], &V140, &V130);
        fx_quad_draw_us(&q, 0, 0);
        col = ((s32)(D_L01_001DD888_0036C078 * scale) << 24) | 0x808080;
        q.c[3] = col; q.c[2] = col; q.c[1] = col; q.c[0] = col;
        random_point_near_us(0x42, 0x48);
        fx_screen_rect_us(0, screen_state_us.height, 0, screen_state_us.width, q.c[0]);
    }
}
/* localdecomp:end func_L01_0036C078 */
