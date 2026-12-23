#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "names/levels/single/d_l01_001d673c.h"
#include "names/levels/single/d_l01_001d6740.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "names/levels/single/d_l01_001e29e0.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "names/levels/single/d_l01_00221098.h"
#include "names/variants/levels/shared/weapons/shock_cannon_update.h"
#include "vu0.h"

typedef struct {
    u8 pad0[104];
    u8 *inner;
} NitroMarkerMoby;
typedef int s128 __attribute__((mode(TI)));
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) S_38C110v;
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u128_t q[5];
} S_2BEE10;
typedef struct {
    u8 pad_0[0x80];
    vu0_v4 pos;                /* 0x80 */
    u8 pad_90[0x1D8 - 0x90];
    s32 i1D8;                  /* 0x1D8 */
    u8 pad_1DC[0x6F0 - 0x1DC];
    vu0_v4 aim;                /* 0x6F0 */
    u8 pad_700[0x1210 - 0x700];
    s32 fire_button;           /* 0x1210 */
    u8 pad_1214[0x1220 - 0x1214];
    s32 i1220;                 /* 0x1220 */
    u8 pad_1224[0x1430 - 0x1224];
    u8 *lockon_target;         /* 0x1430 */
    u8 pad_1434[0x16B0 - 0x1434];
    s32 mode;                  /* 0x16B0 */
    u8 pad_16B4[0x25C0 - 0x16B4];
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
} Hero_38B280_0038B280;

/* localdecomp:start func_L01_00386B38 */
#include "vu0.h"

typedef struct {
    f32 timer;              /* 0x00 */
    s16 recover_frames;     /* 0x04 */
    s16 fire_delay;         /* 0x06 */
    s16 core_frames;        /* 0x08 */
    s16 ribbon_frames;      /* 0x0A */
    s32 charge;             /* 0x0C */
    vu0_v4 muzzle;          /* 0x10 */
    f32 core_frames_inv;    /* 0x20 */
    f32 ribbon_frames_inv;  /* 0x24 */
    f32 ribbon_angle;       /* 0x28 */
    f32 cross_ribbon_angle; /* 0x2C */
    vu0_v4 aim_dir;         /* 0x30 */
    s32 glow_frames;        /* 0x40 */
    f32 glow_frames_inv;    /* 0x44 */
    s32 w48;                /* 0x48 */
    s32 rumble;             /* 0x4C */
    u8 pad50[0x10];         /* 0x50 */
    s32 charged;            /* 0x60 */
    s32 sfx;                /* 0x64 */
    f32 burst_angle;        /* 0x68 */
} ShockCannonVars;

typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;         /* 0x10 */
    u8 phase;           /* 0x20 */
    u8 pad21[0x68 - 0x21];
    ShockCannonVars *vars;/* 0x68 */
    u8 pad6C[0x98 - 0x6C];
    s32 w98;            /* 0x98 */
    u8 pad9C[0xAA - 0x9C];
    u16 class_id;            /* 0xAA */
    u8 padAC[0xC0 - 0xAC];
    vu0_v4 mat;         /* 0xC0 */
    vu0_v4 fwd;         /* 0xD0 */
} ShockCannonMoby;

typedef struct {
    u8 pad0[0x6C0];
    vu0_v4 v6C0;        /* 0x6C0 */
    vu0_v4 v6D0;        /* 0x6D0 */
    u8 pad6E0[0x10];
    vu0_v4 aim;         /* 0x6F0 */
    u8 pad700[0xBD8 - 0x700];
    u8 *pBD8;           /* 0xBD8 */
    u8 padBDC[0x1210 - 0xBDC];
    s32 fire_button;    /* 0x1210 */
    u8 pad1214[0x1220 - 0x1214];
    s32 i1220;          /* 0x1220 */
    u8 pad1224[0x1430 - 0x1224];
    u8 *lockon_target;  /* 0x1430 */
    u8 pad1434[0x16B0 - 0x1434];
    s32 mode;           /* 0x16B0 */
    u8 pad16B4[0x16D4 - 0x16B4];
    s32 w16D4;          /* 0x16D4 */
    s32 w16D8;          /* 0x16D8 */
    u8 pad16DC[0x25C0 - 0x16DC];
    u8 *moby;           /* 0x25C0 */
    s32 state;          /* 0x25C4 */
    u8 pad25C8[4];
    s32 w25CC;          /* 0x25CC */
    u8 pad25D0[0x25E9 - 0x25D0];
    u8 b25E9;           /* 0x25E9 */
    u8 pad25EA[3];
    u8 no_firing;       /* 0x25ED */
    u8 pad25EE[0x2874 - 0x25EE];
    s16 h2874;          /* 0x2874 */
    u8 pad2876[0x28BC - 0x2876];
    s32 aim_fire_wait; /* 0x28BC */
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

extern u8 shock_cannon_weapon_row[];
extern s32 shock_cannon_ammo[];
extern u8 item_flags[];
extern SoundSlot sound_slots_base[];
extern ShockCannonHero hero_00386B38;
extern u8 *hero_pad;
extern s32 level_current;
extern u8 zero_vector[8];
extern s32 challenge_current_index;
__asm__(".extern D_L01_001D7BE0, 4");
extern s32 shock_cannon_standing_fire_delay;
__asm__(".extern D_L01_001DDDB0, 4");
extern s32 shock_cannon_moving_core_ticks;
__asm__(".extern D_L01_001DDDB4, 4");
extern s32 shock_cannon_standing_core_ticks;
__asm__(".extern D_L01_001DDDB8, 4");
extern s32 shock_cannon_moving_ribbon_ticks;
__asm__(".extern D_L01_001DDDBC, 4");
extern s32 shock_cannon_standing_ribbon_ticks;
__asm__(".extern D_L01_001DDDC0, 4");
extern s32 shock_cannon_glow_ticks;
__asm__(".extern D_L01_001DDDE4, 4");
extern s32 shock_cannon_charged_warp_ticks;
__asm__(".extern D_L01_001DDDEC, 4");
extern f32 shock_cannon_dome_scale_y;
__asm__(".extern D_L01_001DDE04, 4");
extern f32 shock_cannon_dome_scale_x;
__asm__(".extern D_L01_001DDE08, 4");
extern f32 shock_cannon_flash_scale_y;
__asm__(".extern D_L01_001DDE10, 4");
extern f32 shock_cannon_flash_scale_x;
__asm__(".extern D_L01_001DDE14, 4");
extern f32 shock_cannon_muzzle_offset[2];
__asm__(".extern D_L01_001DDE20, 8");
extern s32 frame_counter;
extern s32 shock_cannon_warp_timer;
extern s32 shock_cannon_lance_timer;
extern s32 shock_cannon_flash_timer;
extern u8 shock_cannon_beam_start[8];
extern u8 shock_cannon_beam_end[8];
extern s32 D_L01_001E1EF0[1];
extern s32 D_L01_001E1EF4[1];
extern s32 shock_cannon_empty_click_armed;
extern CameraAxes camera_forward_00386B38;
extern GameCameraShake camera_transform_00386B38;
extern ShockCannonMoby *ball_touched_mobys[];
extern ParticleTextureTable particle_type_textures_00386B38;
extern u8 *hydra_glow_textures[];
extern vu0_v4 shock_cannon_lance_points[];
extern u8 shock_cannon_rumble_pattern[];
extern BeamRingParams shock_cannon_beam_numbers_00386B38;
extern WeaponRow weapon_table_l01_00386B38[];

extern void func_L01_0034C9F0(void *, s32, void *);
extern ShockCannonMoby *shock_cannon_ray_test_00386B38(void *, void *, void *, void *, f32);
extern void shock_cannon_flash_draw(u8 *);
extern void shock_cannon_domes_draw(u8 *);
extern void shock_cannon_muzzle_burst_00386B38(void *, void *);
extern void shock_cannon_shot_draw_00386B38(void *);
extern void shock_cannon_warp_00386B38(void *);
extern void shock_cannon_beam_draw(void);
extern s32 rumble_start(void *, void *);
extern void rumble_stop(s32, void *);
extern void reticle_marker_add(s32, void *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern s32 ball_damage(void *, s32, void *, void *, f32);
extern void frame_draw_callback_add(void *, void *);
extern s32 timer_tick(void *);
extern s32 timer_tick_short(void *);
extern void timer_tick_seconds_00386B38(void *);
extern void vec3_lerp(void *, void *, void *, f32);
extern void vec_scale(void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void moby_point_position(void *, s32, void *);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 rand_angle(void);
extern void rand_direction(void *, f32, f32);
extern void damage_queue(void *, void *);
extern void aim_at_target(void *, void *, void *, f32);
extern void particle_spawn_ray(void *, void *, s32, f32);
extern s32 sound_slot_active_for_moby(void *, s32);
extern void sound_stop(s32);
extern s32 moby_play_sound(s32, s32, void *);
extern s32 crosshair_colour(f32, f32);
extern void hero_fire_anim(s32);
extern void hero_change_state(s32, s32);
extern s32 ammo_use(s32, s32);
extern s32 ammo_get(s32);

/* Updates the Shock Cannon. Pressing fire shoots at once: a damaging sweep behind the muzzle and
   a cone of 26 rays. Holding it for 66 frames or more charges the gun, and releasing it then
   fires the lance beam. Also handles ammo, the charge sound and particles, rumble, camera shake
   and the draw callbacks. */
void shock_cannon_update(ShockCannonMoby *moby) {
    extern void draw_callback_add(void *, void *);
    extern void vec_rotate_axis(void *, void *, void *, f32);
    extern u8 *particle_spawn_ember(void *, void *, s32, s32, u32, s32, f32, f32, f32, f32, f32);
    extern u8 *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
    ShockCannonVars *vars = moby->vars;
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
    vu0_v4 muzzle_start;
    vu0_v4 v60;
    vu0_v4 v70;
    ShockCannonMoby *ray_hits[24];
    s32 saved_hit_words[24];
    vu0_v4 v140;
    vu0_v4 v150;
    s32 can_fire;
    s32 fire_triggered;

    if (moby->phase == 0) {
        moby->phase = 1;
        vars->core_frames = 0;
        vars->ribbon_frames = 0;
        vars->rumble = -1;
        vars->sfx = -1;
        shock_cannon_lance_timer = 0;
        item_flags[0x27] |= 0x22;
    }
    if (moby->phase == 6) {
        if (timer_tick_short(&vars->recover_frames) != 0) {
            moby_play_sound(2, 0, moby);
            moby->phase = 1;
        }
    }
    vec_rotate_by_matrix(&vars->muzzle, shock_cannon_muzzle_offset, &moby->mat);
    vec_add_ab(&vars->muzzle, &vars->muzzle, &moby->pos);
    if (hero_00386B38.state == 1) {
        hero_change_state(0x1D, 1);
    }
    timer_tick_seconds_00386B38(vars);
    if (hero_00386B38.state == 0x1D || hero_00386B38.mode != 0) {
        s32 id = crosshair_colour(0.95f, 150.0f);
        reticle_marker_add(0, moby, id, 0, 0x5B, -1, 4, 1.0f, 1.5707963705062866f, 90.0f, 0.5f, 0.5f, 30.0f, 55.0f);
    } else {
        hero_00386B38.w16D4 = 0;
        hero_00386B38.w16D8 = 0;
    }
    if (hero_00386B38.lockon_target != 0) {
        hero_00386B38.pBD8 = hero_00386B38.lockon_target;
    }
    can_fire = 1;
    if (hero_00386B38.state == 0x1D) {
        if (timer_tick(&hero_00386B38.aim_fire_wait) == 0) {
            can_fire = 0;
        }
    } else {
        hero_00386B38.aim_fire_wait = 0x21;
    }

    if ((*(s32 *)(hero_pad + 0x1A0) & hero_00386B38.fire_button) && ammo_get(-1) != 0 && hero_00386B38.no_firing == 0) {
        if (vars->charge == 0) {
            fire_triggered = 1;
        } else {
            fire_triggered = 0;
        }
        vars->charge++;
        if (sound_slot_active_for_moby(moby, vars->sfx) == 0) {
            vars->sfx = moby_play_sound(3, 4, moby);
        }
        if (vars->charge >= 0x42) {
            s32 i;
            vars->charged = 1;
            for (i = 0; i < 2; i++) {
                s32 life = (rand_int(10, 20) * 5 + 2) / 6;
                u8 *p = particle_spawn_sprite(&vars->muzzle, zero_vector, life, 0x965050, rand_int(-1, -3), 0x40, 0, 84000.0f,
                                          220499.984375f, -0.0004000000189989805f, 0);
                if (p != 0) {
                    p[2] = particle_type_textures_00386B38.p1A0[rand_int(0, 3)];
                }
            }
            u.b.shot0.vec = vars->muzzle;
            for (i = 0; i < 2; i++) {
                s32 life;
                u8 *p;
                u.b.shot0.vec.x += rand_range(-0.2f, 0.2f);
                u.b.shot0.vec.y += rand_range(-0.2f, 0.2f);
                u.b.shot0.vec.z += rand_range(-0.2f, 0.2f);
                life = (rand_int(10, 20) * 5 + 2) / 6;
                p = particle_spawn_sprite(&u.b.shot0.vec, zero_vector, life, 0x505096, rand_int(-1, -3), 0x40, 0, 84000.0f,
                                      220499.984375f, -0.0004000000189989805f, 0);
                if (p != 0) {
                    p[2] = particle_type_textures_00386B38.p184[rand_int(5, 7)];
                }
            }
            rand_direction(&u.b.shot0.vec, 0.025f, 0.15f);
            vec_add_ab(&u.b.shot0.vec, &u.b.shot0.vec, &vars->muzzle);
            vec_sub_ab(&u.a.v10, &vars->muzzle, &u.b.shot0.vec);
            vec_set_length(&u.a.v10, &u.a.v10, 0.015000000596046448f);
            particle_spawn_ray(&u.b.shot0.vec, &u.a.v10, 12, 1.0f);
            if (rand_below(2) != 0) {
                s32 r = (s32)rand_range_signed(1.0f, -1.0f);
                u8 *p = particle_spawn_ember(&vars->muzzle, zero_vector, 12, 6, 0x904020, r, 10.0f, 500.0f, 1.0f, 0.0f, 0.0f);
                if (p != 0) {
                    p[2] = hydra_glow_textures[0][1];
                }
            }
        } else {
            s32 i;
            for (i = 0; i < 2; i++) {
                s32 life = (rand_int(10, 20) * 5 + 2) / 6;
                u32 col = ((0xFF - vars->charge) << 16) | ((vars->charge + 0x80) << 8) | 0x20;
                u8 *p = particle_spawn_sprite(&vars->muzzle, zero_vector, life, col, rand_int(-1, -3), vars->charge / 3, 0, 21000.0f,
                                          115500.0f, -0.0004000000189989805f, 0);
                if (p != 0) {
                    p[2] = particle_type_textures_00386B38.p1A0[rand_int(0, 3)];
                }
            }
        }
    } else {
        if ((*(s32 *)(hero_pad + 0x1A4) & hero_00386B38.fire_button) && ammo_get(-1) == 0) {
            moby_play_sound(1, 0, moby);
        }
        fire_triggered = (vars->charge >= 0x42);
        vars->charge = 0;
        if (vars->sfx != -1) {
            u8 *sx = (u8 *)&sound_slots_base[vars->sfx];
            if (*(void **)(sx + 0xDC) == moby && sx[0xD0] != 0) {
                sound_stop(vars->sfx);
            }
        }
        vars->sfx = -1;
    }

    if (fire_triggered != 0 && moby->phase == 1 && vars->timer == 0.0f && hero_00386B38.i1220 >= 0x13 && can_fire != 0) {
        if (ammo_get(-1) != 0) {
            if (hero_00386B38.moby[0x43] == (weapon_table_l01_00386B38 + shock_cannon_weapon_row[0])->w24 || hero_00386B38.w25CC != 0 || hero_00386B38.h2874 != 0) {
                vars->w48 = 1;
                vars->fire_delay = (shock_cannon_standing_fire_delay * 5 + 2) / 6;
                vars->core_frames = (shock_cannon_standing_core_ticks * 5 + 2) / 6;
                vars->ribbon_frames = (shock_cannon_standing_ribbon_ticks * 5 + 2) / 6;
            } else {
                vars->fire_delay = 2;
                vars->w48 = 0;
                vars->core_frames = (shock_cannon_moving_core_ticks * 5 + 2) / 6;
                vars->ribbon_frames = (shock_cannon_moving_ribbon_ticks * 5 + 2) / 6;
            }
            if (vars->charged != 0) {
                s32 i;
                for (i = 0; i < 10; i++) {
                    ammo_use(-1, 1);
                }
            } else {
                ammo_use(-1, 1);
            }
            shock_cannon_empty_click_armed = 1;
            if (vars->charged != 0) {
                D_L01_001E1EF0[0] = 1;
                D_L01_001E1EF4[0] = frame_counter;
                shock_cannon_beam_numbers_00386B38.cC = 0x7F804020;
                shock_cannon_beam_numbers_00386B38.c10 = 0x7FFF4020;
                shock_cannon_beam_numbers_00386B38.w0 = 10;
                shock_cannon_beam_numbers_00386B38.w4 = 10;
                shock_cannon_beam_numbers_00386B38.f14 = 1.0f;
            }
            hero_fire_anim(-1);
            vars->rumble = rumble_start(shock_cannon_rumble_pattern, 0);
            moby->phase = 2;
            vars->burst_angle = rand_angle();
            if (vars->charged != 0) {
                shock_cannon_lance_timer = 0x19;
                shock_cannon_flash_timer = 0;
                shock_cannon_dome_scale_y = 1.0f;
                shock_cannon_dome_scale_x = 1.0f;
                shock_cannon_warp_timer = (shock_cannon_charged_warp_ticks * 5 + 2) / 6;
            } else {
                shock_cannon_flash_scale_y = 1.0f;
                shock_cannon_flash_timer = 0x11;
                shock_cannon_flash_scale_x = 1.0f;
                shock_cannon_warp_timer = 5;
                shock_cannon_lance_timer = 0;
            }
            vars->core_frames_inv = 1.0f / (f32)vars->core_frames;
            vars->ribbon_frames_inv = 1.0f / (f32)vars->ribbon_frames;
            vars->ribbon_angle = rand_angle();
            vars->cross_ribbon_angle = rand_angle();
            vars->glow_frames = (shock_cannon_glow_ticks * 5 + 2) / 6;
            vars->glow_frames_inv = 1.0f / (f32)vars->glow_frames;
        } else {
            if (vars->charged != 0 && shock_cannon_ammo[0] < 10) {
                vars->charged = 0;
            }
            if ((*(s32 *)(hero_pad + 0x1A4) & hero_00386B38.fire_button) || shock_cannon_empty_click_armed == 1) {
                moby_play_sound(3, 0, moby);
                shock_cannon_empty_click_armed = 0;
            }
        }
        if (!(((*(s32 *)(hero_pad + 0x1A0) & hero_00386B38.fire_button) || ((*(s32 *)(hero_pad + 0x1A0) & 8) && hero_00386B38.state == 0x1D)) &&
              ammo_get(-1) != 0 && hero_00386B38.b25E9 != 0) &&
            vars->rumble >= 0) {
            rumble_stop(vars->rumble, 0);
            vars->rumble = -1;
        }
    }

    if (shock_cannon_lance_timer > 0) {
        s32 i;
        rand_direction(&u.a.shot1.vec, 0.3f, 0.40000003576278687f);
        u.b.shot0.vec.w = 5627.925f;
        u.a.shot1.flags = 0x210000;
        u.a.shot1.w20 = 1;
        u.a.shot1.b18 = 3;
        u.a.shot1.b19 = 2;
        u.a.shot1.h1A = moby->class_id;
        u.a.shot1.dmg = (weapon_table_l01_00386B38 + shock_cannon_weapon_row[0])->damage * 10.0f;
        u.a.shot1.owner = moby;
        vec_scale(&u.a.v10, &moby->fwd, -1.35f);
        vec_add_ab(&u.a.v10, &u.a.v10, &moby->pos);
        vec_scale(&muzzle_start, &moby->mat, 0.275f);
        vec_add_ab(&u.a.v10, &u.a.v10, &muzzle_start);
        for (i = 0; i < 20; i++) {
            v60 = vars->muzzle;
            vec_scale(&v70, &hero_00386B38.aim, (f32)(i + 1) * 2.0f);
            vec_add_ab(&shock_cannon_lance_points[i], &v70, &v60);
            ball_damage(&shock_cannon_lance_points[i], 1, hero_00386B38.moby, &u.a.shot1, 1.5f);
        }
    }
    if (shock_cannon_lance_timer > 0 && shock_cannon_lance_timer < 0x19) {
        draw_callback_add(shock_cannon_beam_draw, moby);
    }
    if (shock_cannon_lance_timer == 8) {
        D_L01_001E1EF0[0] = 2;
        D_L01_001E1EF4[0] = frame_counter;
    }
    if (shock_cannon_lance_timer != 0) {
        s32 i, j;
        moby_point_position(moby, 0, &u.a.v10);
        *(vu0_q *)shock_cannon_beam_start = *(vu0_q *)&u.a.v10;
        if (hero_00386B38.h2874 != 0) {
            vec_scale(&u.b.shot0.vec, &moby->fwd, -10.0f);
        } else if (hero_00386B38.mode == 1) {
            vec_scale(&u.b.shot0.vec, &camera_forward_00386B38.v0, 40.0f);
        } else {
            vec_scale(&u.b.shot0.vec, &hero_00386B38.aim, 40.0f);
        }
        vec_add_ab((vu0_v4 *)shock_cannon_beam_end, &u.a.v10, &u.b.shot0.vec);
        for (j = 0; j < 5; j++) {
            s32 life;
            u8 *p;
            vec3_lerp(&u.a.shot1.vec, shock_cannon_beam_start, (vu0_v4 *)shock_cannon_beam_end, rand_range(0.0f, 1.0f));
            life = (rand_int(10, 18) * 5 + 2) / 6;
            p = particle_spawn_sprite(&u.a.shot1.vec, zero_vector, life, 0x804020, rand_int(-1, -3), 0x50, 0, 168000.0f,
                                  315000.0f, -0.0004000000189989805f, 0);
            if (p != 0) {
                p[2] = particle_type_textures_00386B38.p1A0[rand_int(0, 3)];
            }
        }
        for (i = 0; i < 1; i++) {
            s32 life = (rand_int(10, 18) * 5 + 2) / 6;
            u8 *p = particle_spawn_sprite(shock_cannon_beam_start, zero_vector, life, 0x804020, rand_int(-1, -3), 0x50, 0, 63000.00390625f,
                                      210000.0f, -0.0004000000189989805f, 0);
            if (p != 0) {
                p[2] = particle_type_textures_00386B38.p1A0[rand_int(0, 3)];
            }
        }
    }
    if (vars->fire_delay == 0) {
        timer_tick_short(&vars->ribbon_frames);
        timer_tick_short(&vars->core_frames);
        timer_tick(&vars->glow_frames);
        if (vars->core_frames != 0 || vars->ribbon_frames != 0) {
            draw_callback_add(shock_cannon_shot_draw_00386B38, moby);
        }
    }
    if (timer_tick(&shock_cannon_warp_timer) == 0) {
        frame_draw_callback_add(shock_cannon_warp_00386B38, moby);
    }
    if (timer_tick(&shock_cannon_lance_timer) == 0) {
        if (shock_cannon_lance_timer >= 0xD) {
            shock_cannon_dome_scale_y += 0.1f;
            shock_cannon_dome_scale_x += 0.1f;
        } else {
            shock_cannon_dome_scale_y -= 0.125f;
            shock_cannon_dome_scale_x -= 0.075f;
        }
        if (shock_cannon_lance_timer < 0x1A) {
            draw_callback_add(shock_cannon_beam_draw, moby);
        }
        draw_callback_add(shock_cannon_domes_draw, moby);
    }
    if (timer_tick(&shock_cannon_flash_timer) == 0) {
        if (shock_cannon_flash_timer >= 0xD) {
            shock_cannon_flash_scale_y += 0.5f;
            shock_cannon_flash_scale_x += 0.3f;
        } else {
            shock_cannon_flash_scale_y -= 0.3f;
            shock_cannon_flash_scale_x -= 0.2f;
        }
        draw_callback_add(shock_cannon_flash_draw, moby);
    }

    if (moby->phase == 2 || moby->phase == 3) {
        if (timer_tick_short(&vars->fire_delay) != 0) {
            if (hero_00386B38.pBD8 != 0) {
                aim_at_target(hero_00386B38.pBD8, &vars->muzzle, &hero_00386B38.aim, 1.0f);
                hero_00386B38.v6C0 = hero_00386B38.aim;
            }
            if (moby->phase == 2) {
                moby->phase = 3;
                shock_cannon_muzzle_burst_00386B38(moby, &vars->muzzle);
                vars->aim_dir = hero_00386B38.aim;
                draw_callback_add(shock_cannon_shot_draw_00386B38, moby);
                if (vars->charged != 0) {
                    moby_play_sound(0, 0, moby);
                } else {
                    moby_play_sound(4, 0, moby);
                }
                if (vars->w48 != 0) {
                    camera_transform_00386B38.w2C = 0;
                    camera_transform_00386B38.f20 = 0.12f;
                    camera_transform_00386B38.w28 = 0x19;
                    camera_transform_00386B38.w38 = 0x19;
                    camera_transform_00386B38.f30 = 0.12f;
                } else {
                    camera_transform_00386B38.w2C = 0;
                    camera_transform_00386B38.f20 = 0.06f;
                    camera_transform_00386B38.w28 = 0x19;
                    camera_transform_00386B38.w38 = 0x19;
                    camera_transform_00386B38.f30 = 0.06f;
                }
            } else {
                moby->phase = 6;
                vars->recover_frames = 0x11;
                if (vars->charged == 0) {
                    s32 i, count;
                    u.b.shot0.flags = 0x410000;
                    u.b.shot0.w20 = 1;
                    u.b.shot0.b18 = 3;
                    u.b.shot0.b19 = 2;
                    u.b.shot0.h1A = moby->class_id;
                    u.b.shot0.dmg = (weapon_table_l01_00386B38 + shock_cannon_weapon_row[0])->damage;
                    u.b.shot0.owner = moby;
                    for (i = 0; i < 4 && (!((challenge_current_index >= 0 && challenge_current_index < 9) || level_current == 0x1C || level_current == 0x16) || i < 1); i++) {
                        s32 n, j;
                        vec_scale(&u.b.v30, &moby->fwd, (f32)(i + 1) * -1.35f);
                        vec_add_ab(&u.b.v30, &u.b.v30, &moby->pos);
                        vec_scale(&u.b.v40, &moby->mat, (f32)(i + 1) * -0.175f);
                        vec_add_ab(&u.b.v30, &u.b.v30, &u.b.v40);
                        n = ball_damage(&u.b.v30, 1, hero_00386B38.moby, 0, (f32)i * 0.25f + 1.5f);
                        for (j = 0; j < n; j++) {
                            if (ball_touched_mobys[j] != (ShockCannonMoby *)hero_00386B38.moby) {
                                vec_scale(&u.b.shot0.vec, &moby->fwd, -1.75f);
                                u.b.shot0.vec.w = 5627.925f;
                                damage_queue(ball_touched_mobys[j], &u.b.shot0);
                                func_L01_0034C9F0(ball_touched_mobys[j], 39, moby);
                            }
                        }
                    }
                    if (vars->charged == 0) {
                        s32 k, r, q, p_i;
                        muzzle_start = vars->muzzle;
                        if (hero_00386B38.h2874 == 1) {
                            vec_scale(&u.b.v30, &moby->fwd, -1.0f);
                            vec_scale(&u.b.v40, &moby->mat, -1.0f);
                        } else if (hero_00386B38.mode == 1) {
                            u.b.v30 = camera_forward_00386B38.v0;
                            u.b.v40 = camera_forward_00386B38.v1;
                        } else {
                            u.b.v30 = hero_00386B38.v6C0;
                            u.b.v40 = hero_00386B38.v6D0;
                        }
                        vars->aim_dir = u.b.v30;
                        count = 0;
                        for (k = 0; k < 23; k++) {
                            ray_hits[k] = 0;
                            saved_hit_words[k] = 0;
                        }
                        /* Random rays in a cone around the aim. Each moby hit has its word at
                           +0x98 zeroed until all rays are cast, probably so that later rays pass
                           it by. */
                        for (r = 0; r < 23; r++) {
                            f32 ang;
                            ShockCannonMoby *hit;
                            vec_set_length(&v70, &u.b.v40, 1.0f);
                            vec_set_length(&v60, &vars->aim_dir, 1.0f);
                            ang = rand_range(0.0f, -17.0f) * 0.01745329238474369f;
                            vec_rotate_axis(&v140, &v60, &v70, ang);
                            vec_rotate_axis(&v140, &v140, &v60, rand_range(-170.0f, 170.0f) * 0.01745329238474369f);
                            vec_scale(&v140, &v140, 32.0f);
                            vec_add_ab(&v150, &muzzle_start, &v140);
                            hit = shock_cannon_ray_test_00386B38(moby, &muzzle_start, &v150, &u.b.shot0, ang);
                            if (hit != 0) {
                                saved_hit_words[count] = hit->w98;
                                ray_hits[count] = hit;
                                hit->w98 = 0;
                                count++;
                            }
                        }
                        for (q = 0; q < 3; q++) {
                            ShockCannonMoby *hit;
                            vec_set_length(&v150, &u.b.v40, 1.0f);
                            vec_set_length(&v140, &vars->aim_dir, 1.0f);
                            vec_rotate_axis(&v60, &v140, &v150, -0.2617993950843811f);
                            vec_rotate_axis(&v60, &v60, &v140, (f32)q * 0.3490658402442932f + -0.3490658402442932f);
                            vec_scale(&v60, &v60, 32.0f);
                            vec_add_ab(&v70, &muzzle_start, &v60);
                            hit = shock_cannon_ray_test_00386B38(moby, &muzzle_start, &v70, &u.b.shot0, -0.2617993950843811f);
                            if (hit != 0) {
                                saved_hit_words[count] = hit->w98;
                                ray_hits[count] = hit;
                                hit->w98 = 0;
                                count++;
                            }
                        }
                        for (p_i = 0; p_i < count; p_i++) {
                            ray_hits[p_i]->w98 = saved_hit_words[p_i];
                        }
                    }
                }
                vars->timer = 0.0f;
                vars->charged = 0;
                if (vars->sfx != -1) {
                    u8 *sx = (u8 *)&sound_slots_base[vars->sfx];
                    if (*(void **)(sx + 0xDC) == moby && sx[0xD0] != 0) {
                        sound_stop(vars->sfx);
                    }
                }
                vars->sfx = -1;
            }
        }
    }
}
/* localdecomp:end func_L01_00386B38 */

/* localdecomp:start func_L01_003882A0 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec_003882A0;
typedef struct { u8 pad[0x46]; u8 kind; } RayHitClass;
typedef struct { u8 pad[0x24]; RayHitClass *cls; } Moby_003882A0;
typedef struct { u8 pad[0x18]; Moby_003882A0 *moby; } CollHit;
typedef struct { u8 pad[0x6C]; f32 damage; u8 tail[0x80]; } WeaponRow_003882A0;

extern CollHit coll_result;
extern Vec_003882A0 coll_hit_point_l01;
extern WeaponRow_003882A0 weapon_table_l01_003882A0[];
extern u8 shock_cannon_weapon_row[];
extern s32 hero_moby[];

/* shock_cannon_ray_test: tests one of the Shock Cannon's rays from start to end. On a hit, the
 * distance sets the damage (all of it under 10 u, 3/4 under 14, 1/2 under 20, else 1/8), queued on
 * the moby hit; returns that moby if its class is of kind 5, else 0. */
Moby_003882A0 *shock_cannon_ray_test(void *gun, Vec_003882A0 *start, Vec_003882A0 *end, Vec_003882A0 *shot, f32 radius) {
    extern void vec_set_length(void *, void *, f32);
    extern s32 coll_line(void *, void *, s32, s32, s32);
    extern void *shock_cannon_ray_spawn_003882A0(void *, void *, void *, s32, f32);
    extern f32 vec_distance(void *, void *);
    extern void damage_queue(void *, void *);
    extern void func_L01_0034C9F0(void *, s32, void *);
    Vec_003882A0 delta;
    f32 damage, dist;
    Moby_003882A0 *moby, *ret;
    Vec_003882A0 *hit_pos;

    vec_sub_ab(shot, end, start);
    vec_set_length(shot, shot, 1.5f);
    shot->w = 5627.925f;
    if (coll_line(start, end, 16, hero_moby[0], 0)) {
        vec_sub_ab(&delta, end, start);
        vec_set_length(&delta, &delta, 1.0f);
        hit_pos = &coll_hit_point_l01;
        vec_sub_ab(&delta, hit_pos, start);
        shock_cannon_ray_spawn_003882A0(start, &delta, hit_pos, 1, radius);
        if (((s32 *)hit_pos)[-2]) {
            damage = ((WeaponRow_003882A0 *)weapon_table_l01_003882A0)[shock_cannon_weapon_row[0]].damage;
            dist = vec_distance(hit_pos, start);
            if (dist < 10.0f) ((f32 *)shot)[7] = damage;
            else if (dist < 14.0f) ((f32 *)shot)[7] = damage * 0.75f;
            else if (dist < 20.0f) ((f32 *)shot)[7] = damage * 0.5f;
            else ((f32 *)shot)[7] = damage * 0.125f;
            damage_queue(coll_result.moby, shot);
            func_L01_0034C9F0(coll_result.moby, 39, gun);
            moby = coll_result.moby;
            ret = 0;
            if (moby != 0) {
                RayHitClass *cls = moby->cls;
                ret = moby;
                if (cls == 0 || cls->kind != 5) ret = 0;
            }
        } else {
            ret = 0;
        }
    } else {
        vec_sub_ab(&delta, end, start);
        shock_cannon_ray_spawn_003882A0(start, &delta, end, 0, -1.0f);
        ret = 0;
    }
    return ret;
}
/* localdecomp:end func_L01_003882A0 */

/* localdecomp:start func_L01_003884D8 */
#include "vu0.h"

extern void vec_scale(void *, void *, f32);
extern f32 shock_cannon_flash_scale_x;
extern f32 shock_cannon_flash_scale_y;
extern f32 shock_cannon_flash_depth;
extern s32 shock_cannon_flash_inner_texture;
extern s32 shock_cannon_flash_outer_texture;
__asm__(".extern D_L01_001DDE14,4");
__asm__(".extern D_L01_001DDE10,4");
__asm__(".extern D_L01_001DDE0C,4");
__asm__(".extern D_L01_001DDE30,4");
__asm__(".extern D_L01_001DDE34,4");
extern f32 shock_cannon_flash_scroll;
extern s32 shock_cannon_flash_timer;

/* Draws the two nested ring fans just ahead of the muzzle after an uncharged Shock Cannon shot,
   pointing along the aim and fading with the flash timer. Their texture scroll advances each
   call. */
void shock_cannon_flash_draw(u8 *moby) {
    extern f32 vec_length_xy(void *);
    extern f32 fast_atan2(f32,f32);
    extern void matrix_from_angles(s128 *,S_38C110v *);
    extern void fx_ring_fan(s128 *,s32,u32,s32,s32,f32);
    s128 matrix[4];
    S_38C110v pos;
    S_38C110v back;
    S_38C110v angles;
    S_38C110v offset;
    u8 *forward=moby+0xD0;
    pos=*(S_38C110v *)(*(u8 **)(moby+0x68)+0x10);
    vec_scale(&back,forward,-1.0f);
    angles.x=0;
    angles.y=-fast_atan2(vec_length_xy(&back),back.z) + -1.5707964f;
    angles.z=fast_atan2(back.x,back.y);
    angles.w=1.0f;
    matrix_from_angles(matrix,&angles);
    vec_scale(&offset,forward,-1.0f);
    vec_scale(&offset,&offset,5.0f);
    vec_add_ab(&pos,&pos,&offset);
    matrix[3]=*(s128 *)&pos;
    vec_scale(&matrix[0],&matrix[0],shock_cannon_flash_scale_x);
    vec_scale(&matrix[1],&matrix[1],shock_cannon_flash_scale_y);
    vec_scale(&matrix[2],&matrix[2],shock_cannon_flash_depth);
    shock_cannon_flash_scroll+=0.2f;
    if (shock_cannon_flash_scroll>=7.0f) shock_cannon_flash_scroll-=7.0f;
    fx_ring_fan(matrix,shock_cannon_flash_inner_texture,((shock_cannon_flash_timer*5)<<24)|0xFF8080,4,1,shock_cannon_flash_scroll);
    vec_scale(&matrix[0],&matrix[0],shock_cannon_flash_scale_x*1.25f);
    vec_scale(&matrix[1],&matrix[1],shock_cannon_flash_scale_y*1.25f);
    fx_ring_fan(matrix,shock_cannon_flash_outer_texture,((shock_cannon_flash_timer*3)<<24)|0xBF0530,2,1,shock_cannon_flash_scroll);
}
/* localdecomp:end func_L01_003884D8 */

/* localdecomp:start func_L01_003886E8 */
typedef struct {
    u8 pad0[0x16B0]; s32 mode;
    u8 pad16B4[0x25C0 - 0x16B4]; u8 *camera;
    u8 pad25C4[0x2874 - 0x25C4]; s16 aiming;
} Hero_003886E8;
extern Hero_003886E8 hero_003886E8;
extern s128 camera_forward;
extern f32 shock_cannon_dome_depth, shock_cannon_dome_scale_y, shock_cannon_dome_scale_x;
extern s32 shock_cannon_dome_texture_a, shock_cannon_dome_texture_b, shock_cannon_dome_texture_c;
extern s32 shock_cannon_lance_timer;
extern f32 shock_cannon_dome_scroll_a, shock_cannon_dome_scroll_b, shock_cannon_dome_scroll_c;
__asm__(".extern D_L01_001DDE00, 4");
__asm__(".extern D_L01_001DDE04, 4");
__asm__(".extern D_L01_001DDE08, 4");
__asm__(".extern D_L01_001DDDF4, 4");
__asm__(".extern D_L01_001DDDF8, 4");
__asm__(".extern D_L01_001DDDFC, 4");

/* shock_cannon_domes_draw: the Shock Cannon lance's three spinning domes (fx_dome), from the gun
 * along the aim, the camera's facing, or the scripted direction, opening out along the lance. */
void shock_cannon_domes_draw(u8 *moby) {
    extern void moby_point_position(void *, s32, void *);
    extern f32 vec_length_xy(void *);
    extern f32 fast_atan2(f32, f32);
    extern void matrix_from_angles(s128 *, S_38C110v *);
    extern void vec_rotate_axis(f32 *, f32 *, f32 *, f32);
    extern void fx_ring_fan(s128 *, s32, u32, s32, s32, f32);
    struct { s128 matrix[4], position, direction; S_38C110v rotation; s128 offset; } v;
    moby_point_position(moby, 0, &v.position);
    if (hero_003886E8.aiming) {
        vec_scale(&v.direction, moby + 0xD0, -1.0f);
    } else if (hero_003886E8.mode == 1) {
        v.direction = camera_forward;
    } else {
        v.direction = *(s128 *)(hero_003886E8.camera + 0xC0);
    }
    v.rotation.x = 0.0f;
    v.rotation.y = -fast_atan2(vec_length_xy(&v.direction), ((f32 *)&v.direction)[2]) + -1.57079637f;
    v.rotation.z = fast_atan2(((f32 *)&v.direction)[0], ((f32 *)&v.direction)[1]);
    v.rotation.w = 1.0f;
    matrix_from_angles(v.matrix, &v.rotation);
    if (hero_003886E8.aiming) {
        vec_scale(&v.offset, moby + 0xD0, -1.0f);
    } else if (hero_003886E8.mode == 1) {
        v.offset = camera_forward;
    } else {
        v.offset = *(s128 *)(hero_003886E8.camera + 0xC0);
    }
    vec_scale(&v.offset, &v.offset, shock_cannon_dome_depth - 0.5f);
    vec_add_ab(&v.position, &v.position, &v.offset);
    v.matrix[3] = v.position;
    vec_scale(&v.matrix[0], &v.matrix[0], shock_cannon_dome_scale_x);
    vec_scale(&v.matrix[1], &v.matrix[1], shock_cannon_dome_scale_y);
    vec_scale(&v.matrix[2], &v.matrix[2], shock_cannon_dome_depth);
    /* each dome's spin, wrapped at 7 */
    shock_cannon_dome_scroll_a += 0.15f;
    if (shock_cannon_dome_scroll_a >= 7.0f) shock_cannon_dome_scroll_a -= 7.0f;
    shock_cannon_dome_scroll_b += 0.1f;
    if (shock_cannon_dome_scroll_b >= 7.0f) shock_cannon_dome_scroll_b -= 7.0f;
    shock_cannon_dome_scroll_c += 0.05f;
    if (shock_cannon_dome_scroll_c >= 7.0f) shock_cannon_dome_scroll_c -= 7.0f;
    vec_rotate_axis((f32 *)&v.matrix[0], (f32 *)&v.matrix[0], (f32 *)&v.matrix[2], 0.785398185f);
    vec_rotate_axis((f32 *)&v.matrix[1], (f32 *)&v.matrix[1], (f32 *)&v.matrix[2], 0.785398185f);
    fx_ring_fan(v.matrix, shock_cannon_dome_texture_a, (shock_cannon_lance_timer << 25) | 0x804020, 8, 1, shock_cannon_dome_scroll_a);
    vec_rotate_axis((f32 *)&v.matrix[0], (f32 *)&v.matrix[0], (f32 *)&v.matrix[2], -1.57079637f);
    vec_rotate_axis((f32 *)&v.matrix[1], (f32 *)&v.matrix[1], (f32 *)&v.matrix[2], -1.57079637f);
    fx_ring_fan(v.matrix, shock_cannon_dome_texture_b, (shock_cannon_lance_timer << 25) | 0x801040, 8, 1, shock_cannon_dome_scroll_b);
    fx_ring_fan(v.matrix, shock_cannon_dome_texture_c, (shock_cannon_lance_timer << 25) | 0x804010, 8, 1, shock_cannon_dome_scroll_c);
    vec_scale(&v.matrix[0], &v.matrix[0], 1.1f);
    vec_scale(&v.matrix[1], &v.matrix[1], 1.1f);
    fx_ring_fan(v.matrix, 10, (shock_cannon_lance_timer << 24) | 0xD20A40, 6, 1, shock_cannon_dome_scroll_a);
}
/* localdecomp:end func_L01_003886E8 */

/* localdecomp:start func_L01_00388AC8 */
#include "vu0.h"
typedef struct {
    u8 pad_0[0x110];
    s128 velocity;              /* 0x110 */
    u8 pad_120[0x360 - 0x120];
    s32 moving;                 /* 0x360 */
    u8 pad_364[0x6C0 - 0x364];
    S_38C110v axes[2];          /* 0x6C0 */
} Hero_00388AC8;
extern Hero_00388AC8 hero_00388AC8;
extern u8 *particle_type_textures[];

/* A burst of 20 smoke puffs (particle_spawn_smoke) and embers (particle_spawn_ember) from position,
 * thrown out along a direction tilted 20 deg about the hero's axes and spun by a random angle each
 * time, carrying 1.7 x the hero's velocity when he moves. */
void shock_cannon_muzzle_burst(void *unused, s128 *position) {
    extern void vec_rotate_axis(f32 *, f32 *, f32 *, f32);
    extern void vec_scale(void *, void *, f32);
    extern f32 rand_range(f32, f32);
    extern f32 angle_add(f32, f32);
    extern f32 rand_range_signed(f32, f32);
    extern u8 *particle_spawn_smoke(void *, f32, f32, f32, f32, s32, void *, u32, s32);
    extern u8 *particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
    extern void quaternion_from_axis_angle(void *, void *, f32);
    extern void quat_rotate_vec(void *, void *, void *);
    S_38C110v spin, direction, base, origin, velocity, point, inherited, offset;
    s32 i, kind;
    f32 angle = 0.0f;
    u8 *particle;

    *(s128 *)&base = 0;
    base.x = 0.3f;
    base.y = -1.0f;
    base.w = 1.0f;
    *(s128 *)&origin = *position;
    vec_rotate_axis((f32 *)&base, (f32 *)&hero_00388AC8.axes[0], (f32 *)&hero_00388AC8.axes[1], 0.34906584f);
    direction = base;
    qzero(&inherited);
    if (hero_00388AC8.moving)
        vec_scale(&inherited, &hero_00388AC8.velocity, 1.7f);
    vec_scale(&offset, &hero_00388AC8.axes[0], 0.4f);
    vec_add_ab(&origin, &origin, &offset);
    for (i = 0; i < 20; i++) {
        angle = angle_add(angle, rand_range(0.0f, 0.62831855f));
        vec_scale(&velocity, &direction, rand_range(0.24000001f, 0.32000002f));
        vec_add_ab(&velocity, &velocity, &inherited);
        point.x = origin.x + rand_range_signed(0.0f, 0.3f);
        point.y = origin.y + rand_range_signed(0.0f, 0.3f);
        point.z = origin.z + rand_range_signed(0.0f, 0.3f);
        kind = (s32)rand_range_signed(1.0f, 2.0f);
        particle = particle_spawn_smoke(&point, 0.0f, 1.0f, 1.01f, rand_range(0.2f, 0.75f) * 210000.0f, kind,
                                     &hero_00388AC8.velocity, 0x7FFFFFFF, 0);
        if (particle) {
            u8 *p;
            particle[3] = 72;
            *(s16 *)(particle + 10) = 50;
            p = particle + 0x20;
            particle[9] = 68;
            *(f32 *)(p + 0x1C) = 4.0f;
            *(s32 *)(p + 4) = 3;
            p[10] = 48;
            p[11] = particle[10];
        }
        point.x = origin.x + rand_range_signed(0.0f, 0.6f);
        point.y = origin.y + rand_range_signed(0.0f, 0.6f);
        point.z = origin.z + rand_range_signed(0.0f, 0.6f);
        {
            f32 size = rand_range(0.2f, 1.75f);
            vec_sub_ab(&point, &point, &velocity);
            particle = particle_spawn_ember(&point, &velocity, 5, 127, 0x404040, kind, size * 210000.0f, 500.0f, 0.95f, 0.0f, 0.0f);
        }
        if (particle) particle[2] = particle_type_textures[0x5B][1];
        if (fabs_asm(angle) > 0.00001f) {
            quaternion_from_axis_angle(&spin, &hero_00388AC8.axes[0], angle);
            quat_rotate_vec(&direction, &base, &spin);
        }
    }
    {
        f32 scale = rand_range(8.0f, 12.0f) * 0.020000001f;
        vec_scale(&base, &hero_00388AC8.axes[0], scale);
    }
}
/* localdecomp:end func_L01_00388AC8 */

/* localdecomp:start func_L01_00388EE0 */
typedef struct {
    vu0_v4 pos[4];
    u32 colour[4];
    f32 uv[4][2];
    u8 pad70[0x20];
} FxQuad;
typedef struct { u8 pad[0x150]; s16 h150; s16 h152; } ScreenSize;
typedef struct {
    u8 pad_0[0x8];
    s16 core_frames;
    s16 ribbon_frames;
    u8 pad_C[4];
    vu0_v4 pos;
    f32 core_frames_inv;
    f32 ribbon_frames_inv;
    f32 ribbon_angle;
    f32 cross_ribbon_angle;
    vu0_v4 aim_dir;
    s32 glow_frames;
    f32 glow_frames_inv;
    u8 pad_48[0x68 - 0x48];
    f32 burst_angle;
} Vars_00388EE0;
typedef struct {
    u8 pad_0[0x10];
    f32 x, y, z;
    u8 pad_1C[0x68 - 0x1C];
    Vars_00388EE0 *vars;
} Moby_00388EE0;
typedef struct {
    u8 pad_0[0x80];
    f32 x, y;
    u8 pad_88[0x25C4 - 0x88];
    s32 state;
} Hero_00388EE0;
typedef struct { u8 pad[0x140]; f32 x, y; } Cam_00388EE0;
extern ScreenSize screen_state_00388EE0;
extern Hero_00388EE0 hero_00388EE0;
extern Cam_00388EE0 game_camera;
extern vu0_v4 camera_transform;
extern f32 shock_cannon_star_length, shock_cannon_star_base_half_width, shock_cannon_star_tip_half_width, shock_cannon_ribbon_start_width, shock_cannon_ribbon_end_width;
extern f32 shock_cannon_ribbon_spin_degrees, shock_cannon_cross_ribbon_spin_degrees, shock_cannon_glow_half_size, shock_cannon_screen_flash_alpha;
__asm__(".extern D_L01_001DDDC4, 4");
__asm__(".extern D_L01_001DDDC8, 4");
__asm__(".extern D_L01_001DDDCC, 4");
__asm__(".extern D_L01_001DDDD0, 4");
__asm__(".extern D_L01_001DDDD4, 4");
__asm__(".extern D_L01_001DDDD8, 4");
__asm__(".extern D_L01_001DDDDC, 4");
__asm__(".extern D_L01_001DDDE0, 4");
__asm__(".extern D_L01_001DDDE8, 4");

/* the four corners of a ribbon quad: centre +/- a (along) +/- b (across), through t */
static __inline__ void ribbon_00388EE0(FxQuad *q, vu0_v4 *c, vu0_v4 *a, vu0_v4 *b, vu0_v4 *t) {
    vec_add_ab(t, c, a);
    vec_add_ab(&q->pos[0], t, b);
    vec_sub_ab(&q->pos[1], t, b);
    vec_sub_ab(t, c, a);
    vec_add_ab(&q->pos[2], t, b);
    vec_sub_ab(&q->pos[3], t, b);
}

/* the beam moby's draw: an 8-way starburst core of quads, 40 sparks around the hero (unless in state 7),
   two rotating cross ribbons and, when vars->w40 is set, a glow ribbon and the screen flash */
void shock_cannon_shot_draw(Moby_00388EE0 *moby) {
    extern void gravity_direction(void *, void *, s32);
    extern void vec_set_length(void *, void *, f32);
    extern void fx_quad_setup(void *, s32, s32, s32);
    extern void quaternion_from_axis_angle(void *, void *, f32);
    extern void quat_rotate_vec(void *, void *, void *);
    extern void vec3_cross(void *, void *, void *);
    extern void fx_quad_draw(void *, s32, s32);
    extern f32 fast_atan2(f32, f32);
    extern f32 rand_range_signed(f32, f32);
    extern f32 angle_add(f32, f32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern s32 rand_int(s32, s32);
    extern u8 *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
    extern void fx_screen_rect(s32, s32, s32, s32, s32);
    extern void vec_scale(void *, void *, f32);
    extern void packet_set_gs_register(s32, s32);
    extern u8 *particle_type_textures[];
    FxQuad quad;
    vu0_v4 pos, hit, dir, c, d, e, f, h100, h110, h120, h130, h140, h150;
    Vars_00388EE0 *vars = moby->vars;
    s32 i, j, life, spin, colour;
    f32 k, core_fade, angle, ribbon_width;
    u8 *p;

    *(vu0_q *)&pos = *(vu0_q *)&vars->pos;
    gravity_direction(&pos, &hit, 1);
    vec_sub_ba(&dir, &camera_transform, &pos);
    vec_set_length(&dir, &dir, 1.0f);
    if (vars->core_frames != 0) {
        core_fade = (f32)vars->core_frames * vars->core_frames_inv;
        fx_quad_setup(&quad, 0x1A, 1, 0x80);
        colour = ((s32)(core_fade * 255.0f) << 24) | 0xFF4020;
        quad.colour[0] = quad.colour[1] = quad.colour[2] = quad.colour[3] = colour;
        quad.uv[0][0] = 0.5f; quad.uv[0][1] = 0.0f;
        quad.uv[1][0] = 0.5f; quad.uv[1][1] = 1.0f;
        quad.uv[2][0] = 1.0f; quad.uv[2][1] = 0.0f;
        quad.uv[3][0] = 1.0f; quad.uv[3][1] = 1.0f;

        vec_scale(&c, &hit, shock_cannon_star_length);
        vec_add_ab(&d, &pos, &c);
        quaternion_from_axis_angle(&e, &dir, vars->burst_angle);
        quat_rotate_vec(&c, &c, &e);
        for (i = 0; i < 8; i++) {
            vec3_cross(&f, &dir, &c);
            vec_set_length(&f, &f, shock_cannon_star_base_half_width);
            vec_add_ab(&quad.pos[0], &pos, &f);
            vec_sub_ab(&quad.pos[1], &pos, &f);
            vec_scale(&f, &f, shock_cannon_star_tip_half_width / shock_cannon_star_base_half_width);
            vec_add_ab(&h100, &pos, &c);
            vec_add_ab(&quad.pos[2], &h100, &f);
            vec_sub_ab(&quad.pos[3], &h100, &f);
            fx_quad_draw(&quad, 0, 0);
            if (i < 7) {
                quaternion_from_axis_angle(&e, &dir, 0.7853982f);
                quat_rotate_vec(&c, &c, &e);
            }
        }
        if (hero_00388EE0.state != 7) {
            for (j = 39; j >= 0; j--) {
                angle = fast_atan2(hero_00388EE0.x - game_camera.x, hero_00388EE0.y - game_camera.y);
                rand_range_signed(1.0f, 2.0f);
                f.x = moby->x + rand_range_signed(0.0f, 0.15f);
                f.y = moby->y + rand_range_signed(0.0f, 0.15f);
                f.z = moby->z - 0.3f;
                angle = angle_add(angle, rand_range_signed(0.0f, -6.2831855f));
                h100.x = fast_cos(angle) * 0.20000002f;
                h100.y = fast_sin(angle) * 0.20000002f;
                h100.z = 0.0f;
                life = (rand_int(10, 30) * 5 + 2) / 6;
                spin = rand_int(-2, -4);
                p = particle_spawn_sprite(&f, &h100, life, 0x707070, spin, 0x40, 0, 63000.004f, 168000.0f, 0.0f, 0);
                if (p != 0) {
                    p[2] = particle_type_textures[23][0];
                }
            }
        }
    }
    k = (f32)vars->ribbon_frames * vars->ribbon_frames_inv;
    vars->ribbon_angle = angle_add(vars->ribbon_angle, shock_cannon_ribbon_spin_degrees * 0.017453292f);
    vars->cross_ribbon_angle = angle_add(vars->cross_ribbon_angle, shock_cannon_cross_ribbon_spin_degrees * 0.017453292f);
    fx_quad_setup(&quad, 0x3D, 1, 0x80);
    colour = ((s32)(k * 20.0f) << 24) | 0xFF8080;
    quad.uv[0][0] = 0.0f; quad.uv[0][1] = 0.0f;
    quad.uv[1][0] = 0.0f; quad.uv[1][1] = 1.0f;
    quad.uv[2][0] = 1.0f; quad.uv[2][1] = 0.0f;
    quad.uv[3][0] = 1.0f; quad.uv[3][1] = 1.0f;
    quad.colour[0] = quad.colour[1] = quad.colour[2] = quad.colour[3] = colour;
    vec_scale(&c, &vars->aim_dir, k * -16.0f + 16.0f);
    vec_add_ba(&d, &pos, &c);
    vec_sub_ab(&e, &camera_transform, &d);
    vec_set_length(&e, &e, 1.0f);
    quaternion_from_axis_angle(&f, &e, vars->ribbon_angle);
    vec3_cross(&h100, &e, &hit);
    vec3_cross(&h110, &h100, &e);
    quat_rotate_vec(&h120, &h110, &f);
    ribbon_width = shock_cannon_ribbon_end_width + (shock_cannon_ribbon_start_width - shock_cannon_ribbon_end_width) * k;
    vec_set_length(&h120, &h120, ribbon_width);
    vec3_cross(&h130, &e, &h120);
    vec_set_length(&h130, &h130, ribbon_width);
    ribbon_00388EE0(&quad, &d, &h120, &h130, &h140);
    fx_quad_draw(&quad, 0, 0);
    quaternion_from_axis_angle(&f, &e, vars->cross_ribbon_angle);
    quat_rotate_vec(&h120, &h110, &f);
    vec_scale(&h120, &h120, ribbon_width);
    vec3_cross(&h130, &e, &h120);
    vec_set_length(&h130, &h130, ribbon_width);
    ribbon_00388EE0(&quad, &d, &h120, &h130, &h140);
    fx_quad_draw(&quad, 0, 0);
    if (vars->glow_frames != 0) {
        k = (f32)vars->glow_frames * vars->glow_frames_inv;
        fx_quad_setup(&quad, 0xB, 4, 0x80);
        colour = ((s32)(k * 255.0f) << 24) | 0x808080;
        quad.colour[0] = quad.colour[1] = quad.colour[2] = quad.colour[3] = colour;
        vec_scale(&h150, &dir, -0.1f);
        vec_add_ba(&d, &camera_transform, &h150);
        vec3_cross(&h130, &dir, &hit);
        vec_set_length(&h130, &h130, shock_cannon_glow_half_size);
        vec3_cross(&h120, &h130, &dir);
        vec_set_length(&h120, &h120, shock_cannon_glow_half_size);
        ribbon_00388EE0(&quad, &d, &h120, &h130, &h140);
        fx_quad_draw(&quad, 0, 0);
        colour = ((s32)(shock_cannon_screen_flash_alpha * k) << 24) | 0x808080;
        quad.colour[0] = quad.colour[1] = quad.colour[2] = quad.colour[3] = colour;
        packet_set_gs_register(0x42, 0x48);
        fx_screen_rect(0, screen_state_00388EE0.h152, 0, screen_state_00388EE0.h150, quad.colour[0]);
    }
}
/* localdecomp:end func_L01_00388EE0 */

/* localdecomp:start func_L01_00389798 */
typedef struct {
    u8 pad_0[0x10];
    u8 position[0x10];
} ShotVars_389798;
typedef struct {
    u8 pad_0[0x68];
    ShotVars_389798 *vars;
} Moby_389798;

/* The screen warp's timer: 6 frames for an uncharged shot, 27 charged (0x1E1F20 on NTSC-U) */
extern s32 shock_cannon_warp_timer;
extern void shock_cannon_warp_draw(void *position, s32 texture, s32 alpha, f32 a, f32 b, f32 c, f32 d);

/* shock_cannon_warp: the Shock Cannon's screen warp each frame its timer runs: texture 66 at
   5 x the timer; the four floats (1, 0, 0, 0.9) aren't read */
void shock_cannon_warp(Moby_389798 *shot) {
    shock_cannon_warp_draw(shot->vars->position, 0x42, shock_cannon_warp_timer * 5, 1.0f, 0.0f, 0.0f, 0.9f);
}
/* localdecomp:end func_L01_00389798 */

/* localdecomp:start func_L01_003897E8 */
/* The charged lance's beam state (0x1E1F50 on NTSC-U); declared small so its address is one la,
   as retail builds it. */
extern u8 shock_cannon_beam_start[8];
/* The beam's numbers: fade times, half width, texture spacing (0x2B3C90 on NTSC-U) */
extern u8 shock_cannon_beam_numbers[];
extern void fx_beam_rings(void *beam, void *numbers);

/* shock_cannon_beam_draw: draws the Shock Cannon's charged lance beam with fx_beam_rings:
   texture 69 from the gun 40 u along the aim */
void shock_cannon_beam_draw(void) {
    fx_beam_rings(shock_cannon_beam_start, shock_cannon_beam_numbers);
}
/* localdecomp:end func_L01_003897E8 */

/* localdecomp:start func_L01_00389810 */
extern s32 video_wide_buffer;
extern s16 screen_state[];
extern s32 shock_cannon_warp_texture;
__asm__(".extern D_L01_001DDE38, 4");
extern s32 shock_cannon_warp_mix_colour;
__asm__(".extern D_L01_001DDE40, 4");
extern s32 shock_cannon_warp_alpha_a;
__asm__(".extern D_L01_001DDE44, 4");
extern s32 shock_cannon_warp_alpha_b;
__asm__(".extern D_L01_001DDE48, 4");
extern s32 shock_cannon_warp_alpha_c;
__asm__(".extern D_L01_001DDE4C, 4");
extern s32 shock_cannon_warp_alpha_d;
__asm__(".extern D_L01_001DDE50, 4");
extern s32 shock_cannon_warp_mix_alpha_a;
__asm__(".extern D_L01_001DDE54, 4");
extern s32 shock_cannon_warp_mix_alpha_b;
__asm__(".extern D_L01_001DDE58, 4");
extern s32 shock_cannon_warp_mix_alpha_c;
__asm__(".extern D_L01_001DDE5C, 4");
extern s32 shock_cannon_warp_mix_alpha_d;
__asm__(".extern D_L01_001DDE60, 4");
extern s32 shock_cannon_warp_mix_u0;
__asm__(".extern D_L01_001DDE64, 4");
extern s32 shock_cannon_warp_mix_v0;
__asm__(".extern D_L01_001DDE68, 4");
extern s32 shock_cannon_warp_mix_u1;
__asm__(".extern D_L01_001DDE6C, 4");
extern s32 shock_cannon_warp_mix_v1;
__asm__(".extern D_L01_001DDE70, 4");
extern s32 shock_cannon_warp_mix_texture;
__asm__(".extern D_L01_001DDE94, 4");
extern void gs_alpha_blend_state_add(void);
/* the file's earlier blocks declare it with a 32-bit value; these calls pass the full 64-bit GS register */
extern void packet_set_gs_register(s32, unsigned long);
extern unsigned long fx_tex0(s32 a);
extern void fx_screen_rect_textured(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, long i, long j);

/* shock_cannon_warp_draw: the screen warp, texture 66 into the frame's alpha in four mirrored quarters, then the frame's copy mixed in */
void shock_cannon_warp_draw(void *position, s32 texture, s32 alpha, f32 a, f32 b, f32 c, f32 d) {
    long tex, col;

    gs_alpha_blend_state_add();
    if (video_wide_buffer != 0) {
        shock_cannon_warp_mix_texture = -1;
        shock_cannon_warp_mix_u1 = 0xEC;
        shock_cannon_warp_mix_v1 = 0xF0;
    }
    ((void (*)(s32, long))packet_set_gs_register)(0x47, 0x513F1);
    ((void (*)(s32, long))packet_set_gs_register)(0x42, ((long)shock_cannon_warp_alpha_a | ((long)shock_cannon_warp_alpha_b << 2) | ((long)shock_cannon_warp_alpha_c << 4) | ((long)shock_cannon_warp_alpha_d << 6)) | (0x8000L << 24));
    tex = fx_tex0(shock_cannon_warp_texture);
    col = (s32)((alpha << 24) | 0x7F7F7F);
    fx_screen_rect_textured(0, 0, (s32)((f32)screen_state[0xA8] * 0.5f), (s32)((f32)screen_state[0xA9] * 0.5f), 0, 0, 0xFF, 0xFF, col, tex);
    fx_screen_rect_textured(screen_state[0xA8], 0, -(s32)((f32)screen_state[0xA8] * 0.5f), (s32)((f32)screen_state[0xA9] * 0.5f), 0, 0, 0xFF, 0xFF, col, tex);
    fx_screen_rect_textured(0, screen_state[0xA9], (s32)((f32)screen_state[0xA8] * 0.5f), -(s32)((f32)screen_state[0xA9] * 0.5f), 0, 0, 0xFF, 0xFF, col, tex);
    fx_screen_rect_textured(screen_state[0xA8], screen_state[0xA9], -(s32)((f32)screen_state[0xA8] * 0.5f), -(s32)((f32)screen_state[0xA9] * 0.5f), 0, 0, 0xFF, 0xFF, col, tex);
    ((void (*)(s32, long))packet_set_gs_register)(0x42, ((long)shock_cannon_warp_alpha_a | ((long)shock_cannon_warp_alpha_b << 2) | ((long)shock_cannon_warp_alpha_c << 4) | ((long)shock_cannon_warp_alpha_d << 6)) | (0x8000L << 24));
    ((void (*)(s32, long))packet_set_gs_register)(0x42, ((long)shock_cannon_warp_mix_alpha_a | ((long)shock_cannon_warp_mix_alpha_b << 2) | ((long)shock_cannon_warp_mix_alpha_c << 4) | ((long)shock_cannon_warp_mix_alpha_d << 6)) | (0x8000L << 24));
    fx_screen_rect_textured(0, 0, screen_state[0xA8], screen_state[0xA9], shock_cannon_warp_mix_u0, shock_cannon_warp_mix_v0, shock_cannon_warp_mix_u1, shock_cannon_warp_mix_v1, shock_cannon_warp_mix_colour, fx_tex0(shock_cannon_warp_mix_texture));
}
/* localdecomp:end func_L01_00389810 */

/* localdecomp:start func_L01_00389B00 */
#include "vu0.h"
typedef struct {
    s128 start;             /* 0x00 */
    u8 pad_10[0x10];
    vu0_v4 velocity;           /* 0x20 */
    u8 pad_30[4];
    s32 owner;                 /* 0x34 */
    s32 life;                  /* 0x38 */
    f32 fade;                  /* 0x3C */
    u8 pad_40[0x10];
    vu0_v4 tail;               /* 0x50 */
    f32 value;                 /* 0x60 */
} ShockRayVars;
typedef struct ShockRayMoby {
    u8 pad_0[0x10];
    s128 pos;                  /* 0x10 */
    u8 b20;                    /* 0x20 */
    u8 pad_21[0xF];
    u8 b30;                    /* 0x30 */
    u8 b31;                    /* 0x31 */
    u16 h32;                   /* 0x32 */
    u16 h34;                   /* 0x34 */
    u8 pad_36[0x68 - 0x36];
    ShockRayVars *vars;       /* 0x68 */
} ShockRayMoby;
extern u8 *moby_spawn(s32, s32);
extern void vec_set_length(void *, void *, f32);
extern void shock_cannon_hit_sparks(void *);

/* Spawns a Shock Cannon ray moby (class 0x1883) at the ray's end point, with its tail starting
   just behind the start and moving 0.16 u a frame along the direction for 17 frames, and throws
   sparks at the end point. value is the ray's angle off the aim in radians; returns the moby, or
   0. */
ShockRayMoby *shock_cannon_ray_spawn(s128 *start, void *direction, s128 *end, s32 owner, f32 value)
{
    ShockRayMoby *moby = (ShockRayMoby *)moby_spawn(0x1883, 0x80);
    if (moby != 0) {
        ShockRayVars *vars = moby->vars;
        s128 *end_pos = &moby->pos;
        vu0_v4 tail_offset;
        moby->b30 = 0xFF;
        moby->b20 = 0;
        moby->h32 = 0xFF;
        moby->b31 = 1;
        moby->h34 |= 0x41;
        vec_set_length(&vars->velocity, direction, 0.16000001f);
        vars->start = *start;
        moby->pos = *end;
        vec_set_length(&tail_offset, &vars->velocity, -1.5f);
        vec_add_ab(&vars->tail, start, &tail_offset);
        vars->value = value;
        vars->owner = owner;
        vars->fade = 0.05882353f;
        vars->life = 17;
        shock_cannon_hit_sparks(end_pos);
    }
    return moby;
}
/* localdecomp:end func_L01_00389B00 */

/* localdecomp:start func_L01_00389C28 */
#include "vu0.h"
typedef struct { vu0_v4 old, normal, copy, center, spawn; } ShockRayWork;
extern u8 zero_vector[] __attribute__((section(".sdata")));
extern u8 *sparkle_textures[];
extern u8 *particle_type_textures[];
/* Updates a Shock Cannon ray moby: moves its tail, draws the glow and random flame particles
   along the ray, and removes it when its life runs out or it leaves the world bounds (2 to 1021
   on each axis). */
void shock_cannon_ray_update(u8 *moby) {
    extern void gravity_direction(void *, void *, s32);
    extern s32 hero_ground_carry_check(void);
    extern void vec_copy_unless_flag(void *, void *);
    extern s32 timer_tick(void *);
    extern void moby_remove(u8 *);
    extern void vec_set_length(void *, void *, f32);
    extern s32 rand_below(s32);
    extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern void shock_cannon_ray_draw(void *);
    extern void draw_callback_add(void (*)(void *), void *);
    extern f32 rand_range(f32, f32);
    extern void vec3_lerp(void *, void *, void *, f32);
    extern f32 rand_range_signed(f32, f32);
    ShockRayWork work;
    u8 *vars=*(u8 **)(moby+0x68);
    u8 *particle;
    s32 spin, life, i;
    f32 t, angle, size;
    *(vu0_q *)&work.old=*(vu0_q *)(moby+0x10);
    gravity_direction(moby+0x10,&work.normal,1);
    *(vu0_q *)&work.copy=*(vu0_q *)(moby+0x10);
    /* Carry the ray along with the ground the hero stands on. */
    if (hero_ground_carry_check()) {
        vec_copy_unless_flag(moby+0x10,moby+0x10);
        vec_copy_unless_flag(vars+0x50,vars+0x50);
        vec_copy_unless_flag(vars,vars);
    }
    if (moby[0x20]==0) {
        vec_add_ab(vars+0x50, vars+0x50, vars+0x20);
        if (timer_tick(vars+0x38)) {
            moby_remove(moby);
            return;
        }
        vec_set_length(&work.center,vars+0x20,-0.5f);
        vec_add_ab(&work.center, moby+0x10, &work.center);
        spin=rand_below(255);
        hero_ground_carry_check();
        particle=particle_spawn_flame(&work.center,zero_vector,2,0x802020,spin,32,16,420000.0f,420000.0f,0.0f,2);
        if (particle) particle[2]=*sparkle_textures[0];
        spin=(spin+128)%255;
        particle=particle_spawn_flame(&work.center,zero_vector,2,0x802020,spin,32,16,420000.0f,420000.0f,0.0f,2);
        if (particle) particle[2]=*sparkle_textures[0];
        draw_callback_add(shock_cannon_ray_draw,moby);
        for (i=1;i>=0;i--) {
            u8 *first;
            u8 *second;
            t=rand_range(0.0f,1.0f);
            vec3_lerp(&work.spawn,vars,&work.center,t);
            spin=rand_below(255);
            angle=-(*(f32 *)(vars+0x60)*180.0f/3.1415927f);
            t*=20.0f;
            t-=angle;
            angle*=0.01f;
            life=t;
            size=1.8f-angle*5.0f;
            if (life>=10) life=9;
            else if (life<2) life=2;
            work.spawn.x+=rand_range_signed(0.0f,0.04f);
            work.spawn.y+=rand_range_signed(0.0f,0.04f);
            work.spawn.z+=rand_range_signed(0.0f,0.04f);
            life=(life*5+2)/6;
            first=particle_spawn_flame(&work.spawn,vars+0x20,life,0x808080,spin,48,0,size*210000.0f,size*0.2f*210000.0f,0.0f,2);
            if (first) first[2]=particle_type_textures[91][1];
            size*=0.5f;
            second=particle_spawn_flame(&work.spawn,vars+0x20,life,0x808080,spin,48,0,size*210000.0f,size*0.2f*210000.0f,0.0f,2);
            if (second) second[2]=particle_type_textures[91][1];
        }
    }
    if (*(f32 *)(moby+0x10)<2.0f || *(f32 *)(moby+0x10)>1021.0f ||
        *(f32 *)(moby+0x14)<2.0f || *(f32 *)(moby+0x14)>1021.0f ||
        *(f32 *)(moby+0x18)<2.0f || *(f32 *)(moby+0x18)>1021.0f) moby_remove(moby);
}
/* localdecomp:end func_L01_00389C28 */

/* localdecomp:start func_L01_0038A0F8 */
#include "vu0.h"
typedef struct {
    vu0_v4 position[4];
    u32 colour[4];
    f32 uv[4][2];
    u8 pad70[0x20];
} Quad_0038A0F8;
extern s32 shock_cannon_ray_blend_texture;
extern s32 shock_cannon_ray_add_texture;
extern vu0_v4 camera_position;
__asm__(".extern D_L01_001DDEA0, 4");
__asm__(".extern D_L01_001DDEA4, 4");

/* shock_cannon_ray_draw: draws the Shock Cannon's ray (class 0x1883) from the moby to the end point
 * in its vars (+0x50) as camera-facing quads, their u scrolled by vars+0x30 each frame: the first
 * texture in (0x20, 0x40, 0x80) blended over two halves, then the second in (0, 0x40, 0xFF), its
 * alpha 96 x life x fade. */
void shock_cannon_ray_draw(u8 *moby) {
    extern void fx_quad_setup(Quad_0038A0F8 *, s32, s32, s32);
    extern void fx_quad_draw(Quad_0038A0F8 *, s32, s32);
    extern void vec_scale(void *, void *, f32);
    extern void vec3_cross(void *, void *, void *);
    extern void vec_set_length(void *, void *, f32);
    Quad_0038A0F8 quad;
    vu0_v4 eye, step, end, side;
    u8 *vars;
    f32 intensity, *uv;
    s32 i;
    u32 colour;

    vars = *(u8 **)(moby + 0x68);
    if (moby == 0) return;
    if (moby[0x20] == 0xFE) return;
    if (moby[0x20] == 0xFD) return;
    if (vars == 0) return;
    intensity = (f32)*(s32 *)(vars + 0x38) * *(f32 *)(vars + 0x3C);
    fx_quad_setup(&quad, shock_cannon_ray_blend_texture, 0, 0x80);
    colour = ((s32)(intensity * 96.0f) << 24) | 0x804020;
    quad.colour[1] = colour;
    quad.colour[0] = colour;
    quad.colour[3] = colour;
    quad.colour[2] = colour;
    quad.uv[0][0] = 0.0f;
    quad.uv[0][1] = 0.0f;
    quad.uv[1][0] = 0.0f;
    quad.uv[1][1] = 1.0f;
    quad.uv[2][0] = 1.0f;
    quad.uv[2][1] = 0.0f;
    quad.uv[3][0] = 1.0f;
    quad.uv[3][1] = 1.0f;
    uv = &quad.uv[0][0];
    for (i = 3; i >= 0; i--, uv += 2) {
        *uv += *(f32 *)(vars + 0x30);
        if (*uv >= 7.0f) *uv -= 7.0f;
    }
    *(f32 *)(vars + 0x30) += 0.1f;
    if (*(f32 *)(vars + 0x30) >= 4.0f) *(f32 *)(vars + 0x30) -= 4.0f;
    vec_sub_ab(&eye, moby + 0x10, &camera_position);
    vec_sub_ab(&step, vars + 0x50, moby + 0x10);
    vec_scale(&step, &step, 0.5f);
    vec_add_ba(&end, moby + 0x10, &step);
    vec3_cross(&side, &eye, &step);
    vec_set_length(&side, &side, 1.4f);
    vec_add_ba(&quad.position[0], moby + 0x10, &side);
    vec_sub_ab(&quad.position[1], moby + 0x10, &side);
    vec_set_length(&side, &side, 0.6f);
    vec_add_ba(&quad.position[2], &end, &side);
    vec_sub_ba(&quad.position[3], &end, &side);
    fx_quad_draw(&quad, 0, 0);
    quad.colour[0] = quad.colour[2];
    quad.colour[1] = quad.colour[3];
    quad.colour[3] = 0x204080;
    quad.colour[2] = 0x204080;
    *(vu0_q *)&quad.position[0] = *(vu0_q *)&quad.position[2];
    *(vu0_q *)&quad.position[1] = *(vu0_q *)&quad.position[3];
    vec_add_ba(&quad.position[2], &quad.position[2], &step);
    vec_add_ab(&quad.position[3], &quad.position[3], &step);
    fx_quad_draw(&quad, 0, 0);
    fx_quad_setup(&quad, shock_cannon_ray_add_texture, 1, 0x80);
    colour = ((s32)(intensity * 96.0f) << 24) | 0xFF4000;
    quad.uv[0][0] = 0.0f;
    quad.uv[0][1] = 0.0f;
    quad.uv[1][0] = 0.0f;
    quad.uv[1][1] = 1.0f;
    quad.colour[1] = colour;
    quad.uv[2][0] = 1.0f;
    quad.uv[2][1] = 0.0f;
    quad.uv[3][0] = 1.0f;
    quad.colour[0] = colour;
    quad.colour[3] = 0xFF4000;
    quad.uv[3][1] = 1.0f;
    quad.colour[2] = 0xFF4000;
    vec_set_length(&side, &side, 0.6f);
    vec_add_ba(&quad.position[0], moby + 0x10, &side);
    vec_sub_ab(&quad.position[1], moby + 0x10, &side);
    vec_add_ab(&end, moby + 0x10, &step);
    vec_add_ba(&end, &end, &step);
    vec_add_ab(&quad.position[2], &end, &side);
    vec_sub_ab(&quad.position[3], &end, &side);
    fx_quad_draw(&quad, 0, 0);
}
/* localdecomp:end func_L01_0038A0F8 */

/* localdecomp:start func_L01_0038A4B8 */
#include "vu0.h"
extern vu0_v4 camera_position;
extern u8 *particle_type_textures[];

/* Throws 15 ember particles from the given point in random directions, spread up to 80 degrees
   either side of the direction to the camera. */
void shock_cannon_hit_sparks(void *p) {
    extern f32 fast_atan2(f32, f32);
    extern f32 rand_range(f32, f32);
    extern f32 rand_range_signed(f32, f32);
    extern f32 angle_add(f32, f32);
    extern void dir_from_angles(void *, f32, f32, f32);
    extern u8 *particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
    vu0_v4 *origin = p;
    vu0_v4 to_camera, velocity, position;
    f32 angle, speed, tilt, yaw;
    f32 life;
    s32 kind, i;
    u8 *particle;

    vec_sub_ab(&to_camera, &camera_position, origin);
    angle = fast_atan2(to_camera.x, to_camera.y);
    for (i = 14; i >= 0; i--) {
        speed = rand_range(0.5f, 1.0f);
        kind = rand_range_signed(1.0f, 2.0f);
        rand_range(0.05f, 0.2f);
        life = 210000.0f;
        tilt = rand_range(0.0f, 1.3962634f);
        yaw = angle_add(angle, rand_range_signed(0.0f, 1.3962634f));
        dir_from_angles(&velocity, speed * 0.020000001415610313f, yaw, tilt);
        position.x = origin->x + rand_range_signed(0.0f, 0.1f);
        position.y = origin->y + rand_range_signed(0.0f, 0.1f);
        position.z = origin->z + rand_range_signed(0.0f, 0.1f);
        particle = particle_spawn_ember(&position, &velocity, 25, 127, 0x7F7F7F, kind,
            rand_range(0.05f, 0.2f) * life, 500.0f, 1.0f, 0.0f, 2.0f);
        if (particle) particle[2] = particle_type_textures[0x5B][1];
    }
}
/* localdecomp:end func_L01_0038A4B8 */

/* localdecomp:start func_L01_0038A708 */
typedef struct {
    u8 pad_0[0x1D8];
    s32 i1D8;                  /* 0x1D8 */
    u8 pad_1DC[0x6F0 - 0x1DC];
    S_38C110v aim;             /* 0x6F0 */
    u8 pad_700[0x1210 - 0x700];
    s32 fire_button;           /* 0x1210 */
    u8 pad_1214[0x1220 - 0x1214];
    s32 i1220;                 /* 0x1220 */
    u8 pad_1224[0x1430 - 0x1224];
    u8 *lockon_target;         /* 0x1430 */
    u8 pad_1434[0x25C0 - 0x1434];
    u8 *body_moby;             /* 0x25C0 */
    s32 state;                 /* 0x25C4 */
    u8 pad_25C8[0x25E9 - 0x25C8];
    u8 b25E9;                  /* 0x25E9 */
    u8 pad_25EA[0x25ED - 0x25EA];
    u8 no_firing;              /* 0x25ED */
    u8 pad_25EE[0x28BC - 0x25EE];
    s32 aim_fire_wait;      /* 0x28BC */
} Hero_0038A708;
typedef struct {
    u8 pad_0[0x10];
    u8 landing[0x10];          /* 0x10 */
    f32 timer;                 /* 0x20 */
    s32 w24;                   /* 0x24 */
    s32 w28;                   /* 0x28 */
    s32 rumble;                /* 0x2C */
} NitroGunVars;
typedef struct {
    u8 pad_0[0x20];
    u8 phase;                  /* 0x20 */
    u8 pad_21[0x42 - 0x21];
    u8 b42;                    /* 0x42 */
    u8 b43;                    /* 0x43 */
    u8 pad_44[0x60 - 0x44];
    u8 b60;                    /* 0x60 */
    u8 pad_61[0x68 - 0x61];
    NitroGunVars *vars;       /* 0x68 */
} NitroGunMoby;
typedef struct { u8 pad_0[0x50]; f32 rate; u8 pad_54[0xF0 - 0x54]; } Row_0038A708;
typedef struct { s32 w[5]; } Skip_0038A708;
typedef struct { s32 w[6]; } Skip2_0038A708;
extern Hero_0038A708 hero_0038A708;
extern u8 *hero_pad;
extern s32 level_current;
extern u8 nitro_weapon_row[];
extern u8 D_L01_001DAFF0_0038A708;
extern s32 level_custom_gravity_0038A708;
extern s32 D_L01_001E1F10_0038A708;
extern f32 D_L01_001DDEA8_0038A708;
__asm__(".extern D_L01_001DDEA8_0038A708, 4");
extern f32 D_L01_001DDEAC_0038A708;
__asm__(".extern D_L01_001DDEAC_0038A708, 4");
extern f32 D_L01_001DDEB0_0038A708;
__asm__(".extern D_L01_001DDEB0_0038A708, 4");
extern f32 D_L01_001DDEB4_0038A708;
__asm__(".extern D_L01_001DDEB4_0038A708, 4");
extern Skip_0038A708 D_L01_001DDEB8_0038A708;
extern Skip2_0038A708 D_L01_001DDED0_0038A708;
extern u8 D_L01_002B3C60_0038A708[];
extern Row_0038A708 weapon_table_l01_0038A708[];
extern void moby_point_position(void *, s32, void *);
extern void moby_anim_blend_flags_0038A708(u8 *, s32, s32, s32, s32);
extern u8 *moby_damage_record(void *);
extern s32 timer_tick(void *);
extern u8 *gun_aim_target_0038A708(void *, void *, f32, f32, f32, f32, void *, s32, s32, s32, f32, s32, void *, s32, s32, s32);
extern void nitro_v5_arc_0038A708(void *, void *, void *, s32, f32, f32, f32, f32);
extern s32 throw_landing_find_0038A708(f32, void *, void *, void *, void *, void *, s32, s32);
extern void hero_fire_stop_0038A708(void);
extern s32 ammo_use_0038A708(s32, s32);
extern void hero_fire_anim_0038A708(s32);
extern s32 rumble_start_0038A708(void *, void *);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);
extern void nitro_charge_spawn(void *, void *, void *, s32, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern s32 ammo_get_0038A708(s32);
extern void rumble_stop_0038A708(s32, void *);
extern s32 timer_tick_seconds_0038A708(void *);
extern void draw_callback_add_0038A708(void *, void *);
extern void nitro_v5_marker_draw_0038A708(void *);

/* Updates the Nitro Launcher V5: picks a target (the lock-on if it has health, else an
   auto-aim), works out the lob velocity and landing point, and fires a charge while fire is held
   and ammo lasts. It also runs the rumble and fire delay and adds the landing marker draw. */
void nitro_v5_update(NitroGunMoby *moby)
{
    NitroGunVars *vars = moby->vars;
    u8 *target;
    S_38C110v muzzle;
    union { Skip_0038A708 skip; S_38C110v dir; } u;
    Skip2_0038A708 boss_skip;
    s32 aim_point;
    s32 boss_aim_point;
    s32 can_fire;

    moby_point_position(moby, 0, &muzzle);
    if (moby->b42 == moby->b43 && (moby->b60 & 2))
        moby_anim_blend_flags_0038A708((u8 *)moby, 1, 0, 2, 0);
    target = 0;
    if (hero_0038A708.lockon_target != 0 && hero_0038A708.lockon_target[0x20] != 0xFE &&
        hero_0038A708.lockon_target[0x20] != 0xFD) {
        f32 *health = (f32 *)moby_damage_record(hero_0038A708.lockon_target);
        if (health != 0 && 0.0f < *health)
            target = hero_0038A708.lockon_target;
    }
    can_fire = 1;
    if (hero_0038A708.state == 0x1D || hero_0038A708.state == 1) {
        if (timer_tick(&hero_0038A708.aim_fire_wait) == 0)
            can_fire = 0;
    } else {
        hero_0038A708.aim_fire_wait = 0x21;
        if (target == 0) {
            u.skip = D_L01_001DDEB8_0038A708;
            target = gun_aim_target_0038A708(&muzzle, &hero_0038A708.aim, 0.39269909262657166f, 1.5707963705062866f,
                                       11.100000381469727f, 0.0f, &aim_point, 0, 0, 0, 0.0f, 0, &u.skip, 1, -1, 0);
        }
    }
    /* A special case on level 5 with a longer auto-aim range and its own lob speeds. */
    if (D_L01_001DAFF0_0038A708 != 0 && level_current == 5) {
        boss_skip = D_L01_001DDED0_0038A708;
        target = gun_aim_target_0038A708(&muzzle, &hero_0038A708.aim, 0.8726646304130554f, 1.0471975803375244f,
                                   30.0f, 0.0f, &boss_aim_point, 0, 0, 0, 0.0f, 0, &boss_skip, 1, -1, 0);
        if (target != 0 && *(s16 *)(target + 0xAA) == 0x1A13) {
            D_L01_001DDEA8_0038A708 = 10.0f;
            D_L01_001DDEB4_0038A708 = 50.0f;
        } else {
            D_L01_001DDEA8_0038A708 = 12.0f;
            D_L01_001DDEB4_0038A708 = 12.5f;
        }
    } else if (level_custom_gravity_0038A708 != 0) {
        D_L01_001DDEA8_0038A708 = 6.0f;
        D_L01_001DDEB4_0038A708 = 12.5f;
    } else {
        D_L01_001DDEA8_0038A708 = 12.0f;
        D_L01_001DDEB4_0038A708 = 12.5f;
    }
    nitro_v5_arc_0038A708(&u.dir, &muzzle, target, 0, D_L01_001DDEAC_0038A708, D_L01_001DDEA8_0038A708,
                      D_L01_001DDEB4_0038A708 * 0.020000001415610313f, D_L01_001DDEB0_0038A708 * 0.0004000000189989805f);
    vars->w24 = throw_landing_find_0038A708(D_L01_001DDEB0_0038A708 * 0.0004000000189989805f, &muzzle, &u.dir, vars, vars->landing,
                                  moby, 0, 0);
    switch (moby->phase) {
    case 0:
        moby->phase = 1;
        vars->rumble = -1;
        vars->timer = 0.0f;
        vars->w28 = 0;
    case 1:
        if (hero_0038A708.i1D8 >= 0x12)
            hero_fire_stop_0038A708();
        if (can_fire && vars->timer == 0.0f && hero_0038A708.no_firing == 0 &&
            (*(s32 *)(hero_pad + 0x1A0) & hero_0038A708.fire_button) &&
            hero_0038A708.i1220 >= 0x13) {
            if (ammo_use_0038A708(-1, 1)) {
                D_L01_001E1F10_0038A708 = 1;
                hero_fire_anim_0038A708(-1);
                vars->rumble = rumble_start_0038A708(D_L01_002B3C60_0038A708, 0);
                moby_anim_blend_flags_0038A708((u8 *)moby, 2, 0, 2, 0);
                if (target != 0)
                    vec_rotate_axis(&u.dir, &u.dir, hero_0038A708.body_moby + 0xD0, -0.17453292012214661f);
                else
                    vec_rotate_axis(&u.dir, &u.dir, hero_0038A708.body_moby + 0xD0, 0.08726646006107330f);
                if (vec_length(&u.dir) > 0.6000000238418579f)
                    vec_set_length(&u.dir, &u.dir, 0.4400000274181366f);
                nitro_charge_spawn(&muzzle, &u.dir, moby, 1, 0);
                moby_play_sound(0, 0, moby);
                vars->timer = 1.0f / (weapon_table_l01_0038A708 + nitro_weapon_row[0])->rate;
            } else if ((*(s32 *)(hero_pad + 0x1A4) & hero_0038A708.fire_button) || D_L01_001E1F10_0038A708 == 1) {
                moby_play_sound(1, 0, moby);
                D_L01_001E1F10_0038A708 = 0;
            }
            if (!((*(s32 *)(hero_pad + 0x1A0) & hero_0038A708.fire_button) && ammo_get_0038A708(-1) &&
                  hero_0038A708.b25E9 != 0) && vars->rumble >= 0) {
                rumble_stop_0038A708(vars->rumble, 0);
                vars->rumble = -1;
            }
        }
        break;
    }
    timer_tick_seconds_0038A708(&vars->timer);
    draw_callback_add_0038A708(nitro_v5_marker_draw_0038A708, moby);
}
/* localdecomp:end func_L01_0038A708 */

/* localdecomp:start func_L01_0038ACE8 */

extern s32 ammo_get(s32);
extern void landing_marker_draw(u8 *, u8 *, s32, s32, f32);

/* Draws the landing marker at the point the Nitro Launcher's lob will reach, if a landing was
   found and there is ammo. */
void nitro_v5_marker_draw(NitroMarkerMoby *moby) {
    u8 *vars = moby->inner;
    if (*(s32 *)(vars + 36) == 0) {
        return;
    }
    if (ammo_get(-1)) {
        landing_marker_draw(vars, vars + 16, 0, 1, 1.0f);
    }
}
/* localdecomp:end func_L01_0038ACE8 */

/* localdecomp:start func_L01_0038AD40 */
#include "vu0.h"
typedef int u128_4C4A18 __attribute__((mode(TI)));
typedef struct {
    u128_4C4A18 pos;
    f32 x10;
    f32 x14;
    f32 x18;
    u8 *x1C;
} E_4C4A18;
typedef struct {
    u8 pad0[872];
    s16 x368;
    u8 pad36A[8790];
    u8 *body_moby;
} S_4C4A18;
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
typedef struct { u8 pad[0x368]; s16 state; u8 gap[0x25C0-0x36A]; u8 *camera; s32 mode; u8 gap2[0x25ED-0x25C8]; u8 disabled; } Hero_004C7438;
extern S_4C4A18 hero_0038AD40;
extern s32 gravity_cylinder_mode;
extern s32 level_custom_gravity;
extern u8 *hero_pad;
extern Vec4_004C4AD8 camera_forward_0038AD40;
/* Works out the launch velocity of a lobbed shot into out. It aims at the target moby if there
   is one, else at a point between minimum and maximum units away along the aim, and returns the
   velocity that gets there at horizontal speed `speed` under `acceleration` along the down
   direction. */
void nitro_v5_arc(Vec4_004C4AD8 *out, Vec4_004C4AD8 *start, u8 *target_moby, u8 *aim_moby,
                     f32 minimum, f32 maximum, f32 speed, f32 acceleration) {
    extern void vec_scale(void *, void *, f32);
    extern void gravity_direction(u128_4C4A18 *, E_4C4A18 *, s32);
    extern void hero_change_state(s32, s32);
    extern s32 pad_button_for(s32, s32);
    extern void vec_set_length(void *, void *, f32);
    extern f32 vec3_dot(Vec4_004C4AD8 *, T_004C4AD8 *);
    extern void vec3_cross(Vec4_004C4AD8 *, Vec4_004C4AD8 *, T_004C4AD8 *);
    extern f32 fast_sin(f32);
    extern f32 fast_cos(f32);
    extern void front_mat3_from_quat(Vec4_004C4AD8 *, Vec4_004C4AD8 *);
    extern void matrix_multiply(Vec4_004C4AD8 *, Vec4_004C4AD8 *, Vec4_004C4AD8 *);
    extern f32 vec_length(void *);
    extern f32 quad_ease_out(f32);
    extern void vec_rotate_by_matrix(void *, void *, void *);
    extern u8 *moby_damage_record(void *);
    Vec4_004C4AD8 flat, temp, down, target_pos, to_target, vertical;
    Vec4_004C4AD8 from, to, fall, drop;
    Vec4_004C4AD8 basis[4];
    Vec4_004C4AD8 quat, axis, unit, rotated[3], matrix[3], point;
    f32 distance, denominator, plane, angle, flight_frames, inv_frames;
    f32 *data;
    if (aim_moby) {
        *(u128_4C4A18 *)&basis[0] = *(u128_4C4A18 *)(aim_moby+0x10);
        *(u128_4C4A18 *)&basis[1] = *(u128_4C4A18 *)(aim_moby+0xC0);
        *(u128_4C4A18 *)&basis[2] = *(u128_4C4A18 *)(aim_moby+0xD0);
        *(u128_4C4A18 *)&basis[3] = *(u128_4C4A18 *)(aim_moby+0xE0);
    } else {
        *(u128_4C4A18 *)&basis[0] = *(u128_4C4A18 *)(hero_0038AD40.body_moby+0x10);
        *(u128_4C4A18 *)&basis[1] = *(u128_4C4A18 *)((u8 *)&hero_0038AD40+0x6C0);
        *(u128_4C4A18 *)&basis[2] = *(u128_4C4A18 *)((u8 *)&hero_0038AD40+0x6D0);
        *(u128_4C4A18 *)&basis[3] = *(u128_4C4A18 *)((u8 *)&hero_0038AD40+0x6E0);
    }
    out->x=1; out->y=0; out->z=0; out->w=0;
    if (hero_0038AD40.x368 && !gravity_cylinder_mode)
        vec_scale(&down,(Vec4_004C4AD8 *)(hero_0038AD40.body_moby+0xE0),-1.0f);
    else gravity_direction((u128_4C4A18 *)&basis[0],(E_4C4A18 *)&down,0);
    distance=maximum;
    if (!target_moby) {
        if (((Hero_004C7438 *)&hero_0038AD40)->mode==1) hero_change_state(29,1);
        if ((*(s32 *)(hero_pad+0x1A0)&pad_button_for(4,0)) && !((Hero_004C7438 *)&hero_0038AD40)->disabled) {
            vec_set_length(&unit,&camera_forward_0038AD40,1.0f);
            angle=vec3_dot(&unit,(T_004C4AD8 *)&down);
            vec_scale(&temp,&down,angle);
            vec_sub_ab(&flat, &unit, &temp);
            vec_set_length(&flat,&flat,1.0f);
            vec3_cross(&axis,&unit,(T_004C4AD8 *)&flat);
            angle=vec3_dot(&unit,(T_004C4AD8 *)&flat)*0.5f;
            vec_scale(&quat,&axis,fast_sin(angle));
            quat.w=fast_cos(angle);
            front_mat3_from_quat(&quat,matrix);
            matrix_multiply(rotated,matrix,&camera_forward_0038AD40);
            plane=-vec3_dot(&basis[0],(T_004C4AD8 *)&down);
            vec_set_length(&point,&camera_forward_0038AD40,1.0f);
            denominator=vec3_dot(&down,(T_004C4AD8 *)&point);
            if (denominator>0.0f) {
                vec_scale(&point,&point,(vec3_dot(&down,(T_004C4AD8 *)((u8 *)&camera_forward_0038AD40-0x20))+plane)/denominator);
                vec_sub_ba(&point, (u8 *)&camera_forward_0038AD40 - 0x20, &point);
                vec_sub_ba(&point, &point, (u8 *)&camera_forward_0038AD40 - 0x20);
                angle=vec3_dot(&point,(T_004C4AD8 *)&down);
                vec_scale(&temp,&down,angle);
                vec_sub_ab(&flat, &point, &temp);
                distance=vec_length(&flat);
                if (maximum<distance) distance=maximum;
                else if (distance<minimum) distance=minimum;
            }
            distance=maximum*quad_ease_out(distance/maximum);
            vec_rotate_by_matrix(out,out,rotated);
        } else vec_rotate_by_matrix(out,out,&basis[1]);
        vec_set_length(out,out,distance);
        vec_add_ba(&target_pos, out, &basis[0]);
    } else {
        *(u128_4C4A18 *)&target_pos=*(u128_4C4A18 *)(target_moby+0x10);
    }
    /* Split into a horizontal part at the given speed, then add the vertical speed that lands on
       the target after that many frames. */
    vec_sub_ab(&to_target, &target_pos, start);
    angle=vec3_dot(&to_target,(T_004C4AD8 *)&down);
    vec_scale(&temp,&down,angle);
    vec_sub_ba(&flat, &to_target, &temp);
    vec_set_length(out,&flat,speed);
    flight_frames=vec_length(&flat)/speed;
    inv_frames=1.0f/flight_frames;
    angle=vec3_dot(start,(T_004C4AD8 *)&down);
    vec_scale(&from,&down,angle);
    angle=vec3_dot(&target_pos,(T_004C4AD8 *)&down);
    vec_scale(&to,&down,angle);
    vec_scale(&fall,&down,acceleration*(flight_frames*flight_frames)*0.5f);
    vec_sub_ba(&drop, &from, &to);
    vec_add_ba(&drop, &drop, &fall);
    vec_scale(&drop,&drop,-1.0f);
    vec_scale(&vertical,&drop,inv_frames);
    vec_add_ab(out, out, &vertical);
}
/* localdecomp:end func_L01_0038AD40 */

/* localdecomp:start func_L01_0038B280 */
#include "vu0.h"

typedef struct {
    u8 pad_0[0x10];
    u8 landing[0x10];          /* 0x10 */
    f32 timer;                 /* 0x20 */
    s32 w24;                   /* 0x24 */
    u8 pad_28[4];
    s32 rumble;                /* 0x2C */
} InfectorGunVars;
typedef struct {
    u8 pad_0[0x10];
    vu0_v4 pos;                /* 0x10 */
    u8 phase;                  /* 0x20 */
    u8 pad_21[0x42 - 0x21];
    u8 b42;                    /* 0x42 */
    u8 b43;                    /* 0x43 */
    u8 pad_44[0x60 - 0x44];
    u8 b60;                    /* 0x60 */
    u8 pad_61[0x68 - 0x61];
    InfectorGunVars *vars;      /* 0x68 */
    u8 pad_6C[0xC0 - 0x6C];
    u8 matrix[0x10];           /* 0xC0 */
    u8 forward[0x10];          /* 0xD0 */
} InfectorGunMoby;
typedef struct { u8 pad_0[0x50]; f32 rate; u8 pad_54[0xF0 - 0x54]; } Row_38B280_0038B280;
typedef struct { s32 w[5]; } Skip_38B280_0038B280;

extern Hero_38B280_0038B280 hero;
extern u8 *hero_pad;
extern u8 infector_weapon_row[];
extern s32 level_custom_gravity_0038B280;
extern s32 D_L01_001E1F14_0038B280;
extern f32 D_L01_001DDEF0_0038B280;
__asm__(".extern D_L01_001DDEF0_0038B280, 4");
extern f32 D_L01_001DDEF4_0038B280;
__asm__(".extern D_L01_001DDEF4_0038B280, 4");
extern f32 D_L01_001DDEF8_0038B280;
__asm__(".extern D_L01_001DDEF8_0038B280, 4");
extern f32 D_L01_001DDEFC_0038B280;
__asm__(".extern D_L01_001DDEFC_0038B280, 4");
extern f32 D_L01_001DDF00_0038B280[2];
__asm__(".extern D_L01_001DDF00_0038B280, 8");
extern Skip_38B280_0038B280 D_L01_001DDF10_0038B280;
extern u8 D_L01_002B3CE0_0038B280[];
extern Row_38B280_0038B280 weapon_table_l01_0038B280[];
extern u8 zero_vector_0038B280[8];
extern u8 *particle_glob_textures[];

extern void moby_point_position(void *, s32, void *);
extern u8 *moby_damage_record(void *);
extern s32 timer_tick(void *);
extern u8 *gun_aim_target_0038B280(void *, void *, f32, f32, f32, f32, void *, s32, s32, s32, f32, s32, void *, s32, s32, s32);
extern void lob_velocity(void *out, void *in, void *target, s32 b, f32 c, f32 d, f32 e, f32 f);
extern s32 throw_landing_find_0038B280(f32 h, void *a, void *b, void *c, void *d, void *e, s32 f, s32 g);
extern void moby_anim_blend_flags_0038B280(u8 *, s32, s32, s32, s32);
extern void vec_scale(void *, void *, f32);
extern void hero_fire_stop_0038B280(void);
extern s32 ammo_use_0038B280(s32, s32);
extern void hero_fire_anim_0038B280(s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern s32 rumble_start_0038B280(void *, void *);
extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);
extern void infecto_bomb_spawn(void *, void *, void *);
extern s32 moby_play_sound(s32, s32, void *);
extern s32 ammo_get_0038B280(s32);
extern void rumble_stop_0038B280(s32, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern s32 rand_int(s32, s32);
extern u8 *particle_spawn_sprite_0038B280(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern s32 rand_below(s32);
extern void gravity_up(void *, void *);
extern f32 rand_range(f32, f32);
extern s32 func_0013D3E0(void);
extern void particle_spawn_spark(void *, void *, s32, f32, f32);
extern s32 timer_tick_seconds_0038B280(void *);
extern void draw_callback_add_0038B280(void *, void *);
extern void infector_v5_marker_draw_0038B280(u8 *);

/* infector_v5_update: the Infector's V5 update: entry 0 to fire, 1 for no ammo */
void infector_v5_update(InfectorGunMoby *moby)
{
    InfectorGunVars *vars = moby->vars;
    u8 *target = 0;
    vu0_v4 muzzle;
    union { Skip_38B280_0038B280 skip; vu0_v4 pos; } u;
    vu0_v4 trail_pos;
    vu0_v4 up;
    vu0_v4 aim_point;
    s32 can_fire;
    s32 life;
    u8 *p;

    moby_point_position(moby, 0, &muzzle);
    if (hero.lockon_target != 0 && hero.lockon_target[0x20] != 0xFE &&
        hero.lockon_target[0x20] != 0xFD) {
        f32 *health = (f32 *)moby_damage_record(hero.lockon_target);
        if (health != 0 && 0.0f < *health)
            target = hero.lockon_target;
    }
    can_fire = 1;
    if (hero.state == 0x1D || hero.state == 1) {
        if (timer_tick(&hero.aim_fire_wait) == 0)
            can_fire = 0;
    } else {
        hero.aim_fire_wait = 0x21;
        if (target == 0) {
            u.skip = D_L01_001DDF10_0038B280;
            target = gun_aim_target_0038B280(&muzzle, &hero.aim, 0.39269909262657166f, 0.7853981852531433f,
                                       11.100000381469727f, 0.0f, &aim_point, 0, 0, 0, 0.0f, 0, &u.skip, 1, -1, 0);
        }
    }
    if (level_custom_gravity_0038B280 != 0) {
        D_L01_001DDEF0_0038B280 = 7.800000190734863f;
        D_L01_001DDEF4_0038B280 = 9.999999747378752e-06f;
        D_L01_001DDEF8_0038B280 = 12.0f;
        D_L01_001DDEFC_0038B280 = 10.0f;
    } else {
        D_L01_001DDEF0_0038B280 = 12.0f;
        D_L01_001DDEF4_0038B280 = 9.999999747378752e-06f;
        D_L01_001DDEF8_0038B280 = 12.0f;
        D_L01_001DDEFC_0038B280 = 15.0f;
    }
    lob_velocity(&u.pos, &muzzle, target, 0, D_L01_001DDEF4_0038B280, D_L01_001DDEF0_0038B280,
                      D_L01_001DDEFC_0038B280 * 0.020000001415610313f, D_L01_001DDEF8_0038B280 * 0.0004000000189989805f);
    vars->w24 = throw_landing_find_0038B280(D_L01_001DDEF8_0038B280 * 0.0004000000189989805f, &muzzle, &u.pos, vars, vars->landing,
                                  moby, 0, 0);
    if (moby->b42 == moby->b43 && (moby->b60 & 2))
        moby_anim_blend_flags_0038B280((u8 *)moby, 1, 0, 2, 0);
    if (hero.h2874 != 0)
        vec_scale(&u.pos, moby->forward, -0.2900000214576721f);
    switch (moby->phase) {
    case 0:
        moby->phase = 1;
        vars->rumble = -1;
        vars->timer = 0.0f;
    case 1:
        if (hero.i1D8 >= 0x12)
            hero_fire_stop_0038B280();
        if (vars->timer == 0.0f && hero.no_firing == 0 &&
            (*(s32 *)(hero_pad + 0x1A0) & hero.fire_button) && can_fire &&
            hero.i1220 >= 0x13) {
            if (ammo_use_0038B280(-1, 1)) {
                D_L01_001E1F14_0038B280 = 1;
                hero_fire_anim_0038B280(-1);
                moby_anim_blend(moby, 2, 0, 0);
                vars->rumble = rumble_start_0038B280(D_L01_002B3CE0_0038B280, 0);
                if (vec_length(&u.pos) > 0.6000000238418579f)
                    vec_set_length(&u.pos, &u.pos, 0.4400000274181366f);
                infecto_bomb_spawn(moby, &muzzle, &u.pos);
                moby_play_sound(0, 0, moby);
                vars->timer = 1.0f / (weapon_table_l01_0038B280 + infector_weapon_row[0])->rate;
            } else if ((*(s32 *)(hero_pad + 0x1A4) & hero.fire_button) || D_L01_001E1F14_0038B280 == 1) {
                moby_play_sound(1, 0, moby);
                D_L01_001E1F14_0038B280 = 0;
            }
            if (!((*(s32 *)(hero_pad + 0x1A0) & hero.fire_button) && ammo_get_0038B280(-1) &&
                  hero.b25E9 != 0) && vars->rumble >= 0) {
                rumble_stop_0038B280(vars->rumble, 0);
                vars->rumble = -1;
            }
            moby->phase = 1;
        }
        break;
    }
    if (hero.no_firing == 0) {
        vec_rotate_by_matrix(&trail_pos, D_L01_001DDF00_0038B280, moby->matrix);
        vec_add_ab(&trail_pos, &trail_pos, &moby->pos);
        life = (rand_int(10, 20) * 5 + 2) / 6;
        p = particle_spawn_sprite_0038B280(&trail_pos, zero_vector_0038B280, life, 0x5A182, rand_int(1, 4), 0x30, 0, 52500.0f,
                              157500.0f, 0.00020000000949949026f, 0);
        if (p != 0) {
            p[3] = rand_below(2) ? 0x48 : 0x44;
            p[2] = particle_glob_textures[0][0];
        }
        gravity_up(&hero.pos, &up);
        vec_set_length(&up, &up, rand_range(0.004999999888241291f, 0.014999999664723873f));
        trail_pos.x += rand_range(-0.07500000298023224f, 0.07500000298023224f);
        trail_pos.y += rand_range(-0.07500000298023224f, 0.07500000298023224f);
        trail_pos.z += rand_range(-0.07500000298023224f, 0.07500000298023224f);
        if (func_0013D3E0() % 12 == 0)
            particle_spawn_spark(&trail_pos, &up, 0x4005A182, -1.0f, 0.0f);
    }
    timer_tick_seconds_0038B280(&vars->timer);
    draw_callback_add_0038B280(infector_v5_marker_draw_0038B280, moby);
}
/* localdecomp:end func_L01_0038B280 */

/* localdecomp:start func_L01_0038B950 */
extern void landing_marker_draw(u8 *, u8 *, s32, s32, float);
/* Draws the landing marker at the point the Infector's lob will reach, if a landing was found. */
void infector_v5_marker_draw(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 104);
    if (*(s32 *)(vars + 36) != 0) {
        landing_marker_draw(vars, vars + 16, 0, 1, 1.0f);
    }
}
/* localdecomp:end func_L01_0038B950 */

/* localdecomp:start func_L01_0038B988 */
extern void annihilator_update();
 
/* Updates the Annihilator V5 by running the Annihilator's update. */
void annihilator_v5_update(void) {
    annihilator_update();
}
/* localdecomp:end func_L01_0038B988 */
