#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/level_12.h"
#include "names/levels/shared.h"

typedef struct {
    void (*f0)(u8 *);
    void (*f4)(u8 *);
} TurretHandlerIface;
typedef struct {
    s32 a;
    f32 b;
    s32 c;
    f32 d;
} Src_3D1EB8;

typedef struct {
    u8 pad0[0x19E0];
    u8 *f19E0;
    u8 pad19E4[0x25C0 - 0x19E4];
    s32 f25C0;
} TurretHeroView;
typedef struct {
    u8 pad0[0x140];
    s32 f140;
    u8 pad144[0x160 - 0x144];
    u8 f160[0x1C8 - 0x160];
    f32 f1C8;
    u8 pad1CC[0x1E0 - 0x1CC];
    u8 f1E0[0x240 - 0x1E0];
    f32 f240;
    u8 pad244[0x274 - 0x244];
    f32 f274;
    f32 f278;
} TurretAimVars;

/* declared by functions of L12_003D2E60.c, which this file was cut from */
extern f32 turret_l12_near_range;
extern void turret_l12_track_target(u8 *, u8 *);
extern void turret_fire(u8 *, u8 *);
extern void moby_point_position(void *, s32, void *);
extern f32 dist2_xy(void *, void *);

/* localdecomp:start func_L12_003D3978 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003D3978;
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 vec_length_xy(void *);
extern f32 turret_l12_yaw_offset_degrees;
extern f32 turret_l12_far_pitch_offset_degrees;
extern f32 turret_l12_near_range;
__asm__(".extern D_L01_001DEEE4, 4");
__asm__(".extern D_L01_001DEF0C, 4");
__asm__(".extern D_L12_001DEF10, 4");

/* Turns the turret's aim toward the target position: yaw from joint 1 to the target plus a fixed
   offset and the current aim error, and pitch, which is offset only when the target is far. Does
   nothing without a target. */
void turret_l12_track_target(u8 *moby, u8 *pvars) {
    V4_003D3978 muzzle;
    V4_003D3978 target_pos;
    V4_003D3978 delta;
    f32 deg;
    f32 angle;
    f32 dist;

    if (*(s16 *)(pvars + 0x14C) != 0) {
        deg = 0.017453292f;
        moby_point_position(moby, 1, &muzzle);
        target_pos = *(V4_003D3978 *)(pvars + 0x130);
        vec_sub_ab(&delta, &target_pos, &muzzle);
        angle = fast_atan2(delta.x, delta.y);
        angle = angle_add(angle, turret_l12_yaw_offset_degrees * deg);
        *(f32 *)(pvars + 0x274) = angle;
        *(f32 *)(pvars + 0x274) = angle_add(angle, *(f32 *)(pvars + 0x27C));
        dist = dist2_xy(moby + 0x10, &target_pos);
        if (dist < turret_l12_near_range * turret_l12_near_range) {
            angle = -fast_atan2(vec_length_xy(&delta), delta.z);
        } else {
            angle = -fast_atan2(vec_length_xy(&delta), delta.z);
            angle = angle_add(angle, turret_l12_far_pitch_offset_degrees * deg);
        }
        *(f32 *)(pvars + 0x278) = angle;
    }
}
/* localdecomp:end func_L12_003D3978 */

/* localdecomp:start func_L12_003D3A80 */
#include "vu0.h"
typedef struct { vu0_v4 a; vu0_v4 b; vu0_v4 c; } TurretJointAxes;
extern f32 turret_l12_shot_speed;
__asm__(".extern D_L12_001DEF18, 4");
extern void moby_joint_matrix(void *, s32, void *);
extern void vec_scale(void *, void *, f32);
extern u8 *homing_rocket_spawn(u8 *, u8 *, u8 *, u8 *, f32);

/* Fires a projectile from joint 1 of the turret at its target, with the damage taken from pvars
   byte +0x44. */
void turret_fire(u8 *moby, u8 *pvars) {
    vu0_v4 velocity;
    TurretJointAxes joint;
    vu0_v4 muzzle;

    moby_joint_matrix(moby, 1, &joint);
    vec_neg(&joint.b, &joint.b);
    vec_scale(&velocity, &joint.b, turret_l12_shot_speed);
    homing_rocket_spawn(moby, *(u8 **)(pvars + 0x140), (u8 *)&muzzle, (u8 *)&velocity, (f32)pvars[0x44]);
}
/* localdecomp:end func_L12_003D3A80 */
