#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/pad.h"
#include "structs/shared_weapons_records.h"
#include "structs/sound.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/weapons_types.h"
#include "structs/gameplay_types.h"
#include "structs/weapon.h"

/*
 * NTSC-U version of `shock_cannon_update`: uses 60 Hz timers and per-frame constants. Keep the
 * trigger and release cases separate as in the Shock Blaster update.
 */
/* localdecomp:start func_L01_00385948 */
#include "vu0.h"

typedef struct {
    f32 timer;      /* 0x00 */
    s16 recover_frames;         /* 0x04 */
    s16 fire_delay;         /* 0x06 */
    s16 core_frames;         /* 0x08 */
    s16 ribbon_frames;         /* 0x0A */
    s32 charge;     /* 0x0C */
    vu0_v4 muzzle;  /* 0x10 */
    f32 core_frames_inv;        /* 0x20 */
    f32 ribbon_frames_inv;        /* 0x24 */
    f32 angle;        /* 0x28 */
    f32 angle2;        /* 0x2C */
    vu0_v4 aim_dir; /* 0x30 */
    s32 glow_frames;        /* 0x40 */
    f32 glow_frames_inv;        /* 0x44 */
    s32 unk_48;        /* 0x48 */
    s32 rumble;     /* 0x4C */
    u8 pad50[0x10]; /* 0x50 */
    s32 charged;    /* 0x60 */
    s32 sfx;        /* 0x64 */
    f32 angle3;        /* 0x68 */
} ShockCannonVars;


typedef struct {
    u8 pad0[0x20];
    f32 unk_20;
    u8 pad24[4];
    s32 unk_28;
    s32 unk_2C;
    f32 unk_30;
    u8 pad34[4];
    s32 unk_38;
} GameCameraShake;

typedef struct {
    vu0_v4 unk_00;
    vu0_v4 v1;
} CameraAxes;

extern u8 shock_cannon_weapon_row_us[];
extern s32 shock_cannon_ammo_us[];
extern u8 item_flags_us[];
extern Snd80 sound_slots_base_us[];
extern struct Hero D_001A4BE0_00385948;
extern struct Pad *hero_pad_us;
extern s32 level_current_us;
extern u8 zero_vector_us_l01[8];
extern s32 challenge_current_index_us;
__asm__(".extern D_L01_001D7BE0, 4");
extern s32 shock_cannon_standing_fire_delay_us;
__asm__(".extern D_L01_001DDDF0, 4");
extern s32 D_L01_001DDDF4_00385948;
__asm__(".extern D_L01_001DDDF4_00385948, 4");
extern s32 D_L01_001DDDF8_00385948;
__asm__(".extern D_L01_001DDDF8_00385948, 4");
extern s32 D_L01_001DDDFC_00385948;
__asm__(".extern D_L01_001DDDFC_00385948, 4");
extern s32 D_L01_001DDE00_00385948;
__asm__(".extern D_L01_001DDE00_00385948, 4");
extern s32 shock_cannon_glow_ticks_us;
__asm__(".extern D_L01_001DDE24, 4");
extern s32 shock_cannon_charged_warp_ticks_us;
__asm__(".extern D_L01_001DDE2C, 4");
extern f32 D_L01_001DDE44_00385948;
__asm__(".extern D_L01_001DDE44_00385948, 4");
extern f32 D_L01_001DDE48_00385948;
__asm__(".extern D_L01_001DDE48_00385948, 4");
extern f32 D_L01_001DDE50_00385948;
__asm__(".extern D_L01_001DDE50_00385948, 4");
extern f32 D_L01_001DDE54_00385948;
__asm__(".extern D_L01_001DDE54_00385948, 4");
extern f32 D_L01_001DDE60_00385948[2];
__asm__(".extern D_L01_001DDE60_00385948, 8");
extern s32 D_L01_001DFBC0_00385948;
extern s32 D_L01_001E1F20_00385948;
extern s32 D_L01_001E1F24_00385948;
extern s32 D_L01_001E1F3C_00385948;
extern u8 D_L01_001E1F50_00385948[8];
extern u8 shock_cannon_beam_end_us[8];
extern s32 D_L01_001E1F70[1];
extern s32 D_L01_001E1F74[1];
extern s32 shock_cannon_empty_click_armed_us;
extern CameraAxes D_L01_001E2A60_00385948;
extern GameCameraShake D_L01_001E2AC0_00385948;
extern struct Moby *ball_touched_mobys_us[];
extern ShockCannonUpdateParticleTextureTable D_L01_00221118_00385948;
extern u8 *hydra_glow_textures_us[];
extern vu0_v4 shock_cannon_lance_points_us[];
extern u8 D_L01_002B3C10_00385948[];
extern BeamRingParams D_L01_002B3C90_00385948;
extern struct WeaponRow D_L01_002C5640_00385948[];

extern void weapon_shock_mod_us(void *, s32, void *);
extern struct Moby *shock_cannon_ray_test(void *, void *, void *, void *, f32);
extern void shock_cannon_flash_draw(u8 *);
extern void shock_cannon_domes_draw(u8 *);
extern void shock_cannon_muzzle_burst_us(void *, void *);
extern void shock_cannon_shot_draw_us(void *);
extern void shock_cannon_warp(void *);
extern void shock_cannon_beam_draw(void);
extern s32 rumble_start(void *, void *);
extern void rumble_stop(s32, void *);
extern void reticle_marker_add(s32, void *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern s32 ball_damage_us(void *, s32, void *, void *, f32);
extern void frame_draw_callback_add(void *, void *);
extern s32 fe_func_0038CAD0(void *);
extern s32 timer_tick_short_us(void *);
extern void timer_tick_seconds(void *);
extern void fe_func_0038CDF8(void *, void *, void *, f32);
extern void fe_func_0038CE20(void *, void *, f32);
extern void vec_set_length_us(void *, void *, f32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern void moby_point_position_us(void *, s32, void *);
extern s32 fe_func_00382468(s32);
extern s32 fe_func_00382498(s32, s32);
extern f32 rand_range_us(f32, f32);
extern f32 rand_range_signed_us(f32, f32);
extern f32 rand_angle_us(void);
extern void rand_direction_us(void *, f32, f32);
extern void damage_queue(void *, void *);
extern void aim_at_target(void *, void *, void *, f32);
extern void particle_spawn_ray_us(void *, void *, s32, f32);
extern s32 sound_slot_active_for_moby(void *, s32);
extern void sound_stop_us(s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern s32 crosshair_colour_us(f32, f32);
extern void hero_fire_anim_us(s32);
extern void hero_change_state_us(s32, s32);
extern s32 ammo_use(s32, s32);
extern s32 ammo_get(s32);

/* Updates the Shock Cannon. Pressing fire shoots at once: a damaging sweep behind the muzzle and
   a cone of 31 rays. Holding it for 79 frames or more charges the gun, and releasing it then
   fires the lance beam. Also handles ammo, the charge sound and particles, rumble, camera shake
   and the draw callbacks. */
void shock_cannon_update_us(struct Moby *m)
{
    extern void draw_callback_add(void *, void *);
    extern void vec_rotate_axis_us(void *, void *, void *, f32);
    extern u8 *particle_spawn_ember_us(void *, void *, s32, s32, u32, s32, f32, f32, f32, f32, f32);
    extern u8 *particle_spawn_sprite_us(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
    ShockCannonVars *v = m->pvar;
    union {
        struct {
            vu0_v4 v0;
            vu0_v4 v10;
            RayDamageRecord shot1;
        } a;
        struct {
            RayDamageRecord shot0;
            vu0_v4 v30;
            vu0_v4 v40;
        } b;
    } u;
    vu0_v4 v50;
    vu0_v4 v60;
    vu0_v4 v70;
    struct Moby *hit_mobys[24];
    s32 saved_w98[24];
    vu0_v4 v140;
    vu0_v4 v150;
    s32 can_fire;
    s32 fire_trig;

    if (m->state == 0) {
        m->state = 1;
        v->core_frames = 0;
        v->ribbon_frames = 0;
        v->rumble = -1;
        v->sfx = -1;
        D_L01_001E1F24_00385948 = 0;
        item_flags_us[0x27] |= 0x22;
    }
    if (m->state == 6) {
        if (timer_tick_short_us(&v->recover_frames) != 0) {
            moby_play_sound_us(2, 0, m);
            m->state = 1;
        }
    }
    vec_rotate_by_matrix_us(&v->muzzle, D_L01_001DDE60_00385948, &m->matrix[0]);
    vec_add_ab(&v->muzzle, &v->muzzle, &m->position);
    if (D_001A4BE0_00385948.state == 1) {
        hero_change_state_us(0x1D, 1);
    }
    timer_tick_seconds(v);
    if (D_001A4BE0_00385948.state == 0x1D || D_001A4BE0_00385948.look_cam_mode != 0) {
        s32 id = crosshair_colour_us(0.95f, 150.0f);
        reticle_marker_add(0, m, id, 0, 0x5B, -1, 4, 1.0f, DEG_TO_RAD(90.0f), 90.0f, 0.5f, 0.5f, 30.0f,
                          55.0f);
    } else {
        D_001A4BE0_00385948.crosshair_phase = 0;
        D_001A4BE0_00385948.crosshair_alpha = 0;
    }
    if (D_001A4BE0_00385948.lockon_target != 0) {
        D_001A4BE0_00385948.aimed_target = D_001A4BE0_00385948.lockon_target;
    }
    can_fire = 1;
    if (D_001A4BE0_00385948.state == 0x1D) {
        if (fe_func_0038CAD0(&D_001A4BE0_00385948.aim_fire_delay) == 0) {
            can_fire = 0;
        }
    } else {
        D_001A4BE0_00385948.aim_fire_delay = 0x28;
    }

    if ((hero_pad_us->held & D_001A4BE0_00385948.item_slots[0].fire_button) && ammo_get(-1) != 0 &&
        D_001A4BE0_00385948.no_firing == 0) {
        if (v->charge == 0) {
            fire_trig = 1;
        } else {
            fire_trig = 0;
        }
        v->charge++;
        if (sound_slot_active_for_moby(m, v->sfx) == 0) {
            v->sfx = moby_play_sound_us(3, 4, m);
        }
        if (v->charge >= 0x4F) {
            s32 i;
            v->charged = 1;
            for (i = 0; i < 2; i++) {
                s32 life = fe_func_00382498(10, 20);
                u8 *p =
                    particle_spawn_sprite_us(&v->muzzle, zero_vector_us_l01, life, 0x965050, fe_func_00382498(-1, -3),
                                      0x40, 0, 84000.0f, 220499.984375f, -0.000277777785f, 0);
                if (p != 0) {
                    p[2] = D_L01_00221118_00385948.unk_1A0[fe_func_00382498(0, 3)];
                }
            }
            u.b.shot0.vec = v->muzzle;
            for (i = 0; i < 2; i++) {
                s32 life;
                u8 *p;
                u.b.shot0.vec.x += rand_range_us(-0.2f, 0.2f);
                u.b.shot0.vec.y += rand_range_us(-0.2f, 0.2f);
                u.b.shot0.vec.z += rand_range_us(-0.2f, 0.2f);
                life = fe_func_00382498(10, 20);
                p = particle_spawn_sprite_us(&u.b.shot0.vec, zero_vector_us_l01, life, 0x505096,
                                      fe_func_00382498(-1, -3), 0x40, 0, 84000.0f, 220499.984375f,
                                      -0.000277777785f, 0);
                if (p != 0) {
                    p[2] = D_L01_00221118_00385948.unk_184[fe_func_00382498(5, 7)];
                }
            }
            rand_direction_us(&u.b.shot0.vec, 0.025f, 0.15f);
            vec_add_ab(&u.b.shot0.vec, &u.b.shot0.vec, &v->muzzle);
            vec_sub_ab(&u.a.v10, &v->muzzle, &u.b.shot0.vec);
            vec_set_length_us(&u.a.v10, &u.a.v10, 0.0125000011f);
            particle_spawn_ray_us(&u.b.shot0.vec, &u.a.v10, 15, 1.0f);
            if (fe_func_00382468(2) != 0) {
                s32 r = (s32)rand_range_signed_us(1.0f, -1.0f);
                u8 *p = particle_spawn_ember_us(&v->muzzle, zero_vector_us_l01, 15, 6, 0x904020, r, 10.0f, 500.0f, 1.0f,
                                          0.0f, 0.0f);
                if (p != 0) {
                    p[2] = hydra_glow_textures_us[0][1];
                }
            }
        } else {
            s32 i;
            for (i = 0; i < 2; i++) {
                s32 life = fe_func_00382498(10, 20);
                u32 col = ((0xFF - v->charge) << 16) | ((v->charge + 0x80) << 8) | 0x20;
                u8 *p = particle_spawn_sprite_us(&v->muzzle, zero_vector_us_l01, life, col, fe_func_00382498(-1, -3),
                                          v->charge / 3, 0, 21000.0f, 115500.0f, -0.000277777785f, 0);
                if (p != 0) {
                    p[2] = D_L01_00221118_00385948.unk_1A0[fe_func_00382498(0, 3)];
                }
            }
        }
    } else {
        if ((hero_pad_us->pressed & D_001A4BE0_00385948.item_slots[0].fire_button) && ammo_get(-1) == 0) {
            moby_play_sound_us(1, 0, m);
        }
        if (v->charge >= 0x4F) {
            fire_trig = 1;
        } else {
            fire_trig = 0;
        }
        v->charge = 0;
        if (v->sfx != -1) {
            struct SoundSlot *sx = (struct SoundSlot *)&sound_slots_base_us[v->sfx];
            if (sx->owner == m && sx->state != 0) {
                sound_stop_us(v->sfx);
            }
        }
        v->sfx = -1;
    }

    if (fire_trig != 0 && m->state == 1 && v->timer == 0.0f && D_001A4BE0_00385948.item_slots[0].ticks >= 0x17 &&
        can_fire != 0) {
        if (ammo_get(-1) != 0) {
            if (D_001A4BE0_00385948.body_moby->cur_seq == (D_L01_002C5640_00385948 + shock_cannon_weapon_row_us[0])->fire_anim ||
                D_001A4BE0_00385948.state_type != 0 || D_001A4BE0_00385948.gun_points_up != 0) {
                v->fire_delay = shock_cannon_standing_fire_delay_us;
                v->core_frames = D_L01_001DDDF8_00385948;
                v->ribbon_frames = D_L01_001DDE00_00385948;
                v->unk_48 = 1;
            } else {
                v->fire_delay = 2;
                v->unk_48 = 0;
                v->core_frames = D_L01_001DDDF4_00385948;
                v->ribbon_frames = D_L01_001DDDFC_00385948;
            }
            if (v->charged != 0) {
                s32 i;
                for (i = 0; i < 10; i++) {
                    ammo_use(-1, 1);
                }
            } else {
                ammo_use(-1, 1);
            }
            shock_cannon_empty_click_armed_us = 1;
            if (v->charged != 0) {
                D_L01_001E1F70[0] = 1;
                D_L01_001E1F74[0] = D_L01_001DFBC0_00385948;
                D_L01_002B3C90_00385948.unk_0C = 0x7F804020;
                D_L01_002B3C90_00385948.unk_10 = 0x7FFF4020;
                D_L01_002B3C90_00385948.unk_00 = 10;
                D_L01_002B3C90_00385948.unk_04 = 10;
                D_L01_002B3C90_00385948.unk_14 = 1.0f;
            }
            hero_fire_anim_us(-1);
            v->rumble = rumble_start(D_L01_002B3C10_00385948, 0);
            m->state = 2;
            v->angle3 = rand_angle_us();
            if (v->charged != 0) {
                D_L01_001E1F24_00385948 = 0x1E;
                D_L01_001E1F3C_00385948 = 0;
                D_L01_001DDE44_00385948 = 1.0f;
                D_L01_001DDE48_00385948 = 1.0f;
                D_L01_001E1F20_00385948 = shock_cannon_charged_warp_ticks_us;
            } else {
                D_L01_001DDE50_00385948 = 1.0f;
                D_L01_001E1F3C_00385948 = 0x14;
                D_L01_001DDE54_00385948 = 1.0f;
                D_L01_001E1F20_00385948 = 6;
                D_L01_001E1F24_00385948 = 0;
            }
            v->core_frames_inv = 1.0f / (f32)v->core_frames;
            v->ribbon_frames_inv = 1.0f / (f32)v->ribbon_frames;
            v->angle = rand_angle_us();
            v->angle2 = rand_angle_us();
            v->glow_frames = shock_cannon_glow_ticks_us;
            v->glow_frames_inv = 1.0f / (f32)v->glow_frames;
        } else {
            if (v->charged != 0 && shock_cannon_ammo_us[0] < 10) {
                v->charged = 0;
            }
            if ((hero_pad_us->pressed & D_001A4BE0_00385948.item_slots[0].fire_button)) {
                moby_play_sound_us(3, 0, m);
                shock_cannon_empty_click_armed_us = 0;
            } else if (shock_cannon_empty_click_armed_us == 1) {
                moby_play_sound_us(3, 0, m);
                shock_cannon_empty_click_armed_us = 0;
            }
        }
        if (!(((hero_pad_us->held & D_001A4BE0_00385948.item_slots[0].fire_button) ||
               ((hero_pad_us->held & 8) && D_001A4BE0_00385948.state == 0x1D)) &&
              ammo_get(-1) != 0)) {
            if (v->rumble >= 0) {
                rumble_stop(v->rumble, 0);
                v->rumble = -1;
            }
        } else if (!D_001A4BE0_00385948.firing && v->rumble >= 0) {
            rumble_stop(v->rumble, 0);
            v->rumble = -1;
        }
    }

    if (D_L01_001E1F24_00385948 > 0) {
        s32 i;
        rand_direction_us(&u.a.shot1.vec, 0.25f, 0.333333343f);
        u.b.shot0.vec.w = 5627.925f;
        u.a.shot1.flags = 0x210000;
        u.a.shot1.unk_20 = 1;
        u.a.shot1.unk_18 = 3;
        u.a.shot1.unk_19 = 2;
        u.a.shot1.oclass = m->oclass;
        u.a.shot1.dmg = (D_L01_002C5640_00385948 + shock_cannon_weapon_row_us[0])->damage * 10.0f;
        u.a.shot1.owner = m;
        fe_func_0038CE20(&u.a.v10, &m->matrix[1], -1.35f);
        vec_add_ab(&u.a.v10, &u.a.v10, &m->position);
        fe_func_0038CE20(&v50, &m->matrix[0], 0.275f);
        vec_add_ab(&u.a.v10, &u.a.v10, &v50);
        for (i = 0; i < 20; i++) {
            v60 = v->muzzle;
            fe_func_0038CE20(&v70, &D_001A4BE0_00385948.aim_matrix[3], (f32)(i + 1) * 2.0f);
            vec_add_ab(&shock_cannon_lance_points_us[i], &v70, &v60);
            ball_damage_us(&shock_cannon_lance_points_us[i], 1, D_001A4BE0_00385948.body_moby, &u.a.shot1, 1.5f);
        }
    }
    if (D_L01_001E1F24_00385948 > 0 && D_L01_001E1F24_00385948 < 0x1E) {
        draw_callback_add(shock_cannon_beam_draw, m);
    }
    if (D_L01_001E1F24_00385948 == 10) {
        D_L01_001E1F70[0] = 2;
        D_L01_001E1F74[0] = D_L01_001DFBC0_00385948;
    }
    if (D_L01_001E1F24_00385948 != 0) {
        s32 i, j;
        moby_point_position_us(m, 0, &u.a.v10);
        *(vu0_q *)D_L01_001E1F50_00385948 = *(vu0_q *)&u.a.v10;
        if (D_001A4BE0_00385948.gun_points_up != 0) {
            fe_func_0038CE20(&u.b.shot0.vec, &m->matrix[1], -10.0f);
        } else if (D_001A4BE0_00385948.look_cam_mode == 1) {
            fe_func_0038CE20(&u.b.shot0.vec, &D_L01_001E2A60_00385948.unk_00, 40.0f);
        } else {
            fe_func_0038CE20(&u.b.shot0.vec, &D_001A4BE0_00385948.aim_matrix[3], 40.0f);
        }
        vec_add_ab(shock_cannon_beam_end_us, &u.a.v10, &u.b.shot0.vec);
        for (j = 0; j < 5; j++) {
            s32 life;
            u8 *p;
            fe_func_0038CDF8(&u.a.shot1.vec, D_L01_001E1F50_00385948, shock_cannon_beam_end_us,
                             rand_range_us(0.0f, 1.0f));
            life = fe_func_00382498(10, 18);
            p = particle_spawn_sprite_us(&u.a.shot1.vec, zero_vector_us_l01, life, 0x804020, fe_func_00382498(-1, -3),
                                  0x50, 0, 168000.0f, 315000.0f, -0.000277777785f, 0);
            if (p != 0) {
                p[2] = D_L01_00221118_00385948.unk_1A0[fe_func_00382498(0, 3)];
            }
        }
        for (i = 0; i < 1; i++) {
            s32 life = fe_func_00382498(10, 18);
            u8 *p = particle_spawn_sprite_us(D_L01_001E1F50_00385948, zero_vector_us_l01, life, 0x804020,
                                      fe_func_00382498(-1, -3), 0x50, 0, 63000.00390625f, 210000.0f,
                                      -0.000277777785f, 0);
            if (p != 0) {
                p[2] = D_L01_00221118_00385948.unk_1A0[fe_func_00382498(0, 3)];
            }
        }
    }
    if (v->fire_delay == 0) {
        timer_tick_short_us(&v->ribbon_frames);
        timer_tick_short_us(&v->core_frames);
        fe_func_0038CAD0(&v->glow_frames);
        if (v->core_frames != 0 || v->ribbon_frames != 0) {
            draw_callback_add(shock_cannon_shot_draw_us, m);
        }
    }
    if (fe_func_0038CAD0(&D_L01_001E1F20_00385948) == 0) {
        frame_draw_callback_add(shock_cannon_warp, m);
    }
    if (fe_func_0038CAD0(&D_L01_001E1F24_00385948) == 0) {
        if (D_L01_001E1F24_00385948 >= 0x10) {
            D_L01_001DDE44_00385948 += 0.1f;
            D_L01_001DDE48_00385948 += 0.1f;
        } else {
            D_L01_001DDE44_00385948 -= 0.125f;
            D_L01_001DDE48_00385948 -= 0.075f;
        }
        if (D_L01_001E1F24_00385948 < 0x1F) {
            draw_callback_add(shock_cannon_beam_draw, m);
        }
        draw_callback_add(shock_cannon_domes_draw, m);
    }
    if (fe_func_0038CAD0(&D_L01_001E1F3C_00385948) == 0) {
        if (D_L01_001E1F3C_00385948 >= 0x10) {
            D_L01_001DDE50_00385948 += 0.5f;
            D_L01_001DDE54_00385948 += 0.3f;
        } else {
            D_L01_001DDE50_00385948 -= 0.3f;
            D_L01_001DDE54_00385948 -= 0.2f;
        }
        draw_callback_add(shock_cannon_flash_draw, m);
    }

    if (m->state == 2 || m->state == 3) {
        if (timer_tick_short_us(&v->fire_delay) != 0) {
            if (D_001A4BE0_00385948.aimed_target != 0) {
                aim_at_target(D_001A4BE0_00385948.aimed_target, &v->muzzle, &D_001A4BE0_00385948.aim_matrix[3], 1.0f);
                D_001A4BE0_00385948.aim_matrix[0] = D_001A4BE0_00385948.aim_matrix[3];
            }
            if (m->state == 2) {
                m->state = 3;
                shock_cannon_muzzle_burst_us(m, &v->muzzle);
                v->aim_dir = D_001A4BE0_00385948.aim_matrix[3];
                draw_callback_add(shock_cannon_shot_draw_us, m);
                if (v->charged != 0) {
                    moby_play_sound_us(0, 0, m);
                } else {
                    moby_play_sound_us(4, 0, m);
                }
                if (v->unk_48 != 0) {
                    D_L01_001E2AC0_00385948.unk_2C = 0;
                    D_L01_001E2AC0_00385948.unk_20 = 0.12f;
                    D_L01_001E2AC0_00385948.unk_28 = 0x1E;
                    D_L01_001E2AC0_00385948.unk_38 = 0x1E;
                    D_L01_001E2AC0_00385948.unk_30 = 0.12f;
                } else {
                    D_L01_001E2AC0_00385948.unk_2C = 0;
                    D_L01_001E2AC0_00385948.unk_20 = 0.06f;
                    D_L01_001E2AC0_00385948.unk_28 = 0x1E;
                    D_L01_001E2AC0_00385948.unk_38 = 0x1E;
                    D_L01_001E2AC0_00385948.unk_30 = 0.06f;
                }
            } else {
                m->state = 6;
                v->recover_frames = 0x14;
                if (v->charged == 0) {
                    s32 i, count;
                    u.b.shot0.flags = 0x410000;
                    u.b.shot0.unk_20 = 1;
                    u.b.shot0.unk_18 = 3;
                    u.b.shot0.unk_19 = 2;
                    u.b.shot0.oclass = m->oclass;
                    u.b.shot0.dmg = (D_L01_002C5640_00385948 + shock_cannon_weapon_row_us[0])->damage;
                    u.b.shot0.owner = m;
                    for (i = 0; i < 4 && (!((challenge_current_index_us >= 0 && challenge_current_index_us < 9) ||
                                            level_current_us == 0x1C || level_current_us == 0x16) ||
                                          i < 1);
                         i++) {
                        s32 n, j;
                        fe_func_0038CE20(&u.b.v30, &m->matrix[1], (f32)(i + 1) * -1.35f);
                        vec_add_ab(&u.b.v30, &u.b.v30, &m->position);
                        fe_func_0038CE20(&u.b.v40, &m->matrix[0], (f32)(i + 1) * -0.175f);
                        vec_add_ab(&u.b.v30, &u.b.v30, &u.b.v40);
                        n = ball_damage_us(&u.b.v30, 1, D_001A4BE0_00385948.body_moby, 0,
                                             (f32)i * 0.25f + 1.5f);
                        for (j = 0; j < n; j++) {
                            if (ball_touched_mobys_us[j] != (struct Moby *)(u8 *)D_001A4BE0_00385948.body_moby) {
                                fe_func_0038CE20(&u.b.shot0.vec, &m->matrix[1], -1.75f);
                                u.b.shot0.vec.w = 5627.925f;
                                damage_queue(ball_touched_mobys_us[j], &u.b.shot0);
                                weapon_shock_mod_us(ball_touched_mobys_us[j], 39, m);
                            }
                        }
                    }
                    if (v->charged == 0) {
                        s32 k, r, q, p_i;
                        v50 = v->muzzle;
                        if (D_001A4BE0_00385948.gun_points_up == 1) {
                            fe_func_0038CE20(&u.b.v30, &m->matrix[1], -1.0f);
                            fe_func_0038CE20(&u.b.v40, &m->matrix[0], -1.0f);
                        } else if (D_001A4BE0_00385948.look_cam_mode == 1) {
                            u.b.v30 = D_L01_001E2A60_00385948.unk_00;
                            u.b.v40 = D_L01_001E2A60_00385948.v1;
                        } else {
                            u.b.v30 = D_001A4BE0_00385948.aim_matrix[0];
                            u.b.v40 = D_001A4BE0_00385948.aim_matrix[1];
                        }
                        v->aim_dir = u.b.v30;
                        count = 0;
                        for (k = 0; k < 23; k++) {
                            hit_mobys[k] = 0;
                            saved_w98[k] = 0;
                        }
                        for (r = 0; r < 23; r++) {
                            f32 ang;
                            struct Moby *hit;
                            vec_set_length_us(&v70, &u.b.v40, 1.0f);
                            vec_set_length_us(&v60, &v->aim_dir, 1.0f);
                            ang = rand_range_us(0.0f, -17.0f) * DEG_TO_RAD(1.0f);
                            vec_rotate_axis_us(&v140, &v60, &v70, ang);
                            vec_rotate_axis_us(&v140, &v140, &v60,
                                             rand_range_us(-170.0f, 170.0f) * DEG_TO_RAD(1.0f));
                            fe_func_0038CE20(&v140, &v140, 32.0f);
                            vec_add_ab(&v150, &v50, &v140);
                            hit = shock_cannon_ray_test(m, &v50, &v150, &u.b.shot0, ang);
                            if (hit != 0) {
                                saved_w98[count] = hit->collision;
                                hit_mobys[count] = hit;
                                hit->collision = 0;
                                count++;
                            }
                        }
                        for (q = 0; q < 3; q++) {
                            struct Moby *hit;
                            vec_set_length_us(&v150, &u.b.v40, 1.0f);
                            vec_set_length_us(&v140, &v->aim_dir, 1.0f);
                            vec_rotate_axis_us(&v60, &v140, &v150, -(DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME));
                            vec_rotate_axis_us(&v60, &v60, &v140,
                                             (f32)q * DEG_TO_RAD(20.0f) + -DEG_TO_RAD(20.0f));
                            fe_func_0038CE20(&v60, &v60, 32.0f);
                            vec_add_ab(&v70, &v50, &v60);
                            hit = shock_cannon_ray_test(m, &v50, &v70, &u.b.shot0, -(DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME));
                            if (hit != 0) {
                                saved_w98[count] = hit->collision;
                                hit_mobys[count] = hit;
                                hit->collision = 0;
                                count++;
                            }
                        }
                        for (p_i = 0; p_i < count; p_i++) {
                            hit_mobys[p_i]->collision = saved_w98[p_i];
                        }
                    }
                }
                v->timer = 0.0f;
                v->charged = 0;
                if (v->sfx != -1) {
                    struct SoundSlot *sx = (struct SoundSlot *)&sound_slots_base_us[v->sfx];
                    if (sx->owner == m && sx->state != 0) {
                        sound_stop_us(v->sfx);
                    }
                }
                v->sfx = -1;
            }
        }
    }
}
/* localdecomp:end func_L01_00385948 */
