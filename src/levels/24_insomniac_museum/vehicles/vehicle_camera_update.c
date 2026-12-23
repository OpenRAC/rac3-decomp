#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "names/levels/qualified.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L24_0034E6F8 */
#include "vu0.h"
__asm__(".extern D_L24_001DD420, 4");
__asm__(".extern D_L24_001DD424, 4");
__asm__(".extern D_L24_001DD428, 4");
__asm__(".extern D_L24_001DD42C, 4");
__asm__(".extern D_L24_001DD438, 4");
__asm__(".extern D_L24_001DD43C, 4");
__asm__(".extern D_L24_001DD440, 4");
__asm__(".extern D_L24_001DD444, 4");
__asm__(".extern D_L24_001DD448, 4");
__asm__(".extern D_L24_001DD450, 4");
__asm__(".extern D_L24_001DD454, 4");
__asm__(".extern D_L24_001DD458, 4");
__asm__(".extern D_L24_001DD45C, 4");
__asm__(".extern D_L24_001DD460, 4");
__asm__(".extern D_L24_001DD464, 4");
__asm__(".extern D_L24_001DD468, 4");
__asm__(".extern D_L24_001DD46C, 4");
__asm__(".extern D_L24_001DD470, 4");
__asm__(".extern D_L24_001DD4A8, 4");
__asm__(".extern D_001D52FC, 4");
extern f32 vehicle_camera_distance;
extern f32 vehicle_camera_aim_back_distance;
extern f32 vehicle_camera_volume_distance;
extern f32 vehicle_camera_volume_tilt;
extern f32 vehicle_camera_aim_pitch_scale;
extern f32 vehicle_camera_aim_height;
extern f32 vehicle_camera_volume_look_height;
extern f32 vehicle_camera_aim_look_height;
extern f32 vehicle_camera_turn_yaw_scale;
extern f32 D_L24_001DD450;
extern f32 D_L24_001DD454;
extern f32 D_L24_001DD458;
extern f32 D_L24_001DD45C;
extern f32 D_L24_001DD460;
extern f32 D_L24_001DD464;
extern f32 vehicle_camera_aim_max_step;
extern f32 vehicle_camera_aim_follow_gain;
extern f32 vehicle_camera_watch_height;
extern s32 vehicle_camera_steer_speed;
extern u8 *hero_pad;
extern u8 camera_transform_museum[];
extern vu0_v4 camera_position_insomniac_museum;
extern void camera_volume_remove(s32, s32);
extern f32 angle_add(f32, f32);
extern void camera_scripted_set(s32, void *, void *, s32, s32, s32);
extern void camera_scripted_set_tuning(s32, f32, f32, f32, f32, f32, f32);
extern void camera_scripted_set_position(s32, void *);
extern void camera_scripted_set_angles(s32, void *);
extern void vec_scale(f32 *, void *, f32);
extern void clamp_vector_length(void *, void *, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern void vec_set_length(void *, void *, f32);
extern u8 *particle_spawn_icon(void *, void *, s32, s32, s32, s32, s32, f32);
extern f32 fast_atan2(f32, f32);
extern f32 vec_length_xy(void *);
extern void camera_end_current(s32, s32);
extern void *camera_volume_add(s32, s32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);

typedef union { vu0_q q; vu0_v4 v; } VehicleCameraVector;
typedef struct { f32 x0; u8 p4[4]; f32 x8; f32 xC; u8 p10[8]; u8 x18; u8 p19; s16 x1A; u8 p1C[2]; u8 x1E; u8 p1F; vu0_q x20; u8 p30[4]; s32 x34; } VehicleCameraVolume;

/* Stores a + b (x, y, z) in d and also returns the sum. */
/* d = a + b (b loaded first) and the value: the result is stored to d from its VU0 register and returned */
static __inline__ vu0_q vaddto_q_34E6F8(void *dest, void *a, void *b) {
    vu0_q qa, qb, r;
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)b));
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(r) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)dest) : "j"(r));
    return r;
}

/* d = a - b (a loaded first) and the value */
static __inline__ vu0_q vsubto_q_34E6F8(void *dest, void *a, void *b) {
    vu0_q qa, qb, r;
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)b));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(r) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)dest) : "j"(r));
    return r;
}

/* Camera of the hover vehicle. It follows the moby at pvars+0x1A0 while that is alive, looks
   toward the aimed landing point while one is shown, and otherwise keeps a chase camera behind
   the vehicle; a nonzero force resets the scripted camera. */
void vehicle_camera_update(u8 *moby, s32 force) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *watched = *(u8 **)(pvars + 0x1A0);
    VehicleCameraVector position;
    VehicleCameraVector angles;
    VehicleCameraVector view_dir;
    vu0_v4 back_offset;
    vu0_v4 up_offset;
    VehicleCameraVector r;
    vu0_v4 y;
    vu0_v4 camera_position;
    f32 heading;
    f32 g;
    u8 *volume;

    if (watched != 0 && watched[0x20] != 0xFE && watched[0x20] != 0xFD) {
        if (*(s32 *)(pvars + 0x158) != 0) {
            camera_volume_remove(0, *(s32 *)(pvars + 0x158));
            force = 1;
            *(s32 *)(pvars + 0x158) = 0;
            *(vu0_v4 *)(pvars + 0x190) = *(vu0_v4 *)(pvars + 0x170);
        }
        qzero(&position);
        qzero(&angles);
        position.v = *(vu0_v4 *)(*(u8 **)(pvars + 0x1A0) + 0x10);
        position.v.z += vehicle_camera_watch_height;
        angles.v.z = angle_add(*(f32 *)(moby + 0xF8), *(f32 *)(pvars + 0x140));
        angles.v.y = 1.5707964f;
        if (force != 0) {
            camera_scripted_set(0, camera_transform_museum, camera_transform_museum + 0x10, 3, 100, 0);
        }
        camera_scripted_set_tuning(0, D_L24_001DD450 * 1.2f, D_L24_001DD454 * 0.00040000002f, D_L24_001DD458 * 0.020000001f,
                          D_L24_001DD45C * 1.2f, D_L24_001DD460 * 0.017453292f * 0.00040000002f,
                          D_L24_001DD464 * 0.017453292f * 0.020000001f);
        camera_scripted_set_position(0, &position);
        camera_scripted_set_angles(0, &angles);
        return;
    }
    if (pvars[0x1A4] != 0 && !(*(s32 *)(hero_pad + 0x1A4) & 0x81)) {
        if (*(s32 *)(pvars + 0x158) != 0) {
            camera_volume_remove(0, *(s32 *)(pvars + 0x158));
            force = 1;
            *(s32 *)(pvars + 0x158) = 0;
            *(vu0_v4 *)(pvars + 0x190) = *(vu0_v4 *)(pvars + 0x170);
        }
        vec_sub_ab(&position, pvars + 0x170, pvars + 0x190);
        vec_scale((f32 *)&position, &position, vehicle_camera_aim_follow_gain * 1.2f);
        clamp_vector_length(&position, &position, vehicle_camera_aim_max_step * 0.020000001f);
        vec_add_ba(pvars + 0x190, pvars + 0x190, &position);
        qzero(&angles);
        qzero(&position);
        qzero(&back_offset);
        qzero(&up_offset);
        dir_from_angles(&back_offset, -vehicle_camera_aim_back_distance, angle_add(*(f32 *)(moby + 0xF8), *(f32 *)(pvars + 0x140)),
                      -*(f32 *)(pvars + 0x148) * vehicle_camera_aim_pitch_scale);
        if (back_offset.z < -vehicle_camera_aim_height) {
            back_offset.z = -vehicle_camera_aim_height;
        }
        up_offset.z = vehicle_camera_aim_height;
        vec_add_ab(&y, moby + 0x10, &up_offset);
        r.v = position.v = y;
        r.q = vaddto_q_34E6F8(&position, &position, &back_offset);
        vec_set_length(&up_offset, &up_offset, vehicle_camera_aim_look_height);
        vec_add_ba(&y, pvars + 0x190, &up_offset);
        r.v = view_dir.v = y;
        r.q = vsubto_q_34E6F8(&view_dir, &view_dir, &position);
        particle_spawn_icon(&position, moby, 1, 0x80208020, 0x7F, 5, 0xFF, 1.0f);
        angles.v.z = fast_atan2(view_dir.v.x, view_dir.v.y);
        angles.v.y = -fast_atan2(vec_length_xy(&view_dir), view_dir.v.z);
        if (force != 0) {
            camera_scripted_set(0, camera_transform_museum, camera_transform_museum + 0x10, 3, 100, 0);
        }
        camera_scripted_set_tuning(0, D_L24_001DD450 * 1.2f, D_L24_001DD454 * 0.00040000002f, D_L24_001DD458 * 0.020000001f,
                          D_L24_001DD45C * 1.2f, D_L24_001DD460 * 0.017453292f * 0.00040000002f,
                          D_L24_001DD464 * 0.017453292f * 0.020000001f);
        camera_scripted_set_position(0, &position);
        camera_scripted_set_angles(0, &angles);
        return;
    }
    if (*(s32 *)(pvars + 0x158) == 0) {
        camera_end_current(0, 2);
        *(s32 *)(pvars + 0x158) = camera_volume_add(0, 5);
        if (*(s32 *)(pvars + 0x158) == 0) {
            return;
        }
    }
    (*(VehicleCameraVolume **)(pvars + 0x158))->x0 = vehicle_camera_volume_distance;
    (*(VehicleCameraVolume **)(pvars + 0x158))->x34 = vehicle_camera_steer_speed;
    (*(VehicleCameraVolume **)(pvars + 0x158))->x1E = 1;
    (*(VehicleCameraVolume **)(pvars + 0x158))->x18 = 1;
    (*(VehicleCameraVolume **)(pvars + 0x158))->x1A = 1;
    (*(VehicleCameraVolume **)(pvars + 0x158))->x8 = vehicle_camera_volume_look_height;
    (*(VehicleCameraVolume **)(pvars + 0x158))->xC = vehicle_camera_volume_tilt;
    heading = angle_add(angle_add(*(f32 *)(moby + 0xF8), *(f32 *)(pvars + 0x140)),
                      *(f32 *)(pvars + 0x144) * (vehicle_camera_turn_yaw_scale * 1.2f));
    position.v.x = fast_cos(heading) * vehicle_camera_distance;
    g = fast_sin(heading);
    vec_copy(&camera_position, &camera_position_insomniac_museum);
    position.v.y = g * vehicle_camera_distance;
    position.v.z = 0.0f;
    angles.q = vaddto_q_34E6F8(&position, &position, moby + 0x10);
    volume = *(u8 **)(pvars + 0x158);
    vec_sub_ab(&view_dir, &position, &camera_position);
    *(VehicleCameraVector *)(volume + 0x20) = angles = view_dir;
}
/* localdecomp:end func_L24_0034E6F8 */
