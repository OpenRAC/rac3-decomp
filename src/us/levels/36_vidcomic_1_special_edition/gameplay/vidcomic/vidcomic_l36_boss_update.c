#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_36.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"

#include "vu0.h"
#include "structs/moby.h"
#include "structs/vidcomic_1_special_edition_records.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L36_0034DBD0 */
__asm__(".extern D_L36_001DD404_pD3C4, 4");
__asm__(".extern D_L36_001DD3A0, 4");
__asm__(".extern D_L36_001DD39C, 4");
__asm__(".extern D_L36_001DD400_pD3C0, 4");
__asm__(".extern D_L36_001DD3FC_pD3BC, 4");
__asm__(".extern D_L36_001DD408_pD3C8, 4");
__asm__(".extern D_L36_001DD3A4, 4");
__asm__(".extern D_L36_001DD398_0034DBD0, 4");
__asm__(".extern D_L36_001DD41C_pD3DC, 4");
__asm__(".extern D_L36_001DD464, 4");
__asm__(".extern D_L36_001DD45C, 4");
__asm__(".extern D_L36_001DD474, 4");
__asm__(".extern D_L36_001DD46C, 4");
__asm__(".extern D_L36_001DD478, 4");
__asm__(".extern D_L36_001DD470, 4");
__asm__(".extern D_L36_001DD468, 4");
__asm__(".extern D_L36_001DD3BC_pD37C, 4");
__asm__(".extern D_L36_001DD3C0_pD380, 4");
__asm__(".extern D_L36_001DD420_0034DBD0, 4");
__asm__(".extern D_L36_001DD424_pD3E4, 4");
__asm__(".extern D_L36_001DD428_pD3E8, 4");
__asm__(".extern D_L36_001DD42C_pD3EC, 4");
__asm__(".extern D_L36_001DD430_pD3F0, 4");
__asm__(".extern D_L36_001DD434_pD3F4, 4");
__asm__(".extern D_L36_001DD438_pD3F8, 4");
__asm__(".extern D_L36_001DD43C, 4");
__asm__(".extern D_L36_001DD440_pD400, 4");
__asm__(".extern D_L36_001DD444, 4");
__asm__(".extern D_L36_001DD448, 4");
__asm__(".extern D_L36_001DD418_0034DBD0, 4");
extern s32 D_L36_001DD404_pD3C4;
extern s32 vidcomic_l36_boss_hover_anim_blend_ticks_us;
extern s32 vidcomic_l36_boss_hover_wave_period_frames_us;
extern f32 D_L36_001DD400_pD3C0;
extern f32 D_L36_001DD3FC_pD3BC;
extern s32 D_L36_001DD408_pD3C8;
extern f32 vidcomic_l36_boss_enter_body_distance_us;
extern f32 D_L36_001DD398_0034DBD0;
extern f32 D_L36_001DD41C_pD3DC;
extern f32 vidcomic_l36_boss_enter_max_speed_us;
extern f32 vidcomic_l36_boss_hover_move_damping_us;
extern s32 vidcomic_l36_boss_held_piece_bob_period_frames_us;
extern f32 vidcomic_l36_boss_held_piece_height_us;
extern f32 vidcomic_l36_boss_held_piece_bob_amplitude_us;
extern f32 vidcomic_l36_boss_held_piece_throw_distance_us;
extern s32 vidcomic_l36_boss_piece_hold_frames_us;
extern f32 D_L36_001DD3BC_pD37C;
extern f32 D_L36_001DD3C0_pD380;
extern s32 D_L36_001DD420_0034DBD0;
extern s32 D_L36_001DD424_pD3E4;
extern s32 D_L36_001DD428_pD3E8;
extern s32 D_L36_001DD42C_pD3EC;
extern s32 D_L36_001DD430_pD3F0;
extern s32 D_L36_001DD434_pD3F4;
extern s32 D_L36_001DD438_pD3F8;
extern s32 D_L36_001DD43C;
extern s32 D_L36_001DD440_pD400;
extern s32 D_L36_001DD444;
extern s32 vidcomic_l36_boss_intro_wait_frames_us;
extern s32 D_L36_001DD418_0034DBD0;
extern f32 D_L36_001E1870_0034DBD0;
extern f32 D_L36_001E1874_0034DBD0;
extern f32 D_L36_001E1878_0034DBD0;
extern f32 D_L36_001E187C_0034DBD0;
extern f32 D_L36_001E1880_0034DBD0;
extern f32 D_L36_001E1884_0034DBD0;
extern s32 D_L36_001DEEEC;
extern struct VidcomicL36BossRecord7 *D_L36_001DFB28_0034DBD0;
extern u8 *D_L36_001DFB1C_0034DBD0;
extern u8 *D_L36_001DFC00_0034DBD0;
extern s32 D_L36_001DF6C0_0034DBD0;
extern struct VidcomicL36BossPieceGrabSkips vidcomic_l36_boss_piece_grab_skips_us;
typedef struct R_0034E8C0 {
    u8 pad_00[0x40];
    VidcomicL36BossUpdateView unk_40[1];
} R_0034E8C0;
extern u8 vidcomic_level_request[];
extern struct Hero hero_us;
extern vu0_v4 hero_position_us;
extern f32 hero_position_y[];
extern s32 moby_state_entered(u8 *);
extern void moby_set_triggered(void *, s32);
extern void moby_play_sound_us(s32, s32, void *);
extern void moby_set_state(void *, s32, s32);
extern s32 explosion_spawn_us(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_sounds_stop(u8 *a0, s32 a1);
extern void vidcomic_l36_boss_init(u8 *);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern f32 angle_wrap_us(f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 lerp_us(f32, f32, f32);
extern s32 timer_tick_us(void *);
extern void moby_point_position_us(void *, s32, void *);
extern f32 vec_distance_us(void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern void vidcomic_move_with_gravity(void *, void *, void *, f32, f32, f32, f32, f32, f32, f32, s32);
extern void approach_eased_us(void *, void *, f32, f32, f32, f32);
extern void vidcomic_body_piece_update_points(u8 *);
extern void vidcomic_body_piece_throw(u8 *, void *);
extern u8 *vidcomic_body_grab_piece(u8 *, s32);
extern s32 vidcomic_enemy_spawn(void *, s32);
extern void vidcomic_boss_pick_attack(struct Moby *);
extern void vidcomic_boss_pick_spot(u8 *, s32);
extern void vidcomic_boss_steer(u8 *);
extern void vidcomic_boss_damage_update(u8 *);
extern s32 point_in_cuboid_us(void *, s32, s32);


/* Per-frame update of a moby with a state switch (0x42, 0, 1 and more): runs a sequence that moves
 * it along a path with lerp, plays a sound and an effect, and puts related mobys of class 0x1644
 * into their next state. */
void vidcomic_l36_boss_update_us(struct Moby *a0) {
    VidcomicL36BossVars *s;
    struct VidcomicL36BossRecord7 *p;
    struct Hero *hero;
    f32 x;
    f32 d;
    s32 i;
    s32 k;
    vu0_v4 w;

    s = a0->pvar;
    switch (a0->state) {
    case 0x42:
        if (moby_state_entered((u8 *)a0)) {
            moby_play_sound_us(3, 0, a0);
            vidcomic_level_request[0] = 1;
            for (p = D_L36_001DFB28_0034DBD0; p != 0; p = p->unk_28) {
                if (p->unk_AA == 0x1644 && (((VidcomicL36BossUpdateVars *)p->unk_68)->unk_A0 & 2)) {
                    moby_set_state(p, 0x42, -1);
                }
            }
            explosion_spawn_us(&a0->position, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, 0.9f, 0.0f, 0.0f, 2.0f,
                              1, 1, 0, 0, 1, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                              0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            a0->collision = 0;
            a0->mode_flags = (a0->mode_flags | 0x41) & ~0x1000;
            moby_sounds_stop((u8 *)a0, 1);
        }
        break;
    case 0:
        vidcomic_l36_boss_init((u8 *)a0);
        moby_set_state(a0, 5, -1);
        break;
    case 1:
        if (moby_state_entered((u8 *)a0)) {
            s->unk_D0 = D_L36_001DD404_pD3C4;
            a0->class_byte = 0;
            if (a0->cur_seq != 1) {
                moby_anim_blend_us(a0, 1, 0, vidcomic_l36_boss_hover_anim_blend_ticks_us);
            }
            a0->in_view = 1;
            a0->mode_flags &= ~1;
        }
        if (a0->class_byte == 0) {
            a0->opacity = (1.0f - (f32)s->unk_D0 / (f32)D_L36_001DD404_pD3C4) * 128.0f;
            x = angle_wrap_us((f32)(s->unk_D0 % vidcomic_l36_boss_hover_wave_period_frames_us) * 6.2831855f / (f32)vidcomic_l36_boss_hover_wave_period_frames_us);
            s->unk_B0.x = lerp_us(s->unk_114, s->unk_118,
                                               D_L36_001DD3FC_pD3BC + D_L36_001DD400_pD3C0 * fast_cos_us(x));
            hero = &hero_us;
            s->unk_B0.y = hero->pos.y;
            s->unk_B0.z = lerp_us(s->unk_11C, s->unk_120,
                                               D_L36_001DD3FC_pD3BC + D_L36_001DD400_pD3C0 * fast_sin_us(x));
            if (timer_tick_us(&s->unk_D0)) {
                s->unk_B0.x = lerp_us(s->unk_114, s->unk_118, 0.5f);
                s->unk_B0.y = hero->pos.y;
                s->unk_B0.z = lerp_us(s->unk_11C, s->unk_120, 0.5f);
                s->unk_D0 = D_L36_001DD408_pD3C8;
                a0->class_byte = 1;
            }
        } else if (a0->class_byte == 1) {
            if (timer_tick_us(&s->unk_D0)) {
                if (a0->cur_seq != 3) {
                    moby_anim_blend_us(a0, 3, 0, vidcomic_l36_boss_hover_anim_blend_ticks_us);
                }
                moby_point_position_us(s->moby, 2, &s->unk_B0);
                s->unk_B0.y = hero_position_y[0];
                a0->class_byte = 2;
            }
        } else {
            {
            vu0_v4 v;

            v.x = lerp_us(s->unk_114, s->unk_118, 0.5f);
            v.y = hero_position_y[0];
            v.z = lerp_us(s->unk_11C, s->unk_120, 0.5f);
            d = vec_distance_us(&a0->position, &s->unk_B0);
            a0->opacity = d * 128.0f / vec_distance_us(&v, &s->unk_B0);
            }
            if (vec_distance_us(&a0->position, &s->unk_B0) < vidcomic_l36_boss_enter_body_distance_us) {
                f32 h;
                f32 t;

                a0->collision = 0;
                a0->mode_flags = (a0->mode_flags | 0x41) & ~0x1000;
                moby_sounds_stop((u8 *)a0, 1);
                h = s->unk_34;
                t = (((VidcomicL36BossBodyVars *)((VidcomicL36BossVarsMoby *)s->moby)->unk_68))->unk_04;
                D_L36_001E1884_0034DBD0 = h;
                D_L36_001E1880_0034DBD0 = h;
                D_L36_001E1874_0034DBD0 = t;
                D_L36_001E1870_0034DBD0 = t;
                D_L36_001E187C_0034DBD0 = t;
                D_L36_001E1878_0034DBD0 = t;
                moby_set_state(a0, 3, -1);
            }
        }
        vec_sub_ba(&w, &s->unk_B0, &a0->position);
        vec_set_length_us(&w, &w, D_L36_001DD398_0034DBD0);
        vec_add_ab(&s->velocity, &s->velocity, &w);
        vidcomic_move_with_gravity(a0, &a0->position, &s->velocity, 0.0f,
                          D_L36_001DD41C_pD3DC * a0->scale / ((struct VidcomicL36BossRecord3 *)a0->pclass)->unk_24,
                          vidcomic_l36_boss_enter_max_speed_us, vidcomic_l36_boss_enter_max_speed_us, vidcomic_l36_boss_enter_max_speed_us, vidcomic_l36_boss_hover_move_damping_us, 0.0f, 0);
        break;
    case 2:
        if (moby_state_entered((u8 *)a0)) {
            a0->mode_flags &= ~0x41;
            a0->mode_flags |= ((struct VidcomicL36BossRecord3 *)a0->pclass)->unk_44 & 0x1000;
            a0->collision = ((struct VidcomicL36BossRecord3 *)a0->pclass)->collision;
            ((struct VidcomicL36BossRecord6 *)s->moby2)->unk_34 &= ~0x41;
            ((struct VidcomicL36BossRecord6 *)s->moby2)->unk_34 |= ((struct VidcomicL36BossRecord3 *)((struct VidcomicL36BossRecord6 *)s->moby2)->unk_24)->unk_44 & 0x1000;
            ((struct VidcomicL36BossRecord6 *)s->moby2)->collision = ((struct VidcomicL36BossRecord3 *)((struct VidcomicL36BossRecord6 *)s->moby2)->unk_24)->collision;
            qzero(&s->velocity);
            a0->opacity = 0x80;
            s->unk_D4 = 1;
            s->state2 = -1;
            s->state = 3;
        }
        if (s->state == 2) {
            for (i = 0; i < 4; i++) {
                struct VidcomicL36BossRecord4 *e = (struct VidcomicL36BossRecord4 *)s->unk_134[i];

                if (e != 0 && (*(VidcomicL36BossUpdateVidcomicBodyPieceVars **)&e->unk_68)->unk_5C == 1) {
                    vu0_v4 v;
                    vu0_v4 w2;

                    v = e->unk_10;
                    v.z = ((struct VidcomicL36BossRecord2 *)s->unk_110)->unk_38 + vidcomic_l36_boss_held_piece_height_us;
                    v.z = v.z + vidcomic_l36_boss_held_piece_bob_amplitude_us * fast_cos_us((f32)(D_L36_001DF6C0_0034DBD0 % vidcomic_l36_boss_held_piece_bob_period_frames_us) * 6.2831855f /
                                                               (f32)vidcomic_l36_boss_held_piece_bob_period_frames_us);
                    approach_eased_us(s->unk_134[i] + 0x18, &s->unk_144[i], v.z, 0.004166666883975267f, 0.004166666883975267f,
                                  0.0833333358168602f);
                    if (vec_distance_us(&v, s->unk_134[i] + 0x10) < vidcomic_l36_boss_held_piece_throw_distance_us &&
                        timer_tick_us(&s->unk_154[i])) {
                        vidcomic_body_piece_update_points(s->unk_134[i]);
                        vec_sub_ab(&w2, &hero_position_us, &(*(VidcomicL36BossUpdateVidcomicBodyPieceVars **)&((struct Moby *)s->unk_134[i])->pvar)->unk_00);
                        vec_set_length_us(&w2, &w2, 0.1666666716337204f);
                        vidcomic_body_piece_throw(s->unk_134[i], &w2);
                        s->unk_134[i] = 0;
                    }
                }
            }
        } else {
            for (k = 0; k < 4; k++) {
                if (s->unk_134[k] != 0) {
                    (*(VidcomicL36BossUpdateVidcomicBodyPieceVars **)&((struct Moby *)s->unk_134[k])->pvar)->unk_5C = 0;
                }
                s->unk_134[k] = 0;
                s->unk_144[k] = 0;
                s->unk_154[k] = vidcomic_l36_boss_piece_hold_frames_us;
            }
        }
        switch (s->state) {
        case 0:
            if (s->unk_D4) {
                s->unk_D4 = 0;
                if (a0->cur_seq != 1) {
                    moby_anim_blend_us(a0, 1, 0, vidcomic_l36_boss_hover_anim_blend_ticks_us);
                }
                s->unk_D0 = D_L36_001DD420_0034DBD0;
            }
            s->unk_B0 = hero_position_us;
            if (timer_tick_us(&s->unk_D0)) {
                vidcomic_boss_pick_attack(a0);
            }
            break;
        case 3:
            if (s->unk_D4) {
                s->unk_D4 = 0;
                s->counter = 0;
                if (a0->cur_seq != 2) {
                    moby_anim_blend_us(a0, 2, 0, vidcomic_l36_boss_hover_anim_blend_ticks_us);
                }
                vidcomic_boss_pick_spot((u8 *)a0, 5);
                moby_set_triggered(s->moby2, 1);
                (((VidcomicL36BossPartnerVars *)((VidcomicL36BossVarsMoby2 *)s->moby2)->unk_68))->unk_78 = D_L36_001DD444;
                s->unk_D0 = 5;
            }
            if (s->counter) {
                if (timer_tick_us(&s->unk_D0)) {
                    vidcomic_boss_pick_attack(a0);
                }
            } else if (timer_tick_us(&s->unk_D0) && (s->moby2)[0x20] == 0x42) {
                s->counter = s->counter + 1;
                s->unk_D0 = D_L36_001DD440_pD400;
                if (a0->cur_seq != 1) {
                    moby_anim_blend_us(a0, 1, 0, vidcomic_l36_boss_hover_anim_blend_ticks_us);
                }
            }
            break;
        case 1:
            if (s->unk_D4) {
                s->unk_D4 = 0;
                s->counter = 0;
                if (a0->cur_seq != 3) {
                    moby_anim_blend_us(a0, 3, 0, vidcomic_l36_boss_hover_anim_blend_ticks_us);
                }
                vidcomic_boss_pick_spot((u8 *)a0, 7);
                s->unk_D0 = D_L36_001DD438_pD3F8;
            }
            if (timer_tick_us(&s->unk_D0)) {
                if (s->counter < D_L36_001DD434_pD3F4) {
                    vidcomic_enemy_spawn(D_L36_001DFC00_0034DBD0 +
                                          ((((VidcomicL36BossBodyVars *)((VidcomicL36BossVarsMoby *)s->moby)->unk_68))->unk_84[s->counter % 2]
                                           << 7) +
                                          0x30,
                                      -1);
                    if (++s->counter == D_L36_001DD434_pD3F4) {
                        if (a0->cur_seq != 1) {
                            moby_anim_blend_us(a0, 1, 0, vidcomic_l36_boss_hover_anim_blend_ticks_us);
                        }
                        s->unk_D0 = D_L36_001DD430_pD3F0;
                    } else {
                        s->unk_D0 = D_L36_001DD438_pD3F8;
                    }
                } else {
                    vidcomic_boss_pick_attack(a0);
                }
            }
            break;
        case 2:
            if (s->unk_D4) {
                s->unk_D4 = 0;
                s->unk_D0 = D_L36_001DD42C_pD3EC;
                s->counter = 0;
                if (a0->cur_seq != 3) {
                    moby_anim_blend_us(a0, 3, 0, vidcomic_l36_boss_hover_anim_blend_ticks_us);
                }
                vidcomic_boss_pick_spot((u8 *)a0, 7);
            }
            if (timer_tick_us(&s->unk_D0) && s->counter < D_L36_001DD428_pD3E8) {
                if (s->unk_134[s->counter] == 0) {
                    struct VidcomicL36BossPieceGrabSkips tbl = vidcomic_l36_boss_piece_grab_skips_us;

                    s->unk_134[s->counter] =
                        vidcomic_body_grab_piece(s->moby, tbl.unk_00[s->counter]);
                }
                if (++s->counter == D_L36_001DD428_pD3E8) {
                    if (a0->cur_seq != 1) {
                        moby_anim_blend_us(a0, 1, 0, vidcomic_l36_boss_hover_anim_blend_ticks_us);
                    }
                    s->unk_D0 = D_L36_001DD424_pD3E4;
                } else {
                    s->unk_D0 = D_L36_001DD42C_pD3EC;
                }
            }
            if (s->unk_D0 == 0 && s->unk_134[0] == 0 && s->unk_134[1] == 0 &&
                s->unk_134[2] == 0 && s->unk_134[3] == 0) {
                vidcomic_boss_pick_attack(a0);
            }
            break;
        case 4:
            if (s->unk_D4) {
                s->unk_D4 = 0;
                moby_play_sound_us(4, 0, a0);
                if (a0->cur_seq != 4) {
                    moby_anim_blend_us(a0, 4, 0, vidcomic_l36_boss_hover_anim_blend_ticks_us);
                }
                if (s->state2 == 3) {
                    (((VidcomicL36BossPartnerVars *)((VidcomicL36BossVarsMoby2 *)s->moby2)->unk_68))->unk_78 = 0;
                }
                vidcomic_boss_pick_spot((u8 *)a0, 7);
            }
            if (a0->anim_flags & 2) {
                if (s->state2 == 0 || s->state2 == 2) {
                    s->state = s->state2;
                    vidcomic_boss_pick_attack(a0);
                } else {
                    if (a0->cur_seq != 3) {
                        moby_anim_blend_us(a0, 3, 0, vidcomic_l36_boss_hover_anim_blend_ticks_us);
                    }
                    s->state = s->state2;
                    s->state2 = 4;
                }
            }
            break;
        }
        if (lerp_us(s->unk_114, s->unk_118, 1.0f - D_L36_001DD3BC_pD37C) < s->unk_B0.x) {
            s->unk_B0.x = lerp_us(s->unk_114, s->unk_118, 1.0f - D_L36_001DD3BC_pD37C);
        } else if (s->unk_B0.x < lerp_us(s->unk_114, s->unk_118, D_L36_001DD3BC_pD37C)) {
            s->unk_B0.x = lerp_us(s->unk_114, s->unk_118, D_L36_001DD3BC_pD37C);
        }
        if (lerp_us(s->unk_11C, s->unk_120, 1.0f - D_L36_001DD3C0_pD380) < s->unk_B0.z) {
            s->unk_B0.z = lerp_us(s->unk_11C, s->unk_120, 1.0f - D_L36_001DD3C0_pD380);
        } else if (s->unk_B0.z < lerp_us(s->unk_11C, s->unk_120, D_L36_001DD3C0_pD380)) {
            s->unk_B0.z = lerp_us(s->unk_11C, s->unk_120, D_L36_001DD3C0_pD380);
        }
        vidcomic_boss_steer((u8 *)a0);
        break;
    case 3:
        if (moby_state_entered((u8 *)a0)) {
            VidcomicL36BossBodyVars *m = ((struct VidcomicL36BossRecord5 *)s->moby)->unk_68;

            m->unk_00 = m->unk_04;
            moby_set_triggered(s->moby, 1);
        } else if ((s->moby)[0x20] == 0x42) {
            s->unk_EC = s->unk_EC + 1;
            moby_point_position_us(s->moby, 0, s->moby2 + 0x10);
            ((struct VidcomicL36BossRecord6 *)s->moby2)->unk_14 = hero_position_y[0];
            moby_point_position_us(s->moby, 4, &a0->position);
            if (s->unk_EC >= D_L36_001DD418_0034DBD0) {
                moby_set_state(a0, 2, -1);
            } else {
                moby_set_state(a0, 4, -1);
            }
        }
        if ((s->moby)[0x20] != 0x42) {
            if (s->unk_EC == 0) {
                D_L36_001E1870_0034DBD0 = (((VidcomicL36BossBodyVars *)((VidcomicL36BossVarsMoby *)s->moby)->unk_68))->unk_00 < 0.0f ? 0.0f : (((VidcomicL36BossBodyVars *)((VidcomicL36BossVarsMoby *)s->moby)->unk_68))->unk_00;
            } else {
                D_L36_001E1878_0034DBD0 = (((VidcomicL36BossBodyVars *)((VidcomicL36BossVarsMoby *)s->moby)->unk_68))->unk_00 < 0.0f ? 0.0f : (((VidcomicL36BossBodyVars *)((VidcomicL36BossVarsMoby *)s->moby)->unk_68))->unk_00;
            }
        } else if (s->unk_EC == 1) {
            D_L36_001E1870_0034DBD0 = 0.0f;
        } else {
            D_L36_001E1878_0034DBD0 = 0.0f;
        }
        if ((s->moby)[0x20] == 5) {
            VidcomicL36BossPartnerVars *q = ((struct VidcomicL36BossRecord6 *)s->moby2)->partner_pvars;

            (s->moby2)[0x20] = 5;
            q->unk_7C = 1;
            q->unk_60 = ((struct VidcomicL36BossRecord5 *)s->moby)->unk_10;
        }
        if ((s->moby)[0x20] == 6) {
            ((struct VidcomicL36BossRecord6 *)s->moby2)->unk_34 |= 0x41;
            ((struct VidcomicL36BossRecord6 *)s->moby2)->unk_34 &= ~0x1000;
            ((struct VidcomicL36BossRecord6 *)s->moby2)->collision = 0;
            moby_sounds_stop(s->moby2, 1);
        }
        break;
    case 4:
        if (moby_state_entered((u8 *)a0)) {
            ((struct VidcomicL36BossRecord6 *)s->moby2)->unk_34 &= ~0x41;
            ((struct VidcomicL36BossRecord6 *)s->moby2)->unk_34 |= ((struct VidcomicL36BossRecord3 *)((struct VidcomicL36BossRecord6 *)s->moby2)->unk_24)->unk_44 & 0x1000;
            ((struct VidcomicL36BossRecord6 *)s->moby2)->collision = ((struct VidcomicL36BossRecord3 *)((struct VidcomicL36BossRecord6 *)s->moby2)->unk_24)->collision;
            moby_set_triggered(s->moby2, 1);
            (((VidcomicL36BossPartnerVars *)((VidcomicL36BossVarsMoby2 *)s->moby2)->unk_68))->unk_78 = D_L36_001DD43C;
        } else if ((s->moby2)[0x20] == 0x42) {
            moby_set_state(a0, 3, -1);
        }
        break;
    case 5:
        if (moby_state_entered((u8 *)a0)) {
            a0->in_view = 0;
            a0->mode_flags |= 1;
        }
        if (point_in_cuboid_us(&hero_position_us, s->cuboid_index, 0)) {
            moby_set_state(a0, 6, -1);
        }
        break;
    case 6:
        if (moby_state_entered((u8 *)a0)) {
            (*(R_0034E8C0 **)&((struct Moby *)s->unk_100)->pvar)->unk_40[s->unk_108].unk_0C = 1.0f;
            (*(R_0034E8C0 **)&((struct Moby *)s->unk_100)->pvar)->unk_40[s->unk_104].unk_0C = 0.0f;
            D_L36_001DEEEC = 0;
            moby_set_triggered(D_L36_001DFB1C_0034DBD0 + s->unk_F8 * 0x100, 1);
            s->unk_D0 = vidcomic_l36_boss_intro_wait_frames_us;
        }
        if (timer_tick_us(&s->unk_D0)) {
            a0->opacity = 0x80;
            moby_set_state(a0, 1, -1);
        }
        break;
    }
    vidcomic_boss_damage_update((u8 *)a0);
}
/* localdecomp:end func_L36_0034DBD0 */
