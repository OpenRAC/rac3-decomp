#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"
#include "names/variants/levels/32_vidcomic_4/enemies/vidcomic4_ring_boss_set_orbiter_mode.h"
#include "vu0.h"

/* declared by functions of L32_003A0BB8.c, which this file was cut from */
void vidcomic4_ring_boss_set_orbiter_mode(void *, s32, f32);

/* localdecomp:start func_L32_003A2508 */
extern void vec_set_length(void *, void *, f32);

/* Sets a mode and value in the pvars of each of the six orbiting mobys and points each one's
   direction vector towards the boss. */
void vidcomic4_ring_boss_set_orbiter_mode(void *moby_ptr, s32 mode, f32 value) {
    u8 *moby = moby_ptr;
    s32 i;
    u8 **p;
    u8 *orbiter;
    u8 *orbiter_pvars;

    p = (u8 **)(*(u8 **)(moby + 0x68) + 0x200);
    i = 5;
    do {
        orbiter = *p;
        i--;
        if (orbiter != 0) {
            orbiter_pvars = *(u8 **)(orbiter + 0x68);
            *(s32 *)(orbiter_pvars + 0x4C) = mode;
            *(f32 *)(orbiter_pvars + 0x5C) = value;
            vec_sub_ab(orbiter_pvars + 0x20, moby + 0x10, *p + 0x10);
            vec_set_length(orbiter_pvars + 0x20, orbiter_pvars + 0x20, 1.0f);
        }
        p++;
    } while (i >= 0);
}
/* localdecomp:end func_L32_003A2508 */

/* localdecomp:start func_L32_003A25B0 */
extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 cycle_phase_curve(f32, f32, f32, s32, s32, s32);
extern void vec_split_along(void *, void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern s32 ring_boss_frame_counter;
__asm__(".extern D_L32_001DF9C0, 16");
extern s32 ring_pulse_axis_period;
__asm__(".extern D_L32_001DE6D8, 4");
extern s32 ring_pulse_cycle_frames;
__asm__(".extern D_L32_001DE6B4, 4");
extern s32 ring_pulse_frames;
__asm__(".extern D_L32_001DE6B8, 4");
extern f32 ring_pulse_stretch;
__asm__(".extern D_L32_001DE6BC, 4");

typedef struct RingBossOrbitVars {
    u8 pad0[0x60];
    vu0_q f60;
    u8 pad70[0x200 - 0x70];
    u8 *orbiters[9];
    f32 spin;
} RingBossOrbitVars;

typedef struct V_003A25B0 {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_003A25B0;

/* Places the six orbiters evenly around the ring boss after advancing the ring's spin by a. The
   ring of radius b periodically stretches along a slowly turning axis and narrows across it. */
void vidcomic4_ring_boss_place_orbiters(void *moby_ptr, f32 spin_step, f32 radius) {
    u8 *moby = moby_ptr;
    RingBossOrbitVars *pvars;
    u8 *orbiter;
    u8 *orbiter_pvars;
    s32 i;
    s32 cycle_frame;
    f32 ang;
    f32 pulse;
    f32 short_radius;
    f32 stretch;
    f32 long_radius;
    V_003A25B0 axis;
    V_003A25B0 e;
    V_003A25B0 offset;
    V_003A25B0 along;
    V_003A25B0 across;

    pvars = *(RingBossOrbitVars **)(moby + 0x68);
    pvars->spin = angle_add(pvars->spin, spin_step);
    ang = cycle_phase_curve((f32)ring_boss_frame_counter, (f32)ring_pulse_axis_period, 1.0f, 0, 1, 0);
    cycle_frame = ring_boss_frame_counter % ring_pulse_cycle_frames;
    if (cycle_frame < ring_pulse_frames) {
        pulse = fast_sin(cycle_phase_curve((f32)cycle_frame, (f32)ring_pulse_frames, 1.0f, 0, 1, 0));
    } else {
        pulse = 0.0f;
    }
    stretch = ring_pulse_stretch * pulse;
    long_radius = radius * (stretch + 1.0f);
    short_radius = radius * (1.0f - stretch);
    axis.x = fast_cos(ang);
    axis.z = fast_sin(ang);
    axis.y = 0.0f;
    for (i = 0; i < 6; i++) {
        u8 **pp = &pvars->orbiters[i];

        ang = angle_add(pvars->spin, (f32)i * 6.2831855f / 6.0f);
        offset.x = fast_cos(ang);
        offset.z = fast_sin(ang);
        offset.y = 0.0f;
        vec_split_along(&offset, &axis, &along, &across);
        vec_scale(&along, &along, long_radius);
        vec_scale(&across, &across, short_radius);
        vec_add_ab(&offset, &along, &across);
        orbiter = *pp;
        if (orbiter == 0) {
            continue;
        }
        orbiter_pvars = *(u8 **)(orbiter + 0x68);
        if (orbiter_pvars == 0) {
            continue;
        }
        vec_add_ab(orbiter_pvars + 0x10, moby + 0x10, &offset);
        *(vu0_q *)orbiter_pvars = pvars->f60;
        vec_scale(&e, &offset, -1.0f);
        vec_add_ba(&e, &e, orbiter_pvars + 0x10);
    }
}
/* localdecomp:end func_L32_003A25B0 */

/* localdecomp:start func_L32_003A2830 */
typedef struct V_003A2830 {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_003A2830;

typedef struct RingShockWaveVars {
    u8 pad0[0x78];
    s32 alive;
    u8 pad7C[0x1C0 - 0x7C];
    V_003A2830 pos;
    u8 pad1D0[0x1E8 - 0x1D0];
    f32 reach;
    u8 pad1EC[0x1F8 - 0x1EC];
    u8 steps;
    u8 sides;
    u16 timer;
} RingShockWaveVars;

extern s32 ring_shockwave_max_steps;
__asm__(".extern D_L32_001DE7F0, 4");
extern u16 ring_shockwave_step_frames;
__asm__(".extern D_L32_001DE7F4, 2");
extern f32 ring_shockwave_step_distance;
__asm__(".extern D_L32_001DE7F8, 4");
extern f32 D_L32_001DE7FC;
__asm__(".extern D_L32_001DE7FC, 4");
extern f32 D_L32_001DE800;
__asm__(".extern D_L32_001DE800, 4");
extern f32 D_L32_001DE804;
__asm__(".extern D_L32_001DE804, 4");
extern f32 D_L32_001DE808;
__asm__(".extern D_L32_001DE808, 4");
extern u8 D_L32_001DE80C;
__asm__(".extern D_L32_001DE80C, 1");
extern s32 timer_tick_short(void *);
extern f32 raycast_down_height_front(void *, s32, f32, s32);
extern void mine_blast_spawn(void *, f32, f32, f32, s32, u8, s32, s32, f32, s32, s32);

/* Advances the shock wave that spreads along the ground from the beam's strike point, one step
   each time its timer ends. It spawns a blast on each side still going, stops a side where the
   ground height changes by more than 0.5, and ends after `ring_shockwave_max_steps` steps. */
void vidcomic4_ring_boss_ground_wave_step(void *moby) {
    RingShockWaveVars *pvars = *(RingShockWaveVars **)((u8 *)moby + 0x68);
    s32 first_side;
    s32 end_side;
    f32 distance;
    f32 ground_height;
    V_003A2830 point;

    if (timer_tick_short(&pvars->timer)) {
        if (pvars->sides == 0) {
            pvars->alive = 0;
            return;
        }
        pvars->reach += ring_shockwave_step_distance;
        pvars->timer = ring_shockwave_step_frames;
        /* 1 spreads both ways, 2 towards -x only, 3 towards +x only, 0 has stopped. */
        switch (pvars->sides) {
        case 1:
            first_side = 2;
            end_side = 4;
            break;
        case 2:
            first_side = 2;
            end_side = 3;
            break;
        case 3:
            first_side = 3;
            end_side = 4;
            break;
        }
        pvars->steps++;
        distance = pvars->reach * 0.9f;
        if (first_side < end_side) {
            s32 left = 2;
            s32 right = 3;

            do {
                point = pvars->pos;
                if (first_side == left) {
                    point.x -= distance;
                } else if (first_side == right) {
                    point.x += distance;
                }
                ground_height = raycast_down_height_front(&point, 0, 0.5f, 0);
                point.z = ground_height;
                if (fabs_asm(ground_height - pvars->pos.z) > 0.5f) {
                    if (pvars->sides >= 2) {
                        pvars->sides = 0;
                    }
                    if (pvars->sides == 1) {
                        if (first_side == 2) {
                            pvars->sides = 3;
                        } else {
                            pvars->sides = 2;
                        }
                    }
                } else {
                    mine_blast_spawn(&point, D_L32_001DE7FC, D_L32_001DE800, D_L32_001DE804, 0x4C, D_L32_001DE80C, 0, 0x5A, D_L32_001DE808, 0x3C, 0);
                }
            } while (++first_side < end_side);
        }
    }
    if (pvars->sides == 0 || pvars->steps >= ring_shockwave_max_steps) {
        pvars->alive = 0;
    }
}
/* localdecomp:end func_L32_003A2830 */

/* localdecomp:start func_L32_003A2A38 */
typedef struct V_003A2A38 {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_003A2A38;

typedef struct BeamGlowMatrix {
    V_003A2A38 r[4];
} BeamGlowMatrix;

extern f32 beam_glow_phase;
extern f32 beam_glow_phase_003A2A38;
__asm__(".extern D_001E2310_003A2A38, 4");
extern s32 ring_glow_outer_texture;
__asm__(".extern D_L32_001DE7C8, 4");
extern s32 ring_glow_inner_texture;
__asm__(".extern D_L32_001DE7CC, 4");
extern void vec_scale(void *, void *, f32);
extern f32 vec_length_xy(void *);
extern f32 fast_atan2(f32, f32);
extern void matrix_from_angles(void *, void *);
extern void fx_ring_fan(void *, s32, f32, s32, s32, s32);

/* Draws a two-layer glow cone at pos pointing along dir: a fan of length a and radius b in one
   color, then an inner one scaled by d in another. */
void vidcomic4_ring_boss_cone_glow_draw(void *pos, void *dir, f32 length, f32 radius, f32 spin, s32 outer_color, s32 inner_color, u8 outer_alpha, u8 inner_alpha,
                       f32 inner_scale) {
    BeamGlowMatrix matrix;
    V_003A2A38 origin;
    V_003A2A38 angles;
    V_003A2A38 t;
    f32 inner_radius_scale;
    s32 col;

    angles.x = 0.0f;
    angles.y = -fast_atan2(vec_length_xy(dir), ((V_003A2A38 *)dir)->z) + -1.5707964f;
    angles.z = fast_atan2(((V_003A2A38 *)dir)->x, ((V_003A2A38 *)dir)->y);
    angles.w = 1.0f;
    matrix_from_angles(&matrix, &angles);
    origin = *(V_003A2A38 *)pos;
    t = *(V_003A2A38 *)dir;
    vec_scale(&t, &t, length);
    vec_add_ab(&origin, &origin, &t);
    matrix.r[3] = origin;
    vec_scale(&matrix.r[0], &matrix.r[0], radius);
    vec_scale(&matrix.r[1], &matrix.r[1], radius);
    vec_scale(&matrix.r[2], &matrix.r[2], length);
    beam_glow_phase_003A2A38 = beam_glow_phase + 0.2f;
    if (beam_glow_phase_003A2A38 >= 7.0f) {
        beam_glow_phase = beam_glow_phase_003A2A38 - 7.0f;
    }
    fx_ring_fan(&matrix, ring_glow_outer_texture, spin, (outer_alpha << 24) | outer_color, 4, 1);
    inner_radius_scale = radius * inner_scale;
    col = (inner_alpha << 24) | inner_color;
    vec_scale(&matrix.r[0], &matrix.r[0], inner_radius_scale);
    vec_scale(&matrix.r[1], &matrix.r[1], inner_radius_scale);
    fx_ring_fan(&matrix, ring_glow_inner_texture, spin, col, 2, 1);
}
/* localdecomp:end func_L32_003A2A38 */

/* localdecomp:start func_L32_003A2C30 */
typedef struct V_003A2C30 {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_003A2C30;

extern f32 ring_spark_flash_speed;
__asm__(".extern D_L32_001DE81C, 4");
extern s32 D_L32_001DE820;
__asm__(".extern D_L32_001DE820, 4");
extern s32 D_L32_001DE824;
__asm__(".extern D_L32_001DE824, 4");
extern f32 D_L32_001DE828;
__asm__(".extern D_L32_001DE828, 4");
extern f32 ring_spark_speed;
__asm__(".extern D_L32_001DE82C, 4");
extern f32 ring_spark_size;
__asm__(".extern D_L32_001DE834, 4");
extern s32 ring_spark_life;
__asm__(".extern D_L32_001DE838, 4");
extern f32 D_L32_001DE840;
__asm__(".extern D_L32_001DE840, 4");
extern s32 ring_spark_blend_odds;
__asm__(".extern D_L32_001DE848, 4");
extern u8 *vidcomic4_particle_texture_table[];
extern f32 rand_range(f32, f32);
extern void vec_scale(void *, void *, f32);
extern void fire_burst_spawn(void *, void *, f32, s32, f32, s32, f32, s32, s32, s32, s32);
extern void rand_direction(void *, f32, f32);
extern s32 rand_int(s32, s32);
extern u8 *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);
extern s32 rand_below(s32);

/* Sprays a burst at a point: one flash moving roughly along dir, then count spinning sprites
   with randomized velocities and lifetimes. */
void vidcomic4_ring_boss_spark_burst(void *position, void *direction, s32 count, s32 color, f32 scale) {
    V_003A2C30 velocity;
    u8 *sprite;
    s32 i;
    s32 life;
    s32 spin;
    f32 size;

    vec_scale(&velocity, direction, rand_range(ring_spark_flash_speed * 0.5f, ring_spark_flash_speed) * 0.020000001f);
    fire_burst_spawn(position, &velocity, -100000.0f, D_L32_001DE824, scale * D_L32_001DE828, 7,
                      D_L32_001DE840, 5, D_L32_001DE820, color, 0);
    for (i = 0; i < count; i++) {
        rand_direction(&velocity, ring_spark_speed * 0.5f * 0.020000001f, ring_spark_speed * 0.020000001f);
        life = (ring_spark_life * 5 + 2) / 6;
        spin = rand_int(-2, 2);
        size = ring_spark_size * scale * 210000.0f;
        sprite = particle_spawn_spinning_sprite(position, &velocity, life, spin, 0x7F407FFF, 0x407FFF, size, size,
                              rand_range(D_L32_001DE840 * 0.6f, D_L32_001DE840), 0);
        if (sprite != 0) {
            sprite[9] = 0xF2;
            sprite[3] = rand_below(ring_spark_blend_odds) ? 0x44 : 0x48;
            sprite[2] = vidcomic4_particle_texture_table[97][3];
        }
    }
}
/* localdecomp:end func_L32_003A2C30 */

/* localdecomp:start func_L32_003A2E30 */
extern s32 sphere_frustum_classify(void *, f32);
extern void rand_direction(void *, f32, f32);
extern void vec_scale(void *, void *, f32);
extern void vidcomic_ball_damage(void *, void *, s32, s32, void *, s32, f32, f32);
extern void vidcomic4_ring_boss_spark_burst(void *arg0, void *arg1, s32 count, s32 arg3, f32 scale);
extern s32 ring_wave_burst_count;
__asm__(".extern D_L32_001DE854, 4");
extern s32 ring_wave_damage;
__asm__(".extern D_L32_001DE860, 4");
extern f32 ring_wave_damage_radius;
__asm__(".extern D_L32_001DE864, 4");
extern f32 ring_wave_damage_offset;
__asm__(".extern D_L32_001DE868, 4");
extern f32 ring_wave_speed;
__asm__(".extern D_L32_001DE86C, 4");

typedef struct V_003A2E30 {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_003A2E30;

/* Draws and applies one front of the ground wave: if it is in view, damages whatever is there
   and throws several spark bursts from just above the point. */
void vidcomic4_ring_boss_wave_front(void *obj, void *position, void *direction, f32 height, f32 spread, f32 spread2,
                       f32 scale, s32 count, s32 color) {
    V_003A2E30 *pos = (V_003A2E30 *)position;
    V_003A2E30 bounds;
    V_003A2E30 origin;
    V_003A2E30 push;
    V_003A2E30 ahead;
    V_003A2E30 point;
    f32 min_radius;
    s32 i;

    color = (color == 0x1FF) ? 0xFF : color;
    bounds = *pos;
    bounds.w = scale + scale;
    min_radius = 128.0f;
    if (color > 0x80) {
        min_radius = color;
    }
    if (sphere_frustum_classify(&bounds, min_radius) < 0) {
        return;
    }
    rand_direction(&origin, spread * 0.8f, spread * 1.2f);
    origin.z += height;
    vec_add_ba(&origin, &origin, pos);
    vec_scale(&point, direction, ring_wave_damage_offset);
    vec_add_ba(&ahead, &point, pos);
    vec_scale(&push, direction, -ring_wave_speed);
    vidcomic_ball_damage(obj, &push, 1, -1, &ahead, 0, (f32)ring_wave_damage, ring_wave_damage_radius);
    for (i = 0; i < ring_wave_burst_count; i++) {
        rand_direction(&point, spread2 * 0.7f, spread2 * 1.3f);
        vec_add_ab(&point, &origin, &point);
        vidcomic4_ring_boss_spark_burst(&point, direction, count, color, scale * 0.75f);
    }
}
/* localdecomp:end func_L32_003A2E30 */

/* localdecomp:start func_L32_003A3038 */
typedef struct V_003A3038 {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_003A3038;

extern s32 D_001DF9C0;
extern f32 D_001E2228;
extern f32 D_001E222C;
extern s32 vidcomic4_ring_boss_beam_fire_frames;
__asm__(".extern D_L32_001DE6E0, 4");
extern s32 vidcomic4_ring_boss_beam_state_frames;
__asm__(".extern D_L32_001DE6E4, 4");
extern s32 ring_glow_outer_color;
__asm__(".extern D_L32_001DE7D8, 4");
extern s32 ring_glow_inner_color;
__asm__(".extern D_L32_001DE7DC, 4");
extern f32 ring_glow_inner_scale;
__asm__(".extern D_L32_001DE7E0, 4");
extern f32 ring_glow_spin_rate;
__asm__(".extern D_L32_001DE7EC, 4");
extern f32 ring_wave_spark_spread;
__asm__(".extern D_L32_001DE84C, 4");
extern f32 ring_wave_burst_spread;
__asm__(".extern D_L32_001DE850, 4");
extern s32 ring_wave_sparks_per_burst;
__asm__(".extern D_L32_001DE858, 4");
extern f32 ring_wave_spark_height;
__asm__(".extern D_L32_001DE85C, 4");
extern f32 ring_wave_speed;
__asm__(".extern D_L32_001DE86C, 4");
extern s32 ring_glow_fade_start;
__asm__(".extern D_L32_001DE870, 4");
extern f32 ring_wave_spark_scale;
__asm__(".extern D_L32_001DE878, 4");
extern f32 ring_wave_glow_offset;
__asm__(".extern D_L32_001DE87C, 4");
extern f32 ring_wave_height_offset;
__asm__(".extern D_L32_001DE880, 4");
extern void vidcomic4_ring_boss_cone_glow_draw(void *, void *, f32, f32, f32, s32, s32, u8, u8, f32);
extern void vidcomic4_ring_boss_wave_front(void *, void *, void *, f32, f32, f32, f32, s32, s32);

/* Draws the effects of the beam strike: a fading upward glow at the strike point for the first
   frames, then the ground-wave fronts moving out along x on the sides still going, each with a
   glow cone behind it. */
void vidcomic4_ring_boss_strike_draw(void *moby) {
    u8 *pvars = *(u8 **)((u8 *)moby + 0x68);
    s32 start = ring_glow_fade_start;
    s32 elapsed = D_001DF9C0 - *(s32 *)(pvars + 0x1EC);
    f32 fade = (f32)(elapsed - start) / (f32)(vidcomic4_ring_boss_beam_state_frames - start);
    f32 elapsed_f;
    f32 offset;
    u8 alpha;
    V_003A3038 point;
    V_003A3038 direction;

    if (fade > 1.0f) {
        fade = 1.0f;
    } else if (fade < 0.0f) {
        fade = 0.0f;
    }
    elapsed_f = elapsed;
    alpha = (1.0f - fade) * 127.0f;
    if (elapsed < vidcomic4_ring_boss_beam_fire_frames) {
        *(vu0_q *)&point = 0;
        point.z = 1.0f;
        vidcomic4_ring_boss_cone_glow_draw(pvars + 0x1C0, &point, 2.0f, 2.0f, elapsed_f * 0.2f, 0xBDFDFF, 0x7F7FFF, 0x7F, 0x7F, 0.75f);
    }
    point = *(V_003A3038 *)(pvars + 0x1C0);
    point.y += 0.2f;
    point.z += ring_wave_height_offset;
    offset = elapsed_f * ring_wave_speed;
    if (pvars[0x1F9] == 1 || pvars[0x1F9] == 3) {
        point.x = *(f32 *)(pvars + 0x1C0) + offset;
        *(vu0_q *)&direction = 0;
        direction.x = -1.0f;
        vidcomic4_ring_boss_wave_front(moby, &point, &direction, ring_wave_spark_height, ring_wave_spark_spread, ring_wave_burst_spread,
                          ring_wave_spark_scale, ring_wave_sparks_per_burst, 0xFF);
        point.x += ring_wave_glow_offset;
        vidcomic4_ring_boss_cone_glow_draw(&point, &direction, D_001E2228, D_001E222C, elapsed_f * ring_glow_spin_rate,
                          ring_glow_outer_color, ring_glow_inner_color, alpha, alpha, ring_glow_inner_scale);
    }
    if (pvars[0x1F9] == 1 || pvars[0x1F9] == 2) {
        point.x = *(f32 *)(pvars + 0x1C0) - offset;
        *(vu0_q *)&direction = 0;
        direction.x = 1.0f;
        vidcomic4_ring_boss_wave_front(moby, &point, &direction, ring_wave_spark_height, ring_wave_spark_spread, ring_wave_burst_spread,
                          ring_wave_spark_scale, ring_wave_sparks_per_burst, 0xFF);
        point.x -= ring_wave_glow_offset;
        vidcomic4_ring_boss_cone_glow_draw(&point, &direction, D_001E2228, D_001E222C, elapsed_f * ring_glow_spin_rate,
                          ring_glow_outer_color, ring_glow_inner_color, alpha, alpha, ring_glow_inner_scale);
    }
}
/* localdecomp:end func_L32_003A3038 */

/* localdecomp:start func_L32_003A3310 */
typedef struct {
    u8 pad0[8];
    f32 f8;
    u8 padC[6];
    u8 b12;
    u8 b13;
    u8 b14;
    u8 b15;
    u8 b16;
    u8 b17;
    u8 b18;
    u8 b19;
    u8 b1A;
    u8 b1B;
    u8 b1C;
    u8 b1D;
    u8 b1E;
    u8 b1F;
    f32 f20;
    f32 f24;
    f32 f28;
    f32 f2C;
    f32 f30;
    s32 w34;
    s32 w38;
    u8 b3C;
    u8 pad3D[0xC];
    u8 b49;
    u8 pad4A[6];
} __attribute__((aligned(16))) S_003A3310;

extern f32 D_L32_001DE88C;
__asm__(".extern D_L32_001DE88C, 4");
extern f32 D_L32_001DE890;
__asm__(".extern D_L32_001DE890, 4");
extern f32 D_L32_001DE894;
__asm__(".extern D_L32_001DE894, 4");
extern s32 vidcomic4_ring_boss_beam_fire_frames;
__asm__(".extern D_L32_001DE6E0, 4");
extern u8 D_L32_001DE888;
__asm__(".extern D_L32_001DE888, 1");

extern s32 func_0011A264(void *, s32, s32);
typedef int u128_t_003A3310 __attribute__((mode(TI)));
extern u8 *light_moby_spawn(u8 *, u128_t_003A3310 *, s32, u128_t_003A3310 *);

/* Spawns a light moby at a position from a template with fixed colors and falloff values. */
void vidcomic4_ring_boss_strike_light_spawn(u128_t_003A3310 *position) {
    S_003A3310 copy;
    S_003A3310 settings;

    func_0011A264(&settings, 0, sizeof(settings));
    settings.f8 = 1.0f;
    settings.b12 = 0xFF;
    settings.b13 = 0x80;
    settings.b14 = 0x80;
    settings.b15 = 12;
    settings.b17 = 100;
    settings.b19 = 0x80;
    settings.b1A = 12;
    settings.b1C = 100;
    settings.b1E = 0x80;
    settings.b1F = 12;
    settings.f20 = D_L32_001DE88C;
    settings.f24 = D_L32_001DE890;
    settings.f28 = D_L32_001DE894;
    settings.f2C = 0.01f;
    settings.f30 = 0.01f;
    settings.w34 = vidcomic4_ring_boss_beam_fire_frames;
    settings.w38 = 0x84440;
    settings.b3C = 0xFF;
    settings.b49 = D_L32_001DE888;
    copy = settings;
    light_moby_spawn((u8 *)&copy, position, 0, 0);
}
/* localdecomp:end func_L32_003A3310 */

/* localdecomp:start func_L32_003A3420 */
typedef struct V_003A3420 {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_003A3420;

typedef struct RingBeamVars {
    u8 pad0[0x100];
    f32 end_x[3][4];
    f32 end_z[3][4];
    f32 start_x[3][4];
    f32 start_z[3][4];
    V_003A3420 target;
    u8 pad1D0[0x20];
    f32 length;
    u8 pad1F4[0xC];
    u8 *orbiters[6];
} RingBeamVars;

extern f32 ring_beam_width_ramp_fraction;
__asm__(".extern D_L32_001DE640, 4");
extern s32 ring_beam_damage;
__asm__(".extern D_L32_001DE63C, 4");
extern f32 ring_beam_half_point_count;
__asm__(".extern D_L32_001DE650, 4");
extern f32 ring_beam_start_width_0;
__asm__(".extern D_L32_001DE668, 4");
extern f32 ring_beam_end_width_0;
__asm__(".extern D_L32_001DE658, 4");
extern f32 ring_beam_start_width_1[1];
extern f32 ring_beam_end_width_1[1];
extern f32 ring_beam_start_width_2[1];
extern f32 ring_beam_end_width_2[1];
extern V_003A3420 ring_beam_cross_axis;
extern V_003A3420 vidcomic4_coll_hit_point;
extern void vec3_cross(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void damage_record_init(void *, void *, void *, s32, s32, f32);
extern s32 coll_line(void *, void *, s32, void *, void *);

/* Computes the end points of the beam's three ribbons for this frame: they spread from the boss
   towards the strike point, clipped by collision, and narrow during the first and last parts of
   the attack (t runs from 0 to 1). */
void vidcomic4_ring_boss_beam_update(u8 *moby, f32 progress) {
    RingBeamVars *pvars;
    f32 width_scale;
    f32 fade_fraction;
    f32 offset;
    f32 half;
    s32 i;
    V_003A3420 beam;
    V_003A3420 side;
    V_003A3420 beam_dir;
    u8 record[0x30] __attribute__((aligned(16)));
    V_003A3420 start;
    V_003A3420 end;

    pvars = *(RingBeamVars **)(moby + 0x68);
    fade_fraction = ring_beam_width_ramp_fraction;
    if (progress < fade_fraction) {
        width_scale = progress / fade_fraction;
    } else if (1.0f - fade_fraction < progress) {
        width_scale = (1.0f - progress) / fade_fraction;
    } else {
        width_scale = 1.0f;
    }
    beam = pvars->target;
    vec_sub_ba(&beam, &beam, moby + 0x10);
    vec3_cross(&side, &beam, &ring_beam_cross_axis);
    vec_set_length(&beam, &beam, pvars->length);
    vec_set_length(&beam_dir, &beam, 1.0f);
    damage_record_init(record, moby, &beam, 1, 0, (f32)ring_beam_damage);
    for (i = 0; i < 6; i++) {
        u8 *obj = pvars->orbiters[i];
        if (obj != 0) {
            *(s32 *)(obj + 0x98) = 0;
        }
    }

    for (i = 0; (f32)i < ring_beam_half_point_count + ring_beam_half_point_count; i++) {
        half = ring_beam_half_point_count;
        if ((f32)i < half) {
            offset = width_scale * ((f32)i - half) / half;
        } else {
            offset = width_scale * ((f32)(i + 1) - half) / half;
        }

        vec_set_length(&start, &side, offset * ring_beam_start_width_0);
        vec_add_ba(&start, &start, moby + 0x10);
        vec_set_length(&end, &side, offset * ring_beam_end_width_0);
        vec_add_ab(&end, &end, &beam);
        vec_add_ab(&end, &end, moby + 0x10);
        if (coll_line(&start, &end, 0, moby, record)) {
            end = vidcomic4_coll_hit_point;
        }
        pvars->start_x[0][i] = start.x;
        pvars->start_z[0][i] = start.z;
        pvars->end_x[0][i] = end.x;
        pvars->end_z[0][i] = end.z;

        vec_set_length(&start, &side, offset * ring_beam_start_width_1[0]);
        vec_add_ba(&start, &start, moby + 0x10);
        vec_set_length(&end, &side, offset * ring_beam_end_width_1[0]);
        vec_add_ab(&end, &end, &beam);
        vec_add_ab(&end, &end, moby + 0x10);
        if (coll_line(&start, &end, 2, moby, record)) {
            end = vidcomic4_coll_hit_point;
        }
        pvars->start_x[1][i] = start.x;
        pvars->start_z[1][i] = start.z;
        pvars->end_x[1][i] = end.x;
        pvars->end_z[1][i] = end.z;

        vec_set_length(&start, &side, offset * ring_beam_start_width_2[0]);
        vec_add_ba(&start, &start, moby + 0x10);
        vec_set_length(&end, &side, offset * ring_beam_end_width_2[0]);
        vec_add_ab(&end, &end, &beam);
        vec_add_ab(&end, &end, moby + 0x10);
        if (coll_line(&start, &end, 2, moby, record)) {
            end = vidcomic4_coll_hit_point;
        }
        pvars->start_x[2][i] = start.x;
        pvars->start_z[2][i] = start.z;
        pvars->end_x[2][i] = end.x;
        pvars->end_z[2][i] = end.z;
    }

    for (i = 0; i < 6; i++) {
        u8 *obj = pvars->orbiters[i];
        if (obj != 0) {
            *(s32 *)(obj + 0x98) = *(s32 *)(*(u8 **)(obj + 0x24) + 0x10);
        }
    }
}
/* localdecomp:end func_L32_003A3420 */

/* localdecomp:start func_L32_003A3888 */
typedef struct BeamRibbonSegment { f32 a[3]; f32 b[3]; } BeamRibbonSegment;
typedef struct BeamRibbonColors { s32 a, b; } BeamRibbonColors;
typedef struct BeamRibbonVars { u8 pad0[0x100]; f32 m[4][12]; u8 pad1C0[0x10]; f32 h[3]; } BeamRibbonVars;
typedef struct BeamRibbonUv { f32 x, y, z, w; } BeamRibbonUv;

extern BeamRibbonSegment ring_ribbon_vertices[];
extern BeamRibbonColors ring_ribbon_vertex_colors[] __attribute__((section(".sdata")));
extern BeamRibbonUv ring_ribbon_uvs[] __attribute__((section(".sdata")));
extern f32 ring_beam_half_point_count;
extern s32 ring_ribbon_start_colors[] __attribute__((section(".sdata")));
extern s32 ring_ribbon_end_colors[] __attribute__((section(".sdata")));
extern f32 ring_ribbon_start_y_offset;
extern f32 ring_ribbon_texture_lengths[] __attribute__((section(".sdata")));
extern s32 ring_ribbon_texture;
__asm__(".extern D_L32_001DE650, 4");
__asm__(".extern D_L32_001DE620, 4");
__asm__(".extern D_L32_001DE630, 4");
__asm__(".extern D_L32_001DE688, 8");
__asm__(".extern D_L32_001DE678, 4");
__asm__(".extern D_L32_001DE684, 4");
extern void packet_set_gs_register(s32, unsigned long);
extern void fx_strip_vu1_setup(void);
extern long fx_tex0(s32);
extern void fx_strip(s32, void *, void *, void *, s32);

/* Draws the beam as three textured ribbons from the points computed for this frame, with texture
   coordinates scrolled by pvars +0x1D0 and stretched by each ribbon's length. The second
   argument is not used. */
void vidcomic4_ring_boss_beam_draw(void *moby, s32 arg1) {
    BeamRibbonVars *pvars = *(BeamRibbonVars **)((u8 *)moby + 0x68);
    f32 u;
    s32 i;

    packet_set_gs_register(0x47, 0x51001);
    fx_strip_vu1_setup();
    for (i = 0; i < ring_beam_half_point_count + ring_beam_half_point_count; i++) {
        f32 *far_vertex;
        BeamRibbonUv *uv;
        f32 x0, z0, x1, z1, dx, dz;
        ring_ribbon_vertices[i].a[0] = x0 = pvars->m[2][i];
        ring_ribbon_vertices[i].a[1] = *(f32 *)((u8 *)moby + 0x14) + ring_ribbon_start_y_offset;
        ring_ribbon_vertices[i].a[2] = z0 = pvars->m[3][i];
        far_vertex = ring_ribbon_vertices[i].b;
        far_vertex[0] = x1 = pvars->m[0][i];
        far_vertex[1] = *(f32 *)((u8 *)moby + 0x14);
        far_vertex[2] = z1 = pvars->m[1][i];
        ring_ribbon_vertex_colors[i].a = ring_ribbon_start_colors[0];
        ring_ribbon_vertex_colors[i].b = ring_ribbon_end_colors[0];
        u = (f32)i / (ring_beam_half_point_count + ring_beam_half_point_count - 1.0f);
        dx = x1 - x0;
        dz = z1 - z0;
        uv = &ring_ribbon_uvs[i];
        uv->x = u;
        uv->y = pvars->h[0];
        uv->z = u;
        uv->w = pvars->h[0] + sqrt_asm(dx * dx + dz * dz) / ring_ribbon_texture_lengths[0];
    }
    packet_set_gs_register(6, fx_tex0(ring_ribbon_texture));
    packet_set_gs_register(8, 0);
    packet_set_gs_register(0x42, 0x8000000044UL);
    fx_strip(8, ring_ribbon_vertices, ring_ribbon_vertex_colors, ring_ribbon_uvs, 1);
    for (i = 0; i < ring_beam_half_point_count + ring_beam_half_point_count; i++) {
        f32 *far_vertex = ring_ribbon_vertices[i].b;
        f32 x0, z0, x1, z1, dx, dz;
        ring_ribbon_vertices[i].a[0] = x0 = pvars->m[2][i + 4];
        ring_ribbon_vertices[i].a[2] = z0 = pvars->m[3][i + 4];
        far_vertex[0] = x1 = pvars->m[0][i + 4];
        far_vertex[2] = z1 = pvars->m[1][i + 4];
        ring_ribbon_vertex_colors[i].a = ring_ribbon_start_colors[1];
        ring_ribbon_vertex_colors[i].b = ring_ribbon_end_colors[1];
        dx = x1 - x0;
        dz = z1 - z0;
        ring_ribbon_uvs[i].y = pvars->h[1];
        ring_ribbon_uvs[i].w = pvars->h[1] + sqrt_asm(dx * dx + dz * dz) / ring_ribbon_texture_lengths[1];
    }
    packet_set_gs_register(6, fx_tex0(0x10));
    packet_set_gs_register(0x42, 0x8000000048UL);
    fx_strip(8, ring_ribbon_vertices, ring_ribbon_vertex_colors, ring_ribbon_uvs, 1);
    for (i = 0; i < ring_beam_half_point_count + ring_beam_half_point_count; i++) {
        f32 *far_vertex = ring_ribbon_vertices[i].b;
        f32 x0, z0, x1, z1, dx, dz;
        ring_ribbon_vertices[i].a[0] = x0 = pvars->m[2][i + 8];
        ring_ribbon_vertices[i].a[2] = z0 = pvars->m[3][i + 8];
        far_vertex[0] = x1 = pvars->m[0][i + 8];
        far_vertex[2] = z1 = pvars->m[1][i + 8];
        ring_ribbon_vertex_colors[i].a = ring_ribbon_start_colors[i];
        ring_ribbon_vertex_colors[i].b = ring_ribbon_end_colors[i];
        dx = x1 - x0;
        dz = z1 - z0;
        ring_ribbon_uvs[i].y = pvars->h[2];
        ring_ribbon_uvs[i].w = pvars->h[2] + sqrt_asm(dx * dx + dz * dz) / ring_ribbon_texture_lengths[2];
    }
    packet_set_gs_register(0x42, 0x8000000048UL);
    fx_strip(8, ring_ribbon_vertices, ring_ribbon_vertex_colors, ring_ribbon_uvs, 1);
    packet_set_gs_register(0x47, 0x5360B);
}
/* localdecomp:end func_L32_003A3888 */

/* localdecomp:start func_L32_003A3CA8 */
typedef struct V_003A3CA8 {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_003A3CA8;

extern f32 ring_strike_particle_radius;
__asm__(".extern D_L32_001DE898, 4");
extern f32 ring_strike_particle_speed;
__asm__(".extern D_L32_001DE89C, 4");
extern s32 ring_strike_particle_count;
__asm__(".extern D_L32_001DE8A0, 4");
extern f32 rand_angle(void);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern u8 *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);

/* Spawns sprite particles at the beam's strike point (pvars +0x1C0), scattered over a half disc
   and thrown upwards, faster nearer the middle. */
void vidcomic4_ring_boss_strike_sparks(void *moby) {
    u8 *pvars = *(u8 **)((u8 *)moby + 0x68);
    s32 i;
    f32 angle;
    f32 distance;
    f32 speed_scale;
    s32 life;
    u8 *particle;
    V_003A3CA8 position;
    V_003A3CA8 velocity;

    for (i = 0; i < ring_strike_particle_count; i++) {
        angle = rand_angle();
        distance = rand_range(0.0f, ring_strike_particle_radius);
        qzero(&velocity);
        speed_scale = rand_range(ring_strike_particle_speed * 0.5f, ring_strike_particle_speed) * 0.020000001f;
        qzero(&position);
        velocity.z = (ring_strike_particle_radius - distance) * speed_scale;
        position.x = distance * fast_cos(angle);
        position.y = fabs_asm(distance * fast_sin(angle) * 0.6f) - 0.2f;
        vec_add_ab(&position, &position, pvars + 0x1C0);
        life = (rand_int(10, 30) * 5 + 2) / 6;
        particle = particle_spawn_sprite(&position, &velocity, life, 0x804020, rand_int(-2, -4), 0x7F, 0, 210000.0f,
                              84000.0f, 0.0f, 0);
        if (particle != 0) {
            particle[2] = vidcomic4_particle_texture_table[23][0];
        }
    }
}
/* localdecomp:end func_L32_003A3CA8 */
