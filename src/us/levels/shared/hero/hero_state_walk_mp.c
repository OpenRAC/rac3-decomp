#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

#include "vu0.h"
#include "structs/hero_types.h"
extern u8 hero_value_decode_table_us[];
extern s32 hero_stop_at_ledge_mp(void *, f32, f32, f32);
extern void hero_turn_towards_mp_us(void *, s32, f32, f32, f32);
extern void hero_approach_speed_mp(void *, f32, f32);
extern void hero_apply_gravity_mp(void *, void *, void *, f32);
extern void hero_wall_collide_mp_us(void *, s32);
extern void hero_slide_off_steep_mp_us(void *);

/* localdecomp:start func_L39_00649380 */
#include "vu0.h"


extern void hero_water_wake_mp_us(u8 *state, s32 period, s32 threshold);
extern void hero_water_drips_mp_us(u8 *state, s32 period, s32 threshold);
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern s32 hero_held_item_mp(void *);
extern f32 pad_stick_angle_back(s32, s32);
extern f32 angle_between_us(f32, f32);
extern void hero_stick_move_scaled_mp_us(void *);
extern void func_L31_004F0040_00649380(void *, f32, f32);
extern f32 hero_forward_component_mp(void *, void *);
extern void hero_strafe_update_mp(u8 *g);
extern void hero_turn_mp_us(void *);
extern void hero_joint_lean_mp_us(void *);
extern void func_L30_004F0888_00649380(void *);
extern void hero_set_velocity_mp(u8 *self, f32 angle);
extern void hero_set_velocity_along_mp(void *, void *);

/* reads a protected 32-bit value stored as an index byte at q */
static __inline__ u32 get_state_0064BC28(u8 *q) {
    u32 dec;

    if (*q == 0) {
        dec = 0;
    } else {
        HeroWalkDecodeBuffer buf;
        u32 a;
        u32 b;
        s32 n;
        s32 k;
        s32 m;
        s32 i;
        u8 *d;

        n = *q;
        k = ((u32)q - n) & 7;
        m = n + 1;
        d = buf.b;
        for (i = 0; i < 40; i += 5) {
            *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
        }
        a = buf.w[0] ^ (u32)q;
        b = buf.w[1] ^ a;
        buf.w[0] = a;
        buf.w[1] = b;
        dec = b;
    }
    return dec;
}

/* State handler for walking: makes water effects, detects a sharp turn-around, turns and
   accelerates the hero according to the stick and camera mode, and moves him. */
void hero_state_walk_mp_us(HeroWalkView *s) {
    s32 c;
    f32 d;
    f32 scale;
    f32 a0;
    f32 a1;
    f32 r;

    c = 0;
    d = s->ground_z_2C0 - s->unk_A8;
    if (s->in_water_frames != 0 && d < 0.25f) {
        c = 1;
    }
    if (d < 0.5f || c != 0) {
        if (NTSC_FRAME_TIME < s->flat_speed) {
            hero_water_wake_mp_us((u8 *)s, 0, 2);
        }
        if (0.008333334f < s->flat_speed) {
            hero_water_drips_mp_us((u8 *)s, 2, 4);
        }
    }
    if (!((s->lockon_strafing != 0 ||
         (s->look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, s->unk_2534) != 0 &&
          hero_held_item_mp(s) != 10)) &&
        (get_state_0064BC28(&s->state) ^ 0x10) != 0)) {
        f32 x;

        if (s->flat_speed < 0.028333336f) {
            s->run_turning = 1;
            if (DEG_TO_RAD(120.0f) < fabs_asm(s->yaw_error) && s->stick_mag == 1.0f) {
                s->skid = 1;
            }
        }
        x = pad_stick_angle_back(1, s->unk_2534);
        if (DEG_TO_RAD(110.0f) < angle_between_us(x, pad_stick_angle_back(7, s->unk_2534)) &&
            DEG_TO_RAD(70.0f) < fabs_asm(s->yaw_error) && s->stick_mag == 1.0f) {
            s->skid = 1;
            s->run_turning = 1;
        }
        if (fabs_asm(s->yaw_error) < DEG_TO_RAD(5.0f)) {
            s->run_turning = 0;
        }
    }
    if (s->unk_324 < 3 && DEG_TO_RAD(90.0f) < fabs_asm(s->yaw_error) && s->lockon_strafe_back != 0) {
        s->skid = 1;
        s->run_turning = 1;
    }
    if (s->skid != 0 && fabs_asm(s->yaw_error) < DEG_TO_RAD(4.0f)) {
        s->skid = 0;
    }
    if (s->stick_mag < 0.2f) {
        if (s->release_flag != 0) {
            s->skid = 1;
        }
        s->move_dir = s->run_dir;
        s->move_yaw = s->run_yaw;
        s->target_speed = 0.0f;
    } else {
        s32 v;

        hero_stick_move_scaled_mp_us(s);
        v = -1;
        if (s->unk_474 == 2) {
            v = s->item_in_hand;
        }
        if (v == 10 && (s->unk_248C == 1.0f || s->release_flag != 0) && s->unk_1A05 == 0) {
            s->run_dir = s->move_dir;
            s->run_yaw = s->move_yaw;
            s->release_flag = 1;
        } else {
            s->run_dir = s->matrix_x;
            s->run_yaw = s->unk_B8;
        }
    }
    if (0.0f < s->unk_15B0) {
        func_L31_004F0040_00649380(s, 0.7f, 0.0f);
        {
            vu0_v4 tmp;

            tmp = s->unk_15A0;
            s->target_speed = s->target_speed + hero_forward_component_mp(s, &tmp);
        }
        if (s->target_speed < 0.011666667f) {
            s->target_speed = 0.011666667f;
        }
        qzero(&s->unk_15A0);
    }
    scale = 1.0f;
    if (((s->lockon_strafing != 0 ||
         (s->look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, s->unk_2534) != 0 &&
          hero_held_item_mp(s) != 10)) &&
        (get_state_0064BC28(&s->state) ^ 0x10) != 0)) {
        hero_strafe_update_mp((u8 *)s);
    } else {
        s->lockon_strafe_heading = s->unk_B8;
        s->unk_3D0 = s->matrix_x;
        if ((get_state_0064BC28(&s->unk_19E5) ^ 1) == 0 && s->skid == 0 && s->unk_1A05 == 0) {
            hero_turn_towards_mp_us(s, 0, 0.037f, 0.13f, DEG_TO_RAD(700.0f) * NTSC_FRAME_TIME);
        } else {
            f32 a = fabs_asm(s->yaw_error);

            if (s->stick_mag < 0.9f || (s->unk_1A05 != 0 && s->skid == 0)) {
                if (DEG_TO_RAD(45.0f) < a) {
                    scale = 0.0f;
                }
            }
            hero_turn_mp_us(s);
        }
    }
    hero_joint_lean_mp_us(s);
    func_L30_004F0888_00649380(s);
    if (s->skid != 0) {
        f32 lim = 0.12083334f - fabs_asm(s->yaw_error) * 0.09166667f / 3.1415927f;

        if (lim < 0.0f) {
            lim = 0.0f;
        }
        if (lim < s->target_speed) {
            s->target_speed = lim;
        }
    }
    a0 = scale * 0.010277778f;
    a1 = 0.008333334f;
    if (s->skid != 0) {
        f32 k = DEG_TO_RAD(150.0f) - s->yaw_error;

        if (1.0f < k) {
            k = 1.0f;
        }
        if (k < 0.2f) {
            k = 0.2f;
        }
        s->target_speed = s->target_speed * k;
        a1 = 0.004722222f;
    }
    r = fabs_asm(s->yaw_error);
    if (s->stick_mag < 0.75f && DEG_TO_RAD(35.0f) < r) {
        f32 k = 1.0f - r * 0.4f;

        if (k < 0.0f) {
            k = 0.0f;
        }
        s->target_speed = s->target_speed * k;
    }
    hero_approach_speed_mp(s, a0, a1);
    if (s->run_turning != 0 || ((s->lockon_strafing != 0 ||
         (s->look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, s->unk_2534) != 0 &&
          hero_held_item_mp(s) != 10)) &&
        (get_state_0064BC28(&s->state) ^ 0x10) != 0)) {
        if (s->gravity_mode == 0) {
            hero_set_velocity_mp((u8 *)s, ((s->lockon_strafing != 0 ||
         (s->look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, s->unk_2534) != 0 &&
          hero_held_item_mp(s) != 10)) &&
        (get_state_0064BC28(&s->state) ^ 0x10) != 0) ? s->lockon_strafe_heading : s->move_yaw);
        } else if (((s->lockon_strafing != 0 ||
         (s->look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, s->unk_2534) != 0 &&
          hero_held_item_mp(s) != 10)) &&
        (get_state_0064BC28(&s->state) ^ 0x10) != 0)) {
            hero_set_velocity_along_mp(s, &s->unk_3D0);
        } else {
            hero_set_velocity_along_mp(s, &s->move_dir);
        }
    } else {
        hero_set_velocity_mp((u8 *)s, 99999.0f);
    }
    hero_wall_collide_mp_us(s, 0);
    if (s->unk_33A != 0) {
        hero_stop_at_ledge_mp(s, 5.0f, 0.2f, 0.35f);
    }
    if (s->air_frames != 0) {
        hero_apply_gravity_mp(s, &s->unk_120, &s->unk_160, 0.0069444445f);
        hero_slide_off_steep_mp_us(s);
    } else {
        hero_apply_gravity_mp(s, &s->unk_120, &s->unk_120, 0.015000001f);
    }
}
/* localdecomp:end func_L39_00649380 */
