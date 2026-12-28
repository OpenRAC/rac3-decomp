#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/globals_camera.h"




/* localdecomp:start func_L01_004EA5B0 */
extern struct CameraTransform camera_transform_us;
extern struct Hero hero_us;
extern void hero_turn_towards(s32, f32, f32, f32);

/*
 * Copies the position and vector from `camera_transform_us` into the hero, calls hero_turn_towards
 * with fixed turn constants, and stores back the resulting speed.
 */
void hero_strafe_turn_us(void) {
    hero_us.move_angle = camera_transform_us.yaw;
    *(vu0_q *)&hero_us.move_dir = camera_transform_us.vector;
    hero_us.yaw_rate = hero_us.lockon_strafe_turn_rate;
    hero_turn_towards(0, 0.042f, 0.25f, DEG_TO_RAD(1100.0f) * NTSC_FRAME_TIME);
    hero_us.lockon_strafe_turn_rate = hero_us.yaw_rate;
}
/* localdecomp:end func_L01_004EA5B0 */
