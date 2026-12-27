#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_18.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_18.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/vehicles/vehicle_hover_bob.h"
#include "pvars/shared_vehicles.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/pad.h"
#include "structs/weapon.h"


/* localdecomp:start func_L18_00353138 */


extern struct Hero hero;
extern f32 angle_add(f32, f32);
extern f32 fast_sin(f32);
extern void vec_scale(void *, void *, f32);
extern void moby_wobble(void *, void *, void *, f32, f32, f32);
extern void moby_wobble_rows(void *, void *, void *, f32, f32, f32);

/*
 * Idle hover motion of the rideable vehicle: advances a bob phase and offsets the vehicle by up to
 * 0.02. With pvar +0x3BC set it bobs along z and wobbles its angles (restoring them toward their
 * old values while the hero is riding it); otherwise it bobs along the vector at pvar +0x3C0 from
 * the anchor and wobbles its rotation rows.
 */
void vehicle_hover_bob(void *moby_arg) {
    struct Moby *moby = moby_arg;
    struct VehicleHoverBobVars *pvars = moby->pvar;
    f32 bob_offset[4];
    f32 phase;
    f32 bob;

    phase = angle_add(pvars->phase, 0.024434611f);
    pvars->phase = phase;
    bob = fast_sin(phase) * 0.02f;
    pvars->bob = bob;
    if (pvars->unk_3BC != 0) {
        moby->position.z = pvars->unk_368 + bob;
        *(vu0_q *)bob_offset = *(vu0_q *)&moby->rotation;
        moby_wobble(moby, pvars->unk_360, pvars->unk_364, 0.02617994f, 0.009773845f, 0.04468043f);
        if (hero.state == 0x31 && hero.vehicle_moby == moby) {
            moby->rotation.x = angle_add(moby->rotation.x, bob_offset[0]);
            moby->rotation.y = angle_add(moby->rotation.y, bob_offset[1]);
        }
    } else {
        vec_scale(bob_offset, &pvars->unk_3C0, bob);
        vec_add_ab(&moby->position, &pvars->unk_420, bob_offset);
        moby_wobble_rows(moby, pvars->unk_360, pvars->unk_364, 0.02617994f, 0.009773845f, 0.04468043f);
    }
}
/* localdecomp:end func_L18_00353138 */

/* localdecomp:start func_L18_00353280 */
extern u8 camera_forward_row_l18[];
extern u8 collision_hit_point[];
extern u8 camera_up_row_l18[];
extern s32 level_current;
extern s32 level_current_00353280;
__asm__(".extern D_001D545C_00353280, 4");
extern u8 annihilation_alt_scale_flag[];
extern f32 vehicle_shot_aim_lift;
__asm__(".extern D_L18_001DD3B0, 4");
extern f32 vehicle_shot_power_alt_scale;
__asm__(".extern D_L18_001DA8F0, 4");
extern f32 challenge_damage_scale_by_level[];
extern s32 coll_line(void *, void *, s32, void *, s32);
extern f32 dist2_xy(void *, void *);
extern f32 fast_atan2(f32, f32);
extern f32 vec_length_xy(void *);
extern void moby_point_position(void *, s32, void *);
extern void matrix_transpose_rotation(void *, void *);
extern void vec4_transform(void *, void *, void *);
extern s32 challenge_mode_active(void);
extern s32 vehicle_shot_l18_spawn(struct Moby *, void *, void *, u32, s32, f32, f32, f32, f32);

/* Fires one vehicle shot. Picks an aim point along the camera's forward row (lifted by an amount
   that depends on range when something is hit), launches the shot from the current muzzle joint
   with the vehicle's own forward speed, and swaps muzzles. A third argument of -1 also starts a
   12-frame cooldown. */
void vehicle_fire_shot(struct Moby *moby, f32 *aim_point, u32 a2) {
    vu0_v4 muzzle_pos;
    vu0_v4 aim_dir;
    vu0_v4 velocity_lead;
    vu0_v4 near_point;
    vu0_v4 far_point;
    vu0_v4 scratch;
    vu0_v4 v60;
    vu0_v4 u70;
    vu0_v4 u80;
    vu0_v4 u90;
    struct VehicleVars *pvars;
    f32 lift;
    f32 hit_dist_sq;
    f32 yaw;
    f32 pitch;
    f32 shot_power;
    u8 *forward_row;

    pvars = moby->pvar;
    *(vu0_q *)&aim_dir = 0;
    vec_scale(&scratch, camera_forward_row_l18, 60.0f);
    vec_add_ab(&near_point, &scratch, &moby->position);
    if (coll_line(&moby->position, &near_point, 0, moby, 0) != 0) {
        hit_dist_sq = dist2_xy(&moby->position, collision_hit_point);
        lift = vehicle_shot_aim_lift;
        if (hit_dist_sq < 130.0f) {
            lift = lift + lift;
        } else if (hit_dist_sq < 350.0f) {
            lift = lift * 1.5f;
        } else if (hit_dist_sq < 2800.0f) {
            lift = lift * 1.25f;
        } else if (4096.0f < hit_dist_sq) {
            lift = 0.0f;
        }
        vec_scale(&scratch, camera_up_row_l18, lift);
        vec_add_ba(aim_point, &scratch, aim_point);
    } else {
        vec_scale(&scratch, camera_forward_row_l18, 60.0f);
        vec_add_ab(&far_point, &scratch, &near_point);
        if (coll_line(&near_point, &far_point, 0, moby, 0) != 0) {
            if (dist2_xy(&near_point, collision_hit_point) < 4096.0f) {
                vec_scale(&scratch, camera_forward_row_l18 + 0x20, vehicle_shot_aim_lift * 0.4f);
                vec_add_ba(aim_point, &scratch, aim_point);
            }
        }
    }
    vec_sub_ba(&aim_dir, aim_point, &moby->position);
    forward_row = moby->matrix;
    /* The last argument of the shot (probably its damage): raised on levels 0x12, 0x1A and 0x14
       and scaled per level in challenge mode. */
    shot_power = 10.0f;
    fast_atan2(aim_dir.x, aim_dir.y);
    fast_atan2(vec_length_xy(&aim_dir), aim_dir.z);
    *(vu0_q *)&aim_dir = *(vu0_q *)forward_row;
    vec_scale(&velocity_lead, &pvars->drift_offset, 3.0f);
    vec_add_ab(&aim_dir, &aim_dir, &velocity_lead);
    yaw = fast_atan2(aim_dir.x, aim_dir.y);
    pitch = -fast_atan2(vec_length_xy(&aim_dir), aim_dir.z);
    moby_point_position(moby, pvars->joint, &muzzle_pos);
    matrix_transpose_rotation(&v60, forward_row);
    vec4_transform(&scratch, &pvars->drift_offset, &v60);
    if (level_current == 0x12 || level_current == 0x1A) {
        shot_power = 50.0f;
    } else if (level_current == 0x14) {
        shot_power = 150.0f;
    }
    if (challenge_mode_active() != 0) {
        if (level_current_00353280 != 0x14) {
            if (level_current_00353280 == 7 && annihilation_alt_scale_flag[0] != 0) {
                shot_power = shot_power * vehicle_shot_power_alt_scale;
            } else {
                shot_power = shot_power * challenge_damage_scale_by_level[level_current_00353280];
            }
        }
    }
    if (vehicle_shot_l18_spawn(moby, &muzzle_pos, aim_point, a2, 0, yaw, pitch, scratch.x, shot_power) != 0) {
        if (a2 == 0xFFFFFFFF) {
            pvars->timer_37E = 0xC;
        }
        pvars->joint ^= 1;
    }
}
/* localdecomp:end func_L18_00353280 */

/* localdecomp:start func_L18_00353658 */
extern void reticle_marker_add(s32, u8 *, s32, f32 *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern void rumble_start_id(s32, s32);
extern void vehicle_fire_shot(struct Moby *, f32 *, u32);
extern s32 timer_tick_short(u8 *);
extern u8 game_camera_block_l18[];
extern u8 *hero_pad;
extern s32 vehicle_fire_rumble_id;
__asm__(".extern D_L18_001DD320, 4");

/* Returns the address at the given byte offset into the camera block `game_camera_block_l18`. */
static __inline__ u8 *Ent_00353658(s32 off) {
    return game_camera_block_l18 + off;
}

/* Weapon control while the vehicle is ridden: places the reticle 250 units along the camera's
   forward row, and fires when a fire button is held, the cooldown is over and the charge count
   is positive. The count at pvar +0x3D4 climbs by one every 21 frames up to 8. Collision is
   switched off while this runs. */
void vehicle_weapon_update(struct Moby *moby) {
    f32 aim_point[4];
    struct VehicleVars *pvars;
    struct Pad *pad;
    s32 rumble_id;
    s32 count;
    s32 timer;

    pad = hero_pad;
    moby->collision = 0;
    pvars = moby->pvar;
    vec_scale(aim_point, Ent_00353658(0x380), 250.0f);
    vec_add_ab(aim_point, aim_point, &moby->position);
    reticle_marker_add(0, moby, 0xFF0FFF0F, aim_point, 0x23, -1, 4, 1.0f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
    if (pvars->count > 0) {
        pvars->unk_3E4 = pvars->unk_3E4 + 1;
        if (pvars->unk_3E4 >= 0xB) {
            pvars->unk_3E4 = 0xA;
        }
    } else {
        pvars->unk_3E4 = 0;
    }
    if ((pad->held & 0x28) != 0 && pvars->timer_37E == 0 && pvars->count > 0 && pvars->unk_3E4 >= 3) {
        rumble_id = vehicle_fire_rumble_id;
        pvars->timer_3D8 = 0x15;
        rumble_start_id(rumble_id, 0);
        vehicle_fire_shot(moby, aim_point, 0xFFFFFFFF);
    }
    timer_tick_short(&pvars->timer_37E);
    timer = pvars->timer_3D8 - 1;
    pvars->timer_3D8 = timer;
    if (timer <= 0) {
        count = pvars->count;
        if (count < 8) {
            pvars->timer_3D8 = 0x15;
            pvars->count = count + 1;
        }
    }
    moby->collision = moby->pclass->collision;
}
/* localdecomp:end func_L18_00353658 */
