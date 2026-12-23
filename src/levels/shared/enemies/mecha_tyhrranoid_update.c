#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "names/levels/single/d_l01_001dfc4c.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/levels/single/d_l01_0021f6c0.h"
#include "names/levels/single/d_l01_00221098.h"

/* localdecomp:start func_L01_003A0778 */
#include "vu0.h"
typedef int u128_t __attribute__((mode(TI)));
typedef union { u8 b[0x2A00]; s16 h[0x1500]; u16 uh[0x1500]; s32 i[0xA80]; u32 u[0xA80]; f32 f[0xA80]; u8 *ptr[0xA80]; u128_t q[0x2A0]; } Hero;
typedef union { u8 b[0x500]; s8 c[0x500]; s16 h[0x280]; u16 uh[0x280]; s32 i[0x140]; u32 u[0x140]; f32 f[0x140]; u8 *ptr[0x140]; u128_t q[0x50]; } Obj;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4;
typedef struct { u8 p[0x10]; s16 n10; s16 n12; s16 n14; s16 n16; u8 p18[4]; s32 *list1C; s32 *list20; u8 p24[0x0C]; } Rec30;
typedef struct { s32 count; u8 p4[0x1C]; Rec30 recs[1]; } Hdr30;
typedef struct { u8 b[0x80]; } Rec80;

extern Hero hero;
extern u8 hero_position[];
extern u8 story_flags[];
extern s32 level_current;
extern s32 game_mode_current;
extern s32 zero_vector;
extern Hdr30 *shape_group_table;
extern u8 *moby_array;
extern u8 *level_cuboids_l01;
extern s32 *map_path_table[];
extern u8 *particle_type_textures[];
extern f32 mecha_tyhrranoid_launch_takeoff_frame;
__asm__(".extern D_L01_001DE250, 4");
extern f32 mecha_tyhrranoid_launch_apex_frame;
__asm__(".extern D_L01_001DE254, 4");
extern f32 mecha_tyhrranoid_launch_land_frame;
__asm__(".extern D_L01_001DE258, 4");
extern f32 mecha_tyhrranoid_launch_grow_rate;
__asm__(".extern D_L01_001DE268, 4");
extern f32 mecha_tyhrranoid_launch_drag;
__asm__(".extern D_L01_001DE26C, 4");
extern f32 mecha_tyhrranoid_launch_float_speed;
__asm__(".extern D_L01_001DE270, 4");
extern f32 mecha_tyhrranoid_launch_fade_rate;
__asm__(".extern D_L01_001DE274, 4");

extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern f32 rand_angle(void);
extern Obj *moby_damage_record(void *);
extern s32 point_in_cuboid(void *, s32, s32);
extern void rand_direction(void *, f32, f32);
extern s32 timer_tick(void *);
extern s32 timer_tick_short(void *);
extern f32 vec_distance(void *, void *);
extern f32 vec_distance_xy(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 angle_between(f32, f32);
extern s32 moby_play_sound(s32, s32, void *);
extern void moby_point_position(void *, s32, void *);
extern void moby_anim_blend(Obj *, s32, s32, s32);
extern void explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 mecha_tyhrranoid_perceive(Obj *);
extern void mecha_tyhrranoid_remove(Obj *, s32);
extern void mecha_tyhrranoid_die(Obj *);
extern void mecha_tyhrranoid_upkeep(Obj *);
extern s32 muzzle_flash_spawn(Obj *, void *, void *, f32);
extern s32 mecha_beam_spawn(Obj *, void *, void *, s32, f32);
extern f32 moby_anim_frame_number(Obj *);
extern f32 rand_range_signed(f32, f32);
extern void moby_set_state(Obj *, s32, s32);
extern s32 moby_group_count(s32, s32, s32);
extern void alert_group_e81e0(s32, s32);
extern s32 moby_class_change(Obj *, s32, s32);
extern void ball_damage_pushed_at_joint(Obj *, f32, f32, f32, s32, s32, s32, s32, s32);
extern void angle_approach(void *, f32, f32, f32, f32, void *, s32);
extern s32 anim_frame_reached(Obj *, f32);
extern s32 enemy_knockback_update(Obj *, void *);
extern s32 moby_state_entered(Obj *);
extern s32 moby_substate_entered(Obj *);
extern s32 moby_is_triggered(void *);
extern s32 point_in_shape_group(void *, s32);
extern void nav_goal_update(Obj *, void *, s32, s32);
extern void nav_goal_set_moby(Obj *, void *, void *);
extern void nav_goal_set_point(Obj *, void *, void *);
extern void walker_step_facing_point(Obj *, void *);
extern void walker_step(void *, void *, f32);
extern void walker_step_in_place(Obj *);
extern s32 walker_turn_towards(Obj *, f32);
extern void walker_set_params(Obj *, f32, f32, f32, f32);
extern s32 walker_follow_path_by_index(Obj *, s32);
extern void walker_set_path(Obj *, void *, s32, s32);
extern s32 walker_jump_step(Obj *, f32, f32, f32);
extern u8 *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern void moby_sounds_stop(Obj *, s32);

/* Per-frame update of the Mecha-Tyhrranoid. It handles perception and death, changes the moby to
   class 0x18A2 on the levels that call for it, picks a new behavior state from what it sees,
   then runs that state: idling, walking to points, following paths, meleeing, firing its twin
   beams and arriving after a launch. */
void mecha_tyhrranoid_update(Obj *moby) {
    V4 point, direction, target_point;
    Obj *pvars;
    s32 damage_flags;

    pvars = (Obj *)moby->ptr[0x68 / 4];
    if (mecha_tyhrranoid_perceive(moby) != 0) {
        mecha_tyhrranoid_remove(moby, 1);
        return;
    }
    if (level_current == 1 && pvars->i[0x42C / 4] == 0 && pvars->i[0x3C0 / 4] != 0) {
        moby_class_change(moby, 0x1F02, 0x18A2);
        moby->h[0xAA / 2] = 0x18A2;
        pvars->i[0x42C / 4] = 1;
    }
    if (story_flags[0x7C] != 0 && pvars->i[0x42C / 4] == 0) {
        if (moby_class_change(moby, 0x1F03, 0x18A2) != 0) {
            moby->h[0xAA / 2] = 0x18A2;
            pvars->i[0x42C / 4] = 1;
        }
    } else if ((level_current == 0xD || level_current == 0x10 || level_current == 0x1D || level_current == 0xC || level_current == 0x45)
               && pvars->i[0x42C / 4] == 0 && story_flags[0x7C] == 0) {
        pvars->i[0x42C / 4] = 1;
        moby_class_change(moby, 0x1ED9, 0x18A2);
        moby->h[0xAA / 2] = 0x18A2;
    }
    if (game_mode_current == 2) {
        if ((moby->b[0x34] ^ 1) & 1) {
            moby->i[0x98 / 4] = 0;
            moby->uh[0x34 / 2] = (moby->uh[0x34 / 2] | 0x41) & ~0x1000;
            moby_sounds_stop(moby, 1);
            pvars->i[0x428 / 4] = 1;
        }
        return;
    }
    if (pvars->i[0x428 / 4] != 0) {
        Obj *c = (Obj *)moby->ptr[0x24 / 4];
        moby->uh[0x34 / 2] &= 0xFFBE;
        moby->uh[0x34 / 2] |= c->uh[0x44 / 2] & 0x1000;
        moby->i[0x98 / 4] = c->i[0x10 / 4];
        pvars->i[0x428 / 4] = 0;
    }
    damage_flags = 1;
    if (pvars->b[0x5F] != 0) {
        damage_flags = 0x10001;
    }

    switch (moby->b[0x95]) {
    case 5:
        if (moby_is_triggered(moby_array + (pvars->i[0x3AC / 4] << 8)) != 0) {
            moby_set_state(moby, 2, 0);
            if (moby->b[0x43] != 0) {
                moby_anim_blend(moby, 0, 0, 0);
            }
            if (pvars->i[0x2F8 / 4] != -1) {
                moby_set_state(moby, 4, -1);
                if (moby->b[0x43] != 8) {
                    moby_anim_blend(moby, 8, 0, 0);
                }
            }
        }
        break;
    case 0: {
        s32 target_dead;

        if (moby_substate_entered(moby) != 0 && pvars->h[0x2E6 / 2] == 0) {
            pvars->h[0x2E6 / 2] = (rand_int(0, 0x1E) * 5 + 2) / 6;
        }
        target_dead = 0;
        if (pvars->i[0x3C8 / 4] != -1) {
            u8 *watched_moby = moby_array + (pvars->i[0x3C8 / 4] << 8);
            f32 *q = (f32 *)moby_damage_record(watched_moby);
            if (watched_moby == 0 || watched_moby[0x20] == 0xFE) {
                target_dead = 1;
            } else if (watched_moby[0x20] == 0xFD) {
                target_dead = 1;
            } else if (q != 0 && *q <= 0.0f) {
                target_dead = 1;
            }
        }
        if (pvars->i[0x3CC / 4] != 0xFF && moby_group_count(pvars->i[0x3CC / 4], -1, 1) != 0) {
            target_dead = 0;
        }
        if ((pvars->h[0x234 / 2] == 1 || target_dead) && timer_tick_short(&pvars->h[0x2E6 / 2]) != 0) {
            if (moby->b[0x43] != 8) {
                moby_anim_blend(moby, 8, 0, (rand_int(6, 0xA) * 5 + 2) / 6);
            }
            moby_set_state(moby, 7, 2);
            if (pvars->i[0x2EC / 4] != -1) {
                moby_set_state(moby, 9, -1);
                if (moby->b[0x43] != 8) {
                    moby_anim_blend(moby, 8, 0, 8);
                }
            } else if (pvars->i[0x3B0 / 4] != -1) {
                moby_set_state(moby, 0xA, -1);
            } else if (pvars->i[0x3D0 / 4] != -1 && shape_group_table->recs[pvars->i[0x3D0 / 4]].n12 != 0) {
                moby_set_state(moby, 0xB, -1);
            }
        } else if (pvars->i[0x418 / 4] != 0) {
            if (pvars->i[0x414 / 4] != -1 && shape_group_table->recs[pvars->i[0x414 / 4]].n12 != 0) {
                if (moby->b[0x43] != 8) {
                    moby_anim_blend(moby, 8, 0, 8);
                }
                moby_set_state(moby, 0xB, 3);
            }
        } else if (pvars->i[0x2E8 / 4] != 0 && timer_tick_short(&pvars->h[0x2E6 / 2]) != 0) {
            moby_set_state(moby, 5, 1);
            pvars->i[0x2E8 / 4] = 0;
            if (pvars->i[0x2E0 / 4] < 0xFA) {
                pvars->i[0x2E0 / 4] = (rand_int(0x1E0, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    }
    case 1:
        if (pvars->h[0x234 / 2] == 1) {
            if (moby->b[0x43] != 8) {
                moby_anim_blend(moby, 8, 0, 8);
            }
            moby_set_state(moby, 7, 2);
            if (pvars->i[0x2EC / 4] != -1) {
                moby_set_state(moby, 9, -1);
                if (moby->b[0x43] != 8) {
                    moby_anim_blend(moby, 8, 0, 8);
                }
            } else if (pvars->i[0x3B0 / 4] != -1) {
                moby_set_state(moby, 0xA, -1);
            } else if (pvars->i[0x3D0 / 4] != -1 && shape_group_table->recs[pvars->i[0x3D0 / 4]].n12 != 0) {
                moby_set_state(moby, 0xB, -1);
            }
        } else if (pvars->i[0x418 / 4] != 0) {
            if (pvars->i[0x414 / 4] != -1 && shape_group_table->recs[pvars->i[0x414 / 4]].n12 != 0) {
                if (moby->b[0x43] != 8) {
                    moby_anim_blend(moby, 8, 0, 8);
                }
                moby_set_state(moby, 0xB, 3);
            }
        } else if (pvars->i[0x2E0 / 4] == 0) {
            moby_set_state(moby, 2, 0);
        }
        break;
    case 2:
        if (pvars->h[0x234 / 2] != 1 && moby_substate_entered(moby) == 0 && moby->b[0x20] != 0xE && rand_below(0x1E) != 0) {
            if (moby->b[0x21] != 0xFF) {
                alert_group_e81e0(moby->b[0x21], 0);
            }
            moby_set_state(moby, 6, 1);
            if (moby->b[0x43] != 8) {
                moby_anim_blend(moby, 8, 0, ((rand_int(6, 0xA) * 5 + 2) / 6 * 5 + 2) / 6);
            }
            pvars->i[0x2E0 / 4] = (rand_int(0x244, 0x258) * 5 + 2) / 6;
        }
        if (level_current == 0x1D && pvars->i[0x418 / 4] != 0) {
            if (pvars->i[0x414 / 4] != -1 && shape_group_table->recs[pvars->i[0x414 / 4]].n12 != 0) {
                if (moby->b[0x43] != 8) {
                    moby_anim_blend(moby, 8, 0, 8);
                }
                moby_set_state(moby, 0xB, 3);
            }
        }
        break;
    case 3:
        if (moby_substate_entered(moby) != 0 && pvars->i[0x3B4 / 4] == 0 && pvars->h[0x2E6 / 2] == 0) {
            if (level_current == 0x1D) {
                pvars->i[0x2EC / 4] = -1;
            }
            pvars->h[0x2E6 / 2] = (rand_int(0, 0x28) * 5 + 2) / 6;
        }
        if (pvars->h[0x234 / 2] == 1 && timer_tick_short(&pvars->h[0x2E6 / 2]) != 0
            && (level_current != 0x1D || pvars->i[0x418 / 4] == 0)) {
            if (moby->b[0x43] != 8) {
                moby_anim_blend(moby, 8, 0, (rand_int(6, 0xA) * 5 + 2) / 6);
            }
            moby_set_state(moby, 7, 2);
            if (pvars->i[0x2EC / 4] != -1) {
                moby_set_state(moby, 9, -1);
                if (moby->b[0x43] != 8) {
                    moby_anim_blend(moby, 8, 0, 8);
                }
            } else if (pvars->i[0x3B0 / 4] != -1) {
                moby_set_state(moby, 0xA, -1);
            } else if (pvars->i[0x3D0 / 4] != -1 && shape_group_table->recs[pvars->i[0x3D0 / 4]].n12 != 0) {
                moby_set_state(moby, 0xB, -1);
            }
        }
        break;
    case 4: {
        s32 r = enemy_knockback_update(moby, &pvars->b[0x160]);
        if (level_current == 1 && moby->h[0xB2 / 2] == 0x65 && pvars->f[0x1E8 / 4] > 0.1f) {
            pvars->f[0x1E8 / 4] = 0.1f;
        }
        if (pvars->f[0x30 / 4] <= 0.0f || (r & 1)) {
            if (moby->b[0x21] != 0xFF) {
                alert_group_e81e0(moby->b[0x21], 0);
            }
            mecha_tyhrranoid_die(moby);
            moby_point_position(moby, 4, &point);
            point.z += 1.0f;
            explosion_spawn(&point, 0, 0x19, 0x14, 0x14, 0x14, 0x14, 0, 1.25f, 0.0f, 0.0f, 2.0f,
                              0, 1, 0, 0, 0, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            mecha_tyhrranoid_remove(moby, 1);
            return;
        }
        if (r & 2) {
            if (pvars->h[0x234 / 2] == 1) {
                if (pvars->i[0x3D4 / 4] != -1 && point_in_cuboid(&moby->q[1], pvars->i[0x3D4 / 4], 0) == 0) {
                    pvars->i[0x3B0 / 4] = -1;
                }
                if (moby->b[0x43] != 8) {
                    moby_anim_blend(moby, 8, 0, 8);
                }
                moby_set_state(moby, 7, 2);
                if (pvars->i[0x3B0 / 4] != -1) {
                    moby_set_state(moby, 0xA, -1);
                } else if (pvars->i[0x3D0 / 4] != -1 && shape_group_table->recs[pvars->i[0x3D0 / 4]].n12 != 0) {
                    moby_set_state(moby, 0xB, -1);
                }
                if (level_current == 0x1A && pvars->i[0x2EC / 4] != -1) {
                    moby_set_state(moby, 9, -1);
                    if (moby->b[0x43] != 8) {
                        moby_anim_blend(moby, 8, 0, 8);
                    }
                }
            } else {
                moby_set_state(moby, 2, 1);
                if (moby->b[0x43] != 0) {
                    moby_anim_blend(moby, 0, 0, 0);
                }
                if (pvars->i[0x2F8 / 4] != -1) {
                    moby_set_state(moby, 4, -1);
                    if (moby->b[0x43] != 8) {
                        moby_anim_blend(moby, 8, 0, 0);
                    }
                }
                pvars->i[0x2E0 / 4] = (rand_int(0x244, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    }
    case 6:
    case 7:
    case 8:
        break;
    }

    switch (moby->b[0x20]) {
    case 1:
        break;
    case 2:
        if ((moby->b[0x60] & 2) && (pvars->i[0x3A8 / 4] == 0 || pvars->i[0x2F8 / 4] != -1)) {
            moby_set_state(moby, 3, -1);
            if (moby->b[0x43] != 8) {
                moby_anim_blend(moby, 8, 0, 8);
            }
            if (pvars->i[0x2F8 / 4] != -1) {
                s32 *path = map_path_table[pvars->i[0x2F8 / 4]];
                f32 d = vec_distance_xy(&moby->q[1], path + 4);
                if (vec_distance_xy(&moby->q[1], path + path[0] * 4) < d) {
                    walker_set_path(moby, path, 0, path[0] - 1);
                } else {
                    walker_set_path(moby, path, path[0] - 1, 0);
                }
                moby_set_state(moby, 4, -1);
            }
        }
        break;
    case 4:
        if (moby_state_entered(moby) != 0) {
            walker_set_params(moby, 0.0112000005f, 0.120000005f, 0.0201061945f, 0.50265485f);
        }
        if (walker_follow_path_by_index(moby, pvars->i[0x2F8 / 4]) != 0) {
            if (moby->b[0x43] != 2) {
                moby_anim_blend(moby, 2, 0, 0xC);
            }
            moby_set_state(moby, 2, -1);
        }
        break;
    case 3: {
        if (moby_state_entered(moby) != 0) {
            f32 a = rand_angle();
            f32 r = rand_range(6.0f, 9.0f);
            qzero(&pvars->b[0x390]);
            pvars->f[0x390 / 4] = fast_cos(a) * r;
            pvars->f[0x394 / 4] = fast_sin(a) * r;
            vec_add_ab(&pvars->b[0x390], &pvars->b[0x390], &pvars->b[0x380]);
            if (pvars->i[0x2FC / 4] != -1 && point_in_shape_group(&pvars->b[0x390], pvars->i[0x2FC / 4]) == 0) {
                pvars->q[0x390 / 16] = pvars->q[0x380 / 16];
            }
            pvars->i[0x3A4 / 4] = rand_int(0x190, 0x212);
            walker_set_params(moby, 0.0112000005f, 0.120000005f, 0.0201061945f, 0.50265485f);
        }
        walker_step(moby, &pvars->b[0x390], moby->f[0xF8 / 4]);
        angle_approach(&moby->f[0xF8 / 4], fast_atan2(pvars->f[0x390 / 4] - moby->f[0x10 / 4], pvars->f[0x394 / 4] - moby->f[0x14 / 4]), 0.00418879045f, 0.00251327432f, 0.125663713f, &pvars->b[0x3A0], 0);
        if (vec_distance_xy(&moby->q[1], &pvars->b[0x390]) < 0.75f) {
            f32 a = rand_angle();
            f32 r = rand_range(6.0f, 9.0f);
            qzero(&pvars->b[0x390]);
            pvars->f[0x390 / 4] = fast_cos(a) * r;
            pvars->f[0x394 / 4] = fast_sin(a) * r;
            vec_add_ab(&pvars->b[0x390], &pvars->b[0x390], &pvars->b[0x380]);
            if (pvars->i[0x2FC / 4] != -1 && point_in_shape_group(&pvars->b[0x390], pvars->i[0x2FC / 4]) == 0) {
                pvars->q[0x390 / 16] = pvars->q[0x380 / 16];
            }
        }
        if (timer_tick(&pvars->b[0x3A4]) != 0) {
            if (moby->b[0x43] != 2) {
                moby_anim_blend(moby, 2, 0, 0xC);
            }
            moby_set_state(moby, 2, -1);
        }
        break;
    }
    case 6:
        if (moby_state_entered(moby) != 0) {
            walker_set_params(moby, 0.0112000005f, 0.120000005f, 0.0201061945f, 0.50265485f);
        }
        walker_step_facing_point(moby, &pvars->b[0x380]);
        if (vec_distance_xy(&moby->q[1], &pvars->b[0x380]) < 0.75f) {
            moby_set_state(moby, 2, -1);
            if (moby->b[0x43] != 1) {
                moby_anim_blend(moby, 1, 0, 8);
            }
        }
        break;
    case 9:
        if (moby_state_entered(moby) != 0) {
            walker_set_params(moby, 0.0112000005f, 0.120000005f, 0.0201061945f, 0.50265485f);
        }
        if (walker_follow_path_by_index(moby, pvars->i[0x2EC / 4]) != 0
            || (vec_distance_xy(&moby->q[1], &pvars->b[0x220]) < 8.0f && pvars->i[0x3C4 / 4] == 0)) {
            if (level_current == 0x1A) {
                pvars->i[0x2EC / 4] = -1;
            }
            moby_set_state(moby, 7, -1);
            if (pvars->i[0x3B0 / 4] != -1) {
                moby_set_state(moby, 0xA, -1);
            } else if (pvars->i[0x3D0 / 4] != -1 && shape_group_table->recs[pvars->i[0x3D0 / 4]].n12 != 0) {
                moby_set_state(moby, 0xB, -1);
            }
        }
        break;
    case 10: {
        u8 *t = level_cuboids_l01 + (pvars->i[0x3B0 / 4] << 7);
        if (moby_state_entered(moby) != 0) {
            walker_set_params(moby, 0.0112000005f, 0.120000005f, 0.0201061945f, 0.50265485f);
            *(u128_t *)&point = *(u128_t *)(t + 0x30);
            nav_goal_set_point(moby, &point, &pvars->b[0x430]);
        }
        if (vec_distance_xy(&moby->q[1], t + 0x30) < 0.5f) {
            goto face;
        }
    walk:
        nav_goal_update(moby, &pvars->b[0x430], 0, 0);
        walker_step_facing_point(moby, &pvars->b[0x430]);
        goto count;
    }
    case 11: {
        if (moby_state_entered(moby) != 0) {
            s32 k1;
            s32 k2;
            walker_set_params(moby, 0.0112000005f, 0.120000005f, 0.0201061945f, 0.50265485f);
            if (moby->b[0x95] == 3) {
                *(u128_t *)&pvars->b[0x3E0] = *(u128_t *)(level_cuboids_l01 + (*shape_group_table->recs[pvars->i[0x414 / 4]].list20 << 7) + 0x30);
                for (k1 = 0; k1 < shape_group_table->recs[pvars->i[0x414 / 4]].n12; k1++) {
                    u8 *t = level_cuboids_l01 + (shape_group_table->recs[pvars->i[0x414 / 4]].list20[k1] << 7);
                    f32 d = vec_distance_xy(t + 0x30, &pvars->b[0x220]);
                    if ((vec_distance_xy(&pvars->b[0x3E0], &pvars->b[0x220]) < d || vec_distance_xy((u8 *)&moby->q[1], &pvars->b[0x3E0]) < 2.0f)
                        && vec_distance_xy((u8 *)&moby->q[1], t + 0x30) > 2.0f) {
                        *(u128_t *)&pvars->b[0x3E0] = *(u128_t *)(t + 0x30);
                    }
                }
            } else {
                if (pvars->i[0x3D0 / 4] != -1) {
                    s32 o = pvars->i[0x3D0 / 4] * 0x30;
                    if (*(s16 *)((u8 *)shape_group_table + o + 0x32) != 0) {
                    *(u128_t *)&pvars->b[0x3E0] = *(u128_t *)(level_cuboids_l01 + (**(s32 **)((u8 *)shape_group_table + o + 0x40) << 7) + 0x30);
                    for (k2 = 0; k2 < shape_group_table->recs[pvars->i[0x3D0 / 4]].n12; k2++) {
                        u8 *t = level_cuboids_l01 + (shape_group_table->recs[pvars->i[0x3D0 / 4]].list20[k2] << 7);
                        f32 d = vec_distance_xy(t + 0x30, &pvars->b[0x220]);
                        if ((vec_distance_xy(&pvars->b[0x3E0], &pvars->b[0x220]) < d || vec_distance_xy((u8 *)&moby->q[1], &pvars->b[0x3E0]) < 2.0f)
                            && vec_distance_xy((u8 *)&moby->q[1], t + 0x30) > 2.0f) {
                            *(u128_t *)&pvars->b[0x3E0] = *(u128_t *)(t + 0x30);
                        }
                    }
                    }
                }
            }
            *(u128_t *)&point = pvars->q[0x3E0 / 16];
            nav_goal_set_point(moby, &point, &pvars->b[0x430]);
        }
        if (!(vec_distance_xy((u8 *)&moby->q[1], &pvars->b[0x3E0]) < 1.0f)) {
            goto walk;
        }
    }
    face:
        walker_turn_towards(moby, fast_atan2(pvars->f[0x220 / 4] - moby->f[0x10 / 4], pvars->f[0x224 / 4] - moby->f[0x14 / 4]));
        if (angle_between(moby->f[0xF8 / 4], fast_atan2(pvars->f[0x220 / 4] - moby->f[0x10 / 4], pvars->f[0x224 / 4] - moby->f[0x14 / 4])) < 0.279252678f) {
            moby_set_state(moby, 0xC, -1);
            if (moby->b[0x43] != 3) {
                moby_anim_blend(moby, 3, 0, (rand_int(0xA, 0xF) * 5 + 2) / 6);
            }
        }
        break;
    case 8: {
        f32 d;
        if (moby_state_entered(moby) != 0) {
            walker_set_params(moby, 0.0112000005f, 0.120000005f, 0.0201061945f, 0.50265485f);
        }
        *(u128_t *)&point = 0;
        point.x = 478.410004f;
        point.y = 888.0f;
        point.z = 117.169998f;
        point.w = 1.0f;
        if (level_current == 4 && vec_distance(&point, &moby->q[1]) < 20.0f && vec_distance(&point, hero_position) < 20.0f) {
            moby_set_state(moby, 0xC, -1);
            if (moby->b[0x43] != 3) {
                moby_anim_blend(moby, 3, 0, 0xC);
            }
            break;
        }
        walker_step_facing_point(moby, &pvars->b[0x220]);
        d = moby_anim_frame_number(moby);
        if (d > 15.0f && d < 33.0f && moby->b[0x42] == 8) {
            ball_damage_pushed_at_joint(moby, 0.5f, 1.0f, 1.0f, 0, damage_flags, 0, 1, 0);
        }
        if (d > 45.0f && moby->b[0x42] == 8) {
            ball_damage_pushed_at_joint(moby, 0.5f, 1.0f, 1.0f, 1, damage_flags, 0, 1, 0);
        }
        if (vec_distance_xy(&moby->q[1], &pvars->b[0x220]) < 10.0f
            && angle_between(moby->f[0xF8 / 4], fast_atan2(pvars->f[0x220 / 4] - moby->f[0x10 / 4], pvars->f[0x224 / 4] - moby->f[0x14 / 4])) < 0.279252678f) {
            moby_set_state(moby, 0xC, -1);
            if (moby->b[0x43] != 3) {
                moby_anim_blend(moby, 3, 0, 0xC);
            }
        }
        if (pvars->i[0xF0 / 4] >= 4) {
            moby_set_state(moby, 0xC, -1);
            if (moby->b[0x43] != 3) {
                moby_anim_blend(moby, 3, 0, 0xC);
            }
            break;
        }
        break;
    }
    case 7: {
        f32 d;
        if (moby_state_entered(moby) != 0) {
            walker_set_params(moby, 0.0112000005f, 0.120000005f, 0.0201061945f, 0.50265485f);
            nav_goal_set_moby(moby, pvars->ptr[0x230 / 4], &pvars->b[0x430]);
        }
        *(u128_t *)&point = 0;
        point.x = 478.410004f;
        point.y = 888.0f;
        point.z = 117.169998f;
        point.w = 1.0f;
        if (level_current == 4 && vec_distance(&point, &moby->q[1]) < 20.0f && vec_distance(&point, hero_position) < 20.0f) {
            moby_set_state(moby, 0xC, -1);
            if (moby->b[0x43] != 3) {
                moby_anim_blend(moby, 3, 0, 0xC);
            }
            break;
        }
        nav_goal_update(moby, &pvars->b[0x430], 0, 0);
        walker_step_facing_point(moby, &pvars->b[0x430]);
        if (pvars->ptr[0x480 / 4] != pvars->ptr[0x230 / 4]) {
            nav_goal_set_moby(moby, pvars->ptr[0x230 / 4], &pvars->b[0x430]);
        }
        d = moby_anim_frame_number(moby);
        if (d > 7.0f && d < 12.0f && moby->b[0x42] == 8) {
            ball_damage_pushed_at_joint(moby, 0.5f, 1.0f, 1.0f, 0, damage_flags, 0, 1, 0);
        }
        if (d > 15.0f && moby->b[0x42] == 8) {
            ball_damage_pushed_at_joint(moby, 0.5f, 1.0f, 1.0f, 1, damage_flags, 0, 1, 0);
        }
        if (vec_distance_xy(&moby->q[1], &pvars->b[0x220]) < 10.0f
            && angle_between(moby->f[0xF8 / 4], fast_atan2(pvars->f[0x220 / 4] - moby->f[0x10 / 4], pvars->f[0x224 / 4] - moby->f[0x14 / 4])) < 0.279252678f) {
            moby_set_state(moby, 0xC, -1);
            if (moby->b[0x43] != 3) {
                moby_anim_blend(moby, 3, 0, 8);
            }
        }
        if (pvars->i[0xF0 / 4] >= 4) {
            moby_set_state(moby, 0xC, -1);
            if (moby->b[0x43] != 3) {
                moby_anim_blend(moby, 3, 0, 0xC);
            }
        }
    count:
        if (pvars->f[0x120 / 4] < pvars->f[0x98 / 4] * 0.8f) {
            pvars->i[0x470 / 4]++;
        }
        break;
    }
    case 12: {
        if (moby_state_entered(moby) != 0) {
            s32 done;
            if (moby->b[0x21] == 0xFF) {
                done = 1;
            } else {
                done = moby->b[0xBC] == 0;
            }
            if (!done) {
                if (moby->b[0x43] != 0) {
                    moby_anim_blend(moby, 0, 0, 8);
                }
                moby_set_state(moby, 0xD, -1);
            } else if (moby->b[0x21] != 0xFF) {
                alert_group_e81e0(moby->b[0x21], 1);
            }
        }
        if (moby->b[0x42] == 3) {
            moby->f[0x48 / 4] = rand_range(0.8f, 0.899999976f);
            if (moby_anim_frame_number(moby) >= 12.0f) {
                u32 colour_1 = 0x202080;
                u32 colour_2 = 0x2040DD;
                s32 k;
                if (pvars->i[0x3C0 / 4] != 0 && level_current == 1) {
                    colour_1 = 0x208020;
                    colour_2 = 0x20DD40;
                }
                moby_point_position(moby, 2, &point);
                for (k = 0; k < 2; k++) {
                    u8 *r;
                    rand_direction(&direction, 0.100000009f, 0.140000015f);
                    if (direction.z < 0.0f) {
                        direction.z = -direction.z;
                    }
                    r = particle_spawn_sprite(&point, &direction, 8, colour_1, (s32)rand_range_signed(2.0f, 5.0f), 0x7F, 0x7F, rand_range(0.8f, 1.25f) * 210000.0f,
                                          2100.0f, 0.00584000023f, 6);
                    if (r != 0) {
                        r[2] = *particle_type_textures[0xD4 / 4];
                    }
                    r = particle_spawn_sprite(&point, &direction, 8, colour_2, (s32)rand_range_signed(2.0f, 5.0f), 0x30, 0x30, rand_range(0.8f, 1.25f) * 210000.0f * 3.0f,
                                          4200.0f, 0.00584000023f, 0);
                    if (r != 0) {
                        r[2] = *particle_type_textures[0xD4 / 4];
                    }
                }
                moby_point_position(moby, 3, &point);
                for (k = 0; k < 2; k++) {
                    u8 *r;
                    rand_direction(&direction, 0.100000009f, 0.140000015f);
                    if (direction.z < 0.0f) {
                        direction.z = -direction.z;
                    }
                    r = particle_spawn_sprite(&point, &direction, 8, colour_1, (s32)rand_range_signed(2.0f, 5.0f), 0x7F, 0x7F, rand_range(0.8f, 1.25f) * 210000.0f,
                                          2100.0f, 0.00584000023f, 6);
                    if (r != 0) {
                        r[2] = *particle_type_textures[0xD4 / 4];
                    }
                    r = particle_spawn_sprite(&point, &direction, 8, colour_2, (s32)rand_range_signed(2.0f, 5.0f), 0x30, 0x30, rand_range(0.8f, 1.25f) * 210000.0f * 3.0f,
                                          4200.0f, 0.00584000023f, 0);
                    if (r != 0) {
                        r[2] = *particle_type_textures[0xD4 / 4];
                    }
                }
            }
        }
        if (moby->b[0x60] & 2) {
            moby->f[0x48 / 4] = 1.0f;
            moby_set_state(moby, 0xE, -1);
            if (moby->b[0x43] != 4) {
                moby_anim_blend(moby, 4, 0, ((rand_int(2, 6) * 5 + 2) / 6 * 5 + 2) / 6);
            }
            pvars->ptr[0x3DC / 4] = pvars->ptr[0x230 / 4];
        }
        walker_step_in_place(moby);
        break;
    }
    case 13: {
        s32 done;
        if (moby->b[0x21] == 0xFF) {
            done = 1;
        } else {
            done = moby->b[0xBC] == 0;
        }
        if (done) {
            moby_set_state(moby, 0xC, -1);
            if (moby->b[0x43] != 3) {
                moby_anim_blend(moby, 3, 0, 5);
            }
        }
        walker_step_in_place(moby);
        break;
    }
    case 14:
        if (moby->b[0x42] == 4) {
            Obj *target = (Obj *)pvars->ptr[0x3DC / 4];
            f32 a = angle_sub(fast_atan2(target->f[0x10 / 4] - moby->f[0x10 / 4], target->f[0x14 / 4] - moby->f[0x14 / 4]), moby->f[0xF8 / 4]);
            u32 colour_1;
            u32 colour_2;
            if (moby->uh[0x34 / 2] & 0x8000) {
                a = -a;
            }
            pvars->f[0x368 / 4] = a;
            if (anim_frame_reached(moby, 31.0f) != 0) {
                if (moby->b[0x21] != 0xFF) {
                    alert_group_e81e0(moby->b[0x21], 0);
                }
                moby_point_position(moby, 2, &point);
                if ((u8 *)pvars->ptr[0x3DC / 4] == hero.ptr[0x25C0 / 4]) {
                    vec_sub_ab(&direction, hero.b + 0xD0, &point);
                    if (pvars->i[0x3C0 / 4] != 0) {
                        direction.z -= 4.0f;
                    }
                } else {
                    Obj *o;
                    *(u128_t *)&target_point = ((Obj *)pvars->ptr[0x3DC / 4])->q[1];
                    o = moby_damage_record(pvars->ptr[0x3DC / 4]);
                    if (o != 0) {
                        target_point.z += o->f[0x10 / 4];
                    } else {
                        target_point.z += 0.5f;
                    }
                    vec_sub_ab(&direction, &target_point, &point);
                }
                if (direction.z > 1.13446403f) {
                    direction.z = 1.13446403f;
                }
                vec_set_length(&direction, &direction, 1.00000012f);
                if (pvars->i[0x3C0 / 4] != 0) {
                    vec_set_length(&direction, &direction, 0.3f);
                }
                muzzle_flash_spawn(moby, &point, &zero_vector, 1.0f);
                pvars->i[0x2F0 / 4] = mecha_beam_spawn(moby, &direction, &point, pvars->i[0x3C0 / 4], (f32)pvars->b[0x44]);
            }
            colour_1 = 0x202080;
            colour_2 = 0x2040DD;
            if (pvars->i[0x3C0 / 4] != 0 && level_current == 1) {
                colour_1 = 0x208020;
                colour_2 = 0x20DD40;
            }
            if (moby_anim_frame_number(moby) < 31.0f || moby->b[0x42] != 4) {
                s32 k;
                moby_point_position(moby, 2, &point);
                for (k = 0; k < 2; k++) {
                    u8 *r;
                    rand_direction(&direction, 0.100000009f, 0.140000015f);
                    if (direction.z < 0.0f) {
                        direction.z = -direction.z;
                    }
                    r = particle_spawn_sprite(&point, &direction, 8, colour_1, (s32)rand_range_signed(2.0f, 5.0f), 0x7F, 0x7F, rand_range(0.8f, 1.25f) * 210000.0f,
                                          2100.0f, 0.00584000023f, 6);
                    if (r != 0) {
                        r[2] = *particle_type_textures[0xD4 / 4];
                    }
                    r = particle_spawn_sprite(&point, &direction, 8, colour_2, (s32)rand_range_signed(2.0f, 5.0f), 0x30, 0x30, rand_range(0.8f, 1.25f) * 210000.0f * 3.0f,
                                          4200.0f, 0.00584000023f, 0);
                    if (r != 0) {
                        r[2] = *particle_type_textures[0xD4 / 4];
                    }
                }
            }
            if (anim_frame_reached(moby, 1.0f) != 0) {
                moby_point_position(moby, 3, &point);
                if ((u8 *)pvars->ptr[0x3DC / 4] == hero.ptr[0x25C0 / 4]) {
                    vec_sub_ab(&direction, hero.b + 0xD0, &point);
                    if (pvars->i[0x3C0 / 4] != 0) {
                        direction.z -= 4.0f;
                    }
                } else {
                    Obj *o;
                    *(u128_t *)&target_point = ((Obj *)pvars->ptr[0x3DC / 4])->q[1];
                    o = moby_damage_record(pvars->ptr[0x3DC / 4]);
                    if (o != 0) {
                        target_point.z += o->f[0x10 / 4];
                    } else {
                        target_point.z += 0.5f;
                    }
                    vec_sub_ab(&direction, &target_point, &point);
                }
                vec_set_length(&direction, &direction, 1.00000012f);
                if (pvars->i[0x3C0 / 4] != 0) {
                    vec_set_length(&direction, &direction, 0.3f);
                }
                muzzle_flash_spawn(moby, &point, &zero_vector, 1.0f);
                pvars->i[0x2F4 / 4] = mecha_beam_spawn(moby, &direction, &point, pvars->i[0x3C0 / 4], (f32)pvars->b[0x44]);
            }
            if (moby->b[0x42] != 4) {
                s32 k;
                moby_point_position(moby, 3, &point);
                for (k = 0; k < 2; k++) {
                    u8 *r;
                    rand_direction(&direction, 0.100000009f, 0.140000015f);
                    if (direction.z < 0.0f) {
                        direction.z = -direction.z;
                    }
                    r = particle_spawn_sprite(&point, &direction, 8, 0x202080, (s32)rand_range_signed(2.0f, 5.0f), 0x7F, 0x7F, rand_range(0.8f, 1.25f) * 210000.0f,
                                          2100.0f, 0.00584000023f, 6);
                    if (r != 0) {
                        r[2] = *particle_type_textures[0xD4 / 4];
                    }
                    r = particle_spawn_sprite(&point, &direction, 8, 0x2040DD, (s32)rand_range_signed(2.0f, 5.0f), 0x30, 0x30, rand_range(0.8f, 1.25f) * 210000.0f * 3.0f,
                                          4200.0f, 0.00584000023f, 0);
                    if (r != 0) {
                        r[2] = *particle_type_textures[0xD4 / 4];
                    }
                }
            }
            if (moby->b[0x60] & 2) {
                if (pvars->i[0x3B0 / 4] == -1 || (pvars->b[0x5F] != 0 && level_current == 9)) {
                    moby_set_state(moby, 8, -1);
                    if (moby->b[0x43] != 8) {
                        moby_anim_blend(moby, 8, 0, 8);
                    }
                } else if (vec_distance_xy(&moby->q[1], level_cuboids_l01 + (pvars->i[0x3B0 / 4] << 7) + 0x30) < 0.5f) {
                    walker_turn_towards(moby, fast_atan2(pvars->f[0x220 / 4] - moby->f[0x10 / 4], pvars->f[0x224 / 4] - moby->f[0x14 / 4]));
                    if (angle_between(moby->f[0xF8 / 4], fast_atan2(pvars->f[0x220 / 4] - moby->f[0x10 / 4], pvars->f[0x224 / 4] - moby->f[0x14 / 4])) < 0.279252678f) {
                        moby_set_state(moby, 0xC, -1);
                        if (moby->b[0x43] != 3) {
                            moby_anim_blend(moby, 3, 0, (rand_int(0x12, 0x17) * 5 + 2) / 6);
                        }
                    }
                } else {
                    moby_set_state(moby, 0xA, -1);
                    if (moby->b[0x43] != 8) {
                        moby_anim_blend(moby, 8, 0, 8);
                    }
                }
                if (pvars->i[0x3D0 / 4] != -1 && shape_group_table->recs[pvars->i[0x3D0 / 4]].n12 != 0
                    && !(pvars->b[0x5F] != 0 && level_current == 9)) {
                    if (moby->b[0x43] != 8) {
                        moby_anim_blend(moby, 8, 0, 8);
                    }
                    moby_set_state(moby, 0xB, -1);
                }
                if (moby->b[0x95] == 3) {
                    if (moby->b[0x43] != 8) {
                        moby_anim_blend(moby, 8, 0, 8);
                    }
                    moby_set_state(moby, 0xB, -1);
                }
            }
        }
        walker_step_in_place(moby);
        break;
    case 17: {
        Obj *q = (Obj *)moby->ptr[0x68 / 4];
        f32 s;
        if (moby_state_entered(moby) != 0) {
            q->f[0x1B8 / 4] = 2.0f;
            q->f[0x1BC / 4] = 2.0f;
        }
        if (q->f[0x3BC / 4] < 1.0f) {
            q->f[0x3BC / 4] += mecha_tyhrranoid_launch_grow_rate * 0.020000001f;
            if (q->f[0x3BC / 4] > 1.0f) {
                q->f[0x3BC / 4] = 1.0f;
            }
            moby->f[0x2C / 4] = ((Obj *)moby->ptr[0x24 / 4])->f[0x24 / 4] * q->f[0x3BC / 4];
        }
        if (moby->b[0x23] < 0x7F) {
            moby->b[0x23] += (s32)(mecha_tyhrranoid_launch_fade_rate * 0.020000001f * 127.0f);
            if (moby->c[0x23] < 0) {
                moby->b[0x23] = 0x7F;
            }
            if (moby->b[0x23] == 0x7F) {
                moby->uh[0x34 / 2] &= 0xF7FF;
            }
        }
        s = q->f[0x118 / 4];
        q->f[0x118 / 4] = 0.0f;
        q->f[0x120 / 4] *= (mecha_tyhrranoid_launch_drag - 1.0f) * 1.2f + 1.0f;
        vec_set_length(&q->b[0x110], &q->b[0x110], q->f[0x120 / 4]);
        q->f[0x118 / 4] = s;
        q->f[0x9C / 4] = 0.008f;
        if (mecha_tyhrranoid_launch_float_speed * 0.020000001f < s) {
            q->f[0x9C / 4] = 0.002f;
        }
        if (q->ptr[0x3B8 / 4] != 0 && ((Obj *)q->ptr[0x3B8 / 4])->ptr[0x24 / 4] != 0) {
            ((Obj *)q->ptr[0x3B8 / 4])->i[0x98 / 4] = 0;
        }
        if (walker_jump_step(moby, mecha_tyhrranoid_launch_takeoff_frame, mecha_tyhrranoid_launch_apex_frame, mecha_tyhrranoid_launch_land_frame) != 0) {
            moby_play_sound(0xC, 0, moby);
            moby->f[0x48 / 4] = 1.0f;
            walker_step_in_place(moby);
            q->f[0x1BC / 4] = 0.75f;
            q->f[0x1B8 / 4] = 0.2f;
            q->f[0x9C / 4] = 0.00392f;
            moby_set_state(moby, 2, 0);
            if (moby->b[0x43] != 0) {
                moby_anim_blend(moby, 0, 0, 0);
            }
            if (q->i[0x2F8 / 4] != -1) {
                moby_set_state(moby, 4, -1);
                if (moby->b[0x43] != 8) {
                    moby_anim_blend(moby, 8, 0, 0);
                }
            }
        } else if (mecha_tyhrranoid_launch_land_frame < moby_anim_frame_number(moby)) {
            q->f[0x1BC / 4] = 0.75f;
            q->f[0x1B8 / 4] = 0.2f;
        }
        if (q->ptr[0x3B8 / 4] != 0) {
            Obj *c = (Obj *)((Obj *)q->ptr[0x3B8 / 4])->ptr[0x24 / 4];
            if (c != 0) {
                ((Obj *)q->ptr[0x3B8 / 4])->i[0x98 / 4] = c->i[0x10 / 4];
            }
        }
        break;
    }
    case 18:
        break;
    }
    mecha_tyhrranoid_upkeep(moby);
}
/* localdecomp:end func_L01_003A0778 */
