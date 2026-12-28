#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
#include "structs/pad.h"
#include "structs/weapon.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L01_00306F68 */
#include "vu0.h"


extern struct Hero hero_us;
__asm__(".extern D_001A4BE0, 16");
extern struct Pad *hero_pad_us;
__asm__(".extern D_001D52FC, 16");
extern u8 plasma_coil_weapon_row_us __attribute__((section(".data")));
extern PlasmaStormAimState D_L01_001E1780_00306F68 __attribute__((section(".sdata")));
extern StormArcWobble D_L01_0026FBB0[];
extern struct WeaponRow weapon_table_l01_us[];
extern u8 camera_forward_us[];
__asm__(".extern D_L01_001DC628, 4");
extern s32 storm_gun_spark_size_max;
__asm__(".extern D_L01_001DC62C, 4");
extern f32 D_L01_001DC62C;
__asm__(".extern D_L01_001DC630_00306F68, 4");
extern f32 D_L01_001DC630_00306F68;
__asm__(".extern D_L01_001DC634, 4");
extern f32 D_L01_001DC634;
__asm__(".extern D_L01_001DC638, 4");
extern f32 storm_ball_target_filter;
__asm__(".extern D_L01_001DC63C, 4");
extern f32 D_L01_001DC63C;
__asm__(".extern D_L01_001DC640, 4");
extern s32 D_L01_001DC640;
__asm__(".extern D_L01_001DC644, 4");
extern u8 *D_L01_001DC644;
__asm__(".extern D_L01_001DC648, 4");
extern s32 D_L01_001DC648;

extern s32 timer_tick_us(void *timer);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void joint_layer_hook(void *, s32, void *);
extern s32 AcquireEntitySlot(void *, s32, void *);
extern char *entity_slot_data(s32, s32);
extern f32 rand_range_signed_us(f32, f32);
extern f32 rand_range_us(f32, f32);
extern void func_L01_004FC518_00306F68(s32, s32);
extern u32 crosshair_colour_us(f32, f32);
extern void reticle_marker_add(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern s32 timer_tick_seconds(void *);
extern s32 storm_balls_at_limit(void);
extern s32 ammo_use(s32, s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void moby_point_position_us(void *, s32, void *);
extern void aim_at_target(s32, vu0_v4 *, vu0_v4 *, f32);
extern u8 *storm_ball_spawn_us(struct Moby *gun, s32 level, vu0_q *pos, vu0_q *velocity);
extern void draw_callback_add(void *, void *);
extern void storm_gun_glow_draw_us(void);
extern f32 angle_add_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);

/* Update of the Plasma Coil's final upgrade (the Plasma Storm) in the hero's hands: draws the
   crosshair, takes the fire button, spins the gun up and, past the spin threshold, throws a storm
   ball from the muzzle along the aim. Without ammo it only plays the empty sound. */
void plasma_storm_update_us(struct Moby *obj)
{
    extern void vec_set_length_us(f32 *,f32 *,f32);
    struct PlasmaStormVars *vars;
    s32 ready;
    s32 i;
    s32 state;
    struct Moby *shot;
    vu0_v4 vel;
    vu0_v4 pos;
    vu0_q buf;
    f32 speed;

    ready = 1;
    vars = obj->pvar;
    if (hero_us.state == 0x1D) {
        if (timer_tick_us(&hero_us.aim_fire_delay) == 0) {
            ready = 0;
        }
    } else {
        hero_us.aim_fire_delay = 0x28;
    }
    if (hero_us.lockon_target != 0) {
        *(s32 *)&hero_us.aimed_target = (s32)hero_us.lockon_target;
    }
    switch (obj->state) {
    case 0:
        vars->cooldown = 0.366666675f;
        obj->state = 1;
        D_L01_001E1780_00306F68.unk_1C = -1.0f;
        D_L01_001DC640 = 0;
        storm_gun_spark_size_max = 0;
        if (obj->cur_seq != 0 || (obj->anim_flags & 2)) {
            moby_anim_blend_us(obj, 1, 0, 0);
        }
        vars->spin_speed = 0.0f;
        vars->spin_angle = 0.0f;
        joint_layer_hook(obj, 0, &vars->unk_14[12]);
        vars->level = AcquireEntitySlot(obj, 0, &buf);
        vars->unk_08 = (s32)entity_slot_data(obj->oclass, vars->level);
        for (i = 0; i < 4; i++) {
            D_L01_0026FBB0[i].unk_00[0] = 0.0f;
            D_L01_0026FBB0[i].unk_00[1] = 0.0f;
            D_L01_0026FBB0[i].unk_00[2] = 0.0f;
            D_L01_0026FBB0[i].unk_0C[0] = rand_range_signed_us(0.05f, 0.3f);
            D_L01_0026FBB0[i].unk_0C[1] = rand_range_signed_us(0.05f, 0.3f);
            D_L01_0026FBB0[i].unk_0C[2] = rand_range_signed_us(0.05f, 0.3f);
            D_L01_0026FBB0[i].unk_18[0] = rand_range_us(0.25f, 0.75f);
            D_L01_0026FBB0[i].unk_18[1] = rand_range_us(0.25f, 0.75f);
            D_L01_0026FBB0[i].unk_18[2] = rand_range_us(0.25f, 0.75f);
            D_L01_0026FBB0[i].unk_24[0] = 0.0f;
            D_L01_0026FBB0[i].unk_24[1] = 0.0f;
            D_L01_0026FBB0[i].unk_24[2] = 0.0f;
            D_L01_0026FBB0[i].unk_30[0] = rand_range_signed_us(0.05f, 0.3f);
            D_L01_0026FBB0[i].unk_30[1] = rand_range_signed_us(0.05f, 0.3f);
            D_L01_0026FBB0[i].unk_30[2] = rand_range_signed_us(0.05f, 0.3f);
            D_L01_0026FBB0[i].unk_3C[0] = rand_range_us(0.25f, 0.75f);
            D_L01_0026FBB0[i].unk_3C[1] = rand_range_us(0.25f, 0.75f);
            D_L01_0026FBB0[i].unk_3C[2] = rand_range_us(0.25f, 0.75f);
            qzero(&D_L01_0026FBB0[i].unk_50);
            qzero(&D_L01_0026FBB0[i].unk_60);
        }
        break;
    case 1:
        D_L01_001E1780_00306F68.unk_1C = -1.0f;
        if (storm_gun_spark_size_max == 0) {
            vars->spin_speed = 0.0f;
            storm_gun_spark_size_max = 1;
        }
        if (hero_us.state == 1) {
            func_L01_004FC518_00306F68(0x1D, 1);
        }
        if (hero_us.state == 0x1D || hero_us.look_cam_mode != 0) {
            reticle_marker_add(0, obj, crosshair_colour_us(1.0f, 150.0f), 0, 0x21, -1, 4,
                              0.800000012f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        } else {
            hero_us.crosshair_phase = 0;
            hero_us.crosshair_alpha = 0;
        }
        if (timer_tick_seconds(vars) != 0 && ready != 0 && hero_us.no_firing == 0
            && (hero_pad_us->held & hero_us.item_slots[0].fire_button) != 0 && storm_balls_at_limit() == 0
            && hero_us.item_slots[0].ticks >= 0x17) {
            if (ammo_use(-1, 1) != 0) {
                D_L01_001E1780_00306F68.unk_00 = 1;
                moby_play_sound_us(2, 0, obj);
                switch (D_L01_001DC640) {
                case 0:
                    D_L01_001DC640 = 1;
                    vars->spin_speed = D_L01_001DC634;
                    vars->cooldown = 1.0f / (&weapon_table_l01_us[plasma_coil_weapon_row_us])->shots_per_second;
                    break;
                case 2:
                    D_L01_001DC640 = 1;
                    vars->cooldown = 1.0f / (&weapon_table_l01_us[plasma_coil_weapon_row_us])->shots_per_second;
                    break;
                }
            } else if ((hero_pad_us->pressed & hero_us.item_slots[0].fire_button) != 0 || D_L01_001E1780_00306F68.unk_00 == 1) {
                moby_play_sound_us(6, 0, obj);
                D_L01_001E1780_00306F68.unk_00 = 0;
            }
        }
        state = D_L01_001DC640;
        switch (state) {
        case 0:
            if (vars->spin_speed < D_L01_001DC634) {
                vars->spin_speed = vars->spin_speed + storm_ball_target_filter;
                if (D_L01_001DC634 < vars->spin_speed) {
                    vars->spin_speed = D_L01_001DC634;
                }
            }
            break;
        case 1:
            vars->spin_speed = vars->spin_speed + D_L01_001DC62C;
            if (D_L01_001DC63C < vars->spin_speed) {
                moby_point_position_us(obj, 0, &pos);
                speed = 0.333333343f;
                if (hero_us.gun_points_up == state) {
                    vec_set_length_us((f32 *)&vel, &obj->matrix[1].x, -speed);
                } else if (hero_us.look_cam_mode == state) {
                    vec_set_length_us((f32 *)&vel, (f32 *)camera_forward_us, speed);
                } else {
                    vec_set_length_us((f32 *)&vel, &hero_us.aim_matrix[3].x, speed);
                }
                if ((s32)hero_us.aimed_target != 0) {
                    aim_at_target((s32)hero_us.aimed_target, &pos, &vel, speed);
                }
                shot = storm_ball_spawn_us(obj, vars->level, (vu0_q *)&pos, (vu0_q *)&vel);
                D_L01_001DC644 = shot;
                if (shot != 0) {
                    shot->parent = obj;
                }
                D_L01_001DC648 = 0x32;
                D_L01_001DC640 = 2;
            }
            break;
        case 2:
            vars->spin_speed = vars->spin_speed - D_L01_001DC630_00306F68;
            if (vars->spin_speed <= D_L01_001DC634) {
                vars->spin_speed = D_L01_001DC634;
                D_L01_001DC640 = 0;
            }
            break;
        }
        if (obj->in_view != 0) {
            draw_callback_add(storm_gun_glow_draw_us, obj);
        }
        vars->spin_angle = angle_add_us(vars->spin_angle, vars->spin_speed * DEG_TO_RAD(18.0f));
        vars->unk_30 = fast_sin_us(vars->spin_angle * 0.5f);
        vars->unk_3C = fast_cos_us(vars->spin_angle * 0.5f);
        break;
    }
}
/* localdecomp:end func_L01_00306F68 */
