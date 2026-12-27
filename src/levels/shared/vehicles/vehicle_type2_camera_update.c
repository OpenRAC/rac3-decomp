#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/globals_movie.h"
#include "structs/moby.h"

/* declared by functions of L39_0052CB90.c, which this file was cut from */
extern void camera_fov_set(s32, s32, s32, f32, f32, f32, f32);

/* localdecomp:start func_L39_0052CD40 */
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
    VehicleType2CameraPad *unk_2534;
    u8 pad2538[0x2544 - 0x2538];
    s32 unk_2544;
} VehicleType2CameraDriver;

typedef struct VehicleType2CameraSeat {
    u8 pad0[0x2D8];
    VehicleType2CameraDriver *driver;
} VehicleType2CameraSeat;

typedef struct VehicleType2CameraPvars {
    u8 pad0[0x1F0];
    s32 zoomed;
    u8 pad1F4[4];
    VehicleType2CameraSeat *unk_1F8;
    u8 pad1FC[4];
    u8 cam[1];
} VehicleType2CameraPvars;



extern struct MpPlayerSettings mp_player_settings;
extern u8 zero_vector[8];
extern f32 vehicle_type2_camera_eye_offset[] __attribute__((section(".sdata")));
extern f32 vehicle_type2_camera_fov_degrees[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024AAB0, 8");
__asm__(".extern D_L39_0024AAD8, 8");
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void fps_cam_update_mp(void *, void *, void *, void *, void *, s32, f32);
extern void fps_cam_apply_to_scripted_mp(void *, s32);

/*
 * Drives the vehicle camera from the driver's pad and, for a local driver, applies it and sets the
 * field of view. A press of pad bit 4 toggles between the two field-of-view angles. MATCH.
 */
void vehicle_type2_camera_update(struct Moby *moby) {
    VehicleType2CameraPvars *pvars = moby->pvar;
    VehicleType2CameraDriver *driver = pvars->unk_1F8->driver;
    u8 camera_option = mp_player_settings.time[driver->unk_2544];
    vu0_v4 camera_target;

    if (driver != 0 && (driver->unk_2534->pressed_buttons & 4) != 0) {
        pvars->zoomed ^= 1;
    }
    vec_rotate_by_matrix(&camera_target, vehicle_type2_camera_eye_offset, moby->matrix);
    vec_add_ba(&camera_target, &camera_target, &moby->position);
    fps_cam_update_mp(pvars->cam, driver->unk_2534, &camera_target, zero_vector, &camera_target, camera_option, 1.0f);
    if (driver->is_local != 0) {
        s32 player_index = pvars->unk_1F8->driver->player_index;
        fps_cam_apply_to_scripted_mp(pvars->cam, player_index);
        camera_fov_set(player_index, 0, 0, vehicle_type2_camera_fov_degrees[pvars->zoomed] * 0.017453292f, 0.005f, 0.2f, 0.0f);
    }
}
/* localdecomp:end func_L39_0052CD40 */
