#include "common.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L09_003B8580 (src/levels/09_tyhrranosis/L09_003B8580.c) */
#include "vu0.h"

/* localdecomp:start func_L09_003B6D38 */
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
    u8 b020;
    u8 pad21[2];
    u8 b023;
    Cls_T *cls;
    u8 pad28[0x34 - 0x28];
    u16 H034;
    u8 pad36[0x42 - 0x36];
    u8 b042;
    u8 b043;
    u8 pad44[0x48 - 0x44];
    f32 f048;
    u8 pad4C[0x60 - 0x4C];
    u8 b060;
    u8 pad61[0x68 - 0x61];
    Pv_T *pv;
    u8 pad6C[0x94 - 0x6C];
    u8 b094;
    u8 b095;
    u8 pad96[2];
    s32 i098;
    u8 pad9C[0xBC - 0x9C];
    u8 bBC;
    u8 padBD;
    u8 bBE;
    u8 padBF;
    u8 padC0[0xD0 - 0xC0];
    Vec_T vD0;
    u8 padE0[0x10];
    Vec_T vF0;
};

struct Pv_T {
    u8 pad0[0x30 - 0x0];
    /* 0x030 */ f32 f030;
    u8 pad34[0xD0 - 0x34];
    u8 x0D0[1];
    u8 padD1[0x12C - 0xD1];
    /* 0x12C */ f32 f12C;
    u8 pad130[0x1B4 - 0x130];
    /* 0x1B4 */ f32 f1B4;
    u8 pad1B8[0x1C4 - 0x1B8];
    /* 0x1C4 */ f32 f1C4;
    /* 0x1C8 */ s32 i1C8;
    u8 pad1CC[0x254 - 0x1CC];
    /* 0x254 */ PathEnt_T * P254;
    /* 0x258 */ s16 h258;
    /* 0x25A */ s16 h25A;
    /* 0x25C */ f32 f25C;
    u8 pad260[0xBE8 - 0x260];
    /* 0xBE8 */ f32 fBE8;
    u8 padBEC[0xC30 - 0xBEC];
    /* 0xC30 */ f32 fC30;
    u8 padC34[0xC50 - 0xC34];
    u8 xC50[1];
    u8 padC51[0xC80 - 0xC51];
    u8 xC80[1];
    u8 padC81[0xC98 - 0xC81];
    /* 0xC98 */ s32 iC98;
    u8 xC9C[1];
    u8 padC9D[0xCC8 - 0xC9D];
    /* 0xCC8 */ f32 fCC8;
    /* 0xCCC */ f32 fCCC;
    /* 0xCD0 */ s32 iCD0;
    /* 0xCD4 */ s32 iCD4;
    u8 xCD8[1];
    u8 padCD9[0xCDC - 0xCD9];
    /* 0xCDC */ f32 fCDC;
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
    /* 0xD28 */ s32 iD28;
    /* 0xD2C */ s8 cD2C;
    /* 0xD2D */ u8 bD2D;
    /* 0xD2E */ u8 bD2E;
    /* 0xD2F */ s8 cD2F;
    /* 0xD30 */ s16 hD30;
    u8 padD32[0xD34 - 0xD32];
    /* 0xD34 */ s16 hD34;
    /* 0xD36 */ s16 hD36;
    /* 0xD38 */ s16 hD38;
    u8 padD3A[0xD3C - 0xD3A];
    /* 0xD3C */ f32 fD3C;
    /* 0xD40 */ u8 bD40;
    /* 0xD41 */ u8 bD41;
    /* 0xD42 */ u8 bD42;
    u8 padD43[0xD4C - 0xD43];
    /* 0xD4C */ f32 fD4C;
    /* 0xD50 */ s32 iD50;
    /* 0xD54 */ s32 iD54;
    u8 padD58[0xD5A - 0xD58];
    /* 0xD5A */ s16 hD5A;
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

extern u8 hero_us[];
extern u8 hero_position_us[];
extern Snd_T help_slots_us;
extern s32 player_bolts_us[];
extern u8 story_flags_us[];
extern s32 D_00142C38[];
extern Ptr_T *D_001A73E8[];
extern s32 no_look_timer_us[];
extern s32 level_current_us;
extern u8 *moby_array_base_tyhrranosis_us;
extern s32 moby_group_last_index_tyhrranosis_us;
extern Rec80_T *cuboids_tyhrranosis_us;
extern u8 camera_transform_tyhrranosis_us[];
__asm__(".extern D_L09_001E2C00, 16");
extern u16 *moby_groups_tyhrranosis_us[];
extern s32 *map_path_table_tyhrranosis_us[];
__asm__(".extern D_L09_0021E6C0, 16");
extern u8 boss_path_links_five_us[];
extern u8 boss_path_links_ten_us[];
extern Vec_T D_L09_001D66B0_003B6D38 __attribute__((section(".sdata")));
extern s32 boss_attack_state_choices_us[];
extern s32 boss_attack_repeat_counts_us[];
extern Vec_T D_L09_001DE6E0_003B6D38 __attribute__((section(".sdata")));
__asm__(".extern D_L09_001DE6E0_003B6D38, 8");
extern Vec_T D_L09_001DE6F0_003B6D38 __attribute__((section(".sdata")));
__asm__(".extern D_L09_001DE6F0_003B6D38, 8");
extern Vec_T D_L09_001DE710_003B6D38 __attribute__((section(".sdata")));
__asm__(".extern D_L09_001DE710_003B6D38, 8");
extern f32 D_L09_001DE720_003B6D38;
__asm__(".extern D_L09_001DE720_003B6D38, 4");
extern f32 boss_walk_first_footfall_frame_us;
__asm__(".extern D_L09_001DE724, 4");
extern f32 boss_run_second_footfall_frame_us;
__asm__(".extern D_L09_001DE728, 4");
extern f32 boss_run_first_footfall_frame_us;
__asm__(".extern D_L09_001DE72C, 4");

extern s32 func_0037E0F0(void *, s32, s32);
extern s32 func_0037E1D8(s32);
extern s32 func_0037E208(s32, s32);
extern f32 func_0037E250(f32, f32);
extern f32 func_0037E2A8(void);
extern s32 func_003883C8(void *);
extern f32 func_00388730(void *, void *);
extern f32 func_00388800(void *, void *);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern f32 func_00388A28(f32, f32);
extern f32 func_00389380(f32, f32);
extern f32 func_003893C8(f32, f32);
extern void func_00399F90(void);
extern void func_0039FB08(s32);
extern s32 func_0039FE80(s32, s32, void *);
extern void func_003BD360(void *);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void func_003BEA80(void *, void *);
extern void func_003BEB58(void *, void *, void *, f32);
extern void func_003C26C8(void *);
extern void camera_scripted_set(s32, void *, void *, s32, s32, s32);
extern void camera_flythrough_start(s32);
extern s32 camera_flythrough_finished(s32);
extern void help_show(s32, s32);
extern f32 moby_anim_frame_number(void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_set_substate(void *, s32);
extern void moby_set_phase(u8 *, u8);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern s32 anim_frame_reached_us(void *, f32);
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
extern void hero_state_stop_or_run_us(void);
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
extern void func_L09_003BD860_003B6D38(void *, void *, s32, void *, void *, void *, s32);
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

void tyhrranosis_boss_update(Moby_T *s) {
    VI_T a;
    VI_T b;
    VI_T c;
    VI_T d;
    VI_T e;
    VI_T f;
    VI_T g;
    Pv_T *v;
    Moby_T *bm;

    if (boss_common_update((u8 *)s)) {
        return;
    }
    v = s->pv;
    bm = &((Moby_T *)moby_array_base_tyhrranosis_us)[v->iCD0];
    switch (s->b095) {
    case 0:
        if (moby_substate_entered(s)) {
            {
                u16 *lp;
                Moby_T *m;

                lp = moby_groups_tyhrranosis_us[v->iD28];
                while ((v->iD28 & 0xFF) != 0xFF && moby_group_last_index_tyhrranosis_us >= v->iD28 && lp != 0 &&
                       ((s16)lp[-1] >= 0 || lp == moby_groups_tyhrranosis_us[v->iD28])) {
                    m = &((Moby_T *)moby_array_base_tyhrranosis_us)[*lp & 0x7FFF];
                    if (m == 0) {
                        break;
                    }
                    item_machine_request_item((u8 *)m, 0);
                    lp++;
                }
            }
            v->f12C = 1.5f;
            s->pos.z = 340.0f;
            tyhrranosis_boss_linked_moby_trigger(&((Moby_T *)moby_array_base_tyhrranosis_us)[v->iCF0], 1);
            tyhrranosis_boss_linked_moby_trigger(&((Moby_T *)moby_array_base_tyhrranosis_us)[v->iCE8], 1);
            s->H034 |= 0x41;
            {
                u16 *lp;
                Moby_T *m;

                lp = moby_groups_tyhrranosis_us[v->iD20];
                while ((v->iD20 & 0xFF) != 0xFF && moby_group_last_index_tyhrranosis_us >= v->iD20 && lp != 0 &&
                       ((s16)lp[-1] >= 0 || lp == moby_groups_tyhrranosis_us[v->iD20])) {
                    m = &((Moby_T *)moby_array_base_tyhrranosis_us)[*lp & 0x7FFF];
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
            ((Hero_T *)hero_us)->i2850 = player_bolts_us[2];
            moby_set_state(s, 2, -1);
            moby_set_phase((u8 *)s, 0);
        }
        break;
    case 1: {
        s32 t0 = 3;
        s32 t1 = 4;

        if (moby_substate_entered(s)) {
            v->bD42 &= 0xFE;
            v->fD4C = 0.85f;
            moby_set_state(s, 0xD, -1);
            moby_set_phase((u8 *)s, 1);
        } else if (s->b020 == 0xD && (v->bD42 & 2)) {
            if (boss_start_chase(s, v->xC80, 5, boss_path_links_five_us)) {
                moby_set_state(s, 0xE, -1);
                moby_set_phase((u8 *)s, 1);
            }
        } else if (s->b020 == 0xC && (v->bD42 & 2)) {
            boss_start_retreat(s, v->xC80, 5, boss_path_links_five_us, 1);
            moby_set_state(s, 0x10, -1);
            moby_set_phase((u8 *)s, 1);
        } else if (!boss_advance_stage(s) && !boss_movement_states(s, v->xC80, 5, boss_path_links_five_us, 6)) {
            func_L09_003BD860_003B6D38(s, v->xC80, 5, boss_path_links_five_us, &t0, &t1, 1);
        }
        if (func_003883C8(&v->hD30) ||
            (D_001A73E8[0] != 0 && (D_001A73E8[0]->hAA == 0x19DF || D_001A73E8[0]->hAA == 0x1B33)) ||
            boss_at_health_threshold(s)) {
            v->bD42 |= 1;
        }
        if (boss_at_health_threshold(s)) {
            moby_set_substate(s, 2);
            v->fD4C = 0.65f;
        }
        break;
    }
    case 2: {
        s32 t0 = 3;
        s32 t1 = 4;

        if (moby_substate_entered(s)) {
            v->bD42 &= 0xFE;
        } else if (s->b020 == 0xD && (v->bD42 & 2)) {
            if (boss_start_chase(s, v->xC80, 5, boss_path_links_five_us)) {
                moby_set_state(s, 0xF, -1);
                moby_set_phase((u8 *)s, 1);
            }
        } else if (s->b020 == 0xC && (v->bD42 & 2)) {
            boss_start_retreat(s, v->xC80, 5, boss_path_links_five_us, 1);
            moby_set_state(s, 0x10, -1);
            moby_set_phase((u8 *)s, 1);
        } else if (!boss_advance_stage(s) && !boss_movement_states(s, v->xC80, 5, boss_path_links_five_us, 5)) {
            func_L09_003BD860_003B6D38(s, v->xC80, 5, boss_path_links_five_us, &t0, &t1, 1);
        }
        if (s->bBC != 5 &&
            (func_003883C8(&v->hD30) ||
             (D_001A73E8[0] != 0 && (D_001A73E8[0]->hAA == 0x19DF || D_001A73E8[0]->hAA == 0x1B33)) ||
             boss_at_health_threshold(s))) {
            v->bD42 |= 1;
        }
        if (boss_at_health_threshold(s)) {
            moby_set_substate(s, 3);
            v->fD4C = 0.5f;
        }
        break;
    }
    case 3: {
        s32 t0 = 3;
        s32 t1 = 4;

        if (moby_substate_entered(s)) {
            v->bD42 &= 0xFE;
        } else if (s->b020 == 0xD && (v->bD42 & 2)) {
            if (boss_start_chase(s, v->xC80, 5, boss_path_links_five_us)) {
                moby_set_state(s, 0xF, -1);
                moby_set_phase((u8 *)s, 1);
            }
        } else if (s->b020 == 0xC && (v->bD42 & 2)) {
            boss_start_retreat(s, v->xC80, 5, boss_path_links_five_us, 1);
            moby_set_state(s, 0x10, -1);
            moby_set_phase((u8 *)s, 1);
        } else if (!boss_advance_stage(s) && !boss_movement_states(s, v->xC80, 5, boss_path_links_five_us, 4)) {
            func_L09_003BD860_003B6D38(s, v->xC80, 5, boss_path_links_five_us, &t0, &t1, 1);
        }
        if (s->bBC != 5 &&
            (func_003883C8(&v->hD30) ||
             (D_001A73E8[0] != 0 && (D_001A73E8[0]->hAA == 0x19DF || D_001A73E8[0]->hAA == 0x1B33)) ||
             boss_at_health_threshold(s))) {
            v->bD42 |= 1;
        }
        if (boss_at_health_threshold(s) && ((Hero_T *)hero_us)->i2850 > 0 && ((Hero_T *)hero_us)->i25C4 != 0x6A && ((Hero_T *)hero_us)->i25C4 != 0x7D) {
            moby_set_state(s, 1, 4);
            moby_set_phase((u8 *)s, 0);
        }
        break;
    }
    case 4:
        if (moby_substate_entered(s)) {
            if (v->hD5A != -1) {
                func_0039FB08(v->hD5A);
                v->hD5A = -1;
            }
            moby_set_state(s, 5, -1);
            moby_set_phase((u8 *)s, 1);
        } else if (s->b020 == 5 && camera_flythrough_finished(v->iD00)) {
            v->bD42 &= 0xFE;
            moby_set_state(s, 6, -1);
            moby_set_phase((u8 *)s, 1);
        } else if (s->b020 == 6 && s->bBC == 0xB && camera_flythrough_finished(v->iD04)) {
            v->bD42 &= 0xFE;
            moby_set_state(s, 7, -1);
            moby_set_phase((u8 *)s, 1);
        } else if (s->b020 == 7 && camera_flythrough_finished(v->iD08)) {
            hero_state_stop_or_run_us();
            v->bD42 &= 0xFE;
            moby_set_state(s, 0x14, -1);
            moby_set_phase((u8 *)s, 1);
        } else if (s->b020 == 0x14 && ((v->bD42 & 2) || func_0037E0F0(hero_position_us, v->iD14, 0))) {
            class_sounds_stop(8, s);
            moby_set_state(s, 8, -1);
            moby_set_phase((u8 *)s, 1);
        } else if (s->b020 == 8 && camera_flythrough_finished(v->iD18)) {
            Rec80_T *r;

            {
                u16 *lp;
                Moby_T *m;

                lp = moby_groups_tyhrranosis_us[v->iD50];
                while ((v->iD50 & 0xFF) != 0xFF && moby_group_last_index_tyhrranosis_us >= v->iD50 && lp != 0 &&
                       ((s16)lp[-1] >= 0 || lp == moby_groups_tyhrranosis_us[v->iD50])) {
                    m = &((Moby_T *)moby_array_base_tyhrranosis_us)[*lp & 0x7FFF];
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
            r = (Rec80_T *)((u8 *)cuboids_tyhrranosis_us + (v->iD1C << 7));
            hero_state_stop_or_run_us();
            hero_teleport(&r->v30, &r->v70, 0, 0);
            moby_set_state(s, 1, 5);
            moby_set_phase((u8 *)s, 0);
            v->fD4C = 0.35f;
        }
        break;
    case 5: {
        a.i = *(I2_T *)boss_attack_state_choices_us;
        b.i = *(I2_T *)boss_attack_repeat_counts_us;

        if (moby_substate_entered(s)) {
            v->bD42 &= 0xFE;
            moby_set_state(s, 0xD, -1);
            moby_set_phase((u8 *)s, 1);
        } else if (s->b020 == 0xD && (v->bD42 & 2)) {
            if (boss_start_chase(s, v->xC9C, 10, boss_path_links_ten_us)) {
                moby_set_state(s, 0xF, -1);
                moby_set_phase((u8 *)s, 1);
            }
        } else if (s->b020 == 0xC && (v->bD42 & 2)) {
            boss_start_retreat(s, v->xC9C, 10, boss_path_links_ten_us, 1);
            moby_set_state(s, 0x10, -1);
            moby_set_phase((u8 *)s, 1);
        } else if (!boss_advance_stage(s) && !boss_movement_states(s, v->xC9C, 10, boss_path_links_ten_us, 3)) {
            func_L09_003BD860_003B6D38(s, v->xC9C, 10, boss_path_links_ten_us, &a.i, &b.i, 2);
        }
        if (s->bBC != 6 &&
            (func_003883C8(&v->hD30) ||
             (D_001A73E8[0] != 0 &&
              (D_001A73E8[0]->hAA == 0x19DF || D_001A73E8[0]->hAA == 0x1B33 || D_001A73E8[0]->hAA == 0x1C0C)) ||
             boss_at_health_threshold(s))) {
            v->bD42 |= 1;
        }
        if (boss_at_health_threshold(s)) {
            moby_set_substate(s, 6);
            v->fD4C = 0.15f;
        }
        break;
    }
    case 6: {
        a.i = *(I2_T *)boss_attack_state_choices_us;
        c.i = *(I2_T *)boss_attack_repeat_counts_us;

        if (moby_substate_entered(s)) {
            v->bD42 &= 0xFE;
        } else if (s->b020 == 0xD && (v->bD42 & 2)) {
            if (boss_start_chase(s, v->xC9C, 10, boss_path_links_ten_us)) {
                moby_set_state(s, 0xF, -1);
                moby_set_phase((u8 *)s, 1);
            }
        } else if (s->b020 == 0xC && (v->bD42 & 2)) {
            boss_start_retreat(s, v->xC9C, 10, boss_path_links_ten_us, 1);
            moby_set_state(s, 0x10, -1);
            moby_set_phase((u8 *)s, 1);
        } else if (!boss_advance_stage(s) && !boss_movement_states(s, v->xC9C, 10, boss_path_links_ten_us, 2)) {
            func_L09_003BD860_003B6D38(s, v->xC9C, 10, boss_path_links_ten_us, &a.i, &c.i, 2);
        }
        if (s->bBC != 6 &&
            (func_003883C8(&v->hD30) ||
             (D_001A73E8[0] != 0 &&
              (D_001A73E8[0]->hAA == 0x19DF || D_001A73E8[0]->hAA == 0x1B33 || D_001A73E8[0]->hAA == 0x1C0C)) ||
             boss_at_health_threshold(s))) {
            v->bD42 |= 1;
        }
        if (boss_at_health_threshold(s)) {
            moby_set_substate(s, 7);
            v->fD4C = 0.0f;
        }
        break;
    }
    case 7: {
        a.i = *(I2_T *)boss_attack_state_choices_us;
        d.i = *(I2_T *)boss_attack_repeat_counts_us;

        if (moby_substate_entered(s)) {
            v->bD42 &= 0xFE;
        } else if (s->b020 == 0xD && (v->bD42 & 2)) {
            boss_plan_route((u8 *)s, (s32)v->xC9C, 10, (s32)boss_path_links_ten_us, 0);
            v->hD38 = func_0037E208(5, 10) * 60.0f;
            v->hD30 = func_0037E208(15, 25) * 60.0f;
            v->hD34 = 0;
            v->bD40 = 0;
            if (((Ctl_T *)camera_transform_tyhrranosis_us)->m144 == bm) {
                ((Ctl_T *)camera_transform_tyhrranosis_us)->m144 = 0;
            }
            if (((Ctl_T *)camera_transform_tyhrranosis_us)->m144 == 0) {
                ((Ctl_T *)camera_transform_tyhrranosis_us)->m144 = s;
                ((Ctl_T *)camera_transform_tyhrranosis_us)->i148 = 0;
            }
            moby_set_state(s, 0xE, -1);
            moby_set_phase((u8 *)s, 1);
        } else if (s->b020 == 0xC && (v->bD42 & 2)) {
            boss_start_retreat(s, v->xC9C, 10, boss_path_links_ten_us, 1);
            moby_set_state(s, 0x10, -1);
            moby_set_phase((u8 *)s, 1);
        } else if (!boss_movement_states(s, v->xC9C, 10, boss_path_links_ten_us, 1)) {
            func_L09_003BD860_003B6D38(s, v->xC9C, 10, boss_path_links_ten_us, &a.i, &d.i, 2);
        }
        if (s->bBC != 6 &&
            (func_003883C8(&v->hD30) ||
             (D_001A73E8[0] != 0 &&
              (D_001A73E8[0]->hAA == 0x19DF || D_001A73E8[0]->hAA == 0x1B33 || D_001A73E8[0]->hAA == 0x1C0C)) ||
             boss_at_health_threshold(s))) {
            v->bD42 |= 1;
        }
        break;
    }
    case 9:
        if (moby_substate_entered(s)) {
            if (v->bD40 == 0) {
                func_003BE4F0(s, 4, 0, 5);
            } else {
                func_003BE4F0(s, 5, 0, 5);
            }
            func_003BE4F0(bm, 0, 0, 5);
        }
        s->bBC = 0;
        s->b020 = 1;
        if (D_00142C38[0] & 0x01000000) {
            tyhrranosis_boss_group_activate(&((Moby_T *)moby_array_base_tyhrranosis_us)[v->iCE0]);
            tyhrranosis_boss_group_activate(&((Moby_T *)moby_array_base_tyhrranosis_us)[v->iCE4]);
            tyhrranosis_boss_linked_moby_finish(&((Moby_T *)moby_array_base_tyhrranosis_us)[v->iCE0]);
            {
                u16 *lp;
                Moby_T *m;

                lp = moby_groups_tyhrranosis_us[v->iD28];
                while ((v->iD28 & 0xFF) != 0xFF && moby_group_last_index_tyhrranosis_us >= v->iD28 && lp != 0 &&
                       ((s16)lp[-1] >= 0 || lp == moby_groups_tyhrranosis_us[v->iD28])) {
                    m = &((Moby_T *)moby_array_base_tyhrranosis_us)[*lp & 0x7FFF];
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
            func_003BD360(s);
            return;
        }
        break;
    }

    v->bD42 &= 0xF9;
    switch (s->b020) {
    case 2:
        if (v->iCD4 != -1 && point_in_shape_group(hero_position_us, v->iCD4)) {
            s32 i;

            if (story_flags_us[0x3C] & 1) {
                camera_flythrough_start(v->iCF4);
                moby_set_state(s, 3, -1);
            } else {
                camera_flythrough_reset(v->iCF8);
                camera_flythrough_start(v->iCF8);
                moby_set_state(s, 4, -1);
            }
            for (i = 0; i < 7; i++) {
                if ((u32)i < 8 && ((story_flags_us[0x3C] >> i) & 1)) {
                    story_flags_us[0x3C] &= ~(1 << i);
                    func_00399F90();
                    if ((u32)(i + 1) < 8) {
                        story_flags_us[0x3C] |= 1 << (i + 1);
                    }
                    func_00399F90();
                    break;
                }
            }
        }
        break;
    case 3:
        if (((s->bBE ^ 1) & 1) && camera_flythrough_ending(v->iCF4)) {
            Rec80_T *r = (Rec80_T *)((u8 *)cuboids_tyhrranosis_us + (v->iCFC << 7));

            hero_teleport(&r->v30, &r->v70, 0x74, 0);
            func_0039FE80(8, 4, s);
            moby_state_entered(s);
        } else if (camera_flythrough_finished(v->iCF4)) {
            tyhrranosis_boss_linked_moby_finish(&((Moby_T *)moby_array_base_tyhrranosis_us)[v->iCF0]);
            tyhrranosis_boss_linked_moby_finish(&((Moby_T *)moby_array_base_tyhrranosis_us)[v->iCE8]);
            s->H034 &= 0xFFBE;
            class_sounds_stop(8, s);
            if (((Ctl_T *)camera_transform_tyhrranosis_us)->m144 == 0) {
                ((Ctl_T *)camera_transform_tyhrranosis_us)->m144 = s;
                ((Ctl_T *)camera_transform_tyhrranosis_us)->i148 = 0;
            }
            moby_set_state(s, 1, 1);
            moby_set_phase((u8 *)s, 0);
        }
        break;
    case 4:
        if (camera_flythrough_ending(v->iCF8)) {
            Rec80_T *r;

            tyhrranosis_boss_linked_moby_finish(&((Moby_T *)moby_array_base_tyhrranosis_us)[v->iCF0]);
            tyhrranosis_boss_linked_moby_finish(&((Moby_T *)moby_array_base_tyhrranosis_us)[v->iCE8]);
            s->H034 &= 0xFFBE;
            if (((Ctl_T *)camera_transform_tyhrranosis_us)->m144 == 0) {
                ((Ctl_T *)camera_transform_tyhrranosis_us)->m144 = s;
                ((Ctl_T *)camera_transform_tyhrranosis_us)->i148 = 0;
            }
            r = (Rec80_T *)((u8 *)cuboids_tyhrranosis_us + (v->iCFC << 7));
            hero_teleport(&r->v30, &r->v70, 0x74, 0);
            moby_set_state(s, 1, 1);
            moby_set_phase((u8 *)s, 0);
        }
        break;
    case 5:
        if (moby_state_entered(s)) {
            v->bD42 &= 0xFE;
            camera_flythrough_reset(v->iD00);
            camera_flythrough_start(v->iD00);
            v->hD36 = 0x3C;
            v->fD4C = 0.5f;
        } else if (func_003883C8(&v->hD36)) {
            tyhrranosis_boss_linked_moby_trigger(&((Moby_T *)moby_array_base_tyhrranosis_us)[v->iCE8], 0);
            tyhrranosis_boss_linked_moby_trigger(&((Moby_T *)moby_array_base_tyhrranosis_us)[v->iCEC], 0);
        } else if (((v->bD42 ^ 1) & 1) && camera_flythrough_ending(v->iD00)) {
            Rec80_T *r;

            moby_sounds_stop(s, 1);
            r = (Rec80_T *)((u8 *)cuboids_tyhrranosis_us + (v->iD0C << 7));
            hero_teleport(&r->v30, &r->v70, 0x74, 0);
            r = (Rec80_T *)((u8 *)cuboids_tyhrranosis_us + (v->iD10 << 7));
            s->pos = r->v30;
            s->vF0 = r->v70;
            func_003BE4F0(s, 8, 0, 0);
            v->bD41 = 0;
            v->fC30 = 0.0f;
            v->bD40 = 1;
            func_003BEA80(v->xC50, &D_L09_001D66B0_003B6D38);
            {
                u16 *lp;
                Moby_T *m;

                lp = moby_groups_tyhrranosis_us[v->iD20];
                while ((v->iD20 & 0xFF) != 0xFF && moby_group_last_index_tyhrranosis_us >= v->iD20 && lp != 0 &&
                       ((s16)lp[-1] >= 0 || lp == moby_groups_tyhrranosis_us[v->iD20])) {
                    m = &((Moby_T *)moby_array_base_tyhrranosis_us)[*lp & 0x7FFF];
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
            v->bD42 |= 1;
        }
        break;
    case 6:
        if (moby_state_entered(s)) {
            func_003BE4F0(s, 8, 0, 0);
        } else if (s->bBC == 1) {
            v->fBE8 = 1.5707964f;
            if (func_003883C8(&v->hD36)) {
                v->hD36 = 0xB4;
                moby_set_phase((u8 *)s, 0xB);
            }
        }
        break;
    case 7:
        if (moby_state_entered(s)) {
            bm->vF0.z = 0.0f;
            hero_move_to(&D_L09_001DE710_003B6D38, 0, -3.1400917f);
            v->fC30 = 0.0f;
            func_003BEA80(v->xC50, &D_L09_001D66B0_003B6D38);
            v->hD34 = 0x1AE;
            v->hD36 = 0x14;
            v->hD30 = 0x3E;
            v->bD42 |= 1;
        }
        boss_fire_homing_shot(s, 0, 0, 0, 1);
        no_look_timer_us[0] = 3;
        break;
    case 8:
        if (moby_state_entered(s)) {
            v->bD42 &= 0xFE;
            camera_flythrough_reset(v->iD18);
            camera_flythrough_start(v->iD18);
        } else if (((v->bD42 ^ 1) & 1) && camera_flythrough_ending(v->iD18)) {
            Rec80_T *r;
            PathEnt_T *pa;

            bm->vF0.z = 0.0f;
            tyhrranosis_boss_linked_moby_finish(&((Moby_T *)moby_array_base_tyhrranosis_us)[v->iCEC]);
            r = (Rec80_T *)((u8 *)cuboids_tyhrranosis_us + (v->iD14 << 7));
            hero_teleport(&r->v30, &r->v70, 0, 0);
            r = (Rec80_T *)((u8 *)cuboids_tyhrranosis_us + (v->iD1C << 7));
            hero_move_to(&r->v30, 0, r->v70.z);
            pa = (PathEnt_T *)map_path_table_tyhrranosis_us[v->iC98];
            s->pos = pa[pa[0].n].v;
            s->vF0.z = 4.712389f;
            v->hD34 = 0x2D;
            s->H034 &= 0xFFBE;
            v->cD2C = 1;
            v->fCDC = 0.0f;
            {
                u16 *lp;
                Moby_T *m;

                lp = moby_groups_tyhrranosis_us[v->iD20];
                while ((v->iD20 & 0xFF) != 0xFF && moby_group_last_index_tyhrranosis_us >= v->iD20 && lp != 0 &&
                       ((s16)lp[-1] >= 0 || lp == moby_groups_tyhrranosis_us[v->iD20])) {
                    m = &((Moby_T *)moby_array_base_tyhrranosis_us)[*lp & 0x7FFF];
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
            v->P254 = 0;
            func_003BE4F0(s, 8, 0, 0);
            v->fC30 = 0.0f;
            func_003BEA80(v->xC50, &D_L09_001D66B0_003B6D38);
            v->bD42 |= 1;
        } else if ((v->bD42 & 1) && s->bBC == 1) {

            v->fBE8 = 0.43633232f;
            a.v = D_L09_001D66B0_003B6D38;
            a.v.y = -0.017453292f;
            a.v.x = v->fCDC;
            {
                f32 t = func_003893C8(s->vF0.z, 1.701696f);

                angle_approach(&a.v, func_003893C8(func_00388A28(((Hero_T *)hero_us)->f080 - bm->pos.x, ((Hero_T *)hero_us)->f084 - bm->pos.y), t),
                              v->xCD8, 0.0034906587097793818f, 0.0034906587097793818f, 0.41887906193733215f, 0);
            }
            v->fCDC = a.v.x;
            func_003BEA80(v->xC50, &a.v);
            ((Hero_T *)hero_us)->i238 = 3;
            if (func_003883C8(&v->hD34)) {
                moby_set_phase((u8 *)s, 0xC);
            }
        }
        break;
    case 9:
        if (moby_state_entered(s) || (s->b060 & 2)) {
            func_003BE4F0(s, 0, 0, 10);
            s->f048 = 1.0f;
            if (s->b060 & 2) {
                v->bD42 |= 2;
            }
        }
        break;
    case 10:
        if (moby_state_entered(s) || (s->b060 & 2)) {
            func_003BE4F0(s, 8, 0, 10);
            s->f048 = 0.5f;
            if (s->b060 & 2) {
                v->bD42 |= 2;
            }
        }
        break;
    case 11:
        if (moby_state_entered(s)) {
            func_003BE4F0(s, 1, 0, 10);
            s->f048 = 1.0f;
        }
        walker_step_in_place(s);
        if (anim_frame_reached_us(s, 15.0f)) {
            func_0039FE80(1, 4, s);
        }
        if (s->b060 & 2) {
            class_sounds_stop(1, s);
            v->bD42 |= 2;
        }
    case 12:
        if (moby_state_entered(s)) {
            func_003BE4F0(s, 1, 0, 10);
            s->f048 = 1.0f;
        }
        if (s->b043 == 1) {
            walker_step_in_place(s);
            if (anim_frame_reached_us(s, 15.0f)) {
                func_0039FE80(1, 4, s);
            }
            if (s->b060 & 2) {
                v->i1C8 &= ~0x404;
                class_sounds_stop(1, s);
                func_003BE4F0(s, 0xA, 0, 10);
                s->f048 = 1.0f;
            }
        } else if (s->b043 == 0xA) {
            f32 t = moby_anim_frame_number(s);

            if (t >= 14.0f && t <= 22.0f) {
                s->pos.z += 0.5f;
            }
            if (s->b060 & 2) {
                func_003BE4F0(s, 8, 0, 0);
                s->pos.z = 340.0f;
                v->bD42 |= 2;
            }
        }
        break;
    case 13:
        if (moby_state_entered(s)) {
            v->i1C8 &= ~0x404;
            s->pos.z = 340.0f;
            func_003BE4F0(s, 6, 0, 10);
            s->f048 = 1.0f;
        }
        if (s->b043 == 6) {
            f32 t = moby_anim_frame_number(s);

            if (t >= 9.0f && t <= 17.0f) {
                s->pos.z -= 0.5f;
            }
            boss_landing_dust(s);
            boss_front_damage_push(s);
            if (s->b060 & 2) {
                func_003BE4F0(s, 1, 0, 10);
                s->f048 = 1.0f;
            }
        } else if (s->b043 == 1) {
            walker_step_in_place(s);
            if (anim_frame_reached_us(s, 15.0f)) {
                func_0039FE80(1, 4, s);
            }
            if (s->b060 & 2) {
                class_sounds_stop(1, s);
                v->bD42 |= 2;
            }
        }
        break;
    case 14:
        if (moby_state_entered(s)) {
            v->i1C8 &= ~0x404;
            walker_set_params(s, 0.004861111287027597f, 0.09166666865348816f, 0.0034906587097793818f, 0.03490658849477768f);
            v->f1B4 = 1.0f;
            func_003BE4F0(s, 2, 0, 10);
            s->f048 = 1.0f;
        }
        boss_front_damage(s);
        boss_footstep_dust(s, 0, boss_walk_first_footfall_frame_us, D_L09_001DE720_003B6D38);
        v->f1C4 = 4.0f;
        if (walker_follow_path(s, v->P254)) {
            v->bD42 |= 2;
        }
        v->f1C4 = 1.0f;
        break;
    case 15:
        if (moby_state_entered(s)) {
            v->i1C8 &= ~0x404;
            walker_set_params(s, 0.009999999776482582f, 0.20000001788139343f, 0.0069813174195587635f, 0.06981317698955536f);
            v->f1B4 = 1.0f;
            func_003BE4F0(s, 3, 0, 10);
            s->f048 = 1.0f;
        }
        boss_front_damage(s);
        boss_footstep_dust(s, 1, boss_run_first_footfall_frame_us, boss_run_second_footfall_frame_us);
        v->f1C4 = 4.0f;
        if (walker_follow_path(s, v->P254)) {
            v->bD42 |= 2;
        }
        v->f1C4 = 1.0f;
        break;
    case 16:
        if (moby_state_entered(s)) {
            v->i1C8 |= 0x404;
            walker_set_params(s, 0.015000000596046448f, 0.30000001192092896f, 0.0034906587097793818f, 0.03490658849477768f);
            v->f1B4 = 1.0f;
            func_003BE4F0(s, 7, 0, 10);
            s->f048 = 1.0f;
        }
        v->f1C4 = 4.0f;
        if (walker_follow_path(s, v->P254)) {
            v->bD42 |= 2;
        }
        v->f1C4 = 1.0f;
        break;
    case 17:
        if (moby_state_entered(s)) {
            v->i1C8 |= 0x404;
            walker_set_params(s, 0.015000000596046448f, 0.30000001192092896f, 0.0034906587097793818f, 0.03490658849477768f);
            v->f1B4 = 1.0f;
            func_003BE4F0(s, 7, 0, 10);
            s->f048 = 1.0f;
        }
        if (v->P254 != 0) {
            v->f1C4 = 4.0f;
            if (walker_follow_path(s, v->P254)) {
                v->bD42 |= 2;
            }
            v->f1C4 = 1.0f;
        } else if (v->bD41 != 2) {

            a.v.x = v->fCC8;
            a.v.y = v->fCCC;
            a.v.z = 340.0f;
            a.v.w = 0.0f;
            if (walker_step_facing_point(s, &a.v)) {
                v->bD42 |= 2;
            }
        }
        break;
    case 18: {

        if (moby_state_entered(s)) {
            v->i1C8 |= 0x404;
            walker_set_params(s, 0.015000000596046448f, 0.30000001192092896f, 0.0034906587097793818f, 0.03490658849477768f);
            v->f1B4 = 1.0f;
            func_003BE4F0(s, 7, 0, 10);
            s->f048 = 1.0f;
            v->fCC8 = s->pos.x;
            v->fCCC = s->pos.y;
        }
        a.v.x = v->fCC8;
        a.v.y = v->fCCC;
        a.v.z = 340.0f;
        a.v.w = 0.0f;
        if (func_00388800(&s->pos, &a.v) < v->f1C4) {
            f32 ang = func_0037E2A8();
            f32 r = func_0037E250(5.0f, 10.0f);

            a.v.x = func_00388960(ang) * r;
            a.v.y = func_00388978(ang) * r;
            vec_add_ab(&a.v, &a.v, &D_L09_001DE6F0_003B6D38);
            if (!point_in_shape_group(&a.v, v->iD54)) {
                a.v = D_L09_001DE6F0_003B6D38;
            }
            v->fCC8 = a.v.x;
            v->fCCC = a.v.y;
        }
        walker_step_facing_point(s, &a.v);
        break;
    }
    case 19:
        if (moby_state_entered(s)) {
            v->i1C8 |= 0x404;
            walker_set_params(s, 0.015000000596046448f, 0.30000001192092896f, 0.0034906587097793818f, 0.03490658849477768f);
            v->f1B4 = 1.0f;
            func_003BE4F0(s, 7, 0, 10);
            s->f048 = 1.0f;
            walker_set_path(s, v->P254, v->h258, v->h258);
            walker_follow_path(s, v->P254);
            v->hD36 = 10;
            v->fD3C = 0.1f;
        }
        if (v->f25C > v->f1C4) {
            walker_follow_path(s, v->P254);
        } else if (!func_003883C8(&v->hD36)) {
            f32 t = (f32)v->hD36 * v->fD3C;

            a.v = v->P254[v->h25A + 1].v;
            b.v = s->pos;
            func_003BEB58(&s->pos, &a.v, &b.v, t);
        } else {
            v->bD42 |= 2;
        }
        break;
    case 20:
        if (moby_state_entered(s)) {
            PathEnt_T *pa;

            s->b023 = 0x80;
            pa = (PathEnt_T *)map_path_table_tyhrranosis_us[v->iC98];
            walker_set_path(s, pa, pa[0].n - 1, 0);
            camera_scripted_set(0, &s->pos, &s->vF0, 1, 0, 0);
            camera_set_class_data_byte_tyhrranosis(0, 1);
            s->H034 |= 0x41;
            v->cD2C = 0;
            v->i1C8 |= 0x404;
            walker_set_params(s, 0.004861111287027597f, 0.09166666865348816f, 0.0034906587097793818f, 0.03490658849477768f);
            v->hD34 = 0x78;
            v->bD2D = 0;
            v->hD30 = 0;
            help_slots_us.H1248C = 0;
            help_slots_us.H12498 = 0;
            help_slots_us.H12480 = 0;
            func_0039FE80(1, 4, s);
            v->hD5A = -1;
            v->vD60 = s->vF0;
        }
        ((Hero_T *)hero_us)->i238 = 3;
        boss_chase_camera_update(s);
        boss_set_chase_speed(s);
        if (s->bBC != 0xA) {
            moby_set_phase((u8 *)s, 0xA);
        }
        if (func_003883C8(&v->hD34) && v->hD5A == -1) {
            class_sounds_stop(1, s);
            v->hD5A = func_0039FE80(8, 4, s);
        }
        if (((Hero_T *)hero_us)->f080 > 265.0f && func_003883C8(&v->hD30)) {
            if (help_slots_us.H1248C == 0) {
                if (!(help_slots_us.i1040 & (1 << level_current_us))) {
                    help_show(0x1861, 0x15A);
                }
            } else if (help_slots_us.H12498 == 0) {
                if (!(help_slots_us.i104C & (1 << level_current_us))) {
                    help_show(0x1862, 0x15B);
                }
            } else if (help_slots_us.H12480 == 0 && !(help_slots_us.i1034 & (1 << level_current_us))) {
                help_show(0x1860, 0x159);
            }
            v->hD30 = 0xB4;
        }
        if (walker_follow_path(s, v->P254)) {
            v->bD42 |= 2;
        }
        break;
    case 21: {
        s32 n;
        f32 t;

        if (moby_state_entered(s)) {
            v->i1C8 &= ~0x404;
            walker_set_params(s, 0.005833333358168602f, 0.11666667461395264f, 0.0034906587097793818f, 0.03490658849477768f);
            v->f1B4 = 1.0f;
            func_003BE4F0(s, 9, 0, 10);
            s->f048 = 0.75f;
        }
        n = 0;
        t = moby_anim_frame_number(s);
        v->f1C4 = 4.0f;
        if (t > 0.0f && t < 31.0f) {
            n = walker_follow_path(s, v->P254);
            boss_front_damage(s);
        } else if (t > 31.0f && t < 40.0f) {
            walker_step_in_place(s);
            boss_stomp_damage(s);
            boss_front_damage(s);
        } else if (t > 40.0f && t < 54.0f) {
            n = walker_follow_path(s, v->P254);
            boss_front_damage(s);
        } else if (t > 54.0f && t < 71.0f) {
            walker_step_in_place(s);
            boss_stomp_damage(s);
            boss_front_damage(s);
        } else if (t > 71.0f) {
            n = walker_follow_path(s, v->P254);
            boss_front_damage(s);
        }
        if (n) {
            u8 *x = s->b095 < 4 ? v->xC80 : v->xC9C;
            u8 *tb = s->b095 < 4 ? boss_path_links_five_us : boss_path_links_ten_us;

            boss_redirect_walker(s, x, s->b095 < 4 ? 5 : 10, tb);
        }
        v->f1C4 = 1.0f;
        if (s->b060 & 2) {
            v->bD42 |= 2;
        }
        break;
    }
    case 22: {
        s32 n;

        if (moby_state_entered(s)) {
            v->f12C = 1.5f;
        }
        n = enemy_knockback_update(s, v->x0D0);
        if (((n & 1) || v->f030 <= 0.0f) && ((Hero_T *)hero_us)->i2850 > 0 && ((Hero_T *)hero_us)->i25C4 != 0x6A && ((Hero_T *)hero_us)->i25C4 != 0x7D) {
            boss_defeat((u8 *)s);
        } else if (n & 2) {
            v->f12C = 0.05f;
            moby_set_state(s, s->b094, -1);
        }
        break;
    }
    case 23: {
        s32 n;

        if (moby_state_entered(s)) {
            v->f12C = 1.5f;
        }
        n = enemy_knockback_update(s, v->x0D0);
        if ((n & 1) || v->f030 <= 0.0f) {
            boss_defeat((u8 *)s);
        } else if (n & 2) {
            v->f12C = 0.05f;
            moby_set_state(s, s->b094, -1);
        }
        break;
    }
    }

    switch (s->bBC) {
    case 1:
        if (moby_phase_entered(s) || (bm->b060 & 2)) {
            func_003BE4F0(bm, 0, 0, 5);
        }
        break;
    case 2:
        if (moby_phase_entered(s) || (bm->b060 & 2)) {
            func_003BE4F0(bm, 0, 0, 5);
        }
        if (boss_leave_aim_pose(s)) {
            v->bD42 |= 4;
            moby_set_phase((u8 *)s, 1);
        }
        break;
    case 3:
    case 4: {
        Vec_T *p;

        if (moby_phase_entered(s)) {
            v->hD36 = 3;
            v->bD2E = 0;
            if (v->bD41 == 0) {
                v->fCDC = 0.0f;
            }
            vec_sub_ab(&a.v, &bm->pos, hero_position_us);
            v->cD2F = func_00388730(&bm->vD0, &a.v) > 0.0f ? -1 : 1;
            func_003BE4F0(bm, 0, 0, 10);
        }
        p = 0;
        if (v->bD41 == 2) {
            a.v = D_L09_001D66B0_003B6D38;
            a.v.y = -0.017453292f;
            a.v.x = v->fCDC;
            {
                f32 t = func_003893C8(s->vF0.z, 1.5707964f);

                angle_approach(&a.v, func_003893C8(func_00388A28(((Hero_T *)hero_us)->f080 - bm->pos.x, ((Hero_T *)hero_us)->f084 - bm->pos.y), t),
                              v->xCD8, 0.0034906587097793818f, 0.0034906587097793818f, 0.41887906193733215f, 0);
            }
            p = &a.v;
            v->fCDC = a.v.x;
        }
        if (boss_enter_aim_pose(s, p)) {
            boss_sweep_aim(s);
            boss_fire_bolts(s, s->bBC == 4, 0);
            v->bD42 |= 4;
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

        if (moby_phase_entered(s)) {
            v->hD36 = 3;
            v->bD2E = 0;
            if (v->bD41 == 0) {
                v->fCDC = 0.0f;
            }
            func_003BE4F0(bm, 0, 0, 10);
        }
        p = 0;
        if (v->bD41 == 2) {
            a.v = D_L09_001D66B0_003B6D38;
            b.v = s->b095 < 4 ? D_L09_001DE6E0_003B6D38 : D_L09_001DE6F0_003B6D38;
            vec_sub_ab(&e.v, &bm->pos, &b.v);
            f.v.x = v->fCC8;
            f.v.y = v->fCCC;
            f.v.z = 340.0f;
            f.v.w = 0.0f;
            vec_sub_ab(&f.v, &f.v, &b.v);
            best = 0.0f;
            for (i = 0; i < 4; i++) {
                ang = (f32)i * 90.0f * 0.017453292f;
                g.v.x = func_00388960(ang);
                g.v.y = func_00388978(ang);
                g.v.z = 0.0f;
                r0 = func_00388730(&g.v, &e.v);
                r1 = func_00388730(&g.v, &f.v);
                if (r0 > 0.0f && r1 > 0.0f) {
                    best = ang;
                    break;
                }
                if (r0 < 0.0f && r1 < 0.0f) {
                    best = func_00389380((f32)i * 90.0f * 0.017453292f, 3.1415927f);
                    break;
                }
            }
            a.v.y = -0.017453292f;
            a.v.x = v->fCDC;
            angle_approach(&a.v, func_003893C8(s->vF0.z, best), v->xCD8, 0.0034906587097793818f, 0.0034906587097793818f,
                              0.41887906193733215f, 0);
            p = &a.v;
            v->fCDC = a.v.x;
        }
        if (boss_enter_aim_pose(s, p)) {
            boss_fire_bolts(s, s->bBC == 6, 0);
            v->bD42 |= 4;
        }
        break;
    }
    case 7: {

        if (moby_phase_entered(s)) {
            v->hD36 = 0x2D;
            v->bD2D = 0;
            if (v->bD41 == 0) {
                v->fCDC = 0.0f;
            }
            func_003BE4F0(bm, 0, 0, 10);
        }
        a.v = D_L09_001D66B0_003B6D38;
        a.v.y = -0.017453292f;
        a.v.x = v->fCDC;
        angle_approach(&a.v,
                          func_003893C8(func_00388A28(((Hero_T *)hero_us)->f080 - bm->pos.x, ((Hero_T *)hero_us)->f084 - bm->pos.y), s->vF0.z),
                          v->xCD8, 0.0034906587097793818f, 0.0034906587097793818f, 0.41887906193733215f, 0);
        v->fCDC = a.v.x;
        if (boss_enter_aim_pose(s, &a.v)) {
            func_003BEA80(v->xC50, &a.v);
            boss_fire_homing_shot(s, 0, 0, 0, 0);
            v->bD42 |= 4;
        }
        break;
    }
    case 8: {
        Vec_T *p;

        if (moby_phase_entered(s)) {
            v->hD36 = 0x2D;
            v->bD2E = 0;
            if (v->bD41 == 0) {
                v->fCDC = 0.0f;
            }
            vec_sub_ab(&a.v, &bm->pos, hero_position_us);
            v->cD2F = func_00388730(&bm->vD0, &a.v) > 0.0f ? -1 : 1;
            func_003BE4F0(bm, 0, 0, 10);
        }
        p = 0;
        if (v->bD41 == 2) {
            a.v = D_L09_001D66B0_003B6D38;
            a.v.y = -0.017453292f;
            a.v.x = v->fCDC;
            {
                f32 t = func_003893C8(s->vF0.z, 1.5707964f);

                angle_approach(&a.v, func_003893C8(func_00388A28(((Hero_T *)hero_us)->f080 - bm->pos.x, ((Hero_T *)hero_us)->f084 - bm->pos.y), t),
                              v->xCD8, 0.0034906587097793818f, 0.0034906587097793818f, 0.41887906193733215f, 0);
            }
            p = &a.v;
            v->fCDC = a.v.x;
        }
        if (boss_enter_aim_pose(s, p)) {
            boss_sweep_aim(s);
            boss_fire_homing_shot(s, 0, 0, 0, 1);
            v->bD42 |= 4;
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

        if (moby_phase_entered(s)) {
            v->hD36 = 0x2D;
            if (v->bD41 == 0) {
                v->fCDC = 0.0f;
            }
            func_003BE4F0(bm, 0, 0, 10);
        }
        p = 0;
        if (v->bD41 == 2) {
            a.v = D_L09_001D66B0_003B6D38;
            b.v = s->b095 < 4 ? D_L09_001DE6E0_003B6D38 : D_L09_001DE6F0_003B6D38;
            vec_sub_ab(&c.v, &bm->pos, &b.v);
            d.v.x = v->fCC8;
            d.v.y = v->fCCC;
            d.v.z = 340.0f;
            d.v.w = 0.0f;
            vec_sub_ab(&d.v, &d.v, &b.v);
            best = 0.0f;
            for (i = 0; i < 4; i++) {
                ang = (f32)i * 90.0f * 0.017453292f;
                e.v.x = func_00388960(ang);
                e.v.y = func_00388978(ang);
                e.v.z = 0.0f;
                r0 = func_00388730(&e.v, &c.v);
                r1 = func_00388730(&e.v, &d.v);
                if (r0 > 0.0f && r1 > 0.0f) {
                    best = ang;
                    break;
                }
                if (r0 < 0.0f && r1 < 0.0f) {
                    best = func_00389380((f32)i * 90.0f * 0.017453292f, 3.1415927f);
                    break;
                }
            }
            a.v.y = -0.017453292f;
            a.v.x = v->fCDC;
            angle_approach(&a.v, func_003893C8(s->vF0.z, best), v->xCD8, 0.0034906587097793818f, 0.0034906587097793818f,
                              0.41887906193733215f, 0);
            p = &a.v;
            v->fCDC = a.v.x;
        }
        if (boss_enter_aim_pose(s, p)) {
            boss_fire_homing_shot(s, 0, 0, 0, 0);
            v->bD42 |= 4;
        }
        break;
    }
    case 10:
        if (moby_phase_entered(s)) {
            v->bD2D = 0;
            v->hD36 = 0x2D;
            func_003BE4F0(bm, 4, 0, 0);
        }
        if (v->bD2D >= 2) {
            s32 n = boss_is_hero_close_ahead(s);

            if (func_0037E1D8(5) || n) {
                boss_fire_homing_shot(s, 0, (n ^ 1) & 0xFF, n, 0);
                break;
            }
        }
        boss_fire_homing_shot(s, 0, 0, 0, 1);
        break;
    case 11:
        if (moby_phase_entered(s)) {
            func_003BE4F0(bm, 0, 0, 10);
        }
        v->fBE8 = 1.5707964f;
        if (anim_frame_reached_us(bm, 1.0f)) {
            boss_fire_homing_shot(s, 1, 0, 0, 0);
        } else if (anim_frame_reached_us(bm, 8.0f)) {
            func_003BE4F0(bm, (bm->b042 ^ 3) ? 3 : 4, 0, 10);
        }
        break;
    case 12:
        if (moby_phase_entered(s)) {
            v->bD2E = 0;
            v->cD2F = -1;
            func_003BE4F0(bm, 3, 0, 10);
        }
        if (v->bD2E == 0) {
            v->fBE8 = 0.43633232f;
            boss_sweep_aim(s);
            if (anim_frame_reached_us(bm, 1.0f)) {
                boss_fire_homing_shot(s, 0, 0, 0, 1);
            } else if (anim_frame_reached_us(bm, 8.0f)) {
                func_003BE4F0(bm, (bm->b042 ^ 3) ? 3 : 4, 0, 10);
            }
        } else {

            a.v = D_L09_001D66B0_003B6D38;
            a.v.y = 0.0f;
            a.v.x = v->fCDC;
            angle_approach(&a.v, a.v.y, v->xCD8, 0.0034906587097793818f, 0.0034906587097793818f, 0.41887906193733215f, 0);
            v->fCDC = a.v.x;
            func_003BEA80(v->xC50, &a.v);
        }
        break;
    case 14:
        break;
    }

    if (v->f030 <= 0.0f && ((Hero_T *)hero_us)->i2850 > 0 && ((Hero_T *)hero_us)->i25C4 != 0x6A && ((Hero_T *)hero_us)->i25C4 != 0x7D) {
        boss_defeat((u8 *)s);
    }
    func_003C26C8(s);
    if (v->bD41 == 1) {
        s->f008 += v->fC30 * 0.5f;
    }
}
/* localdecomp:end func_L09_003B6D38 */
