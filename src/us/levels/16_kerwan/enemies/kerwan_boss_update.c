#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_16.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"

#include "vu0.h"
#include "pvars/kerwan.h"
#include "structs/kerwan_records.h"

/* localdecomp:start func_L16_003C7DE8 */
/* `kerwan_boss_update_us`: Kerwan boss/enemy state machine (7348 bytes, level 16), matched by c5 from the
   retail asm state by state. Needs "-mvu0-use-vf0-vf2 ... @ps2as" on the file and the
   config/levels/divs_nops.txt line "`kerwan_boss_update_us` 1 0 0 1 0". Notes: the per-case locals
   (e5, ang8/ang8a, k, pp11/pp12) keep each case's own pseudo (lesson 3); the path-node lookups
   are a per-arm macro (NODE) or inline pointer helpers so the base is added first; "cur" is an
   unsigned long so the 0x218/0x214 compare loads with lwu. */
#include "vu0.h"

/* KEPT: these accesses go through a type of their own; the named field moves instructions. */
#define FLD(base, T, off) (((struct { u8 pad[off]; T v; } *)(base))->v)
extern f32 rand_range_us(f32, f32);
extern f32 rand_angle_us(void);
extern f32 vec_length_us(void *);
extern f32 vec_distance_xy_us(void *, void *);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_between_us(f32, f32);
extern f32 dist2_xy(void *, void *);
extern s32 moby_state_entered(struct Moby *);
extern s32 moby_substate_entered(void *);
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern s32 level_chunk_is_current_at(void *);
extern s32 moby_is_triggered(void *);
extern void vec_scale_us(void *, void *, f32);
extern void vec_set_length_us(void *, void *, f32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern void moby_point_position_us(struct Moby *, s32, void *);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_set_triggered(struct Moby *, s32);
extern s32 gui_set_screen_size_forward(void *);
extern f32 moby_anim_frame_number(void *);
extern s32 moby_set_state(void *, s32, s32);
extern s32 anim_frame_reached_us(void *, f32);
extern s32 kerwan_boss_upkeep_us(void *);
extern void kerwan_boss_timers_update(struct Moby *a0);
extern s32  kerwan_boss_move_us(void *, void *, f32, s32);
extern void kerwan_boss_lead_target(void *, f32 *, void *, f32 *, f32);
extern s32 kerwan_boss_mark_aim(void *);
extern s32 kerwan_boss_aim_point(void *, f32 *);
extern s32 kerwan_boss_jet_particles_us(void *);
extern void *kerwan_energy_ball_spawn(void *, f32 *, f32, f32);
extern s32 kerwan_energy_ball_launch(void *, f32 *, void *, s32);
extern s32  kerwan_energy_ball_hold(void *, f32, f32 *, void *);
extern s32 kerwan_boss_shot_spawn(void *, f32 *, f32 *, void *, f32, f32);

extern struct Hero hero_us;
extern s32 hero_health_us[];
extern s32 D_001A73E8[];
extern s16 D_001A4DBC[];
extern s32 D_L16_001DFC40_003C7DE8;
extern u8 *D_L16_001E015C_003C7DE8;
extern f32 D_L16_001DE95C_003C7DE8;
__asm__(".extern D_L16_001DE95C_003C7DE8, 4");
extern f32 kerwan_boss_throw_anim_speed_us;
__asm__(".extern D_L16_001DE96C, 4");
extern f32 kerwan_boss_quad_throw_anim_speed_us;
__asm__(".extern D_L16_001DE970, 4");
extern f32 kerwan_boss_ball_throw_speed_us;
__asm__(".extern D_L16_001DE974, 4");
extern f32 kerwan_boss_throw_max_offset_us;
__asm__(".extern D_L16_001DE978, 4");
extern f32 kerwan_boss_shot_sweep_start_us;
__asm__(".extern D_L16_001DE97C, 4");
extern f32 kerwan_boss_takeoff_frame_us;
__asm__(".extern D_L16_001DE980, 4");
extern f32 kerwan_boss_takeoff_anim_speed_us;
__asm__(".extern D_L16_001DE984, 4");
extern f32 kerwan_boss_liftoff_anim_speed_us;
__asm__(".extern D_L16_001DE988, 4");
extern f32 kerwan_boss_landing_anim_speed_us;
__asm__(".extern D_L16_001DE98C, 4");
extern s32 kerwan_boss_taunt_cooldown_us;
__asm__(".extern D_L16_001DE990, 4");
extern s32 kerwan_boss_shot_cooldown_us;
__asm__(".extern D_L16_001DE994, 4");
extern s32 kerwan_boss_throw_cooldown_us;
__asm__(".extern D_L16_001DE998, 4");
extern s32 kerwan_boss_anchor_max_frames_us;
__asm__(".extern D_L16_001DE99C, 4");
extern f32 kerwan_boss_shot_anim_speed_us;
__asm__(".extern D_L16_001DE9A0, 4");

static inline s32 *path_of(struct Hero *st) { return (s32 *)st + st->unk_21A; }
static inline s32 *path2_of(struct Hero *st) { return (s32 *)st + (2 - st->unk_212); }
static inline s32 *ent(u8 *p, s32 i) { return (s32 *)p + i; }
#define NODE(st, s, i) (FLD(st, s16, s) != 0 ? D_L16_001E015C_003C7DE8 + (*ent((st) + 0x1FC, FLD(st, s16, i)) << 8) \
                                        : D_L16_001E015C_003C7DE8 + (((struct KerwanBossVars *)(st))->first_anchors[FLD(st, s16, i)] << 8))

/* Per-frame update of a Kerwan boss: after the shared upkeep (`kerwan_boss_upkeep`), runs its
   state machine, in which it moves between anchor mobys, throws energy balls, fires bursts of
   shots, taunts, flinches and dies. */
void kerwan_boss_update_us(struct Moby *moby) {
    u8 *st;
    struct MobyClass *m;
    s32 i, k;
    s32 ok;
    s32 near, go, hit, turn, r, fire, adv, again;
    f32 d, d2, lo, hi, tm, t, tt, ang, spd;
    f32 ang8, rad8, ang8a, rad8a, d5, d52, d9;
    unsigned long cur;
    u8 *e, *e5, *pos;
    void **pp, **pp11, **pp12;
    s32 i11, i12;
    vu0_v4 v0, v10, v20, v30;
    if (level_chunk_is_current_at(&moby->position) == 0) {
        return;
    }
    st = moby->pvar;
    kerwan_boss_upkeep_us(moby);
    switch (moby->behavior) {
    case 0:
        break;
    case 1:
        if (moby_substate_entered(moby) != 0) {
            ((struct KerwanBossVars *)st)->unk_220 = hero_health_us[0];
            ((struct KerwanBossVars *)st)->unk_224 = 0;
        }
        break;
    case 2:
        m = moby->pclass;
        moby->mode_flags &= ~0x41;
        moby->mode_flags |= m->mode_flags & 0x1000;
        moby->collision = m->collision;
        moby->mode_flags &= ~0x80;
        break;
    }
    switch (moby->state) {
    case 2:
        if (moby_state_entered(moby) != 0) {
            if (((struct KerwanBossVars *)st)->unk_1BC == 2) {
                ((struct KerwanBossVars *)st)->unk_198 = D_L16_001DE95C_003C7DE8;
                if (moby->cur_seq != 6) {
                    moby_anim_blend_us(moby, 6, 0, 12);
                }
            } else if (moby->cur_seq != 0) {
                moby_anim_blend_us(moby, 0, 0, 12);
            }
        }
        kerwan_boss_move_us(moby, &moby->position, moby->rotation.z, -1);
        moby_set_state(moby, 10, 2);
        break;
    case 3:
        if (moby_state_entered(moby) != 0) {
            if (((struct KerwanBossVars *)st)->unk_1BC != 2) {
                if (moby->cur_seq != 5) {
                    moby_anim_blend_us(moby, 5, 0, 20);
                }
                moby->anim_speed = kerwan_boss_takeoff_anim_speed_us;
            } else if (moby->cur_seq != 6) {
                moby_anim_blend_us(moby, 6, 0, 12);
            }
        }
        if (moby->cur_seq == 5) {
            if (anim_frame_reached_us(moby, kerwan_boss_takeoff_frame_us) != 0) {
                moby->anim_speed = kerwan_boss_liftoff_anim_speed_us;
                ((struct KerwanBossVars *)st)->unk_1BC = 2;
                *(s32 *)&((struct KerwanBossVars *)st)->unk_198 = 0;
            } else if ((moby->anim_flags & 2) && moby->prev_seq == moby->cur_seq && moby->prev_seq != 6) {
                moby_anim_blend_us(moby, 6, 0, 0);
            }
        }
        kerwan_boss_move_us(moby, &moby->position, moby->rotation.z, -1);
        if (moby->cur_seq == 6 && moby->prev_seq == moby->cur_seq) {
            moby_set_state(moby, moby->prev_state, -1);
        }
        break;
    case 4:
        if (moby_state_entered(moby) != 0) {
            if (((struct KerwanBossVars *)st)->unk_1BC != 2 && moby->cur_seq != 0) {
                moby_anim_blend_us(moby, 0, rand_below_us(((struct MobySequence *)moby->pclass->sequences[0])->frame_count), 12);
            }
        }
        ok = 0;
        if (((struct KerwanBossVars *)st)->unk_1BC == 2 && dist2_xy(&moby->position, &((struct KerwanBossVars *)st)->goal_in) < 1.0f) {
            ok = 1;
        }
        if (ok) {
            if (moby->cur_seq != 10) {
                moby_anim_blend_us(moby, 10, 0, 12);
            }
            moby->anim_speed = kerwan_boss_landing_anim_speed_us;
            ((struct KerwanBossVars *)st)->unk_1BC = 0;
        }
        if (((struct KerwanBossVars *)st)->unk_1BC == 2) {
            kerwan_boss_move_us(moby, &((struct KerwanBossVars *)st)->goal_in, fast_atan2_us(hero_us.pos.x - moby->position.x, hero_us.pos.y - moby->position.y), -1);
        } else {
            kerwan_boss_move_us(moby, &moby->position, fast_atan2_us(hero_us.pos.x - moby->position.x, hero_us.pos.y - moby->position.y), -1);
        }
        if (moby->cur_seq == 10 && (moby->anim_flags & 2) && moby->prev_seq == moby->cur_seq) {
            moby_anim_blend_us(moby, 0, rand_below_us(((struct MobySequence *)moby->pclass->sequences[0])->frame_count), 12);
        }
        if (FLD(moby, u8, 0x43) == 0 && moby->prev_seq == 0) {
            moby_set_state(moby, moby->prev_state, -1);
        }
        break;
    case 6:
        if (moby_state_entered(moby) != 0) {
            *(s32 *)&((struct KerwanBossVars *)st)->unk_198 = 0;
            ((struct KerwanBossVars *)st)->unk_1BC = 2;
            if (moby->cur_seq != 6) {
                moby_anim_blend_us(moby, 6, 0, 10);
            }
            *(s32 *)&((struct KerwanBossVars *)st)->unk_250 = 0;
            ((struct KerwanBossVars *)st)->unk_250.z = 1.618f;
            *(s32 *)&((struct KerwanBossVars *)st)->unk_250.y = 0;
        }
        if (((struct KerwanBossVars *)st)->best_group != 0) {
            e = D_L16_001E015C_003C7DE8 + (((struct KerwanBossVars *)path_of(st))->second_anchors[0] << 8);
        } else {
            e = D_L16_001E015C_003C7DE8 + (((struct KerwanBossVars *)path_of(st))->first_anchors[0] << 8);
        }
        vec_rotate_by_matrix_us(&((struct KerwanBossVars *)st)->goal_in, &((struct KerwanBossVars *)st)->unk_250.x, e + 0xC0);
        vec_add_ba(&((struct KerwanBossVars *)st)->goal_in, &((struct KerwanBossVars *)st)->goal_in, e + 0x10);
        kerwan_boss_move_us(moby, &((struct KerwanBossVars *)st)->goal_in, fast_atan2_us(hero_us.pos.x - moby->position.x, hero_us.pos.y - moby->position.y), -1);
        if (dist2_xy(&moby->position, &((struct KerwanBossVars *)st)->goal_in) < 5.0f) {
            moby_set_state(moby, 7, 2);
        }
        break;
    case 7:
        if (moby_state_entered(moby) != 0) {
            if (((struct KerwanBossVars *)st)->unk_1BC == 2) {
                ((struct KerwanBossVars *)st)->unk_198 = D_L16_001DE95C_003C7DE8;
                if (moby->cur_seq != 6) {
                    moby_anim_blend_us(moby, 6, 0, 12);
                }
            } else if ((((struct KerwanBossVars *)st)->unk_1B8 == 2 && ((struct KerwanBossVars *)st)->unk_1D4 >= 0x79) || (((struct KerwanBossVars *)st)->unk_1B8 == 1 && ((struct KerwanBossVars *)st)->unk_1D8 >= 0x79)
                       || ((struct KerwanBossVars *)st)->unk_1B0 != 0) {
                if (moby->cur_seq != 1) {
                    moby_anim_blend_us(moby, 1, 0, 12);
                }
            } else if (moby->cur_seq != 0) {
                moby_anim_blend_us(moby, 0, 0, 12);
            }
        }
        if (moby->prev_seq == moby->cur_seq && moby->prev_seq == 1 && (moby->anim_flags & 2)) {
            moby_anim_blend_us(moby, 0, 0, 12);
            ((struct KerwanBossVars *)st)->unk_1B0 = 0;
        }
        if (((struct KerwanBossVars *)st)->unk_1B8 == 0) {
            ((struct KerwanBossVars *)st)->unk_1B8 = 2;
        }
        ang = fast_atan2_us(hero_us.pos.x - moby->position.x, hero_us.pos.y - moby->position.y);
        if (((struct KerwanBossVars *)st)->unk_1BC == 2) {
            kerwan_boss_move_us(moby, &((struct KerwanBossVars *)st)->goal_in, ang, -1);
        } else {
            kerwan_boss_move_us(moby, &moby->position, ang, -1);
        }
        near = 0;
        if (((struct KerwanBossVars *)st)->unk_1BC == 2 && dist2_xy(&moby->position, &((struct KerwanBossVars *)st)->goal_in) < 1.0f) {
            near = 1;
        }
        go = 0;
        if (((struct KerwanBossVars *)st)->unk_1B0 == 0) {
            cur = *(u32 *)&((struct KerwanBossVars *)st)->best_group;
            if (cur == *(u32 *)&((struct KerwanBossVars *)st)->unk_214 || kerwan_boss_anchor_max_frames_us < ((struct KerwanBossVars *)st)->unk_1AC) {
                go = 1;
            }
            if (((struct KerwanBossVars *)st)->unk_1B8 == 2 && moby->prev_state != 5) {
                if (((struct KerwanBossVars *)st)->unk_216 == 1) {
                    d = dist2_xy(&hero_us.pos, (((struct KerwanBossVars *)st)->best_group != 0 ? D_L16_001E015C_003C7DE8 + (((struct KerwanBossVars *)path_of(st))->second_anchors[0] << 8)
                                                                                 : D_L16_001E015C_003C7DE8 + (((struct KerwanBossVars *)path_of(st))->first_anchors[0] << 8)) + 0x10);
                    d2 = dist2_xy(&hero_us.pos, (((struct KerwanBossVars *)st)->unk_210 == 0 ? D_L16_001E015C_003C7DE8 + (((struct KerwanBossVars *)path2_of(st))->first_anchors[0] << 8)
                                                                                  : D_L16_001E015C_003C7DE8 + (((struct KerwanBossVars *)path2_of(st))->second_anchors[0] << 8)) + 0x10);
                    if (d < d2) {
                        go = 1;
                    }
                } else if (((struct KerwanBossVars *)st)->unk_212 != 2 - ((struct KerwanBossVars *)st)->unk_216) {
                    go = 1;
                }
            }
            if (((struct KerwanBossVars *)st)->unk_190 == 2 && ((struct KerwanBossVars *)st)->unk_1B0 == 0) {
                if ((near && moby->prev_state != 5) || ((struct KerwanBossVars *)st)->unk_1BC == 0) {
                    go = 1;
                }
            }
        }
        hit = 0;
        if (go == 0) {
            if ((((struct KerwanBossVars *)st)->unk_190 == 1 && near) || (((struct KerwanBossVars *)st)->unk_190 == 3 && near && rand_below_us(2) != 0)) {
                hit = 1;
            }
            if (((struct KerwanBossVars *)st)->unk_1B0 != 0 && near) {
                hit = 1;
            }
        }
        turn = 0;
        if (go == 0 && hit == 0 && ((struct KerwanBossVars *)st)->unk_1B0 == 0) {
            if (((struct KerwanBossVars *)st)->unk_1B8 == 2) {
                turn = ((struct KerwanBossVars *)st)->unk_1D4 < 1;
            }
            if (((struct KerwanBossVars *)st)->unk_1B8 == 1 && ((struct KerwanBossVars *)st)->unk_1D8 <= 0) {
                turn = 1;
            }
            if (angle_between_us(ang, moby->rotation.z) > DEG_TO_RAD(1.0f)) {
                turn = 0;
            }
            if (((struct KerwanBossVars *)st)->unk_1BC == 2) {
                if (((struct KerwanBossVars *)st)->unk_190 == 1) {
                    turn = 0;
                }
                if (!near && ((struct KerwanBossVars *)st)->unk_1B8 == 2) {
                    turn = 0;
                }
            }
        }
        if (((struct KerwanBossVars *)st)->unk_224 != 0) {
            moby_set_state(moby, 10, -1);
        } else if (hit) {
            moby_set_state(moby, 4, -1);
        } else if (go) {
            moby_set_state(moby, 5, -1);
        } else if (turn) {
            if (((struct KerwanBossVars *)st)->unk_1B8 == 2) {
                moby_set_state(moby, 8, -1);
            } else if (((struct KerwanBossVars *)st)->unk_1B8 == 1) {
                moby_set_state(moby, 9, -1);
            }
        }
        break;
    case 8:
        if (((struct KerwanBossVars *)st)->timer2 == 0) {
            r = 0;
            if (((struct KerwanBossVars *)st)->unk_190 == 3) {
                r = rand_below_us(2) != 0;
            }
            ((struct KerwanBossVars *)st)->timer = 1;
            ((struct KerwanBossVars *)st)->timer2 = r ? 2 : 3;
            ((struct KerwanBossVars *)st)->throw_four = r;
        }
        if (moby_state_entered(moby) != 0) {
            if (((struct KerwanBossVars *)st)->unk_1BC == 2) {
                if (moby->cur_seq != 8) {
                    moby_anim_blend_us(moby, 8, 0, 12);
                }
            } else if (moby->cur_seq != 12) {
                moby_anim_blend_us(moby, 12, 0, 12);
            }
        }
        if (moby->prev_seq == moby->cur_seq) {
            if (((struct KerwanBossVars *)st)->unk_1C0 == 0 && ((struct KerwanBossVars *)st)->unk_1C4 == 0 && ((struct KerwanBossVars *)st)->unk_1C8 == 0 && ((struct KerwanBossVars *)st)->unk_1CC == 0) {
                if (anim_frame_reached_us(moby, ((struct KerwanBossVars *)st)->unk_1BC == 2 ? 14.0f : 5.0f) != 0) {
                    moby->anim_speed = ((struct KerwanBossVars *)st)->throw_four != 0 ? kerwan_boss_quad_throw_anim_speed_us : kerwan_boss_throw_anim_speed_us;
                    moby_point_position_us(moby, 4, &v10);
                    moby_point_position_us(moby, 5, &v20);
                    vec_add_ab(&v0, &v10, &v20);
                    vec_scale_us(&v0, &v0, 0.5f);
                    if (((struct KerwanBossVars *)st)->throw_four != 0) {
                        ((struct KerwanBossVars *)st)->unk_1C0 = kerwan_energy_ball_spawn(moby, (f32 *)&v0, 0.333f, ((struct KerwanBossVars *)st)->damage_56);
                        ((struct KerwanBossVars *)st)->unk_1C4 = kerwan_energy_ball_spawn(moby, (f32 *)&v0, 0.333f, ((struct KerwanBossVars *)st)->damage_56);
                        ((struct KerwanBossVars *)st)->unk_1C8 = kerwan_energy_ball_spawn(moby, (f32 *)&v0, 0.333f, ((struct KerwanBossVars *)st)->damage_56);
                        ((struct KerwanBossVars *)st)->unk_1CC = kerwan_energy_ball_spawn(moby, (f32 *)&v0, 0.333f, ((struct KerwanBossVars *)st)->damage_56);
                    } else {
                        ((struct KerwanBossVars *)st)->unk_1C0 = kerwan_energy_ball_spawn(moby, (f32 *)&v0, 1.0f, ((struct KerwanBossVars *)st)->damage_55);
                        ((struct KerwanBossVars *)st)->unk_1C4 = 0;
                        ((struct KerwanBossVars *)st)->unk_1C8 = 0;
                        ((struct KerwanBossVars *)st)->unk_1CC = 0;
                    }
                } else if (anim_frame_reached_us(moby, 35.0f) != 0) {
                    if (--((struct KerwanBossVars *)st)->timer2 == 0) {
                        ((struct KerwanBossVars *)st)->unk_1D4 = kerwan_boss_throw_cooldown_us;
                        ((struct KerwanBossVars *)st)->unk_1D8 = ((struct KerwanBossVars *)st)->unk_1D8 > 0x3B ? ((struct KerwanBossVars *)st)->unk_1D8 : 0x3C;
                        ((struct KerwanBossVars *)st)->unk_1B8 = 1;
                        ((struct KerwanBossVars *)st)->unk_1B0 = 1;
                    } else {
                        ((struct KerwanBossVars *)st)->unk_1D4 = 0x3C;
                    }
                    if (((struct KerwanBossVars *)st)->unk_1A0 < 0.0f) {
                        ((struct KerwanBossVars *)st)->unk_1A0 = 0.0f;
                    }
                    moby_set_state(moby, 7, -1);
                }
            } else {
                if (anim_frame_reached_us(moby, ((struct KerwanBossVars *)st)->unk_1BC == 2 ? 15.0f : 7.0f) != 0) {
                    moby_play_sound_us(0, 0, moby);
                }
                lo = ((struct KerwanBossVars *)st)->unk_1BC == 2 ? 14.0f : 5.0f;
                hi = ((struct KerwanBossVars *)st)->unk_1BC == 2 ? 21.0f : 15.0f;
                t = (moby_anim_frame_number(moby) - lo) / (hi - lo);
                if (t > 1.0f) {
                    t = 1.0f;
                } else if (t < 0.0f) {
                    t = 0.0f;
                }
                moby_point_position_us(moby, 4, &v10);
                moby_point_position_us(moby, 5, &v20);
                vec_add_ab(&v0, &v10, &v20);
                vec_scale_us(&v0, &v0, 0.5f);
                pp = (void **)(&((struct KerwanBossVars *)st)->unk_1C0);
                for (i = 0; i < 4; i++) {
                    if (pp[i] != 0) {
                        kerwan_energy_ball_hold(pp[i], t, (f32 *)&v0, &((struct KerwanBossVars *)st)->drift);
                    }
                }
                if (t >= 1.0f || ((struct KerwanBossVars *)st)->throw_four != 0) {
                    for (k = 0; k < (((struct KerwanBossVars *)st)->throw_four != 0 ? 4 : 1); k++) {
                        if (((struct KerwanBossVars *)st)->throw_four != 0) {
                            tt = (t - 0.5f) + (t - 0.5f);
                            if (tt < 0.0f || (s32)(tt * 3.0f + 0.1f) < k) {
                                continue;
                            }
                        }
                        if (pp[k] != 0) {
                            kerwan_energy_ball_hold(pp[k], 1.0f, (f32 *)&v0, &((struct KerwanBossVars *)st)->drift);
                            vec_sub_ab(&v20, &moby->position, &hero_us.pos);
                            if (((struct KerwanBossVars *)st)->throw_four != 0) {
                                vec_set_length_us(&v20, &v20, vec_length_us(&v20) * 0.5f < kerwan_boss_throw_max_offset_us ? vec_length_us(&v20) * 0.5f : kerwan_boss_throw_max_offset_us);
                                ang8a = rand_angle_us();
                                rad8a = rand_range_us(0.0f, kerwan_boss_throw_max_offset_us);
                                v30.x = fast_cos_us(ang8a) * rad8a;
                                v30.y = fast_sin_us(ang8a) * rad8a;
                                v30.z = 0.0f;
                                vec_add_ab(&v20, &v20, &v30);
                            } else {
                                vec_set_length_us(&v20, &v20, vec_length_us(&v20) * 0.5f < kerwan_boss_throw_max_offset_us ? vec_length_us(&v20) * 0.5f : kerwan_boss_throw_max_offset_us);
                            }
                            vec_add_ab(&v10, &hero_us.pos, &v20);
                            spd = kerwan_boss_ball_throw_speed_us;
                            if (((struct KerwanBossVars *)st)->throw_four != 0) {
                                spd *= rand_range_us(0.8f, 1.4f);
                            }
                            tm = vec_distance_xy_us((u8 *)pp[k] + 0x10, &v10) / spd;
                            kerwan_boss_lead_target(moby, (f32 *)&v10, &((struct KerwanBossVars *)st)->drift, (f32 *)&v10, tm);
                            v10.z = ((struct Moby *)NODE(st, 0x214, 0x216))->position.z + 2.618f;
                            ang8 = fast_atan2_us(v10.x - moby->position.x, v10.y - moby->position.y);
                            rad8 = vec_distance_xy_us((u8 *)pp[k] + 0x10, &v10) / tm;
                            v20.x = fast_cos_us(ang8) * rad8;
                            v20.y = fast_sin_us(ang8) * rad8;
                            *(s32 *)&v20.z = 0;
                            v20.z = -fabs_asm(((struct Moby *)pp[k])->position.z - v10.z) / tm;
                            vec_add_ab(&v20, &v20, &((struct KerwanBossVars *)st)->drift);
                            kerwan_energy_ball_launch(pp[k], (f32 *)&v20, &((struct KerwanBossVars *)st)->drift, NODE(st, 0x214, 0x216));
                            pp[k] = 0;
                            if (((struct KerwanBossVars *)st)->throw_four == 0 || k == 3) {
                                moby->anim_speed = 1.0f;
                            }
                        }
                    }
                }
            }
        }
        kerwan_boss_move_us(moby, &moby->position, moby->rotation.z, -1);
        break;
    case 9:
        if (((struct KerwanBossVars *)st)->timer2 == 0) {
            ((struct KerwanBossVars *)st)->timer = 0;
            ((struct KerwanBossVars *)st)->timer2 = 4;
        }
        if (((struct KerwanBossVars *)st)->timer == 0) {
            kerwan_boss_mark_aim(moby);
            ((struct KerwanBossVars *)st)->timer = 20;
            ((struct KerwanBossVars *)st)->unk_1EC = kerwan_boss_shot_sweep_start_us;
        }
        if (moby_state_entered(moby) != 0) {
            if (((struct KerwanBossVars *)st)->unk_1BC == 2) {
                if (moby->cur_seq != 7) {
                    moby_anim_blend_us(moby, 7, 0, 12);
                }
            } else if (moby->cur_seq != 11) {
                moby_anim_blend_us(moby, 11, 0, 12);
            }
            moby->anim_speed = kerwan_boss_shot_anim_speed_us;
        }
        pos = &moby->position;
        *(vu0_q *)&v0 = *(vu0_q *)pos;
        v0.z += 5.0f;
        ((struct KerwanBossVars *)st)->unk_350.y = ((struct KerwanBossVars *)st)->unk_2D0.y = -fast_atan2_us(vec_distance_xy_us(&v0, &hero_us.pos), hero_us.pos.z - v0.z);
        if (((struct KerwanBossVars *)st)->unk_1BC == 2) {
            pos = st + 0x260;
            kerwan_boss_move_us(moby, pos, fast_atan2_us(hero_us.pos.x - moby->position.x, hero_us.pos.y - moby->position.y), -1);
        } else {
            kerwan_boss_move_us(moby, pos, moby->rotation.z, -1);
        }
        fire = 0;
        if (moby->prev_seq == moby->cur_seq) {
            if (anim_frame_reached_us(moby, ((struct KerwanBossVars *)st)->unk_1BC == 2 ? 8.0f : 6.5f) != 0) {
                moby_point_position_us(moby, 2, &v0);
                fire = 1;
            } else if (anim_frame_reached_us(moby, 0.5f) != 0) {
                moby_point_position_us(moby, 3, &v0);
                fire = 1;
            }
        }
        if (fire) {
            kerwan_boss_aim_point(moby, (f32 *)&v20);
            vec_sub_ba(&v30, &moby->position, &v20);
            vec_set_length_us(&v30, &v30, ((struct KerwanBossVars *)st)->unk_1EC);
            vec_add_ab(&v20, &v20, &v30);
            d9 = vec_distance_xy_us(&v0, &v20) / 0.666666687f;
            kerwan_boss_lead_target(moby, (f32 *)&v20, &((struct KerwanBossVars *)st)->drift, (f32 *)&v10, d9);
            kerwan_boss_shot_spawn(moby, (f32 *)&v0, (f32 *)&v10, &((struct KerwanBossVars *)st)->drift, 0.5f, ((struct KerwanBossVars *)st)->damage);
            ((struct KerwanBossVars *)st)->unk_1EC -= 1.0f;
            if (--((struct KerwanBossVars *)st)->timer == 0) {
                if (--((struct KerwanBossVars *)st)->timer2 == 0) {
                    ((struct KerwanBossVars *)st)->unk_1D8 = kerwan_boss_shot_cooldown_us;
                    ((struct KerwanBossVars *)st)->unk_1B8 = 2;
                    ((struct KerwanBossVars *)st)->unk_1D4 = ((struct KerwanBossVars *)st)->unk_1D4 > 0x3B ? ((struct KerwanBossVars *)st)->unk_1D4 : 0x3C;
                    ((struct KerwanBossVars *)st)->unk_1B0 = 1;
                } else {
                    ((struct KerwanBossVars *)st)->unk_1D8 = 0x5A;
                }
                if (((struct KerwanBossVars *)st)->unk_1A0 < 0.0f) {
                    ((struct KerwanBossVars *)st)->unk_1A0 = 0.0f;
                }
                moby_set_state(moby, 7, -1);
            }
        }
        break;
    case 5:
        adv = 0;
        if (moby_state_entered(moby) != 0) {
            if (moby->prev_state == 4) {
                moby_set_state(moby, 7, -1);
            } else if (((struct KerwanBossVars *)st)->unk_1BC != 2) {
                moby_set_state(moby, 3, -1);
            } else {
                cur = *(u32 *)&((struct KerwanBossVars *)st)->unk_210;
                if (cur == *(u32 *)&((struct KerwanBossVars *)st)->unk_214
                    || (((struct KerwanBossVars *)st)->unk_210 != (s16)((struct KerwanBossVars *)st)->unk_214 && abs_asm(((struct KerwanBossVars *)st)->unk_212 - ((struct KerwanBossVars *)st)->unk_216) == 2)
                    || moby->prev_state == 3 || moby->prev_state == 7) {
                    adv = 1;
                }
                if (moby->cur_seq != 6) {
                    moby_anim_blend_us(moby, 6, rand_below_us(((struct MobySequence *)moby->pclass->sequences[6])->frame_count), 12);
                }
            }
        }
        if (((struct KerwanBossVars *)st)->unk_1B8 == 2) {
            if (adv) {
                if (((struct KerwanBossVars *)st)->unk_1E8 != 0) {
                    ((struct KerwanBossVars *)st)->best_group = 1 - (u16)((struct KerwanBossVars *)st)->unk_214;
                } else {
                    ((struct KerwanBossVars *)st)->best_group = (u16)((struct KerwanBossVars *)st)->unk_210;
                }
                if (((struct KerwanBossVars *)st)->unk_216 == 1) {
                    d5 = dist2_xy(&hero_us.pos, D_L16_001E015C_003C7DE8 + ((((struct KerwanBossVars *)st)->best_group == 0 ? ((struct KerwanBossVars *)st)->first_anchors[0] : ((struct KerwanBossVars *)st)->second_anchors[0]) << 8) + 0x10);
                    d52 = dist2_xy(&hero_us.pos, D_L16_001E015C_003C7DE8 + ((((struct KerwanBossVars *)st)->best_group == 0 ? ((struct KerwanBossVars *)st)->first_anchors[2] : ((struct KerwanBossVars *)st)->second_anchors[2]) << 8) + 0x10);
                    ((struct KerwanBossVars *)st)->best_index = d5 < d52 ? 2 : 0;
                } else {
                    ((struct KerwanBossVars *)st)->best_index = 2 - *(u16 *)&((struct KerwanBossVars *)st)->unk_216;
                }
                ((struct KerwanBossVars *)st)->unk_250.x = ((struct KerwanBossVars *)st)->best_index < ((struct KerwanBossVars *)st)->unk_216 ? 6.0f : -6.0f;
                ((struct KerwanBossVars *)st)->unk_250.z = 1.618f;
                *(s32 *)&((struct KerwanBossVars *)st)->unk_250.y = 0;
                if (((struct KerwanBossVars *)st)->best_group != 0) {
                    e5 = D_L16_001E015C_003C7DE8 + (((struct KerwanBossVars *)path_of(st))->second_anchors[0] << 8);
                } else {
                    e5 = D_L16_001E015C_003C7DE8 + (((struct KerwanBossVars *)path_of(st))->first_anchors[0] << 8);
                }
                vec_rotate_by_matrix_us(&((struct KerwanBossVars *)st)->goal_in, &((struct KerwanBossVars *)st)->unk_250.x, e5 + 0xC0);
                vec_add_ba(&((struct KerwanBossVars *)st)->goal_in, &((struct KerwanBossVars *)st)->goal_in, e5 + 0x10);
            }
        } else {
            if (adv) {
                do {
                    ((struct KerwanBossVars *)st)->best_group = ((struct KerwanBossVars *)st)->unk_1E8 != 0 ? rand_int_us(0, 1) : 0;
                    ((struct KerwanBossVars *)st)->best_index = rand_int_us(0, 2);
                    ((struct KerwanBossVars *)st)->unk_250.x = rand_range_us(-6.0f, 6.0f);
                    ((struct KerwanBossVars *)st)->unk_250.z = 1.618f;
                    *(s32 *)&((struct KerwanBossVars *)st)->unk_250.y = 0;
                    again = 0;
                    if (NODE(st, 0x218, 0x21A) == NODE(st, 0x210, 0x212) || NODE(st, 0x218, 0x21A) == NODE(st, 0x214, 0x216)) {
                        again = 1;
                    }
                    adv = again;
                } while (adv);
            }
            if (((struct KerwanBossVars *)st)->best_group != 0) {
                e5 = D_L16_001E015C_003C7DE8 + (((struct KerwanBossVars *)path_of(st))->second_anchors[0] << 8);
            } else {
                e5 = D_L16_001E015C_003C7DE8 + (((struct KerwanBossVars *)path_of(st))->first_anchors[0] << 8);
            }
            vec_rotate_by_matrix_us(&((struct KerwanBossVars *)st)->goal_in, &((struct KerwanBossVars *)st)->unk_250.x, e5 + 0xC0);
            vec_add_ba(&((struct KerwanBossVars *)st)->goal_in, &((struct KerwanBossVars *)st)->goal_in, e5 + 0x10);
        }
        if (((struct KerwanBossVars *)st)->unk_1BC == 2) {
            kerwan_boss_move_us(moby, &((struct KerwanBossVars *)st)->goal_in, fast_atan2_us(hero_us.pos.x - moby->position.x, hero_us.pos.y - moby->position.y), -1);
            if (((struct KerwanBossVars *)st)->unk_190 != 1 && ((struct KerwanBossVars *)st)->unk_1B8 == 1) {
                moby_set_state(moby, 7, -1);
            } else if (dist2_xy(&moby->position, &((struct KerwanBossVars *)st)->goal_in) < 1.0f) {
                if (((struct KerwanBossVars *)st)->unk_190 == 1 || (((struct KerwanBossVars *)st)->unk_190 == 3 && rand_below_us(2) != 0)) {
                    moby_set_state(moby, 4, -1);
                } else {
                    moby_set_state(moby, 7, -1);
                }
            }
        } else {
            kerwan_boss_move_us(moby, &moby->position, moby->rotation.z, -1);
        }
        break;
    case 10:
        if (moby_state_entered(moby) != 0) {
            if (((struct KerwanBossVars *)st)->unk_1BC == 2) {
                moby_set_state(moby, 4, -1);
            } else {
                if (moby->cur_seq != 2) {
                    moby_anim_blend_us(moby, 2, 0, 12);
                }
                ((struct KerwanBossVars *)st)->unk_224 = 0;
                ((struct KerwanBossVars *)st)->unk_1B0 = 0;
                ((struct KerwanBossVars *)st)->unk_1E4 = kerwan_boss_taunt_cooldown_us;
                D_001A73E8[0] = 0;
            }
        }
        if (moby->cur_seq == 2 && moby->prev_seq == moby->cur_seq && (moby->anim_flags & 2)) {
            moby_set_state(moby, 7, -1);
        }
        kerwan_boss_move_us(moby, &moby->position, moby->rotation.z, -1);
        break;
    case 11:
        if (moby_state_entered(moby) != 0) {
            pp11 = (void **)(&((struct KerwanBossVars *)st)->unk_1C0);
            for (i11 = 0; i11 < 4; i11++) {
                if (*pp11 != 0) {
                    gui_set_screen_size_forward(*pp11);
                    *pp11 = 0;
                }
                pp11++;
            }
            if (((struct KerwanBossVars *)st)->unk_1BC == 2) {
                if (moby->cur_seq != 9) {
                    moby_anim_blend_us(moby, 9, 0, 8);
                }
            } else if (moby->cur_seq != 13) {
                moby_anim_blend_us(moby, 13, 0, 8);
            }
        }
        ((struct KerwanBossVars *)st)->unk_19C = D_L16_001DFC40_003C7DE8 + 2;
        if ((moby->cur_seq == 9 && anim_frame_reached_us(moby, 32.0f) != 0)
            || (moby->cur_seq == 13 && anim_frame_reached_us(moby, 25.0f) != 0)) {
            switch (moby->behavior) {
            case 1:
                moby_set_state(moby, 2, -1);
            case 2:
                moby_set_state(moby, 5, -1);
            }
        }
        kerwan_boss_move_us(moby, &moby->position, moby->rotation.z, -1);
        break;
    case 12:
        if (moby_state_entered(moby) != 0) {
            pp12 = (void **)(&((struct KerwanBossVars *)st)->unk_1C0);
            for (i12 = 0; i12 < 4; i12++) {
                if (*pp12 != 0) {
                    gui_set_screen_size_forward(*pp12);
                    *pp12 = 0;
                }
                pp12++;
            }
            if (moby->cur_seq != 14) {
                moby_anim_blend_us(moby, 14, 0, 12);
            }
        }
        if (moby_is_triggered(moby) == 0) {
            D_001A4DBC[0] = 3;
        }
        if ((moby->anim_flags & 2) && moby->prev_seq == moby->cur_seq) {
            *(s32 *)&((struct Moby *)moby)->anim_speed = 0;
            moby_set_triggered(moby, 1);
        }
        kerwan_boss_move_us(moby, &moby->position, moby->rotation.z, -1);
        break;
    case 1:
        break;
    }
    kerwan_boss_jet_particles_us(moby);
    kerwan_boss_timers_update(moby);
}
/* localdecomp:end func_L16_003C7DE8 */
