#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/pad.h"
#include "structs/shared_gameplay_records.h"
#include "structs/sound.h"
#include "structs/gameplay_types.h"
#include "structs/hero_types.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `hydra_update` in src/levels/shared/gameplay/bouncer_bomblet_spawn.c: the two
 * effect timers take the random frame count directly on this disc.
 */
/* localdecomp:start func_L01_0031FB90 */
#include "vu0.h"

extern struct Hero hero_us;
extern u8 item_weapon_rows_us[];
extern u8 weapon_table_l01_us[];
typedef struct {
    vu0_v4 aim_end;
    vu0_v4 muzzle;
    vu0_v4 unk_20;
    vu0_v4 aim;
    u8 pad40[4];
    s32 fire_timer;
    u8 pad48[8];
    s32 aim_sound_slot;
    s32 rumble;
} HydraVars;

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
extern struct Pad *hero_pad_us;

extern f32 rand_range_us(f32, f32);
extern s32 fe_func_00382468(s32);
extern s32 fe_func_00382498(s32, s32);
extern s32 fe_func_0038CAD0(s32);
extern s32 coll_line_us(void *, void *, s32, u8 *, s32);
extern void fe_func_0038CE20(void *, void *, f32);
extern void vec_set_length_us(void *, s32, f32);
extern s32 moby_play_sound_us(s32, s32, void *);


static __inline__ void stop_sound(struct Moby *m, HydraVars *vars)
{
    extern void sound_stop_us(s32);
    struct SoundSlot *slot;
    if (vars->aim_sound_slot != -1) {
        slot = sound_slots_base_us + vars->aim_sound_slot * 0x80;
        if (slot->owner == m && slot->state != 0) {
            sound_stop_us(vars->aim_sound_slot);
        }
    }
    vars->aim_sound_slot = -1;
}

/* Update of the Spitting Hydra. Holding fire charges it while it shows arcs and collects up to 3
   to 7 targets (by level); once charged for 20 frames, the release fires the spit arcs at them
   and strikes. Releasing earlier only cancels. */
void hydra_update_us(struct Moby *m)
{
    extern void hydra_targets_clear(struct Moby *);
    extern s32 help_show(s32, s32);
    extern s32 hero_change_state_us(s32, s32);
    extern void moby_anim_blend_flags(void *, s32, s32, s32, s32);
    extern void moby_point_position_us(void *, s32, void *);
    extern s32 light_remove(s32);
    extern u8 *gun_target(void *, void *, f32, f32, f32, f32, f32, s32);
    extern void rumble_stop(s32, s32);
    extern s32 game_mode_in_cutscene(void);
    extern s32 ammo_get(s32);
    extern void hydra_charge_glow(void *, void *, f32);
    extern void moby_anim_blend_us(void *, s32, s32, s32);
    extern s32 sound_slot_active_for_moby(void *, s32);
    extern void vec_rotate_axis_us(void *, void *, void *, f32);
    extern void vec_cubic(f32 *, void *, void *, void *, void *, f32);
    extern void rand_direction_us(void *, f32, f32);
    extern void draw_callback_add(void *, void *);
    extern void hydra_charge_draw(u8 *);
    extern void hydra_fire_draw(u8 *);
    extern s32 zero_qwords_us(void *, s32);
    extern u8 *gun_aim_target(void *, void *, f32, f32, f32, void *, s32, s32, s32, f32, f32, s32, void *,
                                 s32, s32, s32);
    extern s32 hydra_target_count(struct Moby *);
    extern s32 hydra_target_add(u8 *);
    extern s32 hydra_has_target(void);
    extern void hydra_marks_draw(struct Moby *, s32);
    extern void hero_fire_anim_us(s32);
    extern s32 rumble_start(void *, s32);
    extern s32 ammo_use(s32, s32);
    extern f32 vec_length_us(void *);
    extern void hydra_arc_ends_set(u8 *);
    extern void hydra_spit_strike_us(u8 *);
    extern void hydra_arc_points_update(u8 *);
    extern u8 *lightning_bolt_spawn_us(s32, s32, void *, void *, s32);
    extern s32 ball_damage_us(void *, f32, s32, void *, s32);
    HydraVars *vars = *(HydraVars **)&m->pvar;
    vu0_v4 at;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 c;
    s32 count;
    s32 level;
    u8 *beam;
    f32 grow;
    s32 i, j, k2, k4, k5;

    level = ((HydraWeaponRow *)(weapon_table_l01_us + item_weapon_rows_us[0x47] * 0xF0))->level;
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
        m->update_dist = 0xFF;
        D_L01_001E1830_0031FB90 = 0;
        m->state = 1;
        hydra_mark_color_us = 0x7F40FF40;
        hydra_targets_clear(m);
    }
    if (D_001A82EC[0] == 0 && ((HydraWeaponRow *)(weapon_table_l01_us + item_weapon_rows_us[0x47] * 0xF0))->level == 0) {
        help_show(0xCA4, 0x67);
    }
    if (hydra_short_press_count_us >= 8) {
        help_show(0x1519, 0x124);
        hydra_short_press_count_us = 0;
    }
    if (hero_us.state == 1) {
        hero_change_state_us(0x1D, 1);
    }
    if (m->prev_seq == m->cur_seq && (m->anim_flags & 2)) {
        moby_anim_blend_flags(m, 1, 0, 2, 0);
    }
    {
        s32 lv = ((HydraWeaponRow *)(weapon_table_l01_us + item_weapon_rows_us[0x47] * 0xF0))->level;
        if (lv == 2) {
            *(s16 *)&m->bangles = 3;
        } else if (lv == 1) {
            *(s16 *)&m->bangles = 1;
        } else if ((u32)lv > 2) {
            *(s16 *)&m->bangles = 7;
        }
    }
    moby_point_position_us(m, 0, &at);
    *(vu0_q *)&vars->muzzle = *(vu0_q *)&at;
    if (D_L01_001DC97C_0031FB90 != -1) {
        light_remove(D_L01_001DC97C_0031FB90);
        D_L01_001DC97C_0031FB90 = -1;
    }
    if (hero_us.state == 0x1D || hero_us.look_cam_mode != 0) {
        *(vu0_q *)&vars->aim = *(vu0_q *)D_L01_001E2A60_0031FB90;
    } else {
        *(vu0_q *)&vars->aim = *(vu0_q *)&((struct Moby *)hero_us.body_moby)->matrix;
    }
    beam = gun_target(&vars->muzzle, &vars->aim, DEG_TO_RAD(20.0f), DEG_TO_RAD(55.0f), 10.0f, DEG_TO_RAD(45.0f),
                             DEG_TO_RAD(35.0f), 1);
    if (D_L01_001E1830_0031FB90 == 0) {
        if (vars->rumble >= 0) {
            rumble_stop(vars->rumble, 0);
            vars->rumble = -1;
        }
        stop_sound(m, vars);
    }
    if (game_mode_current_us == 6) {
        stop_sound(m, vars);
    } else if (game_mode_in_cutscene() || hero_us.state == 0x65 || hero_us.state == 0x74) {
        stop_sound(m, vars);
    }
    if (!ammo_get(-1) && hydra_firing_us == 0 && D_L01_001E1830_0031FB90 == 0 &&
        (hero_pad_us->pressed & hero_us.item_slots[0].fire_button)) {
        moby_play_sound_us(3, 0, m);
        D_L01_001E18A4_0031FB90 = 0;
    }
    if ((hero_pad_us->held & hero_us.item_slots[0].fire_button) && ammo_get(-1) &&
        hydra_firing_us == 0 && hero_us.no_firing == 0 && game_mode_current_us == 0 && hero_us.state != 0x74) {
        s32 n;
        s32 have;

        D_L01_001E1830_0031FB90++;
        if (D_L01_001E1830_0031FB90 > 150) {
            D_L01_001E1830_0031FB90 = 150;
        }
        vars->fire_timer = hydra_fire_frames_us;
        if (hero_us.no_firing == 0) {
            f32 k;

            grow = (f32)D_L01_001E1830_0031FB90 * 0.007f;
            if (0.7f < grow) {
                grow = 0.7f;
            }
            hydra_charge_glow(m, &at, grow);
            if (m->cur_seq != 2) {
                moby_anim_blend_us(m, 2, 0, 0);
            }
            if (!sound_slot_active_for_moby(m, vars->aim_sound_slot)) {
                if (game_mode_current_us == 0 && hero_us.state != 0x74) {
                    vars->aim_sound_slot = moby_play_sound_us(2, 4, m);
                }
            }
            if (D_L01_001E1830_0031FB90 >= 5) {
                if (D_L01_001DFBC0_0031FB90 & 1) {
                    s32 i;
                    for (i = 0; i < 2; i++) {
                        *(vu0_q *)&a = *(vu0_q *)&((struct Moby *)hero_us.body_moby)->matrix[2];
                        vec_rotate_axis_us(&a, &a, &vars->aim,
                                         rand_range_us(-180.0f, 180.0f) * DEG_TO_RAD(1.0f));
                        vec_set_length_us(&a, (s32)&a, rand_range_us(1.0f, 4.0f) + grow);
                        vec_add_ab(&a, &vars->muzzle, &a);
                        if (hero_us.state == 0x1D || hero_us.look_cam_mode != 0) {
                            *(vu0_q *)&b = *(vu0_q *)D_L01_001E2A60_0031FB90;
                        } else {
                            *(vu0_q *)&b = *(vu0_q *)&((struct Moby *)hero_us.body_moby)->matrix;
                        }
                        vec_set_length_us(&b, (s32)&b, -rand_range_us(1.0f, 4.0f) + grow);
                        vec_add_ab(&b, &vars->muzzle, &b);
                        moby_point_position_us(m, 1, &c);
                        for (j = 0; j < 20; j++) {
                            k = j * 0.05f;
                            if (j == 19) {
                                k = 1.0f;
                            }
                            vec_cubic(&D_L01_00276B20_0031FB90[i][j].x, &vars->muzzle, &c, &a, &b, k);
                            D_L01_00276B20_0031FB90[i][j].x += rand_range_us(-0.05f, 0.05f);
                            D_L01_00276B20_0031FB90[i][j].y += rand_range_us(-0.05f, 0.05f);
                            D_L01_00276B20_0031FB90[i][j].z += rand_range_us(-0.05f, 0.05f);
                        }
                    }
                }
                if (D_L01_001E1830_0031FB90 >= 20 && level >= 2) {
                    for (i = 0; i < 2; i++) {
                        *(vu0_q *)&a = *(vu0_q *)&((struct Moby *)hero_us.body_moby)->matrix[2];
                        vec_rotate_axis_us(&a, &a, &vars->aim,
                                         rand_range_us(-180.0f, 180.0f) * DEG_TO_RAD(1.0f));
                        vec_set_length_us(&a, (s32)&a, rand_range_us(1.0f, 4.0f) + grow);
                        vec_add_ab(&a, &vars->muzzle, &a);
                        if (fe_func_0038CAD0((s32)&D_L01_001E1878_0031FB90[i]) && hero_us.state != 7 &&
                            hero_us.state != 0xB && hero_us.state != 0xE && hero_us.state != 0x14) {
                            rand_direction_us(&b, 3.0f, 3.0f);
                            vec_add_ab(&b, &b, &vars->muzzle);
                            if (coll_line_us(&vars->muzzle, &b, 0x10, (u8 *)hero_us.body_moby, 0)) {
                                D_L01_001E1880_0031FB90[i] = D_L01_001EAAA0_0031FB90;
                            } else {
                                vu0_v4 *cp = &c;
                                f32 r = rand_range_us(-70.0f, 70.0f);
                                if (hero_us.state == 0x1D || hero_us.look_cam_mode != 0) {
                                    vec_rotate_axis_us(cp, D_L01_001E2A60_0031FB90, D_L01_001E2A60_0031FB90 + 2,
                                                     r * DEG_TO_RAD(1.0f));
                                } else {
                                    vec_rotate_axis_us(cp, hero_us.body_moby->matrix, &hero_us.body_moby->matrix[2],
                                                     r * DEG_TO_RAD(1.0f));
                                }
                                vec_set_length_us((f32 *)&c, (s32)&c, 3.0f);
                                vec_add_ab(&D_L01_001E1880_0031FB90[i], &hero_position_us, &c);
                            }
                            D_L01_001E1878_0031FB90[i] = fe_func_00382498(15, 25);
                        } else {
                            vec_sub_ba(&b, &D_L01_001E1880_0031FB90[i], &vars->muzzle);
                            vec_set_length_us((f32 *)&b, (s32)&b, rand_range_us(1.0f, 4.0f) + grow);
                            vec_add_ab(&b, &vars->muzzle, &b);
                            for (j = 0; j < 10; j++) {
                                k = j * 0.1f;
                                if (j == 9) {
                                    k = 1.0f;
                                }
                                vec_cubic(&D_L01_00276DA0_0031FB90[i][j].x, &vars->muzzle,
                                                  &D_L01_001E1880_0031FB90[i], &a, &b, k);
                                D_L01_00276DA0_0031FB90[i][j].x += rand_range_us(-0.04f, 0.04f);
                                D_L01_00276DA0_0031FB90[i][j].y += rand_range_us(-0.04f, 0.04f);
                                D_L01_00276DA0_0031FB90[i][j].z += rand_range_us(-0.04f, 0.04f);
                            }
                        }
                    }
                }
                draw_callback_add(hydra_charge_draw, m);
            }
        }
        {
            u8 **list = (u8 **)&a;
            zero_qwords_us(list, 0x20);
            *(HydraTargetFilter *)&c = D_L01_001DC9D0[0];
            if (hero_us.state == 0x1D || hero_us.look_cam_mode != 0) {
                vec_set_length_us((f32 *)&vars->aim, (s32)D_L01_001E2A60_0031FB90, 32.0f);
            } else {
                vec_set_length_us((f32 *)&vars->aim, (s32)(hero_us.body_moby->matrix), 32.0f);
            }
            vec_set_length_us((f32 *)&vars->aim, (s32)&vars->aim, 1.0f);
            gun_aim_target(&vars->muzzle, &vars->aim, DEG_TO_RAD(20.0f), DEG_TO_RAD(20.0f), 32.0f, &count, (s32)list, 8,
                              0, DEG_TO_RAD(20.0f), DEG_TO_RAD(20.0f), 0, &c, 1, -1, 0);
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
                        moby_play_sound_us(0, 0, (u8 *)m);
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
        if (vars->fire_timer == hydra_fire_frames_us) {
            f32 ang;
            f32 len;
            s32 small;

            hero_fire_anim_us(-1);
            vars->rumble = rumble_start(hydra_fire_rumble_us, 0);
            ammo_use(-1, 1);
            hydra_short_press_count_us = -1;
            D_L01_001E18A4_0031FB90 = 1;
            moby_play_sound_us(1, 0, (u8 *)m);
            stop_sound(m, vars);
            hydra_firing_us = 1;
            if (hero_us.state == 0x1D || hero_us.look_cam_mode != 0) {
                vec_set_length_us((f32 *)&vars->aim, (s32)D_L01_001E2A60_0031FB90, 32.0f);
            } else {
                vec_set_length_us((f32 *)&vars->aim, (s32)(hero_us.body_moby->matrix), 32.0f);
            }
            vec_add_ba(&vars->aim_end, &vars->aim, &at);
            small = (u32)level < 2;
            *(vu0_q *)&vars->unk_20 = *(vu0_q *)&vars->muzzle;
            vars->unk_20.z += D_L01_001DC984_0031FB90;
            vec_sub_ab(&vars->unk_20, &vars->unk_20, &vars->muzzle);
            if (small) {
                ang = -107.0f;
            } else if ((u32)(level - 2) < 2) {
                ang = -80.0f;
            } else {
                ang = -60.0f;
            }
            vec_rotate_axis_us(&vars->unk_20, &vars->unk_20, &vars->aim, ang * DEG_TO_RAD(1.0f));
            len = vec_length_us(&vars->unk_20);
            D_L01_001E18A0_0031FB90 = 0.2f;
            if (hydra_has_target()) {
                D_L01_001E18A0_0031FB90 = rand_range_us(0.05f, 0.1f);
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
                vec_set_length_us((f32 *)&vars->unk_20, (s32)&vars->unk_20, s);
                vec_rotate_axis_us(&D_L01_00276A40_0031FB90[i], &vars->unk_20, &vars->aim, ang * DEG_TO_RAD(1.0f));
                vec_add_ba(&D_L01_00276A40_0031FB90[i], &vars->muzzle, &D_L01_00276A40_0031FB90[i]);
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
            if (hero_us.state == 0x1D || hero_us.look_cam_mode != 0) {
                fe_func_0038CE20(&a, D_L01_001E2A60_0031FB90, 10.0f);
            } else {
                fe_func_0038CE20(&a, hero_us.body_moby->matrix, 10.0f);
            }
            fe_func_0038CE20(&b, &hero_us.body_moby->matrix[2], 1.5f);
            vec_add_ba(&a, &hero_us.pos, &a);
            vec_add_ab(&a, &b, &a);
            lightning_bolt_spawn_us((s32)beam, 0x804020, &a, m, 0);
        }
        if (vars->fire_timer >= 5 && D_L01_001DC9B4 == 0) {
            hydra_charge_glow(m, &at, 0.7f);
        }
        if (D_L01_001DC9B4 == 0) {
            if (vars->fire_timer == 0x1B) {
                hydra_spit_strike_us((u8 *)m);
            }
            if (D_L01_001DFBC0_0031FB90 % 3 != 0) {
                hydra_arc_points_update((u8 *)m);
            }
            draw_callback_add(hydra_fire_draw, m);
        }
        fe_func_0038CAD0((s32)&vars->fire_timer);
    } else if ((u32)(D_L01_001E1830_0031FB90 - 1) < 19) {
        if (hydra_short_press_count_us != -1) {
            hydra_short_press_count_us++;
        }
        moby_play_sound_us(5, 0, (u8 *)m);
    } else if (D_L01_001E1830_0031FB90 >= 20 && D_L01_001DC9C8 != 0) {
        if (hydra_has_target()) {
            hero_fire_anim_us(-1);
            vars->rumble = rumble_start(hydra_fire_rumble_us, 0);
            moby_play_sound_us(1, 0, (u8 *)m);
            stop_sound(m, vars);
            hydra_firing_us = 1;
            hydra_arc_ends_set((u8 *)m);
            for (i = 0; i < hydra_arc_count_us; i++) {
                u8 *t = D_L01_001E1838_0031FB90[i];

                ((HydraDirectDamage *)&a)->dir = *(vu0_q *)&D_L01_00276AB0_0031FB90[i];
                lightning_bolt_spawn_us((s32)t, 0x804020, &a, m, 0);
                ((HydraDirectDamage *)&a)->unk_20 = 1;
                ((HydraDirectDamage *)&a)->owner = m;
                vec_sub_ba(&a, &D_L01_00276AB0_0031FB90[i], &m->position);
                vec_set_length_us((f32 *)&a, (s32)&a, 1.0f);
                a.w = 5627.9248046875f;
                ((HydraDirectDamage *)&a)->oclass = *(u16 *)&m->oclass;
                ((HydraDirectDamage *)&a)->unk_18 = 3;
                ((HydraDirectDamage *)&a)->unk_19 = 2;
                {
                    s32 off = item_weapon_rows_us[0x47] * 0xF0;

                    ((HydraDirectDamage *)&a)->damage = ((HydraWeaponRow *)((s32)weapon_table_l01_us + off))->damage;
                }
                ((HydraDirectDamage *)&a)->flags = 0x410000;
                vec_set_length_us((f32 *)&a, (s32)&a, 0.5f);
                ball_damage_us(&D_L01_00276AB0_0031FB90[i], 1.0f, 1, (u8 *)hero_us.body_moby, (s32)&a);
            }
        }
        if (vars->fire_timer >= 5 && D_L01_001DC9B4 == 0) {
            hydra_charge_glow(m, &at, 0.7f);
        }
        fe_func_0038CAD0((s32)&vars->fire_timer);
    }
    if (vars->fire_timer <= 0) {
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
