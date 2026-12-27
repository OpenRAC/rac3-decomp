#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
#include "pvars/thran_asteroid_belt.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
#include "structs/vector.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L19_00307270 */
extern s32 level_current_us;
extern s32 D_L19_001F2380[];
extern s32 D_L19_001D6C40; __asm__(".extern D_L19_001D6C40, 4");
extern f32 rain_min_fall_speed_us; __asm__(".extern D_L19_001DC568, 4");
extern f32 weather_spawn_height_us; __asm__(".extern D_L19_001DC56C, 4");
extern f32 weather_spawn_radius_us; __asm__(".extern D_L19_001DC570, 4");
extern s32 weather_far_particle_kind_us; __asm__(".extern D_L19_001DC580, 4");
extern f32 weather_floor_depth_us; __asm__(".extern D_L19_001DC584, 4");
extern f32 weather_min_fall_speed_override_us; __asm__(".extern D_L19_001DC57C, 4");
extern f32 D_L19_001DC588; __asm__(".extern D_L19_001DC588, 4");
extern f32 D_L19_001DC58C; __asm__(".extern D_L19_001DC58C, 4");
extern f32 weather_thinning_weight_us; __asm__(".extern D_L19_001DC590, 4");
extern f32 weather_floor_z_us; __asm__(".extern D_L19_001DF9B0, 4");
extern s32 weather_gust_count_us; __asm__(".extern D_L19_001E0E14, 4");
extern struct WeatherDrift weather_drift_us; __asm__(".extern D_L19_001E0E00, 16");
extern f32 weather_gust_time_left_us;
extern f32 D_L19_001DF24C;
extern f32 D_L19_001DF250;
extern struct WeatherCameraMotion weather_camera_motion_us __attribute__((section(".sdata")));
extern WeatherCameraView game_camera_thran_us;
extern void weather_pick_gust_us(s32 mode);
extern f32 weather_ground_height(vu0_v4 *p);
extern f32 rand_range_us(f32, f32);
extern f32 vec_length_xy_us(void *);

static inline s32 ScaleCount_00307548(s32 n, f32 x, f32 y)
{
    return (f32)n * (1.0f - (x > y ? x : y) * weather_thinning_weight_us);
}

/* Per-frame update of the falling-particle weather around the camera: spawns drops in front of it
   and close to it, carried by the current drift and slower farther out, skipping those inside a
   shelter cuboid, and on most levels adds two further sets of particles. */
void weather_update_us(struct Moby *self)
{
    extern s32 level_chunk_is_current_at(void *);
    extern s32 timer_tick_seconds(void *);
    extern void vec_add_dir_from_angles(void *, void *, f32, f32, f32);
    extern f32 fast_cos_us(f32);
    extern f32 fast_sin_us(f32);
    extern s32 point_in_cuboid_us(void *, s32, s32);
    extern void particle_spawn_rain_streak(void *, s32, f32, void *);
    extern void particle_spawn_snowflake_us(void *, s32, void *, f32);
    extern void rain_drop_spawn(void *);
    vu0_v4 pos;
    vu0_v4 diff;
    vu0_v4 tmp;
    vu0_v4 dist;
    vu0_v4 vel;
    struct WeatherVars *vars;
    s32 mode;
    s32 more;
    s32 count;
    s32 n;
    s32 kind;
    f32 rate, top, low, spread;
    f32 a, b, d, size, h, y, floor;

    if (level_chunk_is_current_at(&self->position) == 0) {
        return;
    }
    D_L19_001D6C40 = D_L19_001F2380[0];
    switch (level_current_us) {
    case 0xC:
    case 0x13:
    case 0x200:
        mode = 1;
        break;
    default:
        mode = 0;
        break;
    }
    switch (mode) {
    case 1:
        rate = 0.2f;
        top = 5.0f;
        low = 0.5f;
        spread = 0.016666668f;
        more = 0;
        break;
    case 0:
    default:
        rate = 0.15f;
        more = 1;
        top = 18.0f;
        low = rain_min_fall_speed_us;
        spread = 0.033333335f;
        break;
    }
    if (0.0f <= weather_min_fall_speed_override_us) {
        low = weather_min_fall_speed_override_us;
    }
    vars = self->pvar;
    switch (self->state) {
    case 0:
        self->state = 2;
        self->update_dist = 0xFF;
        weather_pick_gust_us(mode);
        break;
    case 2:
        if (timer_tick_seconds(&weather_gust_time_left_us) != 0) {
            weather_pick_gust_us(mode);
        }
        a = D_L19_001DF250 - D_L19_001DC588;
        b = D_L19_001DF24C - D_L19_001DC58C;
        vec_sub_ba(&diff, &game_camera_thran_us.pos, &vars->unk_30);
        weather_camera_motion_us.unk_00 = *(vu0_q *)&diff;
        count = weather_gust_count_us;
        if (a < 0.0f) {
            a = 0.0f;
        }
        if (b < 0.0f) {
            b = 0.0f;
        }
        a /= 1.0f - D_L19_001DC588;
        b /= 1.0f - D_L19_001DC58C;
        count = ScaleCount_00307548(count, a, b);
        size = (f32)count;
        tmp = *(vu0_v4 *)&game_camera_thran_us.pos;
        vec_add_dir_from_angles(&tmp, &tmp, 16.0f, game_camera_thran_us.yaw, game_camera_thran_us.pitch);
        tmp.z = game_camera_thran_us.pos.z + weather_spawn_height_us;
        for (n = 0; n < count; n++) {
            pos = tmp;
            pos.x += fast_cos_us(rand_range_us(0.0f, 6.2831855f)) * rand_range_us(0.0f, weather_spawn_radius_us);
            pos.y += fast_sin_us(rand_range_us(0.0f, 6.2831855f)) * rand_range_us(0.0f, weather_spawn_radius_us);
            vec_sub_ab(&vel, &pos, &game_camera_thran_us.pos);
            dist = vel;
            d = vec_length_xy_us(&dist);
            if (d <= 8.0f) {
                vel.x = weather_drift_us.x + rand_range_us(-spread, spread);
                vel.y = weather_drift_us.y + rand_range_us(-spread, spread);
                vel.z = -(top * 0.016666668f);
                vel.w = 0.0f;
            } else {
                h = (d - 8.0f) * rate;
                h = top - h;
                if (h < low) {
                    h = low;
                }
                vel.x = weather_drift_us.x + rand_range_us(-spread, spread);
                vel.y = weather_drift_us.y + rand_range_us(-spread, spread);
                vel.z = -(h * 0.016666668f);
                vel.w = 0.0f;
            }
            if (point_in_cuboid_us(&pos, vars->cuboid_index, 0) != 0) {
                continue;
            }
            weather_floor_z_us = game_camera_thran_us.pos.z - weather_floor_depth_us;
            y = weather_ground_height(&pos);
            if (y < game_camera_thran_us.pos.z + weather_spawn_height_us) {
                if (y < weather_floor_z_us) {
                    floor = weather_floor_z_us;
                } else {
                    floor = y;
                }
                kind = 0;
                if (8.0f < d) {
                    kind = weather_far_particle_kind_us;
                }
                if (mode == 0) {
                    particle_spawn_rain_streak(&pos, kind, floor, &vel);
                }
                if (mode == 1) {
                    particle_spawn_snowflake_us(&pos, kind, &vel, floor);
                }
            }
        }
        tmp = *(vu0_v4 *)&game_camera_thran_us.pos;
        count = (s32)(size * 1.4f);
        tmp.z = game_camera_thran_us.pos.z + weather_spawn_height_us;
        for (n = 0; n < count; n++) {
            dist.x = weather_drift_us.x + rand_range_us(-spread, spread);
            dist.y = weather_drift_us.y + rand_range_us(-spread, spread);
            dist.z = -(top * 0.016666668f);
            dist.w = 0.0f;
            pos = tmp;
            pos.x += fast_cos_us(rand_range_us(0.0f, 6.2831855f)) * rand_range_us(0.0f, 8.0f);
            pos.y += fast_sin_us(rand_range_us(0.0f, 6.2831855f)) * rand_range_us(0.0f, 8.0f);
            if (point_in_cuboid_us(&pos, vars->cuboid_index, 0) != 0) {
                continue;
            }
            weather_floor_z_us = game_camera_thran_us.pos.z - weather_floor_depth_us;
            y = weather_ground_height(&pos);
            if (y < game_camera_thran_us.pos.z + weather_spawn_height_us) {
                if (y < weather_floor_z_us) {
                    floor = weather_floor_z_us;
                } else {
                    floor = y;
                }
                if (mode == 0) {
                    particle_spawn_rain_streak(&pos, 0, floor, &dist);
                }
                if (mode == 1) {
                    particle_spawn_snowflake_us(&pos, 0, &dist, floor);
                }
            }
        }
        if (more) {
            tmp = *(vu0_v4 *)&game_camera_thran_us.pos;
            vec_add_dir_from_angles(&tmp, &tmp, 30.0f, game_camera_thran_us.yaw, game_camera_thran_us.pitch);
            tmp.z = game_camera_thran_us.pos.z + weather_spawn_height_us;
            for (n = 0; n < count; n++) {
                pos = tmp;
                pos.x += fast_cos_us(rand_range_us(0.0f, 6.2831855f)) * rand_range_us(0.0f, 30.0f);
                pos.y += fast_sin_us(rand_range_us(0.0f, 6.2831855f)) * rand_range_us(0.0f, 30.0f);
                rain_drop_spawn(&pos);
            }
            tmp = *(vu0_v4 *)&game_camera_thran_us.pos;
            vec_add_dir_from_angles(&tmp, &tmp, 4.0f, game_camera_thran_us.yaw, game_camera_thran_us.pitch);
            tmp.z = game_camera_thran_us.pos.z + weather_spawn_height_us;
            for (n = 0; n < count; n++) {
                pos = tmp;
                pos.x += fast_cos_us(rand_range_us(0.0f, 6.2831855f)) * rand_range_us(0.0f, 8.0f);
                pos.y += fast_sin_us(rand_range_us(0.0f, 6.2831855f)) * rand_range_us(0.0f, 8.0f);
                rain_drop_spawn(&pos);
            }
        }
        break;
    }
    *(vu0_v4 *)&vars->unk_30 = *(vu0_v4 *)&game_camera_thran_us.pos;
}
/* localdecomp:end func_L19_00307270 */
