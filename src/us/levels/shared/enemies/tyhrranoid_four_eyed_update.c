#include "common.h"
#include "names/us/levels/level_13.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L13_003ABD48 (src/levels/shared/L13_003ABD48.c) */
#include "vu0.h"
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

/* localdecomp:start func_L13_003AA178 */
extern s32 D_001D545C_sda_003AA178;
__asm__(".extern D_001D545C_sda_003AA178, 4");
extern s32 D_001D545C_003AA178;
__asm__(".extern D_001D545C_003AA178, 16");
extern u8 D_0014275C_003AA178[];
extern u8 D_0014275B_003AA178[];
extern s32 game_mode_current_kerwan_us;
__asm__(".extern D_L13_001D6694, 4");
extern s32 D_L13_001DE734;
__asm__(".extern D_L13_001DE734, 4");
extern f32 tyhrranoid_health_scale_override_us;
__asm__(".extern D_L13_001DA930, 4");
extern f32 tyhrranoid_damage_scale_override_us;
__asm__(".extern D_L13_001DA938, 4");
extern f32 tyhrranoid_path_max_speed_us;
__asm__(".extern D_L13_001DE690, 4");
extern f32 tyhrranoid_path_acceleration_us;
__asm__(".extern D_L13_001DE694, 4");
extern f32 tyhrranoid_path_deceleration_us;
__asm__(".extern D_L13_001DE698, 4");
extern f32 D_L13_001DE6A8;
__asm__(".extern D_L13_001DE6A8, 4");
extern f32 D_L13_001DE6AC;
__asm__(".extern D_L13_001DE6AC, 4");
extern f32 D_L13_001DE6C0;
__asm__(".extern D_L13_001DE6C0, 4");
extern f32 D_L13_001DE6C4;
__asm__(".extern D_L13_001DE6C4, 4");
extern f32 D_L13_001DE6C8;
__asm__(".extern D_L13_001DE6C8, 4");
extern f32 D_L13_001DE6D0;
__asm__(".extern D_L13_001DE6D0, 4");
extern f32 D_L13_001DE6D4;
__asm__(".extern D_L13_001DE6D4, 4");
extern f32 tyhrranoid_turn_anim_speed_us;
__asm__(".extern D_L13_001DE6D8, 4");
extern f32 tyhrranoid_timer_random_fraction_us;
__asm__(".extern D_L13_001DE6F0, 4");
extern s32 tyhrranoid_idle_fidget_frames_us;
__asm__(".extern D_L13_001DE6F4, 4");
extern s32 tyhrranoid_wait_frames_us;
__asm__(".extern D_L13_001DE6F8, 4");
extern s32 tyhrranoid_wait_fidget_frames_us;
__asm__(".extern D_L13_001DE6FC, 4");
extern s32 tyhrranoid_aim_hold_frames_us;
__asm__(".extern D_L13_001DE700, 4");
extern u16 tyhrranoid_fire_frames_us;
__asm__(".extern D_L13_001DE704, 4");
extern s32 D_L13_001DE708;
__asm__(".extern D_L13_001DE708, 4");
extern f32 tyhrranoid_appear_scale_rate_us;
__asm__(".extern D_L13_001DE728, 4");
extern f32 D_L13_001DE72C;
__asm__(".extern D_L13_001DE72C, 4");
extern s32 tyhrranoid_appear_frames_us;
__asm__(".extern D_L13_001DE730, 4");
extern f32 tyhrranoid_health_scale_by_level_us[];
extern f32 tyhrranoid_damage_scale_by_level_us[];
extern s32 *path_table_kerwan_us[];
extern s32 D_L13_001D66B0_003AA178;

extern s32 func_0037E1D8(s32);
extern s32 func_003883C8(s16 *);
extern void func_003886E8(f32, void *, void *);
extern f32 func_00388800(void *, void *);
extern void func_00388830(void *, void *, f32);
extern f32 func_00388A28(f32, f32);
extern f32 func_00389468(f32, f32);
extern void func_003BD9A0(TyhrranoidFourEyedMoby *, s32, void *);
extern void func_003BDA38(TyhrranoidFourEyedMoby *, s32, void *);
extern void func_003BE4F0(u8 *, s32, s32, s32);
extern f32 func_003BE7F0(f32, void *, s32, s32);
extern void func_003CF790(f32, void *, s32, TyhrranoidFourEyedMoby *, void *);
extern void death_list_add(TyhrranoidFourEyedMoby *, s32, void *);
extern s32 challenge_mode_active(void);
extern f32 moby_anim_frame_number(TyhrranoidFourEyedMoby *);
extern void moby_set_state(u8 *, s32, s32);
extern void moby_class_change(TyhrranoidFourEyedMoby *, s32, s32);
extern void damage_info_fill(void *, TyhrranoidFourEyedMoby *, s32, f32, void *);
extern s32 anim_frame_reached_us(f32, TyhrranoidFourEyedMoby *);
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
extern s32 tyhrranoid_four_eyed_perceive_us(TyhrranoidFourEyedMoby *);
extern void tyhrranoid_die(TyhrranoidFourEyedMoby *);
extern void tyhrranoid_remove(u8 *, s32);
extern void func_L13_003AC890_003AA178(u8 *);
extern void tyhrranoid_path_or_attack(u8 *);
extern void tyhrranoid_start_attack(u8 *);
extern void tyhrranoid_path_or_engage(TyhrranoidFourEyedMoby *);
extern void tyhrranoid_start_engage(u8 *);
extern void tyhrranoid_choose_attack(u8 *);
extern void tyhrranoid_start_move_seq2_us(void *);
extern void tyhrranoid_start_move_seq3_us(void *);
extern void tyhrranoid_hover(TyhrranoidFourEyedMoby *);
extern s32 tyhrranoid_fly_to_point(TyhrranoidFourEyedMoby *, void *);
extern s32 tyhrranoid_fly_path(TyhrranoidFourEyedMoby *, s32);
extern void walker_set_speed_params(u8 *, f32, f32, f32);
extern void walker_set_turn_params(void *, f32, f32, f32);
extern f32 *tyhrranoid_pick_spot(TyhrranoidFourEyedMoby *, s32, s32);
extern s32 tyhrranoid_can_engage(u8 *);
extern void tyhrranoid_aim_joint(TyhrranoidFourEyedMoby *);
extern void tyhrranoid_four_eyed_volley_fire_us(TyhrranoidFourEyedMoby *);
extern void tyhrranoid_four_eyed_melee_hit(TyhrranoidFourEyedMoby *);
extern void tyhrranoid_four_eyed_shot_spawn_us(TyhrranoidFourEyedMoby *, void *, void *, s32, s32);


void tyhrranoid_four_eyed_update_us(TyhrranoidFourEyedMoby *m) {
    TyhrranoidFourEyedVars *p = m->pv;
    V4 buf[4];
    V4 d;

    if (m->state == 0 && tyhrranoid_init(m) == 0) {
        return;
    }
    if (tyhrranoid_four_eyed_perceive_us(m) == 0) {
        tyhrranoid_remove((u8 *)m, 1);
        return;
    }
    if (game_mode_current_kerwan_us == 2) {
        if (((u8)m->flags ^ 1) & 1) {
            m->w98 = 0;
            m->flags = (m->flags | 0x41) & 0xEFFF;
            moby_sounds_stop(m, 1);
            p->w3EC = 1;
        }
        return;
    }
    if (p->w3EC != 0) {
        TyhrranoidMobyClass *c = m->cls;
        m->flags &= 0xFFBE;
        m->flags |= c->h44 & 0x1000;
        m->w98 = c->h10;
        p->w3EC = 0;
    }
    if ((D_L13_001DE734 != 0 || D_0014275C_003AA178[0] != 0 || D_001D545C_003AA178 == 0x16) && p->w3CC == 0) {
        if (D_001D545C_sda_003AA178 != 0x16) {
            moby_class_change(m, 0x1BA3, 0x1B39);
            if (D_001D545C_003AA178 == 0x10 || D_001D545C_003AA178 == 4 || D_001D545C_003AA178 == 9) {
                p->h34 = 0x46;
                p->b44 = 0x2D;
                if (challenge_mode_active() != 0) {
                    p->h34 = p->h34 * ((D_001D545C_003AA178 == 7 && D_0014275B_003AA178[0] != 0) ? tyhrranoid_health_scale_override_us : tyhrranoid_health_scale_by_level_us[D_001D545C_003AA178]);
                    p->b44 = p->b44 * ((D_001D545C_003AA178 == 7 && D_0014275B_003AA178[0] != 0) ? tyhrranoid_damage_scale_override_us : tyhrranoid_damage_scale_by_level_us[D_001D545C_003AA178]);
                }
                p->b45 = p->b44;
                p->b46 = p->b44;
                p->f30 = p->h34;
            }
        } else {
            moby_class_change(m, 0x1F07, 0x1B39);
        }
        m->hAA = 0x1B39;
        p->w3CC = 1;
    } else if (D_L13_001DE734 == 0 && D_0014275C_003AA178[0] == 0) {
        moby_class_change(m, 0x1B39, 0x1B39);
    }
    if (p->b3AD != 0 && game_mode_in_cutscene() != 0) {
        return;
    }
    switch (m->state) {
    case 35:
        if (anim_frame_reached_us(0.0f, m) != 0 && m->anim == 0xB) {
            func_003BD9A0(m, 2, buf);
            vec_sub_ab(&d, &p->tx, &buf[3]);
            func_00388830(&d, &m->vel, 0.5f);
            d.z -= 0.04f;
            tyhrranoid_four_eyed_shot_spawn_us(m, &buf[3], &d, p->b44, p->b5F ? 0x8010001 : 0x8000001);
        }
        break;
    case 1:
        if (moby_state_entered(m) != 0) {
            p->t3BC = (p->h3A8);
        }
        tyhrranoid_hover(m);
        if (tyhrranoid_can_engage((u8 *)m) != 0 && func_003883C8(&p->t3BC) != 0) {
            tyhrranoid_path_or_attack((u8 *)m);
        }
        break;
    case 2:
        if (moby_state_entered(m) != 0) {
            s32 *path;
            walker_set_speed_params((u8 *)p + 0x150, tyhrranoid_path_max_speed_us * 0.0166666675f, tyhrranoid_path_acceleration_us * 0.00027777778450399637f, tyhrranoid_path_deceleration_us * 0.00027777778450399637f);
            path = path_table_kerwan_us[p->w384];
            p->path = path;
            buf[0] = m->pos;
            p->h218 = path_nearest_point(buf, path, 1);
            if (*path >> 1 < p->h218) {
                p->h21A = 0;
            } else {
                p->h21A = *path - 1;
            }
            if (m->prev != m->state) {
                p->t3BC = (p->h3A8);
            }
        }
        if (tyhrranoid_can_engage((u8 *)m) != 0) {
            if (func_003883C8(&p->t3BC) != 0) {
                tyhrranoid_path_or_attack((u8 *)m);
            }
        } else if (tyhrranoid_fly_path(m, p->w384) != 0) {
            moby_set_state((u8 *)m, 2, -1);
            break;
        }
        break;
    case 3:
        if (moby_state_entered(m) != 0) {
            s32 *path;
            walker_set_speed_params((u8 *)p + 0x150, p->f3A0 * 0.0166666675f, p->f3A0 * 0.00027777778450399637f, p->f3A0 * 0.00027777778450399637f);
            path = path_table_kerwan_us[p->w380];
            p->path = path;
            buf[0] = m->pos;
            p->h218 = path_nearest_point(buf, path, 1);
            p->h21A = 0;
        }
        if (tyhrranoid_can_engage((u8 *)m) != 0) {
            tyhrranoid_start_attack((u8 *)m);
        } else if (tyhrranoid_fly_path(m, p->w380) != 0) {
            moby_set_state((u8 *)m, 2, -1);
            break;
        }
        break;
    case 4:
        walker_step_in_place(m);
        if (moby_state_entered(m) != 0) {
            p->t3BC = (tyhrranoid_idle_fidget_frames_us + func_0037E1D8((f32)(tyhrranoid_idle_fidget_frames_us) * tyhrranoid_timer_random_fraction_us));
            if (m->prev != m->state) {
                p->t3BE = (p->h3A8);
            }
        }
        if (tyhrranoid_can_engage((u8 *)m) != 0) {
            if (func_003883C8(&p->t3BE) != 0) {
                tyhrranoid_path_or_engage(m);
            }
        } else if (m->anim == m->anim2) {
            if (m->anim == 0) {
                if (func_003883C8(&p->t3BC) != 0 && m->anim2 != 1) {
                    func_003BE4F0((u8 *)m, 1, 0, 3);
                }
            } else if (m->b60 & 2) {
                func_003BE4F0((u8 *)m, 0, 0, 3);
                moby_set_state((u8 *)m, 4, -1);
            }
        }
        break;
    case 5:
        if (moby_state_entered(m) != 0) {
            s32 *path = path_table_kerwan_us[p->w384];
            f32 d;
            walker_set_params(D_L13_001DE6AC * 0.00027777778450399637f, D_L13_001DE6A8 * 0.0166666675f, 0.0069813174195587635f, 0.20943953096866608f, m);
            d = func_00388800(&m->pos, path + 4);
            if (func_00388800(&m->pos, path + *path * 4) < d) {
                walker_set_path(m, path, 0, *path - 1);
            } else {
                walker_set_path(m, path, *path - 1, 0);
            }
            p->t3BC = (p->h3A8);
        }
        if (tyhrranoid_can_engage((u8 *)m) != 0) {
            if (func_003883C8(&p->t3BC) != 0) {
                tyhrranoid_path_or_engage(m);
            }
        } else if (walker_follow_path_by_index(m, p->w384) != 0) {
            moby_set_state((u8 *)m, 5, -1);
            break;
        }
        break;
    case 6:
        if (moby_state_entered(m) != 0) {
            s32 *path = path_table_kerwan_us[p->w380];
            p->path = path;
            buf[0] = m->pos;
            p->h218 = path_nearest_point(buf, path, 1);
            p->h21A = 0;
        }
        if (tyhrranoid_can_engage((u8 *)m) != 0) {
            tyhrranoid_start_engage((u8 *)m);
        } else if (walker_follow_path_by_index(m, p->w380) != 0) {
            moby_set_state((u8 *)m, 5, -1);
            break;
        }
        break;
    case 7:
        if (moby_state_entered(m) != 0) {
            s32 *path = path_table_kerwan_us[p->w388];
            p->path = path;
            buf[0] = m->pos;
            p->h218 = path_nearest_point(buf, path, 1);
            p->h21A = *path - 1;
        }
        if (walker_follow_path_by_index(m, p->w388) != 0) {
            m->b95 = 1;
            tyhrranoid_path_or_engage(m);
        }
        break;
    case 8:
        if (moby_state_entered(m) != 0) {
            s32 *path;
            walker_set_speed_params((u8 *)p + 0x150, p->f3A0 * 0.0166666675f, p->f3A0 * 0.00027777778450399637f, p->f3A0 * 0.00027777778450399637f);
            path = path_table_kerwan_us[p->w380];
            p->path = path;
            buf[0] = m->pos;
            p->h218 = path_nearest_point(buf, path, 1);
            p->h21A = *path - 1;
        }
        if (tyhrranoid_can_engage((u8 *)m) == 0) {
            moby_set_state((u8 *)m, 9, -1);
            break;
        }
        if (tyhrranoid_fly_path(m, p->w380) != 0) {
            tyhrranoid_start_attack((u8 *)m);
        }
        break;
    case 9:
        tyhrranoid_hover(m);
        if (moby_state_entered(m) != 0) {
            p->t3BC = (tyhrranoid_wait_frames_us + func_0037E1D8((f32)(tyhrranoid_wait_frames_us) * tyhrranoid_timer_random_fraction_us));
        }
        if (tyhrranoid_can_engage((u8 *)m) != 0) {
            tyhrranoid_path_or_attack((u8 *)m);
        } else if (func_003883C8(&p->t3BC) != 0) {
            if (p->w384 != -1) {
                if (p->w380 != -1) {
                    moby_set_state((u8 *)m, 3, -1);
                } else {
                    moby_set_state((u8 *)m, 2, -1);
                }
            } else {
                if (m->anim2 != 0x18) {
                    func_003BE4F0((u8 *)m, 0x18, 0, 0xA);
                }
                moby_set_state((u8 *)m, 1, -1);
            }
        }
        break;
    case 10:
        if (moby_state_entered(m) != 0) {
            walker_set_speed_params((u8 *)p + 0x150, p->f3A4 * 0.0166666675f, p->f3A4 * 0.00027777778450399637f, p->f3A4 * 0.00027777778450399637f);
            p->tgt = tyhrranoid_pick_spot(m, p->w390, 1);
        }
        if (tyhrranoid_can_engage((u8 *)m) == 0) {
            moby_set_state((u8 *)m, 9, -1);
            break;
        }
        if ((tyhrranoid_fly_to_point(m, p->tgt + 12) & 0x80) || func_00388800(&m->pos, p->tgt + 12) < 0.5f) {
            if (m->anim2 != 0x1A) {
                func_003BE4F0((u8 *)m, 0x1A, 0, 0xC);
            }
            moby_set_state((u8 *)m, 0xD, -1);
            break;
        }
        break;
    case 11:
        walker_turn_towards(func_00388A28(p->tx - m->pos.x, p->ty - m->pos.y), m);
        tyhrranoid_hover(m);
        if (m->b60 & 2) {
            if (m->anim2 != 0xA) {
                func_003BE4F0((u8 *)m, 0xA, 0, 0);
            }
            moby_set_state((u8 *)m, 0xC, -1);
            break;
        }
        break;
    case 12:
        walker_turn_towards(func_00388A28(p->tx - m->pos.x, p->ty - m->pos.y), m);
        tyhrranoid_hover(m);
        if (moby_state_entered(m) != 0) {
            p->t3BC = (tyhrranoid_aim_hold_frames_us + func_0037E1D8((f32)(tyhrranoid_aim_hold_frames_us) * tyhrranoid_timer_random_fraction_us));
        }
        if (func_003883C8(&p->t3BC) != 0) {
            if (m->anim2 != 0xB) {
                func_003BE4F0((u8 *)m, 0xB, 0xC, 0);
            }
            moby_set_state((u8 *)m, 0xD, -1);
            break;
        }
        break;
    case 13:
        walker_turn_towards(func_00388A28(p->tx - m->pos.x, p->ty - m->pos.y), m);
        if (moby_state_entered(m) != 0) {
            p->t3BC = tyhrranoid_fire_frames_us + 1;
        }
        if ((m->b60 & 2) && func_003883C8(&p->t3BC) != 0) {
            if (m->anim2 != 0x18) {
                func_003BE4F0((u8 *)m, 0x18, 0, 0x10);
            }
            moby_set_state((u8 *)m, 0xF, -1);
        }
        if (anim_frame_reached_us(57.0f, m) != 0 && m->anim == 0x1A) {
            tyhrranoid_four_eyed_volley_fire_us(m);
        }
        break;
    case 14:
        walker_turn_towards(func_00388A28(p->tx - m->pos.x, p->ty - m->pos.y), m);
        tyhrranoid_hover(m);
        if (m->b60 & 2) {
            if (m->anim2 != 0xA) {
                func_003BE4F0((u8 *)m, 0xA, 0, 0);
            }
            moby_set_state((u8 *)m, 0xF, -1);
            break;
        }
        break;
    case 15:
        walker_turn_towards(func_00388A28(p->tx - m->pos.x, p->ty - m->pos.y), m);
        tyhrranoid_hover(m);
        if (m->b60 & 2) {
            if (tyhrranoid_can_engage((u8 *)m) == 0) {
                if (m->anim2 != 0x18) {
                    func_003BE4F0((u8 *)m, 0x18, 0, 6);
                }
                moby_set_state((u8 *)m, 9, -1);
            } else {
                tyhrranoid_start_attack((u8 *)m);
            }
        }
        break;
    case 16:
        if (moby_state_entered(m) != 0) {
            m->b95 = 1;
            p->w188 &= ~0x414;
            p->f17C = 0.011111111380159855f;
            p->f3C8 = 0.13333334028720856f;
        }
        if (p->b3AE != 0) {
            walker_step_in_place(m);
            damage_info_fill((TyhrranoidDamageInfo *)buf, m, 0x08000000, 1.0f, &D_L13_001D66B0_003AA178);
            ((TyhrranoidDamageInfo *)buf)->b18 = 0;
            ((TyhrranoidDamageInfo *)buf)->b19 = 1;
            ((TyhrranoidDamageInfo *)buf)->h1A = m->hAA;
            func_003BDA38(m, 0, &buf[3]);
            func_003CF790(1.5f, &buf[3], 0x10, m, (TyhrranoidDamageInfo *)buf);
            if (m->pos.z <= func_003BE7F0(0.5f, &m->pos, 0, 0)) {
                p->f17C = 0.0027222223579883575f;
                moby_gravity_up(m, &d, 1);
                matrix_align_to_down(&m->vel, &d, 0);
                m->fF0 = 0.0f;
                m->fF4 = 0.0f;
                if (m->anim2 != 4) {
                    func_003BE4F0((u8 *)m, 4, 1, 4);
                }
                moby_set_state((u8 *)m, 0x11, -1);
                if (p->b3AE != 0 && m->anim2 != 0x19) {
                    func_003BE4F0((u8 *)m, 0x19, 0, 4);
                }
            }
        } else if (enemy_knockback_update(m, (u8 *)p + 0x70) & 2) {
            p->f17C = 0.0027222223579883575f;
            moby_gravity_up(m, buf, 1);
            matrix_align_to_down(&m->vel, buf, 0);
            m->fF0 = 0.0f;
            m->fF4 = 0.0f;
            walker_set_turn_params((u8 *)p + 0x150, D_L13_001DE6C0 * 0.017453292f * 0.0166666675f, D_L13_001DE6C4 * 0.017453292f * 0.00027777778450399637f, D_L13_001DE6C8 * 0.017453292f * 0.00027777778450399637f);
            tyhrranoid_start_engage((u8 *)m);
        }
        break;
    case 17:
        walker_step_in_place(m);
        if (anim_frame_reached_us(20.0f, m) != 0) {
            walker_set_turn_params((u8 *)p + 0x150, D_L13_001DE6C0 * 0.017453292f * 0.0166666675f, D_L13_001DE6C4 * 0.017453292f * 0.00027777778450399637f, D_L13_001DE6C8 * 0.017453292f * 0.00027777778450399637f);
            tyhrranoid_start_engage((u8 *)m);
        }
    case 18:
        if (m->b60 & 2) {
            walker_set_turn_params((u8 *)p + 0x150, D_L13_001DE6C0 * 0.017453292f * 0.0166666675f, D_L13_001DE6C4 * 0.017453292f * 0.00027777778450399637f, D_L13_001DE6C8 * 0.017453292f * 0.00027777778450399637f);
            tyhrranoid_start_engage((u8 *)m);
        }
        break;
    case 19:
        if (moby_state_entered(m) != 0) {
            s32 *path = path_table_kerwan_us[p->w380];
            p->path = path;
            buf[0] = m->pos;
            p->h218 = path_nearest_point(buf, path, 0);
            p->h21A = *path - 1;
        }
        if (tyhrranoid_can_engage((u8 *)m) == 0) {
            goto walk;
        }
        if (walker_follow_path_by_index(m, p->w380) != 0) {
            tyhrranoid_start_engage((u8 *)m);
        }
        break;
    case 20:
        walker_step_in_place(m);
        if (moby_state_entered(m) != 0) {
            if (m->prev != m->state) {
                p->t3BC = (tyhrranoid_wait_frames_us + func_0037E1D8((f32)(tyhrranoid_wait_frames_us) * tyhrranoid_timer_random_fraction_us));
            }
            p->t3BE = (tyhrranoid_wait_fidget_frames_us + func_0037E1D8((f32)(tyhrranoid_wait_fidget_frames_us) * tyhrranoid_timer_random_fraction_us));
        }
        if (tyhrranoid_can_engage((u8 *)m) != 0) {
            tyhrranoid_path_or_engage(m);
            break;
        }
        if (func_003883C8(&p->t3BC) != 0) {
            if (p->w384 != -1 && m->b95 != 0) {
                tyhrranoid_start_move_seq2_us(m);
                if (p->w380 != -1) {
                    moby_set_state((u8 *)m, 6, -1);
                } else {
                    moby_set_state((u8 *)m, 5, -1);
                }
            } else {
                moby_set_state((u8 *)m, 4, -1);
            }
            break;
        }
        if (m->anim == m->anim2) {
            if (m->anim == 0) {
                if (func_003883C8(&p->t3BE) != 0 && m->anim2 != 1) {
                    func_003BE4F0((u8 *)m, 1, 0, 3);
                }
            } else if (m->b60 & 2) {
                func_003BE4F0((u8 *)m, 0, 0, 3);
                moby_set_state((u8 *)m, 0x14, -1);
            }
        }
        break;
    case 21:
        if (moby_state_entered(m) != 0) {
            p->tgt = tyhrranoid_pick_spot(m, p->w394, 0);
        }
        if (tyhrranoid_can_engage((u8 *)m) == 0) {
            goto walk;
        }
        if (walker_step_facing_point(m, p->tgt + 12) & 0x80) {
            if (func_00389468(func_00388A28(p->tx - m->pos.x, p->ty - m->pos.y), m->fF8) > D_L13_001DE6D0 * 0.017453292f) {
                moby_set_state((u8 *)m, 0x16, -1);
                break;
            }
            tyhrranoid_choose_attack((u8 *)m);
        }
        break;
    case 23:
        if (moby_state_entered(m) != 0) {
            p->tgt = tyhrranoid_pick_spot(m, p->w38C, 0);
        }
        if (tyhrranoid_can_engage((u8 *)m) == 0) {
            goto walk;
        }
        if (walker_step_facing_point(m, p->tgt + 12) & 0x80) {
            f32 deg = 0.017453292f;
            if (func_00389468(func_00388A28(p->tx - m->pos.x, p->ty - m->pos.y), m->fF8) > D_L13_001DE6D0 * deg) {
                if (m->anim2 != 2) {
                    func_003BE4F0((u8 *)m, 2, 0, 4);
                }
                moby_set_state((u8 *)m, 0x18, -1);
                break;
            }
                if (func_00389468(m->fF8, func_00388A28(p->tgt[0], p->tgt[1]) > D_L13_001DE6D4 * deg ? 1.0f : 0.0f) == 0.0f) {
                if (m->anim2 != 6) {
                    func_003BE4F0((u8 *)m, 6, 0, 4);
                }
                moby_set_state((u8 *)m, 0x19, -1);
                break;
            }
            tyhrranoid_choose_attack((u8 *)m);
        }
        break;
    case 24:
        {
            f32 deg = 0.017453292f;
            u8 *q = (u8 *)p + 0x150;
            f32 a = func_00388A28(p->tx - m->pos.x, p->ty - m->pos.y);
            walker_step_in_place_yaw(a, m);
            m->f48 = *(f32 *)(q + 0xB4) * tyhrranoid_turn_anim_speed_us;
            if (func_00389468(m->fF8, a) < D_L13_001DE6D0 * 0.5f * deg) {
                if (func_00389468(m->fF8, func_00388A28(p->tgt[0], p->tgt[1]) > D_L13_001DE6D4 * deg ? 1.0f : 0.0f) == 0.0f) {
                    if (m->anim2 != 6) {
                        func_003BE4F0((u8 *)m, 6, 0, 4);
                    }
                    moby_set_state((u8 *)m, 0x19, -1);
                    break;
                }
                tyhrranoid_choose_attack((u8 *)m);
            }
        }
        break;
    case 25:
        walker_step_in_place(m);
        if (m->b60 & 2) {
            if (m->anim2 != 7) {
                func_003BE4F0((u8 *)m, 7, 0, 4);
            }
            moby_set_state((u8 *)m, 0x1A, -1);
            break;
        }
        break;
    case 26:
        walker_step_in_place(m);
        if (moby_state_entered(m) != 0) {
            p->t3BC = (D_L13_001DE708 + func_0037E1D8((f32)(D_L13_001DE708) * tyhrranoid_timer_random_fraction_us));
        }
        if (func_003883C8(&p->t3BC) != 0) {
            if (m->anim2 != 8) {
                func_003BE4F0((u8 *)m, 8, 0, 4);
            }
            moby_set_state((u8 *)m, 0x1B, -1);
            break;
        }
        break;
    case 27:
        walker_step_in_place(m);
        if (m->b60 & 2) {
            tyhrranoid_start_move_seq2_us(m);
            moby_set_state((u8 *)m, 0x16, -1);
            break;
        }
        break;
    case 22:
        {
            f32 a = func_00388A28(p->tx - m->pos.x, p->ty - m->pos.y);
            walker_step_in_place_yaw(a, m);
            if (func_00389468(m->fF8, a) < D_L13_001DE6D0 * 0.5f * 0.017453292f) {
                tyhrranoid_choose_attack((u8 *)m);
            }
        }
        break;
    case 28:
        walker_step_in_place(m);
        tyhrranoid_aim_joint(m);
        if (m->b60 & 2) {
            if (m->anim2 != 0xA) {
                func_003BE4F0((u8 *)m, 0xA, 0, 0);
            }
            moby_set_state((u8 *)m, 0x1D, -1);
            break;
        }
        break;
    case 29:
        walker_step_in_place(m);
        tyhrranoid_aim_joint(m);
        if (moby_state_entered(m) != 0) {
            p->t3BC = (tyhrranoid_aim_hold_frames_us + func_0037E1D8((f32)(tyhrranoid_aim_hold_frames_us) * tyhrranoid_timer_random_fraction_us));
        }
        if (func_003883C8(&p->t3BC) != 0) {
            if (m->anim2 != 0xB) {
                func_003BE4F0((u8 *)m, 0xB, 0xC, 0);
            }
            moby_set_state((u8 *)m, 0x1E, -1);
            break;
        }
        break;
    case 30:
        walker_step_in_place(m);
        tyhrranoid_aim_joint(m);
        if (moby_state_entered(m) != 0) {
            p->t3BC = tyhrranoid_fire_frames_us + 1;
        }
        if (m->b60 & 2) {
            if (func_003883C8(&p->t3BC) != 0) {
                if (m->anim2 != 0xC) {
                    func_003BE4F0((u8 *)m, 0xC, 0, 0);
                }
                moby_set_state((u8 *)m, 0x1F, -1);
                break;
            }
            tyhrranoid_four_eyed_volley_fire_us(m);
        }
        break;
    case 31:
        walker_step_in_place(m);
        tyhrranoid_aim_joint(m);
        if (anim_frame_reached_us(33.0f, m) != 0) {
            if (m->b95 == 2) {
                tyhrranoid_start_move_seq3_us(m);
                moby_set_state((u8 *)m, 7, -1);
                break;
            }
            goto back;
        }
        break;
    case 32:
        walker_step_in_place(m);
        tyhrranoid_aim_joint(m);
        if (m->b60 & 2) {
            if (m->b95 == 2) {
                tyhrranoid_start_move_seq3_us(m);
                moby_set_state((u8 *)m, 7, -1);
                break;
            }
            goto back;
        }
        break;
    case 33:
        {
            f32 t;
            walker_step_in_place(m);
            t = moby_anim_frame_number(m);
            if (t > 17.0f && t < 24.0f) {
                tyhrranoid_four_eyed_melee_hit(m);
            }
            if (m->b60 & 2) {
            back:
                if (tyhrranoid_can_engage((u8 *)m) != 0) {
                    tyhrranoid_start_engage((u8 *)m);
                } else {
                walk:
                    if (m->anim2 != 1) {
                        func_003BE4F0((u8 *)m, 1, 0, 4);
                    }
                    moby_set_state((u8 *)m, 0x14, -1);
                    break;
                }
            }
        }
        break;
    case 34:
        {
            s32 r;
            walker_step_in_place(m);
            r = enemy_knockback_update(m, (u8 *)p + 0x70);
            if (r & 1) {
                tyhrranoid_die(m);
                death_list_add(m, 0, func_L13_003AC890_003AA178);
            } else if (r & 2) {
                if (p->b3AB == 0 && p->b3AF == 0 && p->w388 != -1 && p->f30 < p->h34 * p->f3C4) {
                    tyhrranoid_start_move_seq3_us(m);
                    m->b95 = 2;
                    moby_set_state((u8 *)m, 7, -1);
                    p->b3AF = 1;
                } else {
                    tyhrranoid_start_engage((u8 *)m);
                }
            }
        }
        break;
    case 38:
        {
            if (moby_state_entered(m) != 0) {
                walker_set_speed_params((u8 *)p + 0x150, tyhrranoid_path_max_speed_us * 0.0166666675f, tyhrranoid_path_acceleration_us * 0.00027777778450399637f, tyhrranoid_path_deceleration_us * 0.00027777778450399637f);
            }
            if (p->f3DC < 1.0f) {
                p->f3DC += tyhrranoid_appear_scale_rate_us * 0.0166666675f;
                if (p->f3DC > 1.0f) {
                    p->f3DC = 1.0f;
                }
                m->scale = m->cls->f24 * p->f3DC;
            }
            if (m->alpha < 0x7F) {
                m->alpha += (s32)(D_L13_001DE72C * 0.0166666675f * 127.0f);
                if ((s8)m->alpha < 0) {
                    m->alpha = 0x7F;
                }
                if (m->alpha == 0x7F) {
                    m->flags &= 0xD7FF;
                }
            }
            func_003886E8(10.0f, buf, &m->vel);
            vec_add_ab(buf, buf, &m->pos);
            tyhrranoid_fly_to_point(m, buf);
            m->h96++;
            if ((tyhrranoid_appear_frames_us) < m->h96) {
                m->scale = m->cls->f24;
                m->alpha = 0x7F;
                m->flags &= 0xD7FF;
                tyhrranoid_reset((u8 *)m, (u8 *)p);
            }
        }
        break;
    }
}
/* localdecomp:end func_L13_003AA178 */
