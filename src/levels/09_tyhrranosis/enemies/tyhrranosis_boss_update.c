#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_09.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"
#include "structs/tyhrranosis_path.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L09_003B8580 */
#include "vu0.h"


typedef struct Vec_T {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec_T;

typedef union PathEnt_T {
    s32 n;
    Vec_T v;
} PathEnt_T;

typedef struct I2_T {
    s32 a;
    s32 b;
} I2_T;

typedef union VI_T {
    Vec_T v;
    I2_T i;
} VI_T;

typedef struct Moby_T Moby_T;
typedef struct Pv_T Pv_T;

typedef struct Cls_T {
    u8 pad0[0x10];
    s32 i010;
    u8 pad14[0x44 - 0x14];
    u16 H044;
} Cls_T;

struct Moby_T {
    u8 pad0[8];
    f32 f008;
    u8 padC[4];
    Vec_T pos;
    u8 state;
    u8 pad21[2];
    u8 b023;
    Cls_T *cls;
    u8 pad28[0x34 - 0x28];
    u16 H034;
    u8 pad36[0x42 - 0x36];
    u8 b042;
    u8 anim_sequence;
    u8 pad44[0x48 - 0x44];
    f32 anim_speed;
    u8 pad4C[0x60 - 0x4C];
    u8 anim_flags;
    u8 pad61[0x68 - 0x61];
    Pv_T *pv;
    u8 pad6C[0x94 - 0x6C];
    u8 previous_state;
    u8 substate;
    u8 pad96[2];
    s32 i098;
    u8 pad9C[0xBC - 0x9C];
    u8 phase;
    u8 padBD;
    u8 bBE;
    u8 padBF;
    u8 padC0[0xD0 - 0xC0];
    Vec_T vD0;
    u8 padE0[0x10];
    Vec_T rotation;
};

struct Pv_T {
    u8 pad0[0x30 - 0x0];
    /* 0x030 */ f32 health;
    u8 pad34[0xD0 - 0x34];
    u8 x0D0[1];
    u8 padD1[0x12C - 0xD1];
    /* 0x12C */ f32 f12C;
    u8 pad130[0x1B4 - 0x130];
    /* 0x1B4 */ f32 f1B4;
    u8 pad1B8[0x1C4 - 0x1B8];
    /* 0x1C4 */ f32 arrive_radius;
    /* 0x1C8 */ s32 walker_flags;
    u8 pad1CC[0x254 - 0x1CC];
    /* 0x254 */ PathEnt_T * path;
    /* 0x258 */ s16 h258;
    /* 0x25A */ s16 h25A;
    /* 0x25C */ f32 f25C;
    u8 pad260[0xBE8 - 0x260];
    /* 0xBE8 */ f32 fBE8;
    u8 padBEC[0xC30 - 0xBEC];
    /* 0xC30 */ f32 body_offset;
    u8 padC34[0xC50 - 0xC34];
    u8 xC50[1];
    u8 padC51[0xC80 - 0xC51];
    u8 xC80[1];
    u8 padC81[0xC98 - 0xC81];
    /* 0xC98 */ s32 iC98;
    u8 xC9C[1];
    u8 padC9D[0xCC8 - 0xC9D];
    /* 0xCC8 */ f32 wander_x;
    /* 0xCCC */ f32 wander_y;
    /* 0xCD0 */ s32 weapon_index;
    /* 0xCD4 */ s32 iCD4;
    u8 xCD8[1];
    u8 padCD9[0xCDC - 0xCD9];
    /* 0xCDC */ f32 aim_angle;
    /* 0xCE0 */ s32 iCE0;
    /* 0xCE4 */ s32 iCE4;
    /* 0xCE8 */ s32 iCE8;
    /* 0xCEC */ s32 iCEC;
    /* 0xCF0 */ s32 iCF0;
    /* 0xCF4 */ s32 iCF4;
    /* 0xCF8 */ s32 iCF8;
    /* 0xCFC */ s32 iCFC;
    /* 0xD00 */ s32 iD00;
    /* 0xD04 */ s32 iD04;
    /* 0xD08 */ s32 iD08;
    /* 0xD0C */ s32 iD0C;
    /* 0xD10 */ s32 iD10;
    /* 0xD14 */ s32 iD14;
    /* 0xD18 */ s32 iD18;
    /* 0xD1C */ s32 iD1C;
    /* 0xD20 */ s32 iD20;
    u8 padD24[0xD28 - 0xD24];
    /* 0xD28 */ s32 item_machine_group;
    /* 0xD2C */ s8 weapon_attached;
    /* 0xD2D */ u8 shots_fired;
    /* 0xD2E */ u8 sweeps_done;
    /* 0xD2F */ s8 sweep_direction;
    /* 0xD30 */ s16 attack_timer;
    u8 padD32[0xD34 - 0xD32];
    /* 0xD34 */ s16 hD34;
    /* 0xD36 */ s16 cooldown;
    /* 0xD38 */ s16 hD38;
    u8 padD3A[0xD3C - 0xD3A];
    /* 0xD3C */ f32 fD3C;
    /* 0xD40 */ u8 retreating;
    /* 0xD41 */ u8 aim_state;
    /* 0xD42 */ u8 ai_flags;
    u8 padD43[0xD4C - 0xD43];
    /* 0xD4C */ f32 health_threshold;
    /* 0xD50 */ s32 iD50;
    /* 0xD54 */ s32 iD54;
    u8 padD58[0xD5A - 0xD58];
    /* 0xD5A */ s16 sound_slot;
    u8 padD5C[0xD60 - 0xD5C];
    /* 0xD60 */ Vec_T vD60;
};

typedef struct Hero_T {
    u8 pad0[0x80];
    f32 f080;
    f32 f084;
    u8 pad88[0x238 - 0x88];
    s32 i238;
    u8 pad23C[0x25C4 - 0x23C];
    s32 i25C4;
    u8 pad25C8[0x2850 - 0x25C8];
    s32 i2850;
} Hero_T;

typedef struct Rec80_T {
    u8 pad0[0x30];
    Vec_T v30;
    u8 pad40[0x30];
    Vec_T v70;
} Rec80_T;

typedef struct Ctl_T {
    u8 pad0[0x144];
    Moby_T *m144;
    s32 i148;
} Ctl_T;

typedef struct Snd_T {
    u8 pad0[0x1034];
    u32 i1034;
    u8 pad1038[0x1040 - 0x1038];
    u32 i1040;
    u8 pad1044[0x104C - 0x1044];
    u32 i104C;
    u8 pad1050[0x12480 - 0x1050];
    u16 H12480;
    u8 pad12482[0x1248C - 0x12482];
    u16 H1248C;
    u8 pad1248E[0x12498 - 0x1248E];
    u16 H12498;
} Snd_T;

typedef struct Ptr_T {
    u8 pad0[0xAA];
    s16 hAA;
} Ptr_T;

extern u8 hero[];
extern u8 hero_position[];
extern Snd_T help_slots;
extern s32 player_bolts[];
extern u8 story_flags[];
extern s32 D_00142C38[];
extern Ptr_T *D_001A73E8[];
extern s32 no_look_timer[];
extern s32 level_current;
extern u8 *moby_array;
extern s32 moby_group_last_index;
extern Rec80_T *cuboids;
extern u8 camera_transform_tyhrranosis[];
__asm__(".extern D_L09_001E2B80, 16");
extern u16 *moby_groups[];
extern s32 *map_path_table[];
__asm__(".extern D_L09_0021E640, 16");
extern u8 boss_path_links_five[];
extern u8 boss_path_links_ten[];
extern Vec_T zero_vector __attribute__((section(".sdata")));
extern s32 boss_attack_state_choices[];
extern s32 boss_attack_repeat_counts[];
extern Vec_T boss_arena_center_early __attribute__((section(".sdata")));
__asm__(".extern D_L09_001DE6A0, 8");
extern Vec_T boss_arena_center_late __attribute__((section(".sdata")));
__asm__(".extern D_L09_001DE6B0, 8");
extern Vec_T boss_hero_goal_position __attribute__((section(".sdata")));
__asm__(".extern D_L09_001DE6D0, 8");
extern f32 boss_walk_second_footfall_frame;
__asm__(".extern D_L09_001DE6E0, 4");
extern f32 boss_walk_first_footfall_frame;
__asm__(".extern D_L09_001DE6E4, 4");
extern f32 boss_run_second_footfall_frame;
__asm__(".extern D_L09_001DE6E8, 4");
extern f32 boss_run_first_footfall_frame;
__asm__(".extern D_L09_001DE6EC, 4");

extern s32 point_in_cuboid(void *, s32, s32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern s32 timer_tick_short(void *);
extern f32 vec3_dot(void *, void *);
extern f32 vec_distance_xy(void *, void *);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
extern void objectives_refresh_all(void);
extern void sound_stop(s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void moby_remove(void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void matrix_from_angles_xyz(void *, void *);
extern void math_lerp_vec4(void *, void *, void *, f32);
extern void moby_update_bounds(void *);
extern void camera_scripted_set(s32, void *, void *, s32, s32, s32);
extern void camera_flythrough_start(s32);
extern s32 camera_flythrough_finished(s32);
extern void help_show(s32, s32);
extern f32 moby_anim_frame_number(void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_set_substate(void *, s32);
extern void moby_set_phase(u8 *, u8);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern s32 anim_frame_reached(void *, f32);
extern s32 enemy_knockback_update(void *, void *);
extern s32 moby_state_entered(void *);
extern s32 moby_substate_entered(void *);
extern s32 moby_phase_entered(void *);
extern s32 point_in_shape_group(void *, s32);
extern s32 walker_step_facing_point(void *, void *);
extern void walker_step_in_place(void *);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern s32 walker_follow_path(void *, void *);
extern void walker_set_path(void *, void *, s32, s32);
extern void class_sounds_stop(s32, void *);
extern void moby_sounds_stop(void *, s32);
extern void hero_teleport(void *, void *, s32, s32);
extern void hero_move_to(void *, s32, f32);
extern void hero_state_stop_or_run(void);
extern void item_machine_init(void *);
extern void item_machine_request_item(u8 *a0, s32 a1);
extern void camera_flythrough_reset(s32);
extern s32 camera_flythrough_ending(s32);
extern s32 boss_common_update(u8 *);
extern void boss_defeat(u8 *);
extern void boss_plan_route(u8 *, s32, s32, s32, s32);
extern s32 boss_at_health_threshold(void *);
extern void boss_redirect_walker(void *, void *, s32, void *);
extern void boss_stomp_damage(void *);
extern void boss_front_damage(void *);
extern void boss_front_damage_push(void *);
extern s32 boss_enter_aim_pose(void *, void *);
extern s32 boss_leave_aim_pose(void *);
extern void boss_fire_homing_shot(void *, s32, s32, s32, s32);
extern void boss_fire_bolts(void *, s32, s32);
extern s32 boss_start_chase(void *, void *, s32, void *);
extern void boss_start_retreat(void *, void *, s32, void *, s32);
extern s32 boss_advance_stage(void *);
extern s32 boss_movement_states(void *, void *, s32, void *, s32);
extern void boss_attack_states(void *, void *, s32, void *, void *, void *, s32);
extern void boss_sweep_aim(void *);
extern void boss_chase_camera_update(void *);
extern void boss_set_chase_speed(void *);
extern s32 boss_is_hero_close_ahead(void *);
extern void boss_landing_dust(void *);
extern void boss_footstep_dust(void *, s32, f32, f32);
extern s32 tyhrranosis_boss_linked_moby_trigger(void *, s32);
extern s32 tyhrranosis_boss_linked_moby_finish(void *);
extern void tyhrranosis_boss_group_activate(void *);
extern void camera_set_class_data_byte_tyhrranosis(s32, s32);

/* Per-frame update of a large armed enemy, probably the level's boss. The sub-state picks the
   stage of the fight (which starts its attacks), the state runs movement, cutscenes and jumps,
   and the phase runs the current attack with the linked weapon moby. */
void tyhrranosis_boss_update(Moby_T *boss) {
    VI_T scratch;
    VI_T b;
    VI_T c;
    VI_T d;
    VI_T e;
    VI_T f;
    VI_T g;
    Pv_T *pvars;
    Moby_T *weapon;

    if (boss_common_update((u8 *)boss)) {
        return;
    }
    pvars = boss->pv;
    weapon = &((Moby_T *)moby_array)[pvars->weapon_index];
    switch (boss->substate) {
    case 0:
        if (moby_substate_entered(boss)) {
            {
                u16 *lp;
                Moby_T *m;

                lp = moby_groups[pvars->item_machine_group];
                while ((pvars->item_machine_group & 0xFF) != 0xFF && moby_group_last_index >= pvars->item_machine_group && lp != 0 &&
                       ((s16)lp[-1] >= 0 || lp == moby_groups[pvars->item_machine_group])) {
                    m = &((Moby_T *)moby_array)[*lp & 0x7FFF];
                    if (m == 0) {
                        break;
                    }
                    item_machine_request_item((u8 *)m, 0);
                    lp++;
                }
            }
            pvars->f12C = 1.5f;
            boss->pos.z = 340.0f;
            tyhrranosis_boss_linked_moby_trigger(&((Moby_T *)moby_array)[pvars->iCF0], 1);
            tyhrranosis_boss_linked_moby_trigger(&((Moby_T *)moby_array)[pvars->iCE8], 1);
            boss->H034 |= 0x41;
            {
                u16 *lp;
                Moby_T *m;

                lp = moby_groups[pvars->iD20];
                while ((pvars->iD20 & 0xFF) != 0xFF && moby_group_last_index >= pvars->iD20 && lp != 0 &&
                       ((s16)lp[-1] >= 0 || lp == moby_groups[pvars->iD20])) {
                    m = &((Moby_T *)moby_array)[*lp & 0x7FFF];
                    if (m == 0) {
                        break;
                    }
                    m->i098 = 0;
                    lp++;
                    m->H034 = (m->H034 | 0x41) & 0xEFFF;
                    moby_sounds_stop(m, 1);
                    m->H034 |= 2;
                }
            }
            ((Hero_T *)hero)->i2850 = player_bolts[2];
            moby_set_state(boss, 2, -1);
            moby_set_phase((u8 *)boss, 0);
        }
        break;
    case 1: {
        s32 attack_phase = 3;
        s32 attack_repeats = 4;

        if (moby_substate_entered(boss)) {
            pvars->ai_flags &= 0xFE;
            pvars->health_threshold = 0.85f;
            moby_set_state(boss, 0xD, -1);
            moby_set_phase((u8 *)boss, 1);
        } else if (boss->state == 0xD && (pvars->ai_flags & 2)) {
            if (boss_start_chase(boss, pvars->xC80, 5, boss_path_links_five)) {
                moby_set_state(boss, 0xE, -1);
                moby_set_phase((u8 *)boss, 1);
            }
        } else if (boss->state == 0xC && (pvars->ai_flags & 2)) {
            boss_start_retreat(boss, pvars->xC80, 5, boss_path_links_five, 1);
            moby_set_state(boss, 0x10, -1);
            moby_set_phase((u8 *)boss, 1);
        } else if (!boss_advance_stage(boss) && !boss_movement_states(boss, pvars->xC80, 5, boss_path_links_five, 6)) {
            boss_attack_states(boss, pvars->xC80, 5, boss_path_links_five, &attack_phase, &attack_repeats, 1);
        }
        if (timer_tick_short(&pvars->attack_timer) ||
            (D_001A73E8[0] != 0 && (D_001A73E8[0]->hAA == 0x19DF || D_001A73E8[0]->hAA == 0x1B33)) ||
            boss_at_health_threshold(boss)) {
            pvars->ai_flags |= 1;
        }
        if (boss_at_health_threshold(boss)) {
            moby_set_substate(boss, 2);
            pvars->health_threshold = 0.65f;
        }
        break;
    }
    case 2: {
        s32 attack_phase = 3;
        s32 attack_repeats = 4;

        if (moby_substate_entered(boss)) {
            pvars->ai_flags &= 0xFE;
        } else if (boss->state == 0xD && (pvars->ai_flags & 2)) {
            if (boss_start_chase(boss, pvars->xC80, 5, boss_path_links_five)) {
                moby_set_state(boss, 0xF, -1);
                moby_set_phase((u8 *)boss, 1);
            }
        } else if (boss->state == 0xC && (pvars->ai_flags & 2)) {
            boss_start_retreat(boss, pvars->xC80, 5, boss_path_links_five, 1);
            moby_set_state(boss, 0x10, -1);
            moby_set_phase((u8 *)boss, 1);
        } else if (!boss_advance_stage(boss) && !boss_movement_states(boss, pvars->xC80, 5, boss_path_links_five, 5)) {
            boss_attack_states(boss, pvars->xC80, 5, boss_path_links_five, &attack_phase, &attack_repeats, 1);
        }
        if (boss->phase != 5 &&
            (timer_tick_short(&pvars->attack_timer) ||
             (D_001A73E8[0] != 0 && (D_001A73E8[0]->hAA == 0x19DF || D_001A73E8[0]->hAA == 0x1B33)) ||
             boss_at_health_threshold(boss))) {
            pvars->ai_flags |= 1;
        }
        if (boss_at_health_threshold(boss)) {
            moby_set_substate(boss, 3);
            pvars->health_threshold = 0.5f;
        }
        break;
    }
    case 3: {
        s32 attack_phase = 3;
        s32 attack_repeats = 4;

        if (moby_substate_entered(boss)) {
            pvars->ai_flags &= 0xFE;
        } else if (boss->state == 0xD && (pvars->ai_flags & 2)) {
            if (boss_start_chase(boss, pvars->xC80, 5, boss_path_links_five)) {
                moby_set_state(boss, 0xF, -1);
                moby_set_phase((u8 *)boss, 1);
            }
        } else if (boss->state == 0xC && (pvars->ai_flags & 2)) {
            boss_start_retreat(boss, pvars->xC80, 5, boss_path_links_five, 1);
            moby_set_state(boss, 0x10, -1);
            moby_set_phase((u8 *)boss, 1);
        } else if (!boss_advance_stage(boss) && !boss_movement_states(boss, pvars->xC80, 5, boss_path_links_five, 4)) {
            boss_attack_states(boss, pvars->xC80, 5, boss_path_links_five, &attack_phase, &attack_repeats, 1);
        }
        if (boss->phase != 5 &&
            (timer_tick_short(&pvars->attack_timer) ||
             (D_001A73E8[0] != 0 && (D_001A73E8[0]->hAA == 0x19DF || D_001A73E8[0]->hAA == 0x1B33)) ||
             boss_at_health_threshold(boss))) {
            pvars->ai_flags |= 1;
        }
        if (boss_at_health_threshold(boss) && ((Hero_T *)hero)->i2850 > 0 && ((Hero_T *)hero)->i25C4 != 0x6A && ((Hero_T *)hero)->i25C4 != 0x7D) {
            moby_set_state(boss, 1, 4);
            moby_set_phase((u8 *)boss, 0);
        }
        break;
    }
    case 4:
        if (moby_substate_entered(boss)) {
            if (pvars->sound_slot != -1) {
                sound_stop(pvars->sound_slot);
                pvars->sound_slot = -1;
            }
            moby_set_state(boss, 5, -1);
            moby_set_phase((u8 *)boss, 1);
        } else if (boss->state == 5 && camera_flythrough_finished(pvars->iD00)) {
            pvars->ai_flags &= 0xFE;
            moby_set_state(boss, 6, -1);
            moby_set_phase((u8 *)boss, 1);
        } else if (boss->state == 6 && boss->phase == 0xB && camera_flythrough_finished(pvars->iD04)) {
            pvars->ai_flags &= 0xFE;
            moby_set_state(boss, 7, -1);
            moby_set_phase((u8 *)boss, 1);
        } else if (boss->state == 7 && camera_flythrough_finished(pvars->iD08)) {
            hero_state_stop_or_run();
            pvars->ai_flags &= 0xFE;
            moby_set_state(boss, 0x14, -1);
            moby_set_phase((u8 *)boss, 1);
        } else if (boss->state == 0x14 && ((pvars->ai_flags & 2) || point_in_cuboid(hero_position, pvars->iD14, 0))) {
            class_sounds_stop(8, boss);
            moby_set_state(boss, 8, -1);
            moby_set_phase((u8 *)boss, 1);
        } else if (boss->state == 8 && camera_flythrough_finished(pvars->iD18)) {
            Rec80_T *r;

            {
                u16 *lp;
                Moby_T *m;

                lp = moby_groups[pvars->iD50];
                while ((pvars->iD50 & 0xFF) != 0xFF && moby_group_last_index >= pvars->iD50 && lp != 0 &&
                       ((s16)lp[-1] >= 0 || lp == moby_groups[pvars->iD50])) {
                    m = &((Moby_T *)moby_array)[*lp & 0x7FFF];
                    if (m == 0) {
                        break;
                    }
                    m->i098 = 0;
                    lp++;
                    m->H034 = (m->H034 | 0x41) & 0xEFFF;
                    moby_sounds_stop(m, 1);
                    m->i098 = 0;
                    m->H034 |= 2;
                }
            }
            r = (Rec80_T *)((u8 *)cuboids + (pvars->iD1C << 7));
            hero_state_stop_or_run();
            hero_teleport(&r->v30, &r->v70, 0, 0);
            pvars->body_offset = 0.0f;
            matrix_from_angles_xyz(pvars->xC50, &zero_vector);
            moby_set_state(boss, 1, 5);
            moby_set_phase((u8 *)boss, 0);
            pvars->health_threshold = 0.35f;
        }
        break;
    case 5: {
        scratch.i = *(I2_T *)boss_attack_state_choices;
        b.i = *(I2_T *)boss_attack_repeat_counts;

        if (moby_substate_entered(boss)) {
            pvars->ai_flags &= 0xFE;
            moby_set_state(boss, 0xD, -1);
            moby_set_phase((u8 *)boss, 1);
        } else if (boss->state == 0xD && (pvars->ai_flags & 2)) {
            if (boss_start_chase(boss, pvars->xC9C, 10, boss_path_links_ten)) {
                moby_set_state(boss, 0xF, -1);
                moby_set_phase((u8 *)boss, 1);
            }
        } else if (boss->state == 0xC && (pvars->ai_flags & 2)) {
            boss_start_retreat(boss, pvars->xC9C, 10, boss_path_links_ten, 1);
            moby_set_state(boss, 0x10, -1);
            moby_set_phase((u8 *)boss, 1);
        } else if (!boss_advance_stage(boss) && !boss_movement_states(boss, pvars->xC9C, 10, boss_path_links_ten, 3)) {
            boss_attack_states(boss, pvars->xC9C, 10, boss_path_links_ten, &scratch.i, &b.i, 2);
        }
        if (boss->phase != 6 &&
            (timer_tick_short(&pvars->attack_timer) ||
             (D_001A73E8[0] != 0 &&
              (D_001A73E8[0]->hAA == 0x19DF || D_001A73E8[0]->hAA == 0x1B33 || D_001A73E8[0]->hAA == 0x1C0C)) ||
             boss_at_health_threshold(boss))) {
            pvars->ai_flags |= 1;
        }
        if (boss_at_health_threshold(boss)) {
            moby_set_substate(boss, 6);
            pvars->health_threshold = 0.15f;
        }
        break;
    }
    case 6: {
        scratch.i = *(I2_T *)boss_attack_state_choices;
        c.i = *(I2_T *)boss_attack_repeat_counts;

        if (moby_substate_entered(boss)) {
            pvars->ai_flags &= 0xFE;
        } else if (boss->state == 0xD && (pvars->ai_flags & 2)) {
            if (boss_start_chase(boss, pvars->xC9C, 10, boss_path_links_ten)) {
                moby_set_state(boss, 0xF, -1);
                moby_set_phase((u8 *)boss, 1);
            }
        } else if (boss->state == 0xC && (pvars->ai_flags & 2)) {
            boss_start_retreat(boss, pvars->xC9C, 10, boss_path_links_ten, 1);
            moby_set_state(boss, 0x10, -1);
            moby_set_phase((u8 *)boss, 1);
        } else if (!boss_advance_stage(boss) && !boss_movement_states(boss, pvars->xC9C, 10, boss_path_links_ten, 2)) {
            boss_attack_states(boss, pvars->xC9C, 10, boss_path_links_ten, &scratch.i, &c.i, 2);
        }
        if (boss->phase != 6 &&
            (timer_tick_short(&pvars->attack_timer) ||
             (D_001A73E8[0] != 0 &&
              (D_001A73E8[0]->hAA == 0x19DF || D_001A73E8[0]->hAA == 0x1B33 || D_001A73E8[0]->hAA == 0x1C0C)) ||
             boss_at_health_threshold(boss))) {
            pvars->ai_flags |= 1;
        }
        if (boss_at_health_threshold(boss)) {
            moby_set_substate(boss, 7);
            pvars->health_threshold = 0.0f;
        }
        break;
    }
    case 7: {
        scratch.i = *(I2_T *)boss_attack_state_choices;
        d.i = *(I2_T *)boss_attack_repeat_counts;

        if (moby_substate_entered(boss)) {
            pvars->ai_flags &= 0xFE;
        } else if (boss->state == 0xD && (pvars->ai_flags & 2)) {
            boss_plan_route((u8 *)boss, (s32)pvars->xC9C, 10, (s32)boss_path_links_ten, 0);
            pvars->hD38 = rand_int(5, 10) * 50.0f;
            pvars->attack_timer = rand_int(15, 25) * 50.0f;
            pvars->hD34 = 0;
            pvars->retreating = 0;
            if (((Ctl_T *)camera_transform_tyhrranosis)->m144 == weapon) {
                ((Ctl_T *)camera_transform_tyhrranosis)->m144 = 0;
            }
            if (((Ctl_T *)camera_transform_tyhrranosis)->m144 == 0) {
                ((Ctl_T *)camera_transform_tyhrranosis)->m144 = boss;
                ((Ctl_T *)camera_transform_tyhrranosis)->i148 = 0;
            }
            moby_set_state(boss, 0xE, -1);
            moby_set_phase((u8 *)boss, 1);
        } else if (boss->state == 0xC && (pvars->ai_flags & 2)) {
            boss_start_retreat(boss, pvars->xC9C, 10, boss_path_links_ten, 1);
            moby_set_state(boss, 0x10, -1);
            moby_set_phase((u8 *)boss, 1);
        } else if (!boss_movement_states(boss, pvars->xC9C, 10, boss_path_links_ten, 1)) {
            boss_attack_states(boss, pvars->xC9C, 10, boss_path_links_ten, &scratch.i, &d.i, 2);
        }
        if (boss->phase != 6 &&
            (timer_tick_short(&pvars->attack_timer) ||
             (D_001A73E8[0] != 0 &&
              (D_001A73E8[0]->hAA == 0x19DF || D_001A73E8[0]->hAA == 0x1B33 || D_001A73E8[0]->hAA == 0x1C0C)) ||
             boss_at_health_threshold(boss))) {
            pvars->ai_flags |= 1;
        }
        break;
    }
    case 9:
        if (moby_substate_entered(boss)) {
            if (pvars->retreating == 0) {
                moby_anim_blend(boss, 4, 0, 4);
            } else {
                moby_anim_blend(boss, 5, 0, 4);
            }
            moby_anim_blend(weapon, 0, 0, 4);
        }
        boss->phase = 0;
        boss->state = 1;
        if (D_00142C38[0] & 0x01000000) {
            tyhrranosis_boss_group_activate(&((Moby_T *)moby_array)[pvars->iCE0]);
            tyhrranosis_boss_group_activate(&((Moby_T *)moby_array)[pvars->iCE4]);
            tyhrranosis_boss_linked_moby_finish(&((Moby_T *)moby_array)[pvars->iCE0]);
            {
                u16 *lp;
                Moby_T *m;

                lp = moby_groups[pvars->item_machine_group];
                while ((pvars->item_machine_group & 0xFF) != 0xFF && moby_group_last_index >= pvars->item_machine_group && lp != 0 &&
                       ((s16)lp[-1] >= 0 || lp == moby_groups[pvars->item_machine_group])) {
                    m = &((Moby_T *)moby_array)[*lp & 0x7FFF];
                    if (m == 0) {
                        break;
                    }
                    lp++;
                    item_machine_init(m);
                    m->i098 = 0;
                    m->H034 = (m->H034 | 0x41) & 0xEFFF;
                    moby_sounds_stop(m, 1);
                }
            }
            moby_remove(boss);
            return;
        }
        break;
    }

    pvars->ai_flags &= 0xF9;
    switch (boss->state) {
    case 2:
        if (pvars->iCD4 != -1 && point_in_shape_group(hero_position, pvars->iCD4)) {
            s32 i;

            if (story_flags[0x3C] & 1) {
                camera_flythrough_start(pvars->iCF4);
                moby_set_state(boss, 3, -1);
            } else {
                camera_flythrough_reset(pvars->iCF8);
                camera_flythrough_start(pvars->iCF8);
                moby_set_state(boss, 4, -1);
            }
            for (i = 0; i < 7; i++) {
                if ((u32)i < 8 && ((story_flags[0x3C] >> i) & 1)) {
                    story_flags[0x3C] &= ~(1 << i);
                    objectives_refresh_all();
                    if ((u32)(i + 1) < 8) {
                        story_flags[0x3C] |= 1 << (i + 1);
                    }
                    objectives_refresh_all();
                    break;
                }
            }
        }
        break;
    case 3:
        if (((boss->bBE ^ 1) & 1) && camera_flythrough_ending(pvars->iCF4)) {
            Rec80_T *r = (Rec80_T *)((u8 *)cuboids + (pvars->iCFC << 7));

            hero_teleport(&r->v30, &r->v70, 0x74, 0);
            moby_play_sound(8, 4, boss);
            moby_state_entered(boss);
        } else if (camera_flythrough_finished(pvars->iCF4)) {
            tyhrranosis_boss_linked_moby_finish(&((Moby_T *)moby_array)[pvars->iCF0]);
            tyhrranosis_boss_linked_moby_finish(&((Moby_T *)moby_array)[pvars->iCE8]);
            boss->H034 &= 0xFFBE;
            class_sounds_stop(8, boss);
            if (((Ctl_T *)camera_transform_tyhrranosis)->m144 == 0) {
                ((Ctl_T *)camera_transform_tyhrranosis)->m144 = boss;
                ((Ctl_T *)camera_transform_tyhrranosis)->i148 = 0;
            }
            moby_set_state(boss, 1, 1);
            moby_set_phase((u8 *)boss, 0);
        }
        break;
    case 4:
        if (camera_flythrough_ending(pvars->iCF8)) {
            Rec80_T *r;

            tyhrranosis_boss_linked_moby_finish(&((Moby_T *)moby_array)[pvars->iCF0]);
            tyhrranosis_boss_linked_moby_finish(&((Moby_T *)moby_array)[pvars->iCE8]);
            boss->H034 &= 0xFFBE;
            if (((Ctl_T *)camera_transform_tyhrranosis)->m144 == 0) {
                ((Ctl_T *)camera_transform_tyhrranosis)->m144 = boss;
                ((Ctl_T *)camera_transform_tyhrranosis)->i148 = 0;
            }
            r = (Rec80_T *)((u8 *)cuboids + (pvars->iCFC << 7));
            hero_teleport(&r->v30, &r->v70, 0x74, 0);
            moby_set_state(boss, 1, 1);
            moby_set_phase((u8 *)boss, 0);
        }
        break;
    case 5:
        if (moby_state_entered(boss)) {
            pvars->ai_flags &= 0xFE;
            camera_flythrough_reset(pvars->iD00);
            camera_flythrough_start(pvars->iD00);
            pvars->cooldown = 0x32;
            pvars->health_threshold = 0.5f;
        } else if (timer_tick_short(&pvars->cooldown)) {
            tyhrranosis_boss_linked_moby_trigger(&((Moby_T *)moby_array)[pvars->iCE8], 0);
            tyhrranosis_boss_linked_moby_trigger(&((Moby_T *)moby_array)[pvars->iCEC], 0);
        } else if (((pvars->ai_flags ^ 1) & 1) && camera_flythrough_ending(pvars->iD00)) {
            Rec80_T *r;

            moby_sounds_stop(boss, 1);
            r = (Rec80_T *)((u8 *)cuboids + (pvars->iD0C << 7));
            hero_teleport(&r->v30, &r->v70, 0x74, 0);
            r = (Rec80_T *)((u8 *)cuboids + (pvars->iD10 << 7));
            boss->pos = r->v30;
            boss->rotation = r->v70;
            moby_anim_blend(boss, 8, 0, 0);
            pvars->aim_state = 0;
            pvars->body_offset = 0.0f;
            pvars->retreating = 1;
            matrix_from_angles_xyz(pvars->xC50, &zero_vector);
            {
                u16 *lp;
                Moby_T *m;

                lp = moby_groups[pvars->iD20];
                while ((pvars->iD20 & 0xFF) != 0xFF && moby_group_last_index >= pvars->iD20 && lp != 0 &&
                       ((s16)lp[-1] >= 0 || lp == moby_groups[pvars->iD20])) {
                    m = &((Moby_T *)moby_array)[*lp & 0x7FFF];
                    lp++;
                    if (m == 0) {
                        break;
                    }
                    m->H034 &= 0xFFBE;
                    m->H034 |= m->cls->H044 & 0x1000;
                    m->i098 = m->cls->i010;
                    m->H034 &= 0xFFFD;
                }
            }
            pvars->ai_flags |= 1;
        }
        break;
    case 6:
        if (moby_state_entered(boss)) {
            moby_anim_blend(boss, 8, 0, 0);
        } else if (boss->phase == 1) {
            pvars->fBE8 = 1.5707964f;
            if (timer_tick_short(&pvars->cooldown)) {
                pvars->cooldown = 0x96;
                moby_set_phase((u8 *)boss, 0xB);
            }
        }
        break;
    case 7:
        if (moby_state_entered(boss)) {
            weapon->rotation.z = 0.0f;
            hero_move_to(&boss_hero_goal_position, 0, -3.1400917f);
            pvars->body_offset = 0.0f;
            matrix_from_angles_xyz(pvars->xC50, &zero_vector);
            pvars->hD34 = 0x166;
            pvars->cooldown = 0x11;
            pvars->attack_timer = 0x34;
            pvars->ai_flags |= 1;
        }
        boss_fire_homing_shot(boss, 0, 0, 0, 1);
        no_look_timer[0] = 3;
        break;
    case 8:
        if (moby_state_entered(boss)) {
            pvars->ai_flags &= 0xFE;
            camera_flythrough_reset(pvars->iD18);
            camera_flythrough_start(pvars->iD18);
        } else if (((pvars->ai_flags ^ 1) & 1) && camera_flythrough_ending(pvars->iD18)) {
            Rec80_T *r;
            PathEnt_T *pa;

            weapon->rotation.z = 0.0f;
            tyhrranosis_boss_linked_moby_finish(&((Moby_T *)moby_array)[pvars->iCEC]);
            r = (Rec80_T *)((u8 *)cuboids + (pvars->iD14 << 7));
            hero_teleport(&r->v30, &r->v70, 0, 0);
            r = (Rec80_T *)((u8 *)cuboids + (pvars->iD1C << 7));
            hero_move_to(&r->v30, 0, r->v70.z);
            pa = (PathEnt_T *)map_path_table[pvars->iC98];
            boss->pos = pa[pa[0].n].v;
            boss->rotation.z = 4.712389f;
            pvars->hD34 = 0x25;
            boss->H034 &= 0xFFBE;
            pvars->weapon_attached = 1;
            pvars->aim_angle = 0.0f;
            {
                u16 *lp;
                Moby_T *m;

                lp = moby_groups[pvars->iD20];
                while ((pvars->iD20 & 0xFF) != 0xFF && moby_group_last_index >= pvars->iD20 && lp != 0 &&
                       ((s16)lp[-1] >= 0 || lp == moby_groups[pvars->iD20])) {
                    m = &((Moby_T *)moby_array)[*lp & 0x7FFF];
                    if (m == 0) {
                        break;
                    }
                    m->i098 = 0;
                    lp++;
                    m->H034 = (m->H034 | 0x41) & 0xEFFF;
                    moby_sounds_stop(m, 1);
                    m->H034 |= 2;
                }
            }
            pvars->path = 0;
            moby_anim_blend(boss, 8, 0, 0);
            pvars->body_offset = 0.0f;
            matrix_from_angles_xyz(pvars->xC50, &zero_vector);
            pvars->ai_flags |= 1;
        } else if ((pvars->ai_flags & 1) && boss->phase == 1) {

            pvars->fBE8 = 0.43633232f;
            scratch.v = zero_vector;
            scratch.v.y = -0.017453292f;
            scratch.v.x = pvars->aim_angle;
            {
                f32 t = angle_sub(boss->rotation.z, 1.701696f);

                angle_approach(&scratch.v, angle_sub(fast_atan2(((Hero_T *)hero)->f080 - weapon->pos.x, ((Hero_T *)hero)->f084 - weapon->pos.y), t),
                              pvars->xCD8, 0.0050265486f, 0.0050265486f, 0.50265485f, 0);
            }
            pvars->aim_angle = scratch.v.x;
            matrix_from_angles_xyz(pvars->xC50, &scratch.v);
            ((Hero_T *)hero)->i238 = 3;
            if (timer_tick_short(&pvars->hD34)) {
                moby_set_phase((u8 *)boss, 0xC);
            }
        }
        break;
    case 9:
        if (moby_state_entered(boss) || (boss->anim_flags & 2)) {
            moby_anim_blend(boss, 0, 0, 8);
            boss->anim_speed = 1.0f;
            if (boss->anim_flags & 2) {
                pvars->ai_flags |= 2;
            }
        }
        break;
    case 10:
        if (moby_state_entered(boss) || (boss->anim_flags & 2)) {
            moby_anim_blend(boss, 8, 0, 8);
            boss->anim_speed = 0.5f;
            if (boss->anim_flags & 2) {
                pvars->ai_flags |= 2;
            }
        }
        break;
    case 11:
        if (moby_state_entered(boss)) {
            moby_anim_blend(boss, 1, 0, 8);
            boss->anim_speed = 1.0f;
        }
        walker_step_in_place(boss);
        if (anim_frame_reached(boss, 12.833333f)) {
            moby_play_sound(1, 4, boss);
        }
        if (boss->anim_flags & 2) {
            class_sounds_stop(1, boss);
            pvars->ai_flags |= 2;
        }
    case 12:
        if (moby_state_entered(boss)) {
            moby_anim_blend(boss, 1, 0, 8);
            boss->anim_speed = 1.0f;
        }
        if (boss->anim_sequence == 1) {
            walker_step_in_place(boss);
            if (anim_frame_reached(boss, 12.833333f)) {
                moby_play_sound(1, 4, boss);
            }
            if (boss->anim_flags & 2) {
                pvars->walker_flags &= ~0x404;
                class_sounds_stop(1, boss);
                moby_anim_blend(boss, 0xA, 0, 8);
                boss->anim_speed = 1.0f;
            }
        } else if (boss->anim_sequence == 0xA) {
            f32 t = moby_anim_frame_number(boss);

            if (t >= 14.0f && t <= 22.0f) {
                boss->pos.z += 0.6f;
            }
            if (boss->anim_flags & 2) {
                moby_anim_blend(boss, 8, 0, 0);
                boss->pos.z = 340.0f;
                pvars->ai_flags |= 2;
            }
        }
        break;
    case 13:
        if (moby_state_entered(boss)) {
            pvars->walker_flags &= ~0x404;
            boss->pos.z = 340.0f;
            moby_anim_blend(boss, 6, 0, 8);
            boss->anim_speed = 1.0f;
        }
        if (boss->anim_sequence == 6) {
            f32 t = moby_anim_frame_number(boss);

            if (t >= 9.0f && t <= 17.0f) {
                boss->pos.z -= 0.6f;
            }
            boss_landing_dust(boss);
            boss_front_damage_push(boss);
            if (boss->anim_flags & 2) {
                moby_anim_blend(boss, 1, 0, 8);
                boss->anim_speed = 1.0f;
            }
        } else if (boss->anim_sequence == 1) {
            walker_step_in_place(boss);
            if (anim_frame_reached(boss, 12.833333f)) {
                moby_play_sound(1, 4, boss);
            }
            if (boss->anim_flags & 2) {
                class_sounds_stop(1, boss);
                pvars->ai_flags |= 2;
            }
        }
        break;
    case 14:
        if (moby_state_entered(boss)) {
            pvars->walker_flags &= ~0x404;
            walker_set_params(boss, 0.007f, 0.11000001f, 0.0050265486f, 0.041887905f);
            pvars->f1B4 = 1.0f;
            moby_anim_blend(boss, 2, 0, 8);
            boss->anim_speed = 1.0f;
        }
        boss_front_damage(boss);
        boss_footstep_dust(boss, 0, boss_walk_first_footfall_frame, boss_walk_second_footfall_frame);
        pvars->arrive_radius = 4.0f;
        if (walker_follow_path(boss, pvars->path)) {
            pvars->ai_flags |= 2;
        }
        pvars->arrive_radius = 1.0f;
        break;
    case 15:
        if (moby_state_entered(boss)) {
            pvars->walker_flags &= ~0x404;
            walker_set_params(boss, 0.014400001f, 0.24000001f, 0.010053097f, 0.08377581f);
            pvars->f1B4 = 1.0f;
            moby_anim_blend(boss, 3, 0, 8);
            boss->anim_speed = 1.0f;
        }
        boss_front_damage(boss);
        boss_footstep_dust(boss, 1, boss_run_first_footfall_frame, boss_run_second_footfall_frame);
        pvars->arrive_radius = 4.0f;
        if (walker_follow_path(boss, pvars->path)) {
            pvars->ai_flags |= 2;
        }
        pvars->arrive_radius = 1.0f;
        break;
    case 16:
        if (moby_state_entered(boss)) {
            pvars->walker_flags |= 0x404;
            walker_set_params(boss, 0.0216f, 0.36f, 0.0050265486f, 0.041887905f);
            pvars->f1B4 = 1.0f;
            moby_anim_blend(boss, 7, 0, 8);
            boss->anim_speed = 1.0f;
        }
        pvars->arrive_radius = 4.0f;
        if (walker_follow_path(boss, pvars->path)) {
            pvars->ai_flags |= 2;
        }
        pvars->arrive_radius = 1.0f;
        break;
    case 17:
        if (moby_state_entered(boss)) {
            pvars->walker_flags |= 0x404;
            walker_set_params(boss, 0.0216f, 0.36f, 0.0050265486f, 0.041887905f);
            pvars->f1B4 = 1.0f;
            moby_anim_blend(boss, 7, 0, 8);
            boss->anim_speed = 1.0f;
        }
        if (pvars->path != 0) {
            pvars->arrive_radius = 4.0f;
            if (walker_follow_path(boss, pvars->path)) {
                pvars->ai_flags |= 2;
            }
            pvars->arrive_radius = 1.0f;
        } else if (pvars->aim_state != 2) {

            scratch.v.x = pvars->wander_x;
            scratch.v.y = pvars->wander_y;
            scratch.v.z = 340.0f;
            scratch.v.w = 0.0f;
            if (walker_step_facing_point(boss, &scratch.v)) {
                pvars->ai_flags |= 2;
            }
        }
        break;
    case 18: {

        if (moby_state_entered(boss)) {
            pvars->walker_flags |= 0x404;
            walker_set_params(boss, 0.0216f, 0.36f, 0.0050265486f, 0.041887905f);
            pvars->f1B4 = 1.0f;
            moby_anim_blend(boss, 7, 0, 8);
            boss->anim_speed = 1.0f;
            pvars->wander_x = boss->pos.x;
            pvars->wander_y = boss->pos.y;
        }
        scratch.v.x = pvars->wander_x;
        scratch.v.y = pvars->wander_y;
        scratch.v.z = 340.0f;
        scratch.v.w = 0.0f;
        if (vec_distance_xy(&boss->pos, &scratch.v) < pvars->arrive_radius) {
            f32 ang = rand_angle();
            f32 r = rand_range(5.0f, 10.0f);

            scratch.v.x = fast_cos(ang) * r;
            scratch.v.y = fast_sin(ang) * r;
            vec_add_ab(&scratch.v, &scratch.v, &boss_arena_center_late);
            if (!point_in_shape_group(&scratch.v, pvars->iD54)) {
                scratch.v = boss_arena_center_late;
            }
            pvars->wander_x = scratch.v.x;
            pvars->wander_y = scratch.v.y;
        }
        walker_step_facing_point(boss, &scratch.v);
        break;
    }
    case 19:
        if (moby_state_entered(boss)) {
            pvars->walker_flags |= 0x404;
            walker_set_params(boss, 0.0216f, 0.36f, 0.0050265486f, 0.041887905f);
            pvars->f1B4 = 1.0f;
            moby_anim_blend(boss, 7, 0, 8);
            boss->anim_speed = 1.0f;
            walker_set_path(boss, pvars->path, pvars->h258, pvars->h258);
            walker_follow_path(boss, pvars->path);
            pvars->cooldown = 8;
            pvars->fD3C = 0.125f;
        }
        if (pvars->f25C > pvars->arrive_radius) {
            walker_follow_path(boss, pvars->path);
        } else if (!timer_tick_short(&pvars->cooldown)) {
            f32 t = (f32)pvars->cooldown * pvars->fD3C;

            scratch.v = pvars->path[pvars->h25A + 1].v;
            b.v = boss->pos;
            math_lerp_vec4(&boss->pos, &scratch.v, &b.v, t);
        } else {
            pvars->ai_flags |= 2;
        }
        break;
    case 20:
        if (moby_state_entered(boss)) {
            PathEnt_T *pa;

            boss->b023 = 0x80;
            pa = (PathEnt_T *)map_path_table[pvars->iC98];
            walker_set_path(boss, pa, pa[0].n - 1, 0);
            camera_scripted_set(0, &boss->pos, &boss->rotation, 1, 0, 0);
            camera_set_class_data_byte_tyhrranosis(0, 1);
            boss->H034 |= 0x41;
            pvars->weapon_attached = 0;
            pvars->walker_flags |= 0x404;
            walker_set_params(boss, 0.007f, 0.11000001f, 0.0050265486f, 0.041887905f);
            pvars->hD34 = 0x64;
            pvars->shots_fired = 0;
            pvars->attack_timer = 0;
            help_slots.H1248C = 0;
            help_slots.H12498 = 0;
            help_slots.H12480 = 0;
            moby_play_sound(1, 4, boss);
            pvars->sound_slot = -1;
            pvars->vD60 = boss->rotation;
        }
        ((Hero_T *)hero)->i238 = 3;
        boss_chase_camera_update(boss);
        boss_set_chase_speed(boss);
        if (boss->phase != 0xA) {
            moby_set_phase((u8 *)boss, 0xA);
        }
        if (timer_tick_short(&pvars->hD34) && pvars->sound_slot == -1) {
            class_sounds_stop(1, boss);
            pvars->sound_slot = moby_play_sound(8, 4, boss);
        }
        if (((Hero_T *)hero)->f080 > 265.0f && timer_tick_short(&pvars->attack_timer)) {
            if (help_slots.H1248C == 0) {
                if (!(help_slots.i1040 & (1 << level_current))) {
                    help_show(0x1861, 0x15A);
                }
            } else if (help_slots.H12498 == 0) {
                if (!(help_slots.i104C & (1 << level_current))) {
                    help_show(0x1862, 0x15B);
                }
            } else if (help_slots.H12480 == 0 && !(help_slots.i1034 & (1 << level_current))) {
                help_show(0x1860, 0x159);
            }
            pvars->attack_timer = 0x96;
        }
        if (walker_follow_path(boss, pvars->path)) {
            pvars->ai_flags |= 2;
        }
        break;
    case 21: {
        s32 n;
        f32 t;

        if (moby_state_entered(boss)) {
            pvars->walker_flags &= ~0x404;
            walker_set_params(boss, 0.008400001f, 0.14000002f, 0.0050265486f, 0.041887905f);
            pvars->f1B4 = 1.0f;
            moby_anim_blend(boss, 9, 0, 8);
            boss->anim_speed = 0.75f;
        }
        n = 0;
        t = moby_anim_frame_number(boss);
        pvars->arrive_radius = 4.0f;
        if (t > 0.0f && t < 31.0f) {
            n = walker_follow_path(boss, pvars->path);
            boss_front_damage(boss);
        } else if (t > 31.0f && t < 40.0f) {
            walker_step_in_place(boss);
            boss_stomp_damage(boss);
            boss_front_damage(boss);
        } else if (t > 40.0f && t < 54.0f) {
            n = walker_follow_path(boss, pvars->path);
            boss_front_damage(boss);
        } else if (t > 54.0f && t < 71.0f) {
            walker_step_in_place(boss);
            boss_stomp_damage(boss);
            boss_front_damage(boss);
        } else if (t > 71.0f) {
            n = walker_follow_path(boss, pvars->path);
            boss_front_damage(boss);
        }
        if (n) {
            u8 *x = boss->substate < 4 ? pvars->xC80 : pvars->xC9C;
            u8 *tb = boss->substate < 4 ? boss_path_links_five : boss_path_links_ten;

            boss_redirect_walker(boss, x, boss->substate < 4 ? 5 : 10, tb);
        }
        pvars->arrive_radius = 1.0f;
        if (boss->anim_flags & 2) {
            pvars->ai_flags |= 2;
        }
        break;
    }
    case 22: {
        s32 n;

        if (moby_state_entered(boss)) {
            pvars->f12C = 1.5f;
        }
        n = enemy_knockback_update(boss, pvars->x0D0);
        if (((n & 1) || pvars->health <= 0.0f) && ((Hero_T *)hero)->i2850 > 0 && ((Hero_T *)hero)->i25C4 != 0x6A && ((Hero_T *)hero)->i25C4 != 0x7D) {
            boss_defeat((u8 *)boss);
        } else if (n & 2) {
            pvars->f12C = 0.05f;
            moby_set_state(boss, boss->previous_state, -1);
        }
        break;
    }
    case 23: {
        s32 n;

        if (moby_state_entered(boss)) {
            pvars->f12C = 1.5f;
        }
        n = enemy_knockback_update(boss, pvars->x0D0);
        if ((n & 1) || pvars->health <= 0.0f) {
            boss_defeat((u8 *)boss);
        } else if (n & 2) {
            pvars->f12C = 0.05f;
            moby_set_state(boss, boss->previous_state, -1);
        }
        break;
    }
    }

    switch (boss->phase) {
    case 1:
        if (moby_phase_entered(boss) || (weapon->anim_flags & 2)) {
            moby_anim_blend(weapon, 0, 0, 4);
        }
        break;
    case 2:
        if (moby_phase_entered(boss) || (weapon->anim_flags & 2)) {
            moby_anim_blend(weapon, 0, 0, 4);
        }
        if (boss_leave_aim_pose(boss)) {
            pvars->ai_flags |= 4;
            moby_set_phase((u8 *)boss, 1);
        }
        break;
    case 3:
    case 4: {
        Vec_T *p;

        if (moby_phase_entered(boss)) {
            pvars->cooldown = 2;
            pvars->sweeps_done = 0;
            if (pvars->aim_state == 0) {
                pvars->aim_angle = 0.0f;
            }
            vec_sub_ab(&scratch.v, &weapon->pos, hero_position);
            pvars->sweep_direction = vec3_dot(&weapon->vD0, &scratch.v) > 0.0f ? -1 : 1;
            moby_anim_blend(weapon, 0, 0, 8);
        }
        p = 0;
        if (pvars->aim_state == 2) {
            scratch.v = zero_vector;
            scratch.v.y = -0.017453292f;
            scratch.v.x = pvars->aim_angle;
            {
                f32 t = angle_sub(boss->rotation.z, 1.5707964f);

                angle_approach(&scratch.v, angle_sub(fast_atan2(((Hero_T *)hero)->f080 - weapon->pos.x, ((Hero_T *)hero)->f084 - weapon->pos.y), t),
                              pvars->xCD8, 0.0050265486f, 0.0050265486f, 0.50265485f, 0);
            }
            p = &scratch.v;
            pvars->aim_angle = scratch.v.x;
        }
        if (boss_enter_aim_pose(boss, p)) {
            boss_sweep_aim(boss);
            boss_fire_bolts(boss, boss->phase == 4, 0);
            pvars->ai_flags |= 4;
        }
        break;
    }
    case 5:
    case 6: {
        Vec_T *p;
        s32 i;
        f32 ang;
        f32 r0;
        f32 r1;
        f32 best;

        if (moby_phase_entered(boss)) {
            pvars->cooldown = 2;
            pvars->sweeps_done = 0;
            if (pvars->aim_state == 0) {
                pvars->aim_angle = 0.0f;
            }
            moby_anim_blend(weapon, 0, 0, 8);
        }
        p = 0;
        if (pvars->aim_state == 2) {
            scratch.v = zero_vector;
            b.v = boss->substate < 4 ? boss_arena_center_early : boss_arena_center_late;
            vec_sub_ab(&e.v, &weapon->pos, &b.v);
            f.v.x = pvars->wander_x;
            f.v.y = pvars->wander_y;
            f.v.z = 340.0f;
            f.v.w = 0.0f;
            vec_sub_ab(&f.v, &f.v, &b.v);
            best = 0.0f;
            for (i = 0; i < 4; i++) {
                ang = (f32)i * 90.0f * 0.017453292f;
                g.v.x = fast_cos(ang);
                g.v.y = fast_sin(ang);
                g.v.z = 0.0f;
                r0 = vec3_dot(&g.v, &e.v);
                r1 = vec3_dot(&g.v, &f.v);
                if (r0 > 0.0f && r1 > 0.0f) {
                    best = ang;
                    break;
                }
                if (r0 < 0.0f && r1 < 0.0f) {
                    best = angle_add((f32)i * 90.0f * 0.017453292f, 3.1415927f);
                    break;
                }
            }
            scratch.v.y = -0.017453292f;
            scratch.v.x = pvars->aim_angle;
            angle_approach(&scratch.v, angle_sub(boss->rotation.z, best), pvars->xCD8, 0.0050265486f, 0.0050265486f,
                              0.50265485f, 0);
            p = &scratch.v;
            pvars->aim_angle = scratch.v.x;
        }
        if (boss_enter_aim_pose(boss, p)) {
            boss_fire_bolts(boss, boss->phase == 6, 0);
            pvars->ai_flags |= 4;
        }
        break;
    }
    case 7: {

        if (moby_phase_entered(boss)) {
            pvars->cooldown = 0x25;
            pvars->shots_fired = 0;
            if (pvars->aim_state == 0) {
                pvars->aim_angle = 0.0f;
            }
            moby_anim_blend(weapon, 0, 0, 8);
        }
        scratch.v = zero_vector;
        scratch.v.y = -0.017453292f;
        scratch.v.x = pvars->aim_angle;
        angle_approach(&scratch.v,
                          angle_sub(fast_atan2(((Hero_T *)hero)->f080 - weapon->pos.x, ((Hero_T *)hero)->f084 - weapon->pos.y), boss->rotation.z),
                          pvars->xCD8, 0.0050265486f, 0.0050265486f, 0.50265485f, 0);
        pvars->aim_angle = scratch.v.x;
        if (boss_enter_aim_pose(boss, &scratch.v)) {
            matrix_from_angles_xyz(pvars->xC50, &scratch.v);
            boss_fire_homing_shot(boss, 0, 0, 0, 0);
            pvars->ai_flags |= 4;
        }
        break;
    }
    case 8: {
        Vec_T *p;

        if (moby_phase_entered(boss)) {
            pvars->cooldown = 0x25;
            pvars->sweeps_done = 0;
            if (pvars->aim_state == 0) {
                pvars->aim_angle = 0.0f;
            }
            vec_sub_ab(&scratch.v, &weapon->pos, hero_position);
            pvars->sweep_direction = vec3_dot(&weapon->vD0, &scratch.v) > 0.0f ? -1 : 1;
            moby_anim_blend(weapon, 0, 0, 8);
        }
        p = 0;
        if (pvars->aim_state == 2) {
            scratch.v = zero_vector;
            scratch.v.y = -0.017453292f;
            scratch.v.x = pvars->aim_angle;
            {
                f32 t = angle_sub(boss->rotation.z, 1.5707964f);

                angle_approach(&scratch.v, angle_sub(fast_atan2(((Hero_T *)hero)->f080 - weapon->pos.x, ((Hero_T *)hero)->f084 - weapon->pos.y), t),
                              pvars->xCD8, 0.0050265486f, 0.0050265486f, 0.50265485f, 0);
            }
            p = &scratch.v;
            pvars->aim_angle = scratch.v.x;
        }
        if (boss_enter_aim_pose(boss, p)) {
            boss_sweep_aim(boss);
            boss_fire_homing_shot(boss, 0, 0, 0, 1);
            pvars->ai_flags |= 4;
        }
        break;
    }
    case 9: {
        Vec_T *p;
        s32 i;
        f32 ang;
        f32 r0;
        f32 r1;
        f32 best;

        if (moby_phase_entered(boss)) {
            pvars->cooldown = 0x25;
            if (pvars->aim_state == 0) {
                pvars->aim_angle = 0.0f;
            }
            moby_anim_blend(weapon, 0, 0, 8);
        }
        p = 0;
        if (pvars->aim_state == 2) {
            scratch.v = zero_vector;
            b.v = boss->substate < 4 ? boss_arena_center_early : boss_arena_center_late;
            vec_sub_ab(&c.v, &weapon->pos, &b.v);
            d.v.x = pvars->wander_x;
            d.v.y = pvars->wander_y;
            d.v.z = 340.0f;
            d.v.w = 0.0f;
            vec_sub_ab(&d.v, &d.v, &b.v);
            best = 0.0f;
            for (i = 0; i < 4; i++) {
                ang = (f32)i * 90.0f * 0.017453292f;
                e.v.x = fast_cos(ang);
                e.v.y = fast_sin(ang);
                e.v.z = 0.0f;
                r0 = vec3_dot(&e.v, &c.v);
                r1 = vec3_dot(&e.v, &d.v);
                if (r0 > 0.0f && r1 > 0.0f) {
                    best = ang;
                    break;
                }
                if (r0 < 0.0f && r1 < 0.0f) {
                    best = angle_add((f32)i * 90.0f * 0.017453292f, 3.1415927f);
                    break;
                }
            }
            scratch.v.y = -0.017453292f;
            scratch.v.x = pvars->aim_angle;
            angle_approach(&scratch.v, angle_sub(boss->rotation.z, best), pvars->xCD8, 0.0050265486f, 0.0050265486f,
                              0.50265485f, 0);
            p = &scratch.v;
            pvars->aim_angle = scratch.v.x;
        }
        if (boss_enter_aim_pose(boss, p)) {
            boss_fire_homing_shot(boss, 0, 0, 0, 0);
            pvars->ai_flags |= 4;
        }
        break;
    }
    case 10:
        if (moby_phase_entered(boss)) {
            pvars->shots_fired = 0;
            pvars->cooldown = 0x25;
            moby_anim_blend(weapon, 4, 0, 0);
        }
        if (pvars->shots_fired >= 2) {
            s32 n = boss_is_hero_close_ahead(boss);

            if (rand_below(5) || n) {
                boss_fire_homing_shot(boss, 0, (n ^ 1) & 0xFF, n, 0);
                break;
            }
        }
        boss_fire_homing_shot(boss, 0, 0, 0, 1);
        break;
    case 11:
        if (moby_phase_entered(boss)) {
            moby_anim_blend(weapon, 0, 0, 8);
        }
        pvars->fBE8 = 1.5707964f;
        if (anim_frame_reached(weapon, 2.0f)) {
            boss_fire_homing_shot(boss, 1, 0, 0, 0);
        } else if (anim_frame_reached(weapon, 10.0f)) {
            moby_anim_blend(weapon, (weapon->b042 ^ 3) ? 3 : 4, 0, 8);
        }
        break;
    case 12:
        if (moby_phase_entered(boss)) {
            pvars->sweeps_done = 0;
            pvars->sweep_direction = -1;
            moby_anim_blend(weapon, 3, 0, 8);
        }
        if (pvars->sweeps_done == 0) {
            pvars->fBE8 = 0.43633232f;
            boss_sweep_aim(boss);
            if (anim_frame_reached(weapon, 2.0f)) {
                boss_fire_homing_shot(boss, 0, 0, 0, 1);
            } else if (anim_frame_reached(weapon, 10.0f)) {
                moby_anim_blend(weapon, (weapon->b042 ^ 3) ? 3 : 4, 0, 8);
            }
        } else {

            scratch.v = zero_vector;
            scratch.v.y = 0.0f;
            scratch.v.x = pvars->aim_angle;
            angle_approach(&scratch.v, scratch.v.y, pvars->xCD8, 0.0050265486f, 0.0050265486f, 0.50265485f, 0);
            pvars->aim_angle = scratch.v.x;
            matrix_from_angles_xyz(pvars->xC50, &scratch.v);
        }
        break;
    case 14:
        break;
    }

    if (pvars->health <= 0.0f && ((Hero_T *)hero)->i2850 > 0 && ((Hero_T *)hero)->i25C4 != 0x6A && ((Hero_T *)hero)->i25C4 != 0x7D) {
        boss_defeat((u8 *)boss);
    }
    moby_update_bounds(boss);
    if (pvars->aim_state == 1) {
        boss->f008 += pvars->body_offset * 0.5f;
    }
}
/* localdecomp:end func_L09_003B8580 */

/* localdecomp:start func_L09_003BBB58 */
extern u8 *moby_array;
__asm__(".extern D_L09_001E009C, 16");
extern u8 story_flags[];
extern void objectives_refresh_all(void);
extern void fill_words(void *, s32, s32);
extern void joint_layer_hook(void *, s32, void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_set_phase(u8 *, u8);

/* One-time set-up of the boss while its state is still 0: fills its enemy data, walker settings
   and joint layers, scales its health by a percentage (probably chosen by the attempt number)
   and attaches the weapon. Returns 1 if it ran, 0 if the boss was already set up. */
s32 boss_init(u8 *boss) {
    u8 *pvars;
    u8 *weapon;
    u8 *g;
    s32 i;
    if (boss[0x20] != 0) {
        return 0;
    }
    pvars = *(u8 **)(boss + 0x68);
    *(s16 *)(pvars + 0x108) = 0;
    *(s32 *)(boss + 0x98) = *(s32 *)(*(u8 **)(boss + 0x24) + 0x10);
    *(u16 *)(boss + 0x34) |= 0x2004;
    boss[0x30] = *(s16 *)(boss + 0x32) = 200;
    *(f32 *)(pvars + 0x100) = 0.5f;
    *(f32 *)(pvars + 0x104) = 0.5f;
    *(f32 *)(pvars + 0x10C) = 0.15f;
    pvars[0x118] = 0xFF;
    pvars[0xE1] = 0xFF;
    pvars[0xE2] = 4;
    pvars[0xE0] = 0x16;
    pvars[0xE6] = 4;
    pvars[0x14B] = 0xFF;
    pvars[0x142] = 6;
    pvars[0x143] = 0x10;
    pvars[0x147] = 1;
    *(f32 *)(pvars + 0x12C) = 0.05f;
    *(f32 *)(pvars + 0x194) = 1.5f;
    *(s32 *)(pvars + 0xEC) = 0;
    *(s32 *)(pvars + 0xF0) = 0;
    *(s32 *)(pvars + 0xF4) = 0;
    *(s32 *)(pvars + 0xF8) = 0;
    *(s32 *)(pvars + 0xFC) = 0;
    pvars[0x148] = 0;
    pvars[0x149] = 0;
    pvars[0x14A] = 0;
    *(f32 *)(pvars + 0x190) = 1.0f;
    *(f32 *)(pvars + 0x198) = 1.0f;
    *(f32 *)(pvars + 0x19C) = 1.0f;
    *(f32 *)(pvars + 0x1A0) = 1.30899692f;
    *(f32 *)(pvars + 0x1C0) = 1.04719758f;
    *(f32 *)(pvars + 0x1BC) = 0.00392f;
    *(f32 *)(pvars + 0x1C4) = 1.0f;
    *(s32 *)(pvars + 0x1C8) |= 2;
    *(f32 *)(pvars + 0x40) = 2.5f;
    pvars[0x39] = 1;
    pvars[0x3E] = 3;
    pvars[0x3F] = 0;
    pvars[0x64] = 0;
    if (*(s16 *)(pvars + 0x34) == 0 || *(f32 *)(pvars + 0x30) <= *(f32 *)(pvars + 0xEC)) {
        *(s16 *)(pvars + 0x34) = 500;
        *(f32 *)(pvars + 0x30) = 500.0f;
    }
    g = story_flags;
    if (g[0x3C] == 0) {
        g[0x3C] |= 1;
        objectives_refresh_all();
    }
    for (i = 0; i < 8; i++) {
        if ((u32)i < 8 && ((story_flags[0x3C] >> i) & 1)) {
            *(f32 *)(pvars + 0x30) = *(f32 *)(pvars + 0x30) * ((f32)(pvars + i)[0xD44] * 0.01f);
            *(s16 *)(pvars + 0x34) = *(f32 *)(pvars + 0x30);
            break;
        }
    }
    if (pvars[0x44] == 0) {
        pvars[0x44] = 3;
    }
    if (pvars[0x45] == 0) {
        pvars[0x45] = 2;
    }
    if (pvars[0x46] == 0) {
        pvars[0x46] = 5;
    }
    pvars[0x58] = 0x28;
    pvars[0x5A] = 0x60;
    fill_words(pvars + 0x280, 0, 0x480);
    fill_words(pvars + 0xB80, 0, 0x80);
    fill_words(pvars + 0xC00, 0, 0x40);
    joint_layer_hook(boss, 0x33, pvars + 0xC00);
    fill_words(pvars + 0xC40, 0, 0x40);
    joint_layer_hook(boss, 0x32, pvars + 0xC40);
    weapon = moby_array + (*(s32 *)(pvars + 0xCD0) << 8);
    if (weapon != 0) {
        moby_anim_blend(weapon, 0, 0, 0);
        pvars[0xD2C] = 1;
    }
    pvars[0xD40] = 1;
    *(s16 *)(pvars + 0xD32) = 6000;
    pvars[0xD41] = 0;
    pvars[0xD43] = *(f32 *)(pvars + 0x30) / 250.0f - 1.0f;
    moby_anim_blend(boss, 8, 0, 0);
    moby_set_state(boss, 1, 0);
    moby_set_phase(boss, 0);
    return 1;
}
/* localdecomp:end func_L09_003BBB58 */

/* localdecomp:start func_L09_003BBF10 */
extern u8 *moby_array;
__asm__(".extern D_L09_001E009C, 16");
extern u8 camera_transform_tyhrranosis[];
__asm__(".extern D_L09_001E2B80, 16");
extern u16 *moby_groups[];
extern s32 D_L09_001E00D8_sda;
extern s32 boss_init(u8 *);
extern void camera_set_distance(s32, s32, f32, f32);
extern void camera_set_tilt(s32, f32);
extern void hud_l01_health_gauge_show(s32, s32, f32);
extern s32 damage_queue_get(void *, s32, s32);
extern s32 rand_below(s32);
extern s32 moby_play_sound(s32, s32, void *);
extern s32 func_L01_00452FB0(void *, void *, s32, s32, s32);
extern void boss_attach_weapon(u8 *);
extern s32 timer_tick_short(void *);
extern void item_machine_request_item(u8 *a0, s32 a1);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern void joint_layer_drive(void *, void *, s32, f32, f32);

/* Work done every frame before the boss's own states: set-up, camera distance, health gauge,
   incoming hits, item machines and joint layer. A hit cannot take health below the current phase
   threshold in one go. Returns 1 on the set-up frame, else 0. */
s32 boss_common_update(u8 *boss) {
    u8 *pvars;
    u8 *weapon;
    u16 *member;
    u8 *machine;
    u8 saved_previous_state;
    if (boss_init(boss) != 0) {
        return 1;
    }
    pvars = *(u8 **)(boss + 0x68);
    weapon = moby_array + (*(s32 *)(pvars + 0xCD0) << 8);
    {
        u8 *g = camera_transform_tyhrranosis;
        if (*(s32 *)(g + 0x144) != 0) {
            camera_set_distance(0, 0, 7.7f, 0.003f);
            camera_set_tilt(0, 0.0755727515f);
        }
    }
    if ((boss[0x34] ^ 1) & 1) {
        hud_l01_health_gauge_show(9, 0, *(f32 *)(pvars + 0x30) / (f32)*(s16 *)(pvars + 0x34));
        if ((boss[0x34] ^ 1) & 1) {
            u8 *hit;
            saved_previous_state = boss[0x94];
            hit = (u8 *)damage_queue_get(boss, -1, 0);
            if (hit != 0) {
                f32 health = *(f32 *)(pvars + 0x30);
                f32 health_after = health - *(f32 *)(hit + 0x2C);
                f32 threshold = (f32)*(s16 *)(pvars + 0x34) * *(f32 *)(pvars + 0xD4C);
                if (health_after < threshold) {
                    *(f32 *)(hit + 0x2C) = health - threshold + 1.0f;
                }
                if (rand_below(5) == 0) {
                    moby_play_sound(7, 0, boss);
                }
            }
            func_L01_00452FB0(boss, pvars + 0xD0, 0, 0, 0);
            if ((u8)(boss[0x94] - 0x16) < 2) {
                boss[0x94] = saved_previous_state;
            }
        }
    }
    if (weapon != 0) {
        if (pvars[0xD2C] != 0) {
            boss_attach_weapon(boss);
        }
        *(long *)(weapon + 0x38) = *(long *)(boss + 0x38);
    }
    if (*(f32 *)(pvars + 0x30) > 0.0f) {
        if (timer_tick_short(pvars + 0xD32) != 0 || *(f32 *)(pvars + 0x30) / 250.0f < (f32)pvars[0xD43]) {
            for (member = moby_groups[*(s32 *)(pvars + 0xD28)];
                 (*(s32 *)(pvars + 0xD28) & 0xFF) != 0xFF && *(s32 *)(pvars + 0xD28) <= D_L09_001E00D8_sda && member != 0 &&
                 ((s16)member[-1] >= 0 || member == moby_groups[*(s32 *)(pvars + 0xD28)]);
                 member++) {
                machine = moby_array + ((*member & 0x7FFF) << 8);
                if (machine == 0) {
                    break;
                }
                item_machine_request_item(machine, 0);
            }
            *(s16 *)(pvars + 0xD32) = 6000;
            if (*(f32 *)(pvars + 0x30) / 250.0f < (f32)pvars[0xD43]) {
                pvars[0xD43]--;
            }
        }
    }
    if (boss[0x31] != 0) {
        if (vec_distance_squared(camera_transform_tyhrranosis, boss + 0x10) < 4096.0f) {
            moby_ground_probe(boss);
            boss[0x6F] = 0x3C;
        }
    }
    joint_layer_drive(boss, pvars + 0xB80, 1, 0.0432000011f, 0.432000041f);
    return 0;
}
/* localdecomp:end func_L09_003BBF10 */

/* localdecomp:start func_L09_003BC288 */
extern u8 *moby_array;
__asm__(".extern D_L09_001E009C, 16");
extern u8 hero[];
extern unsigned char tyhrranosis_boss_defeated_flag[];
__asm__(".extern D_0014271D, 16");
extern void moby_remove(void *);
extern s32 explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void objectives_refresh_all(void);
extern void vendor_stock_add(s32);
extern void moby_set_triggered(void *, s32);
extern void progress_flag_set(s32);
extern void moby_killed(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_set_phase(u8 *, u8);

/* The boss's defeat: if the hero still has health, removes the weapon with a large explosion,
   unlocks a vendor item, sets a progress flag, awards the kill and switches the boss to
   sub-state 9. */
void boss_defeat(u8 *boss) {
    u8 *pvars = *(u8 **)(boss + 0x68);
    u8 *weapon = moby_array + (*(s32 *)(pvars + 0xCD0) << 8);
    u8 *ratchet;
    if (boss[0x7F] != 0) {
        return;
    }
    ratchet = hero;
    if (*(s32 *)(ratchet + 0x2850) > 0
        && *(s32 *)(ratchet + 0x25C4) != 0x6A && *(s32 *)(ratchet + 0x25C4) != 0x7D) {
        *(s16 *)(ratchet + 0x1DC) = 0x96;
        moby_remove(weapon);
        explosion_spawn(weapon + 0x10, 0, 5, 5, 5, 5, 10, 1, 1.3f, 0.0f, 0.0f, 2.0f,
            0, 1, 0, 0, 0, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
            0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        tyhrranosis_boss_defeated_flag[0] = 1;
        objectives_refresh_all();
        vendor_stock_add(0x67);
        moby_set_triggered(moby_array + (*(s32 *)(pvars + 0xD24) << 8), 1);
        progress_flag_set(*(s32 *)(pvars + 0xD5C));
        moby_killed(boss, 0, 3);
        moby_set_state(boss, 1, 9);
        moby_set_phase(boss, 0);
    }
}
/* localdecomp:end func_L09_003BC288 */

/* localdecomp:start func_L09_003BC450 */
extern PathSearchEntry boss_route_legs[];
extern s32 *map_path_table[];
__asm__(".extern D_L09_0021E640, 16");
extern u8 hero_position[];
extern f32 vec_distance_xy(void *, void *);
extern s32 rand_below(s32);
extern void route_seed_open_list(u8 *, PathSearchEntry *, PathSearchEntry *, s32 *, s32, s32 *, s32 *, vu0_v4 *);
extern s32 route_search_step(void *, void *, void *, s32 *, void *, s32 *);
extern void route_store_result(PathSearchEntry *, PathSearchEntry *, PathSearchEntry *, s32 *);
extern void boss_follow_route(u8 *, s32 *, s32, s32 *, s32);

/* Plans a route for the boss over its paths with an A* search and starts it on the first leg.
   Mode 0 aims at the hero, mode 1 at the path point farthest from the hero, mode 2 at a random
   point of one path. */
void boss_plan_route(u8 *boss, s32 path_ids, s32 path_count, s32 links, s32 mode) {
    PathSearchEntry open[10];
    PathSearchEntry closed[10];
    vu0_v4 target;
    PathSearchEntry goal;
    s32 next_id;
    s32 i;
    s32 j;
    s32 k;
    s32 best_point;
    f32 best_distance;
    f32 distance;
    f32 farthest;
    s32 *p;
    s32 *q;

    next_id = 0;
    for (k = 0; k < 10; k++) {
        closed[k].id.index = -1;
        open[k].id.index = -1;
        closed[k].node = -1;
        boss_route_legs[k].id.index = -1;
        boss_route_legs[k].node = -1;
        open[k].node = -1;
        closed[k].entry = -1;
        boss_route_legs[k].entry = -1;
        open[k].entry = -1;
        closed[k].exit = -1;
        boss_route_legs[k].exit = -1;
        open[k].exit = -1;
        closed[k].parent.index = -1;
        boss_route_legs[k].parent.index = -1;
        open[k].parent.index = -1;
        open[k].h = 0;
        open[k].g = 0;
        open[k].f = 0;
        closed[k].h = 0;
        closed[k].g = 0;
        closed[k].f = 0;
        boss_route_legs[k].f = boss_route_legs[k].g = boss_route_legs[k].h = 0;
    }
    if (mode == 0) {
        target = *(vu0_v4 *)hero_position;
    } else if (mode == 1) {
        farthest = 0.0f;
        for (i = 0; i < path_count; i++) {
            p = map_path_table[((s32 *)path_ids)[i]];
            best_point = -1;
            best_distance = 0.0f;
            for (j = 0; j < *p; j++) {
                distance = vec_distance_xy(hero_position, (u8 *)p + 0x10 + j * 16);
                if (best_distance < distance) {
                    best_distance = distance;
                    best_point = j;
                }
            }
            if (farthest < best_distance) {
                farthest = best_distance;
                target = *(vu0_v4 *)((u8 *)p + 0x10 + best_point * 16);
            }
        }
    } else if (mode == 2) {
        q = map_path_table[((s32 *)path_ids)[path_count]];
        target = *(vu0_v4 *)((u8 *)q + 0x10 + rand_below(*q) * 16);
    }
    /* Seed the open list, expand until the goal is reached or the search fails, then keep the
       chain of legs. */
    route_seed_open_list(boss, &goal, open, (s32 *)path_ids, path_count, (s32 *)links, &next_id, &target);
    while (route_search_step(&goal, open, closed, (s32 *)path_ids, (void *)links, &next_id) == 0) {
    }
    route_store_result(&goal, open, closed, (s32 *)links);
    boss_follow_route(boss, (s32 *)path_ids, path_count, (s32 *)links, mode);
}
/* localdecomp:end func_L09_003BC450 */

/* localdecomp:start func_L09_003BC790 */
extern void boss_plan_route(u8 *, s32, s32, s32, s32);
extern s32 rand_int(s32, s32);

/* Plans a new route towards the hero and restarts the reroute timer with a random delay of 5 to
   10 units of 50 ticks. The last argument is ignored. */
void boss_replan_to_hero(u8 *boss, s32 path_ids, s32 path_count, s32 links, s32 a4) {
    u8 *pvars = *(u8 **)(boss + 0x68);
    boss_plan_route(boss, path_ids, path_count, links, 0);
    *(s16 *)(pvars + 0xD38) = (f32)rand_int(5, 10) * 50.0f;
}
/* localdecomp:end func_L09_003BC790 */

/* localdecomp:start func_L09_003BC7F0 */
typedef struct {
    s8 start_neighbors[4];
    u8 start_flags[4];
    s8 end_neighbors[4];
    u8 end_flags[4];
} PathExits;

/* Seed the route search from nearby path endpoints, or from both directions of the current path. */
void route_seed_open_list(u8 *moby, PathSearchEntry *goal, PathSearchEntry *open,
                       s32 *path_ids, s32 path_count, s32 *links, s32 *next_id, vu0_v4 *target)
{
    extern s32 path_nearest_point(void *, void *, u8);
    extern s32 route_estimate_cost(s32, s32, s8 *, s32 *);
    vu0_v4 probe;
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 *path, *testpath, *edgepath;
    s32 i, n, node, step;
    s32 near_node;
    s32 *near_path;
    f32 best, distance, dot;
    s8 *neighbors;
    u8 *flags;

    best = 99999997952.0f;
    for (i = 0; i < path_count; i++) {
        near_path = map_path_table[path_ids[i]];
        *(vu0_q *)&probe = *(vu0_q *)(moby + 0x10);
        near_node = path_nearest_point(&probe, near_path, 0);
        distance = vec_distance_xy(moby + 0x10, (u8 *)near_path + 0x10 + near_node * 16);
        if (distance < best) {
            goal->node = near_node;
            best = distance;
            goal->id.index = i;
        }
    }
    best = 99999997952.0f;
    for (i = 0; i < path_count; i++) {
        near_path = map_path_table[path_ids[i]];
        *(vu0_q *)&probe = *(vu0_q *)target;
        near_node = path_nearest_point(&probe, near_path, 0);
        distance = vec_distance_xy(target, (u8 *)near_path + 0x10 + near_node * 16);
        if (distance < best) {
            goal->exit = near_node;
            best = distance;
            goal->entry = i;
        }
    }

    testpath = map_path_table[path_ids[goal->id.index]];
    if ((goal->node == 0 || goal->node == testpath[0] - 1) &&
        *(s16 *)(pvars + 0x258) == goal->node && *(f32 *)(pvars + 0x25C) <= *(f32 *)(pvars + 0x1C4)) {
        if (goal->node == 0) {
            neighbors = ((PathExits *)links)[goal->id.index].start_neighbors;
            flags = ((PathExits *)links)[goal->id.index].start_flags;
        } else {
            neighbors = ((PathExits *)links)[goal->id.index].end_neighbors;
            flags = ((PathExits *)links)[goal->id.index].end_flags;
        }
        n = 0;
        for (i = 0; i < 4; i++) {
            if (neighbors[i] == -1) {
                continue;
            }
            edgepath = map_path_table[neighbors[i]];
            open[n].id.index = (*next_id)++;
            open[n].node = neighbors[i];
            open[n].entry = flags[i] ? 0 : *edgepath - 1;
            open[n].exit = (open[n].node == goal->entry) ? goal->exit : (flags[i] ? *edgepath - 1 : 0);
            open[n].parent = (PathSearchId){ .index = -1 };
            open[n].g = (open[n].node == goal->entry) ? (flags[i] ? goal->exit : *edgepath - goal->exit - 1) : *edgepath;
            open[n].h = route_estimate_cost(open[n].node, open[n].exit, (s8 *)goal, path_ids);
            open[n].f = open[n].g + open[n].h;
            n++;
        }
        return;
    }

    path = map_path_table[path_ids[goal->id.index]];
    vec_sub_ab(&probe, moby + 0x10, (u8 *)path + 0x10 + goal->node * 16);
    probe.z = 0.0f;
    best = vec3_dot(moby + 0xC0, &probe);
    step = -1;
    if (goal->node < path[0] - 1) {
        step = 1;
    }
    *(vu0_q *)&probe = *(vu0_q *)&zero_vector;
    vec_sub_ab(&probe, moby + 0x10, (u8 *)path + 0x10 + (goal->node + step) * 16);
    dot = vec3_dot(moby + 0xC0, &probe);
    {
        PathSearchEntry *second = &open[1];
        open[0].node = second->node = goal->id.index;
        open[0].parent = second->parent = (PathSearchId){ .index = -1 };
    }
    open[0].id.index = (*next_id)++;
    open[1].id.index = (*next_id)++;
    if (step > 0) {
        open[0].exit = *(u8 *)path - 1;
    } else {
        open[0].exit = 0;
    }
    if (step <= 0) {
        open[1].exit = *(u8 *)path - 1;
    } else {
        open[1].exit = 0;
    }
    if (best < 0.0f) {
        open[0].entry = goal->node;
        if (dot < 0.0f) {
            open[1].entry = goal->node + step;
        } else {
            open[1].entry = goal->node;
        }
    } else {
        open[0].entry = goal->node + step;
        if (dot < 0.0f) {
            open[1].entry = goal->node + step;
        } else {
            open[1].entry = goal->node;
        }
    }
    if (goal->id.index == goal->entry) {
        if (step > 0 ? (open[0].entry <= goal->exit && goal->exit <= open[0].exit)
                     : (open[0].entry >= goal->exit && goal->exit >= open[0].exit))
            open[0].exit = goal->exit;
        else if (step < 0 ? (open[1].entry <= goal->exit && goal->exit <= open[1].exit)
                          : (open[1].entry >= goal->exit && goal->exit >= open[1].exit))
            open[1].exit = goal->exit;
    }
    open[0].g = abs_asm(open[0].exit - open[0].entry);
    {
        s32 cost = route_estimate_cost(open[0].node, open[0].exit, (s8 *)goal, path_ids);
        open[0].f = open[0].g + cost;
        open[1].g = abs_asm(open[1].exit - open[1].entry);
        open[0].h = cost;
    }
    node = route_estimate_cost(open[1].node, open[1].exit, (s8 *)goal, path_ids);
    node++;
    open[1].h = node;
    open[1].f = open[1].g + node;
}
/* localdecomp:end func_L09_003BC7F0 */

/* localdecomp:start func_L09_003BCE10 */
typedef struct {
    s8 n0[4];
    u8 fl0[4];
    s8 n1[4];
    u8 fl1[4];
} PathLinks;

extern s32 *map_path_table[];
__asm__(".extern D_L09_0021E640, 16");
extern s32 route_estimate_cost(s32, s32, s8 *, s32 *);

/* One step of the A* search over the paths: moves the cheapest open entry to the closed list and
   adds or improves its neighbors. Returns 1 when the goal is in the open list, -1 when the
   search cannot continue and 0 to call again. */
s32 route_search_step(void *goal, void *openv, void *closedv, s32 *path_ids, void *nodes, s32 *counter) {
    s8 *goal_bytes = goal;
    PathSearchEntry *open = openv;
    PathSearchEntry *closed = closedv;
    PathLinks *links = nodes;
    PathSearchEntry current;
    s8 *neighbors;
    u8 *flags;
    s32 *point_count;
    s32 i;
    s32 j;
    s32 n;
    s32 k;
    u8 best;
    s32 idx;
    s32 nothing_open;
    s32 closed_full;
    s32 found;
    s32 in_open;
    s32 slot;

    closed_full = 1;
    best = 100;
    idx = -1;
    nothing_open = 1;
    for (i = 0; i < 10; i++) {
        if (open[i].node != -1 && open[i].f < best) {
            current = open[i];
            best = current.f;
            idx = i;
            nothing_open = 0;
        }
    }
    if (nothing_open) {
        return -1;
    }
    for (n = 0; n < 10; n++) {
        if (open[n].node == goal_bytes[2] && open[n].exit == goal_bytes[3]) {
            return 1;
        }
    }
    for (j = 0; j < 10; j++) {
        if (closed[j].node == -1) {
            closed_full = 0;
            closed[j] = current;
            open[idx].id.index = -1;
            open[idx].node = -1;
            open[idx].entry = -1;
            open[idx].exit = -1;
            open[idx].h = 0;
            open[idx].parent.index = -1;
            open[idx].g = 0;
            open[idx].f = 0;
            break;
        }
    }
    if (closed_full) {
        return -1;
    }
    if (current.exit == 0) {
        neighbors = links[current.node].n0;
        flags = links[current.node].fl0;
    } else {
        neighbors = links[current.node].n1;
        flags = links[current.node].fl1;
    }
    for (k = 0; k < 4; k++) {
        if (neighbors[k] == -1) {
            continue;
        }
        point_count = map_path_table[path_ids[neighbors[k]]];
        found = 0;
        for (j = 0; j < 10; j++) {
            if (neighbors[k] == closed[j].node
                && closed[j].exit == (neighbors[k] == goal_bytes[2] ? goal_bytes[3] : (flags[k] ? *point_count - 1 : 0))) {
                found = 1;
                break;
            }
        }
        if (found) {
            continue;
        }
        in_open = 0;
        slot = -1;
        for (n = 0; n < 10; n++) {
            if (neighbors[k] == open[n].node
                && open[n].exit == (neighbors[k] == goal_bytes[2] ? goal_bytes[3] : (flags[k] ? *point_count - 1 : 0))) {
                slot = n;
                in_open = 1;
                break;
            }
            if (open[n].node == -1 && slot == -1) {
                slot = n;
            }
        }
        if (!in_open) {
            open[slot].id.index = (*counter)++;
            open[slot].node = neighbors[k];
            open[slot].entry = flags[k] ? 0 : *point_count - 1;
            open[slot].exit = (open[slot].node == goal_bytes[2]) ? goal_bytes[3] : (flags[k] ? *point_count - 1 : 0);
            open[slot].parent.encoded = current.id.encoded;
            open[slot].g = (open[slot].node == goal_bytes[2]) ? current.g + (flags[k] ? goal_bytes[3] : *point_count - goal_bytes[3] - 1) : current.g + *point_count;
            open[slot].h = route_estimate_cost(open[slot].node, open[slot].exit, goal_bytes, path_ids);
            open[slot].f = open[slot].g + open[slot].h;
        } else if (((open[slot].node == goal_bytes[2]) ? current.g + (flags[k] ? goal_bytes[3] : *point_count - goal_bytes[3] - 1) : current.g + *point_count) < open[slot].g) {
            open[slot].entry = flags[k] ? 0 : *point_count - 1;
            open[slot].parent.encoded = current.id.encoded;
            open[slot].g = (open[slot].node == goal_bytes[2]) ? current.g + (flags[k] ? goal_bytes[3] : *point_count - goal_bytes[3] - 1) : current.g + *point_count;
            open[slot].h = route_estimate_cost(open[slot].node, open[slot].exit, goal_bytes, path_ids);
            open[slot].f = open[slot].g + open[slot].h;
        }
    }
    for (i = 0; i < 10; i++) {
        if (open[i].node == goal_bytes[2] && open[i].exit == goal_bytes[3]) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L09_003BCE10 */
