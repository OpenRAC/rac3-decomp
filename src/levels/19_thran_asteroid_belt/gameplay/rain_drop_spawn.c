#include "common.h"
#include "names/levels/data_19.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L19_00445488 */
extern s32 rain_uses_height_map;
extern f32 rain_ray_height_margin;
extern f32 camera_position[];
extern vu0_v4 coll_hit_point_thran;
extern f32 rain_ripple_z_offset;
__asm__(".extern D_L19_001D7B80, 4");
extern s32 rain_ripple_height;
__asm__(".extern D_L19_001D7B24, 4");
extern f32 height_map_at(vu0_v4 *);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 collision_hit_material(void);
extern f32 rand_range(f32, f32);
extern void *particle_spawn_ripple(vu0_v4 *, s32, s32, f32, f32);
extern f32 vec_length_xy(void *);
extern void particle_spawn_fading_anim(void *, s32, s32);
/* Lands one drop, probably of rain, near pos: casts a ray down from the height map (or from pos)
   and spawns a ripple if it hits material 0, 3 or 4, otherwise a small splash whose alpha grows
   with the distance from the camera. */
void rain_drop_spawn(vu0_v4 *pos) {
    vu0_v4 start;
    vu0_v4 end;
    vu0_v4 to_hit_copy;
    vu0_v4 to_hit;
    vu0_v4 *point = &start;
    f32 have_ray = 0.0f;
    s32 material;
    *(vu0_q *)&start = *(vu0_q *)pos;
    if (rain_uses_height_map != 0) {
        start.z = height_map_at(&start) + rain_ray_height_margin;
        if (start.z < camera_position[2] + 5.0f) {
            *(vu0_q *)&end = *(vu0_q *)&start;
            have_ray = 1.0f;
            end.z = end.z - (rain_ray_height_margin + rain_ray_height_margin) - 2.0f;
        }
    } else if (0.0f < start.x && 0.0f < start.y && start.x < 1024.0f && start.y < 1024.0f) {
        *(vu0_q *)&end = *(vu0_q *)pos;
        end.z = camera_position[2] - 20.0f;
        have_ray = 1.0f;
    }
    if (have_ray == 0.0f) return;
    if (coll_line(point, &end, 0x12, 0, 0) == 0) return;
    material = collision_hit_material();
    if (material == 0 || material == 4 || material == 3) {
        *(vu0_q *)point = *(vu0_q *)&coll_hit_point_thran;
        point->z += rain_ripple_z_offset;
        particle_spawn_ripple(point, rain_ripple_height, -1, rand_range(0.4f, 0.6f), 5250.0f);
    } else {
        vec_sub_ab(&to_hit, &coll_hit_point_thran, camera_position);
        *(vu0_q *)&to_hit_copy = *(vu0_q *)&to_hit;
        particle_spawn_fading_anim(&coll_hit_point_thran, (u8)(s32)(vec_length_xy(&to_hit_copy) / 60.0f * 191.0f + 64.0f), 0);
    }
}
/* localdecomp:end func_L19_00445488 */
