#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00578AA8 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x420];
    f32 spring[1];
    f32 target_fov;
    f32 fov;
    f32 f42C;
    f32 f430;
    f32 f434;
    u8 ease_mode;
    u8 active;
    s16 frames_left;
    f32 progress_rate;
    f32 start_fov;
    u8 pad444[0x460 - 0x444];
} MpCameraFovState;

extern s32 *mp_local_player_count;
extern MpCameraFovState mp_game_cameras[];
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
    MpCameraFovState *camera = &mp_game_cameras[player];
    f32 half_fov;
    f32 new_fov;
    f32 remaining;

    if (camera->active == 1) {
        switch (camera->ease_mode) {
        case 0:
            if (*mp_local_player_count == 1) {
                camera->active = 0;
            }
            camera->fov = camera->target_fov;
            break;
        case 3:
            new_fov = camera_angle_spring(camera->spring, camera->fov, camera->target_fov, camera->f42C, camera->f430, camera->f434);
            camera->fov = new_fov;
            if (fabs_asm(new_fov - camera->target_fov) < 0.0001f && *mp_local_player_count == 1) {
                camera->active = 0;
            }
            break;
        case 1:
            if (timer_tick_short(&camera->frames_left) != 0) {
                camera->active = 0;
            }
            remaining = (f32)camera->frames_left * camera->progress_rate;
            camera->fov = camera->target_fov + (camera->start_fov - camera->target_fov) * remaining;
            break;
        case 2:
            if (timer_tick_short(&camera->frames_left) != 0) {
                camera->active = 0;
            }
            camera->fov = cosine_ease(camera->target_fov, camera->start_fov, (f32)camera->frames_left * camera->progress_rate);
            break;
        }
        if (*mp_local_player_count == 1) {
            half_fov = camera->fov * 0.5f;
            view_half_fov_tangent[0] = fast_sin(half_fov) / fast_cos(half_fov);
            view_projection_setup_mp();
        }
    }
}
/* localdecomp:end func_L39_00578AA8 */
