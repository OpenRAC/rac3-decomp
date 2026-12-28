#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/gameplay_types.h"

/*
 * NTSC-U version of `squad_controller_update`: 60 Hz floats 1/30, 0.05, 7/60 for PAL's 0.04, 0.06,
 * 0.14.
 */
/* localdecomp:start func_L39_00558FC0 */
extern f32 vec_distance_xy_us(u8 *, u8 *);
extern void vec_set_length_us(u8 *, u8 *, f32);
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
    f32 tgt_z;
    vu0_v4 base;
    vu0_v4 out[5];
    vu0_v4 offs[5];
    u8 pad130[0x14];
    f32 *distances;
} SquadControllerVars;

extern f32 squad_anchor_leash_distance_us __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B4B4, 4");
extern f32 squad_hold_radius_us __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B4B0, 4");
extern f32 squad_bot_hover_jitter_min_us __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B4B8, 4");
extern f32 squad_bot_hover_jitter_max_us __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B4BC, 4");
extern f32 squad_bot_hover_height_us __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B40C, 4");
extern f32 squad_cramped_line_spacing_us __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B4AC, 4");
extern f32 squad_formation_radius_us __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B408, 4");
__asm__(".extern D_L39_0024B420, 4");
extern f32 squad_bot_formation_angles_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B440_00558FC0, 4");
extern f32 D_L39_0024B440_00558FC0[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B460_00558FC0, 4");
extern f32 D_L39_0024B460_00558FC0[] __attribute__((section(".sdata")));
extern f32 *squad_distance_table_us __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B404, 4");
extern f32 squad_distance_table_aligned_us[];
extern s32 frame_count_mp_us;


/* Spreads a 0x109D moby around the target's aim point when k (`squad_check_cramped`) is
   set; pt0/pt50/pt60 are the caller's work vectors. Retail needs k to reach these two
   tests as a copy (the inline parameter): the first thread_jumps then does not thread
   the caller's `k == 0` jump past them and cse1 keeps the test on the k == 0 path
   (k9 a1/b5). Written in place: 406 rows; in place with a block-local copy of k for
   the two tests it matches too. LESSONS "Static inline helpers and hoisting"
   (`flux_trail_tube_add`: a helper whose parameter copy is retail's move). */
static inline void spread_00559A38(SquadControllerVars *v, struct Moby *m, SquadLeaderBotVars *mv, SquadLeaderBotVars *d8C, s32 i, s32 k, vu0_v4 *pt0, vu0_v4 *pt50, vu0_v4 *pt60) {
    extern f32 fast_atan2_us(f32, f32);
    if (k != 0) {
        vec_set_length_us((u8 *)pt0, (u8 *)pt0, (f32)i * squad_cramped_line_spacing_us + vec_distance_xy_us((u8 *)&d8C->aim, (u8 *)&v->base));
        vec_add_ab(&mv->tgt, pt0, &v->base);
        mv->tgt.z = v->tgt_z;
        *pt50 = m->position;
        *pt60 = mv->tgt;
        if (4.0f < m->position.z - v->tgt_z) {
            pt60->z = m->position.z + 0.5f;
        } else if (4.0f < v->tgt_z - m->position.z) {
            pt50->z = v->tgt_z + 0.5f;
        }
        mv->heading = fast_atan2_us(pt60->x - pt50->x, pt60->y - pt50->y);
        if (k != 1) {
            v->slots_ready = 0;
        }
    }
}

/* Turns *heading by g (`angle_add_us`) and, when g is not zero, puts the target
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
    extern f32 angle_add_us(f32, f32);
    extern f32 fast_cos_us(f32);
    extern f32 fast_sin_us(f32);
    *heading = angle_add_us(g, *heading);
    if (g != 0.0f) {
        t->x = fast_cos_us(*heading) * 3.0f;
        t->y = fast_sin_us(*heading) * 3.0f;
        t->z = 0.0f;
        vec_add_ab(t, &m->position, t);
        *tgt = *t;
    }
}

/* Per-frame update of the moby that controls the hero's squad of bots. Destroys the bots if the
   hero record is gone, anchors the formation while the hero stands still, keeps the leader chosen
   and gives every bot a goal point and heading: class 0x109D and 0x109F are placed differently,
   and a squad that is hemmed in lines up behind the leader. */
void squad_controller_update_us(struct Moby *obj) {
    extern void squad_tick_timed_flag_us(u8 *);
    extern void net_msg_send_destroy_us(s32);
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
    extern f32 rand_range_mp_us(f32, f32);
    extern f32 fast_atan2_us(f32, f32);
    extern f32 angle_add_us(f32, f32);
    extern f32 fast_cos_us(f32);
    extern f32 fast_sin_us(f32);
    SquadControllerVars *v = obj->pvar;
    vu0_v4 t0;
    vu0_v4 t10;
    vu0_v4 t20;
    vu0_v4 t30;
    vu0_v4 t40;
    vu0_v4 t50;
    vu0_v4 t60;
    vu0_v4 t70;
    struct Moby *m1;
    struct Moby *m2;
    SquadRangerBotVars *d88;
    SquadLeaderBotVars *d8C;
    struct Moby *target;
    struct Moby *m;
    SquadLeaderBotVars *mv;
    s32 k;
    s32 i;
    s32 j;

    squad_tick_timed_flag_us(obj);
    if (v->player == 0 || ((struct SquadControllerPlayer *)v->player)->unk_2558 == 0) {
        for (j = 0; j < v->count; j++) {
            u8 *e = *(u8 **)&v->mobys[j]->guber;
            if (e[0x31] == 1) {
                net_msg_send_destroy_us(*(s32 *)e);
            }
        }
        v->count = 0;
        return;
    }
    if (((struct SquadControllerPlayer *)v->player)->yaw_rate < 0.033333335f || v->state == 1) {
        if (v->state == 0) {
            v->base = (((struct Moby *)((SquadControllerVarsPlayer *)v->player)->unk_2524))->position;
            v->state = 1;
        }
        if (squad_anchor_leash_distance_us < vec_distance_xy_us((u8 *)&v->base, (u8 *)&(((struct Moby *)((SquadControllerVarsPlayer *)v->player)->unk_2524))->position)) {
            v->state = 0;
        }
    } else {
        v->state = 0;
        squad_follow_moving_hero(obj);
    }
    squad_update_ground_height(obj);
    if (v->count > 0) {
        v->player[0x1A11] = 1;
    } else {
        v->player[0x1A11] = 0;
    }
    squad_jitter_offsets(obj);
    m1 = squad_find_leader(obj, 0x109F);
    m2 = squad_find_leader(obj, 0x109D);
    if (m1 == 0 && m2 == 0) {
        return;
    }
    d88 = 0;
    d8C = 0;
    if (m2 != 0) {
        d8C = m2->pvar;
    }
    if (m1 != 0) {
        d88 = m1->pvar;
    }
    target = m1;
    v->slots_ready = -1;
    if (m2 != 0) {
        target = m2;
    }
    if (m1 != 0) {
        squad_place_ranger_home(m1, obj);
    }
    if (m2 != 0) {
        squad_place_leader_aim(m2, obj, 0);
    }
    if (v->distances == 0) {
        v->distances = squad_distance_table_aligned_us;
    }
    squad_distance_table_us = v->distances;
    if (squad_check_hero_climbed(obj) != 0) {
        for (i = 0; i < v->count; i++) {
            m = v->mobys[i];
            if (m->oclass == 0x109F) {
                ((SquadRangerBotVars *)m->pvar)->flag = 1;
            }
        }
    }
    if (v->state == 1) {
        for (i = 0; i < v->count; i++) {
            if (v->mobys[i]->oclass != 0x109D) {
                break;
            }
            if (squad_hold_radius_us < vec_distance_xy_us((u8 *)&v->mobys[i]->position, ((struct SquadControllerPlayer *)v->player)->unk_2558 + 0x180)) {
                break;
            }
        }
        if (i == v->count) {
            for (i = 0; i < v->count; i++) {
                SquadLeaderBotVars *e;
                if (v->mobys[i]->oclass != 0x109D) {
                    break;
                }
                e = v->mobys[i]->pvar;
                e->state = 1;
                e->tgt = v->mobys[i]->position;
                e->valid = 0;
            }
            v->slots_ready = 0;
            return;
        }
    }
    k = squad_check_cramped(obj);
    for (i = 0; i < v->count; i++) {
        m = v->mobys[i];
        if (m->oclass == 0x109D) {
            mv = m->pvar;
            mv->state = v->state;
            if (m == target) {
                d8C->tgt = d8C->aim;
                d8C->valid = 1;
                vec_add_ab(&d8C->tgt, &d8C->tgt, &v->offs[i]);
                t20 = m2->position;
                t30 = d8C->tgt;
                if (4.0f < m2->position.z - v->tgt_z) {
                    t30.z = m2->position.z + 0.5f;
                } else if (4.0f < v->tgt_z - m2->position.z) {
                    t20.z = v->tgt_z + 0.5f;
                }
                d8C->heading = fast_atan2_us(t30.x - t20.x, t30.y - t20.y);
                if (v->player == 0 || ((struct SquadControllerPlayer *)v->player)->unk_2D8 == 0) {
                    mv->tgt.z = v->tgt_z + squad_bot_hover_height_us + rand_range_mp_us(squad_bot_hover_jitter_min_us, squad_bot_hover_jitter_max_us);
                } else {
                    mv->tgt.z = v->tgt_z;
                    t40 = ((struct SquadControllerPlayer *)v->player)->wall_contact_normal;
                    vec_set_length_us((u8 *)&t40, (u8 *)&t40, -(squad_bot_hover_height_us + rand_range_mp_us(squad_bot_hover_jitter_min_us, squad_bot_hover_jitter_max_us)));
                    vec_add_ab(&mv->tgt, &mv->tgt, &t40);
                }
                if (mv->valid == 0) {
                    mv->tgt = m->position;
                }
                if (d8C == 0) {
                    break;
                }
                if (d8C->valid == 1) {
                    /* FAKEMATCH: dead branch: steer's `g != 0.0f` arm is never taken with 0.0f; its folded compare keeps the 0.0 copy alive so loop.c hoists it into $f26 as retail */
                    steer_00559A38(0.0f, &d8C->heading, &d8C->tgt, m, &t40);
                    *(v->out + i) = mv->tgt;
                } else {
                    v->slots_ready = 0;
                }
                /* Dead store, deleted by flow after gcse: it keeps a join block
                   between this if/else and the continue, where gcse PRE inserts
                   i + 1 as in retail. Without it PRE puts i + 1 at the end of both
                   arms and jump2 cross-jumps the else arm with the 0x109F
                   `v->x78 = 0; continue;` (587 diff). Precedent: LESSONS
                   func_L01_0033AC78 (`ok = 0;`), rac3 func_L01_0036B670. */
                mv = 0;
                continue;
            }
            if (squad_bot_near_hero(v->player, m, &t20) != 0) {
                mv->heading = fast_atan2_us(t20.x - m->position.x, t20.y - m->position.y);
                mv->valid = 1;
                continue;
            }
            {
                f32 r;
                f32 f;
                f32 ang;
                f32 tab;

                vec_sub_ab(&t0, &d8C->aim, &v->base);
                f = 1.0f;
                ang = angle_add_us(fast_atan2_us(t0.x, t0.y), squad_bot_formation_angles_us[i] * DEG_TO_RAD(1.0f));
                tab = squad_distance_table_us[i];
                do {
                    r = f * tab;
                    t10.x = fast_cos_us(ang) * r;
                    t10.y = fast_sin_us(ang) * r;
                    t10.z = 0.0f;
                    f += 0.3f;
                    vec_add_ab(&mv->tgt, &v->base, &t10);
                    mv->tgt.z = v->tgt_z;
                    vec_sub_ab(&t60, &mv->tgt, &m->position);
                    t50 = t60;
                    t30 = t60;
                    vec_sub_ab(&t60, &(((struct Moby *)((SquadControllerVarsPlayer *)v->player)->unk_2524))->position, &v->base);
                    t40 = t60;
                    t50 = t60;
                    t40.z = 0.0f;
                    if (1.0f <= f) {
                        if (vec_opposed_sign(&t30, &t40) == 1) {
                            if (vec_distance_xy_us((u8 *)&m->position, (u8 *)&mv->tgt) < 0.0f) {
                                mv->tgt.x = fast_cos_us(m->rotation.z) * 1.5f;
                                mv->tgt.y = fast_sin_us(m->rotation.z) * 1.5f;
                                mv->tgt.z = 0.0f;
                                vec_add_ab(&mv->tgt, &mv->tgt, &m->position);
                            }
                        }
                        break;
                    }
                    if (((struct SquadControllerPlayer *)v->player)->yaw_rate < 0.050000004f) {
                        break;
                    }
                } while (vec_opposed_sign(&t30, &t40) == 1);
                mv->valid = 1;
                vec_add_ab(&mv->tgt, &mv->tgt, &v->offs[i]);
                t50 = m->position;
                t60 = mv->tgt;
                if (4.0f < m->position.z - v->tgt_z) {
                    t60.z = m->position.z + 0.5f;
                } else if (4.0f < v->tgt_z - m->position.z) {
                    t50.z = v->tgt_z + 0.5f;
                }
                if (k == 0) {
                    mv->heading = fast_atan2_us(t60.x - t50.x, t60.y - t50.y);
                }
                /* FAKEMATCH: second name: the helper's parameter copy of k, so cse1 keeps the two k tests as retail */
                spread_00559A38(v, m, mv, d8C, i, k, &t0, &t50, &t60);
                if (v->player == 0 || ((struct SquadControllerPlayer *)v->player)->unk_2D8 == 0) {
                    mv->tgt.z = v->tgt_z + squad_bot_hover_height_us + rand_range_mp_us(squad_bot_hover_jitter_min_us, squad_bot_hover_jitter_max_us);
                } else {
                    mv->tgt.z = v->tgt_z;
                    t70 = ((struct SquadControllerPlayer *)v->player)->wall_contact_normal;
                    vec_set_length_us((u8 *)&t70, (u8 *)&t70, -(squad_bot_hover_height_us + rand_range_mp_us(squad_bot_hover_jitter_min_us, squad_bot_hover_jitter_max_us)));
                    vec_add_ab(&mv->tgt, &mv->tgt, &t70);
                }
                if (mv->valid == 0) {
                    mv->tgt = m->position;
                }
                if (mv->valid == 1) {
                    /* FAKEMATCH: dead branch: steer's `g != 0.0f` arm is never taken with 0.0f; its folded compare keeps the 0.0 copy alive so loop.c hoists it into $f26 as retail */
                    steer_00559A38(0.0f, &mv->heading, &mv->tgt, m, &t40);
                    *(v->out + i) = mv->tgt;
                } else {
                    v->slots_ready = 0;
                }
            }
        } else if (m->oclass == 0x109F) {
            f32 t;
            f32 ang;
            f32 f;
            f32 r;
            SquadRangerBotVars *mv;

            mv = m->pvar;
            mv->state = v->state;
            if (v->state == 1) {
                if (vec_distance_xy_us((u8 *)&m->position, ((struct SquadControllerPlayer *)v->player)->unk_2558 + 0x180) < 5.0f) {
                    mv->tgt = m->position;
                    mv->valid = 0;
                    v->slots_ready = 0;
                    continue;
                }
            }
            vec_sub_ab(&t20, &d88->home, &v->base);
            ang = fast_atan2_us(t20.x, t20.y);
            t = ((struct SquadControllerPlayer *)v->player)->yaw_rate;
            if (v->state == 1 || t < 0.050000004f) {
                t = 0.0f;
            }
            t = t / 0.116666675f;
            if (1.0f < t) {
                t = 1.0f;
            } else if (t < 0.0f) {
                t = 0.0f;
            }
            t = (D_L39_0024B440_00558FC0[i] - D_L39_0024B460_00558FC0[i]) + t * D_L39_0024B460_00558FC0[i];
            ang = angle_add_us(ang, t * DEG_TO_RAD(1.0f));
            vec_distance_xy_us((u8 *)&m->position, (u8 *)&v->base);
            /* f is set after the call: with the call right before the loop
               label, flow adds a (use (const_int 0)) after it and sched1 orders
               the preheader differently (2 diff). */
            f = 1.0f;
            do {
                r = f * squad_formation_radius_us;
                t30.x = fast_cos_us(ang) * r;
                t30.y = fast_sin_us(ang) * r;
                t30.z = 0.0f;
                f += 0.3f;
                vec_add_ab(&mv->tgt, &v->base, &t30);
                mv->tgt.z = v->tgt_z;
                vec_sub_ab(&t70, &mv->tgt, &m->position);
                t60 = t70;
                t40 = t70;
                vec_sub_ab(&t70, &(((struct Moby *)((SquadControllerVarsPlayer *)v->player)->unk_2524))->position, &v->base);
                t50 = t70;
                t60 = t70;
                t50.z = 0.0f;
                if (1.0f <= f) {
                    if (vec_opposed_sign(&t40, &t50) == 1) {
                        if (vec_distance_xy_us((u8 *)&m->position, (u8 *)&mv->tgt) < 1.5f) {
                            mv->tgt.x = fast_cos_us(m->rotation.z) * 1.5f;
                            mv->tgt.y = fast_sin_us(m->rotation.z) * 1.5f;
                            mv->tgt.z = 0.0f;
                            vec_add_ab(&mv->tgt, &mv->tgt, &m->position);
                        }
                    }
                    break;
                }
                if (((struct SquadControllerPlayer *)v->player)->yaw_rate < 0.050000004f) {
                    break;
                }
            } while (vec_opposed_sign(&t40, &t50) == 1);
            mv->valid = 1;
            mv->heading = fast_atan2_us(mv->tgt.x - m->position.x, mv->tgt.y - m->position.y);
            if (mv->init == 0) {
                mv->init = 1;
                t60 = m->position;
                t70 = mv->tgt;
                if (4.0f < v->tgt_z - t60.z) {
                    t60.z = v->tgt_z + 0.5f;
                } else if (4.0f < t60.z - v->tgt_z) {
                    t70.z = t60.z + 0.5f;
                }
                *(v->out + i) = mv->tgt;
            } else {
                *(v->out + i) = mv->tgt;
            }
            /* The two stores above are one in retail (jump2 cross-jumps the
               identical tails after reload); written once after the if/else,
               the register choices differ (17 diff). The stagger test below
               is moved by gcse PRE to the end of the loop preheader, after
               mv + 0x310, as in retail. */
            if (mv->valid == 1) {
                steer_00559A38(squad_bot_avoidance_turn(mv->heading, m, (u8 *)&mv->unk_3A0, v->player), &mv->heading, &mv->tgt, m, &t40);
            }
            if ((frame_count_mp_us & 0x3F) == (((s32)m >> 8) & 0x3F)) {
                squad_bot_gather_obstacles(m, (u8 *)&mv->unk_3A0, obj);
            }
            if (i == 1) {
                squad_steer_apart(obj);
            }
        }
    }
    if (v->slots_ready == -1) {
        v->slots_ready = 1;
    }
}
/* localdecomp:end func_L39_00558FC0 */
