#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L39_00559A38 */
extern f32 vec_distance_xy(u8 *, u8 *);
extern void vec_set_length(u8 *, u8 *, f32);
extern void squad_jitter_offsets(u8 *);
#include "vu0.h"
typedef struct SquadControllerVars {
    s32 count;
    u8 pad4[4];
    u8 *player;
    u8 padC[4];
    struct Moby *mobys[0x18];
    s32 state;
    u8 pad74[4];
    s32 slots_ready;
    f32 ground_z;
    vu0_v4 base;
    vu0_v4 goals[5];
    vu0_v4 offsets[5];
    u8 pad130[0x14];
    f32 *distances;
} SquadControllerVars;

extern f32 squad_anchor_leash_distance __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B3A4, 4");
extern f32 squad_hold_radius __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B3A0, 4");
extern f32 squad_bot_hover_jitter_min __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B3A8, 4");
extern f32 squad_bot_hover_jitter_max __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B3AC, 4");
extern f32 squad_bot_hover_height __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B2FC, 4");
extern f32 squad_cramped_line_spacing __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B39C, 4");
extern f32 squad_formation_radius __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B2F8, 4");
__asm__(".extern D_L39_0024B310, 4");
extern f32 squad_bot_formation_angles[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B330, 4");
extern f32 squad_ranger_formation_angles[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B350, 4");
extern f32 squad_ranger_formation_angle_spread[] __attribute__((section(".sdata")));
extern f32 *squad_distance_table __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B2F4, 4");
extern f32 squad_distance_table_aligned[];
extern s32 frame_count_mp;


/* Spreads a 0x109D moby around the target's aim point when k (`squad_check_cramped`) is
   set; pt0/pt50/pt60 are the caller's work vectors. Retail needs k to reach these two
   tests as a copy (the inline parameter): the first thread_jumps then does not thread
   the caller's `k == 0` jump past them and cse1 keeps the test on the k == 0 path
   (k9 a1/b5). Written in place: 406 rows; in place with a block-local copy of k for
   the two tests it matches too. LESSONS "Static inline helpers and hoisting"
   (`flux_trail_tube_add`: a helper whose parameter copy is retail's move). */
static inline void spread_00559A38(SquadControllerVars *v, struct Moby *m, SquadLeaderBotVars *mv, SquadLeaderBotVars *d8C, s32 i, s32 k, vu0_v4 *pt0, vu0_v4 *pt50, vu0_v4 *pt60) {
    extern f32 fast_atan2(f32, f32);
    if (k != 0) {
        vec_set_length((u8 *)pt0, (u8 *)pt0, (f32)i * squad_cramped_line_spacing + vec_distance_xy((u8 *)&d8C->aim, (u8 *)&v->base));
        vec_add_ab(&mv->tgt, pt0, &v->base);
        mv->tgt.z = v->ground_z;
        *pt50 = m->position;
        *pt60 = mv->tgt;
        if (4.0f < m->position.z - v->ground_z) {
            pt60->z = m->position.z + 0.5f;
        } else if (4.0f < v->ground_z - m->position.z) {
            pt50->z = v->ground_z + 0.5f;
        }
        mv->heading = fast_atan2(pt60->x - pt50->x, pt60->y - pt50->y);
        if (k != 1) {
            v->slots_ready = 0;
        }
    }
}

/* Turns *heading by g (`angle_add`) and, when g is not zero, puts the target
   3 units ahead along the new heading; t is the caller's work vector. The 0x109D
   arms call it with 0.0f. There the inlined `g != 0.0f` test is decided at
   inlining, but its $fcc0 compare of g's copy (a hard-register set) stays until
   flow; that use keeps the copy `g = 0.0` alive past jump1 (which deletes a copy
   nothing uses), so cse1 passes g instead of the constant in the call's block and
   loop.c hoists the copy out of the loop, the function's other 0.0 sets merged with
   it, into $f26, as retail does (`mov.s $f12,$f26`).
   The literal 0.0f at those calls, or a helper that only makes the call: 511 rows.
   A local vector in place of t takes a stack slot of its own (94 rows, offsets):
   the caller's vector is reused as scratch, as `eruptor_blast_update` reuses its hit
   record (LESSONS, "A struct reused as scratch space"). */
static inline void steer_00559A38(f32 g, f32 *heading, vu0_v4 *tgt, struct Moby *m, vu0_v4 *t) {
    extern f32 angle_add(f32, f32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    *heading = angle_add(g, *heading);
    if (g != 0.0f) {
        t->x = fast_cos(*heading) * 3.0f;
        t->y = fast_sin(*heading) * 3.0f;
        t->z = 0.0f;
        vec_add_ab(t, &m->position, t);
        *tgt = *t;
    }
}

/* Per-frame update of the moby that controls the hero's squad of bots. Destroys the bots if the
   hero record is gone, anchors the formation while the hero stands still, keeps the leader
   chosen and gives every bot a goal point and heading: class 0x109D and 0x109F are placed
   differently, and a squad that is hemmed in lines up behind the leader. */
void squad_controller_update(struct Moby *controller) {
    extern void squad_tick_timed_flag(u8 *);
    extern void net_msg_send_destroy(s32);
    extern void squad_follow_moving_hero(u8 *);
    extern void squad_update_ground_height(u8 *);
    extern struct Moby *squad_find_leader(u8 *, s32);
    extern void squad_place_ranger_home(struct Moby *, u8 *);
    extern void squad_place_leader_aim(struct Moby *, u8 *, s32);
    extern s32 squad_check_hero_climbed(u8 *);
    extern s32 squad_check_cramped(u8 *);
    extern s32 squad_bot_near_hero(u8 *, struct Moby *, vu0_v4 *);
    extern s32 vec_opposed_sign(vu0_v4 *, vu0_v4 *);
    extern f32 squad_bot_avoidance_turn(f32, struct Moby *, u8 *, u8 *);
    extern void squad_bot_gather_obstacles(struct Moby *, u8 *, u8 *);
    extern void squad_steer_apart(u8 *);
    extern f32 rand_range_mp(f32, f32);
    extern f32 fast_atan2(f32, f32);
    extern f32 angle_add(f32, f32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    SquadControllerVars *squad = controller->pvar;
    vu0_v4 t0;
    vu0_v4 t10;
    vu0_v4 t20;
    vu0_v4 t30;
    vu0_v4 t40;
    vu0_v4 t50;
    vu0_v4 t60;
    vu0_v4 t70;
    struct Moby *ranger_lead;
    struct Moby *leader;
    SquadRangerBotVars *ranger_lead_vars;
    SquadLeaderBotVars *leader_vars;
    struct Moby *head_bot;
    struct Moby *bot;
    SquadLeaderBotVars *bot_vars;
    s32 cramped;
    s32 i;
    s32 j;

    squad_tick_timed_flag(controller);
    if (squad->player == 0 || ((struct SquadControllerPlayer *)squad->player)->unk_2558 == 0) {
        for (j = 0; j < squad->count; j++) {
            u8 *e = *(u8 **)&squad->mobys[j]->guber;
            if (e[0x31] == 1) {
                net_msg_send_destroy(*(s32 *)e);
            }
        }
        squad->count = 0;
        return;
    }
    if (((struct SquadControllerPlayer *)squad->player)->yaw_rate < 0.040000003f || squad->state == 1) {
        if (squad->state == 0) {
            squad->base = (((struct Moby *)((SquadControllerVarsPlayer *)squad->player)->unk_2524))->position;
            squad->state = 1;
        }
        if (squad_anchor_leash_distance < vec_distance_xy((u8 *)&squad->base, (u8 *)&(((struct Moby *)((SquadControllerVarsPlayer *)squad->player)->unk_2524))->position)) {
            squad->state = 0;
        }
    } else {
        squad->state = 0;
        squad_follow_moving_hero(controller);
    }
    squad_update_ground_height(controller);
    if (squad->count > 0) {
        squad->player[0x1A11] = 1;
    } else {
        squad->player[0x1A11] = 0;
    }
    squad_jitter_offsets(controller);
    ranger_lead = squad_find_leader(controller, 0x109F);
    leader = squad_find_leader(controller, 0x109D);
    if (ranger_lead == 0 && leader == 0) {
        return;
    }
    ranger_lead_vars = 0;
    leader_vars = 0;
    if (leader != 0) {
        leader_vars = leader->pvar;
    }
    if (ranger_lead != 0) {
        ranger_lead_vars = ranger_lead->pvar;
    }
    head_bot = ranger_lead;
    squad->slots_ready = -1;
    if (leader != 0) {
        head_bot = leader;
    }
    if (ranger_lead != 0) {
        squad_place_ranger_home(ranger_lead, controller);
    }
    if (leader != 0) {
        squad_place_leader_aim(leader, controller, 0);
    }
    if (squad->distances == 0) {
        squad->distances = squad_distance_table_aligned;
    }
    squad_distance_table = squad->distances;
    if (squad_check_hero_climbed(controller) != 0) {
        for (i = 0; i < squad->count; i++) {
            bot = squad->mobys[i];
            if (bot->oclass == 0x109F) {
                ((SquadRangerBotVars *)bot->pvar)->flag = 1;
            }
        }
    }
    if (squad->state == 1) {
        for (i = 0; i < squad->count; i++) {
            if (squad->mobys[i]->oclass != 0x109D) {
                break;
            }
            if (squad_hold_radius < vec_distance_xy((u8 *)&squad->mobys[i]->position, ((struct SquadControllerPlayer *)squad->player)->unk_2558 + 0x180)) {
                break;
            }
        }
        if (i == squad->count) {
            for (i = 0; i < squad->count; i++) {
                SquadLeaderBotVars *e;
                if (squad->mobys[i]->oclass != 0x109D) {
                    break;
                }
                e = squad->mobys[i]->pvar;
                e->state = 1;
                e->tgt = squad->mobys[i]->position;
                e->valid = 0;
            }
            squad->slots_ready = 0;
            return;
        }
    }
    cramped = squad_check_cramped(controller);
    for (i = 0; i < squad->count; i++) {
        bot = squad->mobys[i];
        if (bot->oclass == 0x109D) {
            bot_vars = bot->pvar;
            bot_vars->state = squad->state;
            if (bot == head_bot) {
                leader_vars->tgt = leader_vars->aim;
                leader_vars->valid = 1;
                vec_add_ab(&leader_vars->tgt, &leader_vars->tgt, &squad->offsets[i]);
                t20 = leader->position;
                t30 = leader_vars->tgt;
                if (4.0f < leader->position.z - squad->ground_z) {
                    t30.z = leader->position.z + 0.5f;
                } else if (4.0f < squad->ground_z - leader->position.z) {
                    t20.z = squad->ground_z + 0.5f;
                }
                leader_vars->heading = fast_atan2(t30.x - t20.x, t30.y - t20.y);
                if (squad->player == 0 || ((struct SquadControllerPlayer *)squad->player)->unk_2D8 == 0) {
                    bot_vars->tgt.z = squad->ground_z + squad_bot_hover_height + rand_range_mp(squad_bot_hover_jitter_min, squad_bot_hover_jitter_max);
                } else {
                    bot_vars->tgt.z = squad->ground_z;
                    t40 = ((struct SquadControllerPlayer *)squad->player)->wall_contact_normal;
                    vec_set_length((u8 *)&t40, (u8 *)&t40, -(squad_bot_hover_height + rand_range_mp(squad_bot_hover_jitter_min, squad_bot_hover_jitter_max)));
                    vec_add_ab(&bot_vars->tgt, &bot_vars->tgt, &t40);
                }
                if (bot_vars->valid == 0) {
                    bot_vars->tgt = bot->position;
                }
                if (leader_vars == 0) {
                    break;
                }
                if (leader_vars->valid == 1) {
                    /* FAKEMATCH: dead branch: steer's `g != 0.0f` arm is never taken with 0.0f; its folded compare keeps the 0.0 copy alive so loop.c hoists it into $f26 as retail */
                    steer_00559A38(0.0f, &leader_vars->heading, &leader_vars->tgt, bot, &t40);
                    *(squad->goals + i) = bot_vars->tgt;
                } else {
                    squad->slots_ready = 0;
                }
                /* Dead store, deleted by flow after gcse: it keeps a join block
                   between this if/else and the continue, where gcse PRE inserts
                   i + 1 as in retail. Without it PRE puts i + 1 at the end of both
                   arms and jump2 cross-jumps the else arm with the 0x109F
                   `v->x78 = 0; continue;` (587 diff). Precedent: LESSONS
                   `crate_update` (`ok = 0;`), rac3 `shock_blaster_update`. */
                bot_vars = 0;
                continue;
            }
            if (squad_bot_near_hero(squad->player, bot, &t20) != 0) {
                bot_vars->heading = fast_atan2(t20.x - bot->position.x, t20.y - bot->position.y);
                bot_vars->valid = 1;
                continue;
            }
            {
                f32 r;
                f32 f;
                f32 ang;
                f32 tab;

                vec_sub_ab(&t0, &leader_vars->aim, &squad->base);
                f = 1.0f;
                ang = angle_add(fast_atan2(t0.x, t0.y), squad_bot_formation_angles[i] * 0.017453292f);
                tab = squad_distance_table[i];
                do {
                    r = f * tab;
                    t10.x = fast_cos(ang) * r;
                    t10.y = fast_sin(ang) * r;
                    t10.z = 0.0f;
                    f += 0.3f;
                    vec_add_ab(&bot_vars->tgt, &squad->base, &t10);
                    bot_vars->tgt.z = squad->ground_z;
                    vec_sub_ab(&t60, &bot_vars->tgt, &bot->position);
                    t50 = t60;
                    t30 = t60;
                    vec_sub_ab(&t60, &(((struct Moby *)((SquadControllerVarsPlayer *)squad->player)->unk_2524))->position, &squad->base);
                    t40 = t60;
                    t50 = t60;
                    t40.z = 0.0f;
                    if (1.0f <= f) {
                        if (vec_opposed_sign(&t30, &t40) == 1) {
                            if (vec_distance_xy((u8 *)&bot->position, (u8 *)&bot_vars->tgt) < 0.0f) {
                                bot_vars->tgt.x = fast_cos(bot->rotation.z) * 1.5f;
                                bot_vars->tgt.y = fast_sin(bot->rotation.z) * 1.5f;
                                bot_vars->tgt.z = 0.0f;
                                vec_add_ab(&bot_vars->tgt, &bot_vars->tgt, &bot->position);
                            }
                        }
                        break;
                    }
                    if (((struct SquadControllerPlayer *)squad->player)->yaw_rate < 0.060000002f) {
                        break;
                    }
                } while (vec_opposed_sign(&t30, &t40) == 1);
                bot_vars->valid = 1;
                vec_add_ab(&bot_vars->tgt, &bot_vars->tgt, &squad->offsets[i]);
                t50 = bot->position;
                t60 = bot_vars->tgt;
                if (4.0f < bot->position.z - squad->ground_z) {
                    t60.z = bot->position.z + 0.5f;
                } else if (4.0f < squad->ground_z - bot->position.z) {
                    t50.z = squad->ground_z + 0.5f;
                }
                if (cramped == 0) {
                    bot_vars->heading = fast_atan2(t60.x - t50.x, t60.y - t50.y);
                }
                /* FAKEMATCH: second name: the helper's parameter copy of k, so cse1 keeps the two k tests as retail */
                spread_00559A38(squad, bot, bot_vars, leader_vars, i, cramped, &t0, &t50, &t60);
                if (squad->player == 0 || ((struct SquadControllerPlayer *)squad->player)->unk_2D8 == 0) {
                    bot_vars->tgt.z = squad->ground_z + squad_bot_hover_height + rand_range_mp(squad_bot_hover_jitter_min, squad_bot_hover_jitter_max);
                } else {
                    bot_vars->tgt.z = squad->ground_z;
                    t70 = ((struct SquadControllerPlayer *)squad->player)->wall_contact_normal;
                    vec_set_length((u8 *)&t70, (u8 *)&t70, -(squad_bot_hover_height + rand_range_mp(squad_bot_hover_jitter_min, squad_bot_hover_jitter_max)));
                    vec_add_ab(&bot_vars->tgt, &bot_vars->tgt, &t70);
                }
                if (bot_vars->valid == 0) {
                    bot_vars->tgt = bot->position;
                }
                if (bot_vars->valid == 1) {
                    /* FAKEMATCH: dead branch: steer's `g != 0.0f` arm is never taken with 0.0f; its folded compare keeps the 0.0 copy alive so loop.c hoists it into $f26 as retail */
                    steer_00559A38(0.0f, &bot_vars->heading, &bot_vars->tgt, bot, &t40);
                    *(squad->goals + i) = bot_vars->tgt;
                } else {
                    squad->slots_ready = 0;
                }
            }
        } else if (bot->oclass == 0x109F) {
            f32 t;
            f32 ang;
            f32 f;
            f32 r;
            SquadRangerBotVars *bot_vars;

            bot_vars = bot->pvar;
            bot_vars->state = squad->state;
            if (squad->state == 1) {
                if (vec_distance_xy((u8 *)&bot->position, ((struct SquadControllerPlayer *)squad->player)->unk_2558 + 0x180) < 5.0f) {
                    bot_vars->tgt = bot->position;
                    bot_vars->valid = 0;
                    squad->slots_ready = 0;
                    continue;
                }
            }
            vec_sub_ab(&t20, &ranger_lead_vars->home, &squad->base);
            ang = fast_atan2(t20.x, t20.y);
            t = ((struct SquadControllerPlayer *)squad->player)->yaw_rate;
            if (squad->state == 1 || t < 0.060000002f) {
                t = 0.0f;
            }
            t = t / 0.14000001f;
            if (1.0f < t) {
                t = 1.0f;
            } else if (t < 0.0f) {
                t = 0.0f;
            }
            t = (squad_ranger_formation_angles[i] - squad_ranger_formation_angle_spread[i]) + t * squad_ranger_formation_angle_spread[i];
            ang = angle_add(ang, t * 0.017453292f);
            vec_distance_xy((u8 *)&bot->position, (u8 *)&squad->base);
            /* f is set after the call: with the call right before the loop
               label, flow adds a (use (const_int 0)) after it and sched1 orders
               the preheader differently (2 diff). */
            f = 1.0f;
            do {
                r = f * squad_formation_radius;
                t30.x = fast_cos(ang) * r;
                t30.y = fast_sin(ang) * r;
                t30.z = 0.0f;
                f += 0.3f;
                vec_add_ab(&bot_vars->tgt, &squad->base, &t30);
                bot_vars->tgt.z = squad->ground_z;
                vec_sub_ab(&t70, &bot_vars->tgt, &bot->position);
                t60 = t70;
                t40 = t70;
                vec_sub_ab(&t70, &(((struct Moby *)((SquadControllerVarsPlayer *)squad->player)->unk_2524))->position, &squad->base);
                t50 = t70;
                t60 = t70;
                t50.z = 0.0f;
                if (1.0f <= f) {
                    if (vec_opposed_sign(&t40, &t50) == 1) {
                        if (vec_distance_xy((u8 *)&bot->position, (u8 *)&bot_vars->tgt) < 1.5f) {
                            bot_vars->tgt.x = fast_cos(bot->rotation.z) * 1.5f;
                            bot_vars->tgt.y = fast_sin(bot->rotation.z) * 1.5f;
                            bot_vars->tgt.z = 0.0f;
                            vec_add_ab(&bot_vars->tgt, &bot_vars->tgt, &bot->position);
                        }
                    }
                    break;
                }
                if (((struct SquadControllerPlayer *)squad->player)->yaw_rate < 0.060000002f) {
                    break;
                }
            } while (vec_opposed_sign(&t40, &t50) == 1);
            bot_vars->valid = 1;
            bot_vars->heading = fast_atan2(bot_vars->tgt.x - bot->position.x, bot_vars->tgt.y - bot->position.y);
            if (bot_vars->init == 0) {
                bot_vars->init = 1;
                t60 = bot->position;
                t70 = bot_vars->tgt;
                if (4.0f < squad->ground_z - t60.z) {
                    t60.z = squad->ground_z + 0.5f;
                } else if (4.0f < t60.z - squad->ground_z) {
                    t70.z = t60.z + 0.5f;
                }
                *(squad->goals + i) = bot_vars->tgt;
            } else {
                *(squad->goals + i) = bot_vars->tgt;
            }
            /* The two stores above are one in retail (jump2 cross-jumps the
               identical tails after reload); written once after the if/else,
               the register choices differ (17 diff). The stagger test below
               is moved by gcse PRE to the end of the loop preheader, after
               mv + 0x310, as in retail. */
            if (bot_vars->valid == 1) {
                steer_00559A38(squad_bot_avoidance_turn(bot_vars->heading, bot, (u8 *)&bot_vars->unk_3A0, squad->player), &bot_vars->heading, &bot_vars->tgt, bot, &t40);
            }
            if ((frame_count_mp & 0x3F) == (((s32)bot >> 8) & 0x3F)) {
                squad_bot_gather_obstacles(bot, (u8 *)&bot_vars->unk_3A0, controller);
            }
            if (i == 1) {
                squad_steer_apart(controller);
            }
        }
    }
    if (squad->slots_ready == -1) {
        squad->slots_ready = 1;
    }
}
/* localdecomp:end func_L39_00559A38 */
