#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d66b0.h"

typedef int u128_t __attribute__((mode(TI)));
typedef struct V_003A8330 {
    f32 x, z, y, w;
} __attribute__((aligned(16))) V_003A8330;

/* localdecomp:start func_L08_003A9B08 */
#include "vu0.h"

typedef struct V_003A9B08 {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_003A9B08;

typedef struct ThrownExplosiveUpdateMoby {
    u8 pad0[0x10];
    u128_t pos;
    u8 state;
    u8 pad21[0x68 - 0x21];
    f32 *vars;
    u8 pad6C[0xF0 - 0x6C];
    f32 rot0;
    f32 rot1;
} ThrownExplosiveUpdateMoby;

extern void thrown_explosive_move(ThrownExplosiveUpdateMoby *);
extern void thrown_explosive_tint(ThrownExplosiveUpdateMoby *);
extern f32 angle_add(f32, f32);
extern void vec_scale(void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern f32 rand_angle(void);
extern u8 *particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern u8 zero_vector[8];
extern u8 *D_L08_0021ECBC[];
extern s32 rand_below(s32);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern void func_L01_004739D8(void *, void *, s32, s32, s16, u8, f32);
extern void ball_damage_pushed(void *, void *, s32, s32, s32, s32, f32, f32, f32);
extern void vec_jitter(void *, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 colour_lerp(s32, s32, f32);
extern u8 *particle_spawn_three_phase(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern void moby_remove(void *);

extern f32 thrown_explosive_blast_radius;
__asm__(".extern D_L08_001DE2AC, 4");
extern s32 thrown_explosive_burst_streak_count;
__asm__(".extern D_L08_001DE2B4, 4");
extern s32 thrown_explosive_burst_particles_per_streak;
__asm__(".extern D_L08_001DE2B8, 4");
extern f32 thrown_explosive_burst_position_jitter;
__asm__(".extern D_L08_001DE2BC, 4");
extern f32 thrown_explosive_particle_position_jitter;
__asm__(".extern D_L08_001DE2C0, 4");
extern f32 thrown_explosive_particle_velocity_jitter;
__asm__(".extern D_L08_001DE2C4, 4");
extern f32 thrown_explosive_burst_speed_min;
__asm__(".extern D_L08_001DE2C8, 4");
extern f32 thrown_explosive_burst_speed_max;
__asm__(".extern D_L08_001DE2CC, 4");
extern f32 thrown_explosive_burst_rise_min;
__asm__(".extern D_L08_001DE2D0, 4");
extern f32 thrown_explosive_burst_rise_max;
__asm__(".extern D_L08_001DE2D4, 4");
extern f32 thrown_explosive_burst_gravity;
__asm__(".extern D_L08_001DE2D8, 4");
extern f32 thrown_explosive_particle_start_size;
__asm__(".extern D_L08_001DE2DC, 4");
extern f32 thrown_explosive_particle_end_size;
__asm__(".extern D_L08_001DE2E0, 4");
extern s32 thrown_explosive_start_color_from;
__asm__(".extern D_L08_001DE2E4, 4");
extern s32 thrown_explosive_end_color_from;
__asm__(".extern D_L08_001DE2E8, 4");
extern s32 thrown_explosive_start_color_to;
__asm__(".extern D_L08_001DE2EC, 4");
extern s32 thrown_explosive_end_color_to;
__asm__(".extern D_L08_001DE2F0, 4");
extern s32 thrown_explosive_particle_fade_in_ticks;
__asm__(".extern D_L08_001DE2F4, 4");
extern s32 thrown_explosive_particle_blend_ticks;
__asm__(".extern D_L08_001DE2F8, 4");
extern s32 thrown_explosive_particle_fade_out_min;
__asm__(".extern D_L08_001DE2FC, 4");
extern s32 thrown_explosive_particle_fade_out_max;
__asm__(".extern D_L08_001DE300, 4");
extern f32 D_L08_001DE304;
__asm__(".extern D_L08_001DE304, 4");

/* Update of a thrown explosive: in state 0 it flies, tumbles, changes color and trails embers;
   in state 1 it damages everything nearby, bursts into particles and removes itself. */
void thrown_explosive_update(ThrownExplosiveUpdateMoby *moby) {
    V_003A9B08 pos;
    V_003A9B08 vel;
    V_003A9B08 end;
    f32 *pvars = moby->vars;
    s32 i, j, start_color, end_color;

    switch (moby->state) {
    case 0: {
        u8 *particle;
        f32 burst_speed;

        thrown_explosive_move(moby);
        moby->rot0 = angle_add(moby->rot0, 0.25132743f);
        moby->rot1 = angle_add(moby->rot1, 0.2967059910297394f);
        thrown_explosive_tint(moby);
        vec_scale(&pos, pvars, -0.75f);
        particle = particle_spawn_ember(&moby->pos, zero_vector, 5, 0x2F, 0xFF90, (s32)rand_angle(), 157500.0f, -1000.0f, 0.95f, 0.0f, 0.0f);
        if (particle != 0) {
            particle[2] = D_L08_0021ECBC[0][0];
        }
        particle = particle_spawn_ember(&moby->pos, zero_vector, 5, 0x2F, 0x10A182, (s32)rand_angle(), 126000.0078125f, -1000.0f, 0.95f, 0.0f, 0.0f);
        if (particle != 0) {
            particle[2] = D_L08_0021ECBC[0][0];
        }
        if (rand_below(3) == 0) {
            vu0_q q;
            __asm__("vmr32.xyzw %0, $vf0" : "=j"(q));
            __asm__("sqc2 %1, %0" : "=m"(vel) : "j"(q));
            vec_set_length(&vel, &vel, -rand_range(0.1f, 0.2f));
            burst_speed = rand_range(0.75f, 0.8f) * 210000.0f;
            func_L01_004739D8(&moby->pos, &vel, 0x6412A182, 0x12A178, (rand_int(120, 240) * 5 + 2) / 6, 0, burst_speed);
        }
        break;
    }
    case 1: {
        u8 *particle;
        f32 burst_yaw, burst_speed, burst_rise, r, back_speed;

        if (pvars[8] > 0.0f) {
            ball_damage_pushed(moby, &moby->pos, 1, 0, 1, 0, thrown_explosive_blast_radius, pvars[8], 1.0f);
        }
        for (i = 0; i < thrown_explosive_burst_streak_count; i++) {
            *(u128_t *)&pos = moby->pos;
            vec_jitter(&pos, thrown_explosive_burst_position_jitter);
            burst_yaw = rand_angle();
            burst_speed = rand_range(thrown_explosive_burst_speed_min, thrown_explosive_burst_speed_max);
            burst_rise = rand_range(thrown_explosive_burst_rise_min, thrown_explosive_burst_rise_max);
            burst_speed *= 0.020000001415610313f;
            back_speed = rand_range(0.0f, D_L08_001DE304) * 0.020000001415610313f;
            vec_scale(&vel, zero_vector, back_speed);
            vel.x += fast_cos(burst_yaw) * burst_speed;
            vel.y += fast_sin(burst_yaw) * burst_speed;
            vel.z += burst_rise * 0.020000001415610313f;
            end = vel;
            end.z -= thrown_explosive_burst_gravity * 0.0004000000189989805f * (f32)((thrown_explosive_particle_blend_ticks * 5 + 2) / 6);
            for (j = 0; j < thrown_explosive_burst_particles_per_streak; j++) {
                r = rand_range(0.5f, 1.5f);
                vel.w = r * thrown_explosive_particle_start_size;
                end.w = r * thrown_explosive_particle_end_size;
                vec_jitter(&pos, thrown_explosive_particle_position_jitter);
                vec_jitter(&end, thrown_explosive_particle_velocity_jitter * 0.020000001415610313f);
                start_color = colour_lerp(thrown_explosive_start_color_from, thrown_explosive_start_color_to, rand_range(0.0f, 1.0f));
                end_color = colour_lerp(thrown_explosive_end_color_from, thrown_explosive_end_color_to, rand_range(0.0f, 1.0f));
                particle = particle_spawn_three_phase(&pos, &vel, &end, start_color, end_color, (thrown_explosive_particle_fade_in_ticks * 5 + 2) / 6, (thrown_explosive_particle_blend_ticks * 5 + 2) / 6,
                                      (s32)((rand_range((f32)thrown_explosive_particle_fade_out_min, (f32)thrown_explosive_particle_fade_out_max) * 5 + 2) / 6), -1);
                if (particle != 0 && rand_below(2) != 0) {
                    particle[3] = 0x48;
                }
            }
        }
        moby_remove(moby);
        break;
    }
    }
}
/* localdecomp:end func_L08_003A9B08 */
