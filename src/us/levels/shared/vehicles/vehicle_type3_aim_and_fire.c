#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/shared_vehicles_records.h"
#include "structs/moby.h"
#include "structs/vehicles_types.h"

/*
 * NTSC-U version of `vehicle_type3_aim_and_fire`. Constants changed from PAL to NTSC-U: 0.94 ->
 * 0.783333; 0.008 -> 0.00555556; 50 -> 60.
 */
/* localdecomp:start func_L39_00532968 */
#include "vu0.h"


__asm__(".extern D_L39_0024AE00, 4");
extern f32 vehicle_type3_yaw_rate_us;
__asm__(".extern D_L39_0024AE04, 4");
extern f32 vehicle_type3_yaw_limit_us;
__asm__(".extern D_L39_0024AE08, 4");
extern f32 vehicle_type3_pitch_max_us;
__asm__(".extern D_L39_0024AE0C, 4");
extern f32 vehicle_type3_pitch_min_us;
__asm__(".extern D_L39_0024AE10, 4");
extern f32 vehicle_type3_pitch_rate_us;
extern f32 angle_add_us(f32, f32);
extern void quat_from_axis_rotation_us(void *, s32, f32);
extern void vec_scale_us(void *, void *, f32);
extern s32 timer_tick_us(void *);
extern void moby_joint_matrix_us(void *, s32, void *);
extern s32 projectile_path_trace_us(f32, void *, void *, void *, void *, void *, void *, s32, s32, s32, s32);
extern u8 *moby_1090_piece_spawn_us(s32, void *, void *, s32, s32, s32);
extern s32 shot_event_send_us(void *, s32, void *, s32, void *);


/* Steers a turret-like moby from the pad stick values of its rider: updates two clamped angles,
 * rebuilds their rotation quaternions, then calls `projectile_path_trace_us` from a joint matrix and fires
 * `shot_event_send_us` when the fire button bits are set and the cooldown is over. */
void vehicle_type3_aim_and_fire_us(struct Moby *a0) {
    struct VehicleType3AimRecord *p = a0->pvar;
    struct VehicleRecord *g = ((VehicleType3VarsVehicle *)p->unk_160)->driver;
    vu0_q mtx[4];
    vu0_q pos[1];
    vu0_q dir;
    f32 v;
    f32 r;
    f32 k;
    u8 *q;

    v = ((VehicleRecordUnk2534 *)g->unk_2534)->stick;
    v = v * fabs_asm(v);
    r = angle_add_us(p->angle, v * vehicle_type3_yaw_rate_us);
    k = vehicle_type3_yaw_limit_us;
    p->angle = r;
    if (r > k) {
        p->angle = k;
    }
    if (p->angle < -vehicle_type3_yaw_limit_us) {
        p->angle = -vehicle_type3_yaw_limit_us;
    }
    quat_from_axis_rotation_us(p->unk_80, 2, p->angle);

    v = ((VehicleRecordUnk2534 *)g->unk_2534)->stick2;
    if (fabs_asm(v) < 0.07f) {
        v = 0.0f;
    } else {
        v = (v - 0.07f) / 0.93f;
    }
    v = v * fabs_asm(v);
    r = angle_add_us(p->angle2, v * vehicle_type3_pitch_rate_us);
    k = vehicle_type3_pitch_max_us;
    p->angle2 = r;
    if (r > k) {
        p->angle2 = k;
    }
    if (p->angle2 < vehicle_type3_pitch_min_us) {
        p->angle2 = vehicle_type3_pitch_min_us;
    }
    q = &p->unk_C0[96];
    quat_from_axis_rotation_us(p->unk_C0, 1, p->angle2);

    moby_joint_matrix_us(a0, 2, mtx);
    pos[0] = mtx[3];
    vec_scale_us(&dir, mtx, 0.783333361f);
    p->unk_164 = projectile_path_trace_us(0.00555555569f, g, pos, &dir, q, p->unk_130, a0, 0, 0, 0, 0);
    timer_tick_us(&p->unk_168);
    if (p->unk_168 <= 0) {
        if ((((struct VehicleType0DriverFireRecord *)g->unk_2534)->unk_1A4 & 0x28) != 0) {
            shot_event_send_us(g, 5, moby_1090_piece_spawn_us((s32)a0, pos, &dir, 0, (s32)a0, (s32)g), 0, q);
            p->unk_168 = 0x3C;
        }
    }
}
/* localdecomp:end func_L39_00532968 */
