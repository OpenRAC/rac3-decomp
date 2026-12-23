#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l24_001df51c.h"
#include "vu0.h"

/* localdecomp:start func_L24_003A76B8 */
/* Adjusts the aim lift in pvars+0x98C by 0.01 from the held directions (up or left raise it,
   down or right lower it), kept between 0.5 and 0.9. */
void exhibit_fighter_adjust_aim(void *moby, u8 *pvars, s32 dpad_x, s32 dpad_y)
{
    if (dpad_y == -1 || dpad_x == 1) {
        f32 v = *(f32 *)(pvars + 0x98C) + 0.01f;
        *(f32 *)(pvars + 0x98C) = v;
        if (v > 0.9f) {
            *(f32 *)(pvars + 0x98C) = 0.9f;
        }
    }
    if (dpad_x == -1 || dpad_y == 1) {
        f32 v = *(f32 *)(pvars + 0x98C) - 0.01f;
        *(f32 *)(pvars + 0x98C) = v;
        if (v < 0.5f) {
            *(f32 *)(pvars + 0x98C) = 0.5f;
        }
    }
}
/* localdecomp:end func_L24_003A76B8 */

/* localdecomp:start func_L24_003A7750 */
typedef struct {
    u8 pad0[0x14];
    f32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    f32 f24;
    f32 f28;
    u8 pad2C[4];
} ExhibitFighterPowerLevel;
extern ExhibitFighterPowerLevel exhibit_fighter_power_levels[];
extern u8 *moby_array;
extern void vec3_lerp(void *, void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern void glow_shot_spawn(void *, void *, void *, s32, s32, s32, f32, f32, f32);

/* Launches a projectile from above the moby, along a mix of two of its axes set by the aim lift;
   its size grows with the power level in pvars+0x980. */
void exhibit_fighter_launch_shot(u8 *moby, u8 *pvars) {
    f32 muzzle[4] __attribute__((aligned(16)));
    f32 velocity[4] __attribute__((aligned(16)));
    f32 c[4] __attribute__((aligned(16)));
    f32 size = 8.0f;
    f32 size2 = 0.6f;
    u8 *mobys = moby_array;
    s32 power_level;
    *(vu0_q *)c = *(vu0_q *)(mobys + (*(s32 *)(pvars + 0x988) << 8) + 0x10);
    *(vu0_q *)muzzle = *(vu0_q *)(moby + 0x10);
    muzzle[2] += 3.5f;
    vec3_lerp(velocity, moby + 0xC0, moby + 0xE0, *(f32 *)(pvars + 0x98C));
    vec_set_length(velocity, velocity, 0.120000005f);
    power_level = *(s32 *)(pvars + 0x980);
    if (power_level != 0) {
        f32 power_scale = exhibit_fighter_power_levels[power_level - 1].f28;
        size = power_scale * size;
        size2 = power_scale * size2;
    }
    glow_shot_spawn(moby, muzzle, velocity, 0x10001, 0x1A1, 0, size, size2, -0.0024f);
}
/* localdecomp:end func_L24_003A7750 */

/* localdecomp:start func_L24_003A7870 */
extern f32 fast_atan2(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 vec_length_xy(void *);
extern void joint_layer_drive(void *, void *, s32, f32, f32);

/* Turns the moby's joint layer towards the moby in pvars+0x988, with yaw limited to 90 degrees
   either side and pitch to 30, then drives the joint springs. A non-zero flag also adds a fixed
   tilt of -0.21 rad. */
void exhibit_fighter_track_target(u8 *moby, u8 *pvars, s32 add_tilt) {
    f32 target_pos[4] __attribute__((aligned(16)));
    f32 to_target[4] __attribute__((aligned(16)));
    f32 c[4] __attribute__((aligned(16)));
    f32 yaw;
    f32 pitch;
    *(vu0_q *)target_pos = *(vu0_q *)(moby_array + (*(s32 *)(pvars + 0x988) << 8) + 0x10);
    vec_sub_ab(to_target, c, target_pos);
    yaw = angle_sub(fast_atan2(to_target[0], to_target[1]), *(f32 *)(moby + 0xF8));
    pitch = -fast_atan2(vec_length_xy(to_target), to_target[2]);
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
    qzero(pvars + 0x9F0);
    *(f32 *)(pvars + 0x2A4) = pitch;
    *(f32 *)(pvars + 0x2A8) = yaw * 0.5f;
    if (add_tilt != 0) {
        *(f32 *)(pvars + 0x9F8) = -0.20943952f;
    }
    joint_layer_drive(moby, pvars + 0x990, 3, 0.0432f, 0.43200004f);
}
/* localdecomp:end func_L24_003A7870 */

/* localdecomp:start func_L24_003A79F0 */
extern void moby_point_position(void *, s32, void *);
extern u8 *galactic_ranger_shot_spawn(u8 *, void *, void *, f32, s32, s32, s32, f32, s32);

/* With a power level of 1 or more, fires a Galactic Ranger style shot from point 1 of the moby,
   aimed along its +0xC0 axis and slightly down, using that level's table entry. */
void exhibit_fighter_fire_shot(u8 *moby, u8 *pvars) {
    f32 muzzle[4] __attribute__((aligned(16)));
    f32 direction[4] __attribute__((aligned(16)));
    s32 power_level;
    *(vu0_q *)direction = *(vu0_q *)(moby + 0xC0);
    direction[2] += -0.2f;
    moby_point_position(moby, 1, muzzle);
    power_level = *(s32 *)(pvars + 0x980);
    if (power_level != 0) {
        galactic_ranger_shot_spawn(moby, muzzle, direction, exhibit_fighter_power_levels[power_level - 1].f14, exhibit_fighter_power_levels[power_level - 1].f18,
                          exhibit_fighter_power_levels[power_level - 1].f1C, exhibit_fighter_power_levels[power_level - 1].f20,
                          exhibit_fighter_power_levels[power_level - 1].f24, exhibit_fighter_power_levels[power_level - 1].f18);
    }
}
/* localdecomp:end func_L24_003A79F0 */
