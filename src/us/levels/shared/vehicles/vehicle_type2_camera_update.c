#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_movie.h"
#include "structs/moby.h"

extern void camera_fov_set_us(s32, s32, s32, f32, f32, f32, f32);

/* localdecomp:start func_L39_0052C7E0 */
#include "vu0.h"

typedef struct VehicleType2CameraPad {
    u8 pad0[0x1A4];
    u32 unk_1A4;
} VehicleType2CameraPad;

typedef struct VehicleType2CameraDriver {
    u8 pad0[0x1A14];
    u8 is_local;
    u8 pad1A15[0x24C9 - 0x1A15];
    u8 unk_24C9;
    u8 pad24CA[0x2534 - 0x24CA];
    VehicleType2CameraPad *unk_2534;
    u8 pad2538[0x2544 - 0x2538];
    s32 unk_2544;
} VehicleType2CameraDriver;

typedef struct VehicleType2CameraSeat {
    u8 pad0[0x2D8];
    VehicleType2CameraDriver *unk_2D8;
} VehicleType2CameraSeat;

typedef struct VehicleType2CameraPvars {
    u8 pad0[0x1F0];
    s32 zoomed;
    u8 pad1F4[4];
    VehicleType2CameraSeat *unk_1F8;
    u8 pad1FC[4];
    u8 cam[1];
} VehicleType2CameraPvars;



extern struct MpPlayerSettings mp_player_settings_us;
extern u8 zero_vector_mp_us[8];
extern f32 vehicle_type2_camera_eye_offset_us[] __attribute__((section(".sdata")));
extern f32 vehicle_type2_camera_fov_degrees_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024ABC0, 8");
__asm__(".extern D_L39_0024ABE8, 8");
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern void fps_cam_update_mp_us(void *, void *, void *, void *, void *, s32, f32);
extern void fps_cam_apply_to_scripted_mp(void *, s32);

/*
 * Drives the vehicle camera from the driver's pad and, for a local driver, applies it and sets the
 * field of view. A press of pad bit 4 toggles between the two field-of-view angles. MATCH.
 */
void vehicle_type2_camera_update_us(struct Moby *self) {
    VehicleType2CameraPvars *o = self->pvar;
    VehicleType2CameraDriver *m = o->unk_1F8->unk_2D8;
    u8 b = mp_player_settings_us.time[m->unk_2544];
    vu0_v4 v;

    if (m != 0 && (m->unk_2534->unk_1A4 & 4) != 0) {
        o->zoomed ^= 1;
    }
    vec_rotate_by_matrix_us(&v, vehicle_type2_camera_eye_offset_us, self->matrix);
    vec_add_ba(&v, &v, &self->position);
    fps_cam_update_mp_us(o->cam, m->unk_2534, &v, zero_vector_mp_us, &v, b, 1.0f);
    if (m->is_local != 0) {
        s32 c = o->unk_1F8->unk_2D8->unk_24C9;
        fps_cam_apply_to_scripted_mp(o->cam, c);
        camera_fov_set_us(c, 0, 0, vehicle_type2_camera_fov_degrees_us[o->zoomed] * DEG_TO_RAD(1.0f), 0.005f, 0.2f, 0.0f);
    }
}
/* localdecomp:end func_L39_0052C7E0 */
