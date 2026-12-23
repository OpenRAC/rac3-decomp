#include "common.h"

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
} E_00578AA8;

extern s32 *D_L39_00241120;
extern E_00578AA8 D_L39_0024DE80[];
extern f32 D_L39_0025D770[];
extern f32 func_0038D0B0(f32);
extern f32 func_0038D098(f32);
extern f32 func_00382C58(void *, f32, f32, f32, f32, f32);
extern s32 func_0038CB00(void *);
extern f32 func_003C3BE8(f32, f32, f32);
extern void func_L39_005872D8(void);

/* Advances a player's field-of-view transition for one frame (spring, linear or cosine ease
   towards the target) and, with a single player, updates the projection from it. */
void func_L39_00578AA8(s32 player)
{
    E_00578AA8 *camera = &D_L39_0024DE80[player];
    f32 half_fov;
    f32 new_fov;
    f32 remaining;

    if (camera->active == 1) {
        switch (camera->ease_mode) {
        case 0:
            if (*D_L39_00241120 == 1) {
                camera->active = 0;
            }
            camera->fov = camera->target_fov;
            break;
        case 3:
            new_fov = func_00382C58(camera->spring, camera->fov, camera->target_fov, camera->f42C, camera->f430, camera->f434);
            camera->fov = new_fov;
            if (fabs_asm(new_fov - camera->target_fov) < 0.0001f && *D_L39_00241120 == 1) {
                camera->active = 0;
            }
            break;
        case 1:
            if (func_0038CB00(&camera->frames_left) != 0) {
                camera->active = 0;
            }
            remaining = (f32)camera->frames_left * camera->progress_rate;
            camera->fov = camera->target_fov + (camera->start_fov - camera->target_fov) * remaining;
            break;
        case 2:
            if (func_0038CB00(&camera->frames_left) != 0) {
                camera->active = 0;
            }
            camera->fov = func_003C3BE8(camera->target_fov, camera->start_fov, (f32)camera->frames_left * camera->progress_rate);
            break;
        }
        if (*D_L39_00241120 == 1) {
            half_fov = camera->fov * 0.5f;
            D_L39_0025D770[0] = func_0038D0B0(half_fov) / func_0038D098(half_fov);
            func_L39_005872D8();
        }
    }
}
/* localdecomp:end func_L39_00578AA8 */
