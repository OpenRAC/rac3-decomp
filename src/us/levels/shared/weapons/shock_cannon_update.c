#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_00386B38 (src/levels/shared/L01_00386B38.c).
 * Uses 60 Hz timers and per-frame constants. Keep the trigger and release
 * cases separate as in the Shock Blaster update. */
/* localdecomp:start func_L01_00385948 */
#include "vu0.h"

typedef struct {
    f32 timer;      /* 0x00 */
    s16 h4;         /* 0x04 */
    s16 h6;         /* 0x06 */
    s16 h8;         /* 0x08 */
    s16 hA;         /* 0x0A */
    s32 charge;     /* 0x0C */
    vu0_v4 muzzle;  /* 0x10 */
    f32 f20;        /* 0x20 */
    f32 f24;        /* 0x24 */
    f32 f28;        /* 0x28 */
    f32 f2C;        /* 0x2C */
    vu0_v4 aim_dir; /* 0x30 */
    s32 w40;        /* 0x40 */
    f32 f44;        /* 0x44 */
    s32 w48;        /* 0x48 */
    s32 rumble;     /* 0x4C */
    u8 pad50[0x10]; /* 0x50 */
    s32 charged;    /* 0x60 */
    s32 sfx;        /* 0x64 */
    f32 f68;        /* 0x68 */
} ShockCannonVars;

typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos; /* 0x10 */
    u8 phase;   /* 0x20 */
    u8 pad21[0x68 - 0x21];
    ShockCannonVars *vars; /* 0x68 */
    u8 pad6C[0x98 - 0x6C];
    s32 w98; /* 0x98 */
    u8 pad9C[0xAA - 0x9C];
    u16 hAA; /* 0xAA */
    u8 padAC[0xC0 - 0xAC];
    vu0_v4 mat; /* 0xC0 */
    vu0_v4 fwd; /* 0xD0 */
} ShockCannonMoby;

typedef struct {
    u8 pad0[0x6C0];
    vu0_v4 v6C0; /* 0x6C0 */
    vu0_v4 v6D0; /* 0x6D0 */
    u8 pad6E0[0x10];
    vu0_v4 aim; /* 0x6F0 */
    u8 pad700[0xBD8 - 0x700];
    u8 *pBD8; /* 0xBD8 */
    u8 padBDC[0x1210 - 0xBDC];
    s32 fire_button; /* 0x1210 */
    u8 pad1214[0x1220 - 0x1214];
    s32 i1220; /* 0x1220 */
    u8 pad1224[0x1430 - 0x1224];
    u8 *lockon_target; /* 0x1430 */
    u8 pad1434[0x16B0 - 0x1434];
    s32 mode; /* 0x16B0 */
    u8 pad16B4[0x16D4 - 0x16B4];
    s32 w16D4; /* 0x16D4 */
    s32 w16D8; /* 0x16D8 */
    u8 pad16DC[0x25C0 - 0x16DC];
    u8 *camera; /* 0x25C0 */
    s32 state;  /* 0x25C4 */
    u8 pad25C8[4];
    s32 w25CC; /* 0x25CC */
    u8 pad25D0[0x25E9 - 0x25D0];
    u8 b25E9; /* 0x25E9 */
    u8 pad25EA[3];
    u8 no_firing; /* 0x25ED */
    u8 pad25EE[0x2874 - 0x25EE];
    s16 h2874; /* 0x2874 */
    u8 pad2876[0x28BC - 0x2876];
    s32 aiming_fire_wait; /* 0x28BC */
} ShockCannonHero;

typedef struct {
    u8 pad0[0x24];
    s32 w24;
    u8 pad28[0x6C - 0x28];
    f32 damage;
    u8 pad70[0xF0 - 0x70];
} WeaponRow;

typedef struct {
    u8 pad0[0x80];
} SoundSlot;

typedef struct {
    vu0_v4 vec;
    ShockCannonMoby *owner;
    s32 flags;
    u8 b18;
    u8 b19;
    u16 h1A;
    f32 dmg;
    s32 w20;
} RayDamageRecord;

typedef struct {
    s32 w0;
    s32 w4;
    s32 w8;
    u32 cC;
    u32 c10;
    f32 f14;
} BeamRingParams;

typedef struct {
    u8 pad0[0x184];
    u8 *p184;
    u8 pad188[0x1A0 - 0x188];
    u8 *p1A0;
} ParticleTextureTable;

typedef struct {
    u8 pad0[0x20];
    f32 f20;
    u8 pad24[4];
    s32 w28;
    s32 w2C;
    f32 f30;
    u8 pad34[4];
    s32 w38;
} GameCameraShake;

typedef struct {
    vu0_v4 v0;
    vu0_v4 v1;
} CameraAxes;

extern u8 shock_cannon_weapon_row_us[];
extern s32 shock_cannon_ammo_us[];
extern u8 item_flags_us[];
extern SoundSlot sound_slots_base_us[];
extern ShockCannonHero D_001A4BE0_00385948;
extern u8 *hero_pad_us;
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
extern ShockCannonMoby *ball_touched_mobys_us[];
extern ParticleTextureTable D_L01_00221118_00385948;
extern u8 *hydra_glow_textures_us[];
extern vu0_v4 shock_cannon_lance_points_us[];
extern u8 D_L01_002B3C10_00385948[];
extern BeamRingParams D_L01_002B3C90_00385948;
extern WeaponRow D_L01_002C5640_00385948[];

extern void func_L01_0034BF98(void *, s32, void *);
extern ShockCannonMoby *shock_cannon_ray_test(void *, void *, void *, void *, f32);
extern void shock_cannon_flash_draw(u8 *);
extern void shock_cannon_domes_draw(u8 *);
extern void shock_cannon_muzzle_burst_us(void *, void *);
extern void shock_cannon_shot_draw_us(void *);
extern void shock_cannon_warp(void *);
extern void shock_cannon_beam_draw(void);
extern s32 rumble_start(void *, void *);
extern void rumble_stop(s32, void *);
extern void reticle_marker_add(s32, void *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern s32 fe_func_003D4D00(void *, s32, void *, void *, f32);
extern void frame_draw_callback_add(void *, void *);
extern s32 fe_func_0038CAD0(void *);
extern s32 fe_func_0038CB00(void *);
extern void timer_tick_seconds(void *);
extern void fe_func_0038CDF8(void *, void *, void *, f32);
extern void fe_func_0038CE20(void *, void *, f32);
extern void fe_func_0038CF68(void *, void *, f32);
extern void fe_func_0038D000(void *, void *, void *);
extern void fe_func_003C2F58(void *, s32, void *);
extern s32 fe_func_00382468(s32);
extern s32 fe_func_00382498(s32, s32);
extern f32 fe_func_003824E0(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 fe_func_00382538(void);
extern void fe_func_00382580(void *, f32, f32);
extern void damage_queue(void *, void *);
extern void aim_at_target(void *, void *, void *, f32);
extern void particle_spawn_ray_us(void *, void *, s32, f32);
extern s32 sound_slot_active_for_moby(void *, s32);
extern void fe_func_003A4F28(s32);
extern s32 fe_func_003A52A0(s32, s32, void *);
extern s32 crosshair_colour_us(f32, f32);
extern void hero_fire_anim_us(s32);
extern void hero_change_state_us(s32, s32);
extern s32 ammo_use(s32, s32);
extern s32 ammo_get(s32);

void shock_cannon_update_us(ShockCannonMoby *m)
{
    extern void draw_callback_add(void *, void *);
    extern void fe_func_0038D890(void *, void *, void *, f32);
    extern u8 *particle_spawn_ember_us(void *, void *, s32, s32, u32, s32, f32, f32, f32, f32, f32);
    extern u8 *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
    ShockCannonVars *v = m->vars;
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
    ShockCannonMoby *hit_mobys[24];
    s32 saved_w98[24];
    vu0_v4 v140;
    vu0_v4 v150;
    s32 can_fire;
    s32 fire_trig;

    if (m->phase == 0) {
        m->phase = 1;
        v->h8 = 0;
        v->hA = 0;
        v->rumble = -1;
        v->sfx = -1;
        D_L01_001E1F24_00385948 = 0;
        item_flags_us[0x27] |= 0x22;
    }
    if (m->phase == 6) {
        if (fe_func_0038CB00(&v->h4) != 0) {
            fe_func_003A52A0(2, 0, m);
            m->phase = 1;
        }
    }
    fe_func_0038D000(&v->muzzle, D_L01_001DDE60_00385948, &m->mat);
    vec_add_ab(&v->muzzle, &v->muzzle, &m->pos);
    if (D_001A4BE0_00385948.state == 1) {
        hero_change_state_us(0x1D, 1);
    }
    timer_tick_seconds(v);
    if (D_001A4BE0_00385948.state == 0x1D || D_001A4BE0_00385948.mode != 0) {
        s32 id = crosshair_colour_us(0.95f, 150.0f);
        reticle_marker_add(0, m, id, 0, 0x5B, -1, 4, 1.0f, 1.5707963705062866f, 90.0f, 0.5f, 0.5f, 30.0f,
                          55.0f);
    } else {
        D_001A4BE0_00385948.w16D4 = 0;
        D_001A4BE0_00385948.w16D8 = 0;
    }
    if (D_001A4BE0_00385948.lockon_target != 0) {
        D_001A4BE0_00385948.pBD8 = D_001A4BE0_00385948.lockon_target;
    }
    can_fire = 1;
    if (D_001A4BE0_00385948.state == 0x1D) {
        if (fe_func_0038CAD0(&D_001A4BE0_00385948.aiming_fire_wait) == 0) {
            can_fire = 0;
        }
    } else {
        D_001A4BE0_00385948.aiming_fire_wait = 0x28;
    }

    if ((*(s32 *)(hero_pad_us + 0x1A0) & D_001A4BE0_00385948.fire_button) && ammo_get(-1) != 0 &&
        D_001A4BE0_00385948.no_firing == 0) {
        if (v->charge == 0) {
            fire_trig = 1;
        } else {
            fire_trig = 0;
        }
        v->charge++;
        if (sound_slot_active_for_moby(m, v->sfx) == 0) {
            v->sfx = fe_func_003A52A0(3, 4, m);
        }
        if (v->charge >= 0x4F) {
            s32 i;
            v->charged = 1;
            for (i = 0; i < 2; i++) {
                s32 life = fe_func_00382498(10, 20);
                u8 *p =
                    particle_spawn_sprite(&v->muzzle, zero_vector_us_l01, life, 0x965050, fe_func_00382498(-1, -3),
                                      0x40, 0, 84000.0f, 220499.984375f, -0.000277777785f, 0);
                if (p != 0) {
                    p[2] = D_L01_00221118_00385948.p1A0[fe_func_00382498(0, 3)];
                }
            }
            u.b.shot0.vec = v->muzzle;
            for (i = 0; i < 2; i++) {
                s32 life;
                u8 *p;
                u.b.shot0.vec.x += fe_func_003824E0(-0.2f, 0.2f);
                u.b.shot0.vec.y += fe_func_003824E0(-0.2f, 0.2f);
                u.b.shot0.vec.z += fe_func_003824E0(-0.2f, 0.2f);
                life = fe_func_00382498(10, 20);
                p = particle_spawn_sprite(&u.b.shot0.vec, zero_vector_us_l01, life, 0x505096,
                                      fe_func_00382498(-1, -3), 0x40, 0, 84000.0f, 220499.984375f,
                                      -0.000277777785f, 0);
                if (p != 0) {
                    p[2] = D_L01_00221118_00385948.p184[fe_func_00382498(5, 7)];
                }
            }
            fe_func_00382580(&u.b.shot0.vec, 0.025f, 0.15f);
            vec_add_ab(&u.b.shot0.vec, &u.b.shot0.vec, &v->muzzle);
            vec_sub_ab(&u.a.v10, &v->muzzle, &u.b.shot0.vec);
            fe_func_0038CF68(&u.a.v10, &u.a.v10, 0.0125000011f);
            particle_spawn_ray_us(&u.b.shot0.vec, &u.a.v10, 15, 1.0f);
            if (fe_func_00382468(2) != 0) {
                s32 r = (s32)rand_range_signed(1.0f, -1.0f);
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
                u8 *p = particle_spawn_sprite(&v->muzzle, zero_vector_us_l01, life, col, fe_func_00382498(-1, -3),
                                          v->charge / 3, 0, 21000.0f, 115500.0f, -0.000277777785f, 0);
                if (p != 0) {
                    p[2] = D_L01_00221118_00385948.p1A0[fe_func_00382498(0, 3)];
                }
            }
        }
    } else {
        if ((*(s32 *)(hero_pad_us + 0x1A4) & D_001A4BE0_00385948.fire_button) && ammo_get(-1) == 0) {
            fe_func_003A52A0(1, 0, m);
        }
        if (v->charge >= 0x4F) {
            fire_trig = 1;
        } else {
            fire_trig = 0;
        }
        v->charge = 0;
        if (v->sfx != -1) {
            u8 *sx = (u8 *)&sound_slots_base_us[v->sfx];
            if (*(void **)(sx + 0xDC) == m && sx[0xD0] != 0) {
                fe_func_003A4F28(v->sfx);
            }
        }
        v->sfx = -1;
    }

    if (fire_trig != 0 && m->phase == 1 && v->timer == 0.0f && D_001A4BE0_00385948.i1220 >= 0x17 &&
        can_fire != 0) {
        if (ammo_get(-1) != 0) {
            if (D_001A4BE0_00385948.camera[0x43] == (D_L01_002C5640_00385948 + shock_cannon_weapon_row_us[0])->w24 ||
                D_001A4BE0_00385948.w25CC != 0 || D_001A4BE0_00385948.h2874 != 0) {
                v->h6 = shock_cannon_standing_fire_delay_us;
                v->h8 = D_L01_001DDDF8_00385948;
                v->hA = D_L01_001DDE00_00385948;
                v->w48 = 1;
            } else {
                v->h6 = 2;
                v->w48 = 0;
                v->h8 = D_L01_001DDDF4_00385948;
                v->hA = D_L01_001DDDFC_00385948;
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
                D_L01_002B3C90_00385948.cC = 0x7F804020;
                D_L01_002B3C90_00385948.c10 = 0x7FFF4020;
                D_L01_002B3C90_00385948.w0 = 10;
                D_L01_002B3C90_00385948.w4 = 10;
                D_L01_002B3C90_00385948.f14 = 1.0f;
            }
            hero_fire_anim_us(-1);
            v->rumble = rumble_start(D_L01_002B3C10_00385948, 0);
            m->phase = 2;
            v->f68 = fe_func_00382538();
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
            v->f20 = 1.0f / (f32)v->h8;
            v->f24 = 1.0f / (f32)v->hA;
            v->f28 = fe_func_00382538();
            v->f2C = fe_func_00382538();
            v->w40 = shock_cannon_glow_ticks_us;
            v->f44 = 1.0f / (f32)v->w40;
        } else {
            if (v->charged != 0 && shock_cannon_ammo_us[0] < 10) {
                v->charged = 0;
            }
            if ((*(s32 *)(hero_pad_us + 0x1A4) & D_001A4BE0_00385948.fire_button)) {
                fe_func_003A52A0(3, 0, m);
                shock_cannon_empty_click_armed_us = 0;
            } else if (shock_cannon_empty_click_armed_us == 1) {
                fe_func_003A52A0(3, 0, m);
                shock_cannon_empty_click_armed_us = 0;
            }
        }
        if (!(((*(s32 *)(hero_pad_us + 0x1A0) & D_001A4BE0_00385948.fire_button) ||
               ((*(s32 *)(hero_pad_us + 0x1A0) & 8) && D_001A4BE0_00385948.state == 0x1D)) &&
              ammo_get(-1) != 0)) {
            if (v->rumble >= 0) {
                rumble_stop(v->rumble, 0);
                v->rumble = -1;
            }
        } else if (!D_001A4BE0_00385948.b25E9 && v->rumble >= 0) {
            rumble_stop(v->rumble, 0);
            v->rumble = -1;
        }
    }

    if (D_L01_001E1F24_00385948 > 0) {
        s32 i;
        fe_func_00382580(&u.a.shot1.vec, 0.25f, 0.333333343f);
        u.b.shot0.vec.w = 5627.925f;
        u.a.shot1.flags = 0x210000;
        u.a.shot1.w20 = 1;
        u.a.shot1.b18 = 3;
        u.a.shot1.b19 = 2;
        u.a.shot1.h1A = m->hAA;
        u.a.shot1.dmg = (D_L01_002C5640_00385948 + shock_cannon_weapon_row_us[0])->damage * 10.0f;
        u.a.shot1.owner = m;
        fe_func_0038CE20(&u.a.v10, &m->fwd, -1.35f);
        vec_add_ab(&u.a.v10, &u.a.v10, &m->pos);
        fe_func_0038CE20(&v50, &m->mat, 0.275f);
        vec_add_ab(&u.a.v10, &u.a.v10, &v50);
        for (i = 0; i < 20; i++) {
            v60 = v->muzzle;
            fe_func_0038CE20(&v70, &D_001A4BE0_00385948.aim, (f32)(i + 1) * 2.0f);
            vec_add_ab(&shock_cannon_lance_points_us[i], &v70, &v60);
            fe_func_003D4D00(&shock_cannon_lance_points_us[i], 1, D_001A4BE0_00385948.camera, &u.a.shot1, 1.5f);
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
        fe_func_003C2F58(m, 0, &u.a.v10);
        *(vu0_q *)D_L01_001E1F50_00385948 = *(vu0_q *)&u.a.v10;
        if (D_001A4BE0_00385948.h2874 != 0) {
            fe_func_0038CE20(&u.b.shot0.vec, &m->fwd, -10.0f);
        } else if (D_001A4BE0_00385948.mode == 1) {
            fe_func_0038CE20(&u.b.shot0.vec, &D_L01_001E2A60_00385948.v0, 40.0f);
        } else {
            fe_func_0038CE20(&u.b.shot0.vec, &D_001A4BE0_00385948.aim, 40.0f);
        }
        vec_add_ab((vu0_v4 *)shock_cannon_beam_end_us, &u.a.v10, &u.b.shot0.vec);
        for (j = 0; j < 5; j++) {
            s32 life;
            u8 *p;
            fe_func_0038CDF8(&u.a.shot1.vec, D_L01_001E1F50_00385948, (vu0_v4 *)shock_cannon_beam_end_us,
                             fe_func_003824E0(0.0f, 1.0f));
            life = fe_func_00382498(10, 18);
            p = particle_spawn_sprite(&u.a.shot1.vec, zero_vector_us_l01, life, 0x804020, fe_func_00382498(-1, -3),
                                  0x50, 0, 168000.0f, 315000.0f, -0.000277777785f, 0);
            if (p != 0) {
                p[2] = D_L01_00221118_00385948.p1A0[fe_func_00382498(0, 3)];
            }
        }
        for (i = 0; i < 1; i++) {
            s32 life = fe_func_00382498(10, 18);
            u8 *p = particle_spawn_sprite(D_L01_001E1F50_00385948, zero_vector_us_l01, life, 0x804020,
                                      fe_func_00382498(-1, -3), 0x50, 0, 63000.00390625f, 210000.0f,
                                      -0.000277777785f, 0);
            if (p != 0) {
                p[2] = D_L01_00221118_00385948.p1A0[fe_func_00382498(0, 3)];
            }
        }
    }
    if (v->h6 == 0) {
        fe_func_0038CB00(&v->hA);
        fe_func_0038CB00(&v->h8);
        fe_func_0038CAD0(&v->w40);
        if (v->h8 != 0 || v->hA != 0) {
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

    if (m->phase == 2 || m->phase == 3) {
        if (fe_func_0038CB00(&v->h6) != 0) {
            if (D_001A4BE0_00385948.pBD8 != 0) {
                aim_at_target(D_001A4BE0_00385948.pBD8, &v->muzzle, &D_001A4BE0_00385948.aim, 1.0f);
                D_001A4BE0_00385948.v6C0 = D_001A4BE0_00385948.aim;
            }
            if (m->phase == 2) {
                m->phase = 3;
                shock_cannon_muzzle_burst_us(m, &v->muzzle);
                v->aim_dir = D_001A4BE0_00385948.aim;
                draw_callback_add(shock_cannon_shot_draw_us, m);
                if (v->charged != 0) {
                    fe_func_003A52A0(0, 0, m);
                } else {
                    fe_func_003A52A0(4, 0, m);
                }
                if (v->w48 != 0) {
                    D_L01_001E2AC0_00385948.w2C = 0;
                    D_L01_001E2AC0_00385948.f20 = 0.12f;
                    D_L01_001E2AC0_00385948.w28 = 0x1E;
                    D_L01_001E2AC0_00385948.w38 = 0x1E;
                    D_L01_001E2AC0_00385948.f30 = 0.12f;
                } else {
                    D_L01_001E2AC0_00385948.w2C = 0;
                    D_L01_001E2AC0_00385948.f20 = 0.06f;
                    D_L01_001E2AC0_00385948.w28 = 0x1E;
                    D_L01_001E2AC0_00385948.w38 = 0x1E;
                    D_L01_001E2AC0_00385948.f30 = 0.06f;
                }
            } else {
                m->phase = 6;
                v->h4 = 0x14;
                if (v->charged == 0) {
                    s32 i, count;
                    u.b.shot0.flags = 0x410000;
                    u.b.shot0.w20 = 1;
                    u.b.shot0.b18 = 3;
                    u.b.shot0.b19 = 2;
                    u.b.shot0.h1A = m->hAA;
                    u.b.shot0.dmg = (D_L01_002C5640_00385948 + shock_cannon_weapon_row_us[0])->damage;
                    u.b.shot0.owner = m;
                    for (i = 0; i < 4 && (!((challenge_current_index_us >= 0 && challenge_current_index_us < 9) ||
                                            level_current_us == 0x1C || level_current_us == 0x16) ||
                                          i < 1);
                         i++) {
                        s32 n, j;
                        fe_func_0038CE20(&u.b.v30, &m->fwd, (f32)(i + 1) * -1.35f);
                        vec_add_ab(&u.b.v30, &u.b.v30, &m->pos);
                        fe_func_0038CE20(&u.b.v40, &m->mat, (f32)(i + 1) * -0.175f);
                        vec_add_ab(&u.b.v30, &u.b.v30, &u.b.v40);
                        n = fe_func_003D4D00(&u.b.v30, 1, D_001A4BE0_00385948.camera, 0,
                                             (f32)i * 0.25f + 1.5f);
                        for (j = 0; j < n; j++) {
                            if (ball_touched_mobys_us[j] != (ShockCannonMoby *)D_001A4BE0_00385948.camera) {
                                fe_func_0038CE20(&u.b.shot0.vec, &m->fwd, -1.75f);
                                u.b.shot0.vec.w = 5627.925f;
                                damage_queue(ball_touched_mobys_us[j], &u.b.shot0);
                                func_L01_0034BF98(ball_touched_mobys_us[j], 39, m);
                            }
                        }
                    }
                    if (v->charged == 0) {
                        s32 k, r, q, p_i;
                        v50 = v->muzzle;
                        if (D_001A4BE0_00385948.h2874 == 1) {
                            fe_func_0038CE20(&u.b.v30, &m->fwd, -1.0f);
                            fe_func_0038CE20(&u.b.v40, &m->mat, -1.0f);
                        } else if (D_001A4BE0_00385948.mode == 1) {
                            u.b.v30 = D_L01_001E2A60_00385948.v0;
                            u.b.v40 = D_L01_001E2A60_00385948.v1;
                        } else {
                            u.b.v30 = D_001A4BE0_00385948.v6C0;
                            u.b.v40 = D_001A4BE0_00385948.v6D0;
                        }
                        v->aim_dir = u.b.v30;
                        count = 0;
                        for (k = 0; k < 23; k++) {
                            hit_mobys[k] = 0;
                            saved_w98[k] = 0;
                        }
                        for (r = 0; r < 23; r++) {
                            f32 ang;
                            ShockCannonMoby *hit;
                            fe_func_0038CF68(&v70, &u.b.v40, 1.0f);
                            fe_func_0038CF68(&v60, &v->aim_dir, 1.0f);
                            ang = fe_func_003824E0(0.0f, -17.0f) * 0.01745329238474369f;
                            fe_func_0038D890(&v140, &v60, &v70, ang);
                            fe_func_0038D890(&v140, &v140, &v60,
                                             fe_func_003824E0(-170.0f, 170.0f) * 0.01745329238474369f);
                            fe_func_0038CE20(&v140, &v140, 32.0f);
                            vec_add_ab(&v150, &v50, &v140);
                            hit = shock_cannon_ray_test(m, &v50, &v150, &u.b.shot0, ang);
                            if (hit != 0) {
                                saved_w98[count] = hit->w98;
                                hit_mobys[count] = hit;
                                hit->w98 = 0;
                                count++;
                            }
                        }
                        for (q = 0; q < 3; q++) {
                            ShockCannonMoby *hit;
                            fe_func_0038CF68(&v150, &u.b.v40, 1.0f);
                            fe_func_0038CF68(&v140, &v->aim_dir, 1.0f);
                            fe_func_0038D890(&v60, &v140, &v150, -0.2617993950843811f);
                            fe_func_0038D890(&v60, &v60, &v140,
                                             (f32)q * 0.3490658402442932f + -0.3490658402442932f);
                            fe_func_0038CE20(&v60, &v60, 32.0f);
                            vec_add_ab(&v70, &v50, &v60);
                            hit = shock_cannon_ray_test(m, &v50, &v70, &u.b.shot0, -0.2617993950843811f);
                            if (hit != 0) {
                                saved_w98[count] = hit->w98;
                                hit_mobys[count] = hit;
                                hit->w98 = 0;
                                count++;
                            }
                        }
                        for (p_i = 0; p_i < count; p_i++) {
                            hit_mobys[p_i]->w98 = saved_w98[p_i];
                        }
                    }
                }
                v->timer = 0.0f;
                v->charged = 0;
                if (v->sfx != -1) {
                    u8 *sx = (u8 *)&sound_slots_base_us[v->sfx];
                    if (*(void **)(sx + 0xDC) == m && sx[0xD0] != 0) {
                        fe_func_003A4F28(v->sfx);
                    }
                }
                v->sfx = -1;
            }
        }
    }
}
/* localdecomp:end func_L01_00385948 */
