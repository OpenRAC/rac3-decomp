#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L19_003AFCB0 (src/levels/19_thran_asteroid_belt/L19_003AFB40.c). */
#include "common.h"

/* localdecomp:start func_L19_003AE060 */
#include "vu0.h"
typedef int u128_t __attribute__((mode(TI)));
extern f32 func_00388800(void *, void *);
extern f32 func_00388A28(f32, f32);
extern int moby_state_entered(u8 *);
extern int moby_substate_entered(void *a0);
extern s32 func_0037E1D8(s32);
extern s32 func_003883C8(void *);
extern s32 func_003CE740(void *, void *, s32, void *, s32);
extern s32 moby_is_triggered(void *);
extern void func_003886E8(f32 *, void *, f32);
extern void func_003BD360(void *p);
extern void func_003BDA38(u8 *a0, s32 a1, u8 *a2);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void func_003C26C8(void *);
extern void teleport_fade_start(u8 *, u8 *, u8 *, s32, s32, s32, s32, s32, s32, s32);
extern void moby_set_triggered(u8 *, s32);
extern void nav_goal_set_moby(u8 *, u8 *, u8 *);
extern void walker_set_params(u8 *a0, f32 a, f32 b, f32 c, f32 d);
extern void walker_set_path(void *, void *, s32, s32);
extern void moby_sounds_stop(void *, s32);
extern void moby_group_set_triggered(s32, s32);
f32 *func_0037E0B8(void *);                         /* extern */
f32 moby_anim_frame_number(void *);                  /* extern */
void moby_set_state(void *, s32, s32);    /* extern */
void moby_set_substate(void *, s32);         /* extern */
void ball_damage_pushed(void *, void *, s32, s32, s32, s32, f32, f32, f32);
void angle_spring(void *, f32, void *, s32, f32, f32, f32); /* extern */
s32 enemy_knockback_update(void *, void *);              /* extern */
void nav_goal_update_us(void *, void *, s32, s32); /* extern */
s32 walker_step_facing_point(void *, void *);          /* extern */
s32 walker_follow_path_by_index(void *, s32);                 /* extern */
s32 soldier_bot_path_clear_low(void *);                      /* extern */
void soldier_bot_release_fire_turn(void *);                  /* extern */
s32 soldier_may_fire(void *, void *);              /* extern */
s32 soldier_take_fire_turn(void *);                  /* extern */
s32 soldier_late_update_us(void *);                  /* extern */
s32 soldier_damage_update_us(void *);                      /* extern */
s32 soldier_pick_move_state(void *);                  /* extern */
s32 soldier_path_to_target_clear(void *, f32);             /* extern */
s32 soldier_smash_moby_ahead(void *);                  /* extern */
s32 soldier_fire_shot_us(void *);                      /* extern */
s32 soldier_explode(void *);                  /* extern */
s32 soldier_line_of_fire_clear(void *);                      /* extern */
extern u8 *area_table;
extern u8 *moby_array_base_thran_us;
extern s32 moby_group_total_thran_us;
extern u8 *D_001A73E8[];
extern u8 *cuboid_array_thran_us;
extern u8 *coll_hit_moby_thran_us[];
extern s32 moby_groups_thran_us[];
extern s32 *map_path_table_thran_us[];



static __inline__ void aim_L19(u8 *a0, u8 *p, f32 c1, f32 c2) {
    angle_spring(a0 + 0xF8, func_00388A28(*(f32 *)(p + 0x220) - *(f32 *)(a0 + 0x10), *(f32 *)(p + 0x224) - *(f32 *)(a0 + 0x14)), p + 0x390, 0, c1, c2, 0.418879062f);
}

typedef struct { u8 b[0x30]; } T30_3AFCB0;
typedef struct { u8 pad[0x10]; u128_t pos; u8 rest[0xE0]; } MobyArrayEntry;
void soldier_update_us(void *arg0) {
    vu0_v4 v10;
    vu0_v4 v20;
    s32 var_5_4;
    s32 var_5_9;
    s32 var_6;
    s32 var_7;
    f32 var_f0;
    f32 *temp_4;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f20_3;
    f32 temp_f20_4;
    s16 temp_23;
    s16 temp_2_5;
    s32 var_17;
    s32 *temp_17;
    s32 *temp_17_2;
    s32 *temp_5_4;
    s32 temp_2_3;
    s32 temp_3_5;
    s32 temp_4_3;
    s32 temp_8;
    s32 var_5;
    s32 var_5_10;
    u8 *next;
    u8 *entry;
    s32 var_5_2;
    s32 var_5_3;
    s32 var_5_5;
    s32 var_5_6;
    s32 var_5_7;
    s32 temp_2_4;
    u16 temp_3_6;
    u8 temp_16;
    u8 temp_2_2;
    u8 temp_3;
    u8 temp_3_2;
    u8 temp_3_3;
    u8 temp_3_4;
    u8 temp_3_7;
    u8 temp_5;
    u8 temp_5_2;
    u8 temp_5_3;
    u8 *temp_16_2;
    u8 *temp_16_3;
    u8 *temp_16_4;
    u8 *temp_16_5;
    u8 *temp_16_6;
    u8 *temp_19;
    u8 *temp_2;
    u8 *temp_2_6;
    u8 *temp_4_2;
    u8 *var_16;

    temp_19 = *(void* *)(arg0 + 0x68);
    temp_2 = *(void* *)(temp_19 + 0x39C);
    if (temp_2 != 0) {
        *(s32 *)(temp_2 + 0x98) = 0;
        func_003C26C8(*(void* *)(temp_19 + 0x39C));
    }
    if (soldier_damage_update_us(arg0) == 0) {
        temp_16 = *(u8 *)(arg0 + 0x95);
        switch (temp_16) {                          /* switch 1; irregular */
        case 0:
            *(s32 *)(temp_19 + 0x398) = 1;
            if (*(s16 *)(temp_19 + 0x234) == 1 || (moby_is_triggered(arg0) != 0 && func_003883C8(temp_19 + 0x3A0) != 0)) {
                temp_5 = *(u8 *)(arg0 + 0x21);
                if ((s32) temp_5 < moby_group_total_thran_us && moby_groups_thran_us[temp_5] != 0) {
                    moby_group_set_triggered(temp_5, 1);
                }
                temp_3 = *(u8 *)(arg0 + 0x20);
                if (temp_3 == 4) {
                    moby_set_state(arg0, 8, 6);
                } else if (temp_3 == 5) {
                    moby_set_state(arg0, 9, 6);
                } else if (*(s16 *)(temp_19 + 0x3A6) != 0) {
                    moby_set_state(arg0, 3, 6);
                } else if (*(s16 *)(temp_19 + 0x234) == 1) {
                    moby_set_state(arg0, 0xC, 2);
                } else {
                    moby_set_state(arg0, 0xC, 1);
                }
            }
            break;
        case 1:
            moby_set_triggered(arg0, 0);
            if (*(s16 *)(temp_19 + 0x234) == temp_16) {
                temp_5_3 = *(u8 *)(arg0 + 0x21);
                if ((s32) temp_5_3 < moby_group_total_thran_us && moby_groups_thran_us[temp_5_3] != 0) {
                    moby_group_set_triggered(temp_5_3, 1);
                }
                moby_set_state(arg0, 0xC, 2);
            }
            break;
        case 2:                                     /* switch 1 */
            moby_set_triggered(arg0, 0);
            soldier_smash_moby_ahead(arg0);
            if (*(s16 *)(temp_19 + 0x234) == 0) {
                if (*(u8 *)(arg0 + 0x20) == 0xC) {
                    moby_set_state(arg0, 6, 1);
                } else if (moby_state_entered(arg0) == 0) {
                    moby_set_substate(arg0, 1);
                    *(s32 *)(temp_19 + 0x398) = 6;
                }
            } else if (((temp_3_3 = *(u8 *)(arg0 + 0x20)) != 0x13) && (temp_3_3 != 0x19) && (func_00388800(arg0 + 0x10, temp_19 + 0x220) <= 4.0f) && (fabs_asm((*(f32 *)(arg0 + 0x18) + 1.0f) - *(f32 *)(temp_19 + 0x228)) <= 1.5f)) {
                soldier_bot_release_fire_turn(arg0);
                moby_set_state(arg0, 0x13, -1);
            }
            if (*(s32 *)(temp_19 + 0x370) != 0) {
                aim_L19(arg0, temp_19, 0.00426636031f, 0.00213318015f);
            }
            break;
        case 3:
            *(s16 *)(temp_19 + 0x3AE) = 0;
            if (moby_substate_entered(arg0) != 0) {
                soldier_bot_release_fire_turn(arg0);
                temp_5_2 = *(u8 *)(arg0 + 0x21);
                if ((s32) temp_5_2 < moby_group_total_thran_us && moby_groups_thran_us[temp_5_2] != 0) {
                    moby_group_set_triggered(temp_5_2, 1);
                }
                *(f32 *)(arg0 + 0x48) = 1.0f;
            }
            if (enemy_knockback_update(arg0, temp_19 + 0x160) & 2) {
                if (*(s16 *)(temp_19 + 0x234) == 0) {
                    moby_set_state(arg0, 6, 1);
                } else {
                    temp_3_2 = *(u8 *)(arg0 + 0x94);
                    if (temp_3_2 == 5) {
                        moby_set_state(arg0, 9, 2);
                    } else if (temp_3_2 == 1 || temp_3_2 == 4) {
                        moby_set_state(arg0, 0xC, 2);
                    } else {
                        moby_set_state(arg0, *(s32 *)(temp_19 + 0x398), 2);
                    }
                }
            }
            break;
        }
        if (*(f32 *)(temp_19 + 0x30) <= 0.0f) {
            soldier_explode(arg0);
            func_003BD360(arg0);
        } else {
            temp_2_2 = *(u8 *)(arg0 + 0x20);
            switch (temp_2_2) {                     /* switch 4 */
            case 1:                                 /* switch 4 */
                *(s16 *)(temp_19 + 0x3AE) = 0;
                if (moby_state_entered(arg0) != 0) {
                    if (*(s16 *)(temp_19 + 0x3A6) != 0) {
                        *(s32 *)(arg0 + 0x98) = 0;
                        *(u16 *)(arg0 + 0x34) = (u16) ((*(u16 *)(arg0 + 0x34) | 0x41) & 0xEFFF);
                        moby_sounds_stop(arg0, 1);
                    }
                    func_003BE4F0(arg0, 0, 0, 10);
                }
                if (*(u8 *)(arg0 + 0x60) & 2) {
                    if (func_0037E1D8(300) == 0) {
                        func_003BE4F0(arg0, 1, 0, 0);
                    } else {
                        func_003BE4F0(arg0, 0, 0, 0);
                    }
                }
                break;
            case 2:                                 /* switch 4 */
                temp_16_2 = moby_array_base_thran_us + (*(s32 *)(temp_19 + 0x37C) << 8);
                *(s16 *)(temp_19 + 0x3AE) = 0;
                temp_4 = func_0037E0B8(temp_16_2);
                if ((temp_16_2 == 0) || (temp_3_4 = *(u8 *)(temp_16_2 + 0x20), (temp_3_4 == 0xFE)) || (temp_3_4 == 0xFD) || ((temp_4 != 0) && (*temp_4 <= 0.0f)) || ((*(s16 *)(temp_16_2 + 0xAA) == 0x1AB8) && (*(u8 *)(temp_16_2 + 0x95) == 5))) {
                    *(u128_t *)(temp_19 + 0x340) = ((MobyArrayEntry *)moby_array_base_thran_us)[*(s32 *)(temp_19 + 0x37C)].pos;
                    temp_3_5 = *(s32 *)(temp_19 + 0x388) - 1;
                    *(s32 *)(temp_19 + 0x388) = temp_3_5;
                    if (temp_3_5 == 0) {
                        *(s32 *)(temp_19 + 0x37C) = -1;
                        moby_set_state(arg0, 1, 0);
                        moby_set_triggered(arg0, 1);
                        teleport_fade_start(arg0, arg0 + 0x10, arg0 + 0xF0, 0, 2, 3, 45, 45, 0xFF8040, 0x8F1010);
                    }
                }
                break;
            case 3:                                 /* switch 4 */
                *(s16 *)(temp_19 + 0x3AE) = 0;
                temp_2_3 = *(s32 *)(temp_19 + 0x388) - 1;
                *(s32 *)(temp_19 + 0x388) = temp_2_3;
                if (temp_2_3 == 0) {
                    if (*(s16 *)(temp_19 + 0x234) == 1) {
                        moby_set_state(arg0, 0xC, 2);
                    } else {
                        moby_set_state(arg0, 6, 1);
                    }
                    moby_set_triggered(arg0, 1);
                    teleport_fade_start(arg0, arg0 + 0x10, arg0 + 0xF0, 0, 2, 3, 45, 45, 0xFF8040, 0x8F1010);
                    *(s16 *)(temp_19 + 0x3A6) = 0;
                }
                break;
            case 4:                                 /* switch 4 */
                *(s16 *)(temp_19 + 0x3AE) = 0;
                if (moby_state_entered(arg0) != 0) {
                    func_003BE4F0(arg0, 2, 0, 30);
                }
                if (*(u8 *)(arg0 + 0x60) & 2) {
                    if (*(s16 *)(temp_19 + 0x37A) != 0 && *(u16 *)(arg0 + 0x96) >= 481U && (func_0037E1D8(10) == 0 || *(u16 *)(arg0 + 0x96) >= 1201U)) {
                        func_003BE4F0(arg0, 1, 0, 20);
                        *(u16 *)(arg0 + 0x96) = 0U;
                    } else {
                        func_003BE4F0(arg0, 2, 0, 30);
                    }
                }
                break;
            case 5:                                 /* switch 4 */
                *(s16 *)(temp_19 + 0x3AE) = 0;
                *(f32 *)(temp_19 + 0x1B8) = 2.0f;
                *(s32 *)(arg0 + 0x98) = 0;
                *(u16 *)(arg0 + 0x34) = (u16) (*(u16 *)(arg0 + 0x34) & 0xEFFF);
                if (moby_state_entered(arg0) != 0) {
                    func_003BE4F0(arg0, 3, 0, 0);
                    *(u128_t *)(temp_19 + 0x340) = *(u128_t *)(arg0 + 0x10);
                    *(f32 *)(temp_19 + 0x34C) = 0.0f;
                    *(s32 *)(arg0 + 0x48) = 0;
                    *(f32 *)(arg0 + 0x18) = (f32) (*(f32 *)(arg0 + 0x18) - 4.0f);
                }
                break;
            case 6:                                 /* switch 4 */
                *(s16 *)(temp_19 + 0x3AE) = 0;
                if (moby_state_entered(arg0) != 0) {
                    *(u16 *)(temp_19 + 0x394) = 1200U;
                    func_003BE4F0(arg0, 1, 0, 10);
                }
                temp_2_4 = *(u16 *)(temp_19 + 0x394) - 1;
                *(u16 *)(temp_19 + 0x394) = temp_2_4;
                if ((temp_2_4 << 0x10) == 0) {
                    if (*(s16 *)(temp_19 + 0x3AA) != 0) {
                        moby_set_state(arg0, 4, 0);
                    } else {
                        moby_set_state(arg0, 1, 0);
                    }
                }
                break;
            case 8:                                 /* switch 4 */
                *(s16 *)(temp_19 + 0x3AE) = 0;
                if ((moby_state_entered(arg0) != 0) && (*(u8 *)(arg0 + 0x42) == 2)) {
                    func_003BE4F0(arg0, 3, 0, 0);
                    *(f32 *)(arg0 + 0x48) = 0.75f;
                }
                if (*(u8 *)(arg0 + 0x60) & 2) {
                    moby_set_state(arg0, 0xC, 2);
                    *(f32 *)(arg0 + 0x48) = 1.0f;
                }
                break;
            case 9:                                 /* switch 4 */
                *(s16 *)(temp_19 + 0x3AE) = 0;
                if (moby_state_entered(arg0) != 0) {
                    temp_4_2 = *(void* *)(arg0 + 0x24);
                    temp_3_6 = *(u16 *)(arg0 + 0x34) & 0xFFBE;
                    *(u16 *)(arg0 + 0x34) = temp_3_6;
                    *(u16 *)(arg0 + 0x34) = (u16) (temp_3_6 | (*(u16 *)(temp_4_2 + 0x44) & 0x1000));
                    *(s32 *)(arg0 + 0x98) = (s32) *(s32 *)(temp_4_2 + 0x10);
                    *(f32 *)(arg0 + 0x48) = 1.0f;
                    *(f32 *)(temp_19 + 0x34C) = 0.0f;
                }
                temp_f1 = *(f32 *)(temp_19 + 0x34C) + 0.016666668f;
                *(f32 *)(temp_19 + 0x34C) = temp_f1;
                *(f32 *)(arg0 + 0x18) = (f32) ((*(f32 *)(temp_19 + 0x348) - 4.0f) + (temp_f1 * temp_f1 * 18.3f));
                if ((u16) *(u16 *)(arg0 + 0x96) >= 27U) {
                    moby_set_state(arg0, 0xA, -1);
                    *(f32 *)(temp_19 + 0x34C) = 0.0f;
                }
                break;
            case 10:                                /* switch 4 */
                *(s16 *)(temp_19 + 0x3AE) = 0;
                if (moby_state_entered(arg0) != 0) {
                    *(s32 *)(arg0 + 0x98) = *(s32 *)(*(u8 **)(arg0 + 0x24) + 0x10);
                    *(u16 *)(arg0 + 0x34) = (u16) (*(u16 *)(arg0 + 0x34) | 0x1000);
                    func_003BE4F0(arg0, 4, 0, 10);
                }
                temp_f20 = *(f32 *)(temp_19 + 0x34C) + 0.016666668f;
                *(f32 *)(temp_19 + 0x34C) = temp_f20;
                func_003886E8(&v10.x, arg0 + 0xC0, temp_f20 * 0.0f);
                vec_add_ba(arg0 + 0x10, &v10, temp_19 + 0x340);
                temp_f0 = *(f32 *)(arg0 + 0x18) + ((15.0f - (temp_f20 * 25.0f)) * temp_f20);
                *(f32 *)(arg0 + 0x18) = temp_f0;
                temp_f1_2 = *(f32 *)(temp_19 + 0x348);
                if (temp_f0 <= temp_f1_2) {
                    *(f32 *)(arg0 + 0x18) = temp_f1_2;
                    moby_set_state(arg0, 0xB, -1);
                }
                break;
            case 11:                                /* switch 4 */
                *(s16 *)(temp_19 + 0x3AE) = 0;
                if (moby_state_entered(arg0) != 0) {
                    *(f32 *)(temp_19 + 0x1B8) = 1.0f;
                    func_003BE4F0(arg0, 5, 0, 0);
                }
                if (*(u8 *)(arg0 + 0x60) & 2) {
                    moby_set_state(arg0, 0xC, 2);
                }
                break;
            case 12:                                /* switch 4 */
                *(s16 *)(temp_19 + 0x3AE) = 0;
                if (*(s32 *)(temp_19 + 0x364) != -1) {
                    moby_set_state(arg0, 0xD, -1);
                } else {
                    soldier_pick_move_state(arg0);
                }
                break;
            case 13:                                /* switch 4 */
                if (moby_state_entered(arg0) != 0) {
                    *(s32 *)(temp_19 + 0x398) = 0xD;
                    func_003BE4F0(arg0, 0, 0, 15);
                    if (*(s16 *)(temp_19 + 0x378) != 0) {
                        temp_5_4 = map_path_table_thran_us[*(s32 *)(temp_19 + 0x364)];
                        walker_set_path(arg0, temp_5_4, *temp_5_4 - 1, 0);
                        *(s16 *)(temp_19 + 0x378) = 0;
                    }
                }
                *(s16 *)(temp_19 + 0x3AE) = 1;
                if (walker_follow_path_by_index(arg0, *(s32 *)(temp_19 + 0x364)) != 0) {
                    *(s16 *)(temp_19 + 0x378) = 1;
                    *(s32 *)(temp_19 + 0x364) = -1;
                    soldier_pick_move_state(arg0);
                }
                break;
            case 16:                                /* switch 4 */
                if (moby_state_entered(arg0) != 0) {
                    *(s32 *)(temp_19 + 0x398) = 0x10;
                    func_003BE4F0(arg0, 0, 0, 15);
                    if (*(s16 *)(temp_19 + 0x378) != 0) {
                        temp_16_3 = arg0 + 0x10;
                        temp_17 = map_path_table_thran_us[*(s32 *)(temp_19 + 0x360)];
                        temp_f20_2 = func_00388800(temp_16_3, temp_17 + 4);
                        if (func_00388800(temp_16_3, temp_17 + (*temp_17 << 2)) < temp_f20_2) {
                            walker_set_path(arg0, temp_17, 0, *temp_17 - 1);
                        } else {
                            walker_set_path(arg0, temp_17, *temp_17 - 1, 0);
                        }
                    }
                    *(s16 *)(temp_19 + 0x378) = 0;
                }
                *(s16 *)(temp_19 + 0x3AE) = 1;
                if (walker_follow_path_by_index(arg0, *(s32 *)(temp_19 + 0x360)) != 0) {
                    moby_set_state(arg0, 0xF, -1);
                    *(s16 *)(temp_19 + 0x378) = 1;
                }
                break;
            case 15:                                /* switch 4 */
                if (soldier_may_fire(arg0, temp_19) != 0) {
                    soldier_take_fire_turn(arg0);
                    moby_set_state(arg0, 0xE, -1);
                } else {
                    if (moby_state_entered(arg0) != 0) {
                        func_003BE4F0(arg0, 6, 0, 10);
                    }
                    aim_L19(arg0, temp_19, 0.0139626348f, 0.00426636031f);
                }
                break;
            case 14:                                /* switch 4 */
                if (moby_state_entered(arg0) != 0) {
                    *(s32 *)(temp_19 + 0x398) = 0xE;
                    func_003BE4F0(arg0, 0, 0, 15);
                    if (*(s16 *)(temp_19 + 0x378) != 0) {
                        temp_16_4 = arg0 + 0x10;
                        temp_17_2 = map_path_table_thran_us[*(s32 *)(temp_19 + 0x360)];
                        temp_f20_3 = func_00388800(temp_16_4, temp_17_2 + 4);
                        if (func_00388800(temp_16_4, temp_17_2 + (*temp_17_2 << 2)) < temp_f20_3) {
                            walker_set_path(arg0, temp_17_2, 0, *temp_17_2 - 1);
                        } else {
                            walker_set_path(arg0, temp_17_2, *temp_17_2 - 1, 0);
                        }
                    }
                    *(s16 *)(temp_19 + 0x378) = 0;
                }
                *(s16 *)(temp_19 + 0x3AE) = 1;
                if (walker_follow_path_by_index(arg0, *(s32 *)(temp_19 + 0x360)) != 0) {
                    if (*(s16 *)(temp_19 + 0x3AC) != 0) {
                        *(s32 *)(temp_19 + 0x398) = 0x10;
                    }
                    *(s16 *)(temp_19 + 0x378) = 1;
                    moby_set_state(arg0, 0x14, -1);
                }
                break;
            case 17:                                /* switch 4 */
                if (moby_state_entered(arg0) != 0) {
                    *(s32 *)(temp_19 + 0x398) = 0x11;
                    func_003BE4F0(arg0, 0, 0, 15);
                }
                *(s16 *)(temp_19 + 0x3AE) = 0;
                temp_16_5 = temp_19 + 0x340;
                if (func_00388800(arg0 + 0x10, temp_16_5) < 1.0f) {
                    moby_set_state(arg0, 0x14, -1);
                } else {
                    walker_step_facing_point(arg0, temp_16_5);
                }
                break;
            case 18:
                if (moby_state_entered(arg0) != 0) {
                    *(s32 *)(temp_19 + 0x398) = 0x12;
                    func_003BE4F0(arg0, 0, 0, 15);
                    if (*(u8 *)(arg0 + 0x94) != 0x1D) {
                        var_17 = 0;
                        *(u128_t *)(temp_19 + 0x340) = *(u128_t *)(temp_19 + 0x220);
                        temp_23 = *(s16 *)(temp_19 + 0x380);
                        while (entry = area_table + *(s32 *)(temp_19 + 0x36C) * 0x30, var_17 < *(s16 *)(entry + 0x32)) {
                                if (var_17 != temp_23) {
                                    temp_16_6 = cuboid_array_thran_us + (*(s32 *)(*(u8 **)(area_table + *(s32 *)(temp_19 + 0x36C) * 0x30 + 0x40) + var_17 * 4) << 7);
                                    temp_f20_4 = func_00388800(temp_16_6 + 0x30, temp_19 + 0x220);
                                    if (func_00388800(temp_19 + 0x340, temp_19 + 0x220) < temp_f20_4) {
                                        *(u128_t *)(temp_19 + 0x340) = *(u128_t *)(temp_16_6 + 0x30);
                                        *(s16 *)(temp_19 + 0x380) = var_17;
                                    }
                                }
                            var_17 += 1;
                        }
                    }
                }
                *(s16 *)(temp_19 + 0x3AE) = 1;
                if (func_00388800((arg0 + 0x10), (temp_19 + 0x340)) < 1.0f) {
                    moby_set_state(arg0, 0x14, -1);
                } else {
                    walker_step_facing_point(arg0, (temp_19 + 0x340));
                }
                break;
            case 20:                                /* switch 4 */
                *(s16 *)(temp_19 + 0x3AE) = 0;
                if (moby_state_entered(arg0) != 0) {
                    *(s16 *)(temp_19 + 0x396) = 0;
                    func_003BE4F0(arg0, 8, 0, 10);
                }
                if ((*(u8 *)(arg0 + 0x43) == 8) && (soldier_bot_path_clear_low(arg0) == 0)) {
                    func_003BE4F0(arg0, 6, 0, 10);
                }
                aim_L19(arg0, temp_19, 0.0139626348f, 0.00426636031f);
                if ((soldier_may_fire(arg0, temp_19) != 0) && (*(u8 *)(arg0 + 0x60) & 2)) {
                    soldier_take_fire_turn(arg0);
                    if (*(u8 *)(arg0 + 0x43) == 6) {
                        moby_set_state(arg0, 0x16, -1);
                    } else {
                        moby_set_state(arg0, 0x17, -1);
                    }
                }
                break;
            case 22:                                /* switch 4 */
                *(s16 *)(temp_19 + 0x3AE) = 0;
                if (moby_state_entered(arg0) != 0) {
                    func_003BE4F0(arg0, 8, 0, 10);
                    *(f32 *)(arg0 + 0x48) = 10.0f;
                }
                aim_L19(arg0, temp_19, 0.0139626348f, 0.00426636031f);
                if (*(u8 *)(arg0 + 0x60) & 2) {
                    moby_set_state(arg0, 0x17, -1);
                    *(f32 *)(arg0 + 0x48) = 1.0f;
                }
                break;
            case 26:                                /* switch 4 */
                *(s16 *)(temp_19 + 0x3AE) = 0;
                if (moby_state_entered(arg0) != 0) {
                    *(s32 *)(temp_19 + 0x38C) = (s32) *(s32 *)(temp_19 + 0x384);
                    func_003BE4F0(arg0, 0xA, 0, 0);
                    *(f32 *)(arg0 + 0x48) = 1.0f;
                }
                if (*(u8 *)(arg0 + 0x60) & 2) {
                    moby_set_state(arg0, 0x18, -1);
                }
                break;
            case 23:                                /* switch 4 */
                *(s16 *)(temp_19 + 0x3AE) = 0;
                if (moby_state_entered(arg0) != 0) {
                    if (soldier_line_of_fire_clear(arg0) == 0) {
                        soldier_bot_release_fire_turn(arg0);
                        *(s32 *)(temp_19 + 0x38C) = (s32) *(s32 *)(temp_19 + 0x384);
                        moby_set_state(arg0, 0x18, -1);
                    }
                    if (*(s16 *)(temp_19 + 0x396) == 0) {
                        soldier_voice_line_us(arg0, 1);
                    }
                    temp_8 = *(u16 *)(temp_19 + 0x396) + 1;
                    *(s16 *)(temp_19 + 0x396) = temp_8;
                    if ((s16)temp_8 >= 4) {
                        func_003BE4F0(arg0, 8, 0, 10);
                        *(f32 *)(arg0 + 0x48) = 2.0f;
                    } else {
                        func_003BE4F0(arg0, 9, 0, 0);
                        *(f32 *)(arg0 + 0x48) = 2.0f;
                    }
                }
                temp_2_6 = D_001A73E8[0];
                var_5_9 = 5;
                while (temp_2_6 != 0) {
                    next = *(u8 **)(temp_2_6 + 0xB8);
                    if (next == temp_2_6) {
                        break;
                    }
                    var_5_9 -= 1;
                    if (var_5_9 == 0) {
                        break;
                    }
                    if (temp_2_6 == arg0) {
                        moby_set_state(arg0, 0x1B, -1);
                        break;
                    }
                    temp_2_6 = next;
                }
                if (*(u8 *)(arg0 + 0x20) != 0x1B) {
                    aim_L19(arg0, temp_19, 0.00426636031f, 0.00213318015f);
                    if (*(s16 *)(temp_19 + 0x396) < 4 && soldier_fire_shot_us(arg0) == 0) {
                        *(s16 *)(temp_19 + 0x396) = 4;
                        moby_set_state(arg0, 0x17, -1);
                    } else if (*(u8 *)(arg0 + 0x60) & 2) {
                        if (*(s16 *)(temp_19 + 0x396) >= 4) {
                            moby_set_state(arg0, 0x1A, -1);
                        } else {
                            moby_set_state(arg0, 0x17, -1);
                        }
                    }
                }
                break;
            case 27:                                /* switch 4 */
                *(s16 *)(temp_19 + 0x3AE) = 0;
                if (moby_state_entered(arg0) != 0) {
                    *(s32 *)(temp_19 + 0x38C) = (s32) *(s32 *)(temp_19 + 0x384);
                    *(f32 *)(arg0 + 0x48) = 1.0f;
                    func_003BE4F0(arg0, 0xB, 0, 0);
                    soldier_voice_line_us(arg0, 2);
                }
                if (*(u8 *)(arg0 + 0x60) & 2) {
                    moby_set_state(arg0, 0x18, -1);
                }
                break;
            case 24:                                /* switch 4 */
                *(s16 *)(temp_19 + 0x3AE) = 0;
                soldier_bot_release_fire_turn(arg0);
                *(f32 *)(arg0 + 0x48) = 1.0f;
                moby_set_state(arg0, *(s32 *)(temp_19 + 0x398), -1);
                break;
            case 19:                                /* switch 4 */
                if (moby_state_entered(arg0) != 0) {
                    func_003BE4F0(arg0, 0, 0, 15);
                    nav_goal_set_moby(arg0, *(s32 *)(temp_19 + 0x230), temp_19 + 0x240);
                }
                *(s16 *)(temp_19 + 0x3AE) = 1;
                nav_goal_update_us(arg0, temp_19 + 0x240, 0, 0);
                walker_step_facing_point(arg0, temp_19 + 0x240);
                if ((func_00388800(arg0 + 0x10, temp_19 + 0x220) <= 4.0f) && (fabs_asm((*(f32 *)(arg0 + 0x18) + 1.0f) - *(f32 *)(temp_19 + 0x228)) <= 1.5f)) {
                    moby_set_state(arg0, 0x19, -1);
                }
                break;
            case 25:
                *(s16 *)(temp_19 + 0x3AE) = 0;
                if (moby_state_entered(arg0) != 0) {
                    func_003BE4F0(arg0, 7, 0, 10);
                    soldier_voice_line_us(arg0, 1);
                }
                aim_L19(arg0, temp_19, 0.00426636031f, 0.00213318015f);
                temp_f1_3 = (f32) (s32) moby_anim_frame_number(arg0);
                if (temp_f1_3 >= 13.0f && temp_f1_3 <= 15.0f) {
                    func_003BDA38(arg0, 3, &v10);
                    vec_sub_ba(&v10, &v10, arg0 + 0x10);
                    func_003886E8(&v10.x, &v10, 0.6f);
                    vec_add_ab(&v10, &v10, arg0 + 0x10);
                    v10.z += 0.3f;
                    ball_damage_pushed(arg0, &v10, (*(u8 *)(temp_19 + 0x5F) != 0) ? 0x10001 : 1, 0, 1, 0, 1.4f, (f32) *(u8 *)(temp_19 + 0x45), 2.4f);
                }
                if (D_001A73E8[0] == arg0) {
                    soldier_voice_line_us(arg0, 2);
                }
                if (*(u8 *)(arg0 + 0x60) & 2) {
                    moby_set_state(arg0, *(s32 *)(temp_19 + 0x398), -1);
                }
                break;
            case 30:                                /* switch 4 */
                if (moby_state_entered(arg0) != 0) {
                    walker_set_params(arg0, 0.00833333377f, 0.0250000022f, 9.69627363e-05f, 0.0837758109f);
                    func_003BE4F0(arg0, 0xE, 0, 10);
                }
                if (*(u8 *)(arg0 + 0x60) & 2) {
                    func_003BE4F0(arg0, 0xF, 0, 200);
                    *(f32 *)(arg0 + 0x48) = 100.0f;
                    moby_set_state(arg0, 0x1F, -1);
                }
                break;
            case 31:                                /* switch 4 */
                if ((moby_state_entered(arg0) != 0) && ((u32) (*(u8 *)(arg0 + 0x42) - 0xE) >= 2U)) {
                    temp_3_7 = *(u8 *)(arg0 + 0x43);
                    if (temp_3_7 != 0xF) {
                        if (temp_3_7 != 0xE) {
                        func_003BE4F0(arg0, 0xF, 0, 10);
                        *(f32 *)(arg0 + 0x48) = 2.0f;
                        }
                    }
                }
                if ((*(u8 *)(arg0 + 0x60) & 2) && (*(s16 *)(temp_19 + 0x234) == 1)) {
                    *(f32 *)(arg0 + 0x48) = 1.0f;
                    moby_set_state(arg0, 0x20, -1);
                }
                break;
            case 32:
                if (moby_state_entered(arg0) != 0) {
                    func_003BE4F0(arg0, 0x10, 0, 10);
                    nav_goal_set_moby(arg0, *(s32 *)(temp_19 + 0x230), temp_19 + 0x240);
                }
                if (*(s16 *)(temp_19 + 0x234) == 0) {
                    func_003BE4F0(arg0, 0xF, 0, 10);
                    moby_set_state(arg0, 0x1F, -1);
                }
                {
                vu0_v4 *a = &v10;
                vu0_v4 *b = &v20;
                *(u128_t *)a = *(u128_t *)(arg0 + 0x10);
                v10.z += 0.1f;
                func_003886E8(&b->x, arg0 + 0xC0, 1.0f);
                vec_add_ab(b, b, a);
                if (func_003CE740(a, b, 16, arg0, 0) != 0) {
                    if (coll_hit_moby_thran_us[0] != 0 && *(s16 *)(coll_hit_moby_thran_us[0] + 0xAA) == 0x1D61) {
                        *(f32 *)(arg0 + 0x18) += 0.016666668f;
                    }
                }
                }
                var_16 = temp_19 + 0x220;
                walker_step_facing_point(arg0, var_16);
                if (func_00388800(arg0 + 0x10, var_16) <= 2.8f && fabs_asm((*(f32 *)(arg0 + 0x18) + 1.0f) - *(f32 *)(temp_19 + 0x228)) <= 1.5f && soldier_path_to_target_clear(arg0, 0.2f) != 0) {
                    moby_set_state(arg0, 0x21, -1);
                }
                break;
            case 33:
                if (moby_state_entered(arg0) != 0) {
                    soldier_voice_line_us(arg0, 1);
                    func_003BE4F0(arg0, 0x11, 0, 10);
                }
                aim_L19(arg0, temp_19, 0.00426636031f, 0.00213318015f);
                temp_f1_4 = (f32) (s32) moby_anim_frame_number(arg0);
                if (temp_f1_4 >= 9.0f && temp_f1_4 <= 13.0f) {
                    func_003BDA38(arg0, 2, &v10);
                    vec_sub_ba(&v20, &v10, arg0 + 0x10);
                    func_003886E8(&v20.x, &v20, 0.7f);
                    vec_add_ab(&v10, &v20, arg0 + 0x10);
                    ball_damage_pushed(arg0, &v10, 1, 0, 1, 0, 0.8f, (f32) *(u8 *)(temp_19 + 0x45), 2.4f);
                }
                if (D_001A73E8[0] == arg0) {
                    soldier_voice_line_us(arg0, 2);
                }
                if (*(u8 *)(arg0 + 0x60) & 2) {
                    moby_set_state(arg0, 0x1F, -1);
                }
                break;
            }
            soldier_late_update_us(arg0);
        }
    }
}
/* localdecomp:end func_L19_003AE060 */
