#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_16.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_16.h"
#include "names/levels/shared.h"
#include "names/variants/levels/16_kerwan/enemies/kerwan_boss_update.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "pvars/kerwan.h"
#include "structs/kerwan_records.h"
#include "structs/enemies_types.h"


/* localdecomp:start func_L16_003C9768 */
/* `kerwan_boss_update`: Kerwan boss/enemy state machine (7348 bytes, level 16), matched by c5 from the
   retail asm state by state. Needs "-mvu0-use-vf0-vf2 ... @ps2as" on the file and the
   config/levels/divs_nops.txt line "`kerwan_boss_update` 1 0 0 1 0". Notes: the per-case locals
   (e5, ang8/ang8a, k, pp11/pp12) keep each case's own pseudo (lesson 3); the path-node lookups
   are a per-arm macro (NODE) or inline pointer helpers so the base is added first; "cur" is an
   unsigned long so the 0x218/0x214 compare loads with lwu. */
#include "vu0.h"

/* KEPT: these accesses go through a type of their own; the named field moves instructions. */
#define FLD(base, T, off) (((struct { u8 pad[off]; T v; } *)(base))->v)
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern f32 vec_length(void *);
extern f32 vec_distance_xy(void *, void *);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern f32 dist2_xy(void *, void *);
extern s32 moby_state_entered(struct Moby *);
extern s32 moby_substate_entered(void *);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern s32 level_chunk_is_current_at(void *);
extern s32 moby_is_triggered(void *);
extern void vec_scale(void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void moby_point_position(struct Moby *, s32, void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_triggered(struct Moby *, s32);
extern s32 gui_set_screen_size_forward(void *);
extern f32 moby_anim_frame_number(void *);
extern s32 moby_set_state(void *, s32, s32);
extern s32 anim_frame_reached(void *, f32);
extern s32 kerwan_boss_upkeep(void *);
extern void kerwan_boss_timers_update(struct Moby *a0);
extern s32  kerwan_boss_move(void *, void *, f32, s32);
extern void kerwan_boss_lead_target(void *, f32 *, void *, f32 *, f32);
extern s32 kerwan_boss_mark_aim(void *);
extern s32 kerwan_boss_aim_point(void *, f32 *);
extern s32 kerwan_boss_jet_particles(void *);
extern void *kerwan_energy_ball_spawn(void *, f32 *, f32, f32);
extern s32 kerwan_energy_ball_launch(void *, f32 *, void *, s32);
extern s32  kerwan_energy_ball_hold(void *, f32, f32 *, void *);
extern s32 kerwan_boss_shot_spawn(void *, f32 *, f32 *, void *, f32, f32);

extern struct Hero hero;
extern s32 hero_health[];
extern s32 D_001A73E8[];
extern s16 D_001A4DBC[];
extern s32 frame_counter;
extern u8 *moby_array;
extern f32 kerwan_boss_hover_height;
__asm__(".extern D_L16_001DE91C, 4");
extern f32 kerwan_boss_throw_anim_speed;
__asm__(".extern D_L16_001DE92C, 4");
extern f32 kerwan_boss_quad_throw_anim_speed;
__asm__(".extern D_L16_001DE930, 4");
extern f32 kerwan_boss_ball_throw_speed;
__asm__(".extern D_L16_001DE934, 4");
extern f32 kerwan_boss_throw_max_offset;
__asm__(".extern D_L16_001DE938, 4");
extern f32 kerwan_boss_shot_sweep_start;
__asm__(".extern D_L16_001DE93C, 4");
extern f32 kerwan_boss_takeoff_frame;
__asm__(".extern D_L16_001DE940, 4");
extern f32 kerwan_boss_takeoff_anim_speed;
__asm__(".extern D_L16_001DE944, 4");
extern f32 kerwan_boss_liftoff_anim_speed;
__asm__(".extern D_L16_001DE948, 4");
extern f32 kerwan_boss_landing_anim_speed;
__asm__(".extern D_L16_001DE94C, 4");
extern s32 kerwan_boss_taunt_cooldown;
__asm__(".extern D_L16_001DE950, 4");
extern s32 kerwan_boss_shot_cooldown;
__asm__(".extern D_L16_001DE954, 4");
extern s32 kerwan_boss_throw_cooldown;
__asm__(".extern D_L16_001DE958, 4");
extern s32 kerwan_boss_anchor_max_frames;
__asm__(".extern D_L16_001DE95C, 4");
extern f32 kerwan_boss_shot_anim_speed;
__asm__(".extern D_L16_001DE960, 4");

#define HX D_001A4BE0.pos.x
#define HY D_001A4BE0.pos.y
/* The pvars viewed as words, shifted by the destination anchor slot. */
static inline s32 *path_of(struct KerwanBossVars *pvars) { return (s32 *)pvars + pvars->best_index; }
/* The pvars viewed as words, shifted by two minus the boss's current anchor slot. */
static inline s32 *path2_of(struct KerwanBossVars *pvars) { return (s32 *)pvars + (2 - pvars->unk_212); }
/* Address of word i from p. */
static inline s32 *ent(u8 *words, s32 index) { return (s32 *)words + index; }
#define NODE(st, s, i) (FLD(st, s16, s) != 0 ? D_L16_001E015C + (*ent((st) + 0x1FC, FLD(st, s16, i)) << 8) \
                                        : D_L16_001E015C + (((struct KerwanBossVars *)(st))->first_anchors[FLD(st, s16, i)] << 8))

/* Per-frame update of a Kerwan boss: after the shared upkeep (`kerwan_boss_upkeep`), runs its state
   machine, in which it moves between anchor mobys, throws energy balls, fires bursts of shots,
   taunts, flinches and dies. */
void kerwan_boss_update(struct Moby *moby) {
    u8 *pvars;
    struct MobyClass *moby_class;
    s32 i, k;
    s32 ok;
    s32 near_target, want_move, want_melee, want_attack, throw_four, shoot, pick_node, same_as_current;
    f32 dist_next, dist_other, charge_start_frame, charge_end_frame, flight_frames, charge, late_charge, target_yaw, throw_speed;
    f32 throw_yaw, flat_speed, scatter_yaw, scatter_radius, dist_first, dist_last, shot_frames;
    unsigned long cur;
    u8 *node_moby, *dest_moby, *pos;
    void **balls, **pp11, **pp12;
    s32 i11, i12;
    vu0_v4 muzzle_pos, v10, v20, v30;
    if (level_chunk_is_current_at(&moby->position) == 0) {
        return;
    }
    pvars = moby->pvar;
    kerwan_boss_upkeep(moby);
    switch (moby->behavior) {
    case 0:
        break;
    case 1:
        if (moby_substate_entered(moby) != 0) {
            ((struct KerwanBossVars *)pvars)->unk_220 = hero_health[0];
            ((struct KerwanBossVars *)pvars)->unk_224 = 0;
        }
        break;
    case 2:
        moby_class = moby->pclass;
        moby->mode_flags &= ~0x41;
        moby->mode_flags |= moby_class->mode_flags & 0x1000;
        moby->collision = moby_class->collision;
        moby->mode_flags &= ~0x80;
        break;
    }
    switch (moby->state) {
    case 2:
        if (moby_state_entered(moby) != 0) {
            if (((struct KerwanBossVars *)pvars)->unk_1BC == 2) {
                ((struct KerwanBossVars *)pvars)->unk_198 = kerwan_boss_hover_height;
                if (moby->cur_seq != 6) {
                    moby_anim_blend(moby, 6, 0, 10);
                }
            } else if (moby->cur_seq != 0) {
                moby_anim_blend(moby, 0, 0, 10);
            }
        }
        kerwan_boss_move(moby, &moby->position, moby->rotation.z, -1);
        moby_set_state(moby, 10, 2);
        break;
    case 3:
        if (moby_state_entered(moby) != 0) {
            if (((struct KerwanBossVars *)pvars)->unk_1BC != 2) {
                if (moby->cur_seq != 5) {
                    moby_anim_blend(moby, 5, 0, 0x11);
                }
                moby->anim_speed = kerwan_boss_takeoff_anim_speed;
            } else if (moby->cur_seq != 6) {
                moby_anim_blend(moby, 6, 0, 10);
            }
        }
        if (moby->cur_seq == 5) {
            if (anim_frame_reached(moby, kerwan_boss_takeoff_frame) != 0) {
                moby->anim_speed = kerwan_boss_liftoff_anim_speed;
                ((struct KerwanBossVars *)pvars)->unk_1BC = 2;
                *(s32 *)&((struct KerwanBossVars *)pvars)->unk_198 = 0;
            } else if ((moby->anim_flags & 2) && moby->prev_seq == moby->cur_seq && moby->prev_seq != 6) {
                moby_anim_blend(moby, 6, 0, 0);
            }
        }
        kerwan_boss_move(moby, &moby->position, moby->rotation.z, -1);
        if (moby->cur_seq == 6 && moby->prev_seq == moby->cur_seq) {
            moby_set_state(moby, moby->prev_state, -1);
        }
        break;
    case 4:
        if (moby_state_entered(moby) != 0) {
            if (((struct KerwanBossVars *)pvars)->unk_1BC != 2 && moby->cur_seq != 0) {
                moby_anim_blend(moby, 0, rand_below(((struct MobySequence *)moby->pclass->sequences[0])->frame_count), 10);
            }
        }
        ok = 0;
        if (((struct KerwanBossVars *)pvars)->unk_1BC == 2 && dist2_xy(&moby->position, &((struct KerwanBossVars *)pvars)->goal_in) < 1.0f) {
            ok = 1;
        }
        if (ok) {
            if (moby->cur_seq != 10) {
                moby_anim_blend(moby, 10, 0, 10);
            }
            moby->anim_speed = kerwan_boss_landing_anim_speed;
            ((struct KerwanBossVars *)pvars)->unk_1BC = 0;
        }
        if (((struct KerwanBossVars *)pvars)->unk_1BC == 2) {
            kerwan_boss_move(moby, &((struct KerwanBossVars *)pvars)->goal_in, fast_atan2(HX - moby->position.x, HY - moby->position.y), -1);
        } else {
            kerwan_boss_move(moby, &moby->position, fast_atan2(HX - moby->position.x, HY - moby->position.y), -1);
        }
        if (moby->cur_seq == 10 && (moby->anim_flags & 2) && moby->prev_seq == moby->cur_seq) {
            moby_anim_blend(moby, 0, rand_below(((struct MobySequence *)moby->pclass->sequences[0])->frame_count), 10);
        }
        if (FLD(moby, u8, 0x43) == 0 && moby->prev_seq == 0) {
            moby_set_state(moby, moby->prev_state, -1);
        }
        break;
    case 6:
        if (moby_state_entered(moby) != 0) {
            *(s32 *)&((struct KerwanBossVars *)pvars)->unk_198 = 0;
            ((struct KerwanBossVars *)pvars)->unk_1BC = 2;
            if (moby->cur_seq != 6) {
                moby_anim_blend(moby, 6, 0, 8);
            }
            *(s32 *)&((struct KerwanBossVars *)pvars)->unk_250 = 0;
            ((struct KerwanBossVars *)pvars)->unk_250.z = 1.618f;
            *(s32 *)&((struct KerwanBossVars *)pvars)->unk_250.y = 0;
        }
        if (((struct KerwanBossVars *)pvars)->best_group != 0) {
            node_moby = moby_array + (((struct KerwanBossVars *)path_of(pvars))->second_anchors[0] << 8);
        } else {
            node_moby = moby_array + (((struct KerwanBossVars *)path_of(pvars))->first_anchors[0] << 8);
        }
        vec_rotate_by_matrix(&((struct KerwanBossVars *)pvars)->goal_in, &((struct KerwanBossVars *)pvars)->unk_250.x, node_moby + 0xC0);
        vec_add_ba(&((struct KerwanBossVars *)pvars)->goal_in, &((struct KerwanBossVars *)pvars)->goal_in, node_moby + 0x10);
        kerwan_boss_move(moby, &((struct KerwanBossVars *)pvars)->goal_in, fast_atan2(HX - moby->position.x, HY - moby->position.y), -1);
        if (dist2_xy(&moby->position, &((struct KerwanBossVars *)pvars)->goal_in) < 5.0f) {
            moby_set_state(moby, 7, 2);
        }
        break;
    case 7:
        if (moby_state_entered(moby) != 0) {
            if (((struct KerwanBossVars *)pvars)->unk_1BC == 2) {
                ((struct KerwanBossVars *)pvars)->unk_198 = kerwan_boss_hover_height;
                if (moby->cur_seq != 6) {
                    moby_anim_blend(moby, 6, 0, 10);
                }
            } else if ((((struct KerwanBossVars *)pvars)->unk_1B8 == 2 && ((struct KerwanBossVars *)pvars)->unk_1D4 >= 0x65) || (((struct KerwanBossVars *)pvars)->unk_1B8 == 1 && ((struct KerwanBossVars *)pvars)->unk_1D8 >= 0x65)
                       || ((struct KerwanBossVars *)pvars)->unk_1B0 != 0) {
                if (moby->cur_seq != 1) {
                    moby_anim_blend(moby, 1, 0, 10);
                }
            } else if (moby->cur_seq != 0) {
                moby_anim_blend(moby, 0, 0, 10);
            }
        }
        if (moby->prev_seq == moby->cur_seq && moby->prev_seq == 1 && (moby->anim_flags & 2)) {
            moby_anim_blend(moby, 0, 0, 10);
            ((struct KerwanBossVars *)pvars)->unk_1B0 = 0;
        }
        if (((struct KerwanBossVars *)pvars)->unk_1B8 == 0) {
            ((struct KerwanBossVars *)pvars)->unk_1B8 = 2;
        }
        target_yaw = fast_atan2(HX - moby->position.x, HY - moby->position.y);
        if (((struct KerwanBossVars *)pvars)->unk_1BC == 2) {
            kerwan_boss_move(moby, &((struct KerwanBossVars *)pvars)->goal_in, target_yaw, -1);
        } else {
            kerwan_boss_move(moby, &moby->position, target_yaw, -1);
        }
        near_target = 0;
        if (((struct KerwanBossVars *)pvars)->unk_1BC == 2 && dist2_xy(&moby->position, &((struct KerwanBossVars *)pvars)->goal_in) < 1.0f) {
            near_target = 1;
        }
        want_move = 0;
        if (((struct KerwanBossVars *)pvars)->unk_1B0 == 0) {
            cur = *(u32 *)&((struct KerwanBossVars *)pvars)->best_group;
            if (cur == *(u32 *)&((struct KerwanBossVars *)pvars)->unk_214 || kerwan_boss_anchor_max_frames < ((struct KerwanBossVars *)pvars)->unk_1AC) {
                want_move = 1;
            }
            if (((struct KerwanBossVars *)pvars)->unk_1B8 == 2 && moby->prev_state != 5) {
                if (((struct KerwanBossVars *)pvars)->unk_216 == 1) {
                    dist_next = dist2_xy(&hero.pos, (((struct KerwanBossVars *)pvars)->best_group != 0 ? moby_array + (((struct KerwanBossVars *)path_of(pvars))->second_anchors[0] << 8)
                                                                                 : moby_array + (((struct KerwanBossVars *)path_of(pvars))->first_anchors[0] << 8)) + 0x10);
                    dist_other = dist2_xy(&hero.pos, (((struct KerwanBossVars *)pvars)->unk_210 == 0 ? moby_array + (((struct KerwanBossVars *)path2_of(pvars))->first_anchors[0] << 8)
                                                                                  : moby_array + (((struct KerwanBossVars *)path2_of(pvars))->second_anchors[0] << 8)) + 0x10);
                    if (dist_next < dist_other) {
                        want_move = 1;
                    }
                } else if (((struct KerwanBossVars *)pvars)->unk_212 != 2 - ((struct KerwanBossVars *)pvars)->unk_216) {
                    want_move = 1;
                }
            }
            if (((struct KerwanBossVars *)pvars)->unk_190 == 2 && ((struct KerwanBossVars *)pvars)->unk_1B0 == 0) {
                if ((near_target && moby->prev_state != 5) || ((struct KerwanBossVars *)pvars)->unk_1BC == 0) {
                    want_move = 1;
                }
            }
        }
        want_melee = 0;
        if (want_move == 0) {
            if ((((struct KerwanBossVars *)pvars)->unk_190 == 1 && near_target) || (((struct KerwanBossVars *)pvars)->unk_190 == 3 && near_target && rand_below(2) != 0)) {
                want_melee = 1;
            }
            if (((struct KerwanBossVars *)pvars)->unk_1B0 != 0 && near_target) {
                want_melee = 1;
            }
        }
        want_attack = 0;
        if (want_move == 0 && want_melee == 0 && ((struct KerwanBossVars *)pvars)->unk_1B0 == 0) {
            if (((struct KerwanBossVars *)pvars)->unk_1B8 == 2) {
                want_attack = ((struct KerwanBossVars *)pvars)->unk_1D4 < 1;
            }
            if (((struct KerwanBossVars *)pvars)->unk_1B8 == 1 && ((struct KerwanBossVars *)pvars)->unk_1D8 <= 0) {
                want_attack = 1;
            }
            if (angle_between(target_yaw, moby->rotation.z) > 0.017453292f) {
                want_attack = 0;
            }
            if (((struct KerwanBossVars *)pvars)->unk_1BC == 2) {
                if (((struct KerwanBossVars *)pvars)->unk_190 == 1) {
                    want_attack = 0;
                }
                if (!near_target && ((struct KerwanBossVars *)pvars)->unk_1B8 == 2) {
                    want_attack = 0;
                }
            }
        }
        if (((struct KerwanBossVars *)pvars)->unk_224 != 0) {
            moby_set_state(moby, 10, -1);
        } else if (want_melee) {
            moby_set_state(moby, 4, -1);
        } else if (want_move) {
            moby_set_state(moby, 5, -1);
        } else if (want_attack) {
            if (((struct KerwanBossVars *)pvars)->unk_1B8 == 2) {
                moby_set_state(moby, 8, -1);
            } else if (((struct KerwanBossVars *)pvars)->unk_1B8 == 1) {
                moby_set_state(moby, 9, -1);
            }
        }
        break;
    case 8:
        if (((struct KerwanBossVars *)pvars)->timer2 == 0) {
            throw_four = 0;
            if (((struct KerwanBossVars *)pvars)->unk_190 == 3) {
                throw_four = rand_below(2) != 0;
            }
            ((struct KerwanBossVars *)pvars)->timer = 1;
            ((struct KerwanBossVars *)pvars)->timer2 = throw_four ? 2 : 3;
            ((struct KerwanBossVars *)pvars)->throw_four = throw_four;
        }
        if (moby_state_entered(moby) != 0) {
            if (((struct KerwanBossVars *)pvars)->unk_1BC == 2) {
                if (moby->cur_seq != 8) {
                    moby_anim_blend(moby, 8, 0, 10);
                }
            } else if (moby->cur_seq != 12) {
                moby_anim_blend(moby, 12, 0, 10);
            }
        }
        if (moby->prev_seq == moby->cur_seq) {
            if (((struct KerwanBossVars *)pvars)->unk_1C0 == 0 && ((struct KerwanBossVars *)pvars)->unk_1C4 == 0 && ((struct KerwanBossVars *)pvars)->unk_1C8 == 0 && ((struct KerwanBossVars *)pvars)->unk_1CC == 0) {
                if (anim_frame_reached(moby, ((struct KerwanBossVars *)pvars)->unk_1BC == 2 ? 14.0f : 5.0f) != 0) {
                    moby->anim_speed = ((struct KerwanBossVars *)pvars)->throw_four != 0 ? kerwan_boss_quad_throw_anim_speed : kerwan_boss_throw_anim_speed;
                    moby_point_position(moby, 4, &v10);
                    moby_point_position(moby, 5, &v20);
                    vec_add_ab(&muzzle_pos, &v10, &v20);
                    vec_scale(&muzzle_pos, &muzzle_pos, 0.5f);
                    if (((struct KerwanBossVars *)pvars)->throw_four != 0) {
                        ((struct KerwanBossVars *)pvars)->unk_1C0 = kerwan_energy_ball_spawn(moby, (f32 *)&muzzle_pos, 0.333f, ((struct KerwanBossVars *)pvars)->damage_56);
                        ((struct KerwanBossVars *)pvars)->unk_1C4 = kerwan_energy_ball_spawn(moby, (f32 *)&muzzle_pos, 0.333f, ((struct KerwanBossVars *)pvars)->damage_56);
                        ((struct KerwanBossVars *)pvars)->unk_1C8 = kerwan_energy_ball_spawn(moby, (f32 *)&muzzle_pos, 0.333f, ((struct KerwanBossVars *)pvars)->damage_56);
                        ((struct KerwanBossVars *)pvars)->unk_1CC = kerwan_energy_ball_spawn(moby, (f32 *)&muzzle_pos, 0.333f, ((struct KerwanBossVars *)pvars)->damage_56);
                    } else {
                        ((struct KerwanBossVars *)pvars)->unk_1C0 = kerwan_energy_ball_spawn(moby, (f32 *)&muzzle_pos, 1.0f, ((struct KerwanBossVars *)pvars)->damage_55);
                        ((struct KerwanBossVars *)pvars)->unk_1C4 = 0;
                        ((struct KerwanBossVars *)pvars)->unk_1C8 = 0;
                        ((struct KerwanBossVars *)pvars)->unk_1CC = 0;
                    }
                } else if (anim_frame_reached(moby, 35.0f) != 0) {
                    if (--((struct KerwanBossVars *)pvars)->timer2 == 0) {
                        ((struct KerwanBossVars *)pvars)->unk_1D4 = kerwan_boss_throw_cooldown;
                        ((struct KerwanBossVars *)pvars)->unk_1D8 = ((struct KerwanBossVars *)pvars)->unk_1D8 > 0x31 ? ((struct KerwanBossVars *)pvars)->unk_1D8 : 0x32;
                        ((struct KerwanBossVars *)pvars)->unk_1B8 = 1;
                        ((struct KerwanBossVars *)pvars)->unk_1B0 = 1;
                    } else {
                        ((struct KerwanBossVars *)pvars)->unk_1D4 = 0x32;
                    }
                    if (((struct KerwanBossVars *)pvars)->unk_1A0 < 0.0f) {
                        ((struct KerwanBossVars *)pvars)->unk_1A0 = 0.0f;
                    }
                    moby_set_state(moby, 7, -1);
                }
            } else {
                if (anim_frame_reached(moby, ((struct KerwanBossVars *)pvars)->unk_1BC == 2 ? 15.0f : 7.0f) != 0) {
                    moby_play_sound(0, 0, moby);
                }
                charge_start_frame = ((struct KerwanBossVars *)pvars)->unk_1BC == 2 ? 14.0f : 5.0f;
                charge_end_frame = ((struct KerwanBossVars *)pvars)->unk_1BC == 2 ? 21.0f : 15.0f;
                charge = (moby_anim_frame_number(moby) - charge_start_frame) / (charge_end_frame - charge_start_frame);
                if (charge > 1.0f) {
                    charge = 1.0f;
                } else if (charge < 0.0f) {
                    charge = 0.0f;
                }
                moby_point_position(moby, 4, &v10);
                moby_point_position(moby, 5, &v20);
                vec_add_ab(&muzzle_pos, &v10, &v20);
                vec_scale(&muzzle_pos, &muzzle_pos, 0.5f);
                balls = (&((struct KerwanBossVars *)pvars)->unk_1C0);
                for (i = 0; i < 4; i++) {
                    if (balls[i] != 0) {
                        kerwan_energy_ball_hold(balls[i], charge, (f32 *)&muzzle_pos, &((struct KerwanBossVars *)pvars)->drift);
                    }
                }
                if (charge >= 1.0f || ((struct KerwanBossVars *)pvars)->throw_four != 0) {
                    for (k = 0; k < (((struct KerwanBossVars *)pvars)->throw_four != 0 ? 4 : 1); k++) {
                        if (((struct KerwanBossVars *)pvars)->throw_four != 0) {
                            late_charge = (charge - 0.5f) + (charge - 0.5f);
                            if (late_charge < 0.0f || (s32)(late_charge * 3.0f + 0.1f) < k) {
                                continue;
                            }
                        }
                        if (balls[k] != 0) {
                            kerwan_energy_ball_hold(balls[k], 1.0f, (f32 *)&muzzle_pos, &((struct KerwanBossVars *)pvars)->drift);
                            vec_sub_ab(&v20, &moby->position, &hero.pos);
                            if (((struct KerwanBossVars *)pvars)->throw_four != 0) {
                                vec_set_length(&v20, &v20, vec_length(&v20) * 0.5f < kerwan_boss_throw_max_offset ? vec_length(&v20) * 0.5f : kerwan_boss_throw_max_offset);
                                scatter_yaw = rand_angle();
                                scatter_radius = rand_range(0.0f, kerwan_boss_throw_max_offset);
                                v30.x = fast_cos(scatter_yaw) * scatter_radius;
                                v30.y = fast_sin(scatter_yaw) * scatter_radius;
                                v30.z = 0.0f;
                                vec_add_ab(&v20, &v20, &v30);
                            } else {
                                vec_set_length(&v20, &v20, vec_length(&v20) * 0.5f < kerwan_boss_throw_max_offset ? vec_length(&v20) * 0.5f : kerwan_boss_throw_max_offset);
                            }
                            vec_add_ab(&v10, &hero.pos, &v20);
                            throw_speed = kerwan_boss_ball_throw_speed;
                            if (((struct KerwanBossVars *)pvars)->throw_four != 0) {
                                throw_speed *= rand_range(0.8f, 1.4f);
                            }
                            flight_frames = vec_distance_xy((u8 *)balls[k] + 0x10, &v10) / throw_speed;
                            kerwan_boss_lead_target(moby, (f32 *)&v10, &((struct KerwanBossVars *)pvars)->drift, (f32 *)&v10, flight_frames);
                            v10.z = ((struct Moby *)NODE(pvars, 0x214, 0x216))->position.z + 2.618f;
                            throw_yaw = fast_atan2(v10.x - moby->position.x, v10.y - moby->position.y);
                            flat_speed = vec_distance_xy((u8 *)balls[k] + 0x10, &v10) / flight_frames;
                            v20.x = fast_cos(throw_yaw) * flat_speed;
                            v20.y = fast_sin(throw_yaw) * flat_speed;
                            *(s32 *)&v20.z = 0;
                            v20.z = -fabs_asm(((struct Moby *)balls[k])->position.z - v10.z) / flight_frames;
                            vec_add_ab(&v20, &v20, &((struct KerwanBossVars *)pvars)->drift);
                            kerwan_energy_ball_launch(balls[k], (f32 *)&v20, &((struct KerwanBossVars *)pvars)->drift, NODE(pvars, 0x214, 0x216));
                            balls[k] = 0;
                            if (((struct KerwanBossVars *)pvars)->throw_four == 0 || k == 3) {
                                moby->anim_speed = 1.0f;
                            }
                        }
                    }
                }
            }
        }
        kerwan_boss_move(moby, &moby->position, moby->rotation.z, -1);
        break;
    case 9:
        if (((struct KerwanBossVars *)pvars)->timer2 == 0) {
            ((struct KerwanBossVars *)pvars)->timer = 0;
            ((struct KerwanBossVars *)pvars)->timer2 = 4;
        }
        if (((struct KerwanBossVars *)pvars)->timer == 0) {
            kerwan_boss_mark_aim(moby);
            ((struct KerwanBossVars *)pvars)->timer = 20;
            ((struct KerwanBossVars *)pvars)->unk_1EC = kerwan_boss_shot_sweep_start;
        }
        if (moby_state_entered(moby) != 0) {
            if (((struct KerwanBossVars *)pvars)->unk_1BC == 2) {
                if (moby->cur_seq != 7) {
                    moby_anim_blend(moby, 7, 0, 10);
                }
            } else if (moby->cur_seq != 11) {
                moby_anim_blend(moby, 11, 0, 10);
            }
            moby->anim_speed = kerwan_boss_shot_anim_speed;
        }
        pos = &moby->position;
        *(vu0_q *)&muzzle_pos = *(vu0_q *)pos;
        muzzle_pos.z += 5.0f;
        ((struct KerwanBossVars *)pvars)->unk_350.y = ((struct KerwanBossVars *)pvars)->unk_2D0.y = -fast_atan2(vec_distance_xy(&muzzle_pos, &hero.pos), hero.pos.z - muzzle_pos.z);
        if (((struct KerwanBossVars *)pvars)->unk_1BC == 2) {
            pos = pvars + 0x260;
            kerwan_boss_move(moby, pos, fast_atan2(HX - moby->position.x, HY - moby->position.y), -1);
        } else {
            kerwan_boss_move(moby, pos, moby->rotation.z, -1);
        }
        shoot = 0;
        if (moby->prev_seq == moby->cur_seq) {
            if (anim_frame_reached(moby, ((struct KerwanBossVars *)pvars)->unk_1BC == 2 ? 8.0f : 6.5f) != 0) {
                moby_point_position(moby, 2, &muzzle_pos);
                shoot = 1;
            } else if (anim_frame_reached(moby, 0.5f) != 0) {
                moby_point_position(moby, 3, &muzzle_pos);
                shoot = 1;
            }
        }
        if (shoot) {
            kerwan_boss_aim_point(moby, (f32 *)&v20);
            vec_sub_ba(&v30, &moby->position, &v20);
            vec_set_length(&v30, &v30, ((struct KerwanBossVars *)pvars)->unk_1EC);
            vec_add_ab(&v20, &v20, &v30);
            shot_frames = vec_distance_xy(&muzzle_pos, &v20) / 0.80000007f;
            kerwan_boss_lead_target(moby, (f32 *)&v20, &((struct KerwanBossVars *)pvars)->drift, (f32 *)&v10, shot_frames);
            kerwan_boss_shot_spawn(moby, (f32 *)&muzzle_pos, (f32 *)&v10, &((struct KerwanBossVars *)pvars)->drift, 0.5f, ((struct KerwanBossVars *)pvars)->damage);
            ((struct KerwanBossVars *)pvars)->unk_1EC -= 1.0f;
            if (--((struct KerwanBossVars *)pvars)->timer == 0) {
                if (--((struct KerwanBossVars *)pvars)->timer2 == 0) {
                    ((struct KerwanBossVars *)pvars)->unk_1D8 = kerwan_boss_shot_cooldown;
                    ((struct KerwanBossVars *)pvars)->unk_1B8 = 2;
                    ((struct KerwanBossVars *)pvars)->unk_1D4 = ((struct KerwanBossVars *)pvars)->unk_1D4 > 0x31 ? ((struct KerwanBossVars *)pvars)->unk_1D4 : 0x32;
                    ((struct KerwanBossVars *)pvars)->unk_1B0 = 1;
                } else {
                    ((struct KerwanBossVars *)pvars)->unk_1D8 = 0x4B;
                }
                if (((struct KerwanBossVars *)pvars)->unk_1A0 < 0.0f) {
                    ((struct KerwanBossVars *)pvars)->unk_1A0 = 0.0f;
                }
                moby_set_state(moby, 7, -1);
            }
        }
        break;
    case 5:
        pick_node = 0;
        if (moby_state_entered(moby) != 0) {
            if (moby->prev_state == 4) {
                moby_set_state(moby, 7, -1);
            } else if (((struct KerwanBossVars *)pvars)->unk_1BC != 2) {
                moby_set_state(moby, 3, -1);
            } else {
                cur = *(u32 *)&((struct KerwanBossVars *)pvars)->unk_210;
                if (cur == *(u32 *)&((struct KerwanBossVars *)pvars)->unk_214
                    || (((struct KerwanBossVars *)pvars)->unk_210 != (s16)((struct KerwanBossVars *)pvars)->unk_214 && abs_asm(((struct KerwanBossVars *)pvars)->unk_212 - ((struct KerwanBossVars *)pvars)->unk_216) == 2)
                    || moby->prev_state == 3 || moby->prev_state == 7) {
                    pick_node = 1;
                }
                if (moby->cur_seq != 6) {
                    moby_anim_blend(moby, 6, rand_below(((struct MobySequence *)moby->pclass->sequences[6])->frame_count), 10);
                }
            }
        }
        if (((struct KerwanBossVars *)pvars)->unk_1B8 == 2) {
            if (pick_node) {
                if (((struct KerwanBossVars *)pvars)->unk_1E8 != 0) {
                    ((struct KerwanBossVars *)pvars)->best_group = 1 - (u16)((struct KerwanBossVars *)pvars)->unk_214;
                } else {
                    ((struct KerwanBossVars *)pvars)->best_group = (u16)((struct KerwanBossVars *)pvars)->unk_210;
                }
                if (((struct KerwanBossVars *)pvars)->unk_216 == 1) {
                    dist_first = dist2_xy(&hero.pos, moby_array + ((((struct KerwanBossVars *)pvars)->best_group == 0 ? ((struct KerwanBossVars *)pvars)->first_anchors[0] : ((struct KerwanBossVars *)pvars)->second_anchors[0]) << 8) + 0x10);
                    dist_last = dist2_xy(&hero.pos, moby_array + ((((struct KerwanBossVars *)pvars)->best_group == 0 ? ((struct KerwanBossVars *)pvars)->first_anchors[2] : ((struct KerwanBossVars *)pvars)->second_anchors[2]) << 8) + 0x10);
                    ((struct KerwanBossVars *)pvars)->best_index = dist_first < dist_last ? 2 : 0;
                } else {
                    ((struct KerwanBossVars *)pvars)->best_index = 2 - *(u16 *)&((struct KerwanBossVars *)pvars)->unk_216;
                }
                ((struct KerwanBossVars *)pvars)->unk_250.x = ((struct KerwanBossVars *)pvars)->best_index < ((struct KerwanBossVars *)pvars)->unk_216 ? 6.0f : -6.0f;
                ((struct KerwanBossVars *)pvars)->unk_250.z = 1.618f;
                *(s32 *)&((struct KerwanBossVars *)pvars)->unk_250.y = 0;
                if (((struct KerwanBossVars *)pvars)->best_group != 0) {
                    dest_moby = moby_array + (((struct KerwanBossVars *)path_of(pvars))->second_anchors[0] << 8);
                } else {
                    dest_moby = moby_array + (((struct KerwanBossVars *)path_of(pvars))->first_anchors[0] << 8);
                }
                vec_rotate_by_matrix(&((struct KerwanBossVars *)pvars)->goal_in, &((struct KerwanBossVars *)pvars)->unk_250.x, dest_moby + 0xC0);
                vec_add_ba(&((struct KerwanBossVars *)pvars)->goal_in, &((struct KerwanBossVars *)pvars)->goal_in, dest_moby + 0x10);
            }
        } else {
            if (pick_node) {
                do {
                    ((struct KerwanBossVars *)pvars)->best_group = ((struct KerwanBossVars *)pvars)->unk_1E8 != 0 ? rand_int(0, 1) : 0;
                    ((struct KerwanBossVars *)pvars)->best_index = rand_int(0, 2);
                    ((struct KerwanBossVars *)pvars)->unk_250.x = rand_range(-6.0f, 6.0f);
                    ((struct KerwanBossVars *)pvars)->unk_250.z = 1.618f;
                    *(s32 *)&((struct KerwanBossVars *)pvars)->unk_250.y = 0;
                    same_as_current = 0;
                    if (NODE(pvars, 0x218, 0x21A) == NODE(pvars, 0x210, 0x212) || NODE(pvars, 0x218, 0x21A) == NODE(pvars, 0x214, 0x216)) {
                        same_as_current = 1;
                    }
                    pick_node = same_as_current;
                } while (pick_node);
            }
            if (((struct KerwanBossVars *)pvars)->best_group != 0) {
                dest_moby = moby_array + (((struct KerwanBossVars *)path_of(pvars))->second_anchors[0] << 8);
            } else {
                dest_moby = moby_array + (((struct KerwanBossVars *)path_of(pvars))->first_anchors[0] << 8);
            }
            vec_rotate_by_matrix(&((struct KerwanBossVars *)pvars)->goal_in, &((struct KerwanBossVars *)pvars)->unk_250.x, dest_moby + 0xC0);
            vec_add_ba(&((struct KerwanBossVars *)pvars)->goal_in, &((struct KerwanBossVars *)pvars)->goal_in, dest_moby + 0x10);
        }
        if (((struct KerwanBossVars *)pvars)->unk_1BC == 2) {
            kerwan_boss_move(moby, &((struct KerwanBossVars *)pvars)->goal_in, fast_atan2(HX - moby->position.x, HY - moby->position.y), -1);
            if (((struct KerwanBossVars *)pvars)->unk_190 != 1 && ((struct KerwanBossVars *)pvars)->unk_1B8 == 1) {
                moby_set_state(moby, 7, -1);
            } else if (dist2_xy(&moby->position, &((struct KerwanBossVars *)pvars)->goal_in) < 1.0f) {
                if (((struct KerwanBossVars *)pvars)->unk_190 == 1 || (((struct KerwanBossVars *)pvars)->unk_190 == 3 && rand_below(2) != 0)) {
                    moby_set_state(moby, 4, -1);
                } else {
                    moby_set_state(moby, 7, -1);
                }
            }
        } else {
            kerwan_boss_move(moby, &moby->position, moby->rotation.z, -1);
        }
        break;
    case 10:
        if (moby_state_entered(moby) != 0) {
            if (((struct KerwanBossVars *)pvars)->unk_1BC == 2) {
                moby_set_state(moby, 4, -1);
            } else {
                if (moby->cur_seq != 2) {
                    moby_anim_blend(moby, 2, 0, 10);
                }
                ((struct KerwanBossVars *)pvars)->unk_224 = 0;
                ((struct KerwanBossVars *)pvars)->unk_1B0 = 0;
                ((struct KerwanBossVars *)pvars)->unk_1E4 = kerwan_boss_taunt_cooldown;
                D_001A73E8[0] = 0;
            }
        }
        if (moby->cur_seq == 2 && moby->prev_seq == moby->cur_seq && (moby->anim_flags & 2)) {
            moby_set_state(moby, 7, -1);
        }
        kerwan_boss_move(moby, &moby->position, moby->rotation.z, -1);
        break;
    case 11:
        if (moby_state_entered(moby) != 0) {
            pp11 = (&((struct KerwanBossVars *)pvars)->unk_1C0);
            for (i11 = 0; i11 < 4; i11++) {
                if (*pp11 != 0) {
                    gui_set_screen_size_forward(*pp11);
                    *pp11 = 0;
                }
                pp11++;
            }
            if (((struct KerwanBossVars *)pvars)->unk_1BC == 2) {
                if (moby->cur_seq != 9) {
                    moby_anim_blend(moby, 9, 0, 7);
                }
            } else if (moby->cur_seq != 13) {
                moby_anim_blend(moby, 13, 0, 7);
            }
        }
        ((struct KerwanBossVars *)pvars)->unk_19C = frame_counter + 2;
        if ((moby->cur_seq == 9 && anim_frame_reached(moby, 32.0f) != 0)
            || (moby->cur_seq == 13 && anim_frame_reached(moby, 25.0f) != 0)) {
            switch (moby->behavior) {
            case 1:
                moby_set_state(moby, 2, -1);
            case 2:
                moby_set_state(moby, 5, -1);
            }
        }
        kerwan_boss_move(moby, &moby->position, moby->rotation.z, -1);
        break;
    case 12:
        if (moby_state_entered(moby) != 0) {
            pp12 = (&((struct KerwanBossVars *)pvars)->unk_1C0);
            for (i12 = 0; i12 < 4; i12++) {
                if (*pp12 != 0) {
                    gui_set_screen_size_forward(*pp12);
                    *pp12 = 0;
                }
                pp12++;
            }
            if (moby->cur_seq != 14) {
                moby_anim_blend(moby, 14, 0, 10);
            }
        }
        if (moby_is_triggered(moby) == 0) {
            D_001A4DBC[0] = 2;
        }
        if ((moby->anim_flags & 2) && moby->prev_seq == moby->cur_seq) {
            *(s32 *)&((struct Moby *)moby)->anim_speed = 0;
            moby_set_triggered(moby, 1);
        }
        kerwan_boss_move(moby, &moby->position, moby->rotation.z, -1);
        break;
    case 1:
        break;
    }
    kerwan_boss_jet_particles(moby);
    kerwan_boss_timers_update(moby);
}
/* localdecomp:end func_L16_003C9768 */

/* localdecomp:start func_L16_003CB420 */
#include "vu0.h"
extern u8 kerwan_boss_attempt_counted;
__asm__(".extern D_001DE970_sda, 1");
extern s32 kerwan_boss_attempt_count;
__asm__(".extern D_001DE96C_sda, 4");
extern u8 *moby_array_sda;
__asm__(".extern D_001E015C_sda, 4");
extern KerwanBossUpkeepKerwanBossHealthBar kerwan_boss_health_bar;

typedef struct {
    /* 0x000 */ u8 pad_00[0x240];
    /* 0x240 */ vu0_q unk_240;
} KerwanBossUpdatePvars;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} KerwanBossUpdateCollision;


/* Shared upkeep of the Kerwan boss each frame: initializes it, applies hits (with a flinch once
   enough damage has built up), sends it back to an anchor moby when it has strayed far, sets the
   fight phase from its health, shows the boss health bar, and tracks which anchor mobys the hero
   and the boss are on. */
s32 kerwan_boss_upkeep(void *self) {
    extern void kerwan_boss_init(void *);
    extern KerwanBossHit *damage_queue_get(void *, s32, s32);
    extern s32 moby_weapon_item(void *);
    extern void moby_hit_flash_start_front(void *, void *);
    extern s32 moby_set_state(void *, s32, s32);
    extern s32 moby_killed(void *, s32, s32);
    extern void hud_l01_health_gauge_show(s32, s32, f32);
    extern void moby_colour_pulse_update(void *, void *);
    extern void moby_set_colour_packed(void *, s32);
    extern void enemy_roster_add(void *, s32);
    extern u8 *moby_moving_collision(void *);
    struct Moby *moby = self;
    KerwanBossUpkeepVarsData *pvars = moby->pvar;
    u8 *e;
    KerwanBossUpdateCollision *collision;
    s32 i, j, best_group, best_index, state, node;
    s32 *path, *path2, *path3, *path4;
    f32 dist, best_dist, health_fraction;
    if (moby->state == 0) kerwan_boss_init(moby);
    if (!kerwan_boss_attempt_counted && moby->behavior) { kerwan_boss_attempt_counted=1; kerwan_boss_attempt_count++; }
    e=(u8 *)damage_queue_get(moby,-1,0);
    if (e) {
        if (frame_counter >= pvars->f19c && moby->state!=11 && moby->behavior!=3 && moby->behavior!=0) {
            if (((KerwanBossHit *)e)->source) pvars->damage.weapon=moby_weapon_item(((KerwanBossHit *)e)->source);
            pvars->damage.health-=((KerwanBossHit *)e)->damage;
            pvars->f19c=frame_counter+8;
            pvars->unk_37=255;
            moby_hit_flash_start_front(moby,(u8 *)pvars+0x30);
            pvars->f1a0+=((KerwanBossHit *)e)->damage;
            if (pvars->f1a0 >= (f32)pvars->damage.max_health/10.0f) {
                moby_set_state(moby,11,-1);
                pvars->f1a0=-1000.0f;
            }
        }
        moby->hit=255;
    }
    if ((frame_counter&31)==(((s32)moby>>8)&31) && moby->state!=8 && moby->state!=9) {
        best_group=-1; best_index=-1; best_dist=1000000.0f;
        for(i=0;i<3;i++) {
            dist=dist2_xy(&moby->position,moby_array+(pvars->f1f0[i]<<8)+0x10);
            if(dist<best_dist) {best_dist=dist;best_group=0;best_index=i;}
            dist=dist2_xy(&moby->position,moby_array+(pvars->f1fc[i]<<8)+0x10);
            if(dist<best_dist) {best_dist=dist;best_group=1;best_index=i;}
        }
        if(best_dist>400.0f) {pvars->unk_218=best_group;pvars->best_index=best_index;moby_set_state(moby,6,-1);}
    }
    health_fraction=pvars->damage.health/(f32)pvars->damage.max_health;
    if(health_fraction<=0.0f) {
        if(pvars->f1bc==0) {
            if(moby->behavior!=3) moby_killed(moby,0x200,3);
            moby_set_state(moby,12,3);
        } else moby_set_state(moby,4,-1);
    }
    if(health_fraction>0.666f) pvars->unk_190=1; else if(health_fraction>0.333f) pvars->unk_190=2; else pvars->unk_190=3;
    if(pvars->f1bc==2) {
        if(pvars->unk_218) e=moby_array_sda+(pvars->f1fc[pvars->best_index]<<8);
        else e=moby_array_sda+(pvars->f1f0[pvars->best_index]<<8);
        vec_rotate_by_matrix((u8 *)pvars+0x260,(u8 *)pvars+0x250,e+0xC0);
        vec_add_ba((u8 *)pvars+0x260,(u8 *)pvars+0x260,e+0x10);
    }
    if(hero.health<pvars->health && pvars->f1e4<=0) pvars->unk_224=1;
    pvars->health=hero.health;
    if(moby->behavior && moby->behavior!=3) {
        hud_l01_health_gauge_show(4,0,health_fraction<0.0f?0.0f:health_fraction);
        if(!kerwan_boss_health_bar.owner) {kerwan_boss_health_bar.owner=moby;kerwan_boss_health_bar.timer=0;}
    } else if(kerwan_boss_health_bar.owner==moby) kerwan_boss_health_bar.owner=0;
    moby_colour_pulse_update(moby,(u8 *)pvars+0x30);
    if(!pvars->unk_30) moby_set_colour_packed(moby,pvars->colour);
    enemy_roster_add(moby,3);
    qzero((u8 *)pvars+0x2D0);qzero((u8 *)pvars+0x350);
    pvars->target_info.target=(s32)hero.body_moby;
    pvars->target_info.valid=1;
    if(pvars->walker.ground_moby) pvars->f1a4=pvars->walker.ground_moby;
    if(pvars->f1a4) {
        for(j=0;j<3;j++) {
            if((void *)hero.ground_moby==moby_array+(pvars->f1f0[j]<<8)) {pvars->unk_214=0;pvars->unk_216=j;}
            else if((void *)hero.ground_moby==moby_array+(pvars->f1fc[j]<<8)) {pvars->unk_214=1;pvars->unk_216=j;}
            if(pvars->f1a4==moby_array+(pvars->f1f0[j]<<8)) {pvars->unk_210=0;pvars->best_index2=j;}
            else if(pvars->f1a4==moby_array+(pvars->f1fc[j]<<8)) {pvars->unk_210=1;pvars->best_index2=j;}
        }
        if(pvars->best_index==-1) pvars->best_index=pvars->best_index2;
        if(pvars->unk_218==-1) pvars->unk_218=pvars->unk_210;
        collision=moby_moving_collision(pvars->f1a4);
        if(collision) ((KerwanBossUpdatePvars *)pvars)->unk_240=collision->unk_10;
        if(pvars->f1a8!=pvars->f1a4) {pvars->f1a8=pvars->f1a4;pvars->f1ac=0;}
    }
}
/* localdecomp:end func_L16_003CB420 */
