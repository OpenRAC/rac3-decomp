#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/pad.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/shared_weapons_records.h"
#include "structs/sound.h"
#include "structs/weapons_types.h"

/*
 * NTSC-U version of `shock_blaster_update`: uses the 60 Hz charge, cooldown and particle timers.
 * Both writes to the effect timer use its full address here.
 */
/* localdecomp:start func_L01_0036A790 */
#include "vu0.h"
typedef struct {
    f32 cooldown;
    s16 sound_delay;
    s16 fire_delay;
    s16 muzzle_frames;
    s16 beam_frames;
    f32 angle;
    vu0_v4 pos10;
    f32 muzzle_fade_step;
    f32 beam_fade_step;
    f32 angle2;
    f32 angle3;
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
typedef struct {
    u8 unk_00;
    u8 kind;
    u8 unk_02[0x22];
    s32 unk_24;
    u8 unk_28[0x50 - 0x28];
    f32 unk_50;
    u8 unk_54[0x6C - 0x54];
    f32 damage;
    u8 unk_70[0xF0 - 0x70];
} ShockBlasterWeaponRow;
extern struct Hero D_001A4BE0_0036A790;
extern struct Pad *D_001D52FC_0036A790;
extern ShockBlasterWeaponRow D_L01_002C5640_0036A790[];
extern u8 item_weapon_rows_us[];
extern u8 item_flags_us[];
extern s32 D_L01_001D6694_36A790;
__asm__(".extern D_L01_001D6694_36A790, 4");
extern s32 D_L01_001D6694_0036A790;
extern s32 level_current_us;
extern s32 challenge_current_index_us;
__asm__(".extern D_L01_001D7BE0, 4");
extern u8 D_L01_001D66B0_0036A790[8];
extern ShockChargeTextures D_L01_00221118_0036A790;
extern u8 sound_slots_base_us[];
extern u8 shock_blaster_rumble_pattern_us[];
extern u8 *ball_touched_mobys_us[];
extern vu0_v4 D_L01_001E2A60_0036A790[];
typedef struct {
    u8 unk_00[0x20];
    f32 unk_20;
    u8 unk_24[4];
    s32 unk_28;
    s32 unk_2C;
    f32 unk_30;
    u8 unk_34[4];
    s32 unk_38;
} CameraShake;
extern CameraShake D_L01_001E2AC0_0036A790;
extern s32 shock_blaster_dry_fire_pending_us;
__asm__(".extern D_L01_001E1D94, 4");
extern s32 shock_blaster_ring_timer_us;
extern s32 D_L01_001E1D94_0036A790;
extern s32 D_L01_001E1D98_0036A790;
extern s32 shock_blaster_fire_delay_strong_us;
__asm__(".extern D_L01_001DD850, 4");
extern s32 D_L01_001DD854_0036A790;
__asm__(".extern D_L01_001DD854_0036A790, 4");
extern s32 D_L01_001DD858_0036A790;
__asm__(".extern D_L01_001DD858_0036A790, 4");
extern s32 D_L01_001DD85C_0036A790;
__asm__(".extern D_L01_001DD85C_0036A790, 4");
extern s32 shock_blaster_reticle_width;
__asm__(".extern D_L01_001DD860, 4");
extern s32 D_L01_001DD884_0036A790;
__asm__(".extern D_L01_001DD884_0036A790, 4");
extern s32 D_L01_001DD88C_0036A790;
__asm__(".extern D_L01_001DD88C_0036A790, 4");
extern s32 D_L01_001DD890_0036A790;
__asm__(".extern D_L01_001DD890_0036A790, 4");
extern f32 D_L01_001DD898_36A790;
__asm__(".extern D_L01_001DD898_36A790, 4");
extern f32 D_L01_001DD89C_36A790;
__asm__(".extern D_L01_001DD89C_36A790, 4");
extern f32 D_L01_001DD8A0_0036A790;
__asm__(".extern D_L01_001DD8A0_0036A790, 4");
extern f32 D_L01_001DD8A4_0036A790;


typedef struct {
    /* 0x00 */ u8 pad_00[0x98];
    /* 0x98 */ s32 unk_98;
} ShockBlasterUpdateArr60;


__asm__(".extern D_L01_001DD8A4_0036A790, 4");
/* Update for the Shock Blaster. Handles charging (from the second level up), the fire conditions
   and timers, then the shot itself: damage to mobys touching balls along the barrel and 23 short
   hitscan rays. */
void shock_blaster_update_us(struct Moby *moby)
{
    extern s32 timer_tick_short_us(s16 *);
    extern s32 fe_func_0038CAD0(s32 *);
    extern s32 moby_play_sound_us(s32, s32, void *);
    extern void hero_change_state_us(s32, s32);
    extern void timer_tick_seconds(void *);
    extern s32 crosshair_colour_us(f32, f32);
    extern void reticle_marker_add(s32, void *, s32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
    extern s32 ammo_get(s32);
    extern void moby_point_position_us(s32, s32, void *);
    extern s32 sound_slot_active_for_moby(void *, s32);
    extern s32 fe_func_00382498(s32, s32);
    extern u8 *particle_spawn_sprite_us(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
    extern s32 ammo_use(s32, s32);
    extern void hero_fire_anim_us(s32);
    extern s32 rumble_start(void *, s32);
    extern f32 rand_angle_us(void);
    extern void rumble_stop(s32, s32);
    extern void draw_callback_add(void *, void *);
    extern void shock_blaster_shot_draw_us(void *);
    extern void shock_blaster_charge_warp(s32);
    extern void shock_blaster_charge_rings(u8 *);
    extern void aim_at_target(void *, void *, void *, f32);
    extern void shock_blaster_muzzle_us(struct Moby *, vu0_v4 *);
    extern void fe_func_0038CE20(void *, void *, f32);
    extern s32 ball_damage_us(void *, s32, void *, s32, f32);
    extern void damage_queue(void *, void *);
    extern void weapon_shock_mod_us(void *, s32, void *);
    extern void vec_set_length_us(void *dst, void *src, f32 s);
    extern f32 rand_range_us(f32, f32);
    extern void vec_rotate_axis_us(void *, void *, void *, f32);
    extern void sound_stop_us(s32);
    extern u8 *shock_blaster_ray(u8 *, vu0_v4 *, vu0_v4 *, f32 *, f32);
    ShockBlasterDamage P;
    vu0_v4 V30, V40, V50;
    u8 *arr60[23];
    s32 arrC0[23];
    vu0_v4 V120, V130, V140, V150;
    ShockBlasterVars *vars = moby->pvar;
    s32 l;
    s32 can = 0, fire = 0, nhit = 0, count = 0;
    struct Moby *hit;
    f32 angle;

    if (moby->state == 0) {
        moby->state = 1;
        vars->muzzle_frames = 0;
        vars->beam_frames = 0;
        vars->rumble_slot = -1;
        vars->charge_sound_slot = -1;
        vars->charge_frames = 0;
        shock_blaster_ring_timer_us = 0;
    }
    if (D_L01_002C5640_0036A790[item_weapon_rows_us[0x27]].kind >= 2)
        item_flags_us[0x27] |= 0x20;
    if (D_L01_002C5640_0036A790[item_weapon_rows_us[0x27]].kind >= 3)
        item_flags_us[0x27] |= 2;
    if (D_L01_002C5640_0036A790[item_weapon_rows_us[0x27]].kind >= 2)
        *(s16 *)&moby->bangles = 3;
    else if (D_L01_002C5640_0036A790[item_weapon_rows_us[0x27]].kind == 1)
        *(s16 *)&moby->bangles = 2;
    if (D_001A4BE0_0036A790.lockon_target)
        D_001A4BE0_0036A790.aimed_target = D_001A4BE0_0036A790.lockon_target;
    if (D_L01_001DD88C_0036A790) {
        if (timer_tick_short_us(&vars->sound_delay)) {
            D_L01_001DD88C_0036A790 = 0;
            moby_play_sound_us(2, 0, moby);
        }
    }
    if (moby->state == 6) {
        if (fe_func_0038CAD0(&vars->recover_frames))
            moby->state = 1;
    }
    if (D_001A4BE0_0036A790.state == 1)
        hero_change_state_us(0x1D, 1);
    timer_tick_seconds(vars);
    if (D_001A4BE0_0036A790.state == 0x1D || D_001A4BE0_0036A790.look_cam_mode) {
        s32 id = crosshair_colour_us(0.949999988079071f, 150.0f);
        reticle_marker_add(0, moby, id, 0, 0x5B, -1, 4, 1.0f, DEG_TO_RAD(90.0f), 90.0f, 0.5f, 0.5f,
                          D_L01_001DD8A0_0036A790, D_L01_001DD8A4_0036A790);
    } else {
        D_001A4BE0_0036A790.crosshair_phase = 0;
        D_001A4BE0_0036A790.crosshair_alpha = 0;
    }
    {
        can = 1;
        if (D_001A4BE0_0036A790.state == 0x1D) {
            if (fe_func_0038CAD0(&D_001A4BE0_0036A790.aim_fire_delay) == 0)
                can = 0;
        } else
            D_001A4BE0_0036A790.aim_fire_delay = 0x28;
        if (D_001A4BE0_0036A790.state == 0x74) {
            vars->charge_frames = 0;
            vars->charged = 0;
        } else if (D_L01_001D6694_36A790) {
            vars->charge_frames = 0;
            vars->charged = 0;
        }

        if (D_L01_002C5640_0036A790[item_weapon_rows_us[0x27]].kind != 0) {
            if ((D_001D52FC_0036A790->held & D_001A4BE0_0036A790.item_slots[0].fire_button) && ammo_get(-1) &&
                !D_001A4BE0_0036A790.no_firing && !D_L01_001D6694_0036A790 &&
                D_001A4BE0_0036A790.state != 0x74) {
                if ((u32)vars->charge_frames < 0x14) {
                    fire = 1;
                } else {
                    fire = 0;
                }

                vars->charge_frames = vars->charge_frames + 1;
                moby_point_position_us((s32)moby, 0, &vars->pos10);
                if (sound_slot_active_for_moby(moby, vars->charge_sound_slot) == 0)
                    vars->charge_sound_slot = moby_play_sound_us(4, 4, moby);
                if (vars->charge_frames >= 0x4F) {
                    vars->charged = 1;
                    {
                        s32 i;
                        for (i = 0; i < 2; i++) {
                            s32 life = fe_func_00382498(10, 20);
                            u8 *p = particle_spawn_sprite_us(&vars->pos10, D_L01_001D66B0_0036A790, life, 0x965050,
                                                      fe_func_00382498(-1, -3), 0x40, 0, 0, 42000.0f,
                                                      178500.0f, -0.000277777785f);
                            if (p != 0)
                                p[2] = D_L01_00221118_0036A790.unk_1A0[fe_func_00382498(0, 3)];
                        }
                    }
                } else {
                    {
                        s32 j;
                        for (j = 0; j < 2; j++) {
                            s32 life = fe_func_00382498(10, 20);
                            u32 col = ((vars->charge_frames + 0x20) << 16) | 0x8000 | (0xFF - vars->charge_frames / 2);
                            u8 *p = particle_spawn_sprite_us(&vars->pos10, D_L01_001D66B0_0036A790, life, col,
                                                      fe_func_00382498(-1, -3), vars->charge_frames / 3, 0, 0, 21000.0f,
                                                      115500.0f, -0.000277777785f);
                            if (p != 0)
                                p[2] = D_L01_00221118_0036A790.unk_1A0[fe_func_00382498(0, 3)];
                        }
                    }
                }
            } else {
                if ((D_001D52FC_0036A790->pressed & D_001A4BE0_0036A790.item_slots[0].fire_button) && !ammo_get(-1))
                    moby_play_sound_us(3, 0, moby);
                if (vars->charge_frames >= 0x4F)
                    fire = 1;
                else
                    fire = 0;
                vars->charge_frames = 0;
                if (vars->charge_sound_slot != -1) {
                    struct SoundSlot *e = (struct SoundSlot *)(sound_slots_base_us + vars->charge_sound_slot * 128);
                    if (e->owner == moby && e->state != 0) {
                        sound_stop_us(vars->charge_sound_slot);
                    }
                }
                vars->charge_sound_slot = -1;
            }
        } else {
            if ((D_001D52FC_0036A790->held & D_001A4BE0_0036A790.item_slots[0].fire_button) ||
                ((D_001D52FC_0036A790->held & 8) && D_001A4BE0_0036A790.state == 0x1D))
                fire = 1;
            else
                fire = 0;
        }

        if (fire && !D_001A4BE0_0036A790.no_firing && moby->state == 1 && vars->cooldown == 0.0f &&
            D_001A4BE0_0036A790.item_slots[0].ticks >= 0x17 && can && !D_L01_001D6694_36A790 &&
            D_001A4BE0_0036A790.state != 0x74) {
            if (ammo_get(-1)) {
                if (D_001A4BE0_0036A790.body_moby->cur_seq ==
                        (D_L01_002C5640_0036A790 + item_weapon_rows_us[0x27])->unk_24 ||
                    D_001A4BE0_0036A790.state_type != 0 || D_001A4BE0_0036A790.gun_points_up != 0) {
                    vars->fire_delay = shock_blaster_fire_delay_strong_us;
                    vars->muzzle_frames = D_L01_001DD858_0036A790;
                    vars->beam_frames = shock_blaster_reticle_width;
                    vars->strong_shake = 1;
                } else {
                    vars->fire_delay = 2;
                    vars->muzzle_frames = D_L01_001DD854_0036A790;
                    vars->beam_frames = D_L01_001DD85C_0036A790;
                    vars->strong_shake = 0;
                }
                ammo_use(-1, 1);
                shock_blaster_dry_fire_pending_us = 1;
                hero_fire_anim_us(-1);
                vars->rumble_slot = rumble_start(shock_blaster_rumble_pattern_us, 0);
                moby->state = 2;
                vars->angle = rand_angle_us();
                if (vars->charged) {
                    shock_blaster_ring_timer_us = 0x14;
                    D_L01_001DD898_36A790 = 1.0f;
                    D_L01_001DD89C_36A790 = 1.0f;
                    D_L01_001E1D98_0036A790 = D_L01_001DD890_0036A790;
                } else {
                    shock_blaster_ring_timer_us = 0;
                    D_L01_001E1D98_0036A790 = 0;
                }
                vars->muzzle_fade_step = 1.0f / (f32)vars->muzzle_frames;
                vars->beam_fade_step = 1.0f / (f32)vars->beam_frames;
                vars->angle2 = rand_angle_us();
                vars->angle3 = rand_angle_us();
                vars->flash_frames = D_L01_001DD884_0036A790;
                vars->flash_fade_step = 1.0f / (f32)vars->flash_frames;
            } else {
                if ((D_001D52FC_0036A790->pressed & D_001A4BE0_0036A790.item_slots[0].fire_button) ||
                    D_L01_001E1D94_0036A790 == 1) {
                    moby_play_sound_us(3, 0, moby);
                    D_L01_001E1D94_0036A790 = 0;
                }
            }
            if (!(((D_001D52FC_0036A790->held & D_001A4BE0_0036A790.item_slots[0].fire_button) ||
                   ((D_001D52FC_0036A790->held & 8) && D_001A4BE0_0036A790.state == 0x1D)) &&
                  ammo_get(-1) && D_001A4BE0_0036A790.firing)) {
                if (vars->rumble_slot >= 0) {
                    rumble_stop(vars->rumble_slot, 0);
                    vars->rumble_slot = -1;
                }
            }
        }
        if (vars->fire_delay == 0) {
            timer_tick_short_us(&vars->beam_frames);
            timer_tick_short_us(&vars->muzzle_frames);
            fe_func_0038CAD0(&vars->flash_frames);
            if (vars->muzzle_frames != 0 || vars->beam_frames != 0)
                draw_callback_add(shock_blaster_shot_draw_us, moby);
        }
        if (fe_func_0038CAD0(&D_L01_001E1D98_0036A790) == 0)
            draw_callback_add(shock_blaster_charge_warp, moby);
        if (fe_func_0038CAD0(&shock_blaster_ring_timer_us) == 0) {
            if (shock_blaster_ring_timer_us >= 0x10) {
                D_L01_001DD898_36A790 = D_L01_001DD898_36A790 + 0.5f;
                D_L01_001DD89C_36A790 = D_L01_001DD89C_36A790 + 0.30000001192092896f;
            } else {
                D_L01_001DD898_36A790 = D_L01_001DD898_36A790 - 0.30000001192092896f;
                D_L01_001DD89C_36A790 = D_L01_001DD89C_36A790 - 0.20000000298023224f;
            }
            draw_callback_add(shock_blaster_charge_rings, moby);
        }
        if (moby->state == 2 || moby->state == 3) {
            if (timer_tick_short_us(&vars->fire_delay) != 0) {
                if ((u8 *)D_001A4BE0_0036A790.aimed_target) {
                    aim_at_target((u8 *)D_001A4BE0_0036A790.aimed_target, &vars->pos10,
                                      &D_001A4BE0_0036A790.aim_matrix[3], 1.0f);
                    D_001A4BE0_0036A790.aim_matrix[0] =
                        D_001A4BE0_0036A790.aim_matrix[3];
                }
                if (moby->state == 2) {
                    moby->state = 3;
                    moby_point_position_us((s32)moby, 0, &vars->pos10);
                    shock_blaster_muzzle_us(moby, &vars->pos10);
                    vars->shot_dir = D_001A4BE0_0036A790.aim_matrix[3];
                    draw_callback_add(shock_blaster_shot_draw_us, moby);
                    moby_play_sound_us(0, 0, moby);
                    if (vars->strong_shake) {
                        D_L01_001E2AC0_0036A790.unk_2C = 0;
                        D_L01_001E2AC0_0036A790.unk_20 = 0.09f;
                        D_L01_001E2AC0_0036A790.unk_28 = 0x1E;
                        D_L01_001E2AC0_0036A790.unk_38 = 0x1E;
                        D_L01_001E2AC0_0036A790.unk_30 = 0.09f;
                    } else {
                        D_L01_001E2AC0_0036A790.unk_2C = 0;
                        D_L01_001E2AC0_0036A790.unk_20 = 0.04f;
                        D_L01_001E2AC0_0036A790.unk_28 = 0x1E;
                        D_L01_001E2AC0_0036A790.unk_38 = 0x1E;
                        D_L01_001E2AC0_0036A790.unk_30 = 0.04f;
                    }

                } else {
                    moby->state = 6;
                    D_L01_001DD88C_0036A790 = 1;
                    vars->sound_delay = 0x32;
                    vars->recover_frames = 0x14;
                    P.flags = 0x10000;
                    P.unk_20 = 1;
                    P.unk_18 = 3;
                    P.unk_19 = 2;
                    P.unk_1A = *(u16 *)&((struct Moby *)moby)->oclass;
                    P.damage = (D_L01_002C5640_0036A790 + item_weapon_rows_us[0x27])->damage;
                    P.owner = (u8 *)moby;
                    if (vars->charged)
                        P.damage = P.damage * 3.0f;
                    {
                        for (l = 0;
                             l < 4 && (!((challenge_current_index_us >= 0 && challenge_current_index_us < 9) || level_current_us == 8 ||
                                         level_current_us == 0x1C || level_current_us == 0x16) ||
                                       l < 1);
                             l++) {
                            s32 k;
                            fe_func_0038CE20(&V30, &moby->matrix[1], (f32)(l + 1) * -1.350000023841858f);
                            vec_add_ab(&V30, &V30, (vu0_v4 *)&moby->position);
                            fe_func_0038CE20(&V40, moby->matrix, (f32)(l + 1) * -0.17499999701976776f);
                            vec_add_ab(&V30, &V30, &V40);
                            count = ball_damage_us(&V30, 1, (u8 *)D_001A4BE0_0036A790.body_moby, 0,
                                                     (f32)l * 0.25f + 1.5f);
                            for (k = 0; k < count; k++) {
                                if (ball_touched_mobys_us[k] != (u8 *)D_001A4BE0_0036A790.body_moby) {
                                    fe_func_0038CE20(&P, &moby->matrix[1], -1.75f);
                                    P.vec.w = 5627.9248046875f;
                                    damage_queue(ball_touched_mobys_us[k], &P);
                                    if ((D_L01_002C5640_0036A790 + item_weapon_rows_us[0x27])->kind != 0)
                                        weapon_shock_mod_us(ball_touched_mobys_us[k], 0x27, moby);
                                }
                            }
                        }
                    }
                    moby_point_position_us((s32)moby, 0, &V50);
                    if (D_001A4BE0_0036A790.gun_points_up == 1) {
                        fe_func_0038CE20(&V30, &moby->matrix[1], -1.0f);
                        fe_func_0038CE20(&V40, moby->matrix, -1.0f);
                    } else if (D_001A4BE0_0036A790.look_cam_mode == 1) {
                        V30 = D_L01_001E2A60_0036A790[0];
                        V40 = D_L01_001E2A60_0036A790[1];
                    } else {
                        V30 = D_001A4BE0_0036A790.aim_matrix[0];
                        V40 = D_001A4BE0_0036A790.aim_matrix[1];
                    }
                    vars->shot_dir = V30;
                    nhit = 0;
                    {
                        s32 n;
                        for (n = 0; n < 23; n++) {
                            arr60[n] = 0;
                            arrC0[n] = 0;
                        }
                    }
                    {
                        s32 o;
                        for (o = 0; o < 20; o++) {
                            vec_set_length_us(&V130, &V40, 1.0f);
                            vec_set_length_us(&V120, &vars->shot_dir, 1.0f);
                            angle = rand_range_us(0.0f, -17.0f) * DEG_TO_RAD(1.0f);
                            vec_rotate_axis_us(&V140, &V120, &V130, angle);
                            vec_rotate_axis_us(&V140, &V140, &V120,
                                             rand_range_us(-170.0f, 170.0f) * DEG_TO_RAD(1.0f));
                            fe_func_0038CE20(&V140, &V140, 32.0f);
                            vec_add_ab(&V150, &V50, &V140);
                            hit = (struct Moby *)shock_blaster_ray((u8 *)moby, (vu0_v4 *)&V50, (vu0_v4 *)&V150, (f32 *)&P,
                                                    angle);
                            if (hit) {
                                arrC0[nhit] = hit->collision;
                                arr60[nhit] = (u8 *)hit;
                                hit->collision = 0;
                                nhit++;
                            }
                        }
                    }
                    {
                        s32 q;
                        for (q = 0; q < 3; q++) {
                            vec_set_length_us(&V130, &V40, 1.0f);
                            vec_set_length_us(&V120, &vars->shot_dir, 1.0f);
                            vec_rotate_axis_us(&V140, &V120, &V130, -(DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME));
                            vec_rotate_axis_us(&V140, &V140, &V120,
                                             (f32)q * DEG_TO_RAD(20.0f) + -DEG_TO_RAD(20.0f));
                            fe_func_0038CE20(&V140, &V140, 32.0f);
                            vec_add_ab(&V150, &V50, &V140);
                            hit = (struct Moby *)shock_blaster_ray((u8 *)moby, (vu0_v4 *)&V50, (vu0_v4 *)&V150, (f32 *)&P,
                                                    -(DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME));
                            if (hit) {
                                arrC0[nhit] = hit->collision;
                                arr60[nhit] = (u8 *)hit;
                                hit->collision = 0;
                                nhit++;
                            }
                        }
                    }
                    {
                        s32 u;
                        for (u = 0; u < nhit; u++)
                            ((ShockBlasterUpdateArr60 *)arr60[u])->unk_98 = arrC0[u];
                    }
                    {
                        if ((D_L01_002C5640_0036A790 + item_weapon_rows_us[0x27])->kind == 0)
                            vars->cooldown = 1.0f / (D_L01_002C5640_0036A790 + item_weapon_rows_us[0x27])->unk_50;
                        else
                            vars->cooldown = 0.0f;
                    }

                    vars->charged = 0;
                    if (vars->charge_sound_slot != -1) {
                        struct SoundSlot *e = (struct SoundSlot *)(sound_slots_base_us + vars->charge_sound_slot * 128);
                        if (e->owner == moby && e->state != 0) {
                            sound_stop_us(vars->charge_sound_slot);
                        }
                    }
                    vars->charge_sound_slot = -1;
                }
            }
        }
    }
}
/* localdecomp:end func_L01_0036A790 */
