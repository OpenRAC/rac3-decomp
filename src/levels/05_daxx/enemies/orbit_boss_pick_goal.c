#include "common.h"
#include "names/levels/data_05.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "names/variants/levels/05_daxx/enemies/orbit_boss_pick_goal.h"
#include "vu0.h"

/* declared by functions of L05_003AFC08.c, which this file was cut from */
extern f32 rand_range(f32, f32);

/* localdecomp:start func_L05_003B1A40 */
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern f32 fast_atan2(f32, f32);
extern f32 rand_angle(void);
extern s32 segment_clip_vertical_cylinder(void *, void *, void *, void *, void *, void *, void *, f32);
typedef struct {
    vu0_v4 pos;
    u8 pad10[0x370];
    vu0_v4 forward;
    u8 pad390[0x98];
    f32 fov;
} OrbitBossCameraView;
extern OrbitBossCameraView camera_position;
extern u8 world_up_vector[8];
extern f32 orbit_boss_arena_center[2];
__asm__(".extern D_001DE7B0_sda, 4");

/* Picks where the orbiting boss flies next: a random direction inside the camera's view is
   followed to the orbit circle, falling back to a random angle. Also rolls a new goal radius and
   height. */
void orbit_boss_pick_goal(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 *view_forward = &camera_position.forward;
    vu0_v4 direction;
    vu0_v4 camera_pos;
    vu0_v4 ray_end;
    f32 hit_times[2];
    vu0_v4 hit_points[2];
    s32 i;
    s32 best;
    f32 view_fraction;
    f32 variation;

    view_fraction = rand_range(-0.5f, 0.5f);
    vec_rotate_axis(&direction, view_forward, world_up_vector, view_fraction * camera_position.fov);
    *(vu0_q *)&camera_pos = *(vu0_q *)&camera_position.pos;
    direction.z = 0;
    vec_set_length(&direction, &direction, 300.0f);
    vec_add_ab(&ray_end, &camera_pos, &direction);
    segment_clip_vertical_cylinder(&hit_points[0], &hit_points[1], &hit_times[0], &hit_times[1], &camera_pos, &ray_end, orbit_boss_arena_center, *(f32 *)(pvars + 0x28C));
    best = -1;
    for (i = 0; i < 2; i++) {
        if (0.0f < hit_times[i]) {
            best = i;
        }
    }
    if (best == -1) {
        *(f32 *)(pvars + 0x27C) = rand_angle();
    } else {
        *(f32 *)(pvars + 0x27C) = fast_atan2(hit_points[best].x - orbit_boss_arena_center[0], hit_points[best].y - orbit_boss_arena_center[1]);
    }
    variation = 1.76f;
    *(f32 *)(pvars + 0x290) = rand_range(-variation, variation) + 22.0f;
    variation = 1.1f;
    *(f32 *)(pvars + 0x284) = rand_range(-variation, variation) + 5.5f;
}
/* localdecomp:end func_L05_003B1A40 */
