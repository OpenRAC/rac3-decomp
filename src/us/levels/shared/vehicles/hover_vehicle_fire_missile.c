#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_vehicles.h"
#include "structs/moby.h"
#include "structs/shared_vehicles_records.h"
#include "structs/vehicles_types.h"

/*
 * NTSC-U version of `hover_vehicle_fire_missile`. Constants changed from PAL to NTSC-U: 12 -> 15.
 */
/* localdecomp:start func_L39_00544EB0 */
#include "vu0.h"


__asm__(".extern D_L39_0024AFE8_00544EB0, 4");
extern f32 D_L39_0024AFE8_00544EB0;
extern f32 fast_atan2_us(f32, f32);
extern f32 vec_length_xy_us(void *);
extern void vec_scale_us(void *, void *, f32);
extern void moby_point_position_us(void *, s32, void *);
extern void matrix_transpose_rotation_us(void *, void *);
extern void vec4_transform_us(void *, void *, void *);
extern u8 *homing_l39_projectile_spawn_us(s32 a0, void *a1, void *a2, s32 a3, s32 a4, f32 f0, f32 f1, f32 f2, f32 f3);
extern s32 shot_event_send_us(void *, s32, void *, s32, void *);


/* Fires a shot from the moby toward the target a1: computes yaw and pitch from the offset, builds a
 * muzzle position from a matrix transform, spawns the shot with `homing_l39_projectile_spawn_us`, links it to the
 * weapon data and toggles the muzzle byte at 0x380. */
void hover_vehicle_fire_missile_us(struct Moby *a0, u8 *a1, u32 a2) {
    vu0_v4 pos;
    vu0_v4 d = {0.0f, 0.0f, 0.0f, 0.0f};
    vu0_v4 off;
    f32 m[16] __attribute__((aligned(16)));
    vu0_v4 o;
    struct HoverVehicleVars *s = a0->pvar;
    struct Moby *r;
    struct HoverVehicleFireMissileRecord *g;
    struct VehicleRecord *p;
    u8 *rot;
    f32 yaw;
    f32 pitch;

    if ((s32)((struct HoverVehicleDropBombRecord2 *)s->unk_384)->unk_2D8 == 0) {
        return;
    }
    vec_sub_ba(&d, a1, &a0->position);
    rot = a0->matrix;
    yaw = fast_atan2_us(d.x, d.y);
    pitch = -fast_atan2_us(vec_length_xy_us(&d), d.z);
    d = a0->matrix[0];
    vec_scale_us(&off, &s->drift_offset, 3.0f);
    vec_add_ab(&d, &d, &off);
    yaw = fast_atan2_us(d.x, d.y);
    pitch = -fast_atan2_us(vec_length_xy_us(&d), d.z);
    moby_point_position_us(a0, s->joint, &pos);
    matrix_transpose_rotation_us(m, rot);
    vec4_transform_us(&o, &s->drift_offset, m);
    r = homing_l39_projectile_spawn_us((s32)a0, &pos, a1, a2, 0, yaw, pitch, o.x, D_L39_0024AFE8_00544EB0);
    if (r == 0) {
        return;
    }
    r->guber = *((HoverVehicleVarsUnk384 *)s->unk_384)->unk_2D8;
    if (a2 == 0xFFFFFFFF) {
        g = s->unk_384;
        p = g->unk_2D8;
        if (p == 0) {
            p = g->unk_2DC;
        }
        if (p != 0) {
            ((HoverVehicleFireMissileVars *)r->pvar)->unk_60 = shot_event_send_us(p, 8, r, 0, a1);
        }
        s->timer_37E = 0xF;
    }
    s->joint ^= 1;
}
/* localdecomp:end func_L39_00544EB0 */
