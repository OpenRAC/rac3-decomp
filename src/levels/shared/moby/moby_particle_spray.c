#include "common.h"

/* localdecomp:start func_L02_003E2E38 */
#include "vu0.h"


typedef int Q_003E2E38 __attribute__((mode(TI)));

extern s32 D_L02_001D673C;
extern void func_L01_00443B88(void *, f32, f32);
extern void func_L02_00428520(void *, void *, f32, f32, f32);
extern void func_0038D000(void *, void *, void *);
extern f32 func_003824E0(f32, f32);
extern s32 func_0038DBD8(f32, s32, s32);
extern void func_L01_00463378(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern u8 *func_L01_004713C8(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);

/* Sprays count particles from a point on the moby (or a world point), scattered by spread, with
   the moby's frame applied to the velocity and a downward pull; color_set picks the color range. */
void func_L02_003E2E38(u8 *moby, u8 *point, f32 spread, u8 *velocity, s32 count, u8 color_set, s32 world_point, f32 velocity_spread, f32 size, f32 fall, f32 life_scale) {
    vu0_v4 spawn_pos;
    vu0_v4 particle_vel;
    vu0_v4 accel;
    f32 life;
    f32 r2;
    s32 hold_frames;
    s32 fade_frames;
    u32 start_color;
    u32 end_color;
    s32 i;
    f32 gravity = fall * 0.00040000002f;
    s32 fl = 0x1003C;

    for (i = 0; i < count; i++) {
        if (world_point == 0) {
            func_L01_00443B88(&spawn_pos, 0.0f, spread);
            vec_add_ab(&spawn_pos, &spawn_pos, point);
            func_L02_00428520(moby, &spawn_pos, spawn_pos.x, spawn_pos.y, spawn_pos.z);
        } else {
            *(Q_003E2E38 *)&spawn_pos = *(Q_003E2E38 *)point;
        }
        func_L01_00443B88(&particle_vel, 0.0f, velocity_spread);
        vec_add_ab(&particle_vel, &particle_vel, velocity);
        func_0038D000(&particle_vel, &particle_vel, moby + 0xC0);
        life = life_scale * func_003824E0(0.5f, 1.5f);
        fade_frames = (s32)((life * 10.0f * 5.0f + 2.0f) / 6.0f);
        hold_frames = (s32)((life * 40.0f * 5.0f + 2.0f) / 6.0f);
        r2 = func_003824E0(0.1f, 0.4f);
        qzero(&accel);
        particle_vel.w = size * r2;
        accel.z = -gravity * (f32)(fade_frames + hold_frames + fade_frames);
        vec_add_ab(&accel, &accel, &particle_vel);
        switch (color_set) {
        case 1:
            start_color = func_0038DBD8(func_003824E0(0.0f, 1.0f), 0x80102040, 0x801010A0);
            end_color = func_0038DBD8(func_003824E0(0.0f, 1.0f), 0x00102040, 0x001010A0);
            break;
        case 3:
            start_color = func_0038DBD8(func_003824E0(0.0f, 1.0f), 0x80201608, 0x80402510);
            end_color = func_0038DBD8(func_003824E0(0.0f, 1.0f), 0x00201608, 0x00402510);
            break;
        case 2:
            start_color = func_0038DBD8(func_003824E0(0.0f, 1.0f), 0x80104010, 0x8020A020);
            end_color = func_0038DBD8(func_003824E0(0.0f, 1.0f), 0x00104010, 0x0020A020);
            break;
        case 0:
        default:
            start_color = func_0038DBD8(func_003824E0(0.0f, 1.0f), 0x80004080, 0x80408080);
            end_color = func_0038DBD8(func_003824E0(0.0f, 1.0f), 0x00004080, 0x00408080);
            break;
        }
        if (D_L02_001D673C == 0) {
            func_L01_00463378(&spawn_pos, &particle_vel, &accel, start_color, end_color, fade_frames, hold_frames, fade_frames, fl);
        } else {
            u32 a0 = start_color >> 24;
            u32 a1 = end_color >> 24;
            start_color &= 0xFFFFFF;
            func_L01_004713C8(&spawn_pos, &particle_vel, fade_frames, start_color, 0, a0, a1, 210000.0f, 0.0f, 0.0020000001f, 0x1003C);
        }
    }
}
/* localdecomp:end func_L02_003E2E38 */
