#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/camera.h"

/* localdecomp:start func_L39_00578AA8 */
#include "vu0.h"


extern s32 *mp_local_player_count;
extern struct GameCamera mp_game_cameras[];
extern f32 view_half_fov_tangent[];
extern f32 fast_sin(f32);
extern f32 fast_cos(f32);
extern f32 camera_angle_spring(void *, f32, f32, f32, f32, f32);
extern s32 timer_tick_short(void *);
extern f32 cosine_ease(f32, f32, f32);
extern void view_projection_setup_mp(void);

/* Advances a player's field-of-view transition for one frame (spring, linear or cosine ease
   towards the target) and, with a single player, updates the projection from it. */
void camera_fov_update_mp(s32 player)
{
    struct GameCamera *camera = &mp_game_cameras[player];
    f32 half_fov;
    f32 new_fov;
    f32 remaining;

    if (camera->fov_changing == 1) {
        switch (camera->fov_change_type) {
        case 0:
            if (*mp_local_player_count == 1) {
                camera->fov_changing = 0;
            }
            camera->live_fov = camera->fov;
            break;
        case 3:
            new_fov = camera_angle_spring(&camera->fov_block, camera->live_fov, camera->fov, camera->fov_spring_a, camera->fov_spring_b, camera->fov_spring_c);
            camera->live_fov = new_fov;
            if (fabs_asm(new_fov - camera->fov) < 0.0001f && *mp_local_player_count == 1) {
                camera->fov_changing = 0;
            }
            break;
        case 1:
            if (timer_tick_short(&camera->fov_timer) != 0) {
                camera->fov_changing = 0;
            }
            remaining = (f32)camera->fov_timer * camera->fov_timer_scale;
            camera->live_fov = camera->fov + (camera->fov_start - camera->fov) * remaining;
            break;
        case 2:
            if (timer_tick_short(&camera->fov_timer) != 0) {
                camera->fov_changing = 0;
            }
            camera->live_fov = cosine_ease(camera->fov, camera->fov_start, (f32)camera->fov_timer * camera->fov_timer_scale);
            break;
        }
        if (*mp_local_player_count == 1) {
            half_fov = camera->live_fov * 0.5f;
            view_half_fov_tangent[0] = fast_sin(half_fov) / fast_cos(half_fov);
            view_projection_setup_mp();
        }
    }
}
/* localdecomp:end func_L39_00578AA8 */
