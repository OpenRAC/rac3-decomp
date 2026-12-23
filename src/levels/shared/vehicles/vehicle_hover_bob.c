#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_18.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_18.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/vehicles/vehicle_hover_bob.h"
#include "vu0.h"

typedef int Quad_3543C8 __attribute__((mode(TI)));
typedef struct VehicleMoby {
    u8 pad0[0x10];
    Quad_3543C8 pos;
    u8 pad20[4];
    u8 *def;
    u8 pad28[0xC];
    u16 flags;
    u8 pad36[0x32];
    u8 *vars;
    u8 pad6C[0x2A];
    u16 timer;
    s32 w98;
    u8 pad9C[0xC];
    u8 alpha;
    u8 padA9[0x13];
    u8 state;
    u8 padBD[0x33];
    Quad_3543C8 pos2;
} VehicleMoby;
typedef struct VehiclePvars {
    u8 pad0[0x30];
    f32 hp;
    s16 maxhp;
    s16 hurt;
    u8 pad38[0x48];
    s32 w80;
    u8 pad84[0x2FE];
    u8 b382;
    u8 pad383[0x7D];
    Quad_3543C8 q400;
    Quad_3543C8 q410;
} VehiclePvars;

/* localdecomp:start func_L18_00353138 */
typedef int Q_00353138 __attribute__((mode(TI)));

typedef struct HoverBobHeroData {
    u8 pad0[0x19E0];
    void *x19E0;
    u8 pad19E4[0x25C4 - 0x19E4];
    s32 x25C4;
} HoverBobHeroData;

extern HoverBobHeroData hero;
extern f32 angle_add(f32, f32);
extern f32 fast_sin(f32);
extern void vec_scale(void *, void *, f32);
extern void moby_wobble(void *, void *, void *, f32, f32, f32);
extern void moby_wobble_rows(void *, void *, void *, f32, f32, f32);

/* Idle hover motion of the rideable vehicle: advances a bob phase and offsets the vehicle by up
   to 0.02. With pvar +0x3BC set it bobs along z and wobbles its angles (restoring them toward
   their old values while the hero is riding it); otherwise it bobs along the vector at pvar
   +0x3C0 from the anchor at +0x420 and wobbles its rotation rows. */
void vehicle_hover_bob(void *moby_arg) {
    u8 *moby = moby_arg;
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 bob_offset[4];
    f32 phase;
    f32 bob;

    phase = angle_add(*(f32 *)(pvars + 0x358), 0.024434611f);
    *(f32 *)(pvars + 0x358) = phase;
    bob = fast_sin(phase) * 0.02f;
    *(f32 *)(pvars + 0x35C) = bob;
    if (*(s32 *)(pvars + 0x3BC) != 0) {
        *(f32 *)(moby + 0x18) = *(f32 *)(pvars + 0x368) + bob;
        *(Q_00353138 *)bob_offset = *(Q_00353138 *)(moby + 0xF0);
        moby_wobble(moby, pvars + 0x360, pvars + 0x364, 0.02617994f, 0.009773845f, 0.04468043f);
        if (hero.x25C4 == 0x31 && hero.x19E0 == moby) {
            *(f32 *)(moby + 0xF0) = angle_add(*(f32 *)(moby + 0xF0), bob_offset[0]);
            *(f32 *)(moby + 0xF4) = angle_add(*(f32 *)(moby + 0xF4), bob_offset[1]);
        }
    } else {
        vec_scale(bob_offset, pvars + 0x3C0, bob);
        vec_add_ab(moby + 0x10, pvars + 0x420, bob_offset);
        moby_wobble_rows(moby, pvars + 0x360, pvars + 0x364, 0.02617994f, 0.009773845f, 0.04468043f);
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
extern void vec_scale(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern f32 dist2_xy(void *, void *);
extern f32 fast_atan2(f32, f32);
extern f32 vec_length_xy(void *);
extern void moby_point_position(void *, s32, void *);
extern void matrix_transpose_rotation(void *, void *);
extern void vec4_transform(void *, void *, void *);
extern s32 challenge_mode_active(void);
extern s32 vehicle_shot_l18_spawn(u8 *, void *, void *, u32, s32, f32, f32, f32, f32);

/* Fires one vehicle shot. Picks an aim point along the camera's forward row (lifted by an amount
   that depends on range when something is hit), launches the shot from the current muzzle joint
   with the vehicle's own forward speed, and swaps muzzles. A third argument of -1 also starts a
   12-frame cooldown. */
void vehicle_fire_shot(u8 *moby, f32 *aim_point, u32 a2) {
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
    u8 *pvars;
    f32 lift;
    f32 hit_dist_sq;
    f32 yaw;
    f32 pitch;
    f32 shot_power;
    u8 *forward_row;

    pvars = *(u8 **)(moby + 0x68);
    *(vu0_q *)&aim_dir = 0;
    vec_scale(&scratch, camera_forward_row_l18, 60.0f);
    vec_add_ab(&near_point, &scratch, moby + 0x10);
    if (coll_line(moby + 0x10, &near_point, 0, moby, 0) != 0) {
        hit_dist_sq = dist2_xy(moby + 0x10, collision_hit_point);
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
    vec_sub_ba(&aim_dir, aim_point, moby + 0x10);
    forward_row = moby + 0xC0;
    /* The last argument of the shot (probably its damage): raised on levels 0x12, 0x1A and 0x14
       and scaled per level in challenge mode. */
    shot_power = 10.0f;
    fast_atan2(aim_dir.x, aim_dir.y);
    fast_atan2(vec_length_xy(&aim_dir), aim_dir.z);
    *(vu0_q *)&aim_dir = *(vu0_q *)forward_row;
    vec_scale(&velocity_lead, pvars + 0x290, 3.0f);
    vec_add_ab(&aim_dir, &aim_dir, &velocity_lead);
    yaw = fast_atan2(aim_dir.x, aim_dir.y);
    pitch = -fast_atan2(vec_length_xy(&aim_dir), aim_dir.z);
    moby_point_position(moby, pvars[0x380], &muzzle_pos);
    matrix_transpose_rotation(&v60, forward_row);
    vec4_transform(&scratch, pvars + 0x290, &v60);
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
            *(s16 *)(pvars + 0x37E) = 0xC;
        }
        pvars[0x380] ^= 1;
    }
}
/* localdecomp:end func_L18_00353280 */

/* localdecomp:start func_L18_00353658 */
extern void vec_scale(void *, void *, f32);
extern void reticle_marker_add(s32, u8 *, s32, f32 *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern void rumble_start_id(s32, s32);
extern void vehicle_fire_shot(u8 *, f32 *, u32);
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
void vehicle_weapon_update(u8 *moby) {
    f32 aim_point[4];
    u8 *pvars;
    u8 *pad;
    s32 rumble_id;
    s32 count;
    s32 timer;

    pad = hero_pad;
    *(s32 *)(moby + 0x98) = 0;
    pvars = *(u8 **)(moby + 0x68);
    vec_scale(aim_point, Ent_00353658(0x380), 250.0f);
    vec_add_ab(aim_point, aim_point, moby + 0x10);
    reticle_marker_add(0, moby, 0xFF0FFF0F, aim_point, 0x23, -1, 4, 1.0f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
    if (*(s32 *)(pvars + 0x3D4) > 0) {
        *(s32 *)(pvars + 0x3E4) = *(s32 *)(pvars + 0x3E4) + 1;
        if (*(s32 *)(pvars + 0x3E4) >= 0xB) {
            *(s32 *)(pvars + 0x3E4) = 0xA;
        }
    } else {
        *(s32 *)(pvars + 0x3E4) = 0;
    }
    if ((*(s32 *)(pad + 0x1A0) & 0x28) != 0 && *(s16 *)(pvars + 0x37E) == 0 && *(s32 *)(pvars + 0x3D4) > 0 && *(s32 *)(pvars + 0x3E4) >= 3) {
        rumble_id = vehicle_fire_rumble_id;
        *(s32 *)(pvars + 0x3D8) = 0x15;
        rumble_start_id(rumble_id, 0);
        vehicle_fire_shot(moby, aim_point, 0xFFFFFFFF);
    }
    timer_tick_short(pvars + 0x37E);
    timer = *(s32 *)(pvars + 0x3D8) - 1;
    *(s32 *)(pvars + 0x3D8) = timer;
    if (timer <= 0) {
        count = *(s32 *)(pvars + 0x3D4);
        if (count < 8) {
            *(s32 *)(pvars + 0x3D8) = 0x15;
            *(s32 *)(pvars + 0x3D4) = count + 1;
        }
    }
    *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
}
/* localdecomp:end func_L18_00353658 */
