#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "names/levels/single/d_l01_001d673c.h"
#include "names/levels/single/d_l01_001d6740.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "names/levels/single/d_l01_001e29e0.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "names/levels/single/d_l01_00221098.h"
#include "names/variants/levels/shared/weapons/shock_blaster_update.h"

typedef struct {
    u8 pad0[104];
    u8 *inner;
} NitroMarkerMoby;
typedef struct {
    u8 b[8];
} LandingMarkerColours;
typedef struct {
    u8 pad0[16];
    f32 pos[4];
    u8 pad32[4];
    s32 i36;
    s32 i40;
    u8 pad44[4];
    f32 sprite_spin;
} HoloMarkerVars;
typedef struct {
    u8 pad_0[0x80];
    f32 x;                     /* 0x80: position */
    f32 y;                     /* 0x84 */
    u8 pad_88[0x1210 - 0x88];
    s32 fire_button;           /* 0x1210: the button the item fires on */
    u8 pad_1214[0x25C0 - 0x1214];
    u8 *camera;                /* 0x25C0 */
    s32 state;                 /* 0x25C4: the hero's state (0x1D aiming) */
    u8 pad_25C8[0x25ED - 0x25C8];
    u8 no_firing;              /* 0x25ED: guns refuse to fire while set */
    u8 pad_25EE[0x2874 - 0x25EE];
    s16 mode;                  /* 0x2874 */
    u8 pad_2876[0x28BC - 0x2876];
    s32 aim_fire_wait;      /* 0x28BC: 40 outside state 29 */
} HoloGloveHero;

/* localdecomp:start func_L01_0036B670 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec_0036B670;
typedef struct {
    Vec_0036B670 vec;
    u8 *owner;
    s32 flags;
    u8 b18;
    u8 b19;
    u16 h1A;
    f32 f1C;
    s32 i20;
} ShockBlasterDamage;
typedef struct {
    u8 pad0[0x20];
    u8 phase;
    u8 pad21[0x7C - 0x21];
    s16 bangles;
} ShockBlasterMoby;
typedef struct {
    f32 cooldown;
    s16 sound_delay;
    s16 fire_delay;
    s16 muzzle_frames;
    s16 beam_frames;
    f32 spin_angle;
    Vec_0036B670 muzzle_pos;
    f32 muzzle_fade_step;
    f32 beam_fade_step;
    f32 swirl_angle_a;
    f32 swirl_angle_b;
    Vec_0036B670 shot_dir;
    s32 flash_frames;
    f32 flash_fade_step;
    s32 strong_shake;
    s32 rumble_slot;
    s32 charge_frames;
    s32 charged;
    s32 charge_sound_slot;
    s32 recover_frames;
} ShockBlasterVars;
typedef struct {
    u8 pad0[0xBD8];
    u8 *fBD8;
    u8 pad0BDC[0x1210 - 0xBDC];
    s32 fire_button;
    u8 pad1214[0x1220 - 0x1214];
    s32 f1220;
    u8 pad1224[0x1430 - 0x1224];
    u8 *f1430;
    u8 pad1434[0x16B0 - 0x1434];
    s32 f16B0;
    u8 pad16B4[0x16D4 - 0x16B4];
    s32 f16D4;
    s32 f16D8;
    u8 pad16DC[0x25C0 - 0x16DC];
    u8 *camera;
    s32 state;
    u8 pad25C8[4];
    s32 f25CC;
    u8 pad25D0[0x25E9 - 0x25D0];
    u8 b25E9;
    u8 pad25EA[0x25ED - 0x25EA];
    u8 no_firing;
    u8 pad25EE[0x2874 - 0x25EE];
    s16 h2874;
    u8 pad2876[0x28BC - 0x2876];
    s32 f28BC;
} ShockBlasterHero;
typedef struct { u8 pad0[0x1A0]; s32 w1A0; s32 w1A4; } ShockBlasterPad;
typedef struct { u8 p0; u8 kind; u8 p2[0x22]; s32 i24; u8 p28[0x50 - 0x28]; f32 fire_rate; u8 p54[0x6C - 0x54]; f32 f6C; u8 p70[0xF0 - 0x70]; } ShockBlasterWeaponRow;
typedef struct { u8 pad[0x1A0]; u8 *p1A0; } ShockChargeTextures;
typedef struct { u8 pad[0xD0]; u8 bD0; u8 padD1[0xDC - 0xD1]; u8 *wDC; u8 padE0[0x80 - 0x60]; } SoundSlot;
extern ShockBlasterHero hero_0036B670;
extern ShockBlasterPad *hero_pad_0036B670;
extern ShockBlasterWeaponRow weapon_table_l01_0036B670[];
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
extern Vec_0036B670 camera_forward_0036B670[];
typedef struct { u8 p0[0x20]; f32 f20; u8 p24[4]; s32 f28; s32 f2C; f32 f30; u8 p34[4]; s32 f38; } CameraShake;
extern CameraShake camera_transform_0036B670;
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
void shock_blaster_update(ShockBlasterMoby *moby) {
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
    extern u8 *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
    extern s32 ammo_use(s32, s32);
    extern void hero_fire_anim(s32);
    extern s32 rumble_start(void *, s32);
    extern f32 rand_angle(void);
    extern void rumble_stop(s32, s32);
    extern void draw_callback_add(void *, void *);
    extern void shock_blaster_shot_draw(void *);
    extern void shock_blaster_charge_warp(s32);
    extern void shock_blaster_charge_rings(u8 *);
    extern void aim_at_target(void *, void *, void *, f32);
    extern void shock_blaster_muzzle();
    extern void vec_scale(void *, void *, f32);
    extern s32 ball_damage(void *, s32, void *, s32, f32);
    extern void damage_queue(void *, void *);
    extern void func_L01_0034C9F0(void *, s32, void *);
    extern void vec_set_length(void *dst, void *src, f32 s);
    extern f32 rand_range(f32, f32);
    extern void vec_rotate_axis(void *, void *, void *, f32);
    extern void sound_stop(s32);
    extern u8 *func_L01_0036C828(u8 *, vu0_v4 *, vu0_v4 *, f32 *, f32);
    ShockBlasterDamage damage_record;
    Vec_0036B670 V30, V40, muzzle_pos;
    u8 *hit_mobys[23];
    s32 saved_word_98[23];
    Vec_0036B670 ray_forward, ray_side, ray_dir, ray_end;
    ShockBlasterVars *vars = *(ShockBlasterVars **)((u8 *)moby + 0x68);
    s32 can_fire = 0, wants_fire = 0, hit_count = 0, touched_count = 0;
    u8 *hit_moby;
    f32 pitch_angle;

    if (moby->phase == 0) {
        moby->phase = 1;
        vars->muzzle_frames = 0;
        vars->beam_frames = 0;
        vars->rumble_slot = -1;
        vars->charge_sound_slot = -1;
        vars->charge_frames = 0;
        shock_blaster_ring_timer = 0;
    }
    if (weapon_table_l01_0036B670[item_weapon_rows[0x27]].kind >= 2)
        item_flags[0x27] |= 0x20;
    if (weapon_table_l01_0036B670[item_weapon_rows[0x27]].kind >= 3)
        item_flags[0x27] |= 2;
    if (weapon_table_l01_0036B670[item_weapon_rows[0x27]].kind >= 2)
        moby->bangles = 3;
    else if (weapon_table_l01_0036B670[item_weapon_rows[0x27]].kind == 1)
        moby->bangles = 2;
    if (hero_0036B670.f1430)
        hero_0036B670.fBD8 = hero_0036B670.f1430;
    if (shock_blaster_recover_sound_pending) {
        if (timer_tick_short(&vars->sound_delay)) {
            shock_blaster_recover_sound_pending = 0;
            moby_play_sound(2, 0, moby);
        }
    }
    if (moby->phase == 6) {
        if (timer_tick(&vars->recover_frames))
            moby->phase = 1;
    }
    if (hero_0036B670.state == 1)
        hero_change_state(0x1D, 1);
    timer_tick_seconds(vars);
    if (hero_0036B670.state == 0x1D || hero_0036B670.f16B0) {
        s32 reticle_color = crosshair_colour(0.949999988079071f, 150.0f);
        reticle_marker_add(0, moby, reticle_color, 0, 0x5B, -1, 4, 1.0f, 1.5707963705062866f, 90.0f, 0.5f, 0.5f,
                          shock_blaster_reticle_width, shock_blaster_reticle_height);
    } else {
        hero_0036B670.f16D4 = 0;
        hero_0036B670.f16D8 = 0;
    }
    {
    s32 ball;
    can_fire = 1;
    if (hero_0036B670.state == 0x1D) {
        if (timer_tick(&hero_0036B670.f28BC) == 0)
            can_fire = 0;
    } else
        hero_0036B670.f28BC = 0x21;
    if (hero_0036B670.state == 0x74 || game_mode_current_36B670) {
        vars->charge_frames = 0;
        vars->charged = 0;
    }

    if (weapon_table_l01_0036B670[item_weapon_rows[0x27]].kind != 0) {
        if ((hero_pad_0036B670->w1A0 & hero_0036B670.fire_button) && ammo_get(-1) && !hero_0036B670.no_firing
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
                    u8 *p = particle_spawn_sprite(&vars->muzzle_pos, zero_vector_0036B670, life, 0x965050, rand_int(-1, -3), 0x40, 0, 0,
                                              42000.0f, 178500.0f, -0.0004000000189989805f);
                    if (p != 0)
                        p[2] = particle_type_textures_0036B670.p1A0[rand_int(0, 3)];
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
                        p[2] = particle_type_textures_0036B670.p1A0[rand_int(0, 3)];
                }
                }
            }
        } else {
            if ((hero_pad_0036B670->w1A4 & hero_0036B670.fire_button) && !ammo_get(-1))
                moby_play_sound(3, 0, moby);
            if (vars->charge_frames >= 0x42) wants_fire = 1; else wants_fire = 0;
            vars->charge_frames = 0;
            if (vars->charge_sound_slot != -1) {
                u8 *sound_slot = sound_slots_base + vars->charge_sound_slot * 128;
                if (*(ShockBlasterMoby **)(sound_slot + 0xDC) == moby && sound_slot[0xD0] != 0) {
                    sound_stop(vars->charge_sound_slot);
                }
            }
            vars->charge_sound_slot = -1;
        }
    } else {
        if ((hero_pad_0036B670->w1A0 & hero_0036B670.fire_button) || ((hero_pad_0036B670->w1A0 & 8) && hero_0036B670.state == 0x1D)) wants_fire = 1; else wants_fire = 0;
    }

    if (wants_fire && !hero_0036B670.no_firing && moby->phase == 1 && vars->cooldown == 0.0f && hero_0036B670.f1220 >= 0x13
        && can_fire && !game_mode_current_36B670 && hero_0036B670.state != 0x74) {
        if (ammo_get(-1)) {
            if (*(u8 *)(hero_0036B670.camera + 0x43) == (weapon_table_l01_0036B670 + item_weapon_rows[0x27])->i24
                || hero_0036B670.f25CC != 0 || hero_0036B670.h2874 != 0) {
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
            moby->phase = 2;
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
            if ((hero_pad_0036B670->w1A4 & hero_0036B670.fire_button) || shock_blaster_dry_fire_pending_0036B670 == 1) {
                moby_play_sound(3, 0, moby);
                shock_blaster_dry_fire_pending_0036B670 = 0;
            }
        }
        if (!(((hero_pad_0036B670->w1A0 & hero_0036B670.fire_button)
               || ((hero_pad_0036B670->w1A0 & 8) && hero_0036B670.state == 0x1D))
              && ammo_get(-1) && hero_0036B670.b25E9)) {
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
    if (moby->phase == 2 || moby->phase == 3) {
    if (timer_tick_short(&vars->fire_delay) != 0) {
    if (hero_0036B670.fBD8) {
        aim_at_target(hero_0036B670.fBD8, &vars->muzzle_pos, (u8 *)&hero_0036B670 + 0x6F0, 1.0f);
        *(Vec_0036B670 *)((u8 *)&hero_0036B670 + 0x6C0) = *(Vec_0036B670 *)((u8 *)&hero_0036B670 + 0x6F0);
    }
    /* When the fire delay runs out, phase 2 shows the shot (effects, sound, shake); a frame
       later, in phase 3, its damage is applied and the recovery phase begins. */
    if (moby->phase == 2) {
        moby->phase = 3;
        moby_point_position((s32)moby, 0, &vars->muzzle_pos);
        shock_blaster_muzzle(moby, &vars->muzzle_pos);
        vars->shot_dir = *(Vec_0036B670 *)((u8 *)&hero_0036B670 + 0x6F0);
        draw_callback_add(shock_blaster_shot_draw, moby);
        moby_play_sound(0, 0, moby);
        if (vars->strong_shake) {
            camera_transform_0036B670.f2C = 0;
            camera_transform_0036B670.f20 = 0.09f;
            camera_transform_0036B670.f28 = 0x19;
            camera_transform_0036B670.f38 = 0x19;
            camera_transform_0036B670.f30 = 0.09f;
        } else {
            camera_transform_0036B670.f2C = 0;
            camera_transform_0036B670.f20 = 0.04f;
            camera_transform_0036B670.f28 = 0x19;
            camera_transform_0036B670.f38 = 0x19;
            camera_transform_0036B670.f30 = 0.04f;
        }

    } else {
    moby->phase = 6;
    shock_blaster_recover_sound_pending = 1;
    vars->sound_delay = 0x2A;
    vars->recover_frames = 0x11;
    damage_record.flags = 0x10000;
    damage_record.i20 = 1;
    damage_record.b18 = 3;
    damage_record.b19 = 2;
    damage_record.h1A = *(u16 *)((u8 *)moby + 0xAA);
    damage_record.f1C = (weapon_table_l01_0036B670 + item_weapon_rows[0x27])->f6C;
    damage_record.owner = (u8 *)moby;
    if (vars->charged)
        damage_record.f1C = damage_record.f1C * 3.0f;
    {
    for (ball = 0; ball < 4 && (!((challenge_current_index >= 0 && challenge_current_index < 9) || level_current == 8 || level_current == 0x1C || level_current == 0x16) || ball < 1); ball++) {
        s32 touched_index;
        vec_scale(&V30, (u8 *)moby + 0xD0, (f32)(ball + 1) * -1.350000023841858f);
        vec_add_ab(&V30, &V30, (Vec_0036B670 *)((u8 *)moby + 0x10));
        vec_scale(&V40, (u8 *)moby + 0xC0, (f32)(ball + 1) * -0.17499999701976776f);
        vec_add_ab(&V30, &V30, &V40);
        touched_count = ball_damage(&V30, 1, hero_0036B670.camera, 0, (f32)ball * 0.25f + 1.5f);
        for (touched_index = 0; touched_index < touched_count; touched_index++) {
            if (ball_touched_mobys[touched_index] != hero_0036B670.camera) {
                vec_scale(&damage_record, (u8 *)moby + 0xD0, -1.75f);
                damage_record.vec.w = 5627.9248046875f;
                damage_queue(ball_touched_mobys[touched_index], &damage_record);
                if ((weapon_table_l01_0036B670 + item_weapon_rows[0x27])->kind != 0)
                    func_L01_0034C9F0(ball_touched_mobys[touched_index], 0x27, moby);
            }
        }
    }
    }
    moby_point_position((s32)moby, 0, &muzzle_pos);
    if (hero_0036B670.h2874 == 1) {
        vec_scale(&V30, (u8 *)moby + 0xD0, -1.0f);
        vec_scale(&V40, (u8 *)moby + 0xC0, -1.0f);
    } else if (hero_0036B670.f16B0 == 1) {
        V30 = camera_forward_0036B670[0];
        V40 = camera_forward_0036B670[1];
    } else {
        V30 = *(Vec_0036B670 *)((u8 *)&hero_0036B670 + 0x6C0);
        V40 = *(Vec_0036B670 *)((u8 *)&hero_0036B670 + 0x6D0);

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
        hit_moby = func_L01_0036C828((u8 *)moby, (vu0_v4 *)&muzzle_pos, (vu0_v4 *)&ray_end, (f32 *)&damage_record, pitch_angle);
        if (hit_moby) {
            /* The word at +0x98 of each moby hit is zeroed until all rays are cast, probably so
               later rays pass through it. */
            saved_word_98[hit_count] = *(s32 *)(hit_moby + 0x98);
            hit_mobys[hit_count] = hit_moby;
            *(s32 *)(hit_moby + 0x98) = 0;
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
        hit_moby = func_L01_0036C828((u8 *)moby, (vu0_v4 *)&muzzle_pos, (vu0_v4 *)&ray_end, (f32 *)&damage_record, -0.2617993950843811f);
        if (hit_moby) {
            saved_word_98[hit_count] = *(s32 *)(hit_moby + 0x98);
            hit_mobys[hit_count] = hit_moby;
            *(s32 *)(hit_moby + 0x98) = 0;
            hit_count++;
        }
    }
    }
    {
        s32 hit_index;
    for (hit_index = 0; hit_index < hit_count; hit_index++)
        *(s32 *)(hit_mobys[hit_index] + 0x98) = saved_word_98[hit_index];
    }
    {
        if ((weapon_table_l01_0036B670 + item_weapon_rows[0x27])->kind == 0)
            vars->cooldown = 1.0f / (weapon_table_l01_0036B670 + item_weapon_rows[0x27])->fire_rate;
        else
            vars->cooldown = 0.0f;
    }

    vars->charged = 0;
    if (vars->charge_sound_slot != -1) {
        u8 *sound_slot = sound_slots_base + vars->charge_sound_slot * 128;
        if (*(ShockBlasterMoby **)(sound_slot + 0xDC) == moby && sound_slot[0xD0] != 0) {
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
typedef struct { u8 pad[0x54]; s32 charged; } ShockRayVars;
typedef struct { u8 pad[0x18]; u8 *hit; u8 pad1C[4]; vu0_v4 pos; } CollisionResult;
typedef struct { u8 p0; u8 effect; u8 p2[0x6A]; f32 damage; u8 p70[0x80]; } ShockRayWeaponRow;
extern CollisionResult coll_result;
extern vu0_v4 coll_hit_point_l01;
extern u8 *hero_moby[];
extern u8 item_weapon_rows[];
extern ShockRayWeaponRow weapon_table_l01_0036C828[];
/* Casts one Shock Blaster ray from `from` to `to`, spawning its tracer, and damages the moby it
   hits, less with distance (tripled when charged). Returns the moby hit if its class type is 5
   (probably an enemy), otherwise 0. */
u8 *func_L01_0036C828(u8 *owner, vu0_v4 *from, vu0_v4 *to, f32 *damage_record, f32 angle_then_damage) {
    extern void vec_set_length(void *, void *, f32);
    extern s32 coll_line(void *, void *, s32, u8 *, s32);
    extern void shock_cannon_ray_spawn(void *, void *, void *, s32, f32);
    extern void shock_blaster_ray_spawn(void *, void *, void *, s32, f32);
    extern f32 vec_distance(void *, void *);
    extern void damage_queue(u8 *, f32 *);
    extern void func_L01_0034C9F0(u8 *, s32, u8 *);
    ShockRayVars *vars;
    vu0_v4 delta;
    f32 hit_distance;
    u8 *hit_moby;
    u8 *result;
    vars = *(ShockRayVars **)(owner + 0x68);
    vec_sub_ab(damage_record, to, from);
    vec_set_length(damage_record, damage_record, 1.5f);
    damage_record[3] = 5627.9248046875f;
    if (coll_line(from, to, 16, hero_moby[0], 0)) {
        vec_sub_ba(&delta, to, from);
        vec_set_length(&delta, &delta, 1.0f);
        vec_sub_ba(&delta, &coll_hit_point_l01, from);
        if (vars->charged) shock_cannon_ray_spawn(from, &delta, &coll_hit_point_l01, 1, angle_then_damage);
        else shock_blaster_ray_spawn(from, &delta, &coll_hit_point_l01, 1, angle_then_damage);
        /* The last argument starts as the ray's pitch, handed to the tracer, and is reused below
           for the weapon's damage. */
        if (coll_result.hit != 0) {
            angle_then_damage = ((ShockRayWeaponRow *)(item_weapon_rows[0x27] * 0xF0 + (u8 *)weapon_table_l01_0036C828))->damage;
            if (vars->charged) angle_then_damage *= 3.0f;
            hit_distance = vec_distance(&coll_result.pos, from);
            if (hit_distance < 10.0f) damage_record[7] = angle_then_damage;
            else if (hit_distance < 14.0f) damage_record[7] = angle_then_damage * 0.75f;
            else if (hit_distance < 20.0f) damage_record[7] = angle_then_damage * 0.5f;
            else damage_record[7] = angle_then_damage * 0.125f;
            damage_queue(coll_result.hit, damage_record);
            if (weapon_table_l01_0036C828[item_weapon_rows[0x27]].effect) func_L01_0034C9F0(coll_result.hit, 39, owner);
            hit_moby = coll_result.hit;
            if (hit_moby == 0) goto none;
            if (*(u8 **)(hit_moby + 0x24) == 0) goto none;
            result = hit_moby;
            if ((*(u8 **)(hit_moby + 0x24))[0x46] == 5) goto done;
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

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_0036CB08;

extern void vec_rotate_axis(void *, void *, void *, f32);
extern void vec_scale(void *, void *, f32);
extern f32 rand_range(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern u8 *particle_spawn_smoke(void *, f32, f32, f32, s32, void *, f32, u32, s32);
extern u8 *particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern void quaternion_from_axis_angle(void *, void *, f32);
extern void quat_rotate_vec(void *, void *, void *);
extern f32 rand_angle(void);
extern void dir_from_angles(void *, f32, f32, f32);
extern s32 colour_swap_channels(u32, s32);
extern s32 rand_int(s32, s32);
extern u8 *particle_spawn_fire_puff(void *, void *, s32, s32, s32, s32, s32, s32, s32, f32);

typedef struct { u8 p0[0x110]; u8 velocity[0x250]; s32 f360; u8 p364[0x6C0 - 0x364]; u8 aim_forward[0x10]; u8 aim_side[0x10]; } ShockMuzzleHero;
extern ShockMuzzleHero hero_0036CB08;
/* Muzzle effects of one Shock Blaster shot: a fan of smoke puffs and embers around the aim
   direction, two fire puffs, all carried along by the hero's velocity where that applies. */
void shock_blaster_muzzle(u8 *self, V4_0036CB08 *pos) {
    V4_0036CB08 spin_quat;
    V4_0036CB08 spray_dir;
    V4_0036CB08 tilted_aim = { 0.3f, -1.0f, 0.0f };
    V4_0036CB08 center;
    V4_0036CB08 velocity;
    V4_0036CB08 spawn_pos;
    V4_0036CB08 hero_drift;
    V4_0036CB08 offset;
    V4_0036CB08 puff_velocity;
    u8 *p;
    f32 angle;
    f32 ember_size;
    f32 puff_scale;
    s32 i;
    s32 j;
    s32 spin;
    u8 *smoke;
    u8 *smoke_data;

    tilted_aim.w = 1.0f;
    angle = 0.0f;
    center = *pos;
    vec_rotate_axis(&tilted_aim, hero_0036CB08.aim_forward, hero_0036CB08.aim_side, 0.34906584f);
    spray_dir = tilted_aim;
    qzero(&hero_drift);
    if (hero_0036CB08.f360 != 0) {
        vec_scale(&hero_drift, hero_0036CB08.velocity, 1.7f);
    }
    vec_scale(&offset, hero_0036CB08.aim_forward, 0.4f);
    vec_add_ab(&center, &center, &offset);
    for (i = 0; i < 20; i++) {
        angle = angle_add(angle, rand_range(0.0f, 0.62831855f));
        vec_scale(&velocity, &spray_dir, rand_range(0.24000001f, 0.32000002f));
        vec_add_ab(&velocity, &velocity, &hero_drift);
        spawn_pos.x = center.x + rand_range_signed(0.0f, 0.3f);
        spawn_pos.y = center.y + rand_range_signed(0.0f, 0.3f);
        spawn_pos.z = center.z + rand_range_signed(0.0f, 0.3f);
        spin = rand_range_signed(1.0f, 2.0f);
        smoke = particle_spawn_smoke(&spawn_pos, 0.0f, 1.0f, 1.01f, spin, hero_0036CB08.velocity,
                              rand_range(0.2f, 0.75f) * 210000.0f, 0x7FFFFFFF, 0);
        if (smoke != 0) {
            smoke[3] = 0x48;
            *(s16 *)(smoke + 0xA) = 50;
            smoke[9] = 0x44;
            smoke_data = smoke + 0x20;
            *(f32 *)(smoke_data + 0x1C) = 4.0f;
            *(s32 *)(smoke_data + 0x4) = 3;
            smoke_data[0xA] = 0x30;
            smoke_data[0xB] = smoke[0xA];
        }
        spawn_pos.x = center.x + rand_range_signed(0.0f, 0.6f);
        spawn_pos.y = center.y + rand_range_signed(0.0f, 0.6f);
        spawn_pos.z = center.z + rand_range_signed(0.0f, 0.6f);
        ember_size = rand_range(0.2f, 1.75f);
        vec_sub_ab(&spawn_pos, &spawn_pos, &velocity);
        particle_spawn_ember(&spawn_pos, &velocity, 5, 0x7F, 0x404040, spin, ember_size * 210000.0f, 500.0f, 0.95f, 0.0f, 0.0f);
        if (fabs_asm(angle) > 1e-5f) {
            quaternion_from_axis_angle(&spin_quat, hero_0036CB08.aim_forward, angle);
            quat_rotate_vec(&spray_dir, &tilted_aim, &spin_quat);
        }
    }
    {
        f32 speed = rand_range(8.0f, 12.0f) * 0.020000001f;
        vec_scale(&tilted_aim, hero_0036CB08.aim_forward, speed);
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
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec_0036D018;
typedef struct { Vec_0036D018 p[4]; s32 c[4]; f32 uv[8]; long t70, t78, t80, t88; } SpriteQuad;
typedef struct {
    u8 pad0[8];
    s16 count;
    s16 s0A;
    f32 angle0C;
    Vec_0036D018 pos10;
    f32 f20;
    f32 f24;
    f32 f28;
    f32 f2C;
    Vec_0036D018 v30;
    s32 i40;
    f32 f44;
    u8 pad48[0x54 - 0x48];
    s32 i54;
} ShockShotDrawVars;
typedef struct { u8 pad[0x80]; f32 x; f32 y; } ShockShotHero;
typedef struct { u8 pad[0x5C]; u8 *p5C; } ShockShotTextures;
typedef struct { u8 pad_0[0x150]; s16 width; s16 height; } ShockFlashExtent;
extern ShockShotHero hero_0036D018;
extern ShockFlashExtent screen_state_0036D018;
extern Vec_0036D018 camera_transform;
extern f32 game_camera[];
extern ShockShotTextures particle_type_textures_0036D018;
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
void shock_blaster_shot_draw(u8 *moby) {
    extern void gravity_direction(void *, void *, s32);
    extern void vec_set_length(void *, void *, f32);
    extern void fx_quad_setup(void *, s32, s32, long);
    extern void vec3_cross(void *, void *, void *);
    extern void fx_quad_draw(void *, s32, s32);
    extern f32 fast_atan2(f32, f32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern u8 *particle_spawn_sprite(void *a, void *b, s32 life, s32 colour, s32 c, s32 d, s32 e, f32 g, f32 h, f32 i, s32 f);
    extern void packet_set_gs_register(s32 code, long value);
    extern void fx_screen_rect(s32, s32, s32, s32, s32);
    SpriteQuad quad;
    Vec_0036D018 muzzle_pos, up_dir, to_camera, VC0, VD0, VE0, VF0, V100, V110, half_height, half_width, quad_center, glow_offset;
    ShockShotDrawVars *vars = *(ShockShotDrawVars **)(moby + 0x68);
    f32 a, bearing, t, fade;
    s32 i, j, col, life;
    u8 *spark;

    muzzle_pos = vars->pos10;
    gravity_direction(&muzzle_pos, &up_dir, 1);
    vec_sub_ba(&to_camera, &camera_transform, &muzzle_pos);
    vec_set_length(&to_camera, &to_camera, 1.0f);
    if (vars->count) {
        a = (f32)vars->count * vars->f20;
        fx_quad_setup(&quad, 0x1A, 1, 0x80);
        a = a * 255.0f;
        col = ((s32)a << 24) | 0x2040FF;
        quad.c[3] = col; quad.c[2] = col; quad.c[1] = col; quad.c[0] = col;
        quad.uv[0] = 0.5f; quad.uv[1] = 0.0f; quad.uv[2] = 0.5f; quad.uv[3] = 1.0f;
        quad.uv[4] = 1.0f; quad.uv[5] = 0.0f; quad.uv[6] = 1.0f; quad.uv[7] = 1.0f;
        vec_scale(&VC0, &up_dir, shock_shot_spoke_length);
        vec_add_ab(&VD0, &muzzle_pos, &VC0);
        quaternion_from_axis_angle(&VE0, &to_camera, vars->angle0C);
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
        if (vars->i54) {
            for (j = 39; j >= 0; j--) {
                bearing = fast_atan2(hero_0036D018.x - game_camera[0x50], hero_0036D018.y - game_camera[0x51]);
                rand_range_signed(1.0f, 2.0f);
                VF0.x = *(f32 *)(moby + 0x10) + rand_range_signed(0.0f, 0.15000000596046448f);
                VF0.y = *(f32 *)(moby + 0x14) + rand_range_signed(0.0f, 0.15000000596046448f);
                VF0.z = *(f32 *)(moby + 0x18) - 0.30000001192092896f;
                bearing = angle_add(bearing, rand_range_signed(0.0f, -6.2831854820251465f));
                V100.x = fast_cos(bearing) * 0.20000001788139343f;
                V100.y = fast_sin(bearing) * 0.20000001788139343f;
                V100.z = 0.0f;
                life = (rand_int(10, 30) * 5 + 2) / 6;
                spark = particle_spawn_sprite(&VF0, &V100, life, 0x707070, rand_int(-2, -4), 0x30, 0,
                                          63000.00390625f, 168000.0f, 0.0f, 0);
                if (spark)
                    spark[2] = *particle_type_textures_0036D018.p5C;
            }
        }
    }
    fade = (f32)vars->s0A * vars->f24;
    vars->f28 = angle_add(vars->f28, shock_shot_swirl_spin_a * 0.01745329238474369f);
    vars->f2C = angle_add(vars->f2C, shock_shot_swirl_spin_b * 0.01745329238474369f);
    fx_quad_setup(&quad, 0x3D, 1, 0x80);
    quad.uv[0] = 0.0f; quad.uv[1] = 0.0f; quad.uv[2] = 0.0f; quad.uv[3] = 1.0f;
    quad.uv[4] = 1.0f; quad.uv[5] = 0.0f; quad.uv[6] = 1.0f; quad.uv[7] = 1.0f;
    col = ((s32)(fade * 20.0f) << 24) | 0x8080FF;
    quad.c[3] = col; quad.c[2] = col; quad.c[1] = col; quad.c[0] = col;
    vec_scale(&VC0, &vars->v30, fade * -16.0f + 16.0f);
    vec_add_ba(&VD0, &muzzle_pos, &VC0);
    vec_sub_ab(&VE0, &camera_transform, &VD0);
    vec_set_length(&VE0, &VE0, 1.0f);
    quaternion_from_axis_angle(&VF0, &VE0, vars->f28);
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
    quaternion_from_axis_angle(&VF0, &VE0, vars->f2C);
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
    if (vars->i40) {
        fade = (f32)vars->i40 * vars->f44;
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
typedef int Q_0036D8C8 __attribute__((mode(TI)));
typedef union { Q_0036D8C8 q; f32 f[4]; } ChargeRingVector;
typedef struct {
    u8 pad[0x25C0];
    u8 *camera;
    u8 pad25C4[0x2874-0x25C4];
    s16 mode;
} ChargeRingHero;
extern ChargeRingHero hero_0036D8C8;
extern f32 shock_charge_ring_scroll;
extern s32 shock_blaster_ring_timer;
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
void shock_blaster_charge_rings(u8 *moby) {
    extern void moby_point_position(s32,s32,void *);
    extern void vec_scale(void *,void *,f32);
    extern f32 vec_length_xy(void *);
    extern f32 fast_atan2(f32,f32);
    extern void matrix_from_angles(void *,void *);
    extern void fx_ring_fan(void *,s32,u32,s32,s32,f32);
    ChargeRingVector matrix[4];
    ChargeRingVector ring_pos, aim_dir, angles, offset;
    moby_point_position((s32)moby,0,&ring_pos);
    if(hero_0036D8C8.mode) vec_scale(&aim_dir,moby+0xD0,-1.0f);
    else aim_dir.q=*(Q_0036D8C8 *)(hero_0036D8C8.camera+0xC0);
    angles.f[0]=0.0f;
    angles.f[1]=-fast_atan2(vec_length_xy(&aim_dir),aim_dir.f[2]) + -1.5707964f;
    angles.f[2]=fast_atan2(aim_dir.f[0],aim_dir.f[1]);
    angles.f[3]=1.0f;
    matrix_from_angles(matrix,&angles);
    if(hero_0036D8C8.mode) vec_scale(&offset,moby+0xD0,-1.0f);
    else offset.q=*(Q_0036D8C8 *)(hero_0036D8C8.camera+0xC0);
    vec_scale(&offset,&offset,5.0f);
    vec_add_ab(&ring_pos, &ring_pos, &offset);
    *(Q_0036D8C8 *)&matrix[3]=*(Q_0036D8C8 *)&ring_pos;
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
typedef struct {
    u8 pad_0[0x150];
    s16 width;                 /* 0x150: the frame's width */
    s16 height;                /* 0x152: the frame's height */
} ScreenWarpExtent;

extern s32 video_wide_buffer;
extern s32 gs_buffer_addresses[];
extern ScreenWarpExtent screen_state;
extern void gs_alpha_blend_state_add(void);
extern void packet_set_gs_register(s32 code, long value);
extern void append_fullscreen_setup_strips(void);
extern long fx_tex0(s32 tex);
extern void fx_screen_rect_textured(s32 x0, s32 y0, s32 x1, s32 y1, s32 u0, s32 v0, s32 u1, s32 v1, long colour, long tex);

/* screen_warp_draw: redraws the frame (texture -7) in four mirrored quarters through the warp's
   texture; the Nitro, Flux scope and RY3NO code have copies */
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
extern void fast_subtract_rotations_cf(void *);
extern void vec_scale(void *, void *, f32);
extern s32 rand_below_0036DEB0(s32);
extern u8 *particle_spawn_smoke(void *, f32, f32, f32, s32, void *, f32, u32, s32);

/* While the byte at +0xBC of the gun is non-zero, counts it down and puffs smoke at the muzzle:
   four small tinted puffs and three white ones of shrinking size. */
void annihilator_muzzle_smoke(u8 *moby) {
    vu0_v4 pos;
    vu0_v4 offset;
    vu0_v4 velocity;
    s32 i;
    s32 j;
    s32 spin;
    s32 life;
    f32 size;

    if (moby[0xBC] == 0) {
        return;
    }
    fast_subtract_rotations_cf(moby + 0xBC);
    vec_scale(&pos, moby + 0xD0, 0.1f);
    vec_add_ba(&pos, &pos, moby + 0x10);
    vec_scale(&offset, moby + 0xC0, 0.275f);
    vec_add_ab(&pos, &pos, &offset);
    vec_scale(&velocity, moby + 0xD0, 0.120000005f);
    for (i = 0; i < 4; i++) {
        u8 *smoke;
        spin = rand_below_0036DEB0(0x10);
        if (rand_below_0036DEB0(2) != 0) {
            spin = -spin;
        }
        smoke = particle_spawn_smoke(&pos, 0.04f, 1.0f, 0.9f, spin, &velocity, 84000.0f, 0x7F204080, 0);
        if (smoke != 0) {
            u8 *smoke_data = smoke + 0x20;
            *(s16 *)(smoke + 0xA) = 7;
            smoke[9] = ((*(s16 *)(moby + 0x32) >> 5) << 4) + 4;
            *(s32 *)(smoke_data + 4) = 2;
            smoke_data[0xA] = 0x7F;
            smoke_data[0xB] = smoke[0xA];
        }
    }
    spin = 0x10;
    size = 15750.001f;
    life = 2;
    for (j = 0; j < 3; j++) {
        u8 *smoke;
        smoke = particle_spawn_smoke(&pos, 0.02f, 1.0f, 1.0f, spin, &velocity, size, 0x7FFFFFFF, 0);
        if (smoke != 0) {
            u8 *smoke_data = smoke + 0x20;
            smoke[9] = ((*(s16 *)(moby + 0x32) >> 5) << 4) + 4;
            *(s16 *)(smoke + 0xA) = life;
            smoke[8] = rand_below_0036DEB0(0xFF);
            *(s32 *)(smoke_data + 4) = 2;
            smoke_data[0xA] = 0x7F;
            smoke_data[0xB] = smoke[0xA];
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

extern f32 rand_range(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern f32 angle_add(f32, f32);
extern void vec_scale(void *, void *, f32);
extern u8 *func_L01_004660F8(void *, void *);
extern void quaternion_from_axis_angle(void *, void *, f32);
extern void quat_rotate_vec(void *, void *, void *);
typedef struct { u8 p0[0x110]; u8 velocity[0x250]; s32 f360; u8 p364[0x6C0 - 0x364]; u8 aim_forward[0x10]; u8 aim_side[0x10]; } AnnihilatorMuzzleHero;
extern AnnihilatorMuzzleHero hero_0036E120;
extern u8 *particle_type_textures_0036E120[];
extern u8 *particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);

/* One-off effects of an Annihilator shot: starts the 5-frame muzzle smoke and throws 20 fire
   streaks and 20 embers in a fan around the aim direction. */
void func_L01_0036E120(u8 *moby) {
    vu0_v4 spin_quat;
    vu0_v4 spray_dir;
    vu0_v4 axis;
    vu0_v4 muzzle_pos;
    vu0_v4 velocity;
    vu0_v4 spawn_pos;
    vu0_v4 hero_drift;
    u8 *streak;
    u8 *ember;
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
    vec_rotate_by_matrix(&axis, &axis, moby + 0xC0);
    angle = 0.0f;
    vec_add_ab(&muzzle_pos, moby + 0x10, &axis);
    moby[0xBC] = 5;
    vec_rotate_axis(&axis, hero_0036E120.aim_forward, hero_0036E120.aim_side, 0.34906584f);
    spray_dir = axis;
    for (i = 19; i >= 0; i--) {
        angle = angle_add(angle, rand_range(0.0f, 0.62831855f));
        vec_scale(&velocity, &spray_dir, rand_range(0.120000005f, 0.36f));
        streak = func_L01_004660F8(&muzzle_pos, &velocity);
        if (streak != 0) {
            streak_data = (vu0_v4 *)(streak + 0x30);
            vec_scale(&velocity, &spray_dir, 0.75f);
            vec_add_ab(streak + 0x10, &muzzle_pos, &velocity);
            *(vu0_v4 *)(streak + 0x20) = muzzle_pos;
            streak_data->w = 2.0f;
            *(f32 *)(streak + 0x1C) = 0.05f;
            *(f32 *)(streak + 0x2C) = 0.5f;
            *(s32 *)(streak + 0x4) = color;
            *(s32 *)(streak + 0xC) = color;
        }
        if (fabs_asm(angle) > 1e-5f) {
            quaternion_from_axis_angle(&spin_quat, hero_0036E120.aim_forward, angle);
            quat_rotate_vec(&spray_dir, &axis, &spin_quat);
        }
    }
    vec_rotate_axis(&axis, hero_0036E120.aim_forward, hero_0036E120.aim_side, annihilator_ember_cone_degrees * 0.017453292f);
    angle = 0.0f;
    spray_dir = axis;
    qzero(&hero_drift);
    if (hero_0036E120.f360 != 0) {
        vec_scale(&hero_drift, hero_0036E120.velocity, 1.7f);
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
            ember[2] = particle_type_textures_0036E120[0x5B][0];
        }
        if (fabs_asm(angle) > 1e-5f) {
            quaternion_from_axis_angle(&spin_quat, hero_0036E120.aim_forward, angle);
            quat_rotate_vec(&spray_dir, &axis, &spin_quat);
        }
    }
}
/* localdecomp:end func_L01_0036E120 */

/* localdecomp:start func_L01_0036E578 */
#include "vu0.h"
typedef struct {
    u8 pad_0[0x80];
    vu0_v4 pos;                /* 0x80 */
    u8 pad_90[0x6F0 - 0x90];
    vu0_v4 aim;                /* 0x6F0 */
    u8 pad_700[0xBD8 - 0x700];
    u8 *last_lockon;           /* 0xBD8 */
    u8 pad_BDC[0x1210 - 0xBDC];
    s32 fire_button;           /* 0x1210 */
    u8 pad_1214[0x1220 - 0x1214];
    s32 i1220;                 /* 0x1220 */
    u8 pad_1224[0x1430 - 0x1224];
    u8 *lockon_target;         /* 0x1430 */
    u8 pad_1434[0x16B0 - 0x1434];
    s32 i16B0;                 /* 0x16B0 */
    u8 pad_16B4[0x16D4 - 0x16B4];
    s32 i16D4;                 /* 0x16D4 */
    s32 i16D8;                 /* 0x16D8 */
    u8 pad_16DC[0x25C0 - 0x16DC];
    u8 *moby;                  /* 0x25C0 */
    s32 state;                 /* 0x25C4 */
    u8 pad_25C8[0x25E9 - 0x25C8];
    u8 b25E9;                  /* 0x25E9 */
    u8 pad_25EA[0x25ED - 0x25EA];
    u8 no_firing;              /* 0x25ED */
    u8 pad_25EE[0x2874 - 0x25EE];
    s16 h2874;                 /* 0x2874 */
    u8 pad_2876[0x28BC - 0x2876];
    s32 aim_fire_wait;      /* 0x28BC */
} AnnihilatorHero;
typedef struct {
    f32 timer;                 /* 0x00 */
    u8 pad_4[0xC - 4];
    f32 spin;                  /* 0x0C */
    u8 *target;                /* 0x10 */
    s32 lose_wait;             /* 0x14 */
    f32 radius;                /* 0x18 */
    s16 light;                 /* 0x1C */
    s16 flash;                 /* 0x1E */
    u8 *last;                  /* 0x20 */
    s32 lock_wait;             /* 0x24 */
    s32 aiming;                /* 0x28 */
    s32 rumble;                /* 0x2C */
} AnnihilatorVars;
typedef struct { u8 pad_0; u8 kind; u8 pad_2[0x50 - 2]; f32 rate; u8 pad_54[0xF0 - 0x54]; } AnnihilatorWeaponRow;
typedef struct { f32 r, g, b, pad; vu0_v4 pos; } LightSlot;
extern AnnihilatorHero hero_0036E578;
extern u8 *hero_pad;
extern u8 item_flags[];
extern s32 game_mode_current;
extern s32 annihilator_dry_fire_pending;
extern u8 annihilator_rumble_pattern[];
extern AnnihilatorWeaponRow weapon_table_l01_0036E578[];
extern u8 *ball_touched_mobys[];
extern LightSlot light_slots[];
extern vu0_v4 camera_position_0036E578;

/* Update for the Annihilator. Finds a target with the aim assist and locks on once it has stayed
   the same for a few frames, fires missiles at the weapon's rate, and runs the muzzle light and
   rumble. */
void annihilator_update(u8 *self)
{
    extern s32 timer_tick_seconds(void *);
    extern void hero_change_state(s32, s32);
    extern void moby_anim_blend_flags(u8 *, s32, s32, s32, s32);
    extern u32 crosshair_colour(f32, f32);
    extern void reticle_marker_add(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
    extern u8 *gun_target(void *, void *, f32, f32, f32, f32, f32, s32);
    extern u8 *moby_damage_record(void *);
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
    extern void annihilator_fire(u8 *);
    AnnihilatorVars *vars;
    u8 *target;
    u8 *info;
    u8 *locked;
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

    vars = *(AnnihilatorVars **)(self + 0x68);
    if (self[0x20] == 0) {
        self[0x20] = 1;
        vars->light = -1;
        vars->lock_wait = 4;
        vars->rumble = -1;
        vars->flash = 0;
        vars->target = 0;
        vars->last = 0;
        vars->aiming = 0;
    }
    if ((weapon_table_l01_0036E578 + item_weapon_rows[0x3F])->kind >= 2)
        item_flags[0x3F] |= 2;
    if ((weapon_table_l01_0036E578 + item_weapon_rows[0x3F])->kind >= 3)
        item_flags[0x3F] |= 0x20;
    annihilator_muzzle_smoke(self);
    timer_tick_seconds(&vars->timer);
    if (hero_0036E578.state == 1)
        hero_change_state(0x1D, 1);
    if (self[0x42] == self[0x43] && (self[0x60] & 2))
        moby_anim_blend_flags(self, 1, 0, 2, 0);
    if (hero_0036E578.lockon_target != 0)
        hero_0036E578.last_lockon = hero_0036E578.lockon_target;
    {
        u8 kind = (weapon_table_l01_0036E578 + item_weapon_rows[0x3F])->kind;
        if (kind == 2)
            *(s16 *)(self + 0x7C) = 3;
        else if (kind == 1)
            *(s16 *)(self + 0x7C) = kind;
        else if (kind >= 3)
            *(s16 *)(self + 0x7C) = 7;
    }
    if ((hero_0036E578.state == 0x1D && (*(u16 *)(hero_0036E578.moby + 0x34) & 1)) ||
        hero_0036E578.i16B0 != 0) {
        if (vars->aiming == 0) {
            vars->target = 0;
            vars->lock_wait = 4;
        }
        vars->aiming = 1;
        reticle_marker_add(0, self, crosshair_colour(0.97f, 150.0f), 0, 0x44, -1, 4, 1.0f, 0.0f, 90.0f, 0.5f, 0.5f,
                          40.0f, 40.0f);
        cone = cone2 = 0.06981317f;
        if (hero_0036E578.h2874 != 0 && hero_0036E578.i16B0 != 2) {
            vec_scale(&aim_dir, self + 0xD0, -1.0f);
        } else {
            vu0_v4 *p = &hero_0036E578.aim;
            aim_dir = *p;
        }
        vec_scale(&aim_from, hero_0036E578.moby + 0xE0, 0.75f);
        vec_add_ab(&aim_from, &hero_0036E578.pos, &aim_from);
    } else {
        hero_0036E578.i16D4 = 0;
        hero_0036E578.i16D8 = 0;
        vars->aiming = 0;
        cone = 0.31415927f;
        cone2 = 0.29670596f;
        if (hero_0036E578.h2874 != 0 && hero_0036E578.i16B0 != 2) {
            vec_scale(&aim_dir, self + 0xD0, -1.0f);
        } else {
            vu0_v4 *p = &hero_0036E578.aim;
            aim_dir = *p;
        }
        vec_scale(&aim_from, hero_0036E578.moby + 0xE0, 0.75f);
        vec_add_ab(&aim_from, &hero_0036E578.pos, &aim_from);
    }
    target = gun_target(&aim_from, &aim_dir, cone, cone2, 30.0f, cone, cone, 1);
    if (vars->target != 0) {
        info = moby_damage_record(vars->target);
        locked = vars->target;
        if (locked == 0 || locked[0x20] == 0xFE || locked[0x20] == 0xFD || *(u8 **)(locked + 0x24) == 0 ||
            (*(u8 **)(locked + 0x24))[0x46] != 5 || (info != 0 && *(f32 *)info <= 0.0f) || locked[0x31] == 0 ||
            hero_0036E578.h2874 != 0) {
            vars->target = 0;
            vars->lock_wait = 4;
        } else if (target != vars->target) {
            if (timer_tick(&vars->lose_wait) != 0) {
                vars->target = 0;
                vars->lock_wait = 4;
            }
        } else {
            vars->lose_wait = 4;
            if (hero_0036E578.i16B0 == 0) {
                distance_fraction = vec_distance(&camera_position_0036E578, target + 0x10) / 150.0f;
                target_mark_draw(&mark_pos, target, 0);
                vars->spin = angle_add(vars->spin, 0.034906585f);
                reticle_marker_add(0, self, 0xFF0FFF0F, &mark_pos, 0x26, -1, 4, fabs_asm(0.9f - distance_fraction * 0.65f), -vars->spin, 90.0f,
                                  0.5f, 0.5f, 40.0f, 40.0f);
            }
            hero_0036E578.last_lockon = target;
        }
    } else if (target == vars->last) {
        if (timer_tick(&vars->lock_wait) != 0) {
            vars->target = target;
            vars->lose_wait = 4;
            {
                u8 *record = moby_damage_record(target);
                if (record == 0)
                    vars->radius = 0.1f;
                else
                    vars->radius = *(f32 *)(record + 0x10);
            }
        }
    } else {
        vars->lock_wait = 4;
    }
    vars->last = target;
    target = vars->target;
    can_fire = 1;
    if (hero_0036E578.state == 0x1D) {
        if (timer_tick(&hero_0036E578.aim_fire_wait) == 0)
            can_fire = 0;
    } else {
        hero_0036E578.aim_fire_wait = 0x21;
    }
    if (game_mode_current != 2 && vars->timer == 0.0f && hero_0036E578.no_firing == 0 && self[0x42] < 2 &&
        hero_0036E578.i1220 >= 0x17 &&
        ((*(s32 *)(hero_pad + 0x1A0) & hero_0036E578.fire_button) ||
         ((*(s32 *)(hero_pad + 0x1A0) & 8) && hero_0036E578.state == 0x1D)) &&
        can_fire) {
        if (self[0x43] == 0)
            moby_anim_blend(self, 1, 0, 3);
        if (ammo_use(-1, 1)) {
            annihilator_dry_fire_pending = 1;
            if (target == 0) {
                vec_scale(&pos, self + 0xD0, -1.0f);
                vec_add_ab(&pos, &pos, self + 0x10);
                vec_scale(&offset, self + 0xC0, 0.275f);
                vec_add_ab(&pos, &pos, &offset);
                count = ball_damage(&pos, 1, hero_0036E578.moby, 0, 1.0f);
                if (count != 0) {
                    for (i = 0; i < count; i++) {
                        u8 *nearby = ball_touched_mobys[i];
                        u8 *nearby_damage = moby_damage_record(nearby);
                        u8 *t;
                        if (nearby[0x31] != 0 && *(s16 *)(nearby + 0x32) > 0 && nearby != 0 && nearby[0x20] != 0xFE &&
                            nearby[0x20] != 0xFD && *(s16 *)(nearby + 0xAA) != 0xC87 && *(s16 *)(nearby + 0xAA) != 0xECC &&
                            *(s16 *)(nearby + 0xAA) != 0x1D61 && *(s16 *)(nearby + 0xAA) != 0x1BAE && nearby_damage != 0 &&
                            (0.0f < *(f32 *)nearby_damage || moby_is_class_500_to_540(nearby) != 0)) {
                            t = *(u8 **)(nearby + 0x24);
                            if (t == 0 || t[0x46] != 5) {
                                target = coll_result.hit;
                                vars->target = target;
                                break;
                            }
                        }
                    }
                }
            }
            vars->flash = 0xC;
            func_L01_0036E120(self);
            moby_play_sound(0, 0, self);
            annihilator_fire(self);
            hero_fire_anim(-1);
            moby_anim_blend(self, 2, 0, 0);
            if ((weapon_table_l01_0036E578 + item_weapon_rows[0x3F])->kind >= 4)
                *(f32 *)(self + 0x48) = 2.0f;
            vars->rumble = rumble_start(annihilator_rumble_pattern, 0);
            vars->timer = 1.0f / (weapon_table_l01_0036E578 + item_weapon_rows[0x3F])->rate;
        } else if ((*(s32 *)(hero_pad + 0x1A4) & hero_0036E578.fire_button) || annihilator_dry_fire_pending == 1) {
            moby_play_sound(1, 0, self);
            annihilator_dry_fire_pending = 0;
        }
        if (!(((*(s32 *)(hero_pad + 0x1A0) & hero_0036E578.fire_button) ||
               ((*(s32 *)(hero_pad + 0x1A0) & 8) && hero_0036E578.state == 0x1D)) &&
              ammo_get(-1) && hero_0036E578.b25E9 != 0) &&
            vars->rumble >= 0) {
            rumble_stop(vars->rumble, 0);
            vars->rumble = -1;
        }
    }
    if (self[0x42] != 2 && vars->flash > 0) {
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
        if (hero_0036E578.h2874 != 0) {
            vec_scale(&offset, self + 0xD0, -1.0f);
            moby_point_position((s32)self, 0, &pos);
        } else {
            offset = hero_0036E578.aim;
            moby_point_position((s32)self, 0, &pos);
        }
        vec_add_ab(&pos, &pos, &offset);
        vec_scale(&hero_offset, hero_0036E578.moby + 0xE0, 0.3f);
        vec_add_ab(&pos, &pos, &hero_offset);
        if (vars->light == -1) {
            vars->light = light_add_floats(&pos, 8.0f, 0.0f, light_r, light_g, light_b);
        } else {
            LightSlot *light = &light_slots[vars->light];
            light->pos = pos;
            light->pos.w = 8.0f;
            light->r = light_r;
            light->g = light_g;
            light->b = light_b;
        }
        timer_tick_short(&vars->flash);
    } else if (vars->light != -1) {
        light_remove(vars->light);
        vars->light = -1;
        vars->flash = 0;
    }
    if (self[0x43] == 2) {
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
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) Vec_0036F120;
typedef struct {
    u8 pad0[0x10]; void *target; u8 pad14[0x30-0x14];
    Vec_0036F120 direction, endpoint;
} AnnihilatorFireVars;
typedef struct {
    u8 pad0[0x1430]; s32 f1430; u8 pad1434[0x16B0-0x1434]; s32 f16B0;
    u8 pad16B4[0x16D4-0x16B4]; s32 f16D4,f16D8;
    u8 pad16DC[0x25C0-0x16DC]; u8 *f25C0; s32 f25C4;
    u8 pad25C8[0x2874-0x25C8]; s16 f2874;
} AnnihilatorFireHero;
extern AnnihilatorFireHero hero_0036F120;
extern Vec_0036F120 camera_forward;
/* Aims and spawns one Annihilator missile: towards the locked target, along the gun or the
   free-look aim, or else along the hero's facing. */
void annihilator_fire(u8 *moby) {
    extern void moby_point_position(s32,s32,void *);
    extern void target_mark_draw(void *,void *,s32);
    extern void vec_set_length(void *,void *,f32);
    extern u8 *annihilator_missile_spawn(void *,void *,void *,void *,void *);
    Vec_0036F120 muzzle_pos, target_pos;
    AnnihilatorFireVars *vars = *(AnnihilatorFireVars **)(moby+0x68);
    u8 *missile;
    moby_point_position((s32)moby,0,&muzzle_pos);
    if(vars->target) {
        target_mark_draw(&target_pos,vars->target,0);
        vec_sub_ba(&vars->direction,&target_pos,&muzzle_pos);
        vec_set_length(&vars->direction,&vars->direction,20.0f);
        vec_add_ab(&vars->endpoint,&vars->direction,&muzzle_pos);
    }
    if(hero_0036F120.f2874 && hero_0036F120.f25C4!=29 &&
       (!hero_0036F120.f16B0 || hero_0036F120.f1430)) {
        vec_set_length(&vars->direction,moby+0xD0,-20.0f);
        vec_add_ab(&vars->endpoint,&vars->direction,&muzzle_pos);
        hero_0036F120.f16D4=0;
        hero_0036F120.f16D8=0;
    } else if(hero_0036F120.f25C4==29 ||
       (hero_0036F120.f16B0 && !hero_0036F120.f1430)) {
        vec_set_length(&vars->direction,&camera_forward,20.0f);
        vec_add_ab(&vars->endpoint,&vars->direction,&muzzle_pos);
    } else if(hero_0036F120.f25C4==29 ||
       (hero_0036F120.f16B0 && hero_0036F120.f1430)) {
        target_mark_draw(&target_pos,vars->target,0);
        vec_sub_ba(&vars->direction,&target_pos,&muzzle_pos);
        vec_set_length(&vars->direction,&vars->direction,20.0f);
        vec_add_ab(&vars->endpoint,&vars->direction,&muzzle_pos);
    } else if(!vars->target) {
        vec_set_length(&vars->direction,hero_0036F120.f25C0+0xC0,20.0f);
        vec_add_ab(&vars->endpoint,&vars->direction,&muzzle_pos);
    }
    missile=annihilator_missile_spawn(moby,&muzzle_pos,vars->target,&vars->direction,&vars->endpoint);
    if(missile) *(u8 **)(missile+0xB8)=moby;
}
/* localdecomp:end func_L01_0036F120 */

/* localdecomp:start func_L01_0036F330 */
#include "vu0.h"
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec_0036F330;
typedef struct { s32 w[6]; } Skip_0036F330;
typedef struct {
    u8 pad_0[0x1D8];
    s32 i1D8;                  /* 0x1D8 */
    u8 pad_1DC[0x6F0 - 0x1DC];
    Vec_0036F330 aim;          /* 0x6F0 */
    u8 pad_700[0x1210 - 0x700];
    s32 fire_button;           /* 0x1210 */
    u8 pad_1214[0x1220 - 0x1214];
    s32 i1220;                 /* 0x1220 */
    u8 pad_1224[0x1430 - 0x1224];
    u8 *lockon_target;         /* 0x1430 */
    u8 pad_1434[0x25C0 - 0x1434];
    u8 *moby;                  /* 0x25C0 */
    s32 state;                 /* 0x25C4 */
    u8 pad_25C8[0x25E9 - 0x25C8];
    u8 b25E9;                  /* 0x25E9 */
    u8 pad_25EA[0x25ED - 0x25EA];
    u8 no_firing;              /* 0x25ED */
    u8 pad_25EE[0x28BC - 0x25EE];
    s32 aim_fire_wait;      /* 0x28BC */
} NitroHero;
typedef struct {
    u8 pad_0[0x10];
    u8 landing[0x10];          /* 0x10 */
    f32 cooldown;              /* 0x20 */
    s32 has_landing;           /* 0x24 */
    s32 w28;                   /* 0x28 */
    s32 rumble;                /* 0x2C */
} NitroVars;
typedef struct {
    u8 pad_0[0x10];
    Vec_0036F330 pos;          /* 0x10 */
    u8 phase;                  /* 0x20 */
    u8 pad_21[0x42 - 0x21];
    u8 b42;                    /* 0x42 */
    u8 b43;                    /* 0x43 */
    u8 pad_44[0x60 - 0x44];
    u8 b60;                    /* 0x60 */
    u8 pad_61[0x68 - 0x61];
    NitroVars *vars;       /* 0x68 */
    u8 pad_6C[0x7C - 0x6C];
    s16 h7C;                   /* 0x7C */
} NitroMoby;
typedef struct { u8 pad_0; u8 kind; u8 pad_2[0x50 - 2]; f32 rate; u8 pad_54[0xF0 - 0x54]; } NitroWeaponRow;
extern NitroHero hero_0036F330;
extern u8 *hero_pad;
extern s32 level_current;
extern u8 item_weapon_rows[];
extern u8 item_flags[];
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
extern Skip_0036F330 D_L01_001DD910;
extern Skip_0036F330 D_L01_001DD928;
extern u8 nitro_rumble_pattern[];
extern NitroWeaponRow weapon_table_l01_0036F330[];

/* Update for the Nitro Launcher. Picks a target (lock-on or aim assist), works out the lob
   velocity and where it would land, and lobs a charge when fire is held and the cooldown is
   over. */
void nitro_update(NitroMoby *moby)
{
    extern void moby_point_position(s32, s32, void *);
    extern void moby_anim_blend_flags(u8 *, s32, s32, s32, s32);
    extern f32 *moby_damage_record(void *);
    extern f32 vec_distance(void *, void *);
    extern s32 timer_tick(void *);
    extern u8 *gun_aim_target(void *, void *, f32, f32, f32, f32, void *, s32, s32, s32, f32, s32, void *, s32, s32, s32);
    extern void nitro_arc(void *, void *, void *, void *, f32, f32, f32, f32);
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
    NitroVars *vars = moby->vars;
    u8 *target;
    Vec_0036F330 muzzle_pos;
    union { Skip_0036F330 skip; Vec_0036F330 dir; } scratch;
    s32 aim_result;
    s32 wide_aim_result;
    s32 can_fire;
    u8 level;

    moby_point_position((s32)moby, 0, &muzzle_pos);
    if (moby->b42 == moby->b43 && (moby->b60 & 2))
        moby_anim_blend_flags((u8 *)moby, 1, 0, 2, 0);
    target = 0;
    if ((weapon_table_l01_0036F330 + item_weapon_rows[0x77])->kind >= 2)
        item_flags[0x77] |= 0x20;
    if (hero_0036F330.lockon_target != 0 && hero_0036F330.lockon_target[0x20] != 0xFE &&
        hero_0036F330.lockon_target[0x20] != 0xFD) {
        f32 *health = moby_damage_record(hero_0036F330.lockon_target);
        if (health != 0 && 0.0f < *health &&
            vec_distance(hero_0036F330.lockon_target + 0x10, &moby->pos) < nitro_max_range)
            target = hero_0036F330.lockon_target;
    }
    level = (weapon_table_l01_0036F330 + item_weapon_rows[0x77])->kind;
    if (level == 2)
        moby->h7C = 3;
    else if (level == 1)
        moby->h7C = level;
    else if (level >= 3)
        moby->h7C = 7;
    can_fire = 1;
    if (hero_0036F330.state == 0x1D || hero_0036F330.state == 1) {
        if (timer_tick(&hero_0036F330.aim_fire_wait) == 0)
            can_fire = 0;
    } else {
        hero_0036F330.aim_fire_wait = 0x21;
        if (target == 0) {
            scratch.skip = D_L01_001DD910;
            target = gun_aim_target(&muzzle_pos, &hero_0036F330.aim, 0.39269909262657166f, 1.5707963705062866f,
                                       11.100000381469727f, 0.0f, &aim_result, 0, 0, 0, 0.0f, 0, &scratch.skip, 1, -1, 0);
        }
    }
    if (D_L01_001DAFF0_0036F330 != 0 && level_current == 5) {
        scratch.skip = D_L01_001DD928;
        target = gun_aim_target(&muzzle_pos, &hero_0036F330.aim, 0.8726646304130554f, 1.0471975803375244f,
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
    switch (moby->phase) {
    case 0:
        moby->phase = 1;
        vars->rumble = -1;
        vars->cooldown = 0.0f;
        vars->w28 = 0;
    case 1:
        if (hero_0036F330.i1D8 >= 0x12)
            hero_fire_stop();
        if (can_fire && vars->cooldown == 0.0f && hero_0036F330.no_firing == 0 &&
            (*(s32 *)(hero_pad + 0x1A0) & hero_0036F330.fire_button) &&
            hero_0036F330.i1220 >= 0x13) {
            if (ammo_use(-1, 1)) {
                nitro_dry_fire_pending = 1;
                hero_fire_anim(-1);
                vars->rumble = rumble_start(nitro_rumble_pattern, 0);
                moby_anim_blend_flags((u8 *)moby, 2, 0, 2, 0);
                if (target != 0 && *(s16 *)(target + 0xAA) == 0x1A13 && D_L01_001DAFF0_0036F330 != 0) {
                    vec_sub_ab(&scratch.dir, target + 0x10, &muzzle_pos);
                    vec_set_length(&scratch.dir, &scratch.dir, 0.7000000476837158f);
                    vec_rotate_axis(&scratch.dir, &scratch.dir, hero_0036F330.moby + 0xD0, -0.15707963705062866f);
                }
                if (D_L01_001DAFF0_0036F330 == 0) {
                    if (vec_length(&scratch.dir) > 0.6000000238418579f)
                        vec_set_length(&scratch.dir, &scratch.dir, 0.4400000274181366f);
                }
                nitro_charge_spawn(&muzzle_pos, &scratch.dir, moby, 0, 0);
                moby_play_sound(0, 0, moby);
                vars->cooldown = 1.0f / (weapon_table_l01_0036F330 + item_weapon_rows[0x77])->rate;
            } else if ((*(s32 *)(hero_pad + 0x1A4) & hero_0036F330.fire_button) || nitro_dry_fire_pending == 1) {
                moby_play_sound(1, 0, moby);
                nitro_dry_fire_pending = 0;
            }
            if (!((*(s32 *)(hero_pad + 0x1A0) & hero_0036F330.fire_button) && ammo_get(-1) &&
                  hero_0036F330.b25E9 != 0) && vars->rumble >= 0) {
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
void nitro_marker_draw(NitroMarkerMoby *moby) {
    u8 *vars = moby->inner;
    if (*(s32 *)(vars + 36) == 0) {
        return;
    }
    if (ammo_get(-1)) {
        landing_marker_draw(vars, vars + 16, 0, 1, 1.0f);
    }
}
/* localdecomp:end func_L01_0036F9F8 */

/* localdecomp:start func_L01_0036FA50 */
#include "vu0.h"
typedef int u128_4C4A18 __attribute__((mode(TI)));
typedef struct {
    u128_4C4A18 pos;
    f32 x10;
    f32 x14;
    f32 x18;
    u8 *x1C;
} ProjectileCurve;
typedef struct {
    u8 pad0[872];
    s16 x368;
    u8 pad36A[8790];
    u8 *x25C0;
} NitroArcHero;
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec4_004C4AD8;
typedef struct {
    u8 p0[0x10];
    Vec4_004C4AD8 x10;
} O_004C4AD8;
typedef struct {
    u8 p0[0xE0];
    Vec4_004C4AD8 xE0;
} P_004C4AD8;
typedef struct {
    Vec4_004C4AD8 x0;
    f32 x10;
    f32 x14;
    f32 x18;
    O_004C4AD8 *x1C;
} T_004C4AD8;
typedef struct { u8 pad[0x368]; s16 state; u8 gap[0x25C0-0x36A]; u8 *camera; s32 mode; u8 gap2[0x25ED-0x25C8]; u8 disabled; } NitroAimHero;
extern NitroArcHero hero_0036FA50;
extern s32 gravity_cylinder_mode;
extern s32 level_custom_gravity;
extern u8 *hero_pad;
extern Vec4_004C4AD8 camera_forward_0036FA50;
/* Computes a lob's launch velocity: a fixed horizontal `speed` towards the target moby (or,
   without one, the aimed point, clamped between the two distances) with the vertical part solved
   so gravity brings it down there. Writes it to the first argument. */
void nitro_arc(Vec4_004C4AD8 *out_velocity, Vec4_004C4AD8 *muzzle, u8 *target_moby, u8 *aim_moby,
                     f32 min_distance, f32 max_distance, f32 speed, f32 gravity) {
    extern void vec_scale(void *, void *, f32);
    extern void gravity_direction(u128_4C4A18 *, ProjectileCurve *, s32);
    extern void hero_change_state(s32, s32);
    extern s32 pad_button_for(s32, s32);
    extern void vec_set_length(Vec4_004C4AD8 *, Vec4_004C4AD8 *, f32);
    extern f32 vec3_dot(Vec4_004C4AD8 *, T_004C4AD8 *);
    extern void vec3_cross(Vec4_004C4AD8 *, Vec4_004C4AD8 *, T_004C4AD8 *);
    extern f32 fast_sin(f32);
    extern f32 fast_cos(f32);
    extern void front_mat3_from_quat(Vec4_004C4AD8 *, Vec4_004C4AD8 *);
    extern void matrix_multiply(Vec4_004C4AD8 *, Vec4_004C4AD8 *, Vec4_004C4AD8 *);
    extern f32 vec_length(Vec4_004C4AD8 *);
    extern f32 quad_ease_out(f32);
    extern void vec_rotate_by_matrix(void *, void *, void *);
    extern f32 *moby_damage_record(u8 *);
    Vec4_004C4AD8 horizontal, temp, up_dir, aim_point, to_aim, vertical_velocity;
    Vec4_004C4AD8 muzzle_height, target_height, gravity_drop, height_error;
    Vec4_004C4AD8 aim_matrix[4];
    Vec4_004C4AD8 quat, axis, unit, rotated[3], matrix[3], point;
    f32 distance, denominator, plane, angle, flight_frames, inv_flight_frames;
    f32 *data;
    if (aim_moby) {
        *(u128_4C4A18 *)&aim_matrix[0] = *(u128_4C4A18 *)(aim_moby+0x10);
        *(u128_4C4A18 *)&aim_matrix[1] = *(u128_4C4A18 *)(aim_moby+0xC0);
        *(u128_4C4A18 *)&aim_matrix[2] = *(u128_4C4A18 *)(aim_moby+0xD0);
        *(u128_4C4A18 *)&aim_matrix[3] = *(u128_4C4A18 *)(aim_moby+0xE0);
    } else {
        *(u128_4C4A18 *)&aim_matrix[0] = *(u128_4C4A18 *)(hero_0036FA50.x25C0+0x10);
        *(u128_4C4A18 *)&aim_matrix[1] = *(u128_4C4A18 *)((u8 *)&hero_0036FA50+0x6C0);
        *(u128_4C4A18 *)&aim_matrix[2] = *(u128_4C4A18 *)((u8 *)&hero_0036FA50+0x6D0);
        *(u128_4C4A18 *)&aim_matrix[3] = *(u128_4C4A18 *)((u8 *)&hero_0036FA50+0x6E0);
    }
    out_velocity->x=1; out_velocity->y=0; out_velocity->z=0; out_velocity->w=0;
    if (hero_0036FA50.x368 && !gravity_cylinder_mode)
        vec_scale(&up_dir,(Vec4_004C4AD8 *)(hero_0036FA50.x25C0+0xE0),-1.0f);
    else gravity_direction((u128_4C4A18 *)&aim_matrix[0],(ProjectileCurve *)&up_dir,0);
    distance=max_distance;
    if (!target_moby) {
        if (((NitroAimHero *)&hero_0036FA50)->mode==1) hero_change_state(29,1);
        if ((*(s32 *)(hero_pad+0x1A0)&pad_button_for(4,0)) && !((NitroAimHero *)&hero_0036FA50)->disabled) {
            vec_set_length(&unit,&camera_forward_0036FA50,1.0f);
            angle=vec3_dot(&unit,(T_004C4AD8 *)&up_dir);
            vec_scale(&temp,&up_dir,angle);
            vec_sub_ab(&horizontal, &unit, &temp);
            vec_set_length(&horizontal,&horizontal,1.0f);
            vec3_cross(&axis,&unit,(T_004C4AD8 *)&horizontal);
            angle=vec3_dot(&unit,(T_004C4AD8 *)&horizontal)*0.5f;
            vec_scale(&quat,&axis,fast_sin(angle));
            quat.w=fast_cos(angle);
            front_mat3_from_quat(&quat,matrix);
            matrix_multiply(rotated,matrix,&camera_forward_0036FA50);
            plane=-vec3_dot(&aim_matrix[0],(T_004C4AD8 *)&up_dir);
            vec_set_length(&point,&camera_forward_0036FA50,1.0f);
            denominator=vec3_dot(&up_dir,(T_004C4AD8 *)&point);
            if (denominator>0.0f) {
                vec_scale(&point,&point,(vec3_dot(&up_dir,(T_004C4AD8 *)((u8 *)&camera_forward_0036FA50-0x20))+plane)/denominator);
                vec_sub_ba(&point, (u8 *)&camera_forward_0036FA50 - 0x20, &point);
                vec_sub_ba(&point, &point, (u8 *)&camera_forward_0036FA50 - 0x20);
                angle=vec3_dot(&point,(T_004C4AD8 *)&up_dir);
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
        *(u128_4C4A18 *)&aim_point=*(u128_4C4A18 *)(target_moby+0x10);
    }
    vec_sub_ab(&to_aim, &aim_point, muzzle);
    angle=vec3_dot(&to_aim,(T_004C4AD8 *)&up_dir);
    vec_scale(&temp,&up_dir,angle);
    vec_sub_ba(&horizontal, &to_aim, &temp);
    vec_set_length(out_velocity,&horizontal,speed);
    flight_frames=vec_length(&horizontal)/speed;
    inv_flight_frames=1.0f/flight_frames;
    angle=vec3_dot(muzzle,(T_004C4AD8 *)&up_dir);
    vec_scale(&muzzle_height,&up_dir,angle);
    angle=vec3_dot(&aim_point,(T_004C4AD8 *)&up_dir);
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
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec_0036FF90;
typedef struct {
    u8 pad0[0x20];
    u8 phase;
    u8 pad21[0x42 - 0x21];
    u8 b42;
    u8 b43;
    u8 pad44[0x60 - 0x44];
    u8 flags60;
    u8 pad61[0x68 - 0x61];
    void *vars;
    u8 pad6C[0x7C - 0x6C];
    s16 bangles;
} DiscGunMoby;
typedef struct { s32 cooldown; f32 mark_angle; } DiscGunVars;
typedef struct {
    u8 pad0[0x1210];
    s32 fire_button;
    u8 pad1214[0x1220 - 0x1214];
    s32 f1220;
    u8 pad1224[0x15CC - 0x1224];
    u8 *f15CC;
    u8 pad15D0[0x15F0 - 0x15D0];
    f32 f15F0;
    u8 pad15F4[0x16B0 - 0x15F4];
    s32 f16B0;
    u8 pad16B4[0x16D4 - 0x16B4];
    s32 f16D4;
    s32 f16D8;
    u8 pad16DC[0x25C0 - 0x16DC];
    u8 *camera;
    s32 state;
    u8 pad25C8[0x25ED - 0x25C8];
    u8 no_firing;
    u8 pad25EE[0x2874 - 0x25EE];
    s16 f2874;
} DiscGunHero;
typedef struct { u8 pad0[0x1A0]; s32 w1A0; s32 w1A4; } DiscGunPad;
typedef struct { u8 p0; u8 kind; u8 p2[0x6A]; f32 damage; u8 p70[0xF0 - 0x70]; } DiscGunWeaponRow;
extern DiscGunHero hero_0036FF90;
extern DiscGunPad *hero_pad_0036FF90;
extern DiscGunWeaponRow weapon_table_l01_0036FF90[];
extern u8 item_weapon_rows_0036FF90[];
extern u8 D_L01_001DAFF0_0036FF90;
extern s32 game_mode_current_0036FF90;
extern Vec_0036FF90 disc_blade_muzzle_offset[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DD940, 8");
extern Vec_0036FF90 disc_blade_barrel_offset_a[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DD950, 8");
extern Vec_0036FF90 disc_blade_barrel_offset_b __attribute__((section(".sdata")));
extern s32 disc_blade_barrel_toggle;
__asm__(".extern D_L01_001DD970, 4");
extern Vec_0036FF90 camera_position_0036FF90;
extern Vec_0036FF90 camera_matrix;
/* Update for the Disc Blade Gun. Marks the aim-assist target and, when fire is held, launches a
   disc (from level 4, alternately from two barrel points). */
void disc_blade_update(DiscGunMoby *moby) {
    extern s32 hero_change_state(s32, s32);
    extern void vec_rotate_by_matrix(void *, void *, void *);
    extern s32 timer_tick(s32 *);
    extern void vec_set_length(void *, void *, f32);
    extern void moby_anim_blend_flags(void *, s32, s32, s32, s32);
    extern u8 *gun_target(void *, void *, f32, f32, f32, f32, f32, s32);
    extern s32 target_mark_draw(void *, void *, s32);
    extern f32 vec_distance(void *, void *);
    extern f32 angle_add(f32, f32);
    extern void reticle_marker_add(s32, void *, s32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
    extern s32 crosshair_colour(f32, f32);
    extern s32 ammo_get(s32);
    extern void moby_anim_blend(void *, s32, s32, s32);
    extern s32 ammo_use(s32, s32);
    extern void hero_fire_anim(s32);
    extern f32 *moby_damage_record(void *);
    extern void vec_rotate_axis(void *, void *, void *, f32);
    extern s32 moby_play_sound(s32, s32, void *);
    extern void *blade_disc_spawn(void *, void *, void *, s32, void *, s32, s32, f32);
    Vec_0036FF90 muzzle_pos, shot_dir, point;
    DiscGunVars *vars = moby->vars;
    u8 *target;
    u8 *camera;
    s32 level, single_barrel, buttons;
    f32 range, distance_fraction, angle;
    f32 *record;
    u8 target_state;

    if (moby->phase == 0) {
        vars->cooldown = 0;
        moby->phase = 1;
    }
    if (hero_0036FF90.state == 1)
        hero_change_state(0x1D, 1);
    level = (weapon_table_l01_0036FF90 + item_weapon_rows_0036FF90[0x4F])->kind;
    if (level == 3)
        moby->bangles = 7;
    if (level == 2)
        moby->bangles = 3;
    else if (level == 1)
        moby->bangles = level;
    vec_rotate_by_matrix(&muzzle_pos, disc_blade_muzzle_offset, (u8 *)moby + 0xC0);
    vec_add_ab(&muzzle_pos, &muzzle_pos, (Vec_0036FF90 *)((u8 *)moby + 0x10));
    timer_tick(&vars->cooldown);
    shot_dir = *(Vec_0036FF90 *)(hero_0036FF90.camera + 0xC0);
    vec_set_length(&shot_dir, &shot_dir, 0.3499999940395355f);
    if (moby->b42 == moby->b43 && (moby->flags60 & 2))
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
        if (hero_0036FF90.f16B0 == 0) {
            distance_fraction = vec_distance(&camera_position_0036FF90, &point) / 150.0f;
            angle = angle_add(vars->mark_angle, 0.03490658476948738f);
            distance_fraction = distance_fraction * 0.6499999761581421f;
            vars->mark_angle = angle;
            reticle_marker_add(0, moby, 0xFF0FFF0F, &point, 0x26, -1, 4,
                              fabs_asm(0.8999999761581421f - distance_fraction), -angle, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        }
    }
    if (hero_0036FF90.state == 0x1D || hero_0036FF90.f16B0) {
        s32 reticle_color;
        target = 0;
        reticle_color = crosshair_colour(0.9800000190734863f, 150.0f);
        if (0.9800000190734863f < hero_0036FF90.f15F0)
            target = hero_0036FF90.f15CC;
        reticle_marker_add(0, moby, reticle_color, 0, 0x5A, -1, 4,
                          0.800000011920929f, 3.1415927410125732f, 90.0f, 0.5f, 0.5f, 80.0f, 40.0f);
    } else {
        hero_0036FF90.f16D4 = 0;
        hero_0036FF90.f16D8 = 0;
    }
    if (game_mode_current_0036FF90)
        goto release;
    if (hero_0036FF90.no_firing)
        goto release;
    if (vars->cooldown != 0)
        goto release;
    if (moby->b42 >= 2)
        goto release;
    buttons = hero_pad_0036FF90->w1A0;
    if (!(buttons & hero_0036FF90.fire_button)) {
        if (!(buttons & 8))
            goto release;
        if (hero_0036FF90.state != 0x1D)
            goto release;
    }
    if (hero_0036FF90.f1220 < 0x13)
        goto release;
    if (!ammo_get(-1))
        goto release;
    if (moby->b43 == 0)
        moby_anim_blend(moby, 1, 0, 3);
    moby_anim_blend(moby, 2, 0, 0);
    ammo_use(-1, 1);
    hero_fire_anim(-1);
        if (target) {
        record = moby_damage_record(target);
        if (((target_state = target[0x20]) != 0xFE && target_state != 0xFD) || (record && *record >= 0.0f) || target[0x31] != 0 || hero_0036FF90.f2874 == 0) {
            vec_sub_ab(&shot_dir, (Vec_0036FF90 *)(target + 0x10), &muzzle_pos);
        }
    }
    single_barrel = level < 4;
    if (!single_barrel) {
        if (hero_0036FF90.state == 0x1D || hero_0036FF90.f16B0)
            shot_dir = camera_matrix;
        vec_set_length(&shot_dir, &shot_dir, 0.699999988079071f);
    } else {
        if (hero_0036FF90.state != 0x1D && hero_0036FF90.f16B0 == 0) {
            if (target)
                vec_rotate_axis(&shot_dir, &shot_dir, hero_0036FF90.camera + 0xD0, -1.0559241771697998f);
            else
                vec_rotate_axis(&shot_dir, &shot_dir, hero_0036FF90.camera + 0xD0, -0.39269909262657166f);
        } else {
            shot_dir = camera_matrix;
        }
        vec_set_length(&shot_dir, &shot_dir, 0.3499999940395355f);
    }
    if (!single_barrel) {
        if (disc_blade_barrel_toggle) {
            vec_rotate_by_matrix(&point, disc_blade_barrel_offset_a, (u8 *)moby + 0xC0);
            vec_add_ab(&point, &point, (Vec_0036FF90 *)((u8 *)moby + 0x10));
            moby_play_sound(1, 0, moby);
            blade_disc_spawn(moby, &point, &shot_dir, 0x10000, target, 0, 0, (weapon_table_l01_0036FF90 + item_weapon_rows_0036FF90[0x4F])->damage);
            disc_blade_barrel_toggle = 0;
        } else {
            vec_rotate_by_matrix(&point, &disc_blade_barrel_offset_b, (u8 *)moby + 0xC0);
            vec_add_ab(&point, &point, (Vec_0036FF90 *)((u8 *)moby + 0x10));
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
    if ((hero_pad_0036FF90->w1A4 & hero_0036FF90.fire_button) && !ammo_get(-1))
        moby_play_sound(2, 0, moby);
}
/* localdecomp:end func_L01_0036FF90 */

/* localdecomp:start func_L01_003706F0 */
typedef int Q_003706F0 __attribute__((mode(TI)));
typedef struct { u8 bytes[0xF0]; } DiscSpawnWeaponRow;
typedef struct { Q_003706F0 rows[3]; } DiscBasis;
extern u8 disc_blade_weapon_row_index[];
extern DiscSpawnWeaponRow weapon_table_l01_003706F0[];
extern s32 disc_blade_high_level_disc_count;
__asm__(".extern D_L01_001DD9A0, 4");
typedef struct { u8 pad0[0x368]; s16 h368; u8 pad36A[0x16B0-0x36A]; s32 i16B0; u8 pad16B4[0x25C0-0x16B4]; u8 *p25C0; s32 i25C4; } DiscSpawnHero;
extern DiscSpawnHero hero_003706F0;
extern DiscBasis camera_forward_003706F0;
extern s32 level_custom_gravity;
extern u8 hero_position[];
/* Spawns a Disc Blade disc at `position` moving at `direction`, with its damage, target and
   level stored in its pvars. Returns the disc, or 0 if no moby slot was free. */
void *blade_disc_spawn(void *owner, Q_003706F0 *position, Q_003706F0 *direction, f32 damage, s32 damage_flags, s32 target, s16 split_count, s32 skip_moby) {
    extern void *moby_spawn(s32, s32);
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
    Q_003706F0 up_dir, up_part;
    u8 *disc = moby_spawn(0x1867, 0x300);
    if (disc) {
        u8 *vars;
        Q_003706F0 *flat_velocity;
        disc[0x30] = *(u16 *)(disc + 0x32) = 0xFF;
        *(f32 *)(disc + 0x2C) = 0.019f;
        vars = *(u8 **)(disc + 0x68);
        { DiscSpawnWeaponRow *row = &weapon_table_l01_003706F0[disc_blade_weapon_row_index[0]]; *(s32 *)(vars + 0x2D4) = row->bytes[1]; }
        disc[0x20] = 0;
        *(u16 *)(disc + 0x34) |= 0x100;
        *(Q_003706F0 *)(disc + 0x10) = *position;
        *(Q_003706F0 *)vars = *direction;
        *(s32 *)(vars + 0x17C) = damage_flags;
        *(void **)(vars + 0x174) = owner;
        *(f32 *)(vars + 0x180) = rand_angle();
        *(s16 *)(vars + 0x188) = rand_below(2);
        *(f32 *)(vars + 0x178) = damage;
        *(s32 *)(vars + 0x184) = target;
        *(s32 *)(vars + 0x2DC) = skip_moby;
        *(s16 *)(vars + 0x18A) = split_count;
        *(s32 *)(vars + 0x2D0) = -1;
        *(f32 *)(vars + 0x2A0) = 0.5f;
        *(f32 *)(vars + 0x2B0) = -0.5f;
        *(s32 *)(vars + 0x170) = 0;
        *(s32 *)(vars + 0x2A4) = 0;
        *(s32 *)(vars + 0x2A8) = 0;
        *(f32 *)(vars + 0x2AC) = 1.0f;
        *(s32 *)(vars + 0x2B4) = 0;
        *(s32 *)(vars + 0x2B8) = 0;
        *(f32 *)(vars + 0x2BC) = 1.0f;
        *(s32 *)(vars + 0x2C4) = 0;
        if (*(s32 *)(vars + 0x2D4) >= 4) disc_blade_high_level_disc_count++;
        if (hero_003706F0.i25C4 == 29 || hero_003706F0.i16B0) {
            *(DiscBasis *)(disc + 0xC0) = camera_forward_003706F0;
        } else {
            *(Q_003706F0 *)(disc + 0xC0) = *(Q_003706F0 *)vars;
            vec_set_length(disc + 0xC0, disc + 0xC0, 1.0f);
            vec3_cross(disc + 0xE0, hero_003706F0.p25C0 + 0xD0, disc + 0xC0);
            vec3_cross(disc + 0xD0, disc + 0xC0, disc + 0xE0);
            vec_rotate_axis(disc + 0xD0, disc + 0xD0, vars, 1.57079637f);
            vec_rotate_axis(disc + 0xE0, disc + 0xE0, vars, 1.57079637f);
        }
        flat_velocity = (Q_003706F0 *)(vars + 0x10);
        *flat_velocity = *(Q_003706F0 *)vars;
        if (level_custom_gravity || hero_003706F0.h368) {
            gravity_up(hero_position, &up_dir);
            { f32 scale = vec3_dot(vars, &up_dir); vec_scale(&up_part, &up_dir, scale); }
            __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvsub.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0" : "=m"(*flat_velocity) : "m"(*(Q_003706F0 *)vars), "m"(up_part) : "memory");
        } else {
            *(s32 *)(vars + 0x18) = 0;
            vec_set_length(flat_velocity, flat_velocity, 1.0f);
        }
        if (hero_003706F0.i16B0) {
            aim_bend_to_point(flat_velocity, position, vec_length(flat_velocity), 30.0f, 1.39626336f);
            aim_bend_to_point(vars, position, vec_length(vars), 30.0f, 1.39626336f);
        }
        *(s32 *)(vars + 0x2D8) = projectile_curve_acquire(disc, 0, 1.0f, 1.0f, 1.0f);
    }
    return disc;
}
/* localdecomp:end func_L01_003706F0 */

/* localdecomp:start func_L01_00370A48 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x80];
    u8 x80[0x368 - 0x80];
    s16 h368;
    u8 pad36A[0x16B0 - 0x36A];
    s32 i16B0;
    u8 pad16B4[0x25C0 - 0x16B4];
    u8 *p25C0;
    s32 i25C4;
} DiscFlightHero;
typedef struct {
    u8 pad0[0x6C];
    f32 damage;
    u8 pad70[0xF0 - 0x70];
} DiscWeaponRow;
typedef struct {
    vu0_v4 v;
    u8 pad10[8];
    u8 b18;
    u8 b19;
    u16 h1A;
    u8 pad1C[0x14];
} DiscDamageRecord;
extern DiscFlightHero hero_00370A48;
typedef int Q_00370A48 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x18];
    u8 *hit;
    s32 w1C;
    Q_00370A48 pos;
    u8 pad30[0x10];
    vu0_v4 normal;
} DiscCollisionResult;
extern DiscCollisionResult coll_result_00370A48;
extern DiscWeaponRow weapon_table_l01_00370A48[];
__asm__(".extern D_L01_001DFB40, 4");
__asm__(".extern D_L01_001DD9A0, 4");
extern s32 frame_counter;
extern s32 frame_counter_00370A48;
extern u8 sound_slots_base[];
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void quaternion_from_axis_angle(void *, void *, f32);
extern void quat_rotate_vec(void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern f32 rand_range(f32, f32);
extern void vec_set_length(void *dst, void *src, f32 s);
extern f32 vec_length(void *);
extern s32 hero_ground_carry_check(void);
extern void vec_copy_unless_flag(void *a, void *b);
extern void gravity_up(void *a, void *b);
extern f32 vec3_dot(void *a, void *b);
void disc_blade_glance_sparks(u8 *self, vu0_v4 *source);
void disc_blade_smoke_trail(u8 *p, vu0_v4 *from_ptr, vu0_v4 *to_ptr);

typedef struct {
    vu0_v4 velocity;
    vu0_v4 flat_velocity;
    u8 x20[0x170 - 0x20];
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
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[0xB];
    f32 scale;
    u8 pad30[4];
    u16 h34;
    u8 pad36[0x68 - 0x36];
    DiscFlightVars *vars;
    u8 pad6C[0xAA - 0x6C];
    u16 hAA;
    u8 padAC[0xC0 - 0xAC];
    vu0_v4 vC0;
    vu0_v4 vD0;
    vu0_v4 vE0;
    vu0_v4 vF0;
} DiscMoby;

/* Update for a flying Disc Blade disc: spins it, homes on its target, falls, reflects off walls,
   and hits or (at higher levels) passes through and splits. In its second state it bursts
   according to its level and removes itself. */
void blade_disc_update(DiscMoby *disc) {
    extern void *blade_disc_spawn_00370A48(void *, void *, void *, s32, void *, s32, s32, f32);
    extern void mat4_from_mat3(void *, void *);
    extern void matrix_to_angles(void *, void *);
    extern void update_moby_transform_history(void *, s32);
    extern u8 *moby_damage_record(void *);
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
    extern void explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                                  s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                                  s32, s32, s32, s32, s32);
    extern void target_claims_release(s32);
    extern void sound_stop(s32);
    extern void projectile_curve_release(s32);
    extern void moby_remove(u8 *);
    vu0_v4 old_pos;
    vu0_v4 spin_quat;
    struct {
        vu0_v4 b, c, d, e;
    } L;
    vu0_v4 point;
    vu0_v4 work_vec;
    DiscFlightVars *vars = disc->vars;
    u8 *r;
    u8 *sound_slot;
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
    vec_rotate_axis(&disc->vC0, &disc->vC0, &disc->vE0, 1.0471976f);
    vec_rotate_axis(&disc->vD0, &disc->vD0, &disc->vE0, 1.0471976f);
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
    quat_rotate_vec(&disc->vC0, &disc->vC0, &spin_quat);
    quat_rotate_vec(&disc->vD0, &disc->vD0, &spin_quat);
    quat_rotate_vec(&disc->vE0, &disc->vE0, &spin_quat);
    /* State 0 is flying, state 1 is the burst. */
    switch (disc->state) {
    case 0: {
        mat4_from_mat3(&L.b, &disc->vC0);
        matrix_to_angles(&L.b, &disc->vF0);
        update_moby_transform_history(vars->x20, 0);
        if (vars->target != 0) {
            u8 *info = moby_damage_record(vars->target);
            u8 *tgt = vars->target;
            if (tgt == 0 || tgt[0x20] == 0xFE || tgt[0x20] == 0xFD) {
                vars->target = 0;
            } else if (*(u8 **)(tgt + 0x24) == 0 || (*(u8 **)(tgt + 0x24))[0x46] != 5 ||
                (*(unsigned long *)(tgt + 0x30) & ((unsigned long)0x8010 << 29)) != ((unsigned long)0x8000 << 29)) {
                vars->target = 0;
            } else if (info == 0 || *(f32 *)info <= 0.0f) {
                vars->target = 0;
            }
        }
        if (sound_slot_active_for_moby(disc, vars->sound_slot) == 0) {
            vars->sound_slot = moby_play_sound(0, 4, disc);
        }
        old_pos = disc->pos;
        projectile_curve_update(vars->curve_slot, vars, 0);
        vec_add_ab(&disc->pos, vars, &disc->pos);
        if (hero_ground_carry_check() != 0) {
            vec_copy_unless_flag(&disc->pos, &disc->pos);
        }
        if (vars->target != 0) {
            target_mark_draw(&point, vars->target, 0);
            vec_sub_ab(&work_vec, &point, &disc->pos);
            vec_set_length(&work_vec, &work_vec, 0.1f);
            vec_add_ab(vars, &work_vec, vars);
            vec_set_length(vars, vars, 0.35f);
        }
        if (vars->target == 0 && vars->level < 4 && hero_00370A48.i25C4 != 0x1D &&
            hero_00370A48.i16B0 == 0 && vars->age < 0x20) {
            projectile_gravity(&disc->pos, vars, 0.0064000003f);
        }
        if (disc->pos.x < 2.0f || 1021.0f < disc->pos.x || disc->pos.y < 2.0f ||
            1021.0f < disc->pos.y || disc->pos.z < 2.0f || 1021.0f < disc->pos.z ||
            6561.0f < vec_distance_squared(hero_position, &disc->pos)) {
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
        if (2500.0f < vec_distance_squared(hero_position, &disc->pos)) {
            moby_set_state(disc, 1, -1);
        }
    count:
        vars->age = vars->age + 1;
        ReleaseDeadOrExpiredSlots(vars->owner);
        if (coll_line(&old_pos, &disc->pos, 0, vars->skip_moby, 0) != 0) {
            point = *(vu0_v4 *)&coll_result_00370A48.pos;
            if (vars->level < 2 && coll_result_00370A48.hit != 0 && coll_result_00370A48.hit != ((u8 *)vars->owner) &&
                coll_result_00370A48.hit != hero_00370A48.p25C0 &&
                ((coll_result_00370A48.hit != 0 && *(u8 **)(coll_result_00370A48.hit + 0x24) != 0 && (*(u8 **)(coll_result_00370A48.hit + 0x24))[0x46] == 5) ||
                 moby_is_class_500_to_540(coll_result_00370A48.hit) != 0)) {
                disc->pos = *(vu0_v4 *)&coll_result_00370A48.pos;
                disc->state = 1;
            } else {
                if (vars->level == 0) {
                    moby_play_sound(1, 0, disc);
                    vec_reflect(vars, vars, &coll_result_00370A48.normal);
                } else if (vars->level == 1) {
                    moby_play_sound(1, 0, disc);
                    vec_reflect(vars, vars, &coll_result_00370A48.normal);
                    speed = vec_length(vars);
                    n = ball_damage(&disc->pos, 1, 10.0f, hero_00370A48.p25C0, 0);
                    for (i = 0; i < n; i++) {
                        u8 *t = ball_touched_mobys[i];
                        u8 *r = moby_damage_record(t);
                        if (t != hero_00370A48.p25C0 && t != 0 && t[0x20] != 0xFE && t[0x20] != 0xFD &&
                            *(u8 **)(t + 0x24) != 0 && (*(u8 **)(t + 0x24))[0x46] == 5 &&
                            (*(u16 *)(t + 0x34) & 0x1000) && r != 0 && 0.0f < *(f32 *)r &&
                            !(*(u16 *)(t + 0x34) & 2)) {
                            vu0_v4 d110;
                            target_mark_draw(&work_vec, t, 0);
                            vec_sub_ab(&d110, &work_vec, &disc->pos);
                            vec_set_length(vars, &d110, speed);
                            break;
                        }
                    }
                } else if (vars->level >= 2) {
                    DiscCollisionResult *h = &coll_result_00370A48;
                    if (h->hit == 0 || *(u8 **)(h->hit + 0x24) == 0 || (*(u8 **)(h->hit + 0x24))[0x46] != 5) {
                        moby_play_sound(1, 0, disc);
                        vec_reflect(vars, vars, &h->normal);
                    } else {
                        r = moby_damage_record(h->hit);
                        if (r != 0) {
                            if (r[9] == 0) {
                                moby_play_sound(3, 0, disc);
                            } else if (r[9] == 1) {
                                moby_play_sound(2, 0, disc);
                            }
                        } else {
                            moby_play_sound(1, 0, disc);
                        }
                    }
                    vars->skip_moby = coll_result_00370A48.hit;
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
                            blade_disc_spawn_00370A48((void *)vars->owner, &disc->pos, &work_vec, 0x10000, 0, vars->split_count,
                                              (s32)coll_result_00370A48.hit, (weapon_table_l01_00370A48 + disc_blade_weapon_row_index[0])->damage);
                        }
                        if (rand_below(split_odds) != 0) {
                            moby_set_state(disc, 1, -1);
                        }
                    }
                    old_speed = vec_length(vars);
                    count = ball_damage(&disc->pos, 1, 10.0f, hero_00370A48.p25C0, 0);
                    for (j = 0; j < count; j++) {
                        u8 *t = ball_touched_mobys[j];
                        u8 *r = moby_damage_record(t);
                        if (t != hero_00370A48.p25C0 && t != 0 && t[0x20] != 0xFE && t[0x20] != 0xFD &&
                            *(u8 **)(t + 0x24) != 0 && (*(u8 **)(t + 0x24))[0x46] == 5 &&
                            (*(u16 *)(t + 0x34) & 0x1000) &&
                            target_claimed_free(vars->owner, t) != 0 && r != 0 && 0.0f < *(f32 *)r &&
                            !(*(u16 *)(t + 0x34) & 2)) {
                            vu0_v4 d110;
                            target_claim(vars->owner, t, 500);
                            target_mark_draw(&work_vec, t, 0);
                            vec_sub_ab(&d110, &work_vec, &disc->pos);
                            vec_set_length(vars, &d110, old_speed);
                            vars->target = 0;
                            break;
                        }
                    }
                }
                work_vec = *(vu0_v4 *)&coll_result_00370A48.pos;
                disc_blade_glance_sparks(disc, &work_vec);
                disc->vC0 = vars->velocity;
                vec_set_length(&disc->vC0, &disc->vC0, 1.0f);
                vec3_cross(&disc->vE0, hero_00370A48.p25C0 + 0xD0, &disc->vC0);
                vec3_cross(&disc->vD0, &disc->vC0, &disc->vE0);
                *(Q_00370A48 *)&vars->flat_velocity = *(Q_00370A48 *)&vars->velocity;
                if (level_custom_gravity != 0 || hero_00370A48.h368 != 0) {
                    vu0_v4 d110;
                    vu0_v4 d120;
                    gravity_up(hero_00370A48.x80, &d110);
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
                probe.b18 = 0;
                probe.b19 = 1;
                probe.h1A = disc->hAA;
                ball_damage(&disc->pos, 0, 1.0f, disc, &probe);
                }
            } else {
                DiscDamageRecord probe;
                work_vec = vars->velocity;
                vec_scale(&work_vec, &work_vec, 3.0f);
                work_vec.w = 5627.9248f;
                damage_info_fill(&probe, disc, vars->damage_flags, vars->damage, &work_vec);
                probe.b18 = 0;
                probe.b19 = 1;
                probe.h1A = disc->hAA;
                if (coll_line(&old_pos, &disc->pos, 2, vars->skip_moby, 0) != 0) {
                    vec_reflect(vars, vars, &coll_result_00370A48.normal);
                } else if (ball_damage(&disc->pos, 0, 1.0f, disc, &probe) != 0) {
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
        clear_moby_transform_history(vars->x20);
        if (vars->level >= 4) {
            disc_blade_high_level_disc_count = disc_blade_high_level_disc_count - 1;
            explosion_spawn(&disc->pos, 0, 1, 1, 1, 10, 0, 0, 0.5f, 0.0f,
                              (weapon_table_l01_00370A48 + disc_blade_weapon_row_index[0])->damage * 0.5f, 4.0f, 0, 0, 0, 0, 0, 0,
                              0x10000, 0, 0x384EFF, 0x33FF, 0x404FFF, 0x20FF, 0x8FFF, 0x30FF, 0x7F60A0FF,
                              0x280000FF, 0x30FF, 0);
        } else if (vars->level == 3) {
            explosion_spawn(&disc->pos, 1, 25, 20, 20, 20, 45, 0, 0.5f, 0.0f,
                              (weapon_table_l01_00370A48 + disc_blade_weapon_row_index[0])->damage * 0.5f, 4.0f, 1, 1, 0, 0, 1, 0,
                              0x10000, 0, 0xF78E38, 0xF76300, 0xFF7F40, 0xFF2000, 0xFF8F00, 0xFF6430,
                              0x7FFFA060, 0x28FF0000, 0xFF6430, 0);
        } else if (vars->level == 2) {
            explosion_spawn(&disc->pos, 0, 1, 1, 1, 20, 0, 1, 0.3f, 0.0f, 0.0f, 0.0f, 0, 1, 0, 0, 0, 0,
                              0x10000, 0, 0xF78E38, 0xF76300, 0xFF7F40, 0xFF2000, 0xFF8F00, 0xFF6430,
                              0x7FFFA060, 0x28FF0000, 0xFF6430, 0);
        } else {
            explosion_spawn(&disc->pos, 0, 1, 1, 1, 20, 0, 1, 0.3f, 0.0f, 1.0f, 0.75f, 0, 1, 0, 0, 0, 0,
                              0x10000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF,
                              0x280000FF, 0x3064FF, 0);
        }
        moby_play_sound(4, 0, disc);
        target_claims_release(vars->owner);
        if (vars->sound_slot != -1) {
            sound_slot = sound_slots_base + vars->sound_slot * 0x80;
            if (*(u8 **)(sound_slot + 0xDC) == disc && sound_slot[0xD0] != 0) {
                sound_stop(vars->sound_slot);
            }
        }
        vars->sound_slot = -1;
        projectile_curve_release(vars->curve_slot);
        moby_remove(disc);
        return;
    }
    }
    L.b = disc->pos;
    L.b.w = 0.5f;
    if (sphere_frustum_classify(&L.b, 96.0f) > 0) {
        draw_callback_add(disc_blade_sprites_draw_00370A48, disc);
        L.c = disc->pos;
        disc_blade_smoke_trail((u8 *)disc, &L.c, &old_pos);
    }
    if (vars->level > 0 && disc != 0 && disc->state != 0xFE && disc->state != 0xFD && !(disc->h34 & 2)) {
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
    disc->vC0.w = 0;
    disc->vD0.w = 0;
    disc->vE0.w = 0;
    disc->vF0.w = 0;
}
/* localdecomp:end func_L01_00370A48 */

/* localdecomp:start func_L01_00371C98 */
/* Puts a Disc Blade disc into state 1, so that its next update bursts and removes it. */
void blade_disc_end(u8 *disc) {
    disc[0x20] = 1;
}
/* localdecomp:end func_L01_00371C98 */

/* localdecomp:start func_L01_00371CA8 */
#include "vu0.h"
extern vu0_v4 camera_position;
extern u8 zero_vector[8];
/* Effects where a Disc Blade disc glances off something: glares below level 2, and from level 2
   (the stored level value) streaks, sparkles and bursts, recolored from level 4. */
void disc_blade_glance_sparks(u8 *disc, vu0_v4 *hit_pos)
{
    extern f32 rand_range(f32, f32);
    extern void vec_set_length(void *, void *, f32);
    extern s32 rand_int(s32, s32);
    extern void particle_spawn_glare(void *, void *, s32, f32);
    extern void rand_direction(void *, f32, f32);
    extern void particle_spawn_moving_ray(void *, void *, s32, u32, u32, s32, s32, f32, f32, f32, f32);
    extern u8 *particle_spawn_sparkle(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);
    extern void particle_spawn_burst(void *, s32, f32, f32, s32, s32, s32, void *, s32, s32, s32, s32);
    vu0_v4 velocity, to_camera;
    s32 i, j;

    if (*(s32 *)(*(u8 **)(disc + 0x68) + 0x2D4) < 2) {
        vec_sub_ba(&velocity, &camera_position, hit_pos);
        vec_set_length(&velocity, &velocity, rand_range(0.1f, 0.2f));
        for (i = 0; i < 15; i++) {
            velocity.x += rand_range(-0.05f, 0.05f);
            velocity.y += rand_range(-0.05f, 0.05f);
            velocity.z += rand_range(-0.05f, 0.05f);
            particle_spawn_glare(disc + 0x10, &velocity, (rand_int(25, 40) * 5 + 2) / 6, 0.00584f);
        }
    } else {
        u32 streak_color, sparkle_color_a, sparkle_color_b, streak_end_color;
        f32 f, zero, g;
        streak_color = 0x80804020;
        streak_end_color = 0xFF0000;
        sparkle_color_a = 0xBF804020;
        sparkle_color_b = 0xBF604020;
        if (*(s32 *)(*(u8 **)(disc + 0x68) + 0x2D4) >= 4) {
            streak_color = 0x80204080;
            streak_end_color = 0xFF;
            sparkle_color_a = 0xBF2040FF;
            sparkle_color_b = 0xBF2040FF;
        }
        for (j = 0; j < 10; j++) {
            rand_direction(&velocity, 0.10000001f, 0.20000002f);
            particle_spawn_moving_ray(disc + 0x10, &velocity, (rand_int(15, 25) * 5 + 2) / 6, streak_color, streak_end_color, 0, 0, 0.1f, 0.25f, 0.9f, 0.5f);
        }
        vec_sub_ba(&to_camera, &camera_position, disc + 0x10);
        vec_set_length(&to_camera, &to_camera, 0.4f);
        f = 0.1f;
        zero = 0.0f;
        vec_add_ba(&velocity, disc + 0x10, &to_camera);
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
typedef int u128_372128 __attribute__((mode(TI)));
typedef struct {
    u8 pad_0[0x18C];
    s32 first_drawn;           /* 0x18C: set once rotation is kept */
    u128_372128 places[8];     /* 0x190: the ring of kept places */
    u128_372128 turns[8];      /* 0x210: each place's turn */
    u128_372128 rotation;      /* 0x290: the disc's rotation at its first draw */
    u8 trail[0x2C0 - 0x2A0];   /* 0x2A0: the trail's own state */
    s32 count;                 /* 0x2C0: places kept */
    s32 newest;                /* 0x2C4: the newest place's slot */
    f32 share;                 /* 0x2C8: share of the frames to the next kept place */
    u8 pad_2CC[0x2D4 - 0x2CC];
    s32 level;                 /* 0x2D4: the gun's level, 1 = V2 */
} DiscRibbonVars;
typedef struct {
    u8 pad_0[0x10];
    u128_372128 position;
    u8 pad_20[0x68 - 0x20];
    DiscRibbonVars *vars;
    u8 pad_6C[0xF0 - 0x6C];
    u128_372128 rotation;
} DiscRibbonMoby;

extern void matrix_from_angles_xyz(u128_372128 *out, u128_372128 *angles);
extern void fx_trail(void *trail, s32 kind, u128_372128 *places, u128_372128 *turns,
                              s32 newest, s32 count, u32 head_colour, u32 tail_colour, f32 share,
                              s32 texture);

/* disc_blade_ribbon_draw: the Disc Blade's ribbon trail from V2: keeps the disc's place and turn
   in the ring and draws it with fx_trail, its colours by level */
void disc_blade_ribbon_draw(DiscRibbonMoby *disc) {
    DiscRibbonVars *vars = disc->vars;
    u32 head_colour;
    u32 tail_colour;
    s32 texture;

    if (vars->first_drawn != 0) {
        matrix_from_angles_xyz(&vars->turns[vars->newest], &vars->rotation);
    } else {
        matrix_from_angles_xyz(&vars->turns[vars->newest], &disc->rotation);
        vars->rotation = disc->rotation;
        vars->first_drawn = 1;
    }
    (&vars->places[0])[vars->newest] = disc->position;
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
typedef struct {
    u8 pad_0[0x10];
    u8 position[0x10];
    u8 pad_20[0x68 - 0x20];
    DiscSpritesVars *vars;
} DiscSpritesMoby;

extern s32 disc_blade_sprite_texture;
__asm__(".extern D_L01_001DD9A8, 4");
extern f32 disc_blade_sprite_roll_degrees;
__asm__(".extern D_L01_001DD9BC, 4");
extern f32 disc_blade_sprite_core_size;
__asm__(".extern D_L01_001DD9C0, 4");
extern f32 disc_blade_sprite_glow_size;
__asm__(".extern D_L01_001DD9C4, 4");

extern f32 angle_add(f32 a, f32 b);
extern f32 rand_angle(void);
extern void fx_billboard(void *v, s32 id, u32 col, s32 e, f32 a, f32 b, f32 c);

/* disc_blade_sprites_draw: the Disc Blade's disc draws, to V4, added billboards of textures 57, 49
   and 47 on it, rolled by a turning phase */
void disc_blade_sprites_draw(DiscSpritesMoby *disc) {
    DiscSpritesVars *vars = disc->vars;
    u32 colour_a = 0x207F7F7F;  /* grey 0x7F at 0x20 */
    u32 colour_b = 0x10007FFF;  /* (0xFF, 0x7F, 0) at 0x10 */
    f32 phase;

    phase = angle_add(vars->phase, disc_blade_sprite_roll_degrees * 0.01745329238474369f);
    vars->phase = phase;
    if ((u32)(vars->level - 2) < 2) {
        colour_a = 0x20FF2020;  /* V3-V4 (0x20, 0x20, 0xFF) */
        colour_b = 0x10FF7F00;  /* V3-V4 (0, 0x7F, 0xFF) */
    }
    if (vars->level < 4) {
        fx_billboard(disc->position, disc_blade_sprite_texture, colour_a, 1, disc_blade_sprite_glow_size, 0.0799999982118f,
                      angle_add(-vars->phase * 1.5f, 0.0f));
        fx_billboard(disc->position, disc_blade_sprite_texture, colour_a, 1, disc_blade_sprite_glow_size, 0.0799999982118f,
                      vars->phase * 0.5f);
        fx_billboard(disc->position, disc_blade_sprite_texture, colour_a, 1, disc_blade_sprite_glow_size, 0.0799999982118f,
                      angle_add(vars->phase * 2.5f, 0.0f));
        fx_billboard(disc->position, 0x31, colour_b, 1, 0.36000001430511475f, 0.0799999982118f,
                      vars->phase * 0.5f);
        fx_billboard(disc->position, 0x31, colour_b, 1, 0.36000001430511475f, 0.0799999982118f,
                      vars->phase * -0.5f);
        fx_billboard(disc->position, 0x2F, 0x507F7F7F, 1, disc_blade_sprite_core_size, 0.0799999982118f,
                      rand_angle());
    }
}
/* localdecomp:end func_L01_00372240 */

/* localdecomp:start func_L01_00372430 */
#include "vu0.h"
typedef struct { u8 pad0[0x2D4]; s32 level; } DiscSmokeVars;
extern u8 *particle_type_textures_00372430[];
extern u8 *sparkle_textures[];
extern f32 hero_gravity_down[];
/* Disc Blade smoke trail below level 4: dark smoke spaced every 0.1 units along the disc's path
   this frame, and about every other frame a fire puff thrown back from it. */
void disc_blade_smoke_trail(u8 *disc, vu0_v4 *new_pos, vu0_v4 *old_pos) {
    extern f32 vec_length(void *);
    extern void vec_set_length(void *, void *, f32);
    extern f32 rand_range_signed(f32, f32);
    extern f32 rand_range(f32, f32);
    extern void vec_scale(void *, void *, f32);
    extern s32 rand_int(s32, s32);
    extern u8 func_0013D3E0(void);
    extern u8 *particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
    extern s32 rand_below(s32);
    extern void vec_jitter(void *, f32);
    extern u8 *particle_spawn_fire_puff(void *, void *, s32, s32, s32, s32, s32, s32, s32, f32);
    s32 roll;
    s32 color_a=0x407FFF, color_b=0x4040FF;
    vu0_v4 end=*new_pos;
    vu0_v4 start=*old_pos;
    vu0_v4 velocity, position, step, puff_velocity;
    DiscSmokeVars *vars=*(DiscSmokeVars **)(disc+0x68);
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
            u8 *particle;
            roll=rand_range_signed(1.0f,3.0f);
            {f32 sp_=rand_range(0.1f,0.2f); vec_scale(&velocity,hero_gravity_down,-(sp_*0.020000001415610313f));}
            life=rand_int(3,6);
            if (func_0013D3E0()&2) {alpha=64;colour=color_a;}
            else {alpha=96;colour=color_b;}
            particle=particle_spawn_ember(&position,&velocity,(life*5+2)/6,alpha,colour,roll,63000.00390625f,10000.0f,1.0f,0.0f,0.0f);
            vec_add_ab(&position,&position,&step);
            if (particle) {
                particle[2]=*particle_type_textures_00372430[23];
                particle[3]=alpha==64?0x48:0x44;
            }
        }
    }
    {
        s32 color_a=0x7F407FFF,color_b=0x7F80DFFF,alpha=255;
        if ((u32)(vars->level-2)<2) {color_a=0x7FFF7F40;color_b=0x7FFFDF80;alpha=0xFF0000;}
        if (vars->level<4 && rand_below(2)) {
            s32 colour;
            u8 *particle;
            vec_scale(&puff_velocity,vars,-0.04000000283122063f);
            vec_jitter(&puff_velocity,0.12000000476837158f);
            puff_velocity.z+=0.06000000238418579f;
            colour=rand_below(2)?color_a:color_b;
            particle=particle_spawn_fire_puff(disc+0x10,&puff_velocity,colour,alpha,rand_int(8,17),0,-1,-1,0,94500.0f);
            if (particle) {
                *(f32 *)(particle+0x2C)=0.002400000113993883f;
                particle[2]=*sparkle_textures[0];
            }
        }
    }
}
/* localdecomp:end func_L01_00372430 */

/* localdecomp:start func_L01_003727B8 */
typedef struct {
    u8 pad_0[0x20];
    s32 timer;                 /* 0x20: frames to the next phase */
    s32 has_landing;           /* 0x24 */
    s32 w28;                   /* 0x28: 1 once the glove is ready */
} HoloGloveVars;
typedef struct {
    u8 pad_0[0x20];
    u8 phase;                  /* 0x20: 0 start, 1 ready, 2 throwing, 3 wait */
    u8 pad_21[0x31 - 0x21];
    u8 level_flag;             /* 0x31 */
    u8 pad_32[0x68 - 0x32];
    HoloGloveVars *vars;    /* 0x68 */
    u8 pad_6C[0x7C - 0x6C];
    s16 bangles;               /* 0x7C: the glove's bangles by level */
} HoloGloveMoby;
typedef struct { u8 pad[0x5C]; u8 *p5C; } HoloGloveTextures;

extern HoloGloveHero hero;
extern u8 *hero_pad;
extern u8 holo_glove_weapon_row_index[];
typedef struct { u8 pad_0; u8 kind; u8 pad_2[0xEE]; } HoloGloveWeaponRow;
extern HoloGloveWeaponRow weapon_table_l01[];
extern f32 game_camera[];
extern HoloGloveTextures particle_type_textures;
extern f32 D_L01_002F4D7C[];

extern void lob_velocity(void *out, void *in, s32 a, s32 b, f32 c, f32 d, f32 e, f32 f);
extern s32 timer_tick(s32 *);
extern f32 vec_length(void *);
extern void vec_set_length(void *dst, void *src, f32 s);
extern s32 holo_shield_slots_full(void);
extern s32 ammo_use(s32, s32);
extern void moby_play_sound(s32, s32, void *);
extern void hero_fire_anim(s32);
extern void holo_shield_spawn(f32, void *, void *, void *);
extern void hero_fire_stop(void);
extern s32 throw_landing_find(f32 h, void *a, void *b, void *c, void *d, void *e, s32 f, s32 g);
extern f32 fast_atan2(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 rand_range(f32, f32);
extern f32 angle_add(f32 a, f32 b);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 rand_int(s32, s32);
extern u8 *particle_spawn_sprite(void *a, void *b, s32 life, s32 colour, s32 c, s32 d, s32 e, f32 g, f32 h, f32 i, s32 f);
extern void holo_glove_marker_draw(u8 *moby);
extern void draw_callback_add_003727B8(void *, u8 *);

/* Update for the Holo Shield Glove: previews where the shield would land, throws it when fire is
   pressed (sound 2), or plays sound 1 without ammo and sound 3 when four shields are already out
   or the landing spot is too steep. Puffs sparks at the hand. */
void holo_glove_update(HoloGloveMoby *glove)
{
    HoloGloveVars *vars = glove->vars;
    f32 points[20];
    f32 *throw_velocity;
    s32 can_throw;
    u8 kind;
    HoloGloveWeaponRow *row;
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
    if (glove->level_flag)
        D_L01_002F4D7C[0] = 0.10000000149011612f;
    can_throw = 1;
    if (hero.state == 0x1D) {
        if (timer_tick(&hero.aim_fire_wait) == 0)
            can_throw = 0;
    } else {
        hero.aim_fire_wait = 0x21;
    }
    row = weapon_table_l01 + holo_glove_weapon_row_index[0];
    kind = row->kind;
    if (kind == 3)
        glove->bangles = 7;
    if (kind == 2)
        glove->bangles = 3;
    else if (kind == 1)
        glove->bangles = kind;
    switch (glove->phase) {
    case 0:
        glove->phase = 1;
        vars->w28 = 1;
        vars->has_landing = 0;
    case 1:
        if ((*(s32 *)(hero_pad + 0x1A4) & hero.fire_button) ||
            ((*(s32 *)(hero_pad + 0x1A4) & 8) && hero.state == 0x1D)) {
            if (hero.no_firing == 0 && can_throw) {
                if (holo_shield_slots_full() || vars->w28 == 0) {
                    moby_play_sound(3, 0, glove);
                } else if (ammo_use(-1, 1)) {
                    moby_play_sound(2, 0, glove);
                    hero_fire_anim(-1);
                    glove->phase = 2;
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
            glove->phase = 3;
            vars->timer = 0x32;
        }
        break;
    case 3:
        if (timer_tick(&vars->timer))
            glove->phase = 1;
        break;
    }
    if (glove->phase == 3)
        return;
    if (holo_shield_slots_full())
        return;
    vars->has_landing = throw_landing_find(0.004399999976158142f, &points[0], throw_velocity, vars, (u8 *)vars + 0x10, 0, 0, 0);
    moby_point_position((s32)glove, 1, &points[8]);
    for (i = 3; i >= 0; i--) {
        bearing = fast_atan2(hero.x - game_camera[0x50], hero.y - game_camera[0x51]);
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
            u8 *spark = particle_spawn_sprite(&points[12], &points[16], life, 0x804020, rand_int(-2, -4), 0x7F, 0,
                                         46200.0f, 16800.0f, 0.000800000037997961f, 0);
            if (spark)
                spark[2] = particle_type_textures.p5C[0];
        }
    }
    draw_callback_add_003727B8(holo_glove_marker_draw, (u8 *)glove);
}
/* localdecomp:end func_L01_003727B8 */

/* localdecomp:start func_L01_00372CE8 */
extern void moby_point_position(s32, s32, void *);
extern void landing_marker_draw(u8 *, u8 *, s32, s32, f32);


extern LandingMarkerColours holo_marker_steep_colours[];
extern void gravity_up(void *a, void *b);
extern f32 vec3_dot(void *a, void *b);
extern f32 angle_add(f32 a, f32 b);
extern s32 hero_ground_carry_check(void);
extern void vec_copy_unless_flag(void *a, void *b);
extern void fx_billboard(void *v, s32 id, u32 col, s32 e, f32 a, f32 b, f32 c);
extern f32 rand_angle(void);

/* Draw callback for the Holo Shield Glove: records whether the landing spot is level enough,
   draws the landing marker (in other colors when it is not), and layers spinning glow sprites on
   the glove. */
void holo_glove_marker_draw(u8 *moby) {
    u8 up_dir[16];
    LandingMarkerColours steep_colors;
    f32 glove_pos[4];
    HoloMarkerVars *vars = *(HoloMarkerVars **)(moby + 104);

    gravity_up(vars, up_dir);
    if (vec3_dot(vars->pos, up_dir) <= 0.9f) {
        vars->i40 = 0;
    } else {
        vars->i40 = 1;
    }
    steep_colors = holo_marker_steep_colours[0];
    if (vars->i36) {
        if (vars->i40) {
            ((void (*)(f32 s, void *a, void *b, void *c, s32 d))landing_marker_draw)(1.0f, vars, vars->pos, 0, 1);
        } else {
            ((void (*)(f32 s, void *a, void *b, void *c, s32 d))landing_marker_draw)(1.0f, vars, vars->pos, &steep_colors, 1);
        }
    }
    ((void (*)(void *a, s32 b, void *c))moby_point_position)(moby, 1, glove_pos);
    vars->sprite_spin = angle_add(vars->sprite_spin, 0.017453292f);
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
struct HoloPulseMoby;
void holo_pulse_draw(struct HoloPulseMoby *);
/* Update for the Ultrashield's pulse. Its head speeds up every frame and stops at the first
   thing it meets; from frame 15 the tail catches up, the damage fades from frame 32, and at
   frame 38 it is removed. */
void holo_pulse_update(u8 *pulse) {
    extern f32 rand_angle(void);
    extern u8 *particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
    extern void vec_set_length(void *, void *, f32);
    extern f32 vec_distance_xy(void *, void *);
    extern void damage_info_fill(void *, void *, s32, f32, void *);
    extern s32 coll_line(void *, void *, s32, void *, void *);
    extern void draw_callback_add_00372F78(void (*)(struct HoloPulseMoby *), u8 *);
    extern s32 moby_is_triggered(void *);
    extern void holo_pulse_hit_burst(void *, s32);
    extern void moby_set_triggered(void *, s32);
    extern void moby_remove(u8 *);
    extern void holo_pulse_expire_stub(void *);
    vu0_v4 previous_pos, velocity;
    u8 damage_record[0x30];
    vu0_v4 behind_head, tail_step;
    u8 *vars = *(u8 **)(pulse + 0x68);
    f32 damage = *(f32 *)(vars + 0x3C);
    vu0_v4 *hit_point;
    s32 hit;
    s32 roll;
    *(f32 *)(vars + 0x38) += 1.0f;
    if (*(f32 *)(vars + 0x38) > 32.0f) damage *= 1.0f - (*(f32 *)(vars + 0x38) - 32.0f) / 6.0f;
    if (*(f32 *)(vars + 0x38) > 2.0f) previous_pos = *(vu0_v4 *)(vars + 0x10);
    else previous_pos = *(vu0_v4 *)vars;
    roll = (s32)rand_angle();
    particle_spawn_ember(vars + 0x10, zero_vector, 3, 96, 0xFF1010, roll, 210000.0f, 200.0f, 0.95f, 0.0f, 0.0f);
    if (*(f32 *)(vars + 0x38) < 15.0f) {
        *(f32 *)(vars + 0x34) += 0.50000006f;
        vec_set_length((f32 *)(vars + 0x10), (f32 *)(vars + 0x20), *(f32 *)(vars + 0x34));
        vec_set_length((f32 *)&velocity, (f32 *)(vars + 0x20), 0.08000000566244125f);
        damage_info_fill(damage_record, pulse, 0x10000, damage, &velocity);
        *(u8 **)(damage_record + 0x10) = pulse;
        *(u16 *)(damage_record + 0x1A) = *(u16 *)(pulse + 0xAA);
        vec_add_ba(vars + 0x10, vars, vars + 0x10);
        vec_set_length((f32 *)&behind_head, (f32 *)(vars + 0x20), -0.50000006f);
        vec_add_ab(&behind_head, &behind_head, vars + 0x10);
        hit = coll_line(vars + 0x10, &previous_pos, 16, *(void **)(pulse + 0xB8), damage_record);
        if (hit) {
            CollisionResult *collision = &coll_result;
            if (collision->hit == *(void **)(pulse + 0xB8)) goto first_continue;
            {
                hit_point = &collision->pos;
                *(vu0_q *)(vars + 0x10) = *(vu0_q *)hit_point;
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
    } else if (*(f32 *)(vars + 0x38) < 38.0f) {
        if (0.50000006f < vec_distance_xy(vars, vars + 0x10)) {
            *(f32 *)(vars + 0x34) += 0.50000006f;
            vec_set_length((f32 *)(vars + 0x10), (f32 *)(vars + 0x20), *(f32 *)(vars + 0x34));
            vec_set_length((f32 *)&velocity, (f32 *)(vars + 0x20), 0.08000000566244125f);
            damage_info_fill(damage_record, pulse, 0x10000, damage, &velocity);
            *(u16 *)(damage_record + 0x1A) = *(u16 *)(pulse + 0xAA);
            vec_add_ba(vars + 0x10, vars, vars + 0x10);
            vec_set_length((f32 *)&behind_head, (f32 *)(vars + 0x20), -0.50000006f);
            vec_add_ab(&behind_head, &behind_head, vars + 0x10);
            hit = coll_line(vars + 0x10, &previous_pos, 16, pulse, damage_record);
            {
                u8 *hit_moby;
                if (hit) {
                    CollisionResult *collision = &coll_result;
                    hit_moby = collision->hit;
                    if (hit_moby != *(u8 **)(pulse + 0xB8) && (hit_moby == 0 || *(s16 *)(hit_moby + 0xAA) != 0x1625)) {
                        hit_point = &collision->pos;
                        *(vu0_q *)(vars + 0x10) = *(vu0_q *)hit_point;
                        if (!moby_is_triggered(pulse)) {
                            holo_pulse_hit_burst(hit_point, 20);
                            moby_set_triggered(pulse, 1);
                        }
                        moby_remove(pulse);
                        return;
                    }
                }
            }
            vec_set_length((f32 *)&tail_step, (f32 *)(vars + 0x20), 1.0000001f);
            vec_add_ab(vars, vars, &tail_step);
            draw_callback_add_00372F78(holo_pulse_draw, pulse);
        }
    } else {
        holo_pulse_expire_stub(vars + 0x10);
        moby_remove(pulse);
    }
}
/* localdecomp:end func_L01_00372F78 */

/* localdecomp:start func_L01_00373368 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec_373368;
typedef struct {
    Vec_373368 start;
    Vec_373368 pos_10;
    Vec_373368 target;
    u8 pad_30[0x34 - 0x30];
    f32 speed;
    f32 age;
    f32 damage;
} HoloPulseVars;
typedef struct HoloPulseMoby {
    u8 pad_0[0x10];
    Vec_373368 position;
    s8 state;
    u8 pad_21[0x30 - 0x21];
    u8 unk_30;
    u8 unk_31;
    u16 unk_32;
    u8 pad_34[0x38 - 0x34];
    long unk_38;
    u8 pad_40[0x68 - 0x40];
    HoloPulseVars *vars;
    u8 pad_6C[0xB8 - 0x6C];
    struct HoloPulseMoby *owner;
} HoloPulseMoby;

extern void *moby_spawn(s32 class_id, s32 flags);

/* holo_pulse_spawn: spawns the Ultrashield's pulse (class 0x1869) from shield, for damage,
   leaving from start toward target */
HoloPulseMoby *holo_pulse_spawn(HoloPulseMoby *shield, Vec_373368 *from, Vec_373368 *to, f32 damage) {
    Vec_373368 start = *from;
    Vec_373368 target = *to;
    HoloPulseMoby *pulse = moby_spawn(0x1869, 0x80);

    if (pulse != 0) {
        HoloPulseVars *vars;

        pulse->unk_30 = 0xFF;
        pulse->unk_32 = 0xFF;
        pulse->unk_31 = 1;
        pulse->state = 0;
        pulse->owner = shield;
        vars = pulse->vars;
        pulse->unk_38 = shield->unk_38;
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
void holo_pulse_draw(HoloPulseMoby *pulse) {
    extern void holo_pulse_beam_draw(HoloPulseMoby *, Vec_373368 *);
    Vec_373368 tail=pulse->vars->start;
    holo_pulse_beam_draw(pulse,&tail);
}
/* localdecomp:end func_L01_00373410 */
