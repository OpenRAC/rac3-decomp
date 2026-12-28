#include "common.h"
#include "version.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "names/levels/single/d_l01_001d673c.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "names/levels/single/d_l01_001e29e0.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "names/levels/single/d_l01_00221098.h"
#include "names/variants/levels/shared/weapons/shock_blaster_update.h"
#include "pvars/shared_gameplay.h"
#include "pvars/shared_weapons.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_weapons_records.h"
#include "structs/aquatos_records.h"
#include "structs/pad.h"
#include "structs/sound.h"
#include "structs/weapon.h"
#include "structs/globals_camera.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_render.h"
#include "structs/globals_weapons.h"
#include "structs/weapons_types.h"
#include "structs/particle.h"
#include "structs/enemy.h"

typedef struct {
    u8 b[8];
} LandingMarkerColours;

/* localdecomp:start func_L01_0036B670 */
#include "vu0.h"
typedef struct {
    f32 cooldown;
    s16 sound_delay;
    s16 fire_delay;
    s16 muzzle_frames;
    s16 beam_frames;
    f32 spin_angle;
    vu0_v4 muzzle_pos;
    f32 muzzle_fade_step;
    f32 beam_fade_step;
    f32 swirl_angle_a;
    f32 swirl_angle_b;
    vu0_v4 shot_dir;
    s32 flash_frames;
    f32 flash_fade_step;
    s32 strong_shake;
    s32 rumble_slot;
    s32 charge_frames;
    s32 charged;
    s32 charge_sound_slot;
    s32 recover_frames;
} ShockBlasterVars;
extern struct Hero hero_0036B670;
extern struct Pad *hero_pad_0036B670;
extern struct WeaponRow weapon_table_l01_0036B670[];
extern u8 item_weapon_rows[];
extern u8 item_flags[];
extern s32 game_mode_current_36B670;
__asm__(".extern D_L01_001D6694_36B670, 4");
extern s32 game_mode_current_0036B670;
extern s32 level_current;
extern s32 challenge_current_index;
__asm__(".extern D_L01_001D7BE0, 4");
extern u8 zero_vector_0036B670[8];
extern ShockChargeTextures particle_type_textures_0036B670;
extern u8 sound_slots_base[];
extern u8 shock_blaster_rumble_pattern[];
extern u8 *ball_touched_mobys[];
extern vu0_v4 camera_forward_0036B670[];
extern struct CameraTransform camera_transform_0036B670;
extern s32 shock_blaster_dry_fire_pending;
__asm__(".extern D_L01_001E1D14, 4");
extern s32 shock_blaster_charge_warp_timer_36B670;
__asm__(".extern D_L01_001E1D18_36B670, 4");
extern s32 shock_blaster_ring_timer;
extern s32 shock_blaster_dry_fire_pending_0036B670;
extern s32 shock_blaster_charge_warp_timer_0036B670;
extern s32 shock_blaster_fire_delay_strong;
__asm__(".extern D_L01_001DD810, 4");
extern s32 shock_blaster_muzzle_frames_normal;
__asm__(".extern D_L01_001DD814, 4");
extern s32 shock_blaster_muzzle_frames_strong;
__asm__(".extern D_L01_001DD818, 4");
extern s32 shock_blaster_beam_frames_normal;
__asm__(".extern D_L01_001DD81C, 4");
extern s32 shock_blaster_beam_frames_strong;
__asm__(".extern D_L01_001DD820, 4");
extern s32 shock_blaster_flash_frames;
__asm__(".extern D_L01_001DD844, 4");
extern s32 shock_blaster_recover_sound_pending;
__asm__(".extern D_L01_001DD84C, 4");
extern s32 shock_blaster_charge_warp_frames;
__asm__(".extern D_L01_001DD850, 4");
extern f32 shock_charge_ring_scale_y_36B670;
__asm__(".extern D_L01_001DD858_36B670, 4");
extern f32 shock_charge_ring_scale_x_36B670;
__asm__(".extern D_L01_001DD85C_36B670, 4");
extern f32 shock_blaster_reticle_width;
__asm__(".extern D_L01_001DD860, 4");
extern f32 shock_blaster_reticle_height;


__asm__(".extern D_L01_001DD864, 4");
/* Update for the Shock Blaster. Handles charging (from the second level up), the fire conditions
   and timers, then the shot itself: damage to mobys touching balls along the barrel and 23 short
   hitscan rays. */
void shock_blaster_update(struct Moby *moby) {
    extern s32 timer_tick_short(s16 *);
    extern s32 timer_tick(s32 *);
    extern s32 moby_play_sound(s32, s32, void *);
    extern void hero_change_state(s32, s32);
    extern void timer_tick_seconds(void *);
    extern s32 crosshair_colour(f32, f32);
    extern void reticle_marker_add(s32, void *, s32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
    extern s32 ammo_get(s32);
    extern void moby_point_position(s32, s32, void *);
    extern s32 sound_slot_active_for_moby(void *, s32);
    extern s32 rand_int(s32, s32);
    extern struct Particle *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
    extern s32 ammo_use(s32, s32);
    extern void hero_fire_anim(s32);
    extern s32 rumble_start(void *, s32);
    extern f32 rand_angle(void);
    extern void rumble_stop(s32, s32);
    extern void draw_callback_add(void *, void *);
    extern void shock_blaster_shot_draw(void *);
    extern void shock_blaster_charge_warp(s32);
    extern void shock_blaster_charge_rings(struct Moby *);
    extern void aim_at_target(void *, void *, void *, f32);
    extern void shock_blaster_muzzle();
    extern void vec_scale(void *, void *, f32);
    extern s32 ball_damage(void *, s32, void *, s32, f32);
    extern void damage_queue(void *, void *);
    extern void weapon_shock_mod(void *, s32, void *);
    extern void vec_set_length(void *dst, void *src, f32 s);
    extern f32 rand_range(f32, f32);
    extern void vec_rotate_axis(void *, void *, void *, f32);
    extern void sound_stop(s32);
    extern struct Moby *shock_blaster_ray(struct Moby *, vu0_v4 *, vu0_v4 *, struct ClassL01_0036c828DamageRecord *, f32);
    ShockBlasterDamage damage_record;
    vu0_v4 V30, V40, muzzle_pos;
    u8 *hit_mobys[23];
    s32 saved_word_98[23];
    vu0_v4 ray_forward, ray_side, ray_dir, ray_end;
    ShockBlasterVars *vars = moby->pvar;
    s32 can_fire = 0, wants_fire = 0, hit_count = 0, touched_count = 0;
    struct Moby *hit_moby;
    f32 pitch_angle;

    if (moby->state == 0) {
        moby->state = 1;
        vars->muzzle_frames = 0;
        vars->beam_frames = 0;
        vars->rumble_slot = -1;
        vars->charge_sound_slot = -1;
        vars->charge_frames = 0;
        shock_blaster_ring_timer = 0;
    }
    if (weapon_table_l01_0036B670[item_weapon_rows[0x27]].level >= 2)
        item_flags[0x27] |= 0x20;
    if (weapon_table_l01_0036B670[item_weapon_rows[0x27]].level >= 3)
        item_flags[0x27] |= 2;
    if (weapon_table_l01_0036B670[item_weapon_rows[0x27]].level >= 2)
        *(s16 *)&moby->bangles = 3;
    else if (weapon_table_l01_0036B670[item_weapon_rows[0x27]].level == 1)
        *(s16 *)&moby->bangles = 2;
    if (hero_0036B670.lockon_target)
        hero_0036B670.aimed_target = hero_0036B670.lockon_target;
    if (shock_blaster_recover_sound_pending) {
        if (timer_tick_short(&vars->sound_delay)) {
            shock_blaster_recover_sound_pending = 0;
            moby_play_sound(2, 0, moby);
        }
    }
    if (moby->state == 6) {
        if (timer_tick(&vars->recover_frames))
            moby->state = 1;
    }
    if (hero_0036B670.state == 1)
        hero_change_state(0x1D, 1);
    timer_tick_seconds(vars);
    if (hero_0036B670.state == 0x1D || hero_0036B670.look_cam_mode) {
        s32 reticle_color = crosshair_colour(0.949999988079071f, 150.0f);
        reticle_marker_add(0, moby, reticle_color, 0, 0x5B, -1, 4, 1.0f, 1.5707963705062866f, 90.0f, 0.5f, 0.5f,
                          shock_blaster_reticle_width, shock_blaster_reticle_height);
    } else {
        hero_0036B670.crosshair_phase = 0;
        hero_0036B670.crosshair_alpha = 0;
    }
    {
    s32 ball;
    can_fire = 1;
    if (hero_0036B670.state == 0x1D) {
        if (timer_tick(&hero_0036B670.aim_fire_delay) == 0)
            can_fire = 0;
    } else
        hero_0036B670.aim_fire_delay = 0x21;
    if (hero_0036B670.state == 0x74 || game_mode_current_36B670) {
        vars->charge_frames = 0;
        vars->charged = 0;
    }

    if (weapon_table_l01_0036B670[item_weapon_rows[0x27]].level != 0) {
        if ((hero_pad_0036B670->held & hero_0036B670.item_slots[0].fire_button) && ammo_get(-1) && !hero_0036B670.no_firing
            && !game_mode_current_0036B670 && hero_0036B670.state != 0x74) {
            if ((u32)vars->charge_frames < 0x14) {
                wants_fire = 1;
            } else {
                wants_fire = 0;
            }

            vars->charge_frames = vars->charge_frames + 1;
            moby_point_position((s32)moby, 0, &vars->muzzle_pos);
            if (sound_slot_active_for_moby(moby, vars->charge_sound_slot) == 0)
                vars->charge_sound_slot = moby_play_sound(4, 4, moby);
            if (vars->charge_frames >= 0x42) {
                vars->charged = 1;
                {
                    s32 i;
                for (i = 0; i < 2; i++) {
                    s32 life = (rand_int(10, 20) * 5 + 2) / 6;
                    /* BUG: the limits are the wrong way round, so this is always -1, here and
                       below. */
                    u8 *p = particle_spawn_sprite(&vars->muzzle_pos, zero_vector_0036B670, life, 0x965050, rand_int(-1, -3), 0x40, 0, 0,
                                              42000.0f, 178500.0f, -0.0004000000189989805f);
                    if (p != 0)
                        p[2] = particle_type_textures_0036B670.unk_1A0[rand_int(0, 3)];
                }
                }
            } else {
                {
                    s32 j;
                for (j = 0; j < 2; j++) {
                    s32 life = (rand_int(10, 20) * 5 + 2) / 6;
                    u32 color = ((vars->charge_frames + 0x20) << 16) | 0x8000 | (0xFF - vars->charge_frames / 2);
                    u8 *p = particle_spawn_sprite(&vars->muzzle_pos, zero_vector_0036B670, life, color, rand_int(-1, -3), vars->charge_frames / 3, 0, 0,
                                              21000.0f, 115500.0f, -0.0004000000189989805f);
                    if (p != 0)
                        p[2] = particle_type_textures_0036B670.unk_1A0[rand_int(0, 3)];
                }
                }
            }
        } else {
            if ((hero_pad_0036B670->pressed & hero_0036B670.item_slots[0].fire_button) && !ammo_get(-1))
                moby_play_sound(3, 0, moby);
            if (vars->charge_frames >= 0x42) wants_fire = 1; else wants_fire = 0;
            vars->charge_frames = 0;
            if (vars->charge_sound_slot != -1) {
                struct SoundSlot *sound_slot = (struct SoundSlot *)(sound_slots_base + vars->charge_sound_slot * 128);
                if (sound_slot->owner == moby && sound_slot->state != 0) {
                    sound_stop(vars->charge_sound_slot);
                }
            }
            vars->charge_sound_slot = -1;
        }
    } else {
        if ((hero_pad_0036B670->held & hero_0036B670.item_slots[0].fire_button) || ((hero_pad_0036B670->held & 8) && hero_0036B670.state == 0x1D)) wants_fire = 1; else wants_fire = 0;
    }

    if (wants_fire && !hero_0036B670.no_firing && moby->state == 1 && vars->cooldown == 0.0f && hero_0036B670.item_slots[0].ticks >= 0x13
        && can_fire && !game_mode_current_36B670 && hero_0036B670.state != 0x74) {
        if (ammo_get(-1)) {
            if (hero_0036B670.body_moby->cur_seq == (weapon_table_l01_0036B670 + item_weapon_rows[0x27])->fire_anim
                || hero_0036B670.state_type != 0 || hero_0036B670.gun_points_up != 0) {
                vars->fire_delay = (shock_blaster_fire_delay_strong * 5 + 2) / 6;
                vars->muzzle_frames = (shock_blaster_muzzle_frames_strong * 5 + 2) / 6;
                vars->beam_frames = (shock_blaster_beam_frames_strong * 5 + 2) / 6;
                vars->strong_shake = 1;
            } else {
                vars->fire_delay = 2;
                vars->muzzle_frames = (shock_blaster_muzzle_frames_normal * 5 + 2) / 6;
                vars->beam_frames = (shock_blaster_beam_frames_normal * 5 + 2) / 6;
                vars->strong_shake = 0;
            }
            ammo_use(-1, 1);
            shock_blaster_dry_fire_pending = 1;
            hero_fire_anim(-1);
            vars->rumble_slot = rumble_start(shock_blaster_rumble_pattern, 0);
            moby->state = 2;
            vars->spin_angle = rand_angle();
            if (vars->charged) {
                shock_blaster_ring_timer = 0x11;
                shock_charge_ring_scale_y_36B670 = 1.0f;
                shock_charge_ring_scale_x_36B670 = 1.0f;
                shock_blaster_charge_warp_timer_36B670 = (shock_blaster_charge_warp_frames * 5 + 2) / 6;
            } else {
                shock_blaster_ring_timer = 0;
                shock_blaster_charge_warp_timer_0036B670 = 0;
            }
            vars->muzzle_fade_step = 1.0f / (f32)vars->muzzle_frames;
            vars->beam_fade_step = 1.0f / (f32)vars->beam_frames;
            vars->swirl_angle_a = rand_angle();
            vars->swirl_angle_b = rand_angle();
            vars->flash_frames = (shock_blaster_flash_frames * 5 + 2) / 6;
            vars->flash_fade_step = 1.0f / (f32)vars->flash_frames;
        } else {
            if ((hero_pad_0036B670->pressed & hero_0036B670.item_slots[0].fire_button) || shock_blaster_dry_fire_pending_0036B670 == 1) {
                moby_play_sound(3, 0, moby);
                shock_blaster_dry_fire_pending_0036B670 = 0;
            }
        }
        if (!(((hero_pad_0036B670->held & hero_0036B670.item_slots[0].fire_button)
               || ((hero_pad_0036B670->held & 8) && hero_0036B670.state == 0x1D))
              && ammo_get(-1) && hero_0036B670.firing)) {
            if (vars->rumble_slot >= 0) {
                rumble_stop(vars->rumble_slot, 0);
                vars->rumble_slot = -1;
            }
        }
    }
    if (vars->fire_delay == 0) {
        timer_tick_short(&vars->beam_frames);
        timer_tick_short(&vars->muzzle_frames);
        timer_tick(&vars->flash_frames);
        if (vars->muzzle_frames != 0 || vars->beam_frames != 0)
            draw_callback_add(shock_blaster_shot_draw, moby);
    }
    if (timer_tick(&shock_blaster_charge_warp_timer_0036B670) == 0)
        draw_callback_add(shock_blaster_charge_warp, moby);
    if (timer_tick(&shock_blaster_ring_timer) == 0) {
        if (shock_blaster_ring_timer >= 0xD) {
            shock_charge_ring_scale_y_36B670 = shock_charge_ring_scale_y_36B670 + 0.5f;
            shock_charge_ring_scale_x_36B670 = shock_charge_ring_scale_x_36B670 + 0.30000001192092896f;
        } else {
            shock_charge_ring_scale_y_36B670 = shock_charge_ring_scale_y_36B670 - 0.30000001192092896f;
            shock_charge_ring_scale_x_36B670 = shock_charge_ring_scale_x_36B670 - 0.20000000298023224f;
        }
        draw_callback_add(shock_blaster_charge_rings, moby);
    }
    if (moby->state == 2 || moby->state == 3) {
    if (timer_tick_short(&vars->fire_delay) != 0) {
    if (hero_0036B670.aimed_target) {
        aim_at_target(hero_0036B670.aimed_target, &vars->muzzle_pos, &hero_0036B670.aim_matrix[3], 1.0f);
        *(vu0_v4 *)&hero_0036B670.aim_matrix[0] = *(vu0_v4 *)&hero_0036B670.aim_matrix[3];
    }
    /* When the fire delay runs out, phase 2 shows the shot (effects, sound, shake); a frame
       later, in phase 3, its damage is applied and the recovery phase begins. */
    if (moby->state == 2) {
        moby->state = 3;
        moby_point_position((s32)moby, 0, &vars->muzzle_pos);
        shock_blaster_muzzle(moby, &vars->muzzle_pos);
        vars->shot_dir = *(vu0_v4 *)&hero_0036B670.aim_matrix[3];
        draw_callback_add(shock_blaster_shot_draw, moby);
        moby_play_sound(0, 0, moby);
        if (vars->strong_shake) {
            camera_transform_0036B670.timer_2C = 0;
            camera_transform_0036B670.shake = 0.09f;
            camera_transform_0036B670.timer = 0x19;
            camera_transform_0036B670.unk_38 = 0x19;
            camera_transform_0036B670.unk_30 = 0.09f;
        } else {
            camera_transform_0036B670.timer_2C = 0;
            camera_transform_0036B670.shake = 0.04f;
            camera_transform_0036B670.timer = 0x19;
            camera_transform_0036B670.unk_38 = 0x19;
            camera_transform_0036B670.unk_30 = 0.04f;
        }

    } else {
    moby->state = 6;
    shock_blaster_recover_sound_pending = 1;
    vars->sound_delay = 0x2A;
    vars->recover_frames = 0x11;
    damage_record.flags = 0x10000;
    damage_record.unk_20 = 1;
    damage_record.unk_18 = 3;
    damage_record.unk_19 = 2;
    damage_record.unk_1A = *(u16 *)&((struct Moby *)moby)->oclass;
    damage_record.damage = (weapon_table_l01_0036B670 + item_weapon_rows[0x27])->damage;
    damage_record.owner = (u8 *)moby;
    if (vars->charged)
        damage_record.damage = damage_record.damage * 3.0f;
    {
    for (ball = 0; ball < 4 && (!((challenge_current_index >= 0 && challenge_current_index < 9) || level_current == 8 || level_current == 0x1C || level_current == 0x16) || ball < 1); ball++) {
        s32 touched_index;
        vec_scale(&V30, &moby->matrix[1], (f32)(ball + 1) * -1.350000023841858f);
        vec_add_ab(&V30, &V30, (vu0_v4 *)&moby->position);
        vec_scale(&V40, moby->matrix, (f32)(ball + 1) * -0.17499999701976776f);
        vec_add_ab(&V30, &V30, &V40);
        touched_count = ball_damage(&V30, 1, (u8 *)hero_0036B670.body_moby, 0, (f32)ball * 0.25f + 1.5f);
        for (touched_index = 0; touched_index < touched_count; touched_index++) {
            if (ball_touched_mobys[touched_index] != (u8 *)hero_0036B670.body_moby) {
                vec_scale(&damage_record, &moby->matrix[1], -1.75f);
                damage_record.vec.w = 5627.9248046875f;
                damage_queue(ball_touched_mobys[touched_index], &damage_record);
                if ((weapon_table_l01_0036B670 + item_weapon_rows[0x27])->level != 0)
                    weapon_shock_mod(ball_touched_mobys[touched_index], 0x27, moby);
            }
        }
    }
    }
    moby_point_position((s32)moby, 0, &muzzle_pos);
    if (hero_0036B670.gun_points_up == 1) {
        vec_scale(&V30, &moby->matrix[1], -1.0f);
        vec_scale(&V40, moby->matrix, -1.0f);
    } else if (hero_0036B670.look_cam_mode == 1) {
        V30 = camera_forward_0036B670[0];
        V40 = camera_forward_0036B670[1];
    } else {
        V30 = *(vu0_v4 *)&hero_0036B670.aim_matrix[0];
        V40 = *(vu0_v4 *)&hero_0036B670.aim_matrix[1];

    }
    /* From here V30 is the shot's forward direction and V40 its side axis. */
    vars->shot_dir = V30;
    hit_count = 0;
    {
        s32 slot;
    for (slot = 0; slot < 23; slot++) {
        hit_mobys[slot] = 0;
        saved_word_98[slot] = 0;
    }
    }
    {
        s32 ray;
    for (ray = 0; ray < 20; ray++) {
        vec_set_length(&ray_side, &V40, 1.0f);
        vec_set_length(&ray_forward, &vars->shot_dir, 1.0f);
        pitch_angle = rand_range(0.0f, -17.0f) * 0.01745329238474369f;
        vec_rotate_axis(&ray_dir, &ray_forward, &ray_side, pitch_angle);
        vec_rotate_axis(&ray_dir, &ray_dir, &ray_forward, rand_range(-170.0f, 170.0f) * 0.01745329238474369f);
        vec_scale(&ray_dir, &ray_dir, 32.0f);
        vec_add_ab(&ray_end, &muzzle_pos, &ray_dir);
        hit_moby = shock_blaster_ray((u8 *)moby, (vu0_v4 *)&muzzle_pos, (vu0_v4 *)&ray_end, (f32 *)&damage_record, pitch_angle);
        if (hit_moby) {
            /* The word at +0x98 of each moby hit is zeroed until all rays are cast, probably so
               later rays pass through it. */
            saved_word_98[hit_count] = hit_moby->collision;
            hit_mobys[hit_count] = hit_moby;
            hit_moby->collision = 0;
            hit_count++;
        }
    }
    }
    {
        s32 center_ray;
    for (center_ray = 0; center_ray < 3; center_ray++) {
        vec_set_length(&ray_side, &V40, 1.0f);
        vec_set_length(&ray_forward, &vars->shot_dir, 1.0f);
        vec_rotate_axis(&ray_dir, &ray_forward, &ray_side, -0.2617993950843811f);
        vec_rotate_axis(&ray_dir, &ray_dir, &ray_forward, (f32)center_ray * 0.3490658402442932f + -0.3490658402442932f);
        vec_scale(&ray_dir, &ray_dir, 32.0f);
        vec_add_ab(&ray_end, &muzzle_pos, &ray_dir);
        hit_moby = shock_blaster_ray((u8 *)moby, (vu0_v4 *)&muzzle_pos, (vu0_v4 *)&ray_end, (f32 *)&damage_record, -0.2617993950843811f);
        if (hit_moby) {
            saved_word_98[hit_count] = hit_moby->collision;
            hit_mobys[hit_count] = hit_moby;
            hit_moby->collision = 0;
            hit_count++;
        }
    }
    }
    {
        s32 hit_index;
    for (hit_index = 0; hit_index < hit_count; hit_index++)
        ((struct Moby *)hit_mobys[hit_index])->collision = saved_word_98[hit_index];
    }
    {
        if ((weapon_table_l01_0036B670 + item_weapon_rows[0x27])->level == 0)
            vars->cooldown = 1.0f / (weapon_table_l01_0036B670 + item_weapon_rows[0x27])->shots_per_second;
        else
            vars->cooldown = 0.0f;
    }

    vars->charged = 0;
    if (vars->charge_sound_slot != -1) {
        struct SoundSlot *sound_slot = (struct SoundSlot *)(sound_slots_base + vars->charge_sound_slot * 128);
        if (sound_slot->owner == moby && sound_slot->state != 0) {
            sound_stop(vars->charge_sound_slot);
        }
    }
    vars->charge_sound_slot = -1;
}
}
}
    }
}
/* localdecomp:end func_L01_0036B670 */

/* localdecomp:start func_L01_0036C828 */
#include "vu0.h"
typedef struct { u8 pad[0x54]; s32 charged; } ShockBlasterUpdateShockRayVars;
extern struct CollResult coll_result;
extern vu0_v4 coll_hit_point_l01;
extern u8 *hero_moby[];
extern struct WeaponRow weapon_table_l01_0036C828[];
/* Casts one Shock Blaster ray from `from` to `to`, spawning its tracer, and damages the moby it
   hits, less with distance (tripled when charged). Returns the moby hit if its class type is 5
   (probably an enemy), otherwise 0. */
u8 *shock_blaster_ray(struct Moby *owner, vu0_v4 *from, vu0_v4 *to, struct ClassL01_0036c828DamageRecord *damage_record, f32 angle_then_damage) {
    extern void vec_set_length(void *, void *, f32);
    extern s32 coll_line(void *, void *, s32, void *, s32);
    extern void shock_cannon_ray_spawn(void *, void *, void *, s32, f32);
    extern void shock_blaster_ray_spawn(void *, void *, void *, s32, f32);
    extern f32 vec_distance(void *, void *);
    extern void damage_queue(u8 *, void *);
    extern void weapon_shock_mod(u8 *, s32, void *);
    ShockBlasterUpdateShockRayVars *vars;
    vu0_v4 delta;
    f32 hit_distance;
    struct Moby *hit_moby;
    u8 *result;
    vars = owner->pvar;
    vec_sub_ab(damage_record, to, from);
    vec_set_length(damage_record, damage_record, 1.5f);
    damage_record->info.w = 5627.9248046875f;
    if (coll_line(from, to, 16, hero_moby[0], 0)) {
        vec_sub_ba(&delta, to, from);
        vec_set_length(&delta, &delta, 1.0f);
        vec_sub_ba(&delta, &coll_hit_point_l01, from);
        if (vars->charged) shock_cannon_ray_spawn(from, &delta, &coll_hit_point_l01, 1, angle_then_damage);
        else shock_blaster_ray_spawn(from, &delta, &coll_hit_point_l01, 1, angle_then_damage);
        /* The last argument starts as the ray's pitch, handed to the tracer, and is reused below
           for the weapon's damage. */
        if ((u8 *)coll_result.moby != 0) {
            angle_then_damage = ((struct WeaponRow *)(item_weapon_rows[0x27] * 0xF0 + (u8 *)weapon_table_l01_0036C828))->damage;
            if (vars->charged) angle_then_damage *= 3.0f;
            hit_distance = vec_distance(&coll_result.pos, from);
            if (hit_distance < 10.0f) damage_record->angle_then_damage = angle_then_damage;
            else if (hit_distance < 14.0f) damage_record->angle_then_damage = angle_then_damage * 0.75f;
            else if (hit_distance < 20.0f) damage_record->angle_then_damage = angle_then_damage * 0.5f;
            else damage_record->angle_then_damage = angle_then_damage * 0.125f;
            damage_queue((u8 *)coll_result.moby, damage_record);
            if (weapon_table_l01_0036C828[item_weapon_rows[0x27]].level) weapon_shock_mod((u8 *)coll_result.moby, 39, owner);
            hit_moby = (u8 *)coll_result.moby;
            if (hit_moby == 0) goto none;
            if ((u8 *)hit_moby->pclass == 0) goto none;
            result = hit_moby;
            if (hit_moby->pclass->kind == 5) goto done;
            goto none;
        }
    } else {
        vec_sub_ab(&delta, to, from);
        if (vars->charged) shock_cannon_ray_spawn(from, &delta, to, 0, angle_then_damage);
        else shock_blaster_ray_spawn(from, &delta, to, 0, angle_then_damage);
    }
none:
    result = 0;
done:
    return result;
}
/* localdecomp:end func_L01_0036C828 */

/* localdecomp:start func_L01_0036CB08 */
#include "vu0.h"


extern void vec_rotate_axis(void *, void *, void *, f32);
extern void vec_scale(void *, void *, f32);
extern f32 rand_range(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern struct Particle *particle_spawn_smoke(void *, f32, f32, f32, s32, void *, f32, u32, s32);
extern struct Particle *particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern void quaternion_from_axis_angle(void *, void *, f32);
extern void quat_rotate_vec(void *, void *, void *);
extern f32 rand_angle(void);
extern void dir_from_angles(void *, f32, f32, f32);
extern s32 colour_swap_channels(u32, s32);
extern s32 rand_int(s32, s32);
extern struct Particle *particle_spawn_fire_puff(void *, void *, s32, s32, s32, s32, s32, s32, s32, f32);

extern struct Hero hero_0036CB08;
/* Muzzle effects of one Shock Blaster shot: a fan of smoke puffs and embers around the aim
   direction, two fire puffs, all carried along by the hero's velocity where that applies. */
void shock_blaster_muzzle(u8 *self, vu0_v4 *pos) {
    vu0_v4 spin_quat;
    vu0_v4 spray_dir;
    vu0_v4 tilted_aim = { 0.3f, -1.0f, 0.0f };
    vu0_v4 center;
    vu0_v4 velocity;
    vu0_v4 spawn_pos;
    vu0_v4 hero_drift;
    vu0_v4 offset;
    vu0_v4 puff_velocity;
    u8 *p;
    f32 angle;
    f32 ember_size;
    f32 puff_scale;
    s32 i;
    s32 j;
    s32 spin;
    struct Particle *smoke;
    SmokeData *smoke_data;

    tilted_aim.w = 1.0f;
    angle = 0.0f;
    center = *pos;
    vec_rotate_axis(&tilted_aim, hero_0036CB08.aim_matrix, &hero_0036CB08.aim_matrix[1], 0.34906584f);
    spray_dir = tilted_aim;
    qzero(&hero_drift);
    if (hero_0036CB08.ground_frames != 0) {
        vec_scale(&hero_drift, &hero_0036CB08.vel, 1.7f);
    }
    vec_scale(&offset, hero_0036CB08.aim_matrix, 0.4f);
    vec_add_ab(&center, &center, &offset);
    for (i = 0; i < 20; i++) {
        angle = angle_add(angle, rand_range(0.0f, 0.62831855f));
        vec_scale(&velocity, &spray_dir, rand_range(0.24000001f, 0.32000002f));
        vec_add_ab(&velocity, &velocity, &hero_drift);
        spawn_pos.x = center.x + rand_range_signed(0.0f, 0.3f);
        spawn_pos.y = center.y + rand_range_signed(0.0f, 0.3f);
        spawn_pos.z = center.z + rand_range_signed(0.0f, 0.3f);
        spin = rand_range_signed(1.0f, 2.0f);
        smoke = particle_spawn_smoke(&spawn_pos, 0.0f, 1.0f, 1.01f, spin, &hero_0036CB08.vel,
                              rand_range(0.2f, 0.75f) * 210000.0f, 0x7FFFFFFF, 0);
        if (smoke != 0) {
            smoke->blend = 0x48;
            smoke->timer = 50;
            smoke->draw_range = 0x44;
            smoke_data = &smoke->data.smoke;
            smoke_data->drift.w = 4.0f;
            smoke_data->state = 3;
            smoke_data->alpha = 0x30;
            smoke_data->fade_frames = (u8)smoke->timer;
        }
        spawn_pos.x = center.x + rand_range_signed(0.0f, 0.6f);
        spawn_pos.y = center.y + rand_range_signed(0.0f, 0.6f);
        spawn_pos.z = center.z + rand_range_signed(0.0f, 0.6f);
        ember_size = rand_range(0.2f, 1.75f);
        vec_sub_ab(&spawn_pos, &spawn_pos, &velocity);
        particle_spawn_ember(&spawn_pos, &velocity, 5, 0x7F, 0x404040, spin, ember_size * 210000.0f, 500.0f, 0.95f, 0.0f, 0.0f);
        if (fabs_asm(angle) > 1e-5f) {
            quaternion_from_axis_angle(&spin_quat, hero_0036CB08.aim_matrix, angle);
            quat_rotate_vec(&spray_dir, &tilted_aim, &spin_quat);
        }
    }
    {
        f32 speed = rand_range(8.0f, 12.0f) * 0.020000001f;
        vec_scale(&tilted_aim, hero_0036CB08.aim_matrix, speed);
    }
    puff_scale = 0.5f;
    for (j = 0; j < 2; j++) {
        f32 pitch = rand_range(0.2617994f, 1.3962634f);
        f32 yaw = rand_angle();
        dir_from_angles(&puff_velocity, puff_scale * (rand_range(7.0f, 10.5f) * 0.020000001f), yaw, pitch);
        vec_add_ab(&puff_velocity, &puff_velocity, &tilted_aim);
        puff_velocity.z += 0.060000002f;
        {
            s32 start_color = colour_swap_channels(0x4F007FFF, 0);
            s32 end_color = colour_swap_channels(0x1F00007F, 0);
            particle_spawn_fire_puff(pos, &puff_velocity, start_color, end_color, rand_int(50, 100), 1, -1, -1, 0, puff_scale * 40000.0f);
        }
    }
}
/* localdecomp:end func_L01_0036CB08 */

/* localdecomp:start func_L01_0036D018 */
extern struct Hero hero_0036D018;
extern struct ScreenState screen_state_0036D018;
extern vu0_v4 camera_transform;
extern f32 game_camera[];
extern struct ParticleTypeTextures particle_type_textures_0036D018;
extern f32 shock_shot_spoke_length;
__asm__(".extern D_L01_001DD824, 4");
extern f32 shock_shot_spoke_width;
__asm__(".extern D_L01_001DD828, 4");
extern f32 shock_shot_spoke_tip_width;
__asm__(".extern D_L01_001DD82C, 4");
extern f32 shock_shot_swirl_size_full;
__asm__(".extern D_L01_001DD830, 4");
extern f32 shock_shot_swirl_size_faded;
__asm__(".extern D_L01_001DD834, 4");
extern f32 shock_shot_swirl_spin_a;
__asm__(".extern D_L01_001DD838, 4");
extern f32 shock_shot_swirl_spin_b;
__asm__(".extern D_L01_001DD83C, 4");
extern f32 shock_shot_glow_size;
__asm__(".extern D_L01_001DD840, 4");
extern f32 shock_shot_screen_flash_alpha;
__asm__(".extern D_L01_001DD848, 4");
/* Draw callback for a fired Shock Blaster shot: spokes and two squares at the muzzle, the fading
   swirl out along the shot, and for a time a glow over the view with a full-screen flash. A
   charged shot also throws sparks. */
void shock_blaster_shot_draw(struct Moby *moby) {
    extern void gravity_direction(void *, void *, s32);
    extern void vec_set_length(void *, void *, f32);
    extern void fx_quad_setup(void *, s32, s32, long);
    extern void vec3_cross(void *, void *, void *);
    extern void fx_quad_draw(void *, s32, s32);
    extern f32 fast_atan2(f32, f32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern struct Particle *particle_spawn_sprite(void *a, void *b, s32 life, s32 colour, s32 c, s32 d, s32 e, f32 g, f32 h, f32 i, s32 f);
    extern void packet_set_gs_register(s32 code, long value);
    extern void fx_screen_rect(s32, s32, s32, s32, s32);
    SpriteQuad quad;
    vu0_v4 muzzle_pos, up_dir, to_camera, VC0, VD0, VE0, VF0, V100, V110, half_height, half_width, quad_center, glow_offset;
    struct ShockBlasterShotVars *vars = moby->pvar;
    f32 a, bearing, t, fade;
    s32 i, j, col, life;
    struct Particle *spark;

    muzzle_pos = *(vu0_v4 *)&vars->muzzle_pos;
    gravity_direction(&muzzle_pos, &up_dir, 1);
    vec_sub_ba(&to_camera, &camera_transform, &muzzle_pos);
    vec_set_length(&to_camera, &to_camera, 1.0f);
    if (vars->count) {
        a = (f32)vars->count * vars->unk_20;
        fx_quad_setup(&quad, 0x1A, 1, 0x80);
        a = a * 255.0f;
        col = ((s32)a << 24) | 0x2040FF;
        quad.c[3] = col; quad.c[2] = col; quad.c[1] = col; quad.c[0] = col;
        quad.uv[0] = 0.5f; quad.uv[1] = 0.0f; quad.uv[2] = 0.5f; quad.uv[3] = 1.0f;
        quad.uv[4] = 1.0f; quad.uv[5] = 0.0f; quad.uv[6] = 1.0f; quad.uv[7] = 1.0f;
        vec_scale(&VC0, &up_dir, shock_shot_spoke_length);
        vec_add_ab(&VD0, &muzzle_pos, &VC0);
        quaternion_from_axis_angle(&VE0, &to_camera, vars->angle0_c);
        quat_rotate_vec(&VC0, &VC0, &VE0);
        for (i = 0; i < 8; i++) {
            vec3_cross(&VF0, &to_camera, &VC0);
            vec_set_length(&VF0, &VF0, shock_shot_spoke_width);
            t = shock_shot_spoke_tip_width / shock_shot_spoke_width;
            vec_add_ab(&quad.p[0], &muzzle_pos, &VF0);
            vec_sub_ab(&quad.p[1], &muzzle_pos, &VF0);
            vec_scale(&VF0, &VF0, t);
            vec_add_ab(&V100, &muzzle_pos, &VC0);
            vec_add_ab(&quad.p[2], &V100, &VF0);
            vec_sub_ab(&quad.p[3], &V100, &VF0);
            fx_quad_draw(&quad, 0, 0);
            if (i < 7) {
                quaternion_from_axis_angle(&VE0, &to_camera, 0.7853981852531433f);
                quat_rotate_vec(&VC0, &VC0, &VE0);
            }
        }
        if (vars->unk_54) {
            for (j = 39; j >= 0; j--) {
                bearing = fast_atan2(hero_0036D018.pos.x - game_camera[0x50], hero_0036D018.pos.y - game_camera[0x51]);
                rand_range_signed(1.0f, 2.0f);
                VF0.x = moby->position.x + rand_range_signed(0.0f, 0.15000000596046448f);
                VF0.y = moby->position.y + rand_range_signed(0.0f, 0.15000000596046448f);
                VF0.z = moby->position.z - 0.30000001192092896f;
                bearing = angle_add(bearing, rand_range_signed(0.0f, -6.2831854820251465f));
                V100.x = fast_cos(bearing) * 0.20000001788139343f;
                V100.y = fast_sin(bearing) * 0.20000001788139343f;
                V100.z = 0.0f;
                life = (rand_int(10, 30) * 5 + 2) / 6;
                /* BUG: the limits are the wrong way round, so this is always -2. */
                spark = particle_spawn_sprite(&VF0, &V100, life, 0x707070, rand_int(-2, -4), 0x30, 0,
                                          63000.00390625f, 168000.0f, 0.0f, 0);
                if (spark)
                    spark->texture = *particle_type_textures_0036D018.id;
            }
        }
    }
    fade = (f32)vars->unk_0A * vars->unk_24;
    vars->angle = angle_add(vars->angle, shock_shot_swirl_spin_a * 0.01745329238474369f);
    vars->angle2 = angle_add(vars->angle2, shock_shot_swirl_spin_b * 0.01745329238474369f);
    fx_quad_setup(&quad, 0x3D, 1, 0x80);
    quad.uv[0] = 0.0f; quad.uv[1] = 0.0f; quad.uv[2] = 0.0f; quad.uv[3] = 1.0f;
    quad.uv[4] = 1.0f; quad.uv[5] = 0.0f; quad.uv[6] = 1.0f; quad.uv[7] = 1.0f;
    col = ((s32)(fade * 20.0f) << 24) | 0x8080FF;
    quad.c[3] = col; quad.c[2] = col; quad.c[1] = col; quad.c[0] = col;
    vec_scale(&VC0, &vars->unk_30, fade * -16.0f + 16.0f);
    vec_add_ba(&VD0, &muzzle_pos, &VC0);
    vec_sub_ab(&VE0, &camera_transform, &VD0);
    vec_set_length(&VE0, &VE0, 1.0f);
    quaternion_from_axis_angle(&VF0, &VE0, vars->angle);
    vec3_cross(&V100, &VE0, &up_dir);
    vec3_cross(&V110, &V100, &VE0);
    quat_rotate_vec(&half_height, &V110, &VF0);
    t = shock_shot_swirl_size_faded + (shock_shot_swirl_size_full - shock_shot_swirl_size_faded) * fade;
    vec_set_length(&half_height, &half_height, t);
    vec3_cross(&half_width, &VE0, &half_height);
    vec_set_length(&half_width, &half_width, t);
    vec_add_ba(&quad_center, &VD0, &half_height);
    vec_add_ab(&quad.p[0], &quad_center, &half_width);
    vec_sub_ab(&quad.p[1], &quad_center, &half_width);
    vec_sub_ab(&quad_center, &VD0, &half_height);
    vec_add_ba(&quad.p[2], &quad_center, &half_width);
    vec_sub_ab(&quad.p[3], &quad_center, &half_width);
    fx_quad_draw(&quad, 0, 0);
    quaternion_from_axis_angle(&VF0, &VE0, vars->angle2);
    quat_rotate_vec(&half_height, &V110, &VF0);
    vec_scale(&half_height, &half_height, t);
    vec3_cross(&half_width, &VE0, &half_height);
    vec_set_length(&half_width, &half_width, t);
    vec_add_ba(&quad_center, &VD0, &half_height);
    vec_add_ab(&quad.p[0], &quad_center, &half_width);
    vec_sub_ab(&quad.p[1], &quad_center, &half_width);
    vec_sub_ab(&quad_center, &VD0, &half_height);
    vec_add_ba(&quad.p[2], &quad_center, &half_width);
    vec_sub_ab(&quad.p[3], &quad_center, &half_width);
    fx_quad_draw(&quad, 0, 0);
    if (vars->unk_40) {
        fade = (f32)vars->unk_40 * vars->unk_44;
        fx_quad_setup(&quad, 0xB, 4, 0x80);
        col = ((s32)(fade * 255.0f) << 24) | 0x808080;
        quad.c[3] = col; quad.c[2] = col; quad.c[1] = col; quad.c[0] = col;
        vec_scale(&glow_offset, &to_camera, -0.10000000149011612f);
        vec_add_ba(&VD0, &camera_transform, &glow_offset);
        vec3_cross(&half_width, &to_camera, &up_dir);
        vec_set_length(&half_width, &half_width, shock_shot_glow_size);
        vec3_cross(&half_height, &half_width, &to_camera);
        vec_set_length(&half_height, &half_height, shock_shot_glow_size);
        vec_add_ba(&quad_center, &VD0, &half_height);
        vec_add_ab(&quad.p[0], &quad_center, &half_width);
        vec_sub_ab(&quad.p[1], &quad_center, &half_width);
        vec_sub_ab(&quad_center, &VD0, &half_height);
        vec_add_ba(&quad.p[2], &quad_center, &half_width);
        vec_sub_ab(&quad.p[3], &quad_center, &half_width);
        fx_quad_draw(&quad, 0, 0);
        col = ((s32)(shock_shot_screen_flash_alpha * fade) << 24) | 0x808080;
        quad.c[3] = col; quad.c[2] = col; quad.c[1] = col; quad.c[0] = col;
        packet_set_gs_register(0x42, 0x48);
        fx_screen_rect(0, screen_state_0036D018.height, 0, screen_state_0036D018.width, quad.c[0]);
    }
}
/* localdecomp:end func_L01_0036D018 */

/* localdecomp:start func_L01_0036D8C8 */
#include "vu0.h"
typedef union {
    vu0_q q;
    f32 f[4];
} ChargeRingVector;
extern struct Hero hero_0036D8C8;
extern f32 shock_charge_ring_scroll;
extern f32 shock_charge_ring_scale_x;
__asm__(".extern D_L01_001DD85C, 4");
extern f32 shock_charge_ring_scale_y;
__asm__(".extern D_L01_001DD858, 4");
extern f32 shock_charge_ring_scale_z;
__asm__(".extern D_L01_001DD854, 4");
extern s32 shock_charge_ring_texture;
__asm__(".extern D_L01_001DD868, 4");
extern s32 shock_charge_outer_ring_texture;
__asm__(".extern D_L01_001DD86C, 4");
/* Draws the two rings of a charged Shock Blaster 5 units ahead of the gun, oriented along the
   aim, with a scrolling texture. */
void shock_blaster_charge_rings(struct Moby *moby) {
    extern void moby_point_position(s32,s32,void *);
    extern void vec_scale(void *,void *,f32);
    extern f32 vec_length_xy(void *);
    extern f32 fast_atan2(f32,f32);
    extern void matrix_from_angles(void *,void *);
    extern void fx_ring_fan(void *,s32,u32,s32,s32,f32);
    ChargeRingVector matrix[4];
    ChargeRingVector ring_pos, aim_dir, angles, offset;

    RETURN_IF_REMOVED(moby);
    moby_point_position((s32)moby,0,&ring_pos);
    if(hero_0036D8C8.gun_points_up) vec_scale(&aim_dir,&moby->matrix[1],-1.0f);
    else aim_dir.q=*(vu0_q *)&hero_0036D8C8.body_moby->matrix[0];
    angles.f[0]=0.0f;
    angles.f[1]=-fast_atan2(vec_length_xy(&aim_dir),aim_dir.f[2]) + -DEG_TO_RAD(90.0f);
    angles.f[2]=fast_atan2(aim_dir.f[0],aim_dir.f[1]);
    angles.f[3]=1.0f;
    matrix_from_angles(matrix,&angles);
    if(hero_0036D8C8.gun_points_up) vec_scale(&offset,&moby->matrix[1],-1.0f);
    else offset.q=*(vu0_q *)&hero_0036D8C8.body_moby->matrix[0];
    vec_scale(&offset,&offset,5.0f);
    vec_add_ab(&ring_pos, &ring_pos, &offset);
    matrix[3]=ring_pos;
    vec_scale(&matrix[0],&matrix[0],shock_charge_ring_scale_x);
    vec_scale(&matrix[1],&matrix[1],shock_charge_ring_scale_y);
    vec_scale(&matrix[2],&matrix[2],shock_charge_ring_scale_z);
    shock_charge_ring_scroll += 0.2f;
    if(shock_charge_ring_scroll >= 7.0f) shock_charge_ring_scroll -= 7.0f;
    fx_ring_fan(matrix,shock_charge_ring_texture,(shock_blaster_ring_timer*5 <<24)|0x00FF8080,4,1,shock_charge_ring_scroll);
    vec_scale(&matrix[0],&matrix[0],shock_charge_ring_scale_x*1.25f);
    vec_scale(&matrix[1],&matrix[1],shock_charge_ring_scale_y*1.25f);
    fx_ring_fan(matrix,shock_charge_outer_ring_texture,(shock_blaster_ring_timer*3 <<24)|0x00FFC480,2,1,shock_charge_ring_scroll);
}
/* localdecomp:end func_L01_0036D8C8 */

/* localdecomp:start func_L01_0036DB20 */
extern s32 shock_blaster_charge_warp_timer;
extern void moby_point_position(s32, s32, void *);
extern void screen_warp_draw(void *, s32, s32, f32, f32, f32, f32);
/* Draw callback: warps the screen at the gun's first point, as strongly as the Shock Blaster's
   charge timer says. */
void shock_blaster_charge_warp(s32 moby) {
    u8 muzzle_pos[16];
    RETURN_IF_REMOVED((struct Moby *)moby);
    moby_point_position(moby, 0, muzzle_pos);
    screen_warp_draw(muzzle_pos, 66, shock_blaster_charge_warp_timer * 5, 1.0f, 0.0f, 0.0f, 0.9f);
}
/* localdecomp:end func_L01_0036DB20 */

/* localdecomp:start func_L01_0036DB78 */
extern s32 screen_warp_frame_texture;
__asm__(".extern D_L01_001DD870, 4");
extern s32 screen_warp_colour;
__asm__(".extern D_L01_001DD878, 4");
extern s32 screen_warp_blend_a;
__asm__(".extern D_L01_001DD87C, 4");
extern s32 screen_warp_blend_b;
__asm__(".extern D_L01_001DD880, 4");
extern s32 screen_warp_blend_c;
__asm__(".extern D_L01_001DD884, 4");
extern s32 screen_warp_blend_d;
__asm__(".extern D_L01_001DD888, 4");
extern s32 screen_warp_overlay_blend_a;
__asm__(".extern D_L01_001DD88C, 4");
extern s32 screen_warp_overlay_blend_b;
__asm__(".extern D_L01_001DD890, 4");
extern s32 screen_warp_overlay_blend_c;
__asm__(".extern D_L01_001DD894, 4");
extern s32 screen_warp_overlay_blend_d;
__asm__(".extern D_L01_001DD898, 4");
extern s32 screen_warp_overlay_u0;
__asm__(".extern D_L01_001DD89C, 4");
extern s32 screen_warp_overlay_v0;
__asm__(".extern D_L01_001DD8A0, 4");
extern s32 screen_warp_overlay_u1;
__asm__(".extern D_L01_001DD8A4, 4");
extern s32 screen_warp_overlay_v1;
__asm__(".extern D_L01_001DD8A8, 4");
extern s32 screen_warp_overlay_texture;
__asm__(".extern D_L01_001DD8CC, 4");

extern s32 video_wide_buffer;
extern s32 gs_buffer_addresses[];
extern struct ScreenState screen_state;
extern void gs_alpha_blend_state_add(void);
extern void packet_set_gs_register(s32 code, long value);
extern void append_fullscreen_setup_strips(void);
extern long fx_tex0(s32 tex);
extern void fx_screen_rect_textured(s32 x0, s32 y0, s32 x1, s32 y1, s32 u0, s32 v0, s32 u1, s32 v1, long colour, long tex);

/*
 * Redraws the frame (texture -7) in four mirrored quarters through the warp's texture; the Nitro,
 * Flux scope and RY3NO code have copies.
 */
void screen_warp_draw(void *buf, s32 tex, s32 alpha, f32 unused_a, f32 unused_b, f32 unused_c, f32 unused_d)
{
    long colour;
    long frame_tex;
    s32 w;
    s32 h;

    gs_alpha_blend_state_add();
    if (video_wide_buffer) {
        screen_warp_overlay_texture = -1;
        screen_warp_overlay_u1 = 0xEC;
        screen_warp_overlay_v1 = 0xF0;
    }
    packet_set_gs_register(0x4E, (gs_buffer_addresses[2] >> 13) | 0x1000000 | 0x100000000);
    packet_set_gs_register(0x42, (long)screen_warp_blend_a | ((long)screen_warp_blend_b << 2) | ((long)screen_warp_blend_c << 4) | ((long)screen_warp_blend_d << 6) | 0x8000000000);
    append_fullscreen_setup_strips();
    frame_tex = fx_tex0(screen_warp_frame_texture);
    colour = (alpha << 24) | 0x7F7F7F;
    fx_screen_rect_textured(0, 0, (s32)(screen_state.width * 0.5f), (s32)(screen_state.height * 0.5f), 0, 0, 0xFF, 0xFF, colour, frame_tex);
    fx_screen_rect_textured(screen_state.width, 0, -(s32)(screen_state.width * 0.5f), (s32)(screen_state.height * 0.5f), 0, 0, 0xFF, 0xFF, colour, frame_tex);
    fx_screen_rect_textured(0, screen_state.height, (s32)(screen_state.width * 0.5f), -(s32)(screen_state.height * 0.5f), 0, 0, 0xFF, 0xFF, colour, frame_tex);
    fx_screen_rect_textured(screen_state.width, screen_state.height, -(s32)(screen_state.width * 0.5f), -(s32)(screen_state.height * 0.5f), 0, 0, 0xFF, 0xFF, colour, frame_tex);
    packet_set_gs_register(0x42, (long)screen_warp_blend_a | ((long)screen_warp_blend_b << 2) | ((long)screen_warp_blend_c << 4) | ((long)screen_warp_blend_d << 6) | 0x8000000000);
    packet_set_gs_register(0x42, (long)screen_warp_overlay_blend_a | ((long)screen_warp_overlay_blend_b << 2) | ((long)screen_warp_overlay_blend_c << 4) | ((long)screen_warp_overlay_blend_d << 6) | 0x8000000000);
    fx_screen_rect_textured(0, 0, screen_state.width, screen_state.height, screen_warp_overlay_u0, screen_warp_overlay_v0, screen_warp_overlay_u1, screen_warp_overlay_v1, screen_warp_colour, fx_tex0(screen_warp_overlay_texture));
    packet_set_gs_register(0x4E, 0x1000000 | (gs_buffer_addresses[2] >> 13));
}
/* localdecomp:end func_L01_0036DB78 */

/* localdecomp:start func_L01_0036DEB0 */
#include "vu0.h"
extern void timer_tick_byte(void *);
extern s32 rand_below_0036DEB0(s32);

/*
 * While the byte of the gun is non-zero, counts it down and puffs smoke at the muzzle: four small
 * tinted puffs and three white ones of shrinking size.
 */
void annihilator_muzzle_smoke(struct Moby *moby) {
    vu0_v4 pos;
    vu0_v4 offset;
    vu0_v4 velocity;
    s32 i;
    s32 j;
    s32 spin;
    s32 life;
    f32 size;

    if (moby->class_byte == 0) {
        return;
    }
    timer_tick_byte(&moby->class_byte);
    vec_scale(&pos, &moby->matrix[1], 0.1f);
    vec_add_ba(&pos, &pos, &moby->position);
    vec_scale(&offset, moby->matrix, 0.275f);
    vec_add_ab(&pos, &pos, &offset);
    vec_scale(&velocity, &moby->matrix[1], 0.120000005f);
    for (i = 0; i < 4; i++) {
        struct Particle *smoke;
        spin = rand_below_0036DEB0(0x10);
        if (rand_below_0036DEB0(2) != 0) {
            spin = -spin;
        }
        smoke = particle_spawn_smoke(&pos, 0.04f, 1.0f, 0.9f, spin, &velocity, 84000.0f, 0x7F204080, 0);
        if (smoke != 0) {
            SmokeData *smoke_data = &smoke->data.smoke;
            smoke->timer = 7;
            smoke->draw_range = ((moby->draw_dist >> 5) << 4) + 4;
            smoke_data->state = 2;
            smoke_data->alpha = 0x7F;
            smoke_data->fade_frames = (u8)smoke->timer;
        }
    }
    spin = 0x10;
    size = 15750.001f;
    life = 2;
    for (j = 0; j < 3; j++) {
        struct Particle *smoke;
        smoke = particle_spawn_smoke(&pos, 0.02f, 1.0f, 1.0f, spin, &velocity, size, 0x7FFFFFFF, 0);
        if (smoke != 0) {
            SmokeData *smoke_data = &smoke->data.smoke;
            smoke->draw_range = ((moby->draw_dist >> 5) << 4) + 4;
            smoke->timer = life;
            smoke->spin = rand_below_0036DEB0(0xFF);
            smoke_data->state = 2;
            smoke_data->alpha = 0x7F;
            smoke_data->fade_frames = (u8)smoke->timer;
        }
        spin = -spin;
        life <<= 1;
        size -= 3150.0f;
    }
}
/* localdecomp:end func_L01_0036DEB0 */

/* localdecomp:start func_L01_0036E120 */
#include "vu0.h"

extern f32 annihilator_ember_cone_degrees;
__asm__(".extern D_L01_001DD8D0, 4");
extern f32 annihilator_ember_jitter;
__asm__(".extern D_L01_001DD8D4, 4");
extern s32 annihilator_ember_alpha;
__asm__(".extern D_L01_001DD8D8, 4");
extern s32 annihilator_ember_colour;
__asm__(".extern D_L01_001DD8DC, 4");
extern s32 annihilator_ember_life;
__asm__(".extern D_L01_001DD8E0, 4");
extern f32 D_L01_001DD8E4;
__asm__(".extern D_L01_001DD8E4, 4");
extern f32 annihilator_ember_speed_min;
__asm__(".extern D_L01_001DD8E8, 4");
extern f32 annihilator_ember_speed_max;
__asm__(".extern D_L01_001DD8EC, 4");
extern f32 annihilator_ember_size_min;
__asm__(".extern D_L01_001DD8F0, 4");
extern f32 annihilator_ember_size_max;
__asm__(".extern D_L01_001DD8F4, 4");
extern f32 D_L01_001DD8F8;
__asm__(".extern D_L01_001DD8F8, 4");

extern void vec_rotate_by_matrix(void *, void *, void *);
extern struct Particle *particle_spawn_fire_streak(void *, void *);
extern struct Hero hero_0036E120;
extern u8 *particle_type_textures_0036E120[];

/* One-off effects of an Annihilator shot: starts the 5-frame muzzle smoke and throws 20 fire
   streaks and 20 embers in a fan around the aim direction. */
void annihilator_muzzle(struct Moby *moby) {
    vu0_v4 spin_quat;
    vu0_v4 spray_dir;
    vu0_v4 axis;
    vu0_v4 muzzle_pos;
    vu0_v4 velocity;
    vu0_v4 spawn_pos;
    vu0_v4 hero_drift;
    struct Particle *streak;
    struct Particle *ember;
    s32 i;
    f32 angle;
    s32 life;
    s32 spin;
    f32 size_scale;
    vu0_v4 *streak_data;
    s32 color;

    *(vu0_q *)&axis = 0;
    axis.x = 0.3f;
    axis.y = -1.0f;
    axis.w = 1.0f;
    color = 0x307F7F7F;
    vec_rotate_by_matrix(&axis, &axis, moby->matrix);
    angle = 0.0f;
    vec_add_ab(&muzzle_pos, &moby->position, &axis);
    moby->class_byte = 5;
    vec_rotate_axis(&axis, hero_0036E120.aim_matrix, &hero_0036E120.aim_matrix[1], 0.34906584f);
    spray_dir = axis;
    for (i = 19; i >= 0; i--) {
        angle = angle_add(angle, rand_range(0.0f, 0.62831855f));
        vec_scale(&velocity, &spray_dir, rand_range(0.120000005f, 0.36f));
        streak = particle_spawn_fire_streak(&muzzle_pos, &velocity);
        if (streak != 0) {
            streak_data = (vu0_v4 *)(&streak->data.fire_streak.velocity);
            vec_scale(&velocity, &spray_dir, 0.75f);
            vec_add_ab(&streak->position, &muzzle_pos, &velocity);
            streak->data.fire_streak.tail = muzzle_pos;
            streak_data->w = 2.0f;
            streak->position.w = 0.05f;
            streak->data.fire_streak.tail.w = 0.5f;
            streak->color = color;
            *(s32 *)&streak->size = color;
        }
        if (fabs_asm(angle) > 1e-5f) {
            quaternion_from_axis_angle(&spin_quat, hero_0036E120.aim_matrix, angle);
            quat_rotate_vec(&spray_dir, &axis, &spin_quat);
        }
    }
    vec_rotate_axis(&axis, hero_0036E120.aim_matrix, &hero_0036E120.aim_matrix[1], annihilator_ember_cone_degrees * 0.017453292f);
    angle = 0.0f;
    spray_dir = axis;
    qzero(&hero_drift);
    if (hero_0036E120.ground_frames != 0) {
        vec_scale(&hero_drift, &hero_0036E120.vel, 1.7f);
    }
    for (i = 0; i < 20; i++) {
        angle = angle_add(angle, rand_range(0.0f, 0.62831855f));
        vec_scale(&velocity, &spray_dir, rand_range(annihilator_ember_speed_min * 0.020000001f, annihilator_ember_speed_max * 0.020000001f));
        vec_add_ab(&velocity, &velocity, &hero_drift);
        life = (annihilator_ember_life * 5 + 2) / 6;
        spin = rand_range_signed(1.0f, 2.0f);
        spawn_pos.x = muzzle_pos.x + rand_range_signed(0.0f, annihilator_ember_jitter);
        spawn_pos.y = muzzle_pos.y + rand_range_signed(0.0f, annihilator_ember_jitter);
        spawn_pos.z = muzzle_pos.z + rand_range_signed(0.0f, annihilator_ember_jitter);
        size_scale = rand_range(annihilator_ember_size_min, annihilator_ember_size_max);
        vec_sub_ab(&spawn_pos, &spawn_pos, &velocity);
        ember = particle_spawn_ember(&spawn_pos, &velocity, life, annihilator_ember_alpha, annihilator_ember_colour, spin,
                          size_scale * 210000.0f, D_L01_001DD8F8, D_L01_001DD8E4, 0.0f, 0.0f);
        if (ember != 0) {
            ember->texture = particle_type_textures_0036E120[0x5B][0];
        }
        if (fabs_asm(angle) > 1e-5f) {
            quaternion_from_axis_angle(&spin_quat, hero_0036E120.aim_matrix, angle);
            quat_rotate_vec(&spray_dir, &axis, &spin_quat);
        }
    }
}
/* localdecomp:end func_L01_0036E120 */

/* localdecomp:start func_L01_0036E578 */
#include "vu0.h"
extern struct Hero hero_0036E578;
extern struct Pad *hero_pad;
extern s32 game_mode_current;
extern s32 annihilator_dry_fire_pending;
extern u8 annihilator_rumble_pattern[];
extern struct WeaponRow weapon_table_l01_0036E578[];
extern struct LightSlots light_slots[];
extern vu0_v4 camera_position_0036E578;



/* Update for the Annihilator. Finds a target with the aim assist and locks on once it has stayed
   the same for a few frames, fires missiles at the weapon's rate, and runs the muzzle light and
   rumble. */
void annihilator_update(struct Moby *self)
{
    extern s32 timer_tick_seconds(void *);
    extern void hero_change_state(s32, s32);
    extern void moby_anim_blend_flags(void *, s32, s32, s32, s32);
    extern u32 crosshair_colour(f32, f32);
    extern void reticle_marker_add(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
    extern struct AnnihilatorTarget *gun_target(void *, void *, f32, f32, f32, f32, f32, s32);
    extern struct DamageRecord *moby_damage_record(void *);
    extern s32 timer_tick(void *);
    extern f32 vec_distance(void *, void *);
    extern void target_mark_draw(void *, void *, s32);
    extern void moby_anim_blend(void *, s32, s32, s32);
    extern s32 ammo_use(s32, s32);
    extern s32 ball_damage(void *, s32, void *, s32, f32);
    extern s32 moby_is_class_500_to_540(void *);
    extern s32 moby_play_sound(s32, s32, void *);
    extern void hero_fire_anim(s32);
    extern s32 rumble_start(void *, s32);
    extern s32 ammo_get(s32);
    extern void rumble_stop(s32, s32);
    extern s32 light_add_floats(void *, f32, f32, f32, f32, f32);
    extern void timer_tick_short(void *);
    extern void light_remove(s32);
    extern void annihilator_fire(struct Moby *);
    struct AnnihilatorVars *vars;
    struct Moby *target;
    struct DamageRecord *info;
    struct AnnihilatorTarget *locked;
    s32 i;
    s32 count;
    s32 can_fire;
    f32 distance_fraction;
    f32 cone;
    f32 cone2;
    f32 light_r;
    f32 light_g;
    f32 light_b;
    vu0_v4 aim_dir;
    vu0_v4 aim_from;
    vu0_v4 mark_pos;
    vu0_v4 pos;
    vu0_v4 offset;
    vu0_v4 hero_offset;

    vars = self->pvar;
    if (self->state == 0) {
        self->state = 1;
        vars->light = -1;
        vars->lock_wait = 4;
        vars->rumble = -1;
        vars->flash = 0;
        vars->target = 0;
        vars->last = 0;
        vars->aiming = 0;
    }
    if ((weapon_table_l01_0036E578 + item_weapon_rows[0x3F])->level >= 2)
        item_flags[0x3F] |= 2;
    if ((weapon_table_l01_0036E578 + item_weapon_rows[0x3F])->level >= 3)
        item_flags[0x3F] |= 0x20;
    annihilator_muzzle_smoke(self);
    timer_tick_seconds(&vars->timer);
    if (hero_0036E578.state == 1)
        hero_change_state(0x1D, 1);
    if (self->prev_seq == self->cur_seq && (self->anim_flags & 2))
        moby_anim_blend_flags(self, 1, 0, 2, 0);
    if ((u8 *)hero_0036E578.lockon_target != 0)
        hero_0036E578.aimed_target = hero_0036E578.lockon_target;
    {
        u8 kind = (weapon_table_l01_0036E578 + item_weapon_rows[0x3F])->level;
        if (kind == 2)
            self->bangles = 3;
        else if (kind == 1)
            self->bangles = kind;
        else if (kind >= 3)
            self->bangles = 7;
    }
    if ((hero_0036E578.state == 0x1D && (hero_0036E578.body_moby->mode_flags & 1)) ||
        hero_0036E578.look_cam_mode != 0) {
        if (vars->aiming == 0) {
            vars->target = 0;
            vars->lock_wait = 4;
        }
        vars->aiming = 1;
        reticle_marker_add(0, self, crosshair_colour(0.97f, 150.0f), 0, 0x44, -1, 4, 1.0f, 0.0f, 90.0f, 0.5f, 0.5f,
                          40.0f, 40.0f);
        cone = cone2 = 0.06981317f;
        if (hero_0036E578.gun_points_up != 0 && hero_0036E578.look_cam_mode != 2) {
            vec_scale(&aim_dir, &self->matrix[1], -1.0f);
        } else {
            vu0_v4 *p = &hero_0036E578.aim_matrix[3];
            aim_dir = *p;
        }
        vec_scale(&aim_from, &hero_0036E578.body_moby->matrix[2], 0.75f);
        vec_add_ab(&aim_from, &hero_0036E578.pos, &aim_from);
    } else {
        hero_0036E578.crosshair_phase = 0;
        hero_0036E578.crosshair_alpha = 0;
        vars->aiming = 0;
        cone = 0.31415927f;
        cone2 = 0.29670596f;
        if (hero_0036E578.gun_points_up != 0 && hero_0036E578.look_cam_mode != 2) {
            vec_scale(&aim_dir, &self->matrix[1], -1.0f);
        } else {
            vu0_v4 *p = &hero_0036E578.aim_matrix[3];
            aim_dir = *p;
        }
        vec_scale(&aim_from, &hero_0036E578.body_moby->matrix[2], 0.75f);
        vec_add_ab(&aim_from, &hero_0036E578.pos, &aim_from);
    }
    target = gun_target(&aim_from, &aim_dir, cone, cone2, 30.0f, cone, cone, 1);
    if ((u8 *)(void *)vars->target != 0) {
        info = moby_damage_record(vars->target);
        locked = vars->target;
        if (locked == 0 || locked->unk_20 == 0xFE || locked->unk_20 == 0xFD || (u8 *)locked->unk_24 == 0 ||
            ((struct MobyClass *)locked->unk_24)->kind != 5 || (info != 0 && *(f32 *)info <= 0.0f) || locked->unk_31 == 0 ||
            hero_0036E578.gun_points_up != 0) {
            vars->target = 0;
            vars->lock_wait = 4;
        } else if (target != (u8 *)(void *)vars->target) {
            if (timer_tick(&vars->lose_wait) != 0) {
                vars->target = 0;
                vars->lock_wait = 4;
            }
        } else {
            vars->lose_wait = 4;
            if (hero_0036E578.look_cam_mode == 0) {
                distance_fraction = vec_distance(&camera_position_0036E578, &target->position) / 150.0f;
                target_mark_draw(&mark_pos, target, 0);
                vars->spin = angle_add(vars->spin, 0.034906585f);
                reticle_marker_add(0, self, 0xFF0FFF0F, &mark_pos, 0x26, -1, 4, fabs_asm(0.9f - distance_fraction * 0.65f), -vars->spin, 90.0f,
                                  0.5f, 0.5f, 40.0f, 40.0f);
            }
            hero_0036E578.aimed_target = target;
        }
    } else if (target == (u8 *)(void *)vars->last) {
        if (timer_tick(&vars->lock_wait) != 0) {
            vars->target = target;
            vars->lose_wait = 4;
            {
                struct DamageRecord *record = moby_damage_record(target);
                if (record == 0)
                    vars->radius = 0.1f;
                else
                    vars->radius = record->aim_height;
            }
        }
    } else {
        vars->lock_wait = 4;
    }
    vars->last = target;
    target = vars->target;
    can_fire = 1;
    if (hero_0036E578.state == 0x1D) {
        if (timer_tick(&hero_0036E578.aim_fire_delay) == 0)
            can_fire = 0;
    } else {
        hero_0036E578.aim_fire_delay = 0x21;
    }
    if (game_mode_current != 2 && vars->timer == 0.0f && hero_0036E578.no_firing == 0 && self->prev_seq < 2 &&
        hero_0036E578.item_slots[0].ticks >= 0x17 &&
        ((hero_pad->held & hero_0036E578.item_slots[0].fire_button) ||
         ((hero_pad->held & 8) && hero_0036E578.state == 0x1D)) &&
        can_fire) {
        if (self->cur_seq == 0)
            moby_anim_blend(self, 1, 0, 3);
        if (ammo_use(-1, 1)) {
            annihilator_dry_fire_pending = 1;
            if (target == 0) {
                vec_scale(&pos, &self->matrix[1], -1.0f);
                vec_add_ab(&pos, &pos, &self->position);
                vec_scale(&offset, self->matrix, 0.275f);
                vec_add_ab(&pos, &pos, &offset);
                count = ball_damage(&pos, 1, (u8 *)hero_0036E578.body_moby, 0, 1.0f);
                if (count != 0) {
                    for (i = 0; i < count; i++) {
                        struct Moby *nearby = ball_touched_mobys[i];
                        struct DamageRecord *nearby_damage = moby_damage_record(nearby);
                        u8 *t;
                        if (nearby->in_view != 0 && nearby->draw_dist > 0 && nearby != 0 && nearby->state != 0xFE &&
                            nearby->state != 0xFD && nearby->oclass != 0xC87 && nearby->oclass != 0xECC &&
                            nearby->oclass != 0x1D61 && nearby->oclass != 0x1BAE && nearby_damage != 0 &&
                            (0.0f < *(f32 *)nearby_damage || moby_is_class_500_to_540(nearby) != 0)) {
                            t = (u8 *)nearby->pclass;
                            if (t == 0 || t[0x46] != 5) {
                                target = (u8 *)coll_result.moby;
                                vars->target = target;
                                break;
                            }
                        }
                    }
                }
            }
            vars->flash = 0xC;
            annihilator_muzzle(self);
            moby_play_sound(0, 0, self);
            annihilator_fire(self);
            hero_fire_anim(-1);
            moby_anim_blend(self, 2, 0, 0);
            if ((weapon_table_l01_0036E578 + item_weapon_rows[0x3F])->level >= 4)
                self->anim_speed = 2.0f;
            vars->rumble = rumble_start(annihilator_rumble_pattern, 0);
            vars->timer = 1.0f / (weapon_table_l01_0036E578 + item_weapon_rows[0x3F])->shots_per_second;
        } else if ((hero_pad->pressed & hero_0036E578.item_slots[0].fire_button) || annihilator_dry_fire_pending == 1) {
            moby_play_sound(1, 0, self);
            annihilator_dry_fire_pending = 0;
        }
        if (!(((hero_pad->held & hero_0036E578.item_slots[0].fire_button) ||
               ((hero_pad->held & 8) && hero_0036E578.state == 0x1D)) &&
              ammo_get(-1) && hero_0036E578.firing != 0) &&
            vars->rumble >= 0) {
            rumble_stop(vars->rumble, 0);
            vars->rumble = -1;
        }
    }
    if (self->prev_seq != 2 && vars->flash > 0) {
        count = vars->flash;
        if (count > 10) {
            f32 t = (f32)(12 - count);
            light_r = t * 0.5f;
            light_b = t * 0.5f * 0.5f;
            light_g = t * 0.8f * 0.5f;
        } else {
            f32 t = (f32)count;
            light_r = t * 0.1f;
            light_g = t * 0.8f * 0.1f;
            light_b = t * 0.5f * 0.1f;
        }
        if (hero_0036E578.gun_points_up != 0) {
            vec_scale(&offset, &self->matrix[1], -1.0f);
            moby_point_position((s32)self, 0, &pos);
        } else {
            offset = hero_0036E578.aim_matrix[3];
            moby_point_position((s32)self, 0, &pos);
        }
        vec_add_ab(&pos, &pos, &offset);
        vec_scale(&hero_offset, &hero_0036E578.body_moby->matrix[2], 0.3f);
        vec_add_ab(&pos, &pos, &hero_offset);
        if (vars->light == -1) {
            vars->light = light_add_floats(&pos, 8.0f, 0.0f, light_r, light_g, light_b);
        } else {
            struct LightSlots *light = &light_slots[vars->light];
            *(vu0_v4 *)&light->pos = pos;
            light->w = 8.0f;
            light->red = light_r;
            light->green = light_g;
            light->blue = light_b;
        }
        timer_tick_short(&vars->flash);
    } else if (vars->light != -1) {
        light_remove(vars->light);
        vars->light = -1;
        vars->flash = 0;
    }
    if (self->cur_seq == 2) {
        if (vars->light != -1)
            light_remove(vars->light);
        vars->light = -1;
        vars->flash = 0;
    }
}
/* localdecomp:end func_L01_0036E578 */

LINKER_REMNANT("asm/levels", func_L01_0036F118);

/* localdecomp:start func_L01_0036F120 */
#include "vu0.h"
extern struct Hero hero_0036F120;
extern vu0_v4 camera_forward;
/* Aims and spawns one Annihilator missile: towards the locked target, along the gun or the
   free-look aim, or else along the hero's facing. */
void annihilator_fire(struct Moby *moby) {
    extern void moby_point_position(s32,s32,void *);
    extern void target_mark_draw(void *,void *,s32);
    extern void vec_set_length(void *,void *,f32);
    extern u8 *annihilator_missile_spawn(void *,void *,void *,void *,void *);
    vu0_v4 muzzle_pos, target_pos;
    struct AnnihilatorVars *vars = moby->pvar;
    struct Moby *missile;
    moby_point_position((s32)moby,0,&muzzle_pos);
    if((void *)(void *)vars->target) {
        target_mark_draw(&target_pos,vars->target,0);
        vec_sub_ba(&vars->unk_30,&target_pos,&muzzle_pos);
        vec_set_length(&vars->unk_30,&vars->unk_30,20.0f);
        vec_add_ab(&vars->unk_40,&vars->unk_30,&muzzle_pos);
    }
    if(hero_0036F120.gun_points_up && hero_0036F120.state!=29 &&
       (!hero_0036F120.look_cam_mode || (s32)hero_0036F120.lockon_target)) {
        vec_set_length(&vars->unk_30,&moby->matrix[1],-20.0f);
        vec_add_ab(&vars->unk_40,&vars->unk_30,&muzzle_pos);
        hero_0036F120.crosshair_phase=0;
        hero_0036F120.crosshair_alpha=0;
    } else if(hero_0036F120.state==29 ||
       (hero_0036F120.look_cam_mode && !(s32)hero_0036F120.lockon_target)) {
        vec_set_length(&vars->unk_30,&camera_forward,20.0f);
        vec_add_ab(&vars->unk_40,&vars->unk_30,&muzzle_pos);
    } else if(hero_0036F120.state==29 ||
       (hero_0036F120.look_cam_mode && (s32)hero_0036F120.lockon_target)) {
        target_mark_draw(&target_pos,vars->target,0);
        vec_sub_ba(&vars->unk_30,&target_pos,&muzzle_pos);
        vec_set_length(&vars->unk_30,&vars->unk_30,20.0f);
        vec_add_ab(&vars->unk_40,&vars->unk_30,&muzzle_pos);
    } else if(!vars->target) {
        vec_set_length(&vars->unk_30,hero_0036F120.body_moby->matrix,20.0f);
        vec_add_ab(&vars->unk_40,&vars->unk_30,&muzzle_pos);
    }
    missile=(struct Moby *)annihilator_missile_spawn(moby,&muzzle_pos,vars->target,&vars->unk_30,&vars->unk_40);
    if(missile) missile->parent=moby;
}
/* localdecomp:end func_L01_0036F120 */

/* localdecomp:start func_L01_0036F330 */
#include "vu0.h"
typedef struct {
    u8 pad_0[0x1D8];
    s32 unk_1D8;                  /* 0x1D8 */
    u8 pad_1DC[0x6F0 - 0x1DC];
    vu0_v4 aim;          /* 0x6F0 */
    u8 pad_700[0x1210 - 0x700];
    s32 fire_button;           /* 0x1210 */
    u8 pad_1214[0x1220 - 0x1214];
    s32 unk_1220;                 /* 0x1220 */
    u8 pad_1224[0x1430 - 0x1224];
    u8 *lockon_target;         /* 0x1430 */
    u8 pad_1434[0x25C0 - 0x1434];
    u8 *moby;                  /* 0x25C0 */
    s32 state;                 /* 0x25C4 */
    u8 pad_25C8[0x25E9 - 0x25C8];
    u8 unk_25E9;                  /* 0x25E9 */
    u8 pad_25EA[0x25ED - 0x25EA];
    u8 no_firing;              /* 0x25ED */
    u8 pad_25EE[0x28BC - 0x25EE];
    s32 aim_fire_wait;      /* 0x28BC */
} ShockBlasterUpdateNitroHero;
typedef struct {
    u8 pad_0[0x10];
    u8 landing[0x10];          /* 0x10 */
    f32 cooldown;              /* 0x20 */
    s32 has_landing;           /* 0x24 */
    s32 unk_28;                   /* 0x28 */
    s32 rumble;                /* 0x2C */
} NitroVars;
extern struct Hero hero_0036F330;
extern u8 D_L01_001DAFF0_0036F330;
extern s32 level_custom_gravity_0036F330;
extern s32 nitro_dry_fire_pending;
extern f32 nitro_max_range;
__asm__(".extern D_L01_001DD900, 4");
extern f32 nitro_min_range;
__asm__(".extern D_L01_001DD904, 4");
extern f32 nitro_lob_gravity;
__asm__(".extern D_L01_001DD908, 4");
extern f32 nitro_lob_speed;
__asm__(".extern D_L01_001DD90C, 4");
extern ShockBlasterUpdateSkip D_L01_001DD910;
extern ShockBlasterUpdateSkip D_L01_001DD928;
extern u8 nitro_rumble_pattern[];
extern struct WeaponRow weapon_table_l01_0036F330[];

/* Update for the Nitro Launcher. Picks a target (lock-on or aim assist), works out the lob
   velocity and where it would land, and lobs a charge when fire is held and the cooldown is
   over. */
void nitro_update(struct Moby *moby)
{
    extern void moby_point_position(s32, s32, void *);
    extern void moby_anim_blend_flags(void *, s32, s32, s32, s32);
    extern struct DamageRecord *moby_damage_record(void *);
    extern f32 vec_distance(void *, void *);
    extern s32 timer_tick(void *);
    extern struct Moby *gun_aim_target(void *, void *, f32, f32, f32, f32, void *, s32, s32, s32, f32, s32, void *, s32, s32, s32);
    extern void nitro_arc(void *, void *, struct Moby *, void *, f32, f32, f32, f32);
    extern s32 throw_landing_find(f32, void *, void *, void *, void *, void *, s32, s32);
    extern void hero_fire_stop(void);
    extern s32 ammo_use(s32, s32);
    extern void hero_fire_anim(s32);
    extern s32 rumble_start(void *, s32);
    extern void vec_rotate_axis(void *, void *, void *, f32);
    extern f32 vec_length(void *);
    extern void vec_set_length(void *, void *, f32);
    extern void nitro_charge_spawn(void *, void *, void *, s32, s32);
    extern void moby_play_sound(s32, s32, void *);
    extern s32 ammo_get(s32);
    extern void rumble_stop(s32, s32);
    extern void timer_tick_seconds(void *);
    extern void draw_callback_add(void *, void *);
    extern void nitro_marker_draw();
    NitroVars *vars = *(NitroVars **)&moby->pvar;
    struct Moby *target;
    vu0_v4 muzzle_pos;
    union { ShockBlasterUpdateSkip skip; vu0_v4 dir; } scratch;
    s32 aim_result;
    s32 wide_aim_result;
    s32 can_fire;
    u8 level;

    moby_point_position((s32)moby, 0, &muzzle_pos);
    if (moby->prev_seq == moby->cur_seq && (moby->anim_flags & 2))
        moby_anim_blend_flags((u8 *)moby, 1, 0, 2, 0);
    target = 0;
    if ((weapon_table_l01_0036F330 + item_weapon_rows[0x77])->level >= 2)
        item_flags[0x77] |= 0x20;
    if ((u8 *)hero_0036F330.lockon_target != 0 && ((u8 *)hero_0036F330.lockon_target)[0x20] != 0xFE &&
        ((u8 *)hero_0036F330.lockon_target)[0x20] != 0xFD) {
        struct DamageRecord *health = moby_damage_record(hero_0036F330.lockon_target);
        if (health != 0 && 0.0f < health->health &&
            vec_distance((u8 *)hero_0036F330.lockon_target + 0x10, &moby->position) < nitro_max_range)
            target = hero_0036F330.lockon_target;
    }
    level = (weapon_table_l01_0036F330 + item_weapon_rows[0x77])->level;
    if (level == 2)
        *(s16 *)&moby->bangles = 3;
    else if (level == 1)
        *(s16 *)&moby->bangles = level;
    else if (level >= 3)
        *(s16 *)&moby->bangles = 7;
    can_fire = 1;
    if (hero_0036F330.state == 0x1D || hero_0036F330.state == 1) {
        if (timer_tick(&hero_0036F330.aim_fire_delay) == 0)
            can_fire = 0;
    } else {
        hero_0036F330.aim_fire_delay = 0x21;
        if (target == 0) {
            scratch.skip = D_L01_001DD910;
            target = gun_aim_target(&muzzle_pos, &hero_0036F330.aim_matrix[3], 0.39269909262657166f, 1.5707963705062866f,
                                       11.100000381469727f, 0.0f, &aim_result, 0, 0, 0, 0.0f, 0, &scratch.skip, 1, -1, 0);
        }
    }
    if (D_L01_001DAFF0_0036F330 != 0 && level_current == 5) {
        scratch.skip = D_L01_001DD928;
        target = gun_aim_target(&muzzle_pos, &hero_0036F330.aim_matrix[3], 0.8726646304130554f, 1.0471975803375244f,
                                   30.0f, 0.0f, &wide_aim_result, 0, 0, 0, 0.0f, 0, &scratch.skip, 1, -1, 0);
        nitro_max_range = 30.0f;
        nitro_lob_speed = 20.0f;
    } else if (level_custom_gravity_0036F330 != 0) {
        nitro_max_range = 6.0f;
        nitro_lob_speed = 12.5f;
    } else {
        nitro_max_range = 12.0f;
        nitro_lob_speed = 12.5f;
    }
    nitro_arc(&scratch.dir, &muzzle_pos, target, 0, nitro_min_range, nitro_max_range,
                      nitro_lob_speed * 0.020000001415610313f, nitro_lob_gravity * 0.0004000000189989805f);
    vars->has_landing = throw_landing_find(0.0052000004798173904f, &muzzle_pos, &scratch.dir, vars, vars->landing, moby, 0, 0);
    switch (moby->state) {
    case 0:
        moby->state = 1;
        vars->rumble = -1;
        vars->cooldown = 0.0f;
        vars->unk_28 = 0;
    case 1:
        if ((*(ShockBlasterUpdateNitroHero *)&hero_0036F330).unk_1D8 >= 0x12)
            hero_fire_stop();
        if (can_fire && vars->cooldown == 0.0f && hero_0036F330.no_firing == 0 &&
            (hero_pad->held & (*(ShockBlasterUpdateNitroHero *)&hero_0036F330).fire_button) &&
            (*(ShockBlasterUpdateNitroHero *)&hero_0036F330).unk_1220 >= 0x13) {
            if (ammo_use(-1, 1)) {
                nitro_dry_fire_pending = 1;
                hero_fire_anim(-1);
                vars->rumble = rumble_start(nitro_rumble_pattern, 0);
                moby_anim_blend_flags((u8 *)moby, 2, 0, 2, 0);
                if (target != 0 && target->oclass == 0x1A13 && D_L01_001DAFF0_0036F330 != 0) {
                    vec_sub_ab(&scratch.dir, &target->position, &muzzle_pos);
                    vec_set_length(&scratch.dir, &scratch.dir, 0.7000000476837158f);
                    vec_rotate_axis(&scratch.dir, &scratch.dir, &hero_0036F330.body_moby->matrix[1], -0.15707963705062866f);
                }
                if (D_L01_001DAFF0_0036F330 == 0) {
                    if (vec_length(&scratch.dir) > 0.6000000238418579f)
                        vec_set_length(&scratch.dir, &scratch.dir, 0.4400000274181366f);
                }
                nitro_charge_spawn(&muzzle_pos, &scratch.dir, moby, 0, 0);
                moby_play_sound(0, 0, moby);
                vars->cooldown = 1.0f / (weapon_table_l01_0036F330 + item_weapon_rows[0x77])->shots_per_second;
            } else if ((hero_pad->pressed & (*(ShockBlasterUpdateNitroHero *)&hero_0036F330).fire_button) || nitro_dry_fire_pending == 1) {
                moby_play_sound(1, 0, moby);
                nitro_dry_fire_pending = 0;
            }
            if (!((hero_pad->held & (*(ShockBlasterUpdateNitroHero *)&hero_0036F330).fire_button) && ammo_get(-1) &&
                  hero_0036F330.firing != 0) && vars->rumble >= 0) {
                rumble_stop(vars->rumble, 0);
                vars->rumble = -1;
            }
        }
        break;
    }
    timer_tick_seconds(&vars->cooldown);
    draw_callback_add(nitro_marker_draw, moby);
}
/* localdecomp:end func_L01_0036F330 */

/* localdecomp:start func_L01_0036F9F8 */

extern s32 ammo_get(s32);
extern void landing_marker_draw(u8 *, u8 *, s32, s32, f32);

/* Draw callback: draws the Nitro Launcher's landing marker when a landing point was found and
   the launcher has ammo. */
void nitro_marker_draw(struct Moby *moby) {
    struct InfectorV5MarkerVars *vars;

    RETURN_IF_REMOVED(moby);
    vars = (struct InfectorV5MarkerVars *)moby->pvar;
    if (vars->unk_24 == 0) {
        return;
    }
    if (ammo_get(-1)) {
        landing_marker_draw((u8 *)vars, vars->direction, 0, 1, 1.0f);
    }
}
/* localdecomp:end func_L01_0036F9F8 */

/* localdecomp:start func_L01_0036FA50 */
#include "vu0.h"
extern struct Hero hero_0036FA50;
extern s32 gravity_cylinder_mode;
extern s32 level_custom_gravity;
extern vu0_v4 camera_forward_0036FA50;
/* Computes a lob's launch velocity: a fixed horizontal `speed` towards the target moby (or,
   without one, the aimed point, clamped between the two distances) with the vertical part solved
   so gravity brings it down there. Writes it to the first argument. */
void nitro_arc(vu0_v4 *out_velocity, vu0_v4 *muzzle, struct Moby *target_moby, struct Moby *aim_moby,
                     f32 min_distance, f32 max_distance, f32 speed, f32 gravity) {
    extern void vec_scale(void *, void *, f32);
    extern void gravity_direction(vu0_q *, ProjectileCurve *, s32);
    extern void hero_change_state(s32, s32);
    extern s32 pad_button_for(s32, s32);
    extern void vec_set_length(vu0_v4 *, vu0_v4 *, f32);
    extern f32 vec3_dot(vu0_v4 *, ProjectileCurve *);
    extern void vec3_cross(vu0_v4 *, vu0_v4 *, ProjectileCurve *);
    extern f32 fast_sin(f32);
    extern f32 fast_cos(f32);
    extern void front_mat3_from_quat(vu0_v4 *, vu0_v4 *);
    extern void matrix_multiply(vu0_v4 *, vu0_v4 *, vu0_v4 *);
    extern f32 vec_length(vu0_v4 *);
    extern f32 quad_ease_out(f32);
    extern void vec_rotate_by_matrix(void *, void *, void *);
    extern struct DamageRecord *moby_damage_record(void *);
    vu0_v4 horizontal, temp, up_dir, aim_point, to_aim, vertical_velocity;
    vu0_v4 muzzle_height, target_height, gravity_drop, height_error;
    vu0_v4 aim_matrix[4];
    vu0_v4 quat, axis, unit, rotated[3], matrix[3], point;
    f32 distance, denominator, plane, angle, flight_frames, inv_flight_frames;
    f32 *data;
    if (aim_moby) {
        aim_matrix[0] = aim_moby->position;
        aim_matrix[1] = aim_moby->matrix[0];
        aim_matrix[2] = aim_moby->matrix[1];
        aim_matrix[3] = aim_moby->matrix[2];
    } else {
        aim_matrix[0] = hero_0036FA50.body_moby->position;
        aim_matrix[1] = hero_0036FA50.aim_matrix[0];
        aim_matrix[2] = hero_0036FA50.aim_matrix[1];
        aim_matrix[3] = hero_0036FA50.aim_matrix[2];
    }
    out_velocity->x=1; out_velocity->y=0; out_velocity->z=0; out_velocity->w=0;
    if (hero_0036FA50.gravity_boots_on && !gravity_cylinder_mode)
        vec_scale(&up_dir,&hero_0036FA50.body_moby->matrix[2],-1.0f);
    else gravity_direction((vu0_q *)&aim_matrix[0],(ProjectileCurve *)&up_dir,0);
    distance=max_distance;
    if (!target_moby) {
        if (hero_0036FA50.state==1) hero_change_state(29,1);
        if ((hero_pad->held&pad_button_for(4,0)) && !hero_0036FA50.no_firing) {
            vec_set_length(&unit,&camera_forward_0036FA50,1.0f);
            angle=vec3_dot(&unit,(ProjectileCurve *)&up_dir);
            vec_scale(&temp,&up_dir,angle);
            vec_sub_ab(&horizontal, &unit, &temp);
            vec_set_length(&horizontal,&horizontal,1.0f);
            vec3_cross(&axis,&unit,(ProjectileCurve *)&horizontal);
            angle=vec3_dot(&unit,(ProjectileCurve *)&horizontal)*0.5f;
            vec_scale(&quat,&axis,fast_sin(angle));
            quat.w=fast_cos(angle);
            front_mat3_from_quat(&quat,matrix);
            matrix_multiply(rotated,matrix,&camera_forward_0036FA50);
            plane=-vec3_dot(&aim_matrix[0],(ProjectileCurve *)&up_dir);
            vec_set_length(&point,&camera_forward_0036FA50,1.0f);
            denominator=vec3_dot(&up_dir,(ProjectileCurve *)&point);
            if (denominator>0.0f) {
                vec_scale(&point,&point,(vec3_dot(&up_dir,(ProjectileCurve *)((u8 *)&camera_forward_0036FA50-0x20))+plane)/denominator);
                vec_sub_ba(&point, (u8 *)&camera_forward_0036FA50 - 0x20, &point);
                vec_sub_ba(&point, &point, (u8 *)&camera_forward_0036FA50 - 0x20);
                angle=vec3_dot(&point,(ProjectileCurve *)&up_dir);
                vec_scale(&temp,&up_dir,angle);
                vec_sub_ab(&horizontal, &point, &temp);
                distance=vec_length(&horizontal);
                if (max_distance<distance) distance=max_distance;
                else if (distance<min_distance) distance=min_distance;
            }
            distance=max_distance*quad_ease_out(distance/max_distance);
            vec_rotate_by_matrix(out_velocity,out_velocity,rotated);
        } else vec_rotate_by_matrix(out_velocity,out_velocity,&aim_matrix[1]);
        vec_set_length(out_velocity,out_velocity,distance);
        vec_add_ba(&aim_point, out_velocity, &aim_matrix[0]);
    } else {
        aim_point=target_moby->position;
    }
    vec_sub_ab(&to_aim, &aim_point, muzzle);
    angle=vec3_dot(&to_aim,(ProjectileCurve *)&up_dir);
    vec_scale(&temp,&up_dir,angle);
    vec_sub_ba(&horizontal, &to_aim, &temp);
    vec_set_length(out_velocity,&horizontal,speed);
    flight_frames=vec_length(&horizontal)/speed;
    inv_flight_frames=1.0f/flight_frames;
    angle=vec3_dot(muzzle,(ProjectileCurve *)&up_dir);
    vec_scale(&muzzle_height,&up_dir,angle);
    angle=vec3_dot(&aim_point,(ProjectileCurve *)&up_dir);
    vec_scale(&target_height,&up_dir,angle);
    vec_scale(&gravity_drop,&up_dir,gravity*(flight_frames*flight_frames)*0.5f);
    vec_sub_ba(&height_error, &muzzle_height, &target_height);
    vec_add_ba(&height_error, &height_error, &gravity_drop);
    vec_scale(&height_error,&height_error,-1.0f);
    vec_scale(&vertical_velocity,&height_error,inv_flight_frames);
    vec_add_ab(out_velocity, out_velocity, &vertical_velocity);
}
/* localdecomp:end func_L01_0036FA50 */

/* localdecomp:start func_L01_0036FF90 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ s32 cooldown;
    /* 0x04 */ f32 mark_angle;
} DiscGunVars;
extern struct Hero hero_0036FF90;
extern struct Pad *hero_pad_0036FF90;
extern struct WeaponRow weapon_table_l01_0036FF90[];
extern u8 item_weapon_rows_0036FF90[];
extern u8 D_L01_001DAFF0_0036FF90;
extern s32 game_mode_current_0036FF90;
extern vu0_v4 disc_blade_muzzle_offset[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DD940, 8");
extern vu0_v4 disc_blade_barrel_offset_a[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DD950, 8");
extern vu0_v4 disc_blade_barrel_offset_b __attribute__((section(".sdata")));
extern s32 disc_blade_barrel_toggle;
__asm__(".extern D_L01_001DD970, 4");
extern vu0_v4 camera_position_0036FF90;
extern vu0_v4 camera_matrix;
/* Update for the Disc Blade Gun. Marks the aim-assist target and, when fire is held, launches a
   disc (from level 4, alternately from two barrel points). */
void disc_blade_update(struct Moby *moby) {
    extern s32 hero_change_state(s32, s32);
    extern void vec_rotate_by_matrix(void *, void *, void *);
    extern s32 timer_tick(s32 *);
    extern void vec_set_length(void *, void *, f32);
    extern void moby_anim_blend_flags(void *, s32, s32, s32, s32);
    extern struct AnnihilatorTarget *gun_target(void *, void *, f32, f32, f32, f32, f32, s32);
    extern s32 target_mark_draw(void *, void *, s32);
    extern f32 vec_distance(void *, void *);
    extern f32 angle_add(f32, f32);
    extern void reticle_marker_add(s32, void *, s32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
    extern s32 crosshair_colour(f32, f32);
    extern s32 ammo_get(s32);
    extern void moby_anim_blend(void *, s32, s32, s32);
    extern s32 ammo_use(s32, s32);
    extern void hero_fire_anim(s32);
    extern struct DamageRecord *moby_damage_record(void *);
    extern void vec_rotate_axis(void *, void *, void *, f32);
    extern s32 moby_play_sound(s32, s32, void *);
    extern struct Moby *blade_disc_spawn(void *, void *, void *, s32, void *, s32, s32, f32);
    vu0_v4 muzzle_pos, shot_dir, point;
    DiscGunVars *vars = moby->pvar;
    struct Moby *target;
    u8 *camera;
    s32 level, single_barrel, buttons;
    f32 range, distance_fraction, angle;
    struct DamageRecord *record;
    u8 target_state;

    if (moby->state == 0) {
        vars->cooldown = 0;
        moby->state = 1;
    }
    if (hero_0036FF90.state == 1)
        hero_change_state(0x1D, 1);
    level = (weapon_table_l01_0036FF90 + item_weapon_rows_0036FF90[0x4F])->level;
    if (level == 3)
        *(s16 *)&moby->bangles = 7;
    if (level == 2)
        *(s16 *)&moby->bangles = 3;
    else if (level == 1)
        *(s16 *)&moby->bangles = level;
    vec_rotate_by_matrix(&muzzle_pos, disc_blade_muzzle_offset, moby->matrix);
    vec_add_ab(&muzzle_pos, &muzzle_pos, (vu0_v4 *)&moby->position);
    timer_tick(&vars->cooldown);
    shot_dir = *(vu0_v4 *)&hero_0036FF90.body_moby->matrix[0];
    vec_set_length(&shot_dir, &shot_dir, 0.3499999940395355f);
    if (moby->prev_seq == moby->cur_seq && (moby->anim_flags & 2))
        moby_anim_blend_flags(moby, 1, 0, 2, 0);
    range = 20.0f;
    if (level >= 3)
        range = 35.0f;
    if (D_L01_001DAFF0_0036FF90)
        target = gun_target(&muzzle_pos, &shot_dir, 0.3490658402442932f, 0.1745329201221466f, 50.0f, 0.7853981852531433f, 0.7853981852531433f, 0);
    else
        target = gun_target(&muzzle_pos, &shot_dir, 0.5323254466056824f, 0.5323254466056824f, range, 0.7853981852531433f, 0.7853981852531433f, 0);
    if (target) {
        target_mark_draw(&point, target, 0);
        if (hero_0036FF90.look_cam_mode == 0) {
            distance_fraction = vec_distance(&camera_position_0036FF90, &point) / 150.0f;
            angle = angle_add(vars->mark_angle, 0.03490658476948738f);
            distance_fraction = distance_fraction * 0.6499999761581421f;
            vars->mark_angle = angle;
            reticle_marker_add(0, moby, 0xFF0FFF0F, &point, 0x26, -1, 4,
                              fabs_asm(0.8999999761581421f - distance_fraction), -angle, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        }
    }
    if (hero_0036FF90.state == 0x1D || hero_0036FF90.look_cam_mode) {
        s32 reticle_color;
        target = 0;
        reticle_color = crosshair_colour(0.9800000190734863f, 150.0f);
        if (0.9800000190734863f < hero_0036FF90.look_cam_weight)
            target = hero_0036FF90.look_cam_target;
        reticle_marker_add(0, moby, reticle_color, 0, 0x5A, -1, 4,
                          0.800000011920929f, 3.1415927410125732f, 90.0f, 0.5f, 0.5f, 80.0f, 40.0f);
    } else {
        hero_0036FF90.crosshair_phase = 0;
        hero_0036FF90.crosshair_alpha = 0;
    }
    if (game_mode_current_0036FF90)
        goto release;
    if (hero_0036FF90.no_firing)
        goto release;
    if (vars->cooldown != 0)
        goto release;
    if (moby->prev_seq >= 2)
        goto release;
    buttons = hero_pad_0036FF90->held;
    if (!(buttons & hero_0036FF90.item_slots[0].fire_button)) {
        if (!(buttons & 8))
            goto release;
        if (hero_0036FF90.state != 0x1D)
            goto release;
    }
    if (hero_0036FF90.item_slots[0].ticks < 0x13)
        goto release;
    if (!ammo_get(-1))
        goto release;
    if (moby->cur_seq == 0)
        moby_anim_blend(moby, 1, 0, 3);
    moby_anim_blend(moby, 2, 0, 0);
    ammo_use(-1, 1);
    hero_fire_anim(-1);
        if (target) {
        record = moby_damage_record(target);
        if (((target_state = target->state) != 0xFE && target_state != 0xFD) || (record && record->health >= 0.0f) || target->in_view != 0 || hero_0036FF90.gun_points_up == 0) {
            vec_sub_ab(&shot_dir, &target->position, &muzzle_pos);
        }
    }
    single_barrel = level < 4;
    if (!single_barrel) {
        if (hero_0036FF90.state == 0x1D || hero_0036FF90.look_cam_mode)
            shot_dir = camera_matrix;
        vec_set_length(&shot_dir, &shot_dir, 0.699999988079071f);
    } else {
        if (hero_0036FF90.state != 0x1D && hero_0036FF90.look_cam_mode == 0) {
            if (target)
                vec_rotate_axis(&shot_dir, &shot_dir, &hero_0036FF90.body_moby->matrix[1], -1.0559241771697998f);
            else
                vec_rotate_axis(&shot_dir, &shot_dir, &hero_0036FF90.body_moby->matrix[1], -0.39269909262657166f);
        } else {
            shot_dir = camera_matrix;
        }
        vec_set_length(&shot_dir, &shot_dir, 0.3499999940395355f);
    }
    if (!single_barrel) {
        if (disc_blade_barrel_toggle) {
            vec_rotate_by_matrix(&point, disc_blade_barrel_offset_a, moby->matrix);
            vec_add_ab(&point, &point, (vu0_v4 *)&moby->position);
            moby_play_sound(1, 0, moby);
            blade_disc_spawn(moby, &point, &shot_dir, 0x10000, target, 0, 0, (weapon_table_l01_0036FF90 + item_weapon_rows_0036FF90[0x4F])->damage);
            disc_blade_barrel_toggle = 0;
        } else {
            vec_rotate_by_matrix(&point, &disc_blade_barrel_offset_b, moby->matrix);
            vec_add_ab(&point, &point, (vu0_v4 *)&moby->position);
            moby_play_sound(1, 0, moby);
            blade_disc_spawn(moby, &point, &shot_dir, 0x10000, target, 0, 0, (weapon_table_l01_0036FF90 + item_weapon_rows_0036FF90[0x4F])->damage);
            disc_blade_barrel_toggle = 1;
        }
    } else {
        moby_play_sound(1, 0, moby);
        blade_disc_spawn(moby, &muzzle_pos, &shot_dir, 0x10000, target, 0, 0, (weapon_table_l01_0036FF90 + item_weapon_rows_0036FF90[0x4F])->damage);
    }
    vars->cooldown = 0x19;
    return;
release:
    if ((hero_pad_0036FF90->pressed & hero_0036FF90.item_slots[0].fire_button) && !ammo_get(-1))
        moby_play_sound(2, 0, moby);
}
/* localdecomp:end func_L01_0036FF90 */

/* localdecomp:start func_L01_003706F0 */
extern u8 disc_blade_weapon_row_index[];
extern struct WeaponRow weapon_table_l01_003706F0[];
extern s32 disc_blade_high_level_disc_count;
__asm__(".extern D_L01_001DD9A0, 4");
extern struct Hero hero_003706F0;
extern struct CameraForward camera_forward_003706F0;
extern u8 hero_position[];
/* Spawns a Disc Blade disc at `position` moving at `direction`, with its damage, target and
   level stored in its pvars. Returns the disc, or 0 if no moby slot was free. */
struct Moby *blade_disc_spawn(void *owner, vu0_q *position, vu0_q *direction, f32 damage, s32 damage_flags, s32 target, s16 split_count, s32 skip_moby) {
    extern struct Moby *moby_spawn(s32, s32);
    extern f32 rand_angle(void);
    extern s32 rand_below(s32);
    extern void vec_set_length(void *, void *, f32);
    extern void vec3_cross(void *, void *, void *);
    extern void vec_rotate_axis(void *, void *, void *, f32);
    extern void gravity_up(void *, void *);
    extern f32 vec3_dot(void *, void *);
    extern void vec_scale(void *, void *, f32);
    extern f32 vec_length(void *);
    extern void aim_bend_to_point(void *, void *, f32, f32, f32);
    extern s32 projectile_curve_acquire(void *, s32, f32, f32, f32);
    vu0_q up_dir, up_part;
    struct Moby *disc = moby_spawn(0x1867, 0x300);
    if (disc) {
        struct BladeDiscVars *vars;
        vu0_q *flat_velocity;
        disc->update_dist = disc->draw_dist = 0xFF;
        disc->scale = 0.019f;
        vars = disc->pvar;
        { struct WeaponRow *row = &weapon_table_l01_003706F0[disc_blade_weapon_row_index[0]]; vars->level = row->level; }
        disc->state = 0;
        disc->mode_flags |= 0x100;
        *(vu0_q *)&disc->position = *position;
        *(vu0_q *)&vars->unk_00 = *direction;
        vars->damage_flags = damage_flags;
        vars->owner = owner;
        vars->angle = rand_angle();
        vars->unk_188 = rand_below(2);
        vars->damage = damage;
        vars->target = target;
        vars->skip_moby = skip_moby;
        vars->split_count = split_count;
        vars->unk_2D0 = -1;
        vars->unk_2A0 = 0.5f;
        vars->unk_2B0 = -0.5f;
        vars->unk_170 = 0;
        vars->unk_2A4 = 0;
        vars->unk_2A8 = 0;
        vars->unk_2AC = 1.0f;
        vars->unk_2B4 = 0;
        vars->unk_2B8 = 0;
        vars->unk_2BC = 1.0f;
        vars->unk_2C4 = 0;
        if (vars->level >= 4) disc_blade_high_level_disc_count++;
        if (hero_003706F0.state == 29 || hero_003706F0.look_cam_mode) {
            *(struct CameraForward *)disc->matrix = camera_forward_003706F0;
        } else {
            disc->matrix[0] = vars->unk_00;
            vec_set_length(disc->matrix, disc->matrix, 1.0f);
            vec3_cross(&disc->matrix[2], &hero_003706F0.body_moby->matrix[1], disc->matrix);
            vec3_cross(&disc->matrix[1], disc->matrix, &disc->matrix[2]);
            vec_rotate_axis(&disc->matrix[1], &disc->matrix[1], vars, DEG_TO_RAD(90.0f));
            vec_rotate_axis(&disc->matrix[2], &disc->matrix[2], vars, DEG_TO_RAD(90.0f));
        }
        flat_velocity = (vu0_q *)vars->flat_velocity;
        *flat_velocity = *(vu0_q *)&vars->unk_00;
        if (level_custom_gravity || hero_003706F0.gravity_boots_on) {
            gravity_up(hero_position, &up_dir);
            { f32 scale = vec3_dot(vars, &up_dir); vec_scale(&up_part, &up_dir, scale); }
            __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvsub.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0" : "=m"(*flat_velocity) : "m"(*(vu0_q *)&vars->unk_00), "m"(up_part) : "memory");
        } else {
            vars->unk_18 = 0;
            vec_set_length(flat_velocity, flat_velocity, 1.0f);
        }
        if (hero_003706F0.look_cam_mode) {
            aim_bend_to_point(flat_velocity, position, vec_length(flat_velocity), 30.0f, DEG_TO_RAD(80.0f));
            aim_bend_to_point(vars, position, vec_length(vars), 30.0f, DEG_TO_RAD(80.0f));
        }
        vars->curve = projectile_curve_acquire(disc, 0, 1.0f, 1.0f, 1.0f);
    }
    return disc;
}
/* localdecomp:end func_L01_003706F0 */

/* localdecomp:start func_L01_00370A48 */
#include "vu0.h"
extern struct Hero hero_00370A48;
extern struct CollResult coll_result_00370A48;
extern struct WeaponRow weapon_table_l01_00370A48[];
__asm__(".extern D_L01_001DFB40, 4");
__asm__(".extern D_L01_001DD9A0, 4");
extern s32 frame_counter;
extern s32 frame_counter_00370A48;
extern void vec_set_length(void *dst, void *src, f32 s);
extern f32 vec_length(void *);
extern s32 hero_ground_carry_check(void);
extern void vec_copy_unless_flag(void *a, void *b);
extern void gravity_up(void *a, void *b);
extern f32 vec3_dot(void *a, void *b);
void disc_blade_glance_sparks(struct Moby *self, vu0_v4 *source);
void disc_blade_smoke_trail(struct Moby *p, vu0_v4 *from_ptr, vu0_v4 *to_ptr);

typedef struct {
    vu0_v4 velocity;
    vu0_v4 flat_velocity;
    u8 trail[0x170 - 0x20];
    s32 age;
    s32 owner;
    f32 damage;
    s32 damage_flags;
    u8 pad180[4];
    u8 *target;
    s16 spin_reversed;
    s16 split_count;
    u8 pad18C[0x2C0 - 0x18C];
    s32 trail_count;
    s32 trail_newest;
    f32 trail_share;
    u8 pad2CC[4];
    s32 sound_slot;
    s32 level;
    s32 curve_slot;
    u8 *skip_moby;
} DiscFlightVars;

/* Update for a flying Disc Blade disc: spins it, homes on its target, falls, reflects off walls,
   and hits or (at higher levels) passes through and splits. In its second state it bursts
   according to its level and removes itself. */
void blade_disc_update(struct Moby *disc) {
    extern void *blade_disc_spawn_00370A48(void *, void *, void *, s32, void *, s32, s32, f32);
    extern void mat4_from_mat3(void *, void *);
    extern void matrix_to_angles(void *, void *);
    extern void update_moby_transform_history(void *, s32);
    extern struct DamageRecord *moby_damage_record(void *);
    extern s32 sound_slot_active_for_moby(u8 *, s32);
    extern s32 moby_play_sound(s32, s32, void *);
    extern void projectile_curve_update(s32, void *, s32);
    extern void target_mark_draw(void *, void *, s32);
    extern void projectile_gravity(void *, void *, f32);
    extern f32 vec_distance_squared(void *, void *);
    extern void moby_set_state(void *, s32, s32);
    extern void ReleaseDeadOrExpiredSlots(s32);
    extern s32 coll_line(void *, void *, s32, void *, s32);
    extern s32 moby_is_class_500_to_540(void *);
    extern void vec_reflect(void *, void *, void *);
    extern s32 ball_damage(void *, s32, f32, void *, void *);
    extern s32 target_claimed_free(s32, void *);
    extern void target_claim(s32, void *, s32);
    extern s32 rand_below(s32);
    extern void vec3_cross(void *, void *, void *);
    extern void damage_info_fill(void *, void *, s32, f32, void *);
    extern s32 sphere_frustum_classify(void *, f32);
    extern void draw_callback_add(void *, void *);
    extern void disc_blade_sprites_draw_00370A48(void);
    extern void disc_blade_ribbon_draw_00370A48(void);
    extern void clear_moby_transform_history(void *);
    extern struct Moby *explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                                  s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                                  s32, s32, s32, s32, s32);
    extern void target_claims_release(s32);
    extern void sound_stop(s32);
    extern void projectile_curve_release(s32);
    extern void moby_remove(void *);
    vu0_v4 old_pos;
    vu0_v4 spin_quat;
    struct {
        vu0_v4 b, c, d, e;
    } L;
    vu0_v4 point;
    vu0_v4 work_vec;
    DiscFlightVars *vars = *(DiscFlightVars **)&disc->pvar;
    struct DamageRecord *r;
    struct SoundSlot *sound_slot;
    s32 n;
    s32 count;
    s32 i;
    s32 j;
    s32 split_odds;
    f32 spin_rate;
    f32 speed;
    f32 new_speed;
    f32 old_speed;
    f32 f;

    if (vars->target == vars->skip_moby) {
        vars->target = 0;
    }
    vec_rotate_axis(&disc->matrix[0], &disc->matrix[0], &disc->matrix[2], 1.0471976f);
    vec_rotate_axis(&disc->matrix[1], &disc->matrix[1], &disc->matrix[2], 1.0471976f);
    if (vars->level > 0) {
        if (disc->scale <= 0.035f) {
            disc->scale = disc->scale + 0.001f;
        }
    } else {
        if (disc->scale <= 0.0225f) {
            disc->scale = disc->scale + 0.001f;
        }
    }
    spin_rate = 2.0f;
    if (vars->spin_reversed != 0) {
        spin_rate = -2.0f;
    }
    quaternion_from_axis_angle(&spin_quat, &vars->flat_velocity, spin_rate * 0.017453292f);
    quat_rotate_vec(&disc->matrix[0], &disc->matrix[0], &spin_quat);
    quat_rotate_vec(&disc->matrix[1], &disc->matrix[1], &spin_quat);
    quat_rotate_vec(&disc->matrix[2], &disc->matrix[2], &spin_quat);
    /* State 0 is flying, state 1 is the burst. */
    switch (disc->state) {
    case 0: {
        mat4_from_mat3(&L.b, &disc->matrix[0]);
        matrix_to_angles(&L.b, &disc->rotation);
        update_moby_transform_history(vars->trail, 0);
        if (vars->target != 0) {
            struct DamageRecord *info = moby_damage_record(vars->target);
            struct BladeDiscTgt *tgt = vars->target;
            if (tgt == 0 || tgt->unk_20 == 0xFE || tgt->unk_20 == 0xFD) {
                vars->target = 0;
            } else if ((u8 *)tgt->unk_24 == 0 || ((struct MobyClass *)tgt->unk_24)->kind != 5 ||
                ((u64)tgt->unk_30 & ((unsigned long)0x8010 << 29)) != ((unsigned long)0x8000 << 29)) {
                vars->target = 0;
            } else if (info == 0 || *(f32 *)info <= 0.0f) {
                vars->target = 0;
            }
        }
        if (sound_slot_active_for_moby(disc, vars->sound_slot) == 0) {
            vars->sound_slot = moby_play_sound(0, 4, disc);
        }
        old_pos = disc->position;
        projectile_curve_update(vars->curve_slot, vars, 0);
        vec_add_ab(&disc->position, vars, &disc->position);
        if (hero_ground_carry_check() != 0) {
            vec_copy_unless_flag(&disc->position, &disc->position);
        }
        if (vars->target != 0) {
            target_mark_draw(&point, vars->target, 0);
            vec_sub_ab(&work_vec, &point, &disc->position);
            vec_set_length(&work_vec, &work_vec, 0.1f);
            vec_add_ab(vars, &work_vec, vars);
            vec_set_length(vars, vars, 0.35f);
        }
        if (vars->target == 0 && vars->level < 4 && hero_00370A48.state != 0x1D &&
            hero_00370A48.look_cam_mode == 0 && vars->age < 0x20) {
            projectile_gravity(&disc->position, vars, 0.0064000003f);
        }
        if (disc->position.x < 2.0f || 1021.0f < disc->position.x || disc->position.y < 2.0f ||
            1021.0f < disc->position.y || disc->position.z < 2.0f || 1021.0f < disc->position.z ||
            6561.0f < vec_distance_squared(hero_position, &disc->position)) {
            moby_set_state(disc, 1, -1);
        }
        if (vars->split_count >= 4 && vars->level < 5) {
            if ((frame_counter & 0xF) != (((s32)disc >> 8) & 0xF)) {
                goto count;
            }
        } else {
            if (disc_blade_high_level_disc_count < 15) {
                goto count;
            }
            if ((frame_counter_00370A48 & 0xF) != (((s32)disc >> 8) & 0xF)) {
                goto count;
            }
        }
        if (2500.0f < vec_distance_squared(hero_position, &disc->position)) {
            moby_set_state(disc, 1, -1);
        }
    count:
        vars->age = vars->age + 1;
        ReleaseDeadOrExpiredSlots(vars->owner);
        if (coll_line(&old_pos, &disc->position, 0, vars->skip_moby, 0) != 0) {
            point = *(vu0_v4 *)&*(vu0_q *)&coll_result_00370A48.pos;
            if (vars->level < 2 && (u8 *)coll_result_00370A48.moby != 0 && (u8 *)coll_result_00370A48.moby != ((u8 *)vars->owner) &&
                (u8 *)coll_result_00370A48.moby != (u8 *)hero_00370A48.body_moby &&
                (((u8 *)coll_result_00370A48.moby != 0 && ((struct Moby *)coll_result_00370A48.moby)->pclass != 0 && (*(u8 **)&((struct Moby *)coll_result_00370A48.moby)->pclass)[0x46] == 5) ||
                 moby_is_class_500_to_540((u8 *)coll_result_00370A48.moby) != 0)) {
                disc->position = *(vu0_v4 *)&*(vu0_q *)&coll_result_00370A48.pos;
                disc->state = 1;
            } else {
                if (vars->level == 0) {
                    moby_play_sound(1, 0, disc);
                    vec_reflect(vars, vars, &coll_result_00370A48.normal);
                } else if (vars->level == 1) {
                    moby_play_sound(1, 0, disc);
                    vec_reflect(vars, vars, &coll_result_00370A48.normal);
                    speed = vec_length(vars);
                    n = ball_damage(&disc->position, 1, 10.0f, (u8 *)hero_00370A48.body_moby, 0);
                    for (i = 0; i < n; i++) {
                        struct Moby *t = ball_touched_mobys[i];
                        struct DamageRecord *r = moby_damage_record(t);
                        if (t != (u8 *)hero_00370A48.body_moby && t != 0 && t->state != 0xFE && t->state != 0xFD &&
                            (u8 *)t->pclass != 0 && t->pclass->kind == 5 &&
                            (t->mode_flags & 0x1000) && r != 0 && 0.0f < *(f32 *)r &&
                            !(t->mode_flags & 2)) {
                            vu0_v4 d110;
                            target_mark_draw(&work_vec, t, 0);
                            vec_sub_ab(&d110, &work_vec, &disc->position);
                            vec_set_length(vars, &d110, speed);
                            break;
                        }
                    }
                } else if (vars->level >= 2) {
                    struct CollResult *h = &coll_result_00370A48;
                    if ((u8 *)h->moby == 0 || ((struct Moby *)h->moby)->pclass == 0 || (*(u8 **)&((struct Moby *)(u8 *)h->moby)->pclass)[0x46] != 5) {
                        moby_play_sound(1, 0, disc);
                        vec_reflect(vars, vars, &h->normal);
                    } else {
                        r = moby_damage_record((u8 *)h->moby);
                        if (r != 0) {
                            if (r->hit_sound == 0) {
                                moby_play_sound(3, 0, disc);
                            } else if (r->hit_sound == 1) {
                                moby_play_sound(2, 0, disc);
                            }
                        } else {
                            moby_play_sound(1, 0, disc);
                        }
                    }
                    vars->skip_moby = (u8 *)coll_result_00370A48.moby;
                    if (vars->level >= 4 && disc_blade_high_level_disc_count < 15) {
                        work_vec = vars->velocity;
                        new_speed = vec_length(vars);
                        work_vec.x = work_vec.x + rand_range(0.1f, 0.2f);
                        work_vec.y = work_vec.y + rand_range(0.1f, 0.2f);
                        work_vec.z = work_vec.z + rand_range(0.1f, 0.2f);
                        vec_set_length(&work_vec, &work_vec, new_speed);
                        vars->split_count = vars->split_count + 1;
                        split_odds = 1 << ((vars->split_count - 1) >> 1);
                        if (rand_below(split_odds) == 0) {
                            blade_disc_spawn_00370A48((void *)vars->owner, &disc->position, &work_vec, 0x10000, 0, vars->split_count,
                                              (s32)(u8 *)coll_result_00370A48.moby, (weapon_table_l01_00370A48 + disc_blade_weapon_row_index[0])->damage);
                        }
                        if (rand_below(split_odds) != 0) {
                            moby_set_state(disc, 1, -1);
                        }
                    }
                    old_speed = vec_length(vars);
                    count = ball_damage(&disc->position, 1, 10.0f, (u8 *)hero_00370A48.body_moby, 0);
                    for (j = 0; j < count; j++) {
                        struct Moby *t = ball_touched_mobys[j];
                        struct DamageRecord *r = moby_damage_record(t);
                        if (t != (u8 *)hero_00370A48.body_moby && t != 0 && t->state != 0xFE && t->state != 0xFD &&
                            (u8 *)t->pclass != 0 && t->pclass->kind == 5 &&
                            (t->mode_flags & 0x1000) &&
                            target_claimed_free(vars->owner, t) != 0 && r != 0 && 0.0f < *(f32 *)r &&
                            !(t->mode_flags & 2)) {
                            vu0_v4 d110;
                            target_claim(vars->owner, t, 500);
                            target_mark_draw(&work_vec, t, 0);
                            vec_sub_ab(&d110, &work_vec, &disc->position);
                            vec_set_length(vars, &d110, old_speed);
                            vars->target = 0;
                            break;
                        }
                    }
                }
                work_vec = *(vu0_v4 *)&*(vu0_q *)&coll_result_00370A48.pos;
                disc_blade_glance_sparks(disc, &work_vec);
                disc->matrix[0] = vars->velocity;
                vec_set_length(&disc->matrix[0], &disc->matrix[0], 1.0f);
                vec3_cross(&disc->matrix[2], &hero_00370A48.body_moby->matrix[1], &disc->matrix[0]);
                vec3_cross(&disc->matrix[1], &disc->matrix[0], &disc->matrix[2]);
                *(vu0_q *)&vars->flat_velocity = *(vu0_q *)&vars->velocity;
                if (level_custom_gravity != 0 || hero_00370A48.gravity_boots_on != 0) {
                    vu0_v4 d110;
                    vu0_v4 d120;
                    gravity_up(&hero_00370A48.pos, &d110);
                    f = vec3_dot(vars, &d110);
                    vec_scale(&d120, &d110, f);
                    vec_sub_ab(&vars->flat_velocity, vars, &d120);
                } else {
                    vars->flat_velocity.z = 0.0f;
                    vec_set_length(&vars->flat_velocity, &vars->flat_velocity, 1.0f);
                }
            }
            if (vars->level >= 2) {
                {
                DiscDamageRecord probe;
                work_vec = vars->velocity;
                vec_scale(&work_vec, &work_vec, 3.0f);
                work_vec.w = 5627.9248f;
                damage_info_fill(&probe, disc, vars->damage_flags, vars->damage, &work_vec);
                probe.unk_18 = 0;
                probe.unk_19 = 1;
                probe.unk_1A = *(u16 *)&disc->oclass;
                ball_damage(&disc->position, 0, 1.0f, disc, &probe);
                }
            } else {
                DiscDamageRecord probe;
                work_vec = vars->velocity;
                vec_scale(&work_vec, &work_vec, 3.0f);
                work_vec.w = 5627.9248f;
                damage_info_fill(&probe, disc, vars->damage_flags, vars->damage, &work_vec);
                probe.unk_18 = 0;
                probe.unk_19 = 1;
                probe.unk_1A = *(u16 *)&disc->oclass;
                if (coll_line(&old_pos, &disc->position, 2, vars->skip_moby, 0) != 0) {
                    vec_reflect(vars, vars, &coll_result_00370A48.normal);
                } else if (ball_damage(&disc->position, 0, 1.0f, disc, &probe) != 0) {
                    disc->state = 1;
                }
            }
        }
        if (vars->level >= 3) {
            if (vars->age >= 334) {
                disc->state = 1;
            }
        } else {
            if (vars->age >= 168) {
                disc->state = 1;
            }
        }
        break;
    }
    case 1: {
        clear_moby_transform_history(vars->trail);
        if (vars->level >= 4) {
            disc_blade_high_level_disc_count = disc_blade_high_level_disc_count - 1;
            explosion_spawn(&disc->position, 0, 1, 1, 1, 10, 0, 0, 0.5f, 0.0f,
                              (weapon_table_l01_00370A48 + disc_blade_weapon_row_index[0])->damage * 0.5f, 4.0f, 0, 0, 0, 0, 0, 0,
                              0x10000, 0, 0x384EFF, 0x33FF, 0x404FFF, 0x20FF, 0x8FFF, 0x30FF, 0x7F60A0FF,
                              0x280000FF, 0x30FF, 0);
        } else if (vars->level == 3) {
            explosion_spawn(&disc->position, 1, 25, 20, 20, 20, 45, 0, 0.5f, 0.0f,
                              (weapon_table_l01_00370A48 + disc_blade_weapon_row_index[0])->damage * 0.5f, 4.0f, 1, 1, 0, 0, 1, 0,
                              0x10000, 0, 0xF78E38, 0xF76300, 0xFF7F40, 0xFF2000, 0xFF8F00, 0xFF6430,
                              0x7FFFA060, 0x28FF0000, 0xFF6430, 0);
        } else if (vars->level == 2) {
            explosion_spawn(&disc->position, 0, 1, 1, 1, 20, 0, 1, 0.3f, 0.0f, 0.0f, 0.0f, 0, 1, 0, 0, 0, 0,
                              0x10000, 0, 0xF78E38, 0xF76300, 0xFF7F40, 0xFF2000, 0xFF8F00, 0xFF6430,
                              0x7FFFA060, 0x28FF0000, 0xFF6430, 0);
        } else {
            explosion_spawn(&disc->position, 0, 1, 1, 1, 20, 0, 1, 0.3f, 0.0f, 1.0f, 0.75f, 0, 1, 0, 0, 0, 0,
                              0x10000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF,
                              0x280000FF, 0x3064FF, 0);
        }
        moby_play_sound(4, 0, disc);
        target_claims_release(vars->owner);
        if (vars->sound_slot != -1) {
            sound_slot = (struct SoundSlot *)(sound_slots_base + vars->sound_slot * 0x80);
            if (sound_slot->owner == disc && sound_slot->state != 0) {
                sound_stop(vars->sound_slot);
            }
        }
        vars->sound_slot = -1;
        projectile_curve_release(vars->curve_slot);
        moby_remove(disc);
        return;
    }
    }
    L.b = disc->position;
    L.b.w = 0.5f;
    if (sphere_frustum_classify(&L.b, 96.0f) > 0) {
        draw_callback_add(disc_blade_sprites_draw_00370A48, disc);
        L.c = disc->position;
        disc_blade_smoke_trail((u8 *)disc, &L.c, &old_pos);
    }
    if (vars->level > 0 && disc != 0 && disc->state != 0xFE && disc->state != 0xFD && !(disc->mode_flags & 2)) {
        if (vars->level < 4) {
            f = (f32)(frame_counter % 6) * 0.16666667f;
            vars->trail_share = f;
            if (f == 0.0f) {
                vars->trail_newest = (vars->trail_newest + 1) % 6;
                if (vars->trail_count < 6) {
                    vars->trail_count = vars->trail_count + 1;
                }
            }
        } else {
            f = (f32)(frame_counter_00370A48 % 4) * 0.25f;
            vars->trail_share = f;
            if (f == 0.0f) {
                vars->trail_newest = (vars->trail_newest + 1) % 4;
                if (vars->trail_count < 4) {
                    vars->trail_count = vars->trail_count + 1;
                }
            }
        }
        draw_callback_add(disc_blade_ribbon_draw_00370A48, disc);
    }
    disc->matrix[0].w = 0;
    disc->matrix[1].w = 0;
    disc->matrix[2].w = 0;
    disc->rotation.w = 0;
}
/* localdecomp:end func_L01_00370A48 */

/* localdecomp:start func_L01_00371C98 */
/* Puts a Disc Blade disc into state 1, so that its next update bursts and removes it. */
void blade_disc_end(struct Moby *disc) {
    disc->state = 1;
}
/* localdecomp:end func_L01_00371C98 */

/* localdecomp:start func_L01_00371CA8 */
#include "vu0.h"
extern vu0_v4 camera_position;
extern u8 zero_vector[8];

typedef struct {
    /* 0x000 */ u8 pad_00[0x2D4];
    /* 0x2D4 */ s32 unk_2D4;
} DiscBladeGlanceSparksVarsView;

/* Effects where a Disc Blade disc glances off something: glares below level 2, and from level 2
   (the stored level value) streaks, sparkles and bursts, recolored from level 4. */
void disc_blade_glance_sparks(struct Moby *disc, vu0_v4 *hit_pos)
{
    extern f32 rand_range(f32, f32);
    extern void vec_set_length(void *, void *, f32);
    extern s32 rand_int(s32, s32);
    extern struct Particle *particle_spawn_glare(void *, void *, s32, f32);
    extern void rand_direction(void *, f32, f32);
    extern struct Particle *particle_spawn_moving_ray(void *, void *, s32, u32, u32, s32, s32, f32, f32, f32, f32);
    extern struct Particle *particle_spawn_sparkle(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);
    extern struct Particle *particle_spawn_burst(void *, s32, f32, f32, s32, s32, s32, void *, s32, s32, s32, s32);
    vu0_v4 velocity, to_camera;
    s32 i, j;

    if (((DiscBladeGlanceSparksVarsView *)disc->pvar)->unk_2D4 < 2) {
        vec_sub_ba(&velocity, &camera_position, hit_pos);
        vec_set_length(&velocity, &velocity, rand_range(0.1f, 0.2f));
        for (i = 0; i < 15; i++) {
            velocity.x += rand_range(-0.05f, 0.05f);
            velocity.y += rand_range(-0.05f, 0.05f);
            velocity.z += rand_range(-0.05f, 0.05f);
            particle_spawn_glare(&disc->position, &velocity, (rand_int(25, 40) * 5 + 2) / 6, 0.00584f);
        }
    } else {
        u32 streak_color, sparkle_color_a, sparkle_color_b, streak_end_color;
        f32 f, zero, g;
        streak_color = 0x80804020;
        streak_end_color = 0xFF0000;
        sparkle_color_a = 0xBF804020;
        sparkle_color_b = 0xBF604020;
        if (((DiscBladeGlanceSparksVarsView *)disc->pvar)->unk_2D4 >= 4) {
            streak_color = 0x80204080;
            streak_end_color = 0xFF;
            sparkle_color_a = 0xBF2040FF;
            sparkle_color_b = 0xBF2040FF;
        }
        for (j = 0; j < 10; j++) {
            rand_direction(&velocity, 0.10000001f, 0.20000002f);
            particle_spawn_moving_ray(&disc->position, &velocity, (rand_int(15, 25) * 5 + 2) / 6, streak_color, streak_end_color, 0, 0, 0.1f, 0.25f, 0.9f, 0.5f);
        }
        vec_sub_ba(&to_camera, &camera_position, &disc->position);
        vec_set_length(&to_camera, &to_camera, 0.4f);
        f = 0.1f;
        zero = 0.0f;
        vec_add_ba(&velocity, &disc->position, &to_camera);
        g = 0.7f;
        particle_spawn_sparkle(&velocity, 14, 3.5f, f, sparkle_color_a, 2, 1, zero_vector, zero, 1);
        particle_spawn_sparkle(&velocity, 14, 2.5f, f, sparkle_color_b, 2, -1, zero_vector, zero, 1);
        particle_spawn_sparkle(&velocity, 14, 1.75f, f, 0xC0FFFFFF, 2, 1, zero_vector, zero, 1);
        particle_spawn_sparkle(&velocity, 14, 1.25f, f, 0xB0FFFFFF, 2, -1, zero_vector, zero, 1);
        particle_spawn_burst(&velocity, 17, 0.9f, g, 0x46787878, 2, 2, zero_vector, 0, 2, 6, 1);
        particle_spawn_burst(&velocity, 17, 1.7f, g, 0x46787878, 2, -1, zero_vector, 1, 2, 6, 1);
        particle_spawn_burst(&velocity, 17, 2.0f, 1.5f, 0x2D787878, 2, 1, zero_vector, 1, 2, 6, 1);
    }
}
/* localdecomp:end func_L01_00371CA8 */

LINKER_REMNANT("asm/levels", func_L01_00372120);

/* localdecomp:start func_L01_00372128 */
typedef struct {
    u8 pad_0[0x18C];
    s32 first_drawn;           /* 0x18C: set once rotation is kept */
    vu0_q places[8];     /* 0x190: the ring of kept places */
    vu0_q turns[8];      /* 0x210: each place's turn */
    vu0_q rotation;      /* 0x290: the disc's rotation at its first draw */
    u8 trail[0x2C0 - 0x2A0];   /* 0x2A0: the trail's own state */
    s32 count;                 /* 0x2C0: places kept */
    s32 newest;                /* 0x2C4: the newest place's slot */
    f32 share;                 /* 0x2C8: share of the frames to the next kept place */
    u8 pad_2CC[0x2D4 - 0x2CC];
    s32 level;                 /* 0x2D4: the gun's level, 1 = V2 */
} DiscRibbonVars;

extern void matrix_from_angles_xyz(vu0_q *out, vu0_q *angles);
extern void fx_trail(void *trail, s32 kind, vu0_q *places, vu0_q *turns,
                              s32 newest, s32 count, u32 head_colour, u32 tail_colour, f32 share,
                              s32 texture);

/*
 * The Disc Blade's ribbon trail from V2: keeps the disc's place and turn in the ring and draws it
 * with fx_trail, its colours by level.
 */
void disc_blade_ribbon_draw(struct Moby *disc) {
    DiscRibbonVars *vars = *(DiscRibbonVars **)&disc->pvar;
    u32 head_colour;
    u32 tail_colour;
    s32 texture;

    if (vars->first_drawn != 0) {
        matrix_from_angles_xyz(&vars->turns[vars->newest], &vars->rotation);
    } else {
        matrix_from_angles_xyz(&vars->turns[vars->newest], &*(vu0_q *)&disc->rotation);
        vars->rotation = *(vu0_q *)&disc->rotation;
        vars->first_drawn = 1;
    }
    (&vars->places[0])[vars->newest] = *(vu0_q *)&disc->position;
    /* V2: (0xFF, 0x80, 0x40) at 0x6F to (0xFF, 0x20, 0) */
    head_colour = 0x6F4080FF;
    tail_colour = 0x20FF;
    texture = 8;
    if (vars->level == 2) {
        /* V3: (0x40, 0x80, 0xFF) at 0x6F to (0, 0x20, 0xFF), texture 29 */
        head_colour = 0x6FFF8040;
        tail_colour = 0xFF2000;
        texture = 0x1D;
    }
    if (vars->level == 3) {
        /* V4: (0x20, 0x10, 0xFF) at 0x4F to (0, 0, 0xFF), texture 60 */
        head_colour = 0x4FFF1020;
        tail_colour = 0xFF0000;
        texture = 0x3C;
    }
    if (vars->level >= 4) {
        /* V5: (0xFF, 0x10, 0x20) at 0x4F to (0xFF, 0, 0) */
        head_colour = 0x4F2010FF;
        tail_colour = 0xFF;
        texture = 0x3C;
    }
    fx_trail(vars->trail, 2, vars->places, vars->turns, vars->newest, vars->count,
                      head_colour, tail_colour, vars->share, texture);
}
/* localdecomp:end func_L01_00372128 */

/* localdecomp:start func_L01_00372240 */
typedef struct {
    u8 pad_0[0x180];
    f32 phase;                 /* 0x180: the turning phase of the sprites' rolls */
    u8 pad_184[0x2D4 - 0x184];
    s32 level;                 /* 0x2D4: the gun's level, 1 = V2 */
} DiscSpritesVars;

extern s32 disc_blade_sprite_texture;
__asm__(".extern D_L01_001DD9A8, 4");
extern f32 disc_blade_sprite_roll_degrees;
__asm__(".extern D_L01_001DD9BC, 4");
extern f32 disc_blade_sprite_core_size;
__asm__(".extern D_L01_001DD9C0, 4");
extern f32 disc_blade_sprite_glow_size;
__asm__(".extern D_L01_001DD9C4, 4");

extern f32 angle_add(f32 a, f32 b);
extern void fx_billboard(void *v, s32 id, u32 col, s32 e, f32 a, f32 b, f32 c);

/*
 * The Disc Blade's disc draws, to V4, added billboards of textures 57, 49 and 47 on it, rolled by
 * a turning phase.
 */
void disc_blade_sprites_draw(struct Moby *disc) {
    DiscSpritesVars *vars = disc->pvar;
    u32 colour_a = 0x207F7F7F;  /* grey 0x7F at 0x20 */
    u32 colour_b = 0x10007FFF;  /* (0xFF, 0x7F, 0) at 0x10 */
    f32 phase;

    phase = angle_add(vars->phase, disc_blade_sprite_roll_degrees * DEG_TO_RAD(1.0f));
    vars->phase = phase;
    if ((u32)(vars->level - 2) < 2) {
        colour_a = 0x20FF2020;  /* V3-V4 (0x20, 0x20, 0xFF) */
        colour_b = 0x10FF7F00;  /* V3-V4 (0, 0x7F, 0xFF) */
    }
    if (vars->level < 4) {
        fx_billboard((u8 *)&disc->position, disc_blade_sprite_texture, colour_a, 1, disc_blade_sprite_glow_size, 0.0799999982118f,
                      angle_add(-vars->phase * 1.5f, 0.0f));
        fx_billboard((u8 *)&disc->position, disc_blade_sprite_texture, colour_a, 1, disc_blade_sprite_glow_size, 0.0799999982118f,
                      vars->phase * 0.5f);
        fx_billboard((u8 *)&disc->position, disc_blade_sprite_texture, colour_a, 1, disc_blade_sprite_glow_size, 0.0799999982118f,
                      angle_add(vars->phase * 2.5f, 0.0f));
        fx_billboard((u8 *)&disc->position, 0x31, colour_b, 1, 0.36000001430511475f, 0.0799999982118f,
                      vars->phase * 0.5f);
        fx_billboard((u8 *)&disc->position, 0x31, colour_b, 1, 0.36000001430511475f, 0.0799999982118f,
                      vars->phase * -0.5f);
        fx_billboard((u8 *)&disc->position, 0x2F, 0x507F7F7F, 1, disc_blade_sprite_core_size, 0.0799999982118f,
                      rand_angle());
    }
}
/* localdecomp:end func_L01_00372240 */

/* localdecomp:start func_L01_00372430 */
#include "vu0.h"
extern u8 *particle_type_textures_00372430[];
extern u8 *sparkle_textures[];
extern f32 hero_gravity_down[];
/* Disc Blade smoke trail below level 4: dark smoke spaced every 0.1 units along the disc's path
   this frame, and about every other frame a fire puff thrown back from it. */
void disc_blade_smoke_trail(struct Moby *disc, vu0_v4 *new_pos, vu0_v4 *old_pos) {
    extern f32 vec_length(void *);
    extern void vec_set_length(void *, void *, f32);
    extern f32 rand_range_signed(f32, f32);
    extern f32 rand_range(f32, f32);
    extern void vec_scale(void *, void *, f32);
    extern s32 rand_int(s32, s32);
    extern u8 random_next(void);
    extern struct Particle *particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
    extern s32 rand_below(s32);
    extern void vec_jitter(void *, f32);
    extern struct Particle *particle_spawn_fire_puff(void *, void *, s32, s32, s32, s32, s32, s32, s32, f32);
    s32 roll;
    s32 color_a=0x407FFF, color_b=0x4040FF;
    vu0_v4 end=*new_pos;
    vu0_v4 start=*old_pos;
    vu0_v4 velocity, position, step, puff_velocity;
    DiscSmokeVars *vars=disc->pvar;
    f32 length=vec_length(vars);
    s32 count=length/0.1f;
    s32 i;
    position=start;
    vec_sub_ab(&step,&end,&start);
    vec_set_length(&step,&step,length/count);
    if ((u32)(vars->level-2)<2) {color_a=0xFF7F40;color_b=0xFF4040;}
    if (vars->level<4) {
        for(i=0;i<count;++i) {
            s32 life, alpha, colour;
            struct DiscBladeSmokeParticle *particle;
            roll=rand_range_signed(1.0f,3.0f);
            {f32 sp_=rand_range(0.1f,0.2f); vec_scale(&velocity,hero_gravity_down,-(sp_*0.020000001415610313f));}
            life=rand_int(3,6);
            if (random_next()&2) {alpha=64;colour=color_a;}
            else {alpha=96;colour=color_b;}
            particle=particle_spawn_ember(&position,&velocity,(life*5+2)/6,alpha,colour,roll,63000.00390625f,10000.0f,1.0f,0.0f,0.0f);
            vec_add_ab(&position,&position,&step);
            if (particle) {
                particle->texture=*particle_type_textures_00372430[23];
                particle->unk_03=alpha==64?0x48:0x44;
            }
        }
    }
    {
        s32 color_a=0x7F407FFF,color_b=0x7F80DFFF,alpha=255;
        if ((u32)(vars->level-2)<2) {color_a=0x7FFF7F40;color_b=0x7FFFDF80;alpha=0xFF0000;}
        if (vars->level<4 && rand_below(2)) {
            s32 colour;
            struct DiscBladeSmokeParticle *particle;
            vec_scale(&puff_velocity,vars,-0.04000000283122063f);
            vec_jitter(&puff_velocity,0.12000000476837158f);
            puff_velocity.z+=0.06000000238418579f;
            colour=rand_below(2)?color_a:color_b;
            particle=particle_spawn_fire_puff((u8 *)disc+0x10,&puff_velocity,colour,alpha,rand_int(8,17),0,-1,-1,0,94500.0f);
            if (particle) {
                particle->unk_2C=0.002400000113993883f;
                particle->texture=*sparkle_textures[0];
            }
        }
    }
}
/* localdecomp:end func_L01_00372430 */

/* localdecomp:start func_L01_003727B8 */
typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 unk_10[0x10];
    s32 timer;                 /* 0x20: frames to the next phase */
    s32 has_landing;           /* 0x24 */
    s32 unk_28;                   /* 0x28: 1 once the glove is ready */
} HoloGloveVars;

extern struct Hero hero;
extern u8 holo_glove_weapon_row_index[];
extern struct WeaponRow weapon_table_l01[];
extern struct ParticleTypeTextures particle_type_textures;
extern f32 D_L01_002F4D7C[];

extern void lob_velocity(void *out, void *in, s32 a, s32 b, f32 c, f32 d, f32 e, f32 f);
extern s32 timer_tick(s32 *);
extern s32 holo_shield_slots_full(void);
extern s32 ammo_use(s32, s32);
extern void moby_play_sound(s32, s32, void *);
extern void hero_fire_anim(s32);
extern void holo_shield_spawn(f32, void *, void *, void *);
extern void hero_fire_stop(void);
extern s32 throw_landing_find(f32 h, void *a, void *b, void *c, void *d, void *e, s32 f, s32 g);
extern f32 fast_atan2(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern struct Particle *particle_spawn_sprite(void *a, void *b, s32 life, s32 colour, s32 c, s32 d, s32 e, f32 g, f32 h, f32 i, s32 f);
extern void holo_glove_marker_draw(struct Moby *moby);
extern void draw_callback_add_003727B8(void *, u8 *);

/* Update for the Holo Shield Glove: previews where the shield would land, throws it when fire is
   pressed (sound 2), or plays sound 1 without ammo and sound 3 when four shields are already out
   or the landing spot is too steep. Puffs sparks at the hand. */
void holo_glove_update(struct Moby *glove)
{
    HoloGloveVars *vars = *(HoloGloveVars **)&glove->pvar;
    f32 points[20];
    f32 *throw_velocity;
    s32 can_throw;
    u8 kind;
    struct WeaponRow *row;
    s32 i;
    s32 life;
    f32 bearing;
    f32 ground_speed;

    moby_point_position((s32)glove, 0, &points[0]);
    throw_velocity = &points[4];
    ground_speed = 5.0f;
    if (hero.state == 0x1D)
        ground_speed = 8.0f;
    lob_velocity(throw_velocity, &points[0], 0, 0, 1.5f, ground_speed, 0.30000001192092896f, 0.004399999976158142f);
    if (glove->in_view)
        D_L01_002F4D7C[0] = 0.10000000149011612f;
    can_throw = 1;
    if (hero.state == 0x1D) {
        if (timer_tick(&hero.aim_fire_delay) == 0)
            can_throw = 0;
    } else {
        hero.aim_fire_delay = 0x21;
    }
    row = weapon_table_l01 + holo_glove_weapon_row_index[0];
    kind = row->level;
    if (kind == 3)
        *(s16 *)&glove->bangles = 7;
    if (kind == 2)
        *(s16 *)&glove->bangles = 3;
    else if (kind == 1)
        *(s16 *)&glove->bangles = kind;
    switch (glove->state) {
    case 0:
        glove->state = 1;
        vars->unk_28 = 1;
        vars->has_landing = 0;
    case 1:
        if ((hero_pad->pressed & hero.item_slots[0].fire_button) ||
            ((hero_pad->pressed & 8) && hero.state == 0x1D)) {
            if (hero.no_firing == 0 && can_throw) {
                if (holo_shield_slots_full() || vars->unk_28 == 0) {
                    moby_play_sound(3, 0, glove);
                } else if (ammo_use(-1, 1)) {
                    moby_play_sound(2, 0, glove);
                    hero_fire_anim(-1);
                    glove->state = 2;
                    vars->timer = 0x11;
                } else {
                    moby_play_sound(1, 0, glove);
                }
            }
        }
        break;
    case 2:
        if (timer_tick(&vars->timer)) {
            if (vec_length(throw_velocity) > 0.40000003576278687f)
                vec_set_length(throw_velocity, throw_velocity, 0.40000003576278687f);
            holo_shield_spawn(1.0f, glove, &points[0], throw_velocity);
            hero_fire_stop();
            glove->state = 3;
            vars->timer = 0x32;
        }
        break;
    case 3:
        if (timer_tick(&vars->timer))
            glove->state = 1;
        break;
    }
    if (glove->state == 3)
        return;
    if (holo_shield_slots_full())
        return;
    vars->has_landing = throw_landing_find(0.004399999976158142f, &points[0], throw_velocity, vars, vars->unk_10, 0, 0, 0);
    moby_point_position((s32)glove, 1, &points[8]);
    for (i = 3; i >= 0; i--) {
        bearing = fast_atan2(hero.pos.x - game_camera[0x50], hero.pos.y - game_camera[0x51]);
        rand_range_signed(1.0f, 2.0f);
        points[12] = points[8] + rand_range(-0.15f, 0.15f);
        points[13] = points[9] + rand_range(-0.15f, 0.15f);
        points[14] = points[10] + rand_range(-0.15f, 0.15f);
        bearing = angle_add(bearing, rand_range_signed(0.0f, -6.2831854820251465f));
        points[16] = fast_cos(bearing) * 0.015000000596046448f;
        points[17] = fast_sin(bearing) * 0.015000000596046448f;
        points[18] = 0.0f;
        life = (rand_int(10, 30) * 5 + 2) / 6;
        {
            /* BUG: the limits are the wrong way round, so this is always -2. */
            u8 *spark = particle_spawn_sprite(&points[12], &points[16], life, 0x804020, rand_int(-2, -4), 0x7F, 0,
                                         46200.0f, 16800.0f, 0.000800000037997961f, 0);
            if (spark)
                spark[2] = particle_type_textures.id[0];
        }
    }
    draw_callback_add_003727B8(holo_glove_marker_draw, (u8 *)glove);
}
/* localdecomp:end func_L01_003727B8 */

/* localdecomp:start func_L01_00372CE8 */


extern LandingMarkerColours holo_marker_steep_colours[];

/* Draw callback for the Holo Shield Glove: records whether the landing spot is level enough,
   draws the landing marker (in other colors when it is not), and layers spinning glow sprites on
   the glove. */
void holo_glove_marker_draw(struct Moby *moby) {
    u8 up_dir[16];
    LandingMarkerColours steep_colors;
    f32 glove_pos[4];
    struct HoloGloveMarkerVars *vars;

    RETURN_IF_REMOVED(moby);
    vars = moby->pvar;
    gravity_up(vars, up_dir);
    if (vec3_dot(vars->unk_10, up_dir) <= 0.9f) {
        vars->unk_28 = 0;
    } else {
        vars->unk_28 = 1;
    }
    steep_colors = holo_marker_steep_colours[0];
    if (vars->unk_24) {
        if (vars->unk_28) {
            ((void (*)(f32 s, void *a, void *b, void *c, s32 d))landing_marker_draw)(1.0f, vars, vars->unk_10, 0, 1);
        } else {
            ((void (*)(f32 s, void *a, void *b, void *c, s32 d))landing_marker_draw)(1.0f, vars, vars->unk_10, &steep_colors, 1);
        }
    }
    ((void (*)(void *a, s32 b, void *c))moby_point_position)(moby, 1, glove_pos);
    vars->sprite_spin = angle_add(vars->sprite_spin, DEG_TO_RAD(1.0f));
    if (hero_ground_carry_check()) {
        vec_copy_unless_flag(glove_pos, glove_pos);
    }
    fx_billboard(glove_pos, 57, 0x50505050, 1, 0.25f, 0.0f, angle_add(vars->sprite_spin * 2.5f, 0.0f));
    fx_billboard(glove_pos, 42, 0x307F2040, 1, 0.25f, 0.0f, angle_add(-vars->sprite_spin * 1.5f, 0.0f));
    fx_billboard(glove_pos, 44, 0x307F2040, 1, 0.25f, 0.0f, angle_add(vars->sprite_spin, 0.0f));
    fx_billboard(glove_pos, 49, 0x30FF7F00, 1, 0.18f, 0.0f, vars->sprite_spin * 0.5f);
    fx_billboard(glove_pos, 49, 0x0030FF7F, 1, 0.18f, 0.0f, vars->sprite_spin * -0.5f);
    fx_billboard(glove_pos, 47, 0x607F7F7F, 1, 0.06f, 0.0f, rand_angle());
}
/* localdecomp:end func_L01_00372CE8 */

/* localdecomp:start func_L01_00372F78 */
#include "vu0.h"
extern u8 zero_vector[] __attribute__((section(".sdata")));

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ u8 *pulse;
} ShockBlasterUpdateDamageRecord;

struct HoloPulseMoby;
void holo_pulse_draw(struct Moby *);
/* Update for the Ultrashield's pulse. Its head speeds up every frame and stops at the first
   thing it meets; from frame 15 the tail catches up, the damage fades from frame 32, and at
   frame 38 it is removed. */
void holo_pulse_update(struct Moby *pulse) {
    extern f32 rand_angle(void);
    extern struct Particle *particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
    extern void vec_set_length(void *, void *, f32);
    extern f32 vec_distance_xy(void *, void *);
    extern void damage_info_fill(void *, void *, s32, f32, void *);
    extern s32 coll_line(void *, void *, s32, void *, void *);
    extern void draw_callback_add_00372F78(void (*)(struct HoloPulseMoby *), struct Moby *);
    extern s32 moby_is_triggered(void *);
    extern void holo_pulse_hit_burst(void *, s32);
    extern void moby_set_triggered(void *, s32);
    extern void moby_remove(void *);
    extern void holo_pulse_expire_stub(void *);
    vu0_v4 previous_pos, velocity;
    u8 damage_record[0x30];
    vu0_v4 behind_head, tail_step;
    struct HoloPulseVars *vars = pulse->pvar;
    f32 damage = vars->damage;
    vu0_v4 *hit_point;
    s32 hit;
    s32 roll;
    vars->unk_38 += 1.0f;
    if (vars->unk_38 > 32.0f) damage *= 1.0f - (vars->unk_38 - 32.0f) / 6.0f;
    if (vars->unk_38 > 2.0f) previous_pos = vars->previous_pos_10;
    else previous_pos = vars->previous_pos_0;
    roll = (s32)rand_angle();
    particle_spawn_ember(&vars->previous_pos_10, zero_vector, 3, 96, 0xFF1010, roll, 210000.0f, 200.0f, 0.95f, 0.0f, 0.0f);
    if (vars->unk_38 < 15.0f) {
        vars->unk_34 += 0.50000006f;
        vec_set_length(&vars->previous_pos_10.x, &vars->unk_20.x, vars->unk_34);
        vec_set_length((f32 *)&velocity, &vars->unk_20.x, 0.08000000566244125f);
        damage_info_fill(damage_record, pulse, 0x10000, damage, &velocity);
        ((ShockBlasterUpdateDamageRecord *)damage_record)->pulse = pulse;
        ((struct FireballDamage *)damage_record)->oclass = (u16)pulse->oclass;
        vec_add_ba(&vars->previous_pos_10, vars, &vars->previous_pos_10);
        vec_set_length((f32 *)&behind_head, &vars->unk_20.x, -0.50000006f);
        vec_add_ab(&behind_head, &behind_head, &vars->previous_pos_10);
        hit = coll_line(&vars->previous_pos_10, &previous_pos, 16, (void *)pulse->parent, damage_record);
        if (hit) {
            struct CollResult *collision = &coll_result;
            if ((u8 *)collision->moby == (void *)pulse->parent) goto first_continue;
            {
                hit_point = &collision->pos;
                *(vu0_q *)&vars->previous_pos_10 = *(vu0_q *)hit_point;
                if (!moby_is_triggered(pulse)) {
                    holo_pulse_hit_burst(hit_point, 20);
                    moby_set_triggered(pulse, 1);
                }
                moby_remove(pulse);
                return;
            }
        }
    first_continue:
        draw_callback_add_00372F78(holo_pulse_draw, pulse);
    } else if (vars->unk_38 < 38.0f) {
        if (0.50000006f < vec_distance_xy(vars, &vars->previous_pos_10)) {
            vars->unk_34 += 0.50000006f;
            vec_set_length(&vars->previous_pos_10.x, &vars->unk_20.x, vars->unk_34);
            vec_set_length((f32 *)&velocity, &vars->unk_20.x, 0.08000000566244125f);
            damage_info_fill(damage_record, pulse, 0x10000, damage, &velocity);
            ((struct FireballDamage *)damage_record)->oclass = (u16)pulse->oclass;
            vec_add_ba(&vars->previous_pos_10, vars, &vars->previous_pos_10);
            vec_set_length((f32 *)&behind_head, &vars->unk_20.x, -0.50000006f);
            vec_add_ab(&behind_head, &behind_head, &vars->previous_pos_10);
            hit = coll_line(&vars->previous_pos_10, &previous_pos, 16, pulse, damage_record);
            {
                struct Moby *hit_moby;
                if (hit) {
                    struct CollResult *collision = &coll_result;
                    hit_moby = (u8 *)collision->moby;
                    if (hit_moby != (u8 *)pulse->parent && (hit_moby == 0 || hit_moby->oclass != 0x1625)) {
                        hit_point = &collision->pos;
                        *(vu0_q *)&vars->previous_pos_10 = *(vu0_q *)hit_point;
                        if (!moby_is_triggered(pulse)) {
                            holo_pulse_hit_burst(hit_point, 20);
                            moby_set_triggered(pulse, 1);
                        }
                        moby_remove(pulse);
                        return;
                    }
                }
            }
            vec_set_length((f32 *)&tail_step, &vars->unk_20.x, 1.0000001f);
            vec_add_ab(vars, vars, &tail_step);
            draw_callback_add_00372F78(holo_pulse_draw, pulse);
        }
    } else {
        holo_pulse_expire_stub(&vars->previous_pos_10);
        moby_remove(pulse);
    }
}
/* localdecomp:end func_L01_00372F78 */

/* localdecomp:start func_L01_00373368 */
typedef struct {
    vu0_v4 start;
    vu0_v4 pos_10;
    vu0_v4 target;
    u8 pad_30[0x34 - 0x30];
    f32 speed;
    f32 age;
    f32 damage;
} HoloPulseVars;
typedef struct HoloPulseMoby {
    u8 pad_0[0x10];
    vu0_v4 position;
    s8 state;
    u8 pad_21[0x30 - 0x21];
    u8 update_dist;
    u8 in_view;
    u16 draw_dist;
    u8 pad_34[0x38 - 0x34];
    long light;
    u8 pad_40[0x68 - 0x40];
    HoloPulseVars *vars;
    u8 pad_6C[0xB8 - 0x6C];
    struct HoloPulseMoby *owner;
} HoloPulseMoby;

extern struct Moby *moby_spawn(s32 class_id, s32 flags);

/*
 * Spawns the Ultrashield's pulse (class 0x1869) from shield, for damage, leaving from start toward
 * target.
 */
HoloPulseMoby *holo_pulse_spawn(struct Moby *shield, vu0_v4 *from, vu0_v4 *to, f32 damage) {
    vu0_v4 start = *from;
    vu0_v4 target = *to;
    struct Moby *pulse = moby_spawn(0x1869, 0x80);

    if (pulse != 0) {
        HoloPulseVars *vars;

        pulse->update_dist = 0xFF;
        pulse->draw_dist = 0xFF;
        pulse->in_view = 1;
        pulse->state = 0;
        pulse->parent = shield;
        vars = pulse->pvar;
        pulse->light = shield->light;
        pulse->position = vars->start;
        vars->start = start;
        vars->target = target;
        vars->damage = damage;
        vars->age = 0.0f;
        vars->speed = 0.0f;
    }
    return pulse;
}
/* localdecomp:end func_L01_00373368 */

/* localdecomp:start func_L01_00373410 */
/* Draw callback for the Ultrashield's pulse: draws its beam from a copy of the tail position. */
void holo_pulse_draw(struct Moby *pulse) {
    extern void holo_pulse_beam_draw(HoloPulseMoby *, vu0_v4 *);
    vu0_v4 tail=((HoloPulseVars *)pulse->pvar)->start;
    holo_pulse_beam_draw(pulse,&tail);
}
/* localdecomp:end func_L01_00373410 */
