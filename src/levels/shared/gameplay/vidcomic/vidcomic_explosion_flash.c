#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/globals_camera.h"
#include "structs/globals_gameplay.h"
#include "structs/particle.h"

/* localdecomp:start func_L30_003B3358 */
#include "vu0.h"

extern s32 vidcomic_explosion_flash1_color;
extern s32 vidcomic_explosion_flash2_color;
extern s32 vidcomic_explosion_flash3_color;
extern s32 vidcomic_explosion_flash1_end_color;
extern s32 vidcomic_explosion_flash2_end_color;
extern s32 vidcomic_explosion_flash3_end_color;
extern f32 vidcomic_explosion_flash_size;
extern s32 vidcomic_explosion_flash_life;
extern s32 vidcomic_explosion_glow_life;
extern s32 vidcomic_explosion_glow_color;
extern s32 vidcomic_explosion_inner_glow_color;
extern s32 vidcomic_explosion_glow_end_color;
extern f32 vidcomic_explosion_glow_size;
extern f32 vidcomic_explosion_glow_end_size;
extern s32 vidcomic_explosion_sprite_count;
extern s32 vidcomic_explosion_sprite_color;
extern s32 vidcomic_explosion_sprite_end_color;
extern f32 vidcomic_explosion_sprite_scatter_radius;
extern f32 vidcomic_explosion_sprite_size;
__asm__(".extern D_L30_001DEC5C, 4");
__asm__(".extern D_L30_001DEC60, 4");
__asm__(".extern D_L30_001DEC64, 4");
__asm__(".extern D_L30_001DEC68, 4");
__asm__(".extern D_L30_001DEC6C, 4");
__asm__(".extern D_L30_001DEC70, 4");
__asm__(".extern D_L30_001DEC74, 4");
__asm__(".extern D_L30_001DEC78, 4");
__asm__(".extern D_L30_001DEC7C, 4");
__asm__(".extern D_L30_001DEC80, 4");
__asm__(".extern D_L30_001DEC84, 4");
__asm__(".extern D_L30_001DEC88, 4");
__asm__(".extern D_L30_001DEC8C, 4");
__asm__(".extern D_L30_001DEC90, 4");
__asm__(".extern D_L30_001DEC94, 4");
__asm__(".extern D_L30_001DEC98, 4");
__asm__(".extern D_L30_001DEC9C, 4");
__asm__(".extern D_L30_001DECA0, 4");
__asm__(".extern D_L30_001DECA4, 4");
extern u8 *crawler_particle_texture_table[];


extern void rand_direction(void *, f32, f32);
extern struct Particle *particle_spawn_fading_sprite(void *, s32, s32, s32, f32, f32);

/* Spawns the flash of an explosion at a point: `vidcomic_explosion_sprite_count` scattered sprites and five layered
   fading sprites. */
void vidcomic_explosion_flash(void *position) {
    vu0_v4 point;
    struct Particle *particle;
    s32 i;

    for (i = 0; i < vidcomic_explosion_sprite_count; i++) {
        rand_direction(&point, vidcomic_explosion_sprite_scatter_radius, vidcomic_explosion_sprite_scatter_radius * 0.5f);
        point.y = -fabs_asm(point.y);
        vec_add_ba(&point, &point, position);
        particle = particle_spawn_fading_sprite(&point, vidcomic_explosion_sprite_color, vidcomic_explosion_sprite_end_color, (vidcomic_explosion_flash_life * 5 + 2) / 6,
                              vidcomic_explosion_sprite_size, vidcomic_explosion_sprite_size * 0.4f);
        if (particle != 0) {
            particle->texture = crawler_particle_texture_table[0x5B][2];
        }
    }
    particle_spawn_fading_sprite(position, vidcomic_explosion_flash1_color, vidcomic_explosion_flash1_end_color, (vidcomic_explosion_flash_life * 5 + 2) / 6,
                      vidcomic_explosion_flash_size * 0.65f, vidcomic_explosion_flash_size * 0.1f);
    particle = particle_spawn_fading_sprite(position, vidcomic_explosion_flash2_color, vidcomic_explosion_flash2_end_color, (vidcomic_explosion_flash_life * 5 + 2) / 6,
                          vidcomic_explosion_flash_size * 1.75f, vidcomic_explosion_flash_size * 0.4f);
    if (particle != 0) {
        particle->texture = crawler_particle_texture_table[0x61][2];
    }
    particle_spawn_fading_sprite(position, vidcomic_explosion_flash3_color, vidcomic_explosion_flash3_end_color, (vidcomic_explosion_flash_life * 5 + 2) / 6,
                      vidcomic_explosion_flash_size * 1.35f, vidcomic_explosion_flash_size * 0.15f);
    particle = particle_spawn_fading_sprite(position, vidcomic_explosion_glow_color, vidcomic_explosion_glow_end_color, (vidcomic_explosion_glow_life * 5 + 2) / 6,
                          vidcomic_explosion_glow_size, vidcomic_explosion_glow_end_size);
    if (particle != 0) {
        particle->texture = crawler_particle_texture_table[0x5B][2];
    }
    particle = particle_spawn_fading_sprite(position, vidcomic_explosion_inner_glow_color, vidcomic_explosion_glow_end_color, (vidcomic_explosion_glow_life * 5 + 2) / 6,
                          vidcomic_explosion_glow_size * 0.7f, vidcomic_explosion_glow_end_size);
    if (particle != 0) {
        particle->texture = crawler_particle_texture_table[0x5C][4];
    }
}
/* localdecomp:end func_L30_003B3358 */

/* localdecomp:start func_L30_003B3600 */
#include "vu0.h"
typedef struct {
    vu0_v4 v[4];
    s32 rgba[4];
    f32 uv[8];
    u8 gif[0x20];
} __attribute__((aligned(16))) P_003B3600;
extern struct VidcomicCamera vidcomic_camera;
extern vu0_v4 vidcomic_explosion_quad_corners[4];
extern void fx_quad_setup(void *, s32, s32, long);
extern void vec_scale(void *, void *, f32);
extern void mat3_from_euler_vu0(void *, void *);
extern void matrix_multiply(void *, void *, void *);
extern void vec4_transform(void *, void *, void *);
extern void fx_quad_draw(void *, s32, s32);

/* Draws one camera-facing textured quad: offset dx towards the camera's third row, optionally
   rotated by angle about the chosen axis, its sides scaled by sy, sz and the corners by size. */
void fx_camera_quad_draw(vu0_v4 *position, s32 texture, s32 color, s32 blend,
                       f32 size, f32 sy, f32 sz, f32 dx, f32 angle, s32 axis) {
    P_003B3600 quad;
    vu0_v4 matrix[4];
    vu0_v4 offset;
    s32 i;

    fx_quad_setup(&quad, texture, blend, 0x80);
    quad.rgba[3] = color;
    quad.rgba[2] = color;
    quad.rgba[1] = color;
    quad.rgba[0] = color;
    quad.uv[0] = 0.0f;
    quad.uv[1] = 0.0f;
    quad.uv[2] = 0.0f;
    quad.uv[3] = 1.0f;
    quad.uv[4] = 1.0f;
    quad.uv[5] = 0.0f;
    quad.uv[6] = 1.0f;
    quad.uv[7] = 1.0f;
    matrix[3] = *position;
    matrix[0] = *(vu0_v4 *)vidcomic_camera.unk_20;
    matrix[1] = *(vu0_v4 *)vidcomic_camera.unk_00;
    matrix[2] = *(vu0_v4 *)vidcomic_camera.unk_10;
    vec_scale(&offset, &matrix[0], dx);
    vec_add_ab(&matrix[3], &matrix[3], &offset);
    if (angle != 0.0f) {
        vu0_v4 ax = { angle, 0.0f, 0.0f, 0.0f };
        vu0_v4 ay = { 0.0f, angle, 0.0f, 0.0f };
        vu0_v4 az = { 0.0f, 0.0f, angle, 0.0f };
        vu0_v4 rot;
        vu0_v4 r[3];

        switch (axis) {
        case 0:
            rot = ax;
            break;
        case 1:
            rot = ay;
            break;
        case 2:
            rot = az;
            break;
        }
        mat3_from_euler_vu0(r, &rot);
        matrix_multiply(matrix, matrix, r);
    }
    vec_scale(&matrix[1], &matrix[1], sy);
    vec_scale(&matrix[2], &matrix[2], sz);
    for (i = 0; i < 4; i++) {
        vec_scale(&quad.v[i], &vidcomic_explosion_quad_corners[i], size);
        vec4_transform(&quad.v[i], &quad.v[i], matrix);
    }
    fx_quad_draw(&quad, 0, 0);
}
/* localdecomp:end func_L30_003B3600 */

/* localdecomp:start func_L30_003B3810 */

extern s32 vidcomic_explosion_duration;
__asm__(".extern D_L30_001DEC28, 4");
extern u8 vidcomic_explosion_ring_enabled;
__asm__(".extern D_L30_001DECA8, 1");
extern s32 vidcomic_explosion_ring_count;
__asm__(".extern D_L30_001DECAC, 4");
extern s32 vidcomic_explosion_ring_end_color;
__asm__(".extern D_L30_001DECB0, 4");
extern s32 vidcomic_explosion_ring_start_color;
__asm__(".extern D_L30_001DECB4, 4");
extern f32 vidcomic_explosion_ring_size;
__asm__(".extern D_L30_001DECB8, 4");
extern f32 vidcomic_explosion_ring_height_scale;
__asm__(".extern D_L30_001DECBC, 4");
extern f32 vidcomic_explosion_ring_size_rate;
__asm__(".extern D_L30_001DECC0, 4");
extern f32 vidcomic_explosion_ring_spin_scale;
__asm__(".extern D_L30_001DECC4, 4");
extern u8 vidcomic_explosion_disc_enabled;
__asm__(".extern D_L30_001DECC8, 1");
extern s32 vidcomic_explosion_disc_color;
__asm__(".extern D_L30_001DECCC, 4");
extern f32 vidcomic_explosion_disc_size;
__asm__(".extern D_L30_001DECD0, 4");
extern f32 vidcomic_explosion_disc_size_rate;
__asm__(".extern D_L30_001DECD4, 4");
extern u8 vidcomic_explosion_cross_x_enabled;
__asm__(".extern D_L30_001DECD8, 1");
extern u8 vidcomic_explosion_cross_z_enabled;
__asm__(".extern D_L30_001DECD9, 1");
extern s32 vidcomic_explosion_cross_color;
__asm__(".extern D_L30_001DECDC, 4");
extern f32 vidcomic_explosion_cross_size;
__asm__(".extern D_L30_001DECE0, 4");
extern f32 vidcomic_explosion_cross_size_rate;
__asm__(".extern D_L30_001DECE4, 4");
extern f32 vidcomic_explosion_cross_spin_scale;
__asm__(".extern D_L30_001DECE8, 4");
extern void fx_camera_quad_draw(vu0_v4 *pos, s32 a1, s32 rgba, s32 a3,
                              f32 size, f32 sy, f32 sz, f32 dx, f32 angle, s32 axis);
extern s32 colour_lerp(s32, s32, f32);
extern f32 angle_wrap_front(f32);

/* Draw callback of the explosion moby: draws its expanding ring quads, taking their alphas, spin
   and growth from its pvars; the color fades with the remaining life. */
void vidcomic_explosion_draw(struct Moby *moby) {
    struct VidcomicExplosionVars *pvars = moby->pvar;
    s32 i;
    s32 color;
    f32 size;

    color = colour_lerp(vidcomic_explosion_ring_end_color, vidcomic_explosion_ring_start_color, (f32)pvars->frames_left / (f32)vidcomic_explosion_duration) | (pvars->unk_0C << 24);
    for (i = 0; vidcomic_explosion_ring_enabled != 0 && i < vidcomic_explosion_ring_count; i++) {
        size = vidcomic_explosion_ring_size - pvars->shrink * vidcomic_explosion_ring_size_rate;
        fx_camera_quad_draw(&moby->position, 0x3D, color, 1, size, 1.0f, vidcomic_explosion_ring_height_scale, 0.0f, angle_wrap_front(pvars->spin * vidcomic_explosion_ring_spin_scale + (f32)i), 2);
    }
    color = (pvars->unk_0D << 24) | vidcomic_explosion_disc_color;
    size = vidcomic_explosion_disc_size - pvars->shrink * vidcomic_explosion_disc_size_rate;
    if (vidcomic_explosion_disc_enabled != 0) {
        fx_camera_quad_draw(&moby->position, 0x39, color, 1, size, 1.0f, 1.0f, 0.0f, pvars->spin, 0);
    }
    color = (pvars->unk_0E << 24) | vidcomic_explosion_cross_color;
    size = vidcomic_explosion_cross_size - pvars->shrink * vidcomic_explosion_cross_size_rate;
    if (vidcomic_explosion_cross_x_enabled != 0) {
        fx_camera_quad_draw(&moby->position, 0x44, color, 1, size, 1.0f, 1.0f, 0.0f, pvars->spin * vidcomic_explosion_cross_spin_scale, 0);
    }
    if (vidcomic_explosion_cross_z_enabled != 0) {
        fx_camera_quad_draw(&moby->position, 0x44, color, 1, size, 1.0f, 1.0f, 0.0f, pvars->spin * vidcomic_explosion_cross_spin_scale, 2);
    }
}
/* localdecomp:end func_L30_003B3810 */

/* localdecomp:start func_L30_003B3A30 */
#include "vu0.h"
extern s32 vidcomic_explosion_burst_life;
__asm__(".extern D_L30_001DECF4, 4");
extern s32 vidcomic_explosion_burst_color;
__asm__(".extern D_L30_001DECF8, 4");
extern f32 vidcomic_explosion_burst_start_radius;
__asm__(".extern D_L30_001DECFC, 4");
extern f32 vidcomic_explosion_burst_end_radius;
__asm__(".extern D_L30_001DED00, 4");
extern f32 vidcomic_explosion_burst_size;
__asm__(".extern D_L30_001DED04, 4");
extern s32 rand_int(s32, s32);
extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);
extern struct Particle *particle_spawn_burst(u8 *position, s32 life, s32 colour, s32 a3, s32 spin, void *velocity, s32 t2,
                             s32 t3, s16 arg8, s32 arg9, f32 size, f32 start_size);

/* Throws n burst particles around the moby, each flying from one random point to another on the
   side towards negative y. */
void vidcomic_explosion_debris(struct Moby *moby, s32 count) {
    vu0_v4 start;
    vu0_v4 end;
    vu0_v4 velocity;
    vu0_v4 centre;
    vu0_q qb, qc, qr;
    struct Particle *particle;
    s32 life;
    s32 i;

    for (i = 0; i < count; i++) {
        life = rand_int(vidcomic_explosion_burst_life - 5, vidcomic_explosion_burst_life);
        rand_direction(&start, vidcomic_explosion_burst_start_radius * 0.7f, vidcomic_explosion_burst_start_radius);
        start.y = -fabs_asm(start.y);
        rand_direction(&end, vidcomic_explosion_burst_end_radius * 0.7f, vidcomic_explosion_burst_end_radius);
        __asm__("lqc2 $vf2, %2\n\tlqc2 $vf1, %3\n\tsqc2 $vf1, %1\n\tvadd.xyz $vf2, $vf2, $vf1\n\tsqc2 $vf2, %0"
                : "=m"(start), "=m"(centre) : "m"(start), "m"(moby->position) : "vf1", "vf2");
        __asm__("lqc2 %0, %2\n\tlqc2 %1, %3" : "=j"(qb), "=j"(qc) : "m"(end), "m"(centre));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qb), "j"(qc));
        __asm__("sqc2 %1, %0" : "=m"(end) : "j"(qr));
        vec_sub_ab(&velocity, &end, &start);
        vec_set_length(&velocity, &velocity, vec_length(&velocity) / (f32)life * 1.3f);
        particle = particle_spawn_burst((u8 *)&start, (life * 5 + 2) / 6, vidcomic_explosion_burst_color, 0, 1, &velocity, 0, 0, 6, 0,
                              vidcomic_explosion_burst_size * 0.25f, vidcomic_explosion_burst_size);
        if (particle != 0) {
            particle->texture = crawler_particle_texture_table[0x5C][1];
        }
    }
}
/* localdecomp:end func_L30_003B3A30 */

/* localdecomp:start func_L30_003B3BD0 */
#include "vu0.h"
extern s32 vidcomic_explosion_streak_color;
__asm__(".extern D_L30_001DED0C, 4");
extern s32 vidcomic_explosion_streak_end_color;
__asm__(".extern D_L30_001DED10, 4");
extern s32 vidcomic_explosion_streak_life_min;
__asm__(".extern D_L30_001DED14, 4");
extern s32 vidcomic_explosion_streak_life_max;
__asm__(".extern D_L30_001DED18, 4");
extern f32 vidcomic_explosion_streak_speed;
__asm__(".extern D_L30_001DED1C, 4");
extern f32 vidcomic_explosion_streak_width;
__asm__(".extern D_L30_001DED20, 4");
extern f32 vidcomic_explosion_streak_tail_width;
__asm__(".extern D_L30_001DED24, 4");
extern f32 vidcomic_explosion_streak_length;
__asm__(".extern D_L30_001DED28, 4");
extern f32 vidcomic_explosion_streak_start_width_factor;
__asm__(".extern D_L30_001DED2C, 4");
extern s32 rand_below(s32);
extern f32 rand_range(f32, f32);
extern struct Particle *particle_spawn_moving_ray(void *, void *, s32, f32, f32, f32, f32, s32, s32, s32, s32);

/* Throws n streak particles (moving rays) from around the moby with random velocities, their
   speed scaled for a 50 Hz frame. */
void vidcomic_explosion_sparks(struct Moby *moby, s32 count) {
    vu0_v4 position;
    vu0_v4 velocity;
    struct Particle *particle;
    s32 life;
    s32 i;

    for (i = 0; i < count; i++) {
        rand_direction(&position, 0.1f, 1.5f);
        vec_set_length(&velocity, &position, rand_range(vidcomic_explosion_streak_speed * 0.7f, vidcomic_explosion_streak_speed) * 0.020000001f);  /* 0x3CA3D70B: PAL's 50 Hz frame step (NTSC-U's twin has 1/60) */
        velocity.y = -fabs_asm(velocity.y);
        if (rand_below(3)) {
            velocity.z = fabs_asm(velocity.z);
        }
        rand_direction(&position, 0.1f, 1.5f);
        vec_add_ab(&position, &position, &moby->position);
        life = (rand_int(vidcomic_explosion_streak_life_min, vidcomic_explosion_streak_life_max) * 5 + 2) / 6;
        particle = particle_spawn_moving_ray(&position, &velocity, life, vidcomic_explosion_streak_width, vidcomic_explosion_streak_tail_width, vidcomic_explosion_streak_length, vidcomic_explosion_streak_start_width_factor,
                              vidcomic_explosion_streak_color, vidcomic_explosion_streak_end_color,
                              (rand_int(vidcomic_explosion_streak_life_min - 5, vidcomic_explosion_streak_life_min) * 5 + 2) / 6, 0);
        if (particle != 0) {
            particle->texture = crawler_particle_texture_table[0x62][0];
        }
    }
}
/* localdecomp:end func_L30_003B3BD0 */

/* localdecomp:start func_L30_003B3D70 */

__asm__(".extern D_L30_001DED08, 4");
__asm__(".extern D_L30_001DECF0, 4");
__asm__(".extern D_L30_001DED34, 4");
__asm__(".extern D_L30_001DED30, 4");
__asm__(".extern D_L30_001DEC28, 4");
__asm__(".extern D_L30_001DECEC, 4");
__asm__(".extern D_L30_001DED38, 4");
__asm__(".extern D_L30_001DED3C, 4");
extern s32 vidcomic_explosion_streak_count;
extern s32 vidcomic_explosion_burst_count;
extern s32 D_L30_001DED34;
extern f32 D_L30_001DED30;
extern f32 vidcomic_explosion_fade_damping;
extern f32 vidcomic_explosion_spin_step;
extern f32 vidcomic_explosion_shrink_step;
extern struct CameraTransform camera_transform_vidcomic;
extern void vidcomic_explosion_flash(void *);
extern void vidcomic_explosion_sparks(struct Moby *, s32);
extern void vidcomic_explosion_debris(struct Moby *, s32);
extern void vidcomic_explosion_draw();
extern void moby_set_state(void *, s32, s32);
extern void draw_callback_add(void *, void *);
extern s32 timer_tick_short(void *);
extern void moby_remove(void *);

/* Update of the explosion effect moby: state 0 spawns the flash, sparks and debris and probably
   starts a camera shake; state 1 spins the rings, fades their alphas and queues their drawing
   until the timer ends; state 2 removes it. */
void vidcomic_explosion_update(struct Moby *moby) {
    struct VidcomicExplosionVars *pvars = moby->pvar;
    f32 frames_left;
    f32 slow_fade;
    f32 fast_fade;

    switch (moby->state) {
    case 0:
        vidcomic_explosion_flash(&moby->position);
        vidcomic_explosion_sparks(moby, vidcomic_explosion_streak_count);
        vidcomic_explosion_debris(moby, vidcomic_explosion_burst_count);
        camera_transform_vidcomic.shake = D_L30_001DED30;
        camera_transform_vidcomic.timer = (D_L30_001DED34 * 5 + 2) / 6;
        camera_transform_vidcomic.timer_2C = 0;
        moby_set_state(moby, 1, -1);
        pvars->frames_left = (vidcomic_explosion_duration * 5 + 2) / 6;
        break;
    case 1:
        frames_left = pvars->frames_left;
        slow_fade = frames_left / (frames_left + 1.5f);
        fast_fade = frames_left / (frames_left + vidcomic_explosion_fade_damping);
        pvars->spin += vidcomic_explosion_spin_step;
        pvars->shrink += vidcomic_explosion_shrink_step;
        pvars->unk_0C = pvars->unk_0C * fast_fade;
        pvars->unk_0D = pvars->unk_0D * fast_fade;
        pvars->unk_0E = pvars->unk_0E * slow_fade;
        pvars->unk_0F = pvars->unk_0F * fast_fade;
        draw_callback_add(vidcomic_explosion_draw, moby);
        if (timer_tick_short(pvars)) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        moby_remove(moby);
        break;
    }
}
/* localdecomp:end func_L30_003B3D70 */
