#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_0036B670 (src/levels/shared/L01_0036B670.c).
 * Uses the 60 Hz charge, cooldown and particle timers. Both writes to the
 * effect timer use its full address here. */
/* localdecomp:start func_L01_0036A790 */
#include "vu0.h"
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec_0036A790;
typedef struct {
    Vec_0036A790 vec;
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
    f32 f00;
    s16 h4;
    s16 h6;
    s16 h8;
    s16 hA;
    f32 f0C;
    Vec_0036A790 pos10;
    f32 f20;
    f32 f24;
    f32 f28;
    f32 f2C;
    Vec_0036A790 v30;
    s32 i40;
    f32 f44;
    s32 i48;
    s32 i4C;
    s32 i50;
    s32 i54;
    s32 i58;
    s32 i5C;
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
typedef struct {
    u8 pad0[0x1A0];
    s32 w1A0;
    s32 w1A4;
} ShockBlasterPad;
typedef struct {
    u8 p0;
    u8 kind;
    u8 p2[0x22];
    s32 i24;
    u8 p28[0x50 - 0x28];
    f32 f50;
    u8 p54[0x6C - 0x54];
    f32 f6C;
    u8 p70[0xF0 - 0x70];
} ShockBlasterWeaponRow;
typedef struct {
    u8 pad[0x1A0];
    u8 *p1A0;
} ShockChargeTextures;
typedef struct {
    u8 pad[0xD0];
    u8 bD0;
    u8 padD1[0xDC - 0xD1];
    u8 *wDC;
    u8 padE0[0x80 - 0x60];
} SoundSlot;
extern ShockBlasterHero D_001A4BE0_0036A790;
extern ShockBlasterPad *D_001D52FC_0036A790;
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
extern Vec_0036A790 D_L01_001E2A60_0036A790[];
typedef struct {
    u8 p0[0x20];
    f32 f20;
    u8 p24[4];
    s32 f28;
    s32 f2C;
    f32 f30;
    u8 p34[4];
    s32 f38;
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
__asm__(".extern D_L01_001DD8A4_0036A790, 4");
void shock_blaster_update_us(ShockBlasterMoby *moby)
{
    extern s32 fe_func_0038CB00(s16 *);
    extern s32 fe_func_0038CAD0(s32 *);
    extern s32 fe_func_003A52A0(s32, s32, void *);
    extern void hero_change_state_us(s32, s32);
    extern void timer_tick_seconds(void *);
    extern s32 crosshair_colour_us(f32, f32);
    extern void reticle_marker_add(s32, void *, s32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
    extern s32 ammo_get(s32);
    extern void fe_func_003C2F58(s32, s32, void *);
    extern s32 sound_slot_active_for_moby(void *, s32);
    extern s32 fe_func_00382498(s32, s32);
    extern u8 *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
    extern s32 ammo_use(s32, s32);
    extern void hero_fire_anim_us(s32);
    extern s32 rumble_start(void *, s32);
    extern f32 fe_func_00382538(void);
    extern void rumble_stop(s32, s32);
    extern void draw_callback_add(void *, void *);
    extern void shock_blaster_shot_draw_us(void *);
    extern void shock_blaster_charge_warp(s32);
    extern void shock_blaster_charge_rings(u8 *);
    extern void aim_at_target(void *, void *, void *, f32);
    extern void shock_blaster_muzzle_us(ShockBlasterMoby *, Vec_0036A790 *);
    extern void fe_func_0038CE20(void *, void *, f32);
    extern s32 fe_func_003D4D00(void *, s32, void *, s32, f32);
    extern void damage_queue(void *, void *);
    extern void func_L01_0034BF98(void *, s32, void *);
    extern void fe_func_0038CF68(void *dst, void *src, f32 s);
    extern f32 fe_func_003824E0(f32, f32);
    extern void fe_func_0038D890(void *, void *, void *, f32);
    extern void fe_func_003A4F28(s32);
    extern u8 *func_L01_0036B888(u8 *, vu0_v4 *, vu0_v4 *, f32 *, f32);
    ShockBlasterDamage P;
    Vec_0036A790 V30, V40, V50;
    u8 *arr60[23];
    s32 arrC0[23];
    Vec_0036A790 V120, V130, V140, V150;
    ShockBlasterVars *vars = *(ShockBlasterVars **)((u8 *)moby + 0x68);
    s32 l;
    s32 can = 0, fire = 0, nhit = 0, count = 0;
    u8 *hit;
    f32 angle;

    if (moby->phase == 0) {
        moby->phase = 1;
        vars->h8 = 0;
        vars->hA = 0;
        vars->i4C = -1;
        vars->i58 = -1;
        vars->i50 = 0;
        shock_blaster_ring_timer_us = 0;
    }
    if (D_L01_002C5640_0036A790[item_weapon_rows_us[0x27]].kind >= 2)
        item_flags_us[0x27] |= 0x20;
    if (D_L01_002C5640_0036A790[item_weapon_rows_us[0x27]].kind >= 3)
        item_flags_us[0x27] |= 2;
    if (D_L01_002C5640_0036A790[item_weapon_rows_us[0x27]].kind >= 2)
        moby->bangles = 3;
    else if (D_L01_002C5640_0036A790[item_weapon_rows_us[0x27]].kind == 1)
        moby->bangles = 2;
    if (D_001A4BE0_0036A790.f1430)
        D_001A4BE0_0036A790.fBD8 = D_001A4BE0_0036A790.f1430;
    if (D_L01_001DD88C_0036A790) {
        if (fe_func_0038CB00(&vars->h4)) {
            D_L01_001DD88C_0036A790 = 0;
            fe_func_003A52A0(2, 0, moby);
        }
    }
    if (moby->phase == 6) {
        if (fe_func_0038CAD0(&vars->i5C))
            moby->phase = 1;
    }
    if (D_001A4BE0_0036A790.state == 1)
        hero_change_state_us(0x1D, 1);
    timer_tick_seconds(vars);
    if (D_001A4BE0_0036A790.state == 0x1D || D_001A4BE0_0036A790.f16B0) {
        s32 id = crosshair_colour_us(0.949999988079071f, 150.0f);
        reticle_marker_add(0, moby, id, 0, 0x5B, -1, 4, 1.0f, 1.5707963705062866f, 90.0f, 0.5f, 0.5f,
                          D_L01_001DD8A0_0036A790, D_L01_001DD8A4_0036A790);
    } else {
        D_001A4BE0_0036A790.f16D4 = 0;
        D_001A4BE0_0036A790.f16D8 = 0;
    }
    {
        can = 1;
        if (D_001A4BE0_0036A790.state == 0x1D) {
            if (fe_func_0038CAD0(&D_001A4BE0_0036A790.f28BC) == 0)
                can = 0;
        } else
            D_001A4BE0_0036A790.f28BC = 0x28;
        if (D_001A4BE0_0036A790.state == 0x74) {
            vars->i50 = 0;
            vars->i54 = 0;
        } else if (D_L01_001D6694_36A790) {
            vars->i50 = 0;
            vars->i54 = 0;
        }

        if (D_L01_002C5640_0036A790[item_weapon_rows_us[0x27]].kind != 0) {
            if ((D_001D52FC_0036A790->w1A0 & D_001A4BE0_0036A790.fire_button) && ammo_get(-1) &&
                !D_001A4BE0_0036A790.no_firing && !D_L01_001D6694_0036A790 &&
                D_001A4BE0_0036A790.state != 0x74) {
                if ((u32)vars->i50 < 0x14) {
                    fire = 1;
                } else {
                    fire = 0;
                }

                vars->i50 = vars->i50 + 1;
                fe_func_003C2F58((s32)moby, 0, &vars->pos10);
                if (sound_slot_active_for_moby(moby, vars->i58) == 0)
                    vars->i58 = fe_func_003A52A0(4, 4, moby);
                if (vars->i50 >= 0x4F) {
                    vars->i54 = 1;
                    {
                        s32 i;
                        for (i = 0; i < 2; i++) {
                            s32 life = fe_func_00382498(10, 20);
                            u8 *p = particle_spawn_sprite(&vars->pos10, D_L01_001D66B0_0036A790, life, 0x965050,
                                                      fe_func_00382498(-1, -3), 0x40, 0, 0, 42000.0f,
                                                      178500.0f, -0.000277777785f);
                            if (p != 0)
                                p[2] = D_L01_00221118_0036A790.p1A0[fe_func_00382498(0, 3)];
                        }
                    }
                } else {
                    {
                        s32 j;
                        for (j = 0; j < 2; j++) {
                            s32 life = fe_func_00382498(10, 20);
                            u32 col = ((vars->i50 + 0x20) << 16) | 0x8000 | (0xFF - vars->i50 / 2);
                            u8 *p = particle_spawn_sprite(&vars->pos10, D_L01_001D66B0_0036A790, life, col,
                                                      fe_func_00382498(-1, -3), vars->i50 / 3, 0, 0, 21000.0f,
                                                      115500.0f, -0.000277777785f);
                            if (p != 0)
                                p[2] = D_L01_00221118_0036A790.p1A0[fe_func_00382498(0, 3)];
                        }
                    }
                }
            } else {
                if ((D_001D52FC_0036A790->w1A4 & D_001A4BE0_0036A790.fire_button) && !ammo_get(-1))
                    fe_func_003A52A0(3, 0, moby);
                if (vars->i50 >= 0x4F)
                    fire = 1;
                else
                    fire = 0;
                vars->i50 = 0;
                if (vars->i58 != -1) {
                    u8 *e = sound_slots_base_us + vars->i58 * 128;
                    if (*(ShockBlasterMoby **)(e + 0xDC) == moby && e[0xD0] != 0) {
                        fe_func_003A4F28(vars->i58);
                    }
                }
                vars->i58 = -1;
            }
        } else {
            if ((D_001D52FC_0036A790->w1A0 & D_001A4BE0_0036A790.fire_button) ||
                ((D_001D52FC_0036A790->w1A0 & 8) && D_001A4BE0_0036A790.state == 0x1D))
                fire = 1;
            else
                fire = 0;
        }

        if (fire && !D_001A4BE0_0036A790.no_firing && moby->phase == 1 && vars->f00 == 0.0f &&
            D_001A4BE0_0036A790.f1220 >= 0x17 && can && !D_L01_001D6694_36A790 &&
            D_001A4BE0_0036A790.state != 0x74) {
            if (ammo_get(-1)) {
                if (*(u8 *)(D_001A4BE0_0036A790.camera + 0x43) ==
                        (D_L01_002C5640_0036A790 + item_weapon_rows_us[0x27])->i24 ||
                    D_001A4BE0_0036A790.f25CC != 0 || D_001A4BE0_0036A790.h2874 != 0) {
                    vars->h6 = shock_blaster_fire_delay_strong_us;
                    vars->h8 = D_L01_001DD858_0036A790;
                    vars->hA = shock_blaster_reticle_width;
                    vars->i48 = 1;
                } else {
                    vars->h6 = 2;
                    vars->h8 = D_L01_001DD854_0036A790;
                    vars->hA = D_L01_001DD85C_0036A790;
                    vars->i48 = 0;
                }
                ammo_use(-1, 1);
                shock_blaster_dry_fire_pending_us = 1;
                hero_fire_anim_us(-1);
                vars->i4C = rumble_start(shock_blaster_rumble_pattern_us, 0);
                moby->phase = 2;
                vars->f0C = fe_func_00382538();
                if (vars->i54) {
                    shock_blaster_ring_timer_us = 0x14;
                    D_L01_001DD898_36A790 = 1.0f;
                    D_L01_001DD89C_36A790 = 1.0f;
                    D_L01_001E1D98_0036A790 = D_L01_001DD890_0036A790;
                } else {
                    shock_blaster_ring_timer_us = 0;
                    D_L01_001E1D98_0036A790 = 0;
                }
                vars->f20 = 1.0f / (f32)vars->h8;
                vars->f24 = 1.0f / (f32)vars->hA;
                vars->f28 = fe_func_00382538();
                vars->f2C = fe_func_00382538();
                vars->i40 = D_L01_001DD884_0036A790;
                vars->f44 = 1.0f / (f32)vars->i40;
            } else {
                if ((D_001D52FC_0036A790->w1A4 & D_001A4BE0_0036A790.fire_button) ||
                    D_L01_001E1D94_0036A790 == 1) {
                    fe_func_003A52A0(3, 0, moby);
                    D_L01_001E1D94_0036A790 = 0;
                }
            }
            if (!(((D_001D52FC_0036A790->w1A0 & D_001A4BE0_0036A790.fire_button) ||
                   ((D_001D52FC_0036A790->w1A0 & 8) && D_001A4BE0_0036A790.state == 0x1D)) &&
                  ammo_get(-1) && D_001A4BE0_0036A790.b25E9)) {
                if (vars->i4C >= 0) {
                    rumble_stop(vars->i4C, 0);
                    vars->i4C = -1;
                }
            }
        }
        if (vars->h6 == 0) {
            fe_func_0038CB00(&vars->hA);
            fe_func_0038CB00(&vars->h8);
            fe_func_0038CAD0(&vars->i40);
            if (vars->h8 != 0 || vars->hA != 0)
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
        if (moby->phase == 2 || moby->phase == 3) {
            if (fe_func_0038CB00(&vars->h6) != 0) {
                if (D_001A4BE0_0036A790.fBD8) {
                    aim_at_target(D_001A4BE0_0036A790.fBD8, &vars->pos10,
                                      (u8 *)&D_001A4BE0_0036A790 + 0x6F0, 1.0f);
                    *(Vec_0036A790 *)((u8 *)&D_001A4BE0_0036A790 + 0x6C0) =
                        *(Vec_0036A790 *)((u8 *)&D_001A4BE0_0036A790 + 0x6F0);
                }
                if (moby->phase == 2) {
                    moby->phase = 3;
                    fe_func_003C2F58((s32)moby, 0, &vars->pos10);
                    shock_blaster_muzzle_us(moby, &vars->pos10);
                    vars->v30 = *(Vec_0036A790 *)((u8 *)&D_001A4BE0_0036A790 + 0x6F0);
                    draw_callback_add(shock_blaster_shot_draw_us, moby);
                    fe_func_003A52A0(0, 0, moby);
                    if (vars->i48) {
                        D_L01_001E2AC0_0036A790.f2C = 0;
                        D_L01_001E2AC0_0036A790.f20 = 0.09f;
                        D_L01_001E2AC0_0036A790.f28 = 0x1E;
                        D_L01_001E2AC0_0036A790.f38 = 0x1E;
                        D_L01_001E2AC0_0036A790.f30 = 0.09f;
                    } else {
                        D_L01_001E2AC0_0036A790.f2C = 0;
                        D_L01_001E2AC0_0036A790.f20 = 0.04f;
                        D_L01_001E2AC0_0036A790.f28 = 0x1E;
                        D_L01_001E2AC0_0036A790.f38 = 0x1E;
                        D_L01_001E2AC0_0036A790.f30 = 0.04f;
                    }

                } else {
                    moby->phase = 6;
                    D_L01_001DD88C_0036A790 = 1;
                    vars->h4 = 0x32;
                    vars->i5C = 0x14;
                    P.flags = 0x10000;
                    P.i20 = 1;
                    P.b18 = 3;
                    P.b19 = 2;
                    P.h1A = *(u16 *)((u8 *)moby + 0xAA);
                    P.f1C = (D_L01_002C5640_0036A790 + item_weapon_rows_us[0x27])->f6C;
                    P.owner = (u8 *)moby;
                    if (vars->i54)
                        P.f1C = P.f1C * 3.0f;
                    {
                        for (l = 0;
                             l < 4 && (!((challenge_current_index_us >= 0 && challenge_current_index_us < 9) || level_current_us == 8 ||
                                         level_current_us == 0x1C || level_current_us == 0x16) ||
                                       l < 1);
                             l++) {
                            s32 k;
                            fe_func_0038CE20(&V30, (u8 *)moby + 0xD0, (f32)(l + 1) * -1.350000023841858f);
                            vec_add_ab(&V30, &V30, (Vec_0036A790 *)((u8 *)moby + 0x10));
                            fe_func_0038CE20(&V40, (u8 *)moby + 0xC0, (f32)(l + 1) * -0.17499999701976776f);
                            vec_add_ab(&V30, &V30, &V40);
                            count = fe_func_003D4D00(&V30, 1, D_001A4BE0_0036A790.camera, 0,
                                                     (f32)l * 0.25f + 1.5f);
                            for (k = 0; k < count; k++) {
                                if (ball_touched_mobys_us[k] != D_001A4BE0_0036A790.camera) {
                                    fe_func_0038CE20(&P, (u8 *)moby + 0xD0, -1.75f);
                                    P.vec.w = 5627.9248046875f;
                                    damage_queue(ball_touched_mobys_us[k], &P);
                                    if ((D_L01_002C5640_0036A790 + item_weapon_rows_us[0x27])->kind != 0)
                                        func_L01_0034BF98(ball_touched_mobys_us[k], 0x27, moby);
                                }
                            }
                        }
                    }
                    fe_func_003C2F58((s32)moby, 0, &V50);
                    if (D_001A4BE0_0036A790.h2874 == 1) {
                        fe_func_0038CE20(&V30, (u8 *)moby + 0xD0, -1.0f);
                        fe_func_0038CE20(&V40, (u8 *)moby + 0xC0, -1.0f);
                    } else if (D_001A4BE0_0036A790.f16B0 == 1) {
                        V30 = D_L01_001E2A60_0036A790[0];
                        V40 = D_L01_001E2A60_0036A790[1];
                    } else {
                        V30 = *(Vec_0036A790 *)((u8 *)&D_001A4BE0_0036A790 + 0x6C0);
                        V40 = *(Vec_0036A790 *)((u8 *)&D_001A4BE0_0036A790 + 0x6D0);
                    }
                    vars->v30 = V30;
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
                            fe_func_0038CF68(&V130, &V40, 1.0f);
                            fe_func_0038CF68(&V120, &vars->v30, 1.0f);
                            angle = fe_func_003824E0(0.0f, -17.0f) * 0.01745329238474369f;
                            fe_func_0038D890(&V140, &V120, &V130, angle);
                            fe_func_0038D890(&V140, &V140, &V120,
                                             fe_func_003824E0(-170.0f, 170.0f) * 0.01745329238474369f);
                            fe_func_0038CE20(&V140, &V140, 32.0f);
                            vec_add_ab(&V150, &V50, &V140);
                            hit = func_L01_0036B888((u8 *)moby, (vu0_v4 *)&V50, (vu0_v4 *)&V150, (f32 *)&P,
                                                    angle);
                            if (hit) {
                                arrC0[nhit] = *(s32 *)(hit + 0x98);
                                arr60[nhit] = hit;
                                *(s32 *)(hit + 0x98) = 0;
                                nhit++;
                            }
                        }
                    }
                    {
                        s32 q;
                        for (q = 0; q < 3; q++) {
                            fe_func_0038CF68(&V130, &V40, 1.0f);
                            fe_func_0038CF68(&V120, &vars->v30, 1.0f);
                            fe_func_0038D890(&V140, &V120, &V130, -0.2617993950843811f);
                            fe_func_0038D890(&V140, &V140, &V120,
                                             (f32)q * 0.3490658402442932f + -0.3490658402442932f);
                            fe_func_0038CE20(&V140, &V140, 32.0f);
                            vec_add_ab(&V150, &V50, &V140);
                            hit = func_L01_0036B888((u8 *)moby, (vu0_v4 *)&V50, (vu0_v4 *)&V150, (f32 *)&P,
                                                    -0.2617993950843811f);
                            if (hit) {
                                arrC0[nhit] = *(s32 *)(hit + 0x98);
                                arr60[nhit] = hit;
                                *(s32 *)(hit + 0x98) = 0;
                                nhit++;
                            }
                        }
                    }
                    {
                        s32 u;
                        for (u = 0; u < nhit; u++)
                            *(s32 *)(arr60[u] + 0x98) = arrC0[u];
                    }
                    {
                        if ((D_L01_002C5640_0036A790 + item_weapon_rows_us[0x27])->kind == 0)
                            vars->f00 = 1.0f / (D_L01_002C5640_0036A790 + item_weapon_rows_us[0x27])->f50;
                        else
                            vars->f00 = 0.0f;
                    }

                    vars->i54 = 0;
                    if (vars->i58 != -1) {
                        u8 *e = sound_slots_base_us + vars->i58 * 128;
                        if (*(ShockBlasterMoby **)(e + 0xDC) == moby && e[0xD0] != 0) {
                            fe_func_003A4F28(vars->i58);
                        }
                    }
                    vars->i58 = -1;
                }
            }
        }
    }
}
/* localdecomp:end func_L01_0036A790 */
