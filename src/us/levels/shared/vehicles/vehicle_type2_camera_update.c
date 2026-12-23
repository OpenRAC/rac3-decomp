#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0052CD40 (src/levels/shared/L39_0052CD40.c) */
extern void func_0037E568(s32, s32, s32, f32, f32, f32, f32);

/* localdecomp:start func_L39_0052C7E0 */
/* Log: needs --flags=-mvu0-use-vf0-vf2 --mode S --as ps2as. $gp slots `vehicle_type2_camera_eye_offset_us`/`vehicle_type2_camera_fov_degrees_us` need section(".sdata")
   plus '.extern X, 8'; globals reached by adjacent lui/addiu are declared u8[8] (ps2as 'la' macro; unsized gave hoisted lui).
   vec_add_ba(&v, &v, &self->v10) matches the VU0 sequence (vec_add_ab gave 2 diff). MATCH. */
#include "vu0.h"

typedef struct VehicleType2CameraPad {
    u8 pad0[0x1A4];
    u32 w1A4;
} VehicleType2CameraPad;

typedef struct VehicleType2CameraDriver {
    u8 pad0[0x1A14];
    u8 b1A14;
    u8 pad1A15[0x24C9 - 0x1A15];
    u8 b24C9;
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
    s32 w1F0;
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

extern VehicleType2CameraOptions mp_player_settings_us;
extern u8 zero_vector_mp_us[8];
extern f32 vehicle_type2_camera_eye_offset_us[] __attribute__((section(".sdata")));
extern f32 vehicle_type2_camera_fov_degrees_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024ABC0, 8");
__asm__(".extern D_L39_0024ABE8, 8");
extern void func_003888C8(void *, void *, void *);
extern void func_0037E568(s32, s32, s32, f32, f32, f32, f32);
extern void fps_cam_update_mp(void *, void *, void *, void *, void *, s32, f32);
extern void fps_cam_apply_to_scripted_mp(void *, s32);

void vehicle_type2_camera_update(VehicleType2CameraMoby *self) {
    VehicleType2CameraPvars *o = self->p68;
    VehicleType2CameraDriver *m = o->p1F8->p2D8;
    u8 b = mp_player_settings_us.bA4[m->w2544];
    vu0_v4 v;

    if (m != 0 && (m->p2534->w1A4 & 4) != 0) {
        o->w1F0 ^= 1;
    }
    func_003888C8(&v, vehicle_type2_camera_eye_offset_us, self->bC0);
    vec_add_ba(&v, &v, &self->v10);
    fps_cam_update_mp(o->b200, m->p2534, &v, zero_vector_mp_us, &v, b, 1.0f);
    if (m->b1A14 != 0) {
        s32 c = o->p1F8->p2D8->b24C9;
        fps_cam_apply_to_scripted_mp(o->b200, c);
        func_0037E568(c, 0, 0, vehicle_type2_camera_fov_degrees_us[o->w1F0] * 0.017453292f, 0.005f, 0.2f, 0.0f);
    }
}
/* localdecomp:end func_L39_0052C7E0 */
