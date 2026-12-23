#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L08_0039C930 */
#include "vu0.h"
extern s32 rand_below(s32);
extern f32 rand_angle(void);
extern f32 rand_range(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void particle_spawn_gas_cloud(f32, f32, void *, s32, s32, s32);

/* While visible, randomly leaves small and larger gas cloud puffs at the moby's position. */
void splitter_large_trail(u8 *moby)
{
    vu0_v4 position;
    f32 mid = 1.0f;

    if (*(u8 *)(moby + 0x31) != 0) {
        if (rand_below(0xE) == 0) {
            f32 ang, r, a, b;
            s32 n;

            ang = rand_angle();
            r = rand_range(0.0f, 0.1f);
            a = rand_range(0.0f, mid);
            b = rand_range(mid, 2.0f);
            n = rand_range(180.0f, 240.0f);
            position.x = fast_cos(ang) * r;
            position.y = fast_sin(ang) * r;
            position.z = 0.0f;
            vec_add_ba(&position, &position, moby + 0x10);
            particle_spawn_gas_cloud(a, b, &position, 0x40005840, 0x5840, (n * 5 + 2) / 6);
        }
        if (rand_below(4) == 0) {
            f32 ang, r, a, b;
            s32 n;

            ang = rand_angle();
            r = rand_range(0.0f, 0.1f);
            a = rand_range(0.0f, 3.5f);
            b = rand_range(3.5f, 4.5f);
            n = rand_range(180.0f, 240.0f);
            position.x = fast_cos(ang) * r;
            position.y = fast_sin(ang) * r;
            position.z = 0.0f;
            vec_add_ba(&position, &position, moby + 0x10);
            particle_spawn_gas_cloud(a, b, &position, 0x30005840, 0x7040, (n * 5 + 2) / 6);
        }
    }
}
/* localdecomp:end func_L08_0039C930 */

/* localdecomp:start func_L08_0039CB60 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_0039CB60;

extern s32 splitter_large_burst_spray_count __attribute__((section(".sdata")));
__asm__(".extern D_L08_001DDFF0, 4");
extern s32 splitter_large_burst_spray_blend_frames __attribute__((section(".sdata")));
__asm__(".extern D_L08_001DDFF4, 4");
extern s32 splitter_large_burst_spray_fade_out_frames __attribute__((section(".sdata")));
__asm__(".extern D_L08_001DDFF8, 4");
extern f32 splitter_large_burst_spray_gravity __attribute__((section(".sdata")));
__asm__(".extern D_L08_001DDFFC, 4");
extern f32 splitter_large_burst_spray_side_speed_max __attribute__((section(".sdata")));
__asm__(".extern D_L08_001DE000, 4");
extern f32 splitter_large_burst_spray_up_speed_min __attribute__((section(".sdata")));
__asm__(".extern D_L08_001DE004, 4");
extern f32 splitter_large_burst_spray_up_speed_max __attribute__((section(".sdata")));
__asm__(".extern D_L08_001DE008, 4");
extern f32 splitter_large_burst_spray_position_jitter __attribute__((section(".sdata")));
__asm__(".extern D_L08_001DE00C, 4");
extern s32 splitter_large_burst_spray_particle_count __attribute__((section(".sdata")));
__asm__(".extern D_L08_001DE010, 4");
extern f32 splitter_large_burst_spray_particle_position_jitter __attribute__((section(".sdata")));
__asm__(".extern D_L08_001DE014, 4");
extern f32 splitter_large_burst_spray_end_velocity_jitter __attribute__((section(".sdata")));
__asm__(".extern D_L08_001DE018, 4");
extern f32 splitter_large_burst_spray_side_speed_min __attribute__((section(".sdata")));
__asm__(".extern D_L08_001DE01C, 4");
extern f32 splitter_large_burst_spray_start_size __attribute__((section(".sdata")));
__asm__(".extern D_L08_001DE020, 4");
extern f32 splitter_large_burst_spray_end_size __attribute__((section(".sdata")));
__asm__(".extern D_L08_001DE024, 4");
extern s32 splitter_large_burst_spray_start_color_a __attribute__((section(".sdata")));
__asm__(".extern D_L08_001DE028, 4");
extern s32 splitter_large_burst_spray_end_color_a __attribute__((section(".sdata")));
__asm__(".extern D_L08_001DE02C, 4");
extern s32 splitter_large_burst_spray_start_color_b __attribute__((section(".sdata")));
__asm__(".extern D_L08_001DE030, 4");
extern s32 splitter_large_burst_spray_end_color_b __attribute__((section(".sdata")));
__asm__(".extern D_L08_001DE034, 4");
extern s32 splitter_large_burst_spray_fade_in_frames __attribute__((section(".sdata")));
__asm__(".extern D_L08_001DE038, 4");
extern s32 splitter_large_burst_splash_count __attribute__((section(".sdata")));
__asm__(".extern D_L08_001DE03C, 4");
extern f32 splitter_large_burst_splash_spawn_offset __attribute__((section(".sdata")));
__asm__(".extern D_L08_001DE040, 4");
extern s32 splitter_large_burst_splash_start_color __attribute__((section(".sdata")));
__asm__(".extern D_L08_001DE044, 4");
extern s32 splitter_large_burst_splash_end_color __attribute__((section(".sdata")));
__asm__(".extern D_L08_001DE048, 4");
extern f32 splitter_large_burst_splash_speed_min __attribute__((section(".sdata")));
__asm__(".extern D_L08_001DE04C, 4");
extern f32 splitter_large_burst_splash_speed_max __attribute__((section(".sdata")));
__asm__(".extern D_L08_001DE050, 4");
extern f32 splitter_large_burst_splash_size_min __attribute__((section(".sdata")));
__asm__(".extern D_L08_001DE054, 4");
extern f32 splitter_large_burst_splash_size_max __attribute__((section(".sdata")));
__asm__(".extern D_L08_001DE058, 4");
extern f32 splitter_large_burst_splash_position_jitter __attribute__((section(".sdata")));
__asm__(".extern D_L08_001DE05C, 4");
extern f32 splitter_large_burst_splash_velocity_jitter __attribute__((section(".sdata")));
__asm__(".extern D_L08_001DE060, 4");
extern f32 rand_range(f32, f32);
extern void vec_set_length(void *, void *, f32);
extern void vec_jitter(void *, f32);
extern s32 rand_int(s32, s32);
extern void func_L01_004739D8(void *, void *, s32, s32, s16, u8, f32);
extern f32 rand_angle(void);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 colour_lerp(s32, s32, f32);
extern s32 particle_spawn_three_phase(void *, void *, void *, s32, s32, s32, s32, s32, s32);

/* Death burst of the large splitting enemy: splash particles sent along its up axis, then sprays
   of three-phase particles that fall, all tuned by a block of level globals. */
void splitter_large_burst(u8 *moby) {
    V_0039CB60 up;
    V_0039CB60 position;
    V_0039CB60 velocity;
    V_0039CB60 end_velocity;
    s32 i;
    s32 j;
    s32 k;

    up = *(V_0039CB60 *)(moby + 0xE0);
    for (i = 0; i < splitter_large_burst_splash_count; i++) {
        f32 s;
        vec_set_length(&position, &up, rand_range(splitter_large_burst_splash_speed_min, splitter_large_burst_splash_speed_max) * 0.020000001f);
        vec_jitter(&position, splitter_large_burst_splash_velocity_jitter * 0.020000001f);
        vec_set_length(&velocity, &up, splitter_large_burst_splash_spawn_offset);
        vec_add_ab(&velocity, &velocity, moby + 0x10);
        vec_jitter(&velocity, splitter_large_burst_splash_position_jitter);
        s = rand_range(splitter_large_burst_splash_size_min, splitter_large_burst_splash_size_max) * 210000.0f;
        func_L01_004739D8(&velocity, &position, splitter_large_burst_splash_start_color, splitter_large_burst_splash_end_color, (rand_int(0x78, 0xF0) * 5 + 2) / 6, 0, s);
    }
    for (j = 0; j < splitter_large_burst_spray_count; j++) {
        f32 ang;
        f32 r;
        f32 z;
        f32 n;
        position = *(V_0039CB60 *)(moby + 0x10);
        vec_jitter(&position, splitter_large_burst_spray_position_jitter);
        position.z += 1.3f;
        ang = rand_angle();
        r = rand_range(splitter_large_burst_spray_side_speed_min, splitter_large_burst_spray_side_speed_max);
        z = rand_range(splitter_large_burst_spray_up_speed_min, splitter_large_burst_spray_up_speed_max);
        qzero(&velocity);
        velocity.x += fast_cos(ang) * (r * 0.020000001f);
        velocity.y += fast_sin(ang) * (r * 0.020000001f);
        velocity.z += z * 0.020000001f;
        end_velocity = velocity;
        end_velocity.z -= rand_range(splitter_large_burst_spray_gravity * 0.7f, splitter_large_burst_spray_gravity * 1.3f) * 0.00040000002f * (f32)((splitter_large_burst_spray_blend_frames * 5 + 2) / 6);
        for (k = 0; k < splitter_large_burst_spray_particle_count; k++) {
            s32 c1;
            s32 c2;
            f32 f;
            f = rand_range(0.5f, 1.5f);
            velocity.w = f * splitter_large_burst_spray_start_size;
            end_velocity.w = f * splitter_large_burst_spray_end_size;
            vec_jitter(&position, splitter_large_burst_spray_particle_position_jitter);
            vec_jitter(&end_velocity, splitter_large_burst_spray_end_velocity_jitter * 0.020000001f);
            c1 = colour_lerp(splitter_large_burst_spray_start_color_a, splitter_large_burst_spray_start_color_b, rand_range(0.0f, 1.0f));
            c2 = colour_lerp(splitter_large_burst_spray_end_color_a, splitter_large_burst_spray_end_color_b, rand_range(0.0f, 1.0f));
            n = (f32)splitter_large_burst_spray_fade_out_frames;
            particle_spawn_three_phase(&position, &velocity, &end_velocity, c1, c2, (splitter_large_burst_spray_fade_in_frames * 5 + 2) / 6, (splitter_large_burst_spray_blend_frames * 5 + 2) / 6,
                (rand_range(n * 0.5f, n * 2.5f) * 5.0f + 2.0f) / 6.0f, -1);
        }
    }
}
/* localdecomp:end func_L08_0039CB60 */

/* localdecomp:start func_L08_0039CF78 */
#include "vu0.h"
extern f32 rand_angle(void);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void particle_spawn_gas_cloud(f32, f32, void *, s32, s32, s32);

/* Spawns one gas cloud puff at a random point within 1 unit of the moby; used every frame while
   it dies. */
void splitter_large_death_puff(u8 *moby) {
    f32 position[4];
    f32 angle;
    f32 radius;
    f32 start_size;
    f32 end_size;
    s32 lifetime;
    angle = rand_angle();
    radius = rand_range(0.0f, 1.0f);
    start_size = rand_range(0.0f, 1.5f);
    end_size = rand_range(1.5f, 7.0f);
    lifetime = rand_int(0x8C, 0xE6);
    position[0] = fast_cos(angle) * radius;
    position[1] = fast_sin(angle) * radius;
    position[2] = 0.0f;
    vec_add_ba(position, position, moby + 0x10);
    position[2] = position[2] + 0.025f;
    particle_spawn_gas_cloud(start_size, end_size, position, 0x38007040, 0x4040, lifetime);
}
/* localdecomp:end func_L08_0039CF78 */
