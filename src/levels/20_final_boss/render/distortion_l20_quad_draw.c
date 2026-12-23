#include "common.h"
#include "names/levels/data_20.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L20_003CE2D0 */
typedef struct {
    vu0_v4 v[4];
    u32 col[4];
    f32 uv[4][2];
    unsigned long u70;
    unsigned long u78;
    unsigned long u80;
    unsigned long gif;
} OrbWarpQuad;
extern f32 final_boss_game_camera[];
__asm__(".extern D_L20_001E2E80, 16");
extern vu0_v4 hero_gravity_down;
extern vu0_v4 billboard_quad_corners[4];
extern s32 orb_warp_texture;
__asm__(".extern D_L20_001DEB00, 4");
extern void fx_quad_setup(void *, s32, s32, s32);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern void vec4_transform(void *, void *, void *);
extern void packet_set_gs_register(s32, unsigned long);
extern void fx_quad_draw(void *, s32, s32);
extern void world_to_screen_uv(void *, f32 *, f32 *);

/* Adapted from the repository's matched `red_orb_warp_quad_draw` family member. */
/* Draws a camera-facing quad of the given size at the moby, pulled 0.05 toward the camera, in
   two passes: a textured one, then one whose texture coordinates are the corners' screen
   positions (probably a distortion of what is behind it). */
void distortion_l20_quad_draw(u8 *moby, f32 size) {
    OrbWarpQuad quad;
    vu0_v4 to_camera;
    vu0_v4 side;
    vu0_v4 up;
    vu0_v4 center;
    vu0_v4 pull;
    vu0_v4 c[3];
    s32 i;
    s32 j;

    fx_quad_setup(&quad, orb_warp_texture, 1, 0x80);
    quad.gif = (0x8000L << 24) | 0x4A;
    center = *(vu0_v4 *)(moby + 0x10);
    quad.col[3] = 0x80808080;
    quad.col[2] = 0x80808080;
    quad.col[1] = 0x80808080;
    quad.col[0] = 0x80808080;
    quad.uv[0][0] = 0.0f;
    quad.uv[0][1] = 0.0f;
    quad.uv[1][0] = 0.0f;
    quad.uv[1][1] = 1.0f;
    quad.uv[2][0] = 1.0f;
    quad.uv[2][1] = 0.0f;
    quad.uv[3][0] = 1.0f;
    quad.uv[3][1] = 1.0f;
    vec_sub_ab(&to_camera, final_boss_game_camera, &center);
    vec_set_length(&to_camera, &to_camera, 1.0f);
    vec3_cross(&side, &to_camera, &hero_gravity_down);
    vec_set_length(&side, &side, 1.0f);
    vec3_cross(&up, &side, &to_camera);
    vec_scale(&pull, &to_camera, 0.05f);
    vec_add_ab(&center, &center, &pull);
    for (i = 0; i < 4; i++) {
        vec_scale(&quad.v[i], &billboard_quad_corners[i], size);
        vec4_transform(&quad.v[i], &quad.v[i], &to_camera);
    }
    packet_set_gs_register(0x47, 0x31001);
    fx_quad_draw(&quad, 0, 0);
    for (j = 0; j < 4; j++) {
        world_to_screen_uv(&quad.v[j], &quad.uv[j][0], &quad.uv[j][1]);
    }
    fx_quad_setup(&quad, -1, 1, 0x80);
    quad.gif = (0x8000L << 22) | 0x54;
    fx_quad_draw(&quad, 0, 0);
    packet_set_gs_register(0x47, 0x5360B);
}
/* localdecomp:end func_L20_003CE2D0 */

/* localdecomp:start func_L20_003CE4F8 */
typedef struct {
    vu0_v4 points[32];
    vu0_v4 velocities[32];
    vu0_v4 fork_points[4][4];
    vu0_v4 fork_velocities[4][4];
    f32 angles[3];
} TwinBoltStrand;

typedef struct {
    u8 pad0[8];
    s32 lifetime;
    u8 padC[0x22 - 0xC];
    s16 timer;
    s32 color;
    u8 fork_start[4];
    u8 pad2C[4];
    TwinBoltStrand r[2];
} TwinBoltVars;

typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 pad20[0x68 - 0x20];
    void *pvar;
    u8 pad6C[0xF0 - 0x6C];
    f32 rot[3];
} M_003CE4F8;

extern s32 orb_bolt_life_min;
extern s32 orb_bolt_life_max;
extern f32 orb_bolt_jitter;
extern f32 orb_bolt_drift_speed;
extern s32 orb_spark_start_color;
extern s32 orb_spark_end_color;
extern f32 orb_spark_size;
extern s32 orb_spark_texture_a;
extern s32 orb_spark_texture_b;
__asm__(".extern D_L20_001DEB70, 4");
__asm__(".extern D_L20_001DEB74, 4");
__asm__(".extern D_L20_001DEB48, 4");
__asm__(".extern D_L20_001DEB4C, 4");
__asm__(".extern D_L20_001DEB54, 4");
__asm__(".extern D_L20_001DEB58, 4");
__asm__(".extern D_L20_001DEB60, 4");
__asm__(".extern D_L20_001DEB68, 4");
__asm__(".extern D_L20_001DEB6C, 4");
extern f32 final_boss_camera_position[];
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern void vec_random_direction_length(void *, f32, f32);
extern f32 vec_distance_xy(f32 *, f32 *);
extern f32 rand_range_signed(f32, f32);
extern f32 rand_angle(void);
extern void matrix_from_angles(void *, void *);
extern s32 rand_below(s32);
extern s32 particle_spawn_three_phase(void *, void *, void *, s32, s32, s32, s32, s32, s32);

/* Copies one quadword vector. */
static __inline__ void copy_003CE4F8(vu0_v4 *dest, vu0_v4 *src) {
    *dest = *src;
}

/* Builds a pair of lightning bolts in the moby's pvars from the same random base points, with a
   random lifetime, and, if the camera is at least 4 units away, spawns glow particles along
   each, turned by the moby's angles with some random spread. */
void twin_lightning_bolt_spawn(u8 *moby) {
    vu0_v4 raw_points[32];
    vu0_v4 raw_velocities[32];
    TwinBoltVars *pvars;
    s32 lifetime;
    f32 length;

    ((M_003CE4F8 *)moby)->pos.w = 1.0f;
    pvars = ((M_003CE4F8 *)moby)->pvar;
    lifetime = rand_int((orb_bolt_life_min * 5 + 2) / 6, (orb_bolt_life_max * 5 + 2) / 6);
    pvars->timer = lifetime;
    pvars->lifetime = pvars->timer;
    length = rand_range(4.0f, 5.0f);
    {
        s32 i;

        for (i = 0; i < 32; i++) {
            f32 along = (f32)i / 31.0f;

            along = (0.5f - along) * length;
            if (i < 3 || i > 28) {
                qzero(&raw_points[i]);
                qzero(&raw_velocities[i]);
            } else {
                vec_random_direction_length(&raw_points[i], 0.0f, orb_bolt_jitter);
                vec_random_direction_length(&raw_velocities[i], 0.0f, orb_bolt_drift_speed * 0.020000001f);
            }
            raw_points[i].w = 1.0f;
            raw_points[i].y += along;
        }
    }
    {
        s32 i;

        for (i = 0; i < 32; i++) {
            if (i == 0 || i == 31) {
                copy_003CE4F8(&pvars->r[0].points[i], &raw_points[i]);
                copy_003CE4F8(&pvars->r[0].velocities[i], &raw_velocities[i]);
            } else {
                vu0_v4 sum;
                vec_add_ab(&sum, &raw_points[i - 1], &raw_points[i]);
                vec_add_ab(&sum, &sum, &raw_points[i + 1]);
                vec_scale(&pvars->r[0].points[i], &sum, 0.333f);
                vec_add_ab(&sum, &raw_velocities[i - 1], &raw_velocities[i]);
                vec_add_ab(&sum, &sum, &raw_velocities[i + 1]);
                vec_scale(&pvars->r[0].velocities[i], &sum, 0.333f);
            }
        }
    }
    {
        s32 i;

        for (i = 0; i < 32; i++) {
            if (i == 0 || i == 31) {
                copy_003CE4F8(&pvars->r[1].points[i], &raw_points[i]);
                copy_003CE4F8(&pvars->r[1].velocities[i], &raw_velocities[i]);
            } else {
                vu0_v4 sum;
                vec_add_ab(&sum, &raw_points[i - 1], &raw_points[i]);
                vec_add_ab(&sum, &sum, &raw_points[i + 1]);
                vec_scale(&pvars->r[1].points[i], &sum, 0.333f);
                vec_add_ab(&sum, &raw_velocities[i - 1], &raw_velocities[i]);
                vec_add_ab(&sum, &sum, &raw_velocities[i + 1]);
                vec_scale(&pvars->r[1].velocities[i], &sum, 0.333f);
            }
        }
    }
    {
        s32 fork = 0;

        while (fork < 4) {
            vu0_v4 direction;
            s32 fork_start;
            s32 segment;

            vec_random_direction_length(&direction, orb_bolt_jitter, orb_bolt_jitter);
            fork_start = (s32)rand_range((f32)fork * 6.0f, (f32)(fork + 1) * 6.0f) + 4;
            pvars->fork_start[fork] = fork_start;
            copy_003CE4F8(&pvars->r[0].fork_points[0][fork], &pvars->r[0].points[fork_start]);
            copy_003CE4F8(&pvars->r[0].fork_velocities[0][fork], &pvars->r[0].velocities[fork_start]);
            for (segment = 1; segment < 4; segment++) {
                vu0_v4 jitter;
                vec_random_direction_length(&jitter, 0.1f, 0.1f);
                vec_random_direction_length(&pvars->r[0].fork_velocities[segment][fork], 0.0f, orb_bolt_drift_speed * 0.020000001f);
                vec_add_ab(&pvars->r[0].fork_points[segment][fork], &pvars->r[0].fork_points[segment - 1][fork], &direction);
                vec_add_ab(&pvars->r[0].fork_points[segment][fork], &pvars->r[0].fork_points[segment][fork], &jitter);
            }
            fork++;
        }
    }
    {
        s32 fork = 0;

        while (fork < 4) {
            vu0_v4 direction;
            s32 fork_start;
            s32 segment;

            vec_random_direction_length(&direction, orb_bolt_jitter, orb_bolt_jitter);
            fork_start = (s32)rand_range((f32)fork * 6.0f, (f32)(fork + 1) * 6.0f) + 4;
            pvars->fork_start[fork] = fork_start;
            copy_003CE4F8(&pvars->r[1].fork_points[0][fork], &pvars->r[1].points[fork_start]);
            copy_003CE4F8(&pvars->r[1].fork_velocities[0][fork], &pvars->r[1].velocities[fork_start]);
            for (segment = 1; segment < 4; segment++) {
                vu0_v4 jitter;
                vec_random_direction_length(&jitter, 0.1f, 0.1f);
                vec_random_direction_length(&pvars->r[1].fork_velocities[segment][fork], 0.0f, orb_bolt_drift_speed * 0.020000001f);
                vec_add_ab(&pvars->r[1].fork_points[segment][fork], &pvars->r[1].fork_points[segment - 1][fork], &direction);
                vec_add_ab(&pvars->r[1].fork_points[segment][fork], &pvars->r[1].fork_points[segment][fork], &jitter);
            }
            fork++;
        }
    }
    {
        f32 camera_distance = vec_distance_xy((f32 *)(moby + 0x10), final_boss_camera_position);

        if (camera_distance >= 4.0f) {
            vu0_v4 matrix[4];
            vu0_v4 world_pos;
            vu0_v4 velocity;

            pvars->r[0].angles[2] = ((M_003CE4F8 *)moby)->rot[2];
            pvars->r[0].angles[1] = ((M_003CE4F8 *)moby)->rot[1];
            pvars->r[0].angles[1] += rand_range_signed(0.0f, 30.0f) * 0.017453292f;
            /* Random roll. */
            pvars->r[0].angles[0] = rand_angle();
            matrix_from_angles(matrix, pvars->r[0].angles);
            copy_003CE4F8(&matrix[3], &((M_003CE4F8 *)moby)->pos);
            {
                s32 i;

                for (i = 0; i < 32; i += 8) {
                    s32 color;

                    vec4_transform(&world_pos, &pvars->r[0].points[i], matrix);
                    copy_003CE4F8(&velocity, &pvars->r[0].velocities[i]);
                    velocity.w = orb_spark_size;
                    color = rand_below(2) ? orb_spark_texture_a : orb_spark_texture_b;
                    particle_spawn_three_phase(&world_pos, &velocity, &velocity, orb_spark_start_color, orb_spark_end_color, i >> 1, 0xF,
                        ((rand_below(10) + 20) * 5 + 2) / 6, color);
                }
            }
            {
                s32 i;

                for (i = 0; i < 2; i++) {
                    s32 color;

                    vec4_transform(&world_pos, &pvars->r[0].fork_points[3][i], matrix);
                    copy_003CE4F8(&velocity, &pvars->r[0].fork_velocities[3][i]);
                    velocity.w = orb_spark_size;
                    color = rand_below(2) ? orb_spark_texture_a : orb_spark_texture_b;
                    particle_spawn_three_phase(&world_pos, &velocity, &velocity, orb_spark_start_color, orb_spark_end_color, pvars->fork_start[i] >> 1, 0xF,
                        ((rand_below(10) + 20) * 5 + 2) / 6, orb_spark_texture_b);
                }
            }
        }
    }
    {
        f32 camera_distance = vec_distance_xy((f32 *)(moby + 0x10), final_boss_camera_position);

        if (camera_distance >= 4.0f) {
            vu0_v4 matrix[4];
            vu0_v4 world_pos;
            vu0_v4 velocity;

            pvars->r[1].angles[2] = ((M_003CE4F8 *)moby)->rot[2];
            pvars->r[1].angles[1] = ((M_003CE4F8 *)moby)->rot[1];
            pvars->r[1].angles[1] += rand_range_signed(0.0f, 30.0f) * 0.017453292f;
            pvars->r[1].angles[0] = rand_angle();
            matrix_from_angles(matrix, pvars->r[1].angles);
            copy_003CE4F8(&matrix[3], &((M_003CE4F8 *)moby)->pos);
            {
                s32 i;

                for (i = 0; i < 32; i += 8) {
                    s32 color;

                    vec4_transform(&world_pos, &pvars->r[1].points[i], matrix);
                    copy_003CE4F8(&velocity, &pvars->r[1].velocities[i]);
                    velocity.w = orb_spark_size;
                    color = rand_below(2) ? orb_spark_texture_a : orb_spark_texture_b;
                    particle_spawn_three_phase(&world_pos, &velocity, &velocity, orb_spark_start_color, orb_spark_end_color, i >> 1, 0xF,
                        ((rand_below(10) + 20) * 5 + 2) / 6, color);
                }
            }
            {
                s32 i;

                for (i = 0; i < 2; i++) {
                    s32 color;

                    vec4_transform(&world_pos, &pvars->r[1].fork_points[3][i], matrix);
                    copy_003CE4F8(&velocity, &pvars->r[1].fork_velocities[3][i]);
                    velocity.w = orb_spark_size;
                    color = rand_below(2) ? orb_spark_texture_a : orb_spark_texture_b;
                    particle_spawn_three_phase(&world_pos, &velocity, &velocity, orb_spark_start_color, orb_spark_end_color, pvars->fork_start[i] >> 1, 0xF,
                        ((rand_below(10) + 20) * 5 + 2) / 6, orb_spark_texture_b);
                }
            }
        }
    }
}
/* localdecomp:end func_L20_003CE4F8 */

/* localdecomp:start func_L20_003CEEB0 */
typedef struct {
    u8 pad0[8];
    s32 lifetime;
    u8 padC[0x22-0xC];
    s16 timer;
    s32 color;
    u8 fork_start[4];
    u8 pad2C[4];
    vu0_v4 points[4];
    vu0_v4 inner_points[32];
    vu0_v4 inner_velocities[28];
    vu0_v4 fork_points[4][4];
    vu0_v4 fork_velocities[4][4];
    u8 pad630[0x10];
    vu0_v4 points2[4];
    vu0_v4 inner_points2[32];
    vu0_v4 inner_velocities2[28];
    vu0_v4 fork_points2[4][4];
    vu0_v4 fork_velocities2[4][4];
} V_003CEEB0;

extern s32 orb_bolt_fade_mid_frames;
extern s32 orb_lightning_draw_threshold;
extern s32 orb_bolt_color_start;
extern s32 orb_bolt_color_mid;
extern s32 orb_bolt_color_end;
__asm__(".extern D_L20_001DEB78, 4");
__asm__(".extern D_L20_001DEB7C, 4");
__asm__(".extern D_L20_001DEB1C, 4");
__asm__(".extern D_L20_001DEB20, 4");
__asm__(".extern D_L20_001DEB24, 4");
extern s32 colour_lerp(s32, s32, f32);

/* Advances the pair of lightning bolts by one frame: drifts their points and forks and sets
   their shared color from the timer, fading through three stages. */
void twin_lightning_bolt_step(u8 *moby) {
    V_003CEEB0 *pvars = *(V_003CEEB0 **)(moby + 0x68);
    s32 i;
    s32 segment;
    s32 fork;
    s32 fork2;

    /* The timer is counted down here and again for the second bolt, so it loses two a frame. */
    if (pvars->timer != 0) {
        pvars->timer--;
        for (i = 0; i < 23; i++) {
            vec_add_ab(&pvars->inner_points[i], &pvars->inner_points[i], &pvars->inner_velocities[i]);
        }
        for (i = 0; (f32)i < 4.0f; i++) {
            for (segment = 1; segment < 4; segment++) {
                vec_add_ab(&pvars->fork_points[segment][i], &pvars->fork_points[segment][i], &pvars->fork_velocities[segment][i]);
            }
        }
        for (fork = 0; fork < 4; fork++) {
            *(vu0_q *)&pvars->fork_points[0][fork] = *(vu0_q *)&pvars->points[pvars->fork_start[fork]];
        }
    }
    if (orb_bolt_fade_mid_frames < pvars->timer) {
        pvars->color = colour_lerp(orb_bolt_color_mid, orb_bolt_color_start,
            (f32)(pvars->timer - orb_bolt_fade_mid_frames) / (f32)(pvars->lifetime - orb_bolt_fade_mid_frames));
    } else if (orb_lightning_draw_threshold < pvars->timer) {
        pvars->color = colour_lerp(orb_bolt_color_end, orb_bolt_color_mid,
            (f32)(pvars->timer - orb_lightning_draw_threshold) / (f32)(orb_bolt_fade_mid_frames - orb_lightning_draw_threshold));
    } else {
        pvars->color = 0;
    }
    if (pvars->timer != 0) {
        pvars->timer--;
        for (i = 0; i < 23; i++) {
            vec_add_ab(&pvars->inner_points2[i], &pvars->inner_points2[i], &pvars->inner_velocities2[i]);
        }
        for (i = 0; (f32)i < 4.0f; i++) {
            for (segment = 1; segment < 4; segment++) {
                vec_add_ab(&pvars->fork_points2[segment][i], &pvars->fork_points2[segment][i], &pvars->fork_velocities2[segment][i]);
            }
        }
        for (fork2 = 0; fork2 < 4; fork2++) {
            *(vu0_q *)&pvars->fork_points2[0][fork2] = *(vu0_q *)&pvars->points2[pvars->fork_start[fork2]];
        }
    }
}
/* localdecomp:end func_L20_003CEEB0 */
