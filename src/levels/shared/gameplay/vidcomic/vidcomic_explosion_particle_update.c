#include "common.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"

/* declared by functions of L30_0034EB98.c, which this file was cut from */
extern void moby_sounds_stop(void *, s32);

/* declared by functions of L30_003501B0.c, which this file was cut from */
extern s32 vidcomic_explosion_frames;

/* localdecomp:start func_L30_003502D0 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003502D0;
typedef struct { u8 pad0[4]; s32 x4; } VidcomicExplosionOwnerVars;
typedef struct {
    u8 pad0[0x10]; V4_003502D0 x10;
    u8 pad20[0x68 - 0x20]; VidcomicExplosionOwnerVars *x68;
} VidcomicExplosionOwner;
typedef struct {
    u8 pad0[4]; s32 x4; u8 b8; u8 pad9; s16 hA; f32 xC; V4_003502D0 x10;
} VidcomicExplosionParticle;
typedef struct {
    VidcomicExplosionOwner *x0;
    s32 x4;
    s16 h8;
    u16 hA;
    u16 hC;
    u16 hE;
    f32 x10;
    f32 x14;
    f32 x18;
} VidcomicExplosionParticleData;

__asm__(".extern D_L30_001DD740, 4");
extern s32 vidcomic_explosion_frames;
__asm__(".extern D_L30_001DD82C, 4");
extern f32 vidcomic_explosion_spawn_radius;
__asm__(".extern D_L30_001DD830, 4");
extern f32 vidcomic_explosion_radius_start;
__asm__(".extern D_L30_001DD834, 4");
extern f32 vidcomic_explosion_radius_end;
__asm__(".extern D_L30_001DD838, 4");
extern f32 vidcomic_explosion_size_max;
__asm__(".extern D_L30_001DD83C, 4");
extern f32 vidcomic_explosion_size_min;
__asm__(".extern D_L30_001DD840, 4");
extern f32 vidcomic_explosion_growth_max;
__asm__(".extern D_L30_001DD844, 4");
extern f32 vidcomic_explosion_growth_min;
__asm__(".extern D_L30_001DD850, 4");
extern s32 vidcomic_explosion_burst_frames;
__asm__(".extern D_L30_001DD81C, 4");
extern s32 vidcomic_explosion_end_color;
__asm__(".extern D_L30_001DD828, 4");
extern f32 vidcomic_explosion_roll_rate;
__asm__(".extern D_L30_001DD810, 4");
extern s32 vidcomic_explosion_start_colors[] __attribute__((section(".sdata")));

extern f32 rand_range(f32, f32);
extern f32 angle_wrap_front(f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 cycle_phase_curve(s32, s32, s32, f32, f32, f32);
extern f32 vec_length(void *);
extern f32 lerp(f32, f32, f32);
extern s32 colour_lerp(s32, s32, f32);
extern f32 progress_ease_in(s32, s32, f32);

/* Particle update callback for the burst left by the exploding shot. On the first frame it
   places the particle at a random point near the shot and gives it an outward speed with a
   constant deceleration; every frame it moves it and animates color, size and roll. */
void vidcomic_explosion_particle_update(VidcomicExplosionParticle *particle, VidcomicExplosionParticleData *data) {
    VidcomicExplosionOwner *owner;
    VidcomicExplosionOwnerVars *owner_vars;
    f32 angle;
    f32 radius;
    f32 t;
    f32 start_distance;
    f32 travel;
    f32 life;
    s32 n;
    f32 age_phase;
    f32 sa;
    f32 sb;
    f32 roll_start;
    f32 roll_end;
    V4_003502D0 tmp;
    u16 e;
    f32 fb;
    f32 fa;
    s32 color_index;
    s32 data_valid;

    if (data == 0) {
        return;
    }
    owner = data->x0;
    data_valid = data->x4;
    owner_vars = owner->x68;
    if (owner == 0 || data_valid == 0) {
        return;
    }
    if (data->hA & 1) {
        angle = angle_wrap_front(rand_range(0.0f, 6.2831855f));
        radius = rand_range(0.0f, vidcomic_explosion_spawn_radius);
        particle->x10.x = fast_cos(angle) * radius;
        particle->x10.z = fast_sin(angle) * radius;
        particle->x10.y = 0.0f;
        vec_add_ba(&particle->x10, &particle->x10, &owner->x10);
        t = cycle_phase_curve(1, 0, 0, owner_vars->x4 - vidcomic_explosion_frames + vidcomic_explosion_burst_frames, vidcomic_explosion_burst_frames + 1, 1.0f);
        vec_sub_ba(&tmp, &particle->x10, &owner->x10);
        start_distance = vec_length(&tmp);
        travel = lerp(vidcomic_explosion_radius_start, vidcomic_explosion_radius_end, t) - start_distance;
        n = vidcomic_explosion_burst_frames;
        life = data->h8;
        data->x14 = angle;
        /* Initial speed and deceleration that cover the distance d in exactly h frames. */
        data->x10 = (travel + travel) / life;
        data->x18 = (travel * -2.0f) / (life * life);
        if (vidcomic_explosion_frames - n / 3 < owner_vars->x4) {
            data->hE = data->hE & ~3;
        } else if (vidcomic_explosion_frames - n * 2 / 3 < owner_vars->x4) {
            data->hE = (data->hE & ~3) | 1;
        } else {
            data->hE = (data->hE & ~3) | 2;
        }
    }
    age_phase = cycle_phase_curve(1, 0, 0, particle->hA, data->h8, 1.0f);
    e = data->hE;
    fb = (e >> 9) * 0.0078125f;
    fa = ((e & 0x1FC) >> 2) * 0.0078125f;
    color_index = e & 3;
    sa = lerp(vidcomic_explosion_size_min, vidcomic_explosion_size_max, fa);
    sb = sa * lerp(vidcomic_explosion_growth_min, vidcomic_explosion_growth_max, fb);
    tmp.x = fast_cos(data->x14) * data->x10;
    tmp.z = fast_sin(data->x14) * data->x10;
    tmp.y = 0.0f;
    data->x10 += data->x18;
    vec_add_ba(&particle->x10, &particle->x10, &tmp);
    particle->x4 = colour_lerp(vidcomic_explosion_start_colors[color_index], vidcomic_explosion_end_color, age_phase);
    roll_start = data->hC & 0xFF;
    roll_end = roll_start + (roll_start + vidcomic_explosion_roll_rate * data->h8 * (data->hC >> 8) * 0.00390625f);
    particle->b8 = lerp(roll_start, roll_end, progress_ease_in(particle->hA, data->h8, 0.0f));
    particle->xC = lerp(sa, sb, age_phase);
}
/* localdecomp:end func_L30_003502D0 */

/* localdecomp:start func_L30_00350690 */
typedef int q_00350690 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[4];
    s32 explosion_frames_left;
    f32 spark_accumulator;
    u8 padC[4];
    q_00350690 light_id;
} VidcomicExplosionVars;
typedef struct {
    u8 pad0[0x10];
    q_00350690 x10;
    u8 pad20[0x68 - 0x20];
    VidcomicExplosionVars *x68;
} VidcomicExplosionMoby;
__asm__(".extern D_L30_001DD740, 4");
extern s32 vidcomic_explosion_frames;
__asm__(".extern D_L30_001DD850, 4");
extern s32 vidcomic_explosion_burst_frames;
__asm__(".extern D_L30_001DD808, 4");
extern s32 vidcomic_explosion_spark_frames;
__asm__(".extern D_L30_001DD800, 4");
extern f32 vidcomic_explosion_spark_rate;
__asm__(".extern D_L30_001DD7E8, 4");
extern f32 vidcomic_explosion_spark_jitter;
__asm__(".extern D_L30_001DD7E4, 4");
extern s32 vidcomic_explosion_spark_life_min;
__asm__(".extern D_L30_001DD7E0, 4");
extern s32 vidcomic_explosion_spark_life_max;
__asm__(".extern D_L30_001DD7F0, 4");
extern s32 vidcomic_explosion_spark_spin_min;
__asm__(".extern D_L30_001DD7EC, 4");
extern s32 vidcomic_explosion_spark_spin_max;
__asm__(".extern D_L30_001DD7D4, 4");
extern s32 vidcomic_explosion_spark_color_a;
__asm__(".extern D_L30_001DD7D8, 4");
extern s32 vidcomic_explosion_spark_color_b;
__asm__(".extern D_L30_001DD7F8, 4");
extern f32 vidcomic_explosion_spark_size_max;
__asm__(".extern D_L30_001DD7FC, 4");
extern f32 vidcomic_explosion_spark_size_min;
__asm__(".extern D_L30_001DD7F4, 4");
extern f32 vidcomic_explosion_spark_end_scale;
__asm__(".extern D_L30_001DD804, 4");
extern s32 vidcomic_explosion_spark_texture;
__asm__(".extern D_L30_001DD7DC, 4");
extern u8 vidcomic_explosion_spark_blend;
__asm__(".extern D_L30_001DD85C, 4");
extern s32 vidcomic_explosion_light_frames;
__asm__(".extern D_L30_001DD858, 4");
extern f32 vidcomic_explosion_light_size;
__asm__(".extern D_L30_001DD854, 4");
extern s32 vidcomic_explosion_light_color;
extern u8 vidcomic_explosion_emitter[] __attribute__((section(".sdata")));
extern u8 crawler_particle_texture_table[];
extern u8 zero_vector[] __attribute__((section(".sdata")));
extern void particle_emitter_update(void *, void *);
extern void vec_jitter_disc_xz(void *, f32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern s32 colour_lerp(s32, s32, f32);
extern u8 *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);
extern f32 cycle_phase_curve(s32, s32, s32, f32, f32, f32);
extern f32 lerp(f32, f32, f32);
extern void vidcomic_light_update(void *, void *, s32, f32, f32);
extern void light_release(u8 *p);
/* Draws the exploding shot's blast for this frame from its remaining explosion time: debris from
   the emitter, spinning sparks, and a light that fades out. Once the blast is over it only
   releases the light. */
void vidcomic_missile_explosion_draw(void *moby_ptr) {
    VidcomicExplosionMoby *moby = moby_ptr;
    VidcomicExplosionVars *vars;
    q_00350690 pos;
    s32 life;
    s32 spin_speed;
    s32 spin;
    s32 color;
    s32 end_color;
    s32 red;
    s32 green;
    s32 blue;
    u8 *spark;
    f32 size;
    s32 t;

    vars = moby->x68;
    if (vidcomic_explosion_frames >= vars->explosion_frames_left) {
        if (vidcomic_explosion_frames - vidcomic_explosion_burst_frames < vars->explosion_frames_left) {
            particle_emitter_update(vidcomic_explosion_emitter, moby);
        }
        if (vidcomic_explosion_frames >= vars->explosion_frames_left) {
            if (vidcomic_explosion_frames - vidcomic_explosion_spark_frames < vars->explosion_frames_left) {
                vars->spark_accumulator += vidcomic_explosion_spark_rate;
                while (1.0f < vars->spark_accumulator) {
                    {
                        u8 *tb = crawler_particle_texture_table;
                        vars->spark_accumulator -= 1.0f;
                        pos = moby->x10;
                        vec_jitter_disc_xz(&pos, vidcomic_explosion_spark_jitter);
                        life = rand_int(vidcomic_explosion_spark_life_min, vidcomic_explosion_spark_life_max);
                        spin_speed = rand_int(vidcomic_explosion_spark_spin_min, vidcomic_explosion_spark_spin_max);
                        spin = rand_int(0, 1) ? spin_speed * -1 : spin_speed;
                        color = colour_lerp(vidcomic_explosion_spark_color_a, vidcomic_explosion_spark_color_b, rand_range(0.0f, 1.0f));
                        red = (color >> 8) & 0xFF;
                        green = (color >> 16) & 0xFF;
                        blue = color & 0xFF;
                        red = red * 2 > 0x80 ? 0x80 : red * 2;
                        green = green * 2 > 0x80 ? 0x80 : green * 2;
                        blue = blue * 2 > 0x80 ? 0x80 : blue * 2;
                        end_color = (green << 16) | (red << 8) | blue;
                        size = rand_range(vidcomic_explosion_spark_size_min, vidcomic_explosion_spark_size_max);
                        spark = particle_spawn_spinning_sprite(&pos, zero_vector, life, spin, color, end_color, size, size * vidcomic_explosion_spark_end_scale, 0.0f, 0);
                        if (spark != 0) {
                            spark[2] = (*(u8 **)(tb + 0x1D4))[vidcomic_explosion_spark_texture];
                            spark[3] = vidcomic_explosion_spark_blend;
                        }
                    }
                }
            }
            t = vidcomic_explosion_frames;
            if (t >= vars->explosion_frames_left && t - vidcomic_explosion_light_frames < vars->explosion_frames_left) {
                size = cycle_phase_curve(1, 0, 5, (f32)(vars->explosion_frames_left - t + vidcomic_explosion_light_frames), (f32)(vidcomic_explosion_light_frames + 1), 1.0f);
                size = lerp(0.0f, vidcomic_explosion_light_size, 1.0f - size);
                vidcomic_light_update(&moby->x10, &vars->light_id, vidcomic_explosion_light_color, size, 0.0f);
                return;
            }
        }
    }
    light_release(&vars->light_id);
}
/* localdecomp:end func_L30_00350690 */
