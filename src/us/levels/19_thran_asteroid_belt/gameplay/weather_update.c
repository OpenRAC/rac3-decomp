#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L19_00307548 (src/levels/19_thran_asteroid_belt/L19_00307548.c). */
#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L19_00307270 */
typedef int Q_00307548 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00307548;
typedef struct {
    u8 pad000[0x140];
    V_00307548 pos;
    u8 pad150[4];
    f32 f154;
    f32 f158;
} WeatherCameraView;
typedef struct { Q_00307548 vec; } Wind_00307548;
typedef struct { f32 x; f32 y; } WeatherDrift;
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
extern WeatherDrift weather_drift_us; __asm__(".extern D_L19_001E0E00, 16");
extern f32 weather_gust_time_left_us;
extern f32 D_L19_001DF24C;
extern f32 D_L19_001DF250;
extern Wind_00307548 weather_camera_motion_us __attribute__((section(".sdata")));
extern WeatherCameraView game_camera_thran_us;
extern void weather_pick_gust(s32 mode);
extern f32 weather_ground_height(V_00307548 *p);
extern f32 func_0037E250(f32, f32);
extern f32 func_003887A0(void *);

static inline s32 ScaleCount_00307548(s32 n, f32 x, f32 y)
{
    return (f32)n * (1.0f - (x > y ? x : y) * weather_thinning_weight_us);
}

void weather_update(u8 *self)
{
    extern s32 level_chunk_is_current_at(void *);
    extern s32 timer_tick_seconds(void *);
    extern void vec_add_dir_from_angles(void *, void *, f32, f32, f32);
    extern f32 func_00388960(f32);
    extern f32 func_00388978(f32);
    extern s32 func_0037E0F0(void *, s32, s32);
    extern void particle_spawn_rain_streak(void *, s32, f32, void *);
    extern void particle_spawn_snowflake_us(void *, s32, void *, f32);
    extern void rain_drop_spawn(void *);
    V_00307548 pos;
    V_00307548 diff;
    V_00307548 tmp;
    V_00307548 dist;
    V_00307548 vel;
    u8 *vars;
    s32 mode;
    s32 more;
    s32 count;
    s32 n;
    s32 kind;
    f32 rate, top, low, spread;
    f32 a, b, d, size, h, y, floor;

    if (level_chunk_is_current_at(self + 0x10) == 0) {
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
    vars = *(u8 **)(self + 0x68);
    switch (self[0x20]) {
    case 0:
        self[0x20] = 2;
        self[0x30] = 0xFF;
        weather_pick_gust(mode);
        break;
    case 2:
        if (timer_tick_seconds(&weather_gust_time_left_us) != 0) {
            weather_pick_gust(mode);
        }
        a = D_L19_001DF250 - D_L19_001DC588;
        b = D_L19_001DF24C - D_L19_001DC58C;
        vec_sub_ba(&diff, &game_camera_thran_us.pos, vars + 0x30);
        weather_camera_motion_us.vec = *(Q_00307548 *)&diff;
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
        tmp = *(V_00307548 *)((u8 *)&game_camera_thran_us + 0x140);
        vec_add_dir_from_angles(&tmp, &tmp, 16.0f, game_camera_thran_us.f158, game_camera_thran_us.f154);
        tmp.z = game_camera_thran_us.pos.z + weather_spawn_height_us;
        for (n = 0; n < count; n++) {
            pos = tmp;
            pos.x += func_00388960(func_0037E250(0.0f, 6.2831855f)) * func_0037E250(0.0f, weather_spawn_radius_us);
            pos.y += func_00388978(func_0037E250(0.0f, 6.2831855f)) * func_0037E250(0.0f, weather_spawn_radius_us);
            vec_sub_ab(&vel, &pos, &game_camera_thran_us.pos);
            dist = vel;
            d = func_003887A0(&dist);
            if (d <= 8.0f) {
                vel.x = weather_drift_us.x + func_0037E250(-spread, spread);
                vel.y = weather_drift_us.y + func_0037E250(-spread, spread);
                vel.z = -(top * 0.016666668f);
                vel.w = 0.0f;
            } else {
                h = (d - 8.0f) * rate;
                h = top - h;
                if (h < low) {
                    h = low;
                }
                vel.x = weather_drift_us.x + func_0037E250(-spread, spread);
                vel.y = weather_drift_us.y + func_0037E250(-spread, spread);
                vel.z = -(h * 0.016666668f);
                vel.w = 0.0f;
            }
            if (func_0037E0F0(&pos, *(s32 *)(vars + 0x48), 0) != 0) {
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
        tmp = *(V_00307548 *)((u8 *)&game_camera_thran_us + 0x140);
        count = (s32)(size * 1.4f);
        tmp.z = game_camera_thran_us.pos.z + weather_spawn_height_us;
        for (n = 0; n < count; n++) {
            dist.x = weather_drift_us.x + func_0037E250(-spread, spread);
            dist.y = weather_drift_us.y + func_0037E250(-spread, spread);
            dist.z = -(top * 0.016666668f);
            dist.w = 0.0f;
            pos = tmp;
            pos.x += func_00388960(func_0037E250(0.0f, 6.2831855f)) * func_0037E250(0.0f, 8.0f);
            pos.y += func_00388978(func_0037E250(0.0f, 6.2831855f)) * func_0037E250(0.0f, 8.0f);
            if (func_0037E0F0(&pos, *(s32 *)(vars + 0x48), 0) != 0) {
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
            tmp = *(V_00307548 *)((u8 *)&game_camera_thran_us + 0x140);
            vec_add_dir_from_angles(&tmp, &tmp, 30.0f, game_camera_thran_us.f158, game_camera_thran_us.f154);
            tmp.z = game_camera_thran_us.pos.z + weather_spawn_height_us;
            for (n = 0; n < count; n++) {
                pos = tmp;
                pos.x += func_00388960(func_0037E250(0.0f, 6.2831855f)) * func_0037E250(0.0f, 30.0f);
                pos.y += func_00388978(func_0037E250(0.0f, 6.2831855f)) * func_0037E250(0.0f, 30.0f);
                rain_drop_spawn(&pos);
            }
            tmp = *(V_00307548 *)((u8 *)&game_camera_thran_us + 0x140);
            vec_add_dir_from_angles(&tmp, &tmp, 4.0f, game_camera_thran_us.f158, game_camera_thran_us.f154);
            tmp.z = game_camera_thran_us.pos.z + weather_spawn_height_us;
            for (n = 0; n < count; n++) {
                pos = tmp;
                pos.x += func_00388960(func_0037E250(0.0f, 6.2831855f)) * func_0037E250(0.0f, 8.0f);
                pos.y += func_00388978(func_0037E250(0.0f, 6.2831855f)) * func_0037E250(0.0f, 8.0f);
                rain_drop_spawn(&pos);
            }
        }
        break;
    }
    *(V_00307548 *)(vars + 0x30) = *(V_00307548 *)((u8 *)&game_camera_thran_us + 0x140);
}
/* localdecomp:end func_L19_00307270 */
