#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L08_003A0F48 */
#include "vu0.h"
extern s32 rand_below(s32);
extern f32 rand_angle(void);
extern f32 rand_range(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void particle_spawn_gas_cloud(f32, f32, void *, s32, s32, s32);

/* While visible, randomly leaves small and larger gas cloud puffs at the moby's position, at
   half the large enemy's size. */
void splitter_small_trail(u8 *moby) {
    vu0_v4 position;
    f32 angle;
    f32 radius;
    f32 start_size;
    f32 end_size;
    s32 lifetime;
    f32 half;

    if (moby[0x31] == 0) {
        return;
    }
    half = 0.5f;
    if (rand_below(14) == 0) {
        angle = rand_angle();
        radius = rand_range(0.0f, 0.1f);
        start_size = rand_range(0.0f, 1.0f) * half;
        end_size = rand_range(1.0f, 2.0f) * half;
        lifetime = rand_range(180.0f, 240.0f);
        position.x = fast_cos(angle) * radius;
        position.y = fast_sin(angle) * radius;
        position.z = 0.0f;
        vec_add_ba(&position, &position, moby + 0x10);
        particle_spawn_gas_cloud(start_size, end_size, &position, 0x40005840, 0x5840, (lifetime * 5 + 2) / 6);
    }
    if (rand_below(4) == 0) {
        angle = rand_angle();
        radius = rand_range(0.0f, 0.1f);
        start_size = rand_range(0.0f, 3.5f) * half;
        end_size = rand_range(3.5f, 4.5f) * half;
        lifetime = rand_range(180.0f, 240.0f);
        position.x = fast_cos(angle) * radius;
        position.y = fast_sin(angle) * radius;
        position.z = 0.0f;
        vec_add_ba(&position, &position, moby + 0x10);
        particle_spawn_gas_cloud(start_size, end_size, &position, 0x30005840, 0x7040, (lifetime * 5 + 2) / 6);
    }
}
/* localdecomp:end func_L08_003A0F48 */

/* localdecomp:start func_L08_003A1188 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003A1188;

extern s32 splitter_small_burst_spray_count;
__asm__(".extern D_L08_001DE170, 4");
extern s32 splitter_small_burst_blend_frames;
__asm__(".extern D_L08_001DE174, 4");
extern s32 splitter_small_burst_fade_out_frames;
__asm__(".extern D_L08_001DE178, 4");
extern f32 splitter_small_burst_gravity;
__asm__(".extern D_L08_001DE17C, 4");
extern f32 splitter_small_burst_side_speed_max;
__asm__(".extern D_L08_001DE180, 4");
extern f32 splitter_small_burst_up_speed_min;
__asm__(".extern D_L08_001DE184, 4");
extern f32 splitter_small_burst_up_speed_max;
__asm__(".extern D_L08_001DE188, 4");
extern f32 splitter_small_burst_spray_origin_jitter;
__asm__(".extern D_L08_001DE18C, 4");
extern s32 splitter_small_burst_particles_per_spray;
__asm__(".extern D_L08_001DE190, 4");
extern f32 splitter_small_burst_particle_jitter;
__asm__(".extern D_L08_001DE194, 4");
extern f32 splitter_small_burst_end_velocity_jitter;
__asm__(".extern D_L08_001DE198, 4");
extern f32 splitter_small_burst_side_speed_min;
__asm__(".extern D_L08_001DE19C, 4");
extern f32 splitter_small_burst_start_size;
__asm__(".extern D_L08_001DE1A0, 4");
extern f32 splitter_small_burst_end_size;
__asm__(".extern D_L08_001DE1A4, 4");
extern s32 splitter_small_burst_start_colour_a;
__asm__(".extern D_L08_001DE1A8, 4");
extern s32 splitter_small_burst_end_colour_a;
__asm__(".extern D_L08_001DE1AC, 4");
extern s32 splitter_small_burst_start_colour_b;
__asm__(".extern D_L08_001DE1B0, 4");
extern s32 splitter_small_burst_end_colour_b;
__asm__(".extern D_L08_001DE1B4, 4");
extern s32 splitter_small_burst_fade_in_frames;
__asm__(".extern D_L08_001DE1B8, 4");
extern s32 splitter_small_burst_splash_count;
__asm__(".extern D_L08_001DE1BC, 4");
extern f32 splitter_small_burst_splash_height;
__asm__(".extern D_L08_001DE1C0, 4");
extern s32 splitter_small_burst_splash_start_colour;
__asm__(".extern D_L08_001DE1C4, 4");
extern s32 splitter_small_burst_splash_end_colour;
__asm__(".extern D_L08_001DE1C8, 4");
extern f32 splitter_small_burst_splash_speed_min;
__asm__(".extern D_L08_001DE1CC, 4");
extern f32 splitter_small_burst_splash_speed_max;
__asm__(".extern D_L08_001DE1D0, 4");
extern f32 splitter_small_burst_splash_size_min;
__asm__(".extern D_L08_001DE1D4, 4");
extern f32 splitter_small_burst_splash_size_max;
__asm__(".extern D_L08_001DE1D8, 4");
extern f32 splitter_small_burst_splash_origin_jitter;
__asm__(".extern D_L08_001DE1DC, 4");
extern f32 splitter_small_burst_splash_velocity_jitter;
__asm__(".extern D_L08_001DE1E0, 4");

extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern s32 rand_int(s32, s32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void vec_set_length(void *, void *, f32);
extern void vec_jitter(void *, f32);
extern s32 colour_lerp(s32, s32, f32);
extern void func_L01_004739D8(void *, void *, s32, s32, s16, u8, f32);
extern s32 particle_spawn_three_phase(void *, void *, void *, s32, s32, s32, s32, s32, s32);

/* Death burst of the small splitting enemy: splash particles sent along its up axis, then sprays
   of three-phase particles that fall. */
void splitter_small_burst(u8 *moby) {
    V4_003A1188 up;
    V4_003A1188 position;
    V4_003A1188 velocity;
    V4_003A1188 end_velocity;
    s32 i, j, k;
    f32 f, ang, r, z, t, g, s;
    s32 c1, c2;

    up = *(V4_003A1188 *)(moby + 0xE0);
    for (i = 0; i < splitter_small_burst_splash_count; i++) {
        vec_set_length(&position, &up, rand_range(splitter_small_burst_splash_speed_min, splitter_small_burst_splash_speed_max) * 0.020000001f);
        vec_jitter(&position, splitter_small_burst_splash_velocity_jitter * 0.020000001f);
        vec_set_length(&velocity, &up, splitter_small_burst_splash_height);
        vec_add_ab(&velocity, &velocity, moby + 0x10);
        vec_jitter(&velocity, splitter_small_burst_splash_origin_jitter);
        f = rand_range(splitter_small_burst_splash_size_min, splitter_small_burst_splash_size_max) * 210000.0f;
        func_L01_004739D8(&velocity, &position, splitter_small_burst_splash_start_colour, splitter_small_burst_splash_end_colour, (rand_int(0x78, 0xF0) * 5 + 2) / 6, 0, f);
    }
    for (j = 0; j < splitter_small_burst_spray_count; j++) {
        position = *(V4_003A1188 *)(moby + 0x10);
        vec_jitter(&position, splitter_small_burst_spray_origin_jitter);
        position.z += 0.5f;
        ang = rand_angle();
        r = rand_range(splitter_small_burst_side_speed_min, splitter_small_burst_side_speed_max);
        z = rand_range(splitter_small_burst_up_speed_min, splitter_small_burst_up_speed_max);
        qzero(&velocity);
        velocity.x += fast_cos(ang) * (r * 0.020000001f);
        velocity.y += fast_sin(ang) * (r * 0.020000001f);
        velocity.z += z * 0.020000001f;
        end_velocity = velocity;
        t = rand_range(splitter_small_burst_gravity * 0.7f, splitter_small_burst_gravity * 1.3f);
        end_velocity.z -= t * 0.00040000002f * (f32)((splitter_small_burst_blend_frames * 5 + 2) / 6);
        for (k = 0; k < splitter_small_burst_particles_per_spray; k++) {
            s = rand_range(0.5f, 1.5f);
            velocity.w = s * splitter_small_burst_start_size;
            end_velocity.w = s * splitter_small_burst_end_size;
            vec_jitter(&position, splitter_small_burst_particle_jitter);
            vec_jitter(&end_velocity, splitter_small_burst_end_velocity_jitter * 0.020000001f);
            c1 = colour_lerp(splitter_small_burst_start_colour_a, splitter_small_burst_start_colour_b, rand_range(0.0f, 1.0f));
            c2 = colour_lerp(splitter_small_burst_end_colour_a, splitter_small_burst_end_colour_b, rand_range(0.0f, 1.0f));
            g = (f32)splitter_small_burst_fade_out_frames;
            g = rand_range(g * 0.5f, g * 2.5f);
            particle_spawn_three_phase(&position, &velocity, &end_velocity, c1, c2, (splitter_small_burst_fade_in_frames * 5 + 2) / 6, (splitter_small_burst_blend_frames * 5 + 2) / 6,
                (s32)((g * 5.0f + 2.0f) / 6.0f), -1);
        }
    }
}
/* localdecomp:end func_L08_003A1188 */

/* localdecomp:start func_L08_003A15A8 */
extern f32 rand_angle(void);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void particle_spawn_gas_cloud(f32, f32, void *, s32, s32, s32);

/* Spawns one gas cloud puff at a random point within 0.5 units of the moby; used every frame
   while it dies. */
void splitter_small_death_puff(u8 *moby) {
    f32 position[4];
    f32 angle;
    f32 radius;
    f32 start_size;
    f32 end_size;
    s32 lifetime;
    angle = rand_angle();
    radius = rand_range(0.0f, 0.5f);
    start_size = rand_range(0.0f, 1.5f);
    end_size = rand_range(1.5f, 4.7f);
    lifetime = rand_int(0x8C, 0xE6);
    position[0] = fast_cos(angle) * radius;
    position[1] = fast_sin(angle) * radius;
    position[2] = 0.0f;
    vec_add_ba(position, position, moby + 0x10);
    position[2] = position[2] + 0.025f;
    particle_spawn_gas_cloud(start_size, end_size, position, 0x38007040, 0x4040, lifetime);
}
/* localdecomp:end func_L08_003A15A8 */
