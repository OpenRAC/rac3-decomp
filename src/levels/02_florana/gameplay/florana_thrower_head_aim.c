#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
/* localdecomp:start func_L02_00350200 */
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4;
extern u8 hero_pickup_point[];
extern f32 fast_atan2(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 vec_length_xy(void *);
extern void joint_layer_drive(void *, void *, s32, f32, f32);

/* Turns the enemy's head and torso joints. With `aim` set, the yaw and pitch toward the hero's
   aim point (clamped to 90 and 30 degrees) are written to pvars first; the joint spring is
   stepped either way. */
void florana_thrower_head_aim(u8 *moby, s32 aim)
{
    u8 *pvars;
    V4 target;
    V4 eye;
    V4 to_target;
    f32 yaw;
    f32 pitch;
    f32 gain;
    f32 damping;

    pvars = *(u8 **)(moby + 0x68);
    gain = 0.04f;
    damping = 0.3f;
    *(u128_t *)&target = *(u128_t *)hero_pickup_point;
    if (aim) {
        *(u128_t *)&eye = *(u128_t *)(moby + 0x10);
        eye.z += 2.0f;
        vec_sub_ab(&to_target, &target, &eye);
        yaw = angle_sub(fast_atan2(to_target.x, to_target.y), *(f32 *)(moby + 0xF8));
        pitch = -fast_atan2(vec_length_xy(&to_target), to_target.z);
        if (yaw > 1.5707964f) {
            yaw = 1.5707964f;
        } else if (yaw < -1.5707964f) {
            yaw = -1.5707964f;
        }
        if (pitch > 0.5235988f) {
            pitch = 0.5235988f;
        } else if (pitch < -0.5235988f) {
            pitch = -0.5235988f;
        }
        *(f32 *)(pvars + 0x2A4) = pitch;
        *(f32 *)(pvars + 0x2A8) = yaw * 0.6f;
        *(f32 *)(pvars + 0x9A8) = yaw * 0.4f;
    }
    joint_layer_drive(moby, pvars + 0x940, 3, gain * 1.44f, damping * 1.44f);
}
/* localdecomp:end func_L02_00350200 */
