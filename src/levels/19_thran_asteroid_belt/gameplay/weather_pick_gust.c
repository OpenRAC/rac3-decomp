#include "common.h"
#include "names/levels/data_19.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"

/* localdecomp:start func_L19_00307350 */
__asm__(".extern D_L19_001DC534, 4");
__asm__(".extern D_L19_001DC538, 4");
extern f32 weather_gust_min_count;
extern f32 weather_gust_max_count;
typedef struct { f32 x; f32 y; } S_307350;
__asm__(".extern D_L19_001E0E00, 16");
extern S_307350 weather_drift;
extern f32 weather_gust_time_left;
extern s32 weather_gust_count;
extern f32 rand_range(f32, f32);
extern f32 vec_length_xy(void *);
extern f32 vec_length(void *);

/* Picks a new random horizontal drift and hold time for the level's falling-particle weather,
   and a particle count that grows with the drift's strength. Level settings can override the
   count limits. */
void weather_pick_gust(s32 style) {
    f32 max_drift[2];
    f32 drift_speed;
    f32 limit;
    f32 neg_limit;
    f32 min_count;
    f32 max_count;
    f32 min_time;
    f32 max_time;
    f32 strength;

    if (style == 0) {
        drift_speed = 5.0f;
        max_time = 10.0f;
        min_time = 2.0f;
        max_count = 8.0f;
        min_count = 4.0f;
    } else {
        drift_speed = 2.5f;
        max_time = 10.0f;
        min_time = 20.0f;
        max_count = 3.0f;
        min_count = 2.0f;
    }
    if (weather_gust_min_count >= 0.0f)
        min_count = weather_gust_min_count;
    if (weather_gust_max_count >= 0.0f)
        max_count = weather_gust_max_count;
    limit = drift_speed * 0.020000001f;
    neg_limit = -limit;
    weather_drift.x = rand_range(neg_limit, limit);
    weather_drift.y = rand_range(neg_limit, limit);
    weather_gust_time_left = rand_range((min_time * 5.0f + 2.0f) / 6.0f, (max_time * 5.0f + 2.0f) / 6.0f);
    max_drift[0] = limit;
    max_drift[1] = limit;
    strength = vec_length_xy(&weather_drift);
    strength = strength / vec_length(max_drift);
    weather_gust_count = (s32)(strength * (max_count - min_count) + min_count);
}
/* localdecomp:end func_L19_00307350 */

typedef struct { f32 x, y, z, w; } V_3074D8 __attribute__((aligned(16)));

/* localdecomp:start func_L19_003074D8 */
extern f32 coll_hit_point_z[];
extern s32 coll_line(V_3074D8 *, V_3074D8 *, s32, s32, s32);

/* Returns the height of the ground at position p: casts a collision line straight down from z =
   400 to z = 90 and returns the hit's z, or 90 when nothing is hit. */
f32 weather_ground_height(V_3074D8 *position) {
    V_3074D8 top;
    V_3074D8 bottom;

    top = *position;
    bottom = *position;
    top.z = 400.0f;
    bottom.z = 90.0f;
    if (coll_line(&top, &bottom, 18, 0, 0) != 0)
        return coll_hit_point_z[0];
    return 90.0f;
}
/* localdecomp:end func_L19_003074D8 */
