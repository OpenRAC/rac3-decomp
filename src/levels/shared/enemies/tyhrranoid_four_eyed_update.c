#include "common.h"
#include "names/levels/data_16.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_16.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/enemies/tyhrranoid_four_eyed_update.h"
#include "vu0.h"

typedef struct {
    void (*f0)(void *);
    void (*f4)(void *);
} TakeoverClassVtable;

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4;
typedef struct TyhrranoidMobyClass {
    u8 pad0[0x10];
    s32 h10;
    u8 pad14[0x10];
    f32 f24;
    u8 pad28[0x1C];
    u16 h44;
} TyhrranoidMobyClass;
typedef struct TyhrranoidFourEyedVars {
    u8 pad0[0x30];
    f32 f30;
    s16 h34;
    u8 pad36[0xE];
    u8 b44;
    u8 b45;
    u8 b46;
    u8 pad47[0x18];
    u8 b5F;
    u8 pad60[0xD0];
    f32 tx;
    f32 ty;
    u8 pad138[0x44];
    f32 f17C;
    u8 pad180[0x8];
    s32 w188;
    u8 pad18C[0x78];
    f32 f204;
    u8 pad208[0xC];
    s32 *path;
    s16 h218;
    s16 h21A;
    u8 pad21C[0x164];
    s32 w380;
    s32 w384;
    s32 w388;
    s32 w38C;
    s32 w390;
    s32 w394;
    u8 pad398[0x8];
    f32 f3A0;
    f32 f3A4;
    s16 h3A8;
    u8 pad3AA[0x1];
    u8 b3AB;
    u8 pad3AC[0x1];
    u8 b3AD;
    u8 b3AE;
    u8 b3AF;
    u8 pad3B0[0x8];
    f32 *tgt;
    s16 t3BC;
    s16 t3BE;
    u8 pad3C0[0x4];
    f32 f3C4;
    f32 f3C8;
    s32 w3CC;
    u8 pad3D0[0xC];
    f32 f3DC;
    u8 pad3E0[0xC];
    s32 w3EC;
} __attribute__((aligned(8))) TyhrranoidFourEyedVars;
typedef struct TyhrranoidFourEyedMoby {
    u8 pad0[0x10];
    V4 pos;
    u8 state;
    u8 pad21[0x2];
    u8 alpha;
    struct TyhrranoidMobyClass *cls;
    u8 pad28[0x4];
    f32 scale;
    u8 pad30[0x4];
    u16 flags;
    u8 pad36[0xC];
    u8 anim;
    u8 anim2;
    u8 pad44[0x4];
    f32 f48;
    u8 pad4C[0x14];
    u8 b60;
    u8 pad61[0x7];
    struct TyhrranoidFourEyedVars *pv;
    u8 pad6C[0x28];
    u8 prev;
    u8 b95;
    u16 h96;
    s32 w98;
    u8 pad9C[0xE];
    u16 hAA;
    u8 padAC[0x14];
    V4 vel;
    u8 padD0[0x20];
    f32 fF0;
    f32 fF4;
    f32 fF8;
} TyhrranoidFourEyedMoby;
typedef struct { u8 pad0[0x18]; u8 b18; u8 b19; u16 h1A; u8 pad1C[0x14]; } TyhrranoidDamageInfo;

/* localdecomp:start func_L13_003ABD48 */
extern s32 level_current_holostar_sda;
__asm__(".extern D_001D545C_sda, 4");
extern s32 level_current_003ABD48;
__asm__(".extern D_001D545C_003ABD48, 16");
extern u8 D_0014275C_003ABD48[];
extern u8 annihilation_alt_scale_flag[];
extern s32 game_mode_current;
__asm__(".extern D_L16_001D6694, 4");
extern s32 D_L16_001DF014;
__asm__(".extern D_L16_001DF014, 4");
extern f32 tyhrranoid_health_scale_override;
__asm__(".extern D_L16_001DAA30, 4");
extern f32 tyhrranoid_damage_scale_override;
__asm__(".extern D_L16_001DAA38, 4");
extern f32 tyhrranoid_path_max_speed;
__asm__(".extern D_L16_001DEF70, 4");
extern f32 tyhrranoid_path_acceleration;
__asm__(".extern D_L16_001DEF74, 4");
extern f32 tyhrranoid_path_deceleration;
__asm__(".extern D_L16_001DEF78, 4");
extern f32 tyhrranoid_patrol_max_speed;
__asm__(".extern D_L16_001DEF88, 4");
extern f32 tyhrranoid_patrol_acceleration;
__asm__(".extern D_L16_001DEF8C, 4");
extern f32 tyhrranoid_landed_turn_rate;
__asm__(".extern D_L16_001DEFA0, 4");
extern f32 tyhrranoid_landed_turn_acceleration;
__asm__(".extern D_L16_001DEFA4, 4");
extern f32 tyhrranoid_landed_turn_deceleration;
__asm__(".extern D_L16_001DEFA8, 4");
extern f32 tyhrranoid_face_target_angle;
__asm__(".extern D_L16_001DEFB0, 4");
extern f32 D_L16_001DEFB4;
__asm__(".extern D_L16_001DEFB4, 4");
extern f32 tyhrranoid_turn_anim_speed;
__asm__(".extern D_L16_001DEFB8, 4");
extern f32 tyhrranoid_timer_random_fraction;
__asm__(".extern D_L16_001DEFD0, 4");
extern s32 tyhrranoid_idle_fidget_frames;
__asm__(".extern D_L16_001DEFD4, 4");
extern s32 tyhrranoid_wait_frames;
__asm__(".extern D_L16_001DEFD8, 4");
extern s32 tyhrranoid_wait_fidget_frames;
__asm__(".extern D_L16_001DEFDC, 4");
extern s32 tyhrranoid_aim_hold_frames;
__asm__(".extern D_L16_001DEFE0, 4");
extern u16 tyhrranoid_fire_frames;
__asm__(".extern D_L16_001DEFE4, 4");
extern s32 D_L16_001DEFE8;
__asm__(".extern D_L16_001DEFE8, 4");
extern f32 tyhrranoid_appear_scale_rate;
__asm__(".extern D_L16_001DF008, 4");
extern f32 tyhrranoid_appear_fade_rate;
__asm__(".extern D_L16_001DF00C, 4");
extern s32 tyhrranoid_appear_frames;
__asm__(".extern D_L16_001DF010, 4");
extern f32 tyhrranoid_health_scale_by_level[];
extern f32 tyhrranoid_damage_scale_by_level[];
extern s32 *path_table[];
extern s32 zero_vector;

extern s32 rand_below(s32);
extern s32 timer_tick_short(s16 *);
extern void vec_scale(f32, void *, void *);
extern f32 vec_distance_xy(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern void moby_joint_matrix(TyhrranoidFourEyedMoby *, s32, void *);
extern void moby_point_position(TyhrranoidFourEyedMoby *, s32, void *);
extern void moby_anim_blend(u8 *, s32, s32, s32);
extern f32 raycast_down_height_front(f32, void *, s32, s32);
extern void ball_damage(f32, void *, s32, TyhrranoidFourEyedMoby *, void *);
extern void death_list_add(TyhrranoidFourEyedMoby *, s32, void *);
extern s32 challenge_mode_active(void);
extern f32 moby_anim_frame_number(TyhrranoidFourEyedMoby *);
extern void moby_set_state(u8 *, s32, s32);
extern void moby_class_change(TyhrranoidFourEyedMoby *, s32, s32);
extern void damage_info_fill(void *, TyhrranoidFourEyedMoby *, s32, f32, void *);
extern s32 anim_frame_reached(f32, TyhrranoidFourEyedMoby *);
extern void moby_gravity_up(TyhrranoidFourEyedMoby *, void *, s32);
extern void matrix_align_to_down(void *, void *, s32);
extern s32 enemy_knockback_update(TyhrranoidFourEyedMoby *, void *);
extern s32 moby_state_entered(TyhrranoidFourEyedMoby *);
extern s32 walker_step_facing_point(TyhrranoidFourEyedMoby *, void *);
extern s32 walker_step_in_place(TyhrranoidFourEyedMoby *);
extern void walker_step_in_place_yaw(f32, TyhrranoidFourEyedMoby *);
extern void walker_turn_towards(f32, TyhrranoidFourEyedMoby *);
extern void walker_set_params(f32, f32, f32, f32, TyhrranoidFourEyedMoby *);
extern s32 walker_follow_path_by_index(TyhrranoidFourEyedMoby *, s32);
extern void walker_set_path(TyhrranoidFourEyedMoby *, s32 *, s32, s32);
extern void moby_sounds_stop(TyhrranoidFourEyedMoby *, s32);
extern s32 game_mode_in_cutscene(void);
extern s16 path_nearest_point(void *, s32 *, s32);
extern void tyhrranoid_reset(u8 *, u8 *);
extern s32 tyhrranoid_init(TyhrranoidFourEyedMoby *);
extern s32 tyhrranoid_four_eyed_perceive(TyhrranoidFourEyedMoby *);
extern void tyhrranoid_die(TyhrranoidFourEyedMoby *);
extern void tyhrranoid_remove(u8 *, s32);
extern void tyhrranoid_remove_full(u8 *);
extern void tyhrranoid_path_or_attack(u8 *);
extern void tyhrranoid_start_attack(u8 *);
extern void tyhrranoid_path_or_engage(TyhrranoidFourEyedMoby *);
extern void tyhrranoid_start_engage(u8 *);
extern void tyhrranoid_choose_attack(u8 *);
extern void tyhrranoid_start_move_seq2(void *);
extern void tyhrranoid_start_move_seq3(void *);
extern void tyhrranoid_hover(TyhrranoidFourEyedMoby *);
extern s32 tyhrranoid_fly_to_point(TyhrranoidFourEyedMoby *, void *);
extern s32 tyhrranoid_fly_path(TyhrranoidFourEyedMoby *, s32);
extern void walker_set_speed_params(u8 *, f32, f32, f32);
extern void walker_set_turn_params(void *, f32, f32, f32);
extern f32 *tyhrranoid_pick_spot(TyhrranoidFourEyedMoby *, s32, s32);
extern s32 tyhrranoid_can_engage(u8 *);
extern void tyhrranoid_aim_joint(TyhrranoidFourEyedMoby *);
extern void tyhrranoid_four_eyed_volley_fire(TyhrranoidFourEyedMoby *);
extern void tyhrranoid_four_eyed_melee_hit(TyhrranoidFourEyedMoby *);
extern void tyhrranoid_four_eyed_shot_spawn(TyhrranoidFourEyedMoby *, void *, void *, s32, s32);

#define FRAMES(x) (((x) * 5 + 2) / 6)
#define RFRAMES(t) (FRAMES(t) + func_00382468(FRAMES((f32)(t) * D_L16_001DEFD0)))
#define DEG 0.017453292f

/* Update of the class 0x1B39 Tyhrranoid, flying with what is probably a jetpack or on foot: a
   state machine for waiting, path following, moving to attack spots, shooting, melee, retreating
   and appearing. */
void tyhrranoid_four_eyed_update(TyhrranoidFourEyedMoby *moby) {
    TyhrranoidFourEyedVars *pvars = moby->pv;
    V4 scratch[4];
    V4 d;

    if (moby->state == 0 && tyhrranoid_init(moby) == 0) {
        return;
    }
    if (tyhrranoid_four_eyed_perceive(moby) == 0) {
        tyhrranoid_remove((u8 *)moby, 1);
        return;
    }
    if (game_mode_current == 2) {
        if (((u8)moby->flags ^ 1) & 1) {
            moby->w98 = 0;
            moby->flags = (moby->flags | 0x41) & 0xEFFF;
            moby_sounds_stop(moby, 1);
            pvars->w3EC = 1;
        }
        return;
    }
    if (pvars->w3EC != 0) {
        TyhrranoidMobyClass *c = moby->cls;
        moby->flags &= 0xFFBE;
        moby->flags |= c->h44 & 0x1000;
        moby->w98 = c->h10;
        pvars->w3EC = 0;
    }
    if ((D_L16_001DF014 != 0 || D_0014275C_003ABD48[0] != 0 || level_current_003ABD48 == 0x16) && pvars->w3CC == 0) {
        if (level_current_holostar_sda != 0x16) {
            moby_class_change(moby, 0x1BA3, 0x1B39);
            if (level_current_003ABD48 == 0x10 || level_current_003ABD48 == 4 || level_current_003ABD48 == 9) {
                pvars->h34 = 0x46;
                pvars->b44 = 0x2D;
                if (challenge_mode_active() != 0) {
                    pvars->h34 = pvars->h34 * ((level_current_003ABD48 == 7 && annihilation_alt_scale_flag[0] != 0) ? tyhrranoid_health_scale_override : tyhrranoid_health_scale_by_level[level_current_003ABD48]);
                    pvars->b44 = pvars->b44 * ((level_current_003ABD48 == 7 && annihilation_alt_scale_flag[0] != 0) ? tyhrranoid_damage_scale_override : tyhrranoid_damage_scale_by_level[level_current_003ABD48]);
                }
                pvars->b45 = pvars->b44;
                pvars->b46 = pvars->b44;
                pvars->f30 = pvars->h34;
            }
        } else {
            moby_class_change(moby, 0x1F07, 0x1B39);
        }
        moby->hAA = 0x1B39;
        pvars->w3CC = 1;
    } else if (D_L16_001DF014 == 0 && D_0014275C_003ABD48[0] == 0) {
        moby_class_change(moby, 0x1B39, 0x1B39);
    }
    if (pvars->b3AD != 0 && game_mode_in_cutscene() != 0) {
        return;
    }
    switch (moby->state) {
    case 35:
        if (anim_frame_reached(0.0f, moby) != 0 && moby->anim == 0xB) {
            moby_joint_matrix(moby, 2, scratch);
            vec_sub_ab(&d, &pvars->tx, &scratch[3]);
            vec_set_length(&d, &moby->vel, 0.6f);
            d.z -= 0.04f;
            tyhrranoid_four_eyed_shot_spawn(moby, &scratch[3], &d, pvars->b44, pvars->b5F ? 0x8010001 : 0x8000001);
        }
        break;
    case 1:
        if (moby_state_entered(moby) != 0) {
            pvars->t3BC = FRAMES(pvars->h3A8);
        }
        tyhrranoid_hover(moby);
        if (tyhrranoid_can_engage((u8 *)moby) != 0 && timer_tick_short(&pvars->t3BC) != 0) {
            tyhrranoid_path_or_attack((u8 *)moby);
        }
        break;
    case 2:
        if (moby_state_entered(moby) != 0) {
            s32 *path;
            walker_set_speed_params((u8 *)pvars + 0x150, tyhrranoid_path_max_speed * 0.020000001f, tyhrranoid_path_acceleration * 0.00040000002f, tyhrranoid_path_deceleration * 0.00040000002f);
            path = path_table[pvars->w384];
            pvars->path = path;
            scratch[0] = moby->pos;
            pvars->h218 = path_nearest_point(scratch, path, 1);
            if (*path >> 1 < pvars->h218) {
                pvars->h21A = 0;
            } else {
                pvars->h21A = *path - 1;
            }
            if (moby->prev != moby->state) {
                pvars->t3BC = FRAMES(pvars->h3A8);
            }
        }
        if (tyhrranoid_can_engage((u8 *)moby) != 0) {
            if (timer_tick_short(&pvars->t3BC) != 0) {
                tyhrranoid_path_or_attack((u8 *)moby);
            }
        } else if (tyhrranoid_fly_path(moby, pvars->w384) != 0) {
            moby_set_state((u8 *)moby, 2, -1);
            break;
        }
        break;
    case 3:
        if (moby_state_entered(moby) != 0) {
            s32 *path;
            walker_set_speed_params((u8 *)pvars + 0x150, pvars->f3A0 * 0.020000001f, pvars->f3A0 * 0.00040000002f, pvars->f3A0 * 0.00040000002f);
            path = path_table[pvars->w380];
            pvars->path = path;
            scratch[0] = moby->pos;
            pvars->h218 = path_nearest_point(scratch, path, 1);
            pvars->h21A = 0;
        }
        if (tyhrranoid_can_engage((u8 *)moby) != 0) {
            tyhrranoid_start_attack((u8 *)moby);
        } else if (tyhrranoid_fly_path(moby, pvars->w380) != 0) {
            moby_set_state((u8 *)moby, 2, -1);
            break;
        }
        break;
    case 4:
        walker_step_in_place(moby);
        if (moby_state_entered(moby) != 0) {
            pvars->t3BC = RFRAMES(tyhrranoid_idle_fidget_frames);
            if (moby->prev != moby->state) {
                pvars->t3BE = FRAMES(pvars->h3A8);
            }
        }
        if (tyhrranoid_can_engage((u8 *)moby) != 0) {
            if (timer_tick_short(&pvars->t3BE) != 0) {
                tyhrranoid_path_or_engage(moby);
            }
        } else if (moby->anim == moby->anim2) {
            if (moby->anim == 0) {
                if (timer_tick_short(&pvars->t3BC) != 0 && moby->anim2 != 1) {
                    moby_anim_blend((u8 *)moby, 1, 0, 2);
                }
            } else if (moby->b60 & 2) {
                moby_anim_blend((u8 *)moby, 0, 0, 2);
                moby_set_state((u8 *)moby, 4, -1);
            }
        }
        break;
    case 5:
        if (moby_state_entered(moby) != 0) {
            s32 *path = path_table[pvars->w384];
            f32 d;
            walker_set_params(tyhrranoid_patrol_acceleration * 0.00040000002f, tyhrranoid_patrol_max_speed * 0.020000001f, 0.010053097f, 0.25132743f, moby);
            d = vec_distance_xy(&moby->pos, path + 4);
            if (vec_distance_xy(&moby->pos, path + *path * 4) < d) {
                walker_set_path(moby, path, 0, *path - 1);
            } else {
                walker_set_path(moby, path, *path - 1, 0);
            }
            pvars->t3BC = FRAMES(pvars->h3A8);
        }
        if (tyhrranoid_can_engage((u8 *)moby) != 0) {
            if (timer_tick_short(&pvars->t3BC) != 0) {
                tyhrranoid_path_or_engage(moby);
            }
        } else if (walker_follow_path_by_index(moby, pvars->w384) != 0) {
            moby_set_state((u8 *)moby, 5, -1);
            break;
        }
        break;
    case 6:
        if (moby_state_entered(moby) != 0) {
            s32 *path = path_table[pvars->w380];
            pvars->path = path;
            scratch[0] = moby->pos;
            pvars->h218 = path_nearest_point(scratch, path, 1);
            pvars->h21A = 0;
        }
        if (tyhrranoid_can_engage((u8 *)moby) != 0) {
            tyhrranoid_start_engage((u8 *)moby);
        } else if (walker_follow_path_by_index(moby, pvars->w380) != 0) {
            moby_set_state((u8 *)moby, 5, -1);
            break;
        }
        break;
    case 7:
        if (moby_state_entered(moby) != 0) {
            s32 *path = path_table[pvars->w388];
            pvars->path = path;
            scratch[0] = moby->pos;
            pvars->h218 = path_nearest_point(scratch, path, 1);
            pvars->h21A = *path - 1;
        }
        if (walker_follow_path_by_index(moby, pvars->w388) != 0) {
            moby->b95 = 1;
            tyhrranoid_path_or_engage(moby);
        }
        break;
    case 8:
        if (moby_state_entered(moby) != 0) {
            s32 *path;
            walker_set_speed_params((u8 *)pvars + 0x150, pvars->f3A0 * 0.020000001f, pvars->f3A0 * 0.00040000002f, pvars->f3A0 * 0.00040000002f);
            path = path_table[pvars->w380];
            pvars->path = path;
            scratch[0] = moby->pos;
            pvars->h218 = path_nearest_point(scratch, path, 1);
            pvars->h21A = *path - 1;
        }
        if (tyhrranoid_can_engage((u8 *)moby) == 0) {
            moby_set_state((u8 *)moby, 9, -1);
            break;
        }
        if (tyhrranoid_fly_path(moby, pvars->w380) != 0) {
            tyhrranoid_start_attack((u8 *)moby);
        }
        break;
    case 9:
        tyhrranoid_hover(moby);
        if (moby_state_entered(moby) != 0) {
            pvars->t3BC = RFRAMES(tyhrranoid_wait_frames);
        }
        if (tyhrranoid_can_engage((u8 *)moby) != 0) {
            tyhrranoid_path_or_attack((u8 *)moby);
        } else if (timer_tick_short(&pvars->t3BC) != 0) {
            if (pvars->w384 != -1) {
                if (pvars->w380 != -1) {
                    moby_set_state((u8 *)moby, 3, -1);
                } else {
                    moby_set_state((u8 *)moby, 2, -1);
                }
            } else {
                if (moby->anim2 != 0x18) {
                    moby_anim_blend((u8 *)moby, 0x18, 0, 8);
                }
                moby_set_state((u8 *)moby, 1, -1);
            }
        }
        break;
    case 10:
        if (moby_state_entered(moby) != 0) {
            walker_set_speed_params((u8 *)pvars + 0x150, pvars->f3A4 * 0.020000001f, pvars->f3A4 * 0.00040000002f, pvars->f3A4 * 0.00040000002f);
            pvars->tgt = tyhrranoid_pick_spot(moby, pvars->w390, 1);
        }
        if (tyhrranoid_can_engage((u8 *)moby) == 0) {
            moby_set_state((u8 *)moby, 9, -1);
            break;
        }
        if ((tyhrranoid_fly_to_point(moby, pvars->tgt + 12) & 0x80) || vec_distance_xy(&moby->pos, pvars->tgt + 12) < 0.5f) {
            if (moby->anim2 != 0x1A) {
                moby_anim_blend((u8 *)moby, 0x1A, 0, 0xC);
            }
            moby_set_state((u8 *)moby, 0xD, -1);
            break;
        }
        break;
    case 11:
        walker_turn_towards(fast_atan2(pvars->tx - moby->pos.x, pvars->ty - moby->pos.y), moby);
        tyhrranoid_hover(moby);
        if (moby->b60 & 2) {
            if (moby->anim2 != 0xA) {
                moby_anim_blend((u8 *)moby, 0xA, 0, 0);
            }
            moby_set_state((u8 *)moby, 0xC, -1);
            break;
        }
        break;
    case 12:
        walker_turn_towards(fast_atan2(pvars->tx - moby->pos.x, pvars->ty - moby->pos.y), moby);
        tyhrranoid_hover(moby);
        if (moby_state_entered(moby) != 0) {
            pvars->t3BC = RFRAMES(tyhrranoid_aim_hold_frames);
        }
        if (timer_tick_short(&pvars->t3BC) != 0) {
            if (moby->anim2 != 0xB) {
                moby_anim_blend((u8 *)moby, 0xB, 0xC, 0);
            }
            moby_set_state((u8 *)moby, 0xD, -1);
            break;
        }
        break;
    case 13:
        walker_turn_towards(fast_atan2(pvars->tx - moby->pos.x, pvars->ty - moby->pos.y), moby);
        if (moby_state_entered(moby) != 0) {
            pvars->t3BC = tyhrranoid_fire_frames + 1;
        }
        if ((moby->b60 & 2) && timer_tick_short(&pvars->t3BC) != 0) {
            if (moby->anim2 != 0x18) {
                moby_anim_blend((u8 *)moby, 0x18, 0, 0xD);
            }
            moby_set_state((u8 *)moby, 0xF, -1);
        }
        if (anim_frame_reached(57.0f, moby) != 0 && moby->anim == 0x1A) {
            tyhrranoid_four_eyed_volley_fire(moby);
        }
        break;
    case 14:
        walker_turn_towards(fast_atan2(pvars->tx - moby->pos.x, pvars->ty - moby->pos.y), moby);
        tyhrranoid_hover(moby);
        if (moby->b60 & 2) {
            if (moby->anim2 != 0xA) {
                moby_anim_blend((u8 *)moby, 0xA, 0, 0);
            }
            moby_set_state((u8 *)moby, 0xF, -1);
            break;
        }
        break;
    case 15:
        walker_turn_towards(fast_atan2(pvars->tx - moby->pos.x, pvars->ty - moby->pos.y), moby);
        tyhrranoid_hover(moby);
        if (moby->b60 & 2) {
            if (tyhrranoid_can_engage((u8 *)moby) == 0) {
                if (moby->anim2 != 0x18) {
                    moby_anim_blend((u8 *)moby, 0x18, 0, 5);
                }
                moby_set_state((u8 *)moby, 9, -1);
            } else {
                tyhrranoid_start_attack((u8 *)moby);
            }
        }
        break;
    case 16:
        if (moby_state_entered(moby) != 0) {
            moby->b95 = 1;
            pvars->w188 &= ~0x414;
            pvars->f17C = 0.016f;
            pvars->f3C8 = 0.16000001f;
        }
        if (pvars->b3AE != 0) {
            walker_step_in_place(moby);
            damage_info_fill((TyhrranoidDamageInfo *)scratch, moby, 0x08000000, 1.0f, &zero_vector);
            ((TyhrranoidDamageInfo *)scratch)->b18 = 0;
            ((TyhrranoidDamageInfo *)scratch)->b19 = 1;
            ((TyhrranoidDamageInfo *)scratch)->h1A = moby->hAA;
            moby_point_position(moby, 0, &scratch[3]);
            ball_damage(1.5f, &scratch[3], 0x10, moby, (TyhrranoidDamageInfo *)scratch);
            if (moby->pos.z <= raycast_down_height_front(0.5f, &moby->pos, 0, 0)) {
                pvars->f17C = 0.00392f;
                moby_gravity_up(moby, &d, 1);
                matrix_align_to_down(&moby->vel, &d, 0);
                moby->fF0 = 0.0f;
                moby->fF4 = 0.0f;
                if (moby->anim2 != 4) {
                    moby_anim_blend((u8 *)moby, 4, 1, 3);
                }
                moby_set_state((u8 *)moby, 0x11, -1);
                if (pvars->b3AE != 0 && moby->anim2 != 0x19) {
                    moby_anim_blend((u8 *)moby, 0x19, 0, 3);
                }
            }
        } else if (enemy_knockback_update(moby, (u8 *)pvars + 0x70) & 2) {
            pvars->f17C = 0.00392f;
            moby_gravity_up(moby, scratch, 1);
            matrix_align_to_down(&moby->vel, scratch, 0);
            moby->fF0 = 0.0f;
            moby->fF4 = 0.0f;
            walker_set_turn_params((u8 *)pvars + 0x150, tyhrranoid_landed_turn_rate * DEG * 0.020000001f, tyhrranoid_landed_turn_acceleration * DEG * 0.00040000002f, tyhrranoid_landed_turn_deceleration * DEG * 0.00040000002f);
            tyhrranoid_start_engage((u8 *)moby);
        }
        break;
    case 17:
        walker_step_in_place(moby);
        if (anim_frame_reached(20.0f, moby) != 0) {
            walker_set_turn_params((u8 *)pvars + 0x150, tyhrranoid_landed_turn_rate * DEG * 0.020000001f, tyhrranoid_landed_turn_acceleration * DEG * 0.00040000002f, tyhrranoid_landed_turn_deceleration * DEG * 0.00040000002f);
            tyhrranoid_start_engage((u8 *)moby);
        }
    case 18:
        if (moby->b60 & 2) {
            walker_set_turn_params((u8 *)pvars + 0x150, tyhrranoid_landed_turn_rate * DEG * 0.020000001f, tyhrranoid_landed_turn_acceleration * DEG * 0.00040000002f, tyhrranoid_landed_turn_deceleration * DEG * 0.00040000002f);
            tyhrranoid_start_engage((u8 *)moby);
        }
        break;
    case 19:
        if (moby_state_entered(moby) != 0) {
            s32 *path = path_table[pvars->w380];
            pvars->path = path;
            scratch[0] = moby->pos;
            pvars->h218 = path_nearest_point(scratch, path, 0);
            pvars->h21A = *path - 1;
        }
        if (tyhrranoid_can_engage((u8 *)moby) == 0) {
            goto walk;
        }
        if (walker_follow_path_by_index(moby, pvars->w380) != 0) {
            tyhrranoid_start_engage((u8 *)moby);
        }
        break;
    case 20:
        walker_step_in_place(moby);
        if (moby_state_entered(moby) != 0) {
            if (moby->prev != moby->state) {
                pvars->t3BC = RFRAMES(tyhrranoid_wait_frames);
            }
            pvars->t3BE = RFRAMES(tyhrranoid_wait_fidget_frames);
        }
        if (tyhrranoid_can_engage((u8 *)moby) != 0) {
            tyhrranoid_path_or_engage(moby);
            break;
        }
        if (timer_tick_short(&pvars->t3BC) != 0) {
            if (pvars->w384 != -1 && moby->b95 != 0) {
                tyhrranoid_start_move_seq2(moby);
                if (pvars->w380 != -1) {
                    moby_set_state((u8 *)moby, 6, -1);
                } else {
                    moby_set_state((u8 *)moby, 5, -1);
                }
            } else {
                moby_set_state((u8 *)moby, 4, -1);
            }
            break;
        }
        if (moby->anim == moby->anim2) {
            if (moby->anim == 0) {
                if (timer_tick_short(&pvars->t3BE) != 0 && moby->anim2 != 1) {
                    moby_anim_blend((u8 *)moby, 1, 0, 2);
                }
            } else if (moby->b60 & 2) {
                moby_anim_blend((u8 *)moby, 0, 0, 2);
                moby_set_state((u8 *)moby, 0x14, -1);
            }
        }
        break;
    case 21:
        if (moby_state_entered(moby) != 0) {
            pvars->tgt = tyhrranoid_pick_spot(moby, pvars->w394, 0);
        }
        if (tyhrranoid_can_engage((u8 *)moby) == 0) {
            goto walk;
        }
        if (walker_step_facing_point(moby, pvars->tgt + 12) & 0x80) {
            if (angle_between(fast_atan2(pvars->tx - moby->pos.x, pvars->ty - moby->pos.y), moby->fF8) > tyhrranoid_face_target_angle * DEG) {
                moby_set_state((u8 *)moby, 0x16, -1);
                break;
            }
            tyhrranoid_choose_attack((u8 *)moby);
        }
        break;
    case 23:
        if (moby_state_entered(moby) != 0) {
            pvars->tgt = tyhrranoid_pick_spot(moby, pvars->w38C, 0);
        }
        if (tyhrranoid_can_engage((u8 *)moby) == 0) {
            goto walk;
        }
        if (walker_step_facing_point(moby, pvars->tgt + 12) & 0x80) {
            f32 deg = DEG;
            if (angle_between(fast_atan2(pvars->tx - moby->pos.x, pvars->ty - moby->pos.y), moby->fF8) > tyhrranoid_face_target_angle * deg) {
                if (moby->anim2 != 2) {
                    moby_anim_blend((u8 *)moby, 2, 0, 3);
                }
                moby_set_state((u8 *)moby, 0x18, -1);
                break;
            }
                if (angle_between(moby->fF8, fast_atan2(pvars->tgt[0], pvars->tgt[1]) > D_L16_001DEFB4 * deg ? 1.0f : 0.0f) == 0.0f) {
                if (moby->anim2 != 6) {
                    moby_anim_blend((u8 *)moby, 6, 0, 3);
                }
                moby_set_state((u8 *)moby, 0x19, -1);
                break;
            }
            tyhrranoid_choose_attack((u8 *)moby);
        }
        break;
    case 24:
        {
            f32 deg = DEG;
            u8 *q = (u8 *)pvars + 0x150;
            f32 a = fast_atan2(pvars->tx - moby->pos.x, pvars->ty - moby->pos.y);
            walker_step_in_place_yaw(a, moby);
            moby->f48 = *(f32 *)(q + 0xB4) * tyhrranoid_turn_anim_speed;
            if (angle_between(moby->fF8, a) < tyhrranoid_face_target_angle * 0.5f * deg) {
                if (angle_between(moby->fF8, fast_atan2(pvars->tgt[0], pvars->tgt[1]) > D_L16_001DEFB4 * deg ? 1.0f : 0.0f) == 0.0f) {
                    if (moby->anim2 != 6) {
                        moby_anim_blend((u8 *)moby, 6, 0, 3);
                    }
                    moby_set_state((u8 *)moby, 0x19, -1);
                    break;
                }
                tyhrranoid_choose_attack((u8 *)moby);
            }
        }
        break;
    case 25:
        walker_step_in_place(moby);
        if (moby->b60 & 2) {
            if (moby->anim2 != 7) {
                moby_anim_blend((u8 *)moby, 7, 0, 3);
            }
            moby_set_state((u8 *)moby, 0x1A, -1);
            break;
        }
        break;
    case 26:
        walker_step_in_place(moby);
        if (moby_state_entered(moby) != 0) {
            pvars->t3BC = RFRAMES(D_L16_001DEFE8);
        }
        if (timer_tick_short(&pvars->t3BC) != 0) {
            if (moby->anim2 != 8) {
                moby_anim_blend((u8 *)moby, 8, 0, 3);
            }
            moby_set_state((u8 *)moby, 0x1B, -1);
            break;
        }
        break;
    case 27:
        walker_step_in_place(moby);
        if (moby->b60 & 2) {
            tyhrranoid_start_move_seq2(moby);
            moby_set_state((u8 *)moby, 0x16, -1);
            break;
        }
        break;
    case 22:
        {
            f32 a = fast_atan2(pvars->tx - moby->pos.x, pvars->ty - moby->pos.y);
            walker_step_in_place_yaw(a, moby);
            if (angle_between(moby->fF8, a) < tyhrranoid_face_target_angle * 0.5f * DEG) {
                tyhrranoid_choose_attack((u8 *)moby);
            }
        }
        break;
    case 28:
        walker_step_in_place(moby);
        tyhrranoid_aim_joint(moby);
        if (moby->b60 & 2) {
            if (moby->anim2 != 0xA) {
                moby_anim_blend((u8 *)moby, 0xA, 0, 0);
            }
            moby_set_state((u8 *)moby, 0x1D, -1);
            break;
        }
        break;
    case 29:
        walker_step_in_place(moby);
        tyhrranoid_aim_joint(moby);
        if (moby_state_entered(moby) != 0) {
            pvars->t3BC = RFRAMES(tyhrranoid_aim_hold_frames);
        }
        if (timer_tick_short(&pvars->t3BC) != 0) {
            if (moby->anim2 != 0xB) {
                moby_anim_blend((u8 *)moby, 0xB, 0xC, 0);
            }
            moby_set_state((u8 *)moby, 0x1E, -1);
            break;
        }
        break;
    case 30:
        walker_step_in_place(moby);
        tyhrranoid_aim_joint(moby);
        if (moby_state_entered(moby) != 0) {
            pvars->t3BC = tyhrranoid_fire_frames + 1;
        }
        if (moby->b60 & 2) {
            if (timer_tick_short(&pvars->t3BC) != 0) {
                if (moby->anim2 != 0xC) {
                    moby_anim_blend((u8 *)moby, 0xC, 0, 0);
                }
                moby_set_state((u8 *)moby, 0x1F, -1);
                break;
            }
            tyhrranoid_four_eyed_volley_fire(moby);
        }
        break;
    case 31:
        walker_step_in_place(moby);
        tyhrranoid_aim_joint(moby);
        if (anim_frame_reached(33.0f, moby) != 0) {
            if (moby->b95 == 2) {
                tyhrranoid_start_move_seq3(moby);
                moby_set_state((u8 *)moby, 7, -1);
                break;
            }
            goto back;
        }
        break;
    case 32:
        walker_step_in_place(moby);
        tyhrranoid_aim_joint(moby);
        if (moby->b60 & 2) {
            if (moby->b95 == 2) {
                tyhrranoid_start_move_seq3(moby);
                moby_set_state((u8 *)moby, 7, -1);
                break;
            }
            goto back;
        }
        break;
    case 33:
        {
            f32 t;
            walker_step_in_place(moby);
            t = moby_anim_frame_number(moby);
            if (t > 17.0f && t < 24.0f) {
                tyhrranoid_four_eyed_melee_hit(moby);
            }
            if (moby->b60 & 2) {
            back:
                if (tyhrranoid_can_engage((u8 *)moby) != 0) {
                    tyhrranoid_start_engage((u8 *)moby);
                } else {
                walk:
                    if (moby->anim2 != 1) {
                        moby_anim_blend((u8 *)moby, 1, 0, 3);
                    }
                    moby_set_state((u8 *)moby, 0x14, -1);
                    break;
                }
            }
        }
        break;
    case 34:
        {
            s32 r;
            walker_step_in_place(moby);
            r = enemy_knockback_update(moby, (u8 *)pvars + 0x70);
            if (r & 1) {
                tyhrranoid_die(moby);
                death_list_add(moby, 0, tyhrranoid_remove_full);
            } else if (r & 2) {
                if (pvars->b3AB == 0 && pvars->b3AF == 0 && pvars->w388 != -1 && pvars->f30 < pvars->h34 * pvars->f3C4) {
                    tyhrranoid_start_move_seq3(moby);
                    moby->b95 = 2;
                    moby_set_state((u8 *)moby, 7, -1);
                    pvars->b3AF = 1;
                } else {
                    tyhrranoid_start_engage((u8 *)moby);
                }
            }
        }
        break;
    case 38:
        {
            if (moby_state_entered(moby) != 0) {
                walker_set_speed_params((u8 *)pvars + 0x150, tyhrranoid_path_max_speed * 0.020000001f, tyhrranoid_path_acceleration * 0.00040000002f, tyhrranoid_path_deceleration * 0.00040000002f);
            }
            if (pvars->f3DC < 1.0f) {
                pvars->f3DC += tyhrranoid_appear_scale_rate * 0.020000001f;
                if (pvars->f3DC > 1.0f) {
                    pvars->f3DC = 1.0f;
                }
                moby->scale = moby->cls->f24 * pvars->f3DC;
            }
            if (moby->alpha < 0x7F) {
                moby->alpha += (s32)(tyhrranoid_appear_fade_rate * 0.020000001f * 127.0f);
                if ((s8)moby->alpha < 0) {
                    moby->alpha = 0x7F;
                }
                if (moby->alpha == 0x7F) {
                    moby->flags &= 0xD7FF;
                }
            }
            vec_scale(10.0f, scratch, &moby->vel);
            vec_add_ab(scratch, scratch, &moby->pos);
            tyhrranoid_fly_to_point(moby, scratch);
            moby->h96++;
            if (FRAMES(tyhrranoid_appear_frames) < moby->h96) {
                moby->scale = moby->cls->f24;
                moby->alpha = 0x7F;
                moby->flags &= 0xD7FF;
                tyhrranoid_reset((u8 *)moby, (u8 *)pvars);
            }
        }
        break;
    }
}
/* localdecomp:end func_L13_003ABD48 */
