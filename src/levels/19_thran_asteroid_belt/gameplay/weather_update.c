#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_19.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L19_00307548 */
typedef int Q_00307548 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00307548;
typedef struct {
    u8 pad000[0x140];
    V_00307548 pos;
    u8 pad150[4];
    f32 pitch;
    f32 yaw;
} WeatherCameraView;
typedef struct { Q_00307548 vec; } Wind_00307548;
typedef struct { f32 x; f32 y; } WeatherDrift;
extern s32 level_current;
extern s32 D_L19_001F2380[];
extern s32 D_L19_001D6C40; __asm__(".extern D_L19_001D6C40, 4");
extern f32 rain_min_fall_speed; __asm__(".extern D_L19_001DC528, 4");
extern f32 weather_spawn_height; __asm__(".extern D_L19_001DC52C, 4");
extern f32 weather_spawn_radius; __asm__(".extern D_L19_001DC530, 4");
extern s32 weather_far_particle_kind; __asm__(".extern D_L19_001DC540, 4");
extern f32 weather_floor_depth; __asm__(".extern D_L19_001DC544, 4");
extern f32 weather_min_fall_speed_override; __asm__(".extern D_L19_001DC53C, 4");
extern f32 D_L19_001DC548; __asm__(".extern D_L19_001DC548, 4");
extern f32 D_L19_001DC54C; __asm__(".extern D_L19_001DC54C, 4");
extern f32 weather_thinning_weight; __asm__(".extern D_L19_001DC550, 4");
extern f32 weather_floor_z; __asm__(".extern D_L19_001DF9B0, 4");
extern s32 weather_gust_count; __asm__(".extern D_L19_001E0E14, 4");
extern WeatherDrift weather_drift; __asm__(".extern D_L19_001E0E00, 16");
extern f32 weather_gust_time_left;
extern f32 D_L19_001DF24C;
extern f32 D_L19_001DF250;
extern Wind_00307548 weather_camera_motion __attribute__((section(".sdata")));
extern WeatherCameraView game_camera;
extern void weather_pick_gust(s32 mode);
extern f32 weather_ground_height(V_00307548 *p);
extern f32 rand_range(f32, f32);
extern f32 vec_length_xy(void *);

/* Reduces a particle count in proportion to the larger of the two fractions, weighted by
   `weather_thinning_weight`. */
static inline s32 ScaleCount_00307548(s32 count, f32 fraction_a, f32 fraction_b)
{
    return (f32)count * (1.0f - (fraction_a > fraction_b ? fraction_a : fraction_b) * weather_thinning_weight);
}

/* Per-frame update of the falling-particle weather around the camera: spawns drops in front of
   it and close to it, carried by the current drift and slower farther out, skipping those inside
   a shelter cuboid, and on most levels adds two further sets of particles. */
void weather_update(u8 *moby)
{
    extern s32 level_chunk_is_current_at(void *);
    extern s32 timer_tick_seconds(void *);
    extern void vec_add_dir_from_angles(void *, void *, f32, f32, f32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern s32 point_in_cuboid(void *, s32, s32);
    extern void particle_spawn_rain_streak(void *, s32, f32, void *);
    extern void particle_spawn_snowflake(void *, s32, void *, f32);
    extern void rain_drop_spawn(void *);
    V_00307548 pos;
    V_00307548 camera_motion;
    V_00307548 center;
    V_00307548 dist;
    V_00307548 vel;
    u8 *pvars;
    s32 style;
    s32 extra_particles;
    s32 count;
    s32 n;
    s32 particle_kind;
    f32 slowing, fall_speed, min_fall_speed, jitter;
    f32 a, b, distance, base_count, speed, ground_z, floor_z;

    if (level_chunk_is_current_at(moby + 0x10) == 0) {
        return;
    }
    D_L19_001D6C40 = D_L19_001F2380[0];
    switch (level_current) {
    case 0xC:
    case 0x13:
    case 0x200:
        style = 1;
        break;
    default:
        style = 0;
        break;
    }
    switch (style) {
    case 1:
        slowing = 0.2f;
        fall_speed = 5.0f;
        min_fall_speed = 0.5f;
        jitter = 0.020000001f;
        extra_particles = 0;
        break;
    case 0:
    default:
        slowing = 0.15f;
        extra_particles = 1;
        fall_speed = 18.0f;
        min_fall_speed = rain_min_fall_speed;
        jitter = 0.040000003f;
        break;
    }
    if (0.0f <= weather_min_fall_speed_override) {
        min_fall_speed = weather_min_fall_speed_override;
    }
    pvars = *(u8 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 0:
        moby[0x20] = 2;
        moby[0x30] = 0xFF;
        weather_pick_gust(style);
        break;
    case 2:
        if (timer_tick_seconds(&weather_gust_time_left) != 0) {
            weather_pick_gust(style);
        }
        a = D_L19_001DF250 - D_L19_001DC548;
        b = D_L19_001DF24C - D_L19_001DC54C;
        vec_sub_ba(&camera_motion, &game_camera.pos, pvars + 0x30);
        weather_camera_motion.vec = *(Q_00307548 *)&camera_motion;
        count = weather_gust_count;
        if (a < 0.0f) {
            a = 0.0f;
        }
        if (b < 0.0f) {
            b = 0.0f;
        }
        a /= 1.0f - D_L19_001DC548;
        b /= 1.0f - D_L19_001DC54C;
        count = ScaleCount_00307548(count, a, b);
        base_count = (f32)count;
        center = *(V_00307548 *)((u8 *)&game_camera + 0x140);
        vec_add_dir_from_angles(&center, &center, 16.0f, game_camera.yaw, game_camera.pitch);
        center.z = game_camera.pos.z + weather_spawn_height;
        for (n = 0; n < count; n++) {
            pos = center;
            pos.x += fast_cos(rand_range(0.0f, 6.2831855f)) * rand_range(0.0f, weather_spawn_radius);
            pos.y += fast_sin(rand_range(0.0f, 6.2831855f)) * rand_range(0.0f, weather_spawn_radius);
            vec_sub_ab(&vel, &pos, &game_camera.pos);
            dist = vel;
            distance = vec_length_xy(&dist);
            if (distance <= 8.0f) {
                vel.x = weather_drift.x + rand_range(-jitter, jitter);
                vel.y = weather_drift.y + rand_range(-jitter, jitter);
                vel.z = -(fall_speed * 0.020000001f);
                vel.w = 0.0f;
            } else {
                speed = (distance - 8.0f) * slowing;
                speed = fall_speed - speed;
                if (speed < min_fall_speed) {
                    speed = min_fall_speed;
                }
                vel.x = weather_drift.x + rand_range(-jitter, jitter);
                vel.y = weather_drift.y + rand_range(-jitter, jitter);
                vel.z = -(speed * 0.020000001f);
                vel.w = 0.0f;
            }
            if (point_in_cuboid(&pos, *(s32 *)(pvars + 0x48), 0) != 0) {
                continue;
            }
            weather_floor_z = game_camera.pos.z - weather_floor_depth;
            ground_z = weather_ground_height(&pos);
            if (ground_z < game_camera.pos.z + weather_spawn_height) {
                if (ground_z < weather_floor_z) {
                    floor_z = weather_floor_z;
                } else {
                    floor_z = ground_z;
                }
                particle_kind = 0;
                if (8.0f < distance) {
                    particle_kind = weather_far_particle_kind;
                }
                if (style == 0) {
                    particle_spawn_rain_streak(&pos, particle_kind, floor_z, &vel);
                }
                if (style == 1) {
                    particle_spawn_snowflake(&pos, particle_kind, &vel, floor_z);
                }
            }
        }
        center = *(V_00307548 *)((u8 *)&game_camera + 0x140);
        count = (s32)(base_count * 1.4f);
        center.z = game_camera.pos.z + weather_spawn_height;
        for (n = 0; n < count; n++) {
            dist.x = weather_drift.x + rand_range(-jitter, jitter);
            dist.y = weather_drift.y + rand_range(-jitter, jitter);
            dist.z = -(fall_speed * 0.020000001f);
            dist.w = 0.0f;
            pos = center;
            pos.x += fast_cos(rand_range(0.0f, 6.2831855f)) * rand_range(0.0f, 8.0f);
            pos.y += fast_sin(rand_range(0.0f, 6.2831855f)) * rand_range(0.0f, 8.0f);
            if (point_in_cuboid(&pos, *(s32 *)(pvars + 0x48), 0) != 0) {
                continue;
            }
            weather_floor_z = game_camera.pos.z - weather_floor_depth;
            ground_z = weather_ground_height(&pos);
            if (ground_z < game_camera.pos.z + weather_spawn_height) {
                if (ground_z < weather_floor_z) {
                    floor_z = weather_floor_z;
                } else {
                    floor_z = ground_z;
                }
                if (style == 0) {
                    particle_spawn_rain_streak(&pos, 0, floor_z, &dist);
                }
                if (style == 1) {
                    particle_spawn_snowflake(&pos, 0, &dist, floor_z);
                }
            }
        }
        if (extra_particles) {
            center = *(V_00307548 *)((u8 *)&game_camera + 0x140);
            vec_add_dir_from_angles(&center, &center, 30.0f, game_camera.yaw, game_camera.pitch);
            center.z = game_camera.pos.z + weather_spawn_height;
            for (n = 0; n < count; n++) {
                pos = center;
                pos.x += fast_cos(rand_range(0.0f, 6.2831855f)) * rand_range(0.0f, 30.0f);
                pos.y += fast_sin(rand_range(0.0f, 6.2831855f)) * rand_range(0.0f, 30.0f);
                rain_drop_spawn(&pos);
            }
            center = *(V_00307548 *)((u8 *)&game_camera + 0x140);
            vec_add_dir_from_angles(&center, &center, 4.0f, game_camera.yaw, game_camera.pitch);
            center.z = game_camera.pos.z + weather_spawn_height;
            for (n = 0; n < count; n++) {
                pos = center;
                pos.x += fast_cos(rand_range(0.0f, 6.2831855f)) * rand_range(0.0f, 8.0f);
                pos.y += fast_sin(rand_range(0.0f, 6.2831855f)) * rand_range(0.0f, 8.0f);
                rain_drop_spawn(&pos);
            }
        }
        break;
    }
    *(V_00307548 *)(pvars + 0x30) = *(V_00307548 *)((u8 *)&game_camera + 0x140);
}
/* localdecomp:end func_L19_00307548 */
