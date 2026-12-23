#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_00320088 (src/levels/shared/L01_0031E788.c).
 * The two effect timers take the random frame count directly on this disc. */
/* localdecomp:start func_L01_0031FB90 */
#include "vu0.h"

typedef struct {
    u8 pad0[0xBD8];
    u8 *lockTarget;
    u8 padBDC[0x1210 - 0xBDC];
    s32 fireButton;
    u8 pad1214[0x1220 - 0x1214];
    s32 handTicks;
    u8 pad1224[0x1430 - 0x1224];
    u8 *target;
    u8 pad1434[0x16B0 - 0x1434];
    s32 f16B0;
    u8 pad16B4[0x16D4 - 0x16B4];
    s32 f16D4;
    s32 f16D8;
    u8 pad16DC[0x25C0 - 0x16DC];
    u8 *moby;
    s32 state;
    u8 pad25C8[0x25E9 - 0x25C8];
    u8 firing;
    u8 pad25EA[3];
    u8 noFiring;
    u8 pad25EE[0x28BC - 0x25EE];
    s32 aimingWait;
} N90HeroView;
extern N90HeroView hero_us;
extern u8 item_weapon_rows_us[];
extern u8 weapon_table_l01_us[];
typedef struct {
    vu0_v4 v0;
    vu0_v4 v10;
    vu0_v4 v20;
    vu0_v4 v30;
    u8 pad40[4];
    s32 w44;
    u8 pad48[8];
    s32 w50;
    s32 w54;
} HydraVars;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[0xF];
    u8 b30;
    u8 pad31[0x11];
    u8 b42;
    u8 b43;
    u8 pad44[0x1C];
    u8 b60;
    u8 pad61[7];
    HydraVars *vars;
    u8 pad6C[0x10];
    s16 h7C;
    u8 pad7E[0x2C];
    u16 oclass;
} HydraMoby;
typedef struct {
    vu0_q dir;
    void *owner;
    s32 flags;
    u8 b18;
    u8 b19;
    u16 oclass;
    f32 damage;
    s32 w20;
} HydraDirectDamage;
typedef struct {
    s32 a;
    s32 b;
} HydraTargetFilter;
typedef struct {
    u8 b0;
    u8 level;
    u8 pad2[0x6A];
    f32 f6C;
} HydraWeaponRow;

__asm__(".extern D_L01_001DC9B4, 4");
__asm__(".extern D_L01_001DC98C, 4");
__asm__(".extern D_L01_001DC980, 4");
__asm__(".extern D_L01_001DC9C4, 4");
__asm__(".extern D_L01_001DC9CC, 4");
__asm__(".extern D_L01_001DC97C_0031FB90, 4");
__asm__(".extern D_L01_001DC9B0, 4");
__asm__(".extern D_L01_001DC9C8, 4");
__asm__(".extern D_L01_001DC984_0031FB90, 4");
extern s32 D_L01_001DC9B4;
extern s32 hydra_fire_frames_us;
extern s32 hydra_arc_count_us;
extern s32 hydra_mark_color_us;
extern s32 hydra_short_press_count_us;
extern s32 D_L01_001DC97C_0031FB90;
extern s32 hydra_firing_us;
extern s32 D_L01_001DC9C8;
extern f32 D_L01_001DC984_0031FB90;
extern s32 D_L01_001E1830_0031FB90;
extern s32 D_L01_001E1828_0031FB90;
extern f32 D_L01_001E182C_0031FB90;
extern f32 D_L01_001E18A0_0031FB90;
extern s32 D_L01_001E18A4_0031FB90;
extern s32 D_L01_001DFBC0_0031FB90;
extern u16 D_001A82EC[];
extern u8 sound_slots_base_us[];
extern vu0_v4 D_L01_001E2A60_0031FB90[];
extern HydraTargetFilter D_L01_001DC9D0[];
extern u8 hydra_fire_rumble_us[];
typedef struct {
    u8 b[320];
} E320_0031FB90;
typedef struct {
    u8 b[160];
} E160_0031FB90;
extern vu0_v4 D_L01_00276B20_0031FB90[][20];
extern vu0_v4 D_L01_00276DA0_0031FB90[][10];
extern vu0_v4 D_L01_00276A40_0031FB90[];
extern vu0_v4 D_L01_00276AB0_0031FB90[];
extern u8 *D_L01_001E1838_0031FB90[] __attribute__((section(".sdata")));
extern s32 D_L01_001E1858_0031FB90[] __attribute__((section(".sdata")));
extern s32 D_L01_001E1878_0031FB90[] __attribute__((section(".sdata")));
extern vu0_v4 D_L01_001E1880_0031FB90[] __attribute__((section(".sdata")));
extern vu0_v4 D_L01_001EAAA0_0031FB90;
extern u8 hero_position_us[];
extern s32 game_mode_current_us;
extern u8 *hero_pad_us;

extern f32 fe_func_003824E0(f32, f32);
extern s32 fe_func_00382468(s32);
extern s32 fe_func_00382498(s32, s32);
extern s32 fe_func_0038CAD0(s32);
extern s32 fe_func_003D3CB0(void *, void *, s32, u8 *, s32);
extern void fe_func_0038CE20(void *, void *, f32);
extern void fe_func_0038CF68(void *, s32, f32);
extern s32 fe_func_003A52A0(s32, s32, void *);

static __inline__ void stop_sound(HydraMoby *m, HydraVars *vars)
{
    extern void fe_func_003A4F28(s32);
    u8 *slot;
    if (vars->w50 != -1) {
        slot = sound_slots_base_us + vars->w50 * 0x80;
        if (*(HydraMoby **)(slot + 0xDC) == m && slot[0xD0] != 0) {
            fe_func_003A4F28(vars->w50);
        }
    }
    vars->w50 = -1;
}

void hydra_update_us(HydraMoby *m)
{
    extern void hydra_targets_clear(HydraMoby *);
    extern s32 help_show(s32, s32);
    extern s32 hero_change_state_us(s32, s32);
    extern void moby_anim_blend_flags(void *, s32, s32, s32, s32);
    extern void fe_func_003C2F58(void *, s32, void *);
    extern s32 light_remove(s32);
    extern u8 *gun_target(void *, void *, f32, f32, f32, f32, f32, s32);
    extern void rumble_stop(s32, s32);
    extern s32 game_mode_in_cutscene(void);
    extern s32 ammo_get(s32);
    extern void hydra_charge_glow(void *, void *, f32);
    extern void fe_func_003C3A10(void *, s32, s32, s32);
    extern s32 sound_slot_active_for_moby(void *, s32);
    extern void fe_func_0038D890(void *, void *, void *, f32);
    extern void vec_cubic(f32 *, void *, void *, void *, void *, f32);
    extern void fe_func_00382580(void *, f32, f32);
    extern void draw_callback_add(void *, void *);
    extern void hydra_charge_draw(u8 *);
    extern void hydra_fire_draw(u8 *);
    extern s32 fe_func_0038CBA0(void *, s32);
    extern u8 *gun_aim_target(void *, void *, f32, f32, f32, void *, s32, s32, s32, f32, f32, s32, void *,
                                 s32, s32, s32);
    extern s32 hydra_target_count(HydraMoby *);
    extern s32 hydra_target_add(u8 *);
    extern s32 hydra_has_target(void);
    extern void hydra_marks_draw(HydraMoby *, s32);
    extern void hero_fire_anim_us(s32);
    extern s32 rumble_start(void *, s32);
    extern s32 ammo_use(s32, s32);
    extern f32 fe_func_0038CEA8(void *);
    extern void hydra_arc_ends_set(u8 *);
    extern void hydra_spit_strike_us(u8 *);
    extern void hydra_arc_points_update(u8 *);
    extern u8 *lightning_bolt_spawn_us(s32, s32, void *, void *, s32);
    extern s32 fe_func_003D4D00(void *, f32, s32, void *, s32);
    HydraVars *vars = m->vars;
    vu0_v4 at;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 c;
    s32 count;
    s32 level;
    u8 *beam;
    f32 grow;
    s32 i, j, k2, k4, k5;

    level = ((HydraWeaponRow *)((s32)weapon_table_l01_us + item_weapon_rows_us[0x47] * 0xF0))->level;
    if (level == 0) {
        hydra_fire_frames_us = 30;
        hydra_arc_count_us = 3;
    } else if (level == 1) {
        hydra_fire_frames_us = 30;
        hydra_arc_count_us = 4;
    } else if (level == 2) {
        hydra_fire_frames_us = 35;
        hydra_arc_count_us = 5;
    } else if (level == 3) {
        hydra_fire_frames_us = 35;
        hydra_arc_count_us = 6;
    } else if (level >= 4) {
        hydra_fire_frames_us = 40;
        hydra_arc_count_us = 7;
    }
    if (D_L01_001DC9B4 != 0) {
        hydra_arc_count_us = 1;
    }
    if (m->state == 0) {
        m->b30 = 0xFF;
        D_L01_001E1830_0031FB90 = 0;
        m->state = 1;
        hydra_mark_color_us = 0x7F40FF40;
        hydra_targets_clear(m);
    }
    if (D_001A82EC[0] == 0 && ((HydraWeaponRow *)((s32)weapon_table_l01_us + item_weapon_rows_us[0x47] * 0xF0))->level == 0) {
        help_show(0xCA4, 0x67);
    }
    if (hydra_short_press_count_us >= 8) {
        help_show(0x1519, 0x124);
        hydra_short_press_count_us = 0;
    }
    if (hero_us.state == 1) {
        hero_change_state_us(0x1D, 1);
    }
    if (m->b42 == m->b43 && (m->b60 & 2)) {
        moby_anim_blend_flags(m, 1, 0, 2, 0);
    }
    {
        s32 lv = ((HydraWeaponRow *)((s32)weapon_table_l01_us + item_weapon_rows_us[0x47] * 0xF0))->level;
        if (lv == 2) {
            m->h7C = 3;
        } else if (lv == 1) {
            m->h7C = 1;
        } else if ((u32)lv > 2) {
            m->h7C = 7;
        }
    }
    fe_func_003C2F58(m, 0, &at);
    *(vu0_q *)&vars->v10 = *(vu0_q *)&at;
    if (D_L01_001DC97C_0031FB90 != -1) {
        light_remove(D_L01_001DC97C_0031FB90);
        D_L01_001DC97C_0031FB90 = -1;
    }
    if (hero_us.state == 0x1D || hero_us.f16B0 != 0) {
        *(vu0_q *)&vars->v30 = *(vu0_q *)D_L01_001E2A60_0031FB90;
    } else {
        *(vu0_q *)&vars->v30 = *(vu0_q *)(hero_us.moby + 0xC0);
    }
    beam = gun_target(&vars->v10, &vars->v30, 0.34906584f, 0.95993108f, 10.0f, 0.78539819f,
                             0.61086524f, 1);
    if (D_L01_001E1830_0031FB90 == 0) {
        if (vars->w54 >= 0) {
            rumble_stop(vars->w54, 0);
            vars->w54 = -1;
        }
        stop_sound(m, vars);
    }
    if (game_mode_current_us == 6) {
        stop_sound(m, vars);
    } else if (game_mode_in_cutscene() || hero_us.state == 0x65 || hero_us.state == 0x74) {
        stop_sound(m, vars);
    }
    if (!ammo_get(-1) && hydra_firing_us == 0 && D_L01_001E1830_0031FB90 == 0 &&
        (*(s32 *)(hero_pad_us + 0x1A4) & hero_us.fireButton)) {
        fe_func_003A52A0(3, 0, (u8 *)m);
        D_L01_001E18A4_0031FB90 = 0;
    }
    if ((*(s32 *)(hero_pad_us + 0x1A0) & hero_us.fireButton) && ammo_get(-1) &&
        hydra_firing_us == 0 && hero_us.noFiring == 0 && game_mode_current_us == 0 && hero_us.state != 0x74) {
        s32 n;
        s32 have;

        D_L01_001E1830_0031FB90++;
        if (D_L01_001E1830_0031FB90 > 150) {
            D_L01_001E1830_0031FB90 = 150;
        }
        vars->w44 = hydra_fire_frames_us;
        if (hero_us.noFiring == 0) {
            f32 k;

            grow = (f32)D_L01_001E1830_0031FB90 * 0.007f;
            if (0.7f < grow) {
                grow = 0.7f;
            }
            hydra_charge_glow(m, &at, grow);
            if (m->b43 != 2) {
                fe_func_003C3A10(m, 2, 0, 0);
            }
            if (!sound_slot_active_for_moby(m, vars->w50)) {
                if (game_mode_current_us == 0 && hero_us.state != 0x74) {
                    vars->w50 = fe_func_003A52A0(2, 4, (u8 *)m);
                }
            }
            if (D_L01_001E1830_0031FB90 >= 5) {
                if (D_L01_001DFBC0_0031FB90 & 1) {
                    s32 i;
                    for (i = 0; i < 2; i++) {
                        *(vu0_q *)&a = *(vu0_q *)(hero_us.moby + 0xE0);
                        fe_func_0038D890(&a, &a, &vars->v30,
                                         fe_func_003824E0(-180.0f, 180.0f) * 0.017453292f);
                        fe_func_0038CF68((f32 *)&a, (s32)&a, fe_func_003824E0(1.0f, 4.0f) + grow);
                        vec_add_ab(&a, &vars->v10, &a);
                        if (hero_us.state == 0x1D || hero_us.f16B0 != 0) {
                            *(vu0_q *)&b = *(vu0_q *)D_L01_001E2A60_0031FB90;
                        } else {
                            *(vu0_q *)&b = *(vu0_q *)(hero_us.moby + 0xC0);
                        }
                        fe_func_0038CF68((f32 *)&b, (s32)&b, -fe_func_003824E0(1.0f, 4.0f) + grow);
                        vec_add_ab(&b, &vars->v10, &b);
                        fe_func_003C2F58(m, 1, &c);
                        for (j = 0; j < 20; j++) {
                            k = j * 0.05f;
                            if (j == 19) {
                                k = 1.0f;
                            }
                            vec_cubic(&D_L01_00276B20_0031FB90[i][j].x, &vars->v10, &c, &a, &b, k);
                            D_L01_00276B20_0031FB90[i][j].x += fe_func_003824E0(-0.05f, 0.05f);
                            D_L01_00276B20_0031FB90[i][j].y += fe_func_003824E0(-0.05f, 0.05f);
                            D_L01_00276B20_0031FB90[i][j].z += fe_func_003824E0(-0.05f, 0.05f);
                        }
                    }
                }
                if (D_L01_001E1830_0031FB90 >= 20 && level >= 2) {
                    for (i = 0; i < 2; i++) {
                        *(vu0_q *)&a = *(vu0_q *)(hero_us.moby + 0xE0);
                        fe_func_0038D890(&a, &a, &vars->v30,
                                         fe_func_003824E0(-180.0f, 180.0f) * 0.017453292f);
                        fe_func_0038CF68((f32 *)&a, (s32)&a, fe_func_003824E0(1.0f, 4.0f) + grow);
                        vec_add_ab(&a, &vars->v10, &a);
                        if (fe_func_0038CAD0((s32)&D_L01_001E1878_0031FB90[i]) && hero_us.state != 7 &&
                            hero_us.state != 0xB && hero_us.state != 0xE && hero_us.state != 0x14) {
                            fe_func_00382580(&b, 3.0f, 3.0f);
                            vec_add_ab(&b, &b, &vars->v10);
                            if (fe_func_003D3CB0(&vars->v10, &b, 0x10, hero_us.moby, 0)) {
                                *(vu0_q *)&D_L01_001E1880_0031FB90[i] = *(vu0_q *)&D_L01_001EAAA0_0031FB90;
                            } else {
                                vu0_v4 *cp = &c;
                                f32 r = fe_func_003824E0(-70.0f, 70.0f);
                                if (hero_us.state == 0x1D || hero_us.f16B0 != 0) {
                                    fe_func_0038D890(cp, D_L01_001E2A60_0031FB90, D_L01_001E2A60_0031FB90 + 2,
                                                     r * 0.017453292f);
                                } else {
                                    fe_func_0038D890(cp, hero_us.moby + 0xC0, hero_us.moby + 0xE0,
                                                     r * 0.017453292f);
                                }
                                fe_func_0038CF68((f32 *)&c, (s32)&c, 3.0f);
                                vec_add_ab(&D_L01_001E1880_0031FB90[i], &hero_position_us, &c);
                            }
                            D_L01_001E1878_0031FB90[i] = fe_func_00382498(15, 25);
                        } else {
                            vec_sub_ba(&b, &D_L01_001E1880_0031FB90[i], &vars->v10);
                            fe_func_0038CF68((f32 *)&b, (s32)&b, fe_func_003824E0(1.0f, 4.0f) + grow);
                            vec_add_ab(&b, &vars->v10, &b);
                            for (j = 0; j < 10; j++) {
                                k = j * 0.1f;
                                if (j == 9) {
                                    k = 1.0f;
                                }
                                vec_cubic(&D_L01_00276DA0_0031FB90[i][j].x, &vars->v10,
                                                  &D_L01_001E1880_0031FB90[i], &a, &b, k);
                                D_L01_00276DA0_0031FB90[i][j].x += fe_func_003824E0(-0.04f, 0.04f);
                                D_L01_00276DA0_0031FB90[i][j].y += fe_func_003824E0(-0.04f, 0.04f);
                                D_L01_00276DA0_0031FB90[i][j].z += fe_func_003824E0(-0.04f, 0.04f);
                            }
                        }
                    }
                }
                draw_callback_add(hydra_charge_draw, m);
            }
        }
        {
            u8 **list = (u8 **)&a;
            fe_func_0038CBA0(list, 0x20);
            *(HydraTargetFilter *)&c = D_L01_001DC9D0[0];
            if (hero_us.state == 0x1D || hero_us.f16B0 != 0) {
                fe_func_0038CF68((f32 *)&vars->v30, (s32)D_L01_001E2A60_0031FB90, 32.0f);
            } else {
                fe_func_0038CF68((f32 *)&vars->v30, (s32)(hero_us.moby + 0xC0), 32.0f);
            }
            fe_func_0038CF68((f32 *)&vars->v30, (s32)&vars->v30, 1.0f);
            gun_aim_target(&vars->v10, &vars->v30, 0.34906584f, 0.34906584f, 32.0f, &count, (s32)list, 8,
                              0, 0.34906584f, 0.34906584f, 0, &c, 1, -1, 0);
            n = 15;
            if ((u32)(level - 2) < 2) {
                n = 12;
            } else if (level >= 4) {
                n = 10;
            }
            if (count > 0 && (D_L01_001E1830_0031FB90 % n == 0 || D_L01_001E1830_0031FB90 == 150)) {
                if (count > 8) {
                    count = 8;
                }
                for (k2 = 0; k2 < count; k2++) {
                    have = hydra_target_count(m);
                    if ((level == 0 && have >= 3) || (level == 1 && have >= 4) || (level == 2 && have >= 5) ||
                        (level == 3 && have >= 6) || (level == 4 && have >= 7)) {
                        break;
                    }
                    if (hydra_target_add(list[k2])) {
                        fe_func_003A52A0(0, 0, (u8 *)m);
                        break;
                    }
                }
            }
        }
        if (hydra_has_target()) {
            hydra_marks_draw(m, 0x7F40FF40);
        }
        return;
    }
    if (D_L01_001E1830_0031FB90 >= 20 && D_L01_001DC9C8 == 0) {
        if (vars->w44 == hydra_fire_frames_us) {
            f32 ang;
            f32 len;
            s32 small;

            hero_fire_anim_us(-1);
            vars->w54 = rumble_start(hydra_fire_rumble_us, 0);
            ammo_use(-1, 1);
            hydra_short_press_count_us = -1;
            D_L01_001E18A4_0031FB90 = 1;
            fe_func_003A52A0(1, 0, (u8 *)m);
            stop_sound(m, vars);
            hydra_firing_us = 1;
            if (hero_us.state == 0x1D || hero_us.f16B0 != 0) {
                fe_func_0038CF68((f32 *)&vars->v30, (s32)D_L01_001E2A60_0031FB90, 32.0f);
            } else {
                fe_func_0038CF68((f32 *)&vars->v30, (s32)(hero_us.moby + 0xC0), 32.0f);
            }
            vec_add_ba(&vars->v0, &vars->v30, &at);
            small = (u32)level < 2;
            *(vu0_q *)&vars->v20 = *(vu0_q *)&vars->v10;
            vars->v20.z += D_L01_001DC984_0031FB90;
            vec_sub_ab(&vars->v20, &vars->v20, &vars->v10);
            if (small) {
                ang = -107.0f;
            } else if ((u32)(level - 2) < 2) {
                ang = -80.0f;
            } else {
                ang = -60.0f;
            }
            fe_func_0038D890(&vars->v20, &vars->v20, &vars->v30, ang * 0.017453292f);
            len = fe_func_0038CEA8(&vars->v20);
            D_L01_001E18A0_0031FB90 = 0.2f;
            if (hydra_has_target()) {
                D_L01_001E18A0_0031FB90 = fe_func_003824E0(0.05f, 0.1f);
            }
            for (i = 0; i < hydra_arc_count_us; i++) {
                f32 s;

                if (small) {
                    ang += 107.0f;
                    s = len * D_L01_001E18A0_0031FB90;
                } else if ((u32)(level - 2) < 2) {
                    ang += 52.5f;
                    s = len * D_L01_001E18A0_0031FB90;
                } else {
                    s = len * 0.35f;
                    ang += 30.0f;
                }
                fe_func_0038CF68((f32 *)&vars->v20, (s32)&vars->v20, s);
                fe_func_0038D890(&D_L01_00276A40_0031FB90[i], &vars->v20, &vars->v30, ang * 0.017453292f);
                vec_add_ba(&D_L01_00276A40_0031FB90[i], &vars->v10, &D_L01_00276A40_0031FB90[i]);
            }
            for (k4 = 0; k4 < hydra_arc_count_us; k4++) {
                /* Per-level arms with the same delay: jump2 cross-jumps them after reload and only the
                 * compare stays (retail's unused sltiu $s2). rac2 precedent for equal arms merged at jump2:
                 * src/levels/08_tabora/L08_002BE8E8.c. */
                if (small) {
                    D_L01_001E1858_0031FB90[k4] = k4 * 2 + fe_func_00382468(8);
                } else if ((u32)(level - 2) < 2) {
                    D_L01_001E1858_0031FB90[k4] = k4 * 2 + fe_func_00382468(8);
                } else {
                    D_L01_001E1858_0031FB90[k4] = k4 * 2 + fe_func_00382468(8);
                }
            }
            {
                for (k5 = 1; k5 >= 0; k5--) {
                    D_L01_001E1878_0031FB90[k5] = 0;
                }
            }
            hydra_arc_ends_set((u8 *)m);
            D_L01_001E1828_0031FB90 = 90;
            D_L01_001E182C_0031FB90 = 0.01f;
            if (hero_us.state == 0x1D || hero_us.f16B0 != 0) {
                fe_func_0038CE20(&a, D_L01_001E2A60_0031FB90, 10.0f);
            } else {
                fe_func_0038CE20(&a, hero_us.moby + 0xC0, 10.0f);
            }
            fe_func_0038CE20(&b, hero_us.moby + 0xE0, 1.5f);
            vec_add_ba(&a, (u8 *)&hero_us + 0x80, &a);
            vec_add_ab(&a, &b, &a);
            lightning_bolt_spawn_us((s32)beam, 0x804020, &a, m, 0);
        }
        if (vars->w44 >= 5 && D_L01_001DC9B4 == 0) {
            hydra_charge_glow(m, &at, 0.7f);
        }
        if (D_L01_001DC9B4 == 0) {
            if (vars->w44 == 0x1B) {
                hydra_spit_strike_us((u8 *)m);
            }
            if (D_L01_001DFBC0_0031FB90 % 3 != 0) {
                hydra_arc_points_update((u8 *)m);
            }
            draw_callback_add(hydra_fire_draw, m);
        }
        fe_func_0038CAD0((s32)&vars->w44);
    } else if ((u32)(D_L01_001E1830_0031FB90 - 1) < 19) {
        if (hydra_short_press_count_us != -1) {
            hydra_short_press_count_us++;
        }
        fe_func_003A52A0(5, 0, (u8 *)m);
    } else if (D_L01_001E1830_0031FB90 >= 20 && D_L01_001DC9C8 != 0) {
        if (hydra_has_target()) {
            hero_fire_anim_us(-1);
            vars->w54 = rumble_start(hydra_fire_rumble_us, 0);
            fe_func_003A52A0(1, 0, (u8 *)m);
            stop_sound(m, vars);
            hydra_firing_us = 1;
            hydra_arc_ends_set((u8 *)m);
            for (i = 0; i < hydra_arc_count_us; i++) {
                u8 *t = D_L01_001E1838_0031FB90[i];

                ((HydraDirectDamage *)&a)->dir = *(vu0_q *)&D_L01_00276AB0_0031FB90[i];
                lightning_bolt_spawn_us((s32)t, 0x804020, &a, m, 0);
                ((HydraDirectDamage *)&a)->w20 = 1;
                ((HydraDirectDamage *)&a)->owner = m;
                vec_sub_ba(&a, &D_L01_00276AB0_0031FB90[i], &m->pos);
                fe_func_0038CF68((f32 *)&a, (s32)&a, 1.0f);
                a.w = 5627.9248046875f;
                ((HydraDirectDamage *)&a)->oclass = m->oclass;
                ((HydraDirectDamage *)&a)->b18 = 3;
                ((HydraDirectDamage *)&a)->b19 = 2;
                {
                    s32 off = item_weapon_rows_us[0x47] * 0xF0;

                    ((HydraDirectDamage *)&a)->damage = ((HydraWeaponRow *)((s32)weapon_table_l01_us + off))->f6C;
                }
                ((HydraDirectDamage *)&a)->flags = 0x410000;
                fe_func_0038CF68((f32 *)&a, (s32)&a, 0.5f);
                fe_func_003D4D00(&D_L01_00276AB0_0031FB90[i], 1.0f, 1, hero_us.moby, (s32)&a);
            }
        }
        if (vars->w44 >= 5 && D_L01_001DC9B4 == 0) {
            hydra_charge_glow(m, &at, 0.7f);
        }
        fe_func_0038CAD0((s32)&vars->w44);
    }
    if (vars->w44 <= 0) {
        D_L01_001DC9B4 = 0;
        D_L01_001E1830_0031FB90 = 0;
        hydra_firing_us = 0;
        hydra_targets_clear(m);
        D_L01_001DC9C8 = 0;
        hydra_mark_color_us = 0x7F40FF40;
    }
    if (D_L01_001E1830_0031FB90 < 20 && D_L01_001DC9B4 == 0) {
        hydra_firing_us = 0;
        hydra_targets_clear(m);
        D_L01_001E1830_0031FB90 = 0;
        D_L01_001DC9C8 = 0;
        hydra_mark_color_us = 0x7F40FF40;
    }
}
/* localdecomp:end func_L01_0031FB90 */
