#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_18.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_vehicles.h"
#include "structs/moby.h"
#include "vu0.h"

/*
 * NTSC-U version of `vehicle_fire_shot` in src/levels/shared/vehicles/vehicle_hover_bob.c: 0xF
 * frames for 0xC.
 */
/* localdecomp:start func_L18_00352678 */
extern u8 camera_forward_row_l18_us[];
extern u8 collision_hit_point_l18_us[];
extern u8 camera_up_row_l18_us[];
extern s32 level_current_us;
extern s32 D_001D545C_00352678;
__asm__(".extern D_001D545C_00352678, 4");
extern u8 annihilation_alt_scale_flag_us[];
extern f32 vehicle_shot_aim_lift_us;
__asm__(".extern D_L18_001DD3F0, 4");
extern f32 vehicle_shot_power_alt_scale_us;
__asm__(".extern D_L18_001DA930, 4");
extern f32 challenge_damage_scale_by_level_l18_us[];
extern void vec_scale_us(void *, void *, f32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern f32 dist2_xy(void *, void *);
extern f32 fast_atan2_us(f32, f32);
extern f32 vec_length_xy_us(void *);
extern void moby_point_position_us(void *, s32, void *);
extern void matrix_transpose_rotation_us(void *, void *);
extern void vec4_transform_us(void *, void *, void *);
extern s32 challenge_mode_active(void);
extern s32 vehicle_shot_l18_spawn_us(struct Moby *, void *, void *, u32, s32, f32, f32, f32, f32);

/* Fires one vehicle shot. Picks an aim point along the camera's forward row (lifted by an amount
   that depends on range when something is hit), launches the shot from the current muzzle joint
   with the vehicle's own forward speed, and swaps muzzles. A third argument of -1 also starts a
   15-frame cooldown. */
void vehicle_fire_shot_us(struct Moby *obj, f32 *vel, u32 a2) {
    vu0_v4 v0;
    vu0_v4 v10;
    vu0_v4 v20;
    vu0_v4 v30;
    vu0_v4 v40;
    vu0_v4 v50;
    vu0_v4 v60;
    vu0_v4 u70;
    vu0_v4 u80;
    vu0_v4 u90;
    struct VehicleVars *p;
    f32 f;
    f32 d;
    f32 yaw;
    f32 pitch;
    f32 k;
    u8 *rot;

    p = obj->pvar;
    *(vu0_q *)&v10 = 0;
    vec_scale_us(&v50, camera_forward_row_l18_us, 60.0f);
    vec_add_ab(&v30, &v50, &obj->position);
    if (coll_line_us(&obj->position, &v30, 0, obj, 0) != 0) {
        d = dist2_xy(&obj->position, collision_hit_point_l18_us);
        f = vehicle_shot_aim_lift_us;
        if (d < 130.0f) {
            f = f + f;
        } else if (d < 350.0f) {
            f = f * 1.5f;
        } else if (d < 2800.0f) {
            f = f * 1.25f;
        } else if (4096.0f < d) {
            f = 0.0f;
        }
        vec_scale_us(&v50, camera_up_row_l18_us, f);
        vec_add_ba(vel, &v50, vel);
    } else {
        vec_scale_us(&v50, camera_forward_row_l18_us, 60.0f);
        vec_add_ab(&v40, &v50, &v30);
        if (coll_line_us(&v30, &v40, 0, obj, 0) != 0) {
            if (dist2_xy(&v30, collision_hit_point_l18_us) < 4096.0f) {
                vec_scale_us(&v50, camera_forward_row_l18_us + 0x20, vehicle_shot_aim_lift_us * 0.4f);
                vec_add_ba(vel, &v50, vel);
            }
        }
    }
    vec_sub_ba(&v10, vel, &obj->position);
    rot = obj->matrix;
    k = 10.0f;
    fast_atan2_us(v10.x, v10.y);
    fast_atan2_us(vec_length_xy_us(&v10), v10.z);
    *(vu0_q *)&v10 = *(vu0_q *)rot;
    vec_scale_us(&v20, &p->drift_offset, 3.0f);
    vec_add_ab(&v10, &v10, &v20);
    yaw = fast_atan2_us(v10.x, v10.y);
    pitch = -fast_atan2_us(vec_length_xy_us(&v10), v10.z);
    moby_point_position_us(obj, p->joint, &v0);
    matrix_transpose_rotation_us(&v60, rot);
    vec4_transform_us(&v50, &p->drift_offset, &v60);
    if (level_current_us == 0x12 || level_current_us == 0x1A) {
        k = 50.0f;
    } else if (level_current_us == 0x14) {
        k = 150.0f;
    }
    if (challenge_mode_active() != 0) {
        if (D_001D545C_00352678 != 0x14) {
            if (D_001D545C_00352678 == 7 && annihilation_alt_scale_flag_us[0] != 0) {
                k = k * vehicle_shot_power_alt_scale_us;
            } else {
                k = k * challenge_damage_scale_by_level_l18_us[D_001D545C_00352678];
            }
        }
    }
    if (vehicle_shot_l18_spawn_us(obj, &v0, vel, a2, 0, yaw, pitch, v50.x, k) != 0) {
        if (a2 == 0xFFFFFFFF) {
            p->timer_37E = 0xF;
        }
        p->joint ^= 1;
    }
}
/* localdecomp:end func_L18_00352678 */
