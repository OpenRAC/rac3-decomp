#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* declared by functions of L39_0052CB90.c, which this file was cut from */
extern void camera_fov_set(s32, s32, s32, f32, f32, f32, f32);

/* localdecomp:start func_L39_0052CD40 */
/* Log: needs --flags=-mvu0-use-vf0-vf2 --mode S --as ps2as. $gp slots `vehicle_type2_camera_eye_offset`/`vehicle_type2_camera_fov_degrees` need section(".sdata")
   plus '.extern X, 8'; globals reached by adjacent lui/addiu are declared u8[8] (ps2as 'la' macro; unsized gave hoisted lui).
   vec_add_ba(&v, &v, &self->v10) matches the VU0 sequence (vec_add_ab gave 2 diff). MATCH. */
#include "vu0.h"

typedef struct VehicleType2CameraPad {
    u8 pad0[0x1A4];
    u32 pressed_buttons;
} VehicleType2CameraPad;

typedef struct VehicleType2CameraDriver {
    u8 pad0[0x1A14];
    u8 is_local;
    u8 pad1A15[0x24C9 - 0x1A15];
    u8 player_index;
    u8 pad24CA[0x2534 - 0x24CA];
    VehicleType2CameraPad *p2534;
    u8 pad2538[0x2544 - 0x2538];
    s32 w2544;
} VehicleType2CameraDriver;

typedef struct VehicleType2CameraSeat {
    u8 pad0[0x2D8];
    VehicleType2CameraDriver *p2D8;
} VehicleType2CameraSeat;

typedef struct VehicleType2CameraPvars {
    u8 pad0[0x1F0];
    s32 zoomed;
    u8 pad1F4[4];
    VehicleType2CameraSeat *p1F8;
    u8 pad1FC[4];
    u8 b200[1];
} VehicleType2CameraPvars;

typedef struct VehicleType2CameraMoby {
    u8 pad0[0x10];
    vu0_v4 v10;
    u8 pad20[0x68 - 0x20];
    VehicleType2CameraPvars *p68;
    u8 pad6C[0xC0 - 0x6C];
    u8 bC0[1];
} VehicleType2CameraMoby;

typedef struct VehicleType2CameraOptions {
    u8 pad0[0xA4];
    u8 bA4[4];
} VehicleType2CameraOptions;

extern VehicleType2CameraOptions mp_player_settings;
extern u8 zero_vector[8];
extern f32 vehicle_type2_camera_eye_offset[] __attribute__((section(".sdata")));
extern f32 vehicle_type2_camera_fov_degrees[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024AAB0, 8");
__asm__(".extern D_L39_0024AAD8, 8");
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void camera_fov_set(s32, s32, s32, f32, f32, f32, f32);
extern void fps_cam_update_mp(void *, void *, void *, void *, void *, s32, f32);
extern void fps_cam_apply_to_scripted_mp(void *, s32);

/* Drives the vehicle camera from the driver's pad and, for a local driver, applies it and sets
   the field of view. A press of pad bit 4 toggles between the two field-of-view angles. */
void vehicle_type2_camera_update(VehicleType2CameraMoby *moby) {
    VehicleType2CameraPvars *pvars = moby->p68;
    VehicleType2CameraDriver *driver = pvars->p1F8->p2D8;
    u8 camera_option = mp_player_settings.bA4[driver->w2544];
    vu0_v4 camera_target;

    if (driver != 0 && (driver->p2534->pressed_buttons & 4) != 0) {
        pvars->zoomed ^= 1;
    }
    vec_rotate_by_matrix(&camera_target, vehicle_type2_camera_eye_offset, moby->bC0);
    vec_add_ba(&camera_target, &camera_target, &moby->v10);
    fps_cam_update_mp(pvars->b200, driver->p2534, &camera_target, zero_vector, &camera_target, camera_option, 1.0f);
    if (driver->is_local != 0) {
        s32 player_index = pvars->p1F8->p2D8->player_index;
        fps_cam_apply_to_scripted_mp(pvars->b200, player_index);
        camera_fov_set(player_index, 0, 0, vehicle_type2_camera_fov_degrees[pvars->zoomed] * 0.017453292f, 0.005f, 0.2f, 0.0f);
    }
}
/* localdecomp:end func_L39_0052CD40 */
