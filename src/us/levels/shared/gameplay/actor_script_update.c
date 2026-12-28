#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "pvars/shared_effects.h"
#include "structs/shared_effects_records.h"
#include "structs/gameplay_types.h"
#include "structs/stream.h"

/*
 * NTSC-U version of `actor_script_update`: the 60 Hz frame counts (10 for 8, 3 for 2, 0x14 for
 * 0x11, the 0x14/0xA waits passed as is without the 50 Hz rescale (n * 5 + 2) / 6,
 * `order_turn_to_face_us` limit 10 for 8).
 */

typedef void (*Fn_335C70)(u8 *);

/* localdecomp:start func_L01_003320A0 */
#include "vu0.h"

typedef s32 (*VtPred_003326A8)(u8 *);
typedef void (*VtCall_003326A8)(u8 *, s32, s32);
extern u8 *moby_array_base_veldin_us;
extern s32 game_mode_current_us;
extern s32 level_current_us;
extern StreamState sound_stream_state_us;


/* Update of a controller moby that drives another moby (the actor) through scripted behaviors,
   one per state, using the actor class's callback table. It switches to a queued behavior when
   told to, checks the handler's triggers, plays queued voice lines and keeps itself at the
   actor's position. */
void actor_script_update_us(struct Moby *m)
{
    extern ActorClassTable *class_vtable_get(s32, s32, s32);
    extern s32 actor_script_setup(u8 *);
    extern void controller_apply_pending_order(u8 *);
    extern s32 moby_state_entered(void *);
    extern s32 timer_tick_us(u8 *);
    extern void moby_set_state(u8 *, s32, s32);
    extern void moby_set_phase(u8 *, u8);
    extern s32 order_start_move(u8 *, u8 *, u8 *, u8 *, u8 *, u8 *);
    extern s32 order_update_move_us(u8 *, u8 *, u8 *, u8 *, u8 *, u8 *, u8 *);
    extern s32 controller_update_target(u8 *, u8 *, u8 *, u8 *, u8 *, u8 *, u8 *);
    extern s32 order_start_chase_target(u8 *, u8 *, u8 *, u8 *, u8 *, u8 *);
    extern s32 order_update_chase_us(u8 *, u8 *, u8 *, u8 *, u8 *, u8 *, u8 *);
    extern s32 order_start_patrol(u8 *, u8 *, u8 *, u8 *, u8 *, u8 *);
    extern s32 order_pick_wander_point(u8 *, u8 *, u8 *, u8 *, u8 *, u8 *);
    extern s32 order_update_wander_us(u8 *, u8 *, u8 *, u8 *, u8 *, u8 *, u8 *);
    extern s32 order_update_patrol_us(u8 *, u8 *, u8 *, u8 *, u8 *, u8 *, u8 *);
    extern s32 order_update_action_cycle_us(u8 *, u8 *, u8 *, u8 *, u8 *, u8 *);
    extern s32 order_start_chase_moby(u8 *, u8 *, u8 *, u8 *, u8 *, u8 *);
    extern s32 order_turn_to_face_us(u8 *, u8 *, u8 *, u8 *, s32);
    extern s32 controller_queue_line(u8 *, s32);
    extern s32 controller_line_done(u8 *);
    extern s32 controller_check_conditions(u8 *, u8 *, u8 *, u8 *, u8 *, u8 *, u8 *);
    extern void script_node_run_met_link(void *, u8 *, s32);
    extern void script_node_run_unmet_link(void *, u8 *, s32);
    extern s32 rand_below_us(s32);
    extern s32 rand_int_us(s32, s32);
    extern s32 moby_phase_entered(u8 *);
    extern void enemy_roster_add(void *, s32);
    extern s32 walker_step_in_place(void *);
    extern void walker_step(u8 *, void *, f32);
    extern void stream_voice_request_us(s32, u8 *);
    extern s32 stream_voice_play_preloaded_us(void);
    extern f32 vec_distance_xy_us(void *, void *);
    extern f32 fast_cos_us(f32);
    extern f32 fast_sin_us(f32);
    extern f32 fast_atan2_us(f32, f32);
    extern f32 angle_between_us(f32, f32);
    extern void vec_scale_us(void *, void *, f32);
    struct ActorScriptClassTable *vt;
    u8 *p, *work, *cfg;
    /* FAKEMATCH: tgt pinned to $s2 and fp to $s7; with the NTSC-U constants plain C swaps them with the -1 constant ($s3) and $fp */
    register u8 *tgt __asm__("$18");
    register u8 *fp __asm__("$23");
    s32 st, go, s18, s21, s23;
    f32 d, ang;
    vu0_v4 sp0, sp1;

    if (actor_script_setup(m) != 0) return;
    p = m->pvar;
    vt = (u8 *)class_vtable_get(((struct OrderVars *)p)->class_id, 4, 0x9C);
    /* FAKEMATCH: idx block-pinned to $a1, the table base to $v1 and the offset to $v0, so the pinned tgt is not used as their temp */
    {
        register s32 idx __asm__("$5") = ((struct OrderVars *)p)->actor_index;
        if (idx != -1) tgt = ({ register u8 *b __asm__("$3") = moby_array_base_veldin_us; register s32 o __asm__("$2") = idx << 8; b + o; });
        else tgt = 0;
    }
    work = 0;
    if (tgt != 0) work = ((ActorClassTable *)vt)->fn(tgt);

    if ((s8)p[0x5C] != -1) {
        if (((ActorScriptUpdateVars *)m->parent->pvar)->unk_98 != 0) controller_apply_pending_order(m);
    }
    if ((s8)p[0x5C] == -1) {
        fp = m->parent;
    } else {
        /* FAKEMATCH: idx2 pinned to $v0 and the table base to $v1, so the pinned fp is not used as their temp */
        register s32 idx2 __asm__("$2") = ((struct OrderVars *)p)->handler_index;
        if (idx2 != -1) fp = ({ register u8 *b __asm__("$3") = moby_array_base_veldin_us; b + (idx2 << 8); });
        else fp = 0;
    }
    cfg = 0;
    if (fp != 0) cfg = ((struct LaserRecord *)fp)->settings;
    if (tgt != 0) {
        if (vt->unk_70 != 0 && ((VtPred_003326A8)((struct ActorScriptClassTable *)vt)->unk_70)(tgt) != 0) return;
    }
    if (game_mode_current_us == 2) return;
    if (game_mode_current_us == 6 && level_current_us == 9 && ((struct Moby *)tgt)->oclass == 0x1AE6 &&
        (u16)(m->uid - 0x3D9) < 2) return;
    go = 1;
    switch (m->state) {
    case 2:
        go = 0;
        if ((s8)p[0x5C] == -1) goto tail;
        controller_apply_pending_order(m);
        goto tail;
    case 4:
        if (moby_state_entered(m) != 0) ((struct OrderVars *)p)->timer_6C = ((struct OrderOrders *)cfg)->timer_6C;
        go = 0;
        if (timer_tick_us(p + 0x6C) != 0) moby_set_state(m, 0, -1);
        goto tail;
    case 5:
    case 6:
        if (vt->unk_6C != 0 && ((VtPred_003326A8)((struct ActorScriptClassTable *)vt)->unk_6C)(tgt) != 0 && p[0x5D] == 0) goto tail;
        if (moby_state_entered(m) != 0) order_start_move(m, p, tgt, work, fp, cfg);
        if (m->class_byte == 0) order_update_move_us(m, p, tgt, work, fp, cfg, vt);
    chk5c:
        if ((s8)p[0x5C] == -1) goto tail;
    timer:
        if (timer_tick_us(p + 0x7C) == 0) goto tail;
        goto a88;
    case 7:
        if (vt->unk_6C != 0 && ((VtPred_003326A8)((struct ActorScriptClassTable *)vt)->unk_6C)(tgt) != 0 && p[0x5D] == 0) goto tail;
        s21 = 0;
        if (moby_state_entered(m) != 0) {
            m->class_byte = 0;
            s21 = 1;
        }
        s18 = controller_update_target(m, p, tgt, work, fp, cfg, vt);
        if ((s32)((struct OrderActorData *)work)->target != ((struct OrderActorData *)work)->tobj) moby_set_phase(m, 0);
        {
            u8 *tobj = (u8 *)((struct OrderActorData *)work)->tobj;
            if (tobj == 0 || tobj[0x20] == 0xFE || tobj[0x20] == 0xFD) s18 = 0;
        }
        if (s18 == 1) {
            if (m->class_byte == 0) {
                order_start_chase_target(m, p, tgt, work, fp, cfg);
                moby_set_phase(m, 1);
            } else if (m->class_byte == 1) {
                order_update_chase_us(m, p, tgt, work, fp, cfg, vt);
                if (vec_distance_xy_us(tgt + 0x10, work + 0x400) < 5.0f) moby_set_phase(m, 2);
            } else if (m->class_byte == 2) {
                if (vt->unk_40 != 0) {
                    ((VtCall_003326A8)((struct ActorScriptClassTable *)vt)->unk_40)(tgt, 1, 10);
                    if (7.0f < vec_distance_xy_us(tgt + 0x10, work + 0x400)) moby_set_phase(m, 1);
                }
            }
        } else if (s18 == 2 && m->class_byte == 1) {
            order_update_chase_us(m, p, tgt, work, fp, cfg, vt);
            if (7.0f < vec_distance_xy_us(tgt + 0x10, work + 0x400)) moby_set_phase(m, 0);
        } else {
            if (s21 == 0 && p[0x5D] == 0) {
                m->class_byte = 0;
            } else {
                if (vt->unk_08 != 0 && rand_below_us(0xF) != 0) {
                    ((VtCall_003326A8)((struct ActorScriptClassTable *)vt)->unk_08)(tgt, 1, 10);
                } else if (vt->unk_0C != 0) {
                    ((VtCall_003326A8)((struct ActorScriptClassTable *)vt)->unk_0C)(tgt, 1, 10);
                }
                m->class_byte = 0;
            }
        }
        if ((s8)p[0x5C] == -1) goto tail;
        if (s18 != 1) { if (timer_tick_us(p + 0x7C) != 0) { controller_apply_pending_order(m); go = 0; } goto tail; }
        if (p[0x5D] == 0) goto tail;
        { if (timer_tick_us(p + 0x7C) != 0) { controller_apply_pending_order(m); go = 0; } goto tail; }
    case 8:
        if (vt->unk_6C != 0 && ((VtPred_003326A8)((struct ActorScriptClassTable *)vt)->unk_6C)(tgt) != 0 && p[0x5D] == 0) goto tail;
        if (moby_state_entered(m) != 0) {
            if (cfg[0x13] == 5) order_pick_wander_point(m, p, tgt, work, fp, cfg);
            else order_start_patrol(m, p, tgt, work, fp, cfg);
            ((struct OrderVars *)p)->timer_60 = rand_int_us(0x3C, 0xB4);
        }
        if (m->class_byte == 0) {
            if (cfg[0x13] == 5) order_update_wander_us(m, p, tgt, work, fp, cfg, vt);
            else order_update_patrol_us(m, p, tgt, work, fp, cfg, vt);
            { if ((s8)p[0x5C] != -1) { if (timer_tick_us(p + 0x7C) != 0) { controller_apply_pending_order(m); go = 0; } } goto tail; }
        }
        if (m->class_byte == 1) {
            if (vt->unk_08 != 0) ((VtCall_003326A8)((struct ActorScriptClassTable *)vt)->unk_08)(tgt, 0, 0x14);
            walker_step_in_place(tgt);
            if (timer_tick_us(p + 0x60) == 0) { if ((s8)p[0x5C] != -1) { if (timer_tick_us(p + 0x7C) != 0) { controller_apply_pending_order(m); go = 0; } } goto tail; }
            if (p[0x5E] != 0) {
                moby_set_state(m, 8, -1);
                { if ((s8)p[0x5C] != -1) { if (timer_tick_us(p + 0x7C) != 0) { controller_apply_pending_order(m); go = 0; } } goto tail; }
            }
            m->class_byte = 0;
            ((struct OrderVars *)p)->timer_60 = rand_int_us(0x3C, 0xB4);
        }
        { if ((s8)p[0x5C] != -1) { if (timer_tick_us(p + 0x7C) != 0) { controller_apply_pending_order(m); go = 0; } } goto tail; }
    case 9:
        if (vt->unk_6C != 0 && ((VtPred_003326A8)((struct ActorScriptClassTable *)vt)->unk_6C)(tgt) != 0 && p[0x5D] == 0) goto tail;
        if (moby_state_entered(m) != 0 || p[0x5D] != 0) {
            if (vt->unk_08 != 0 && rand_below_us(0xF) != 0) {
                ((VtCall_003326A8)((struct ActorScriptClassTable *)vt)->unk_08)(tgt, 1, 10);
            } else if (vt->unk_0C != 0) {
                ((VtCall_003326A8)((struct ActorScriptClassTable *)vt)->unk_0C)(tgt, 1, 10);
            }
        }
        walker_step_in_place(tgt);
        { if ((s8)p[0x5C] != -1) { if (timer_tick_us(p + 0x7C) != 0) { controller_apply_pending_order(m); go = 0; } } goto tail; }
    case 10:
        if (vt->unk_6C != 0 && ((VtPred_003326A8)((struct ActorScriptClassTable *)vt)->unk_6C)(tgt) != 0 && p[0x5D] == 0) goto tail;
        s21 = 1;
        s18 = moby_state_entered(m) != 0 ? s21 : 0;
        s23 = controller_update_target(m, p, tgt, work, fp, cfg, vt);
        if (vt->unk_40 != 0 && s23 == s21) {
            ((VtCall_003326A8)((struct ActorScriptClassTable *)vt)->unk_40)(tgt, 1, 10);
        } else if (p[0x5D] != 0 || s18 != 0) {
            if (vt->unk_08 != 0 && rand_below_us(0xF) != 0) {
                ((VtCall_003326A8)((struct ActorScriptClassTable *)vt)->unk_08)(tgt, 1, 10);
            } else if (vt->unk_0C != 0) {
                ((VtCall_003326A8)((struct ActorScriptClassTable *)vt)->unk_0C)(tgt, 1, 10);
            }
        }
        if ((s8)p[0x5C] == -1) goto tail;
        if (s23 != 1) { if (timer_tick_us(p + 0x7C) != 0) { controller_apply_pending_order(m); go = 0; } goto tail; }
        if (p[0x5D] == 0) goto tail;
        { if (timer_tick_us(p + 0x7C) != 0) { controller_apply_pending_order(m); go = 0; } goto tail; }
    case 11:
        if (vt->unk_6C != 0 && ((VtPred_003326A8)((struct ActorScriptClassTable *)vt)->unk_6C)(tgt) != 0 && p[0x5D] == 0) goto tail;
        s21 = 0;
        if (moby_state_entered(m) != 0) {
            m->class_byte = 0;
            s21 = 1;
        }
        s18 = controller_update_target(m, p, tgt, work, fp, cfg, vt);
        if (s18 == 1) {
            order_update_action_cycle_us(m, p, tgt, work, cfg, vt);
        } else if (p[0x5D] != 0 || s21 != 0) {
            if (vt->unk_08 != 0 && rand_below_us(0xF) != 0) {
                ((VtCall_003326A8)((struct ActorScriptClassTable *)vt)->unk_08)(tgt, 1, 10);
            } else if (vt->unk_0C != 0) {
                ((VtCall_003326A8)((struct ActorScriptClassTable *)vt)->unk_0C)(tgt, 1, 10);
            }
        }
        if ((s8)p[0x5C] == -1) goto tail;
        if (s18 != 1) { if (timer_tick_us(p + 0x7C) != 0) { controller_apply_pending_order(m); go = 0; } goto tail; }
        if (p[0x5D] == 0) goto tail;
        { if (timer_tick_us(p + 0x7C) != 0) { controller_apply_pending_order(m); go = 0; } goto tail; }
    case 12:
        if (vt->unk_6C != 0 && ((VtPred_003326A8)((struct ActorScriptClassTable *)vt)->unk_6C)(tgt) != 0 && p[0x5D] == 0) goto tail;
        if (moby_state_entered(m) != 0) {
            moby_set_phase(m, 0);
            order_start_chase_moby(m, p, tgt, work, fp, cfg);
        }
        s18 = m->class_byte;
        if (s18 == 0) {
            if (moby_phase_entered(m) != 0 || p[0x5D] != 0) {
                if (vt->unk_08 != 0 && rand_below_us(0xF) != 0) {
                    ((VtCall_003326A8)((struct ActorScriptClassTable *)vt)->unk_08)(tgt, 1, 10);
                } else if (vt->unk_0C != 0) {
                    ((VtCall_003326A8)((struct ActorScriptClassTable *)vt)->unk_0C)(tgt, 1, 10);
                }
            }
            order_start_chase_moby(m, p, tgt, work, fp, cfg);
            d = vec_distance_xy_us(tgt + 0x10, work + 0x400);
            if (7.0f < d) {
                moby_set_phase(m, 2);
            } else {
                ang = fast_atan2_us(((struct OrderActorData *)work)->unk_4A0.x - ((struct Moby *)tgt)->position.x,
                                    ((struct OrderActorData *)work)->unk_4A0.y - ((struct Moby *)tgt)->position.y);
                ang = angle_between_us(((struct Moby *)tgt)->rotation.z, ang);
                if (DEG_TO_RAD(75.0f) < ang) moby_set_phase(m, 1);
            }
        } else if (s18 == 1) {
            if (order_turn_to_face_us(tgt, work, cfg, vt, 10) == 0) moby_set_phase(m, 0);
        } else if (s18 == 2) {
            s21 = order_update_chase_us(m, p, tgt, work, fp, cfg, vt);
            if (vec_distance_xy_us(tgt + 0x10, work + 0x400) < 5.0f) moby_set_phase(m, 0);
            if (s21 == 1) moby_set_phase(m, 3);
            else if (s21 == 2) moby_set_phase(m, 4);
        } else if (s18 == 3) {
            if (vt->unk_44 != 0) ((VtCall_003326A8)((struct ActorScriptClassTable *)vt)->unk_44)(tgt, 1, 10);
            if (moby_phase_entered(m) == 0 && p[0x5D] != 0) moby_set_phase(m, 0);
        } else if (s18 == 4) {
            if (moby_phase_entered(m) != 0 || p[0x5D] != 0) {
                if (vt->unk_08 != 0 && rand_below_us(0xF) != 0) {
                    ((VtCall_003326A8)((struct ActorScriptClassTable *)vt)->unk_08)(tgt, 1, 10);
                } else if (vt->unk_0C != 0) {
                    ((VtCall_003326A8)((struct ActorScriptClassTable *)vt)->unk_0C)(tgt, 1, 10);
                }
            }
            if (order_update_chase_us(m, p, tgt, work, fp, cfg, vt) != 2) moby_set_phase(m, 0);
        }
        if ((s8)p[0x5C] == -1) goto tail;
        if (p[0x5D] == 0) goto tail;
        { if (timer_tick_us(p + 0x7C) != 0) { controller_apply_pending_order(m); go = 0; } goto tail; }
    case 15:
        if (vt->unk_6C != 0 && ((VtPred_003326A8)((struct ActorScriptClassTable *)vt)->unk_6C)(tgt) != 0 && p[0x5D] == 0) goto tail;
        s21 = 0;
        s18 = 0x14;
        if (moby_state_entered(m) != 0) {
            m->class_byte = 0;
            s18 = 0xA;
        }
        if (m->class_byte == 0) {
            if (order_turn_to_face_us(tgt, work, cfg, vt, s18) == 0) {
                controller_queue_line(m, ((struct OrderOrders *)cfg)->line);
                m->class_byte = 1;
            }
        } else if (m->class_byte == 1) {
            if (vt->unk_14 != 0) ((VtCall_003326A8)((struct ActorScriptClassTable *)vt)->unk_14)(tgt, 0, s18);
            walker_step_in_place(tgt);
            if (controller_line_done(m) != 0 || p[0x5D] != 0) {
                s21 = 1;
                m->class_byte = 2;
                p[0x5D] = s21;
            }
        } else {
            s21 = 1;
        }
        if ((s8)p[0x5C] == -1) goto tail;
        if (s21 == 0) goto tail;
        { if (timer_tick_us(p + 0x7C) != 0) { controller_apply_pending_order(m); go = 0; } goto tail; }
    case 16:
        if (vt->unk_6C != 0 && ((VtPred_003326A8)((struct ActorScriptClassTable *)vt)->unk_6C)(tgt) != 0 && p[0x5D] == 0) goto tail;
        s21 = 0;
        s18 = 0x14;
        if (moby_state_entered(m) != 0) {
            m->class_byte = 0;
            s18 = 0xA;
        }
        if (m->class_byte == 0) {
            u8 *cfg2 = m->parent->pvar;
            if (order_turn_to_face_us(tgt, work, cfg2[0x8F] == 0 ? cfg : cfg2, vt, s18) == 0) m->class_byte = 1;
        } else if (m->class_byte == 1) {
            if (vt->unk_10 != 0) ((VtCall_003326A8)((struct ActorScriptClassTable *)vt)->unk_10)(tgt, 1, s18);
            walker_step_in_place(tgt);
            if (p[0x5D] != 0) {
                s21 = 1;
                m->class_byte = 2;
            }
        } else {
            s21 = 1;
        }
        if ((s8)p[0x5C] == -1) goto tail;
        if (s21 == 0) goto tail;
        { if (timer_tick_us(p + 0x7C) != 0) { controller_apply_pending_order(m); go = 0; } goto tail; }
    case 17:
        if (vt->unk_6C != 0 && ((VtPred_003326A8)((struct ActorScriptClassTable *)vt)->unk_6C)(tgt) != 0 && p[0x5D] == 0) goto tail;
        s21 = 0;
        go = 0;
        if (moby_state_entered(m) != 0) {
            ((struct OrderVars *)p)->timer_6C = 0;
            m->class_byte = 0;
        } else if (p[0x78] == 0) {
            m->class_byte = 2;
        }
        st = m->class_byte;
        if (st == 0) {
            if (vt->unk_08 != 0) ((VtCall_003326A8)((struct ActorScriptClassTable *)vt)->unk_08)(tgt, 0, 3);
            if (((struct OrderVars *)p)->timer_6C != 0) {
                if (timer_tick_us(p + 0x6C) != 0) m->class_byte = 1;
            }
            ((struct Moby *)tgt)->position = m->position;
            go = 1;
        } else {
        s18 = 1;
        if (st == s18) {
            do { ((struct OrderActorData *)work)->unk_1C8 |= 1; } while (0);
            if (vt->unk_24 != 0) ((VtCall_003326A8)((struct ActorScriptClassTable *)vt)->unk_24)(tgt, 0, 10);
            sp1.x = fast_cos_us(((struct OrderActorData *)work)->yaw);
            sp1.y = fast_sin_us(((struct OrderActorData *)work)->yaw);
            sp1.z = 0.0f;
            vec_scale_us(&sp0, &sp1, 10.0f);
            vec_add_ab(&sp0, &sp0, tgt + 0x10);
            walker_step(tgt, &sp0, ((struct OrderActorData *)work)->yaw);
            d = sp1.x * ((struct Moby *)tgt)->position.x + sp1.y * ((struct Moby *)tgt)->position.y;
            if (((struct OrderActorData *)work)->unk_480 < d) {
                if (15.0f < ((struct Moby *)tgt)->position.z - ((struct OrderActorData *)work)->unk_220) m->class_byte = 2;
            }
        } else if (st == 2) {
            if (vt->unk_48 != 0) ((VtCall_003326A8)((struct ActorScriptClassTable *)vt)->unk_48)(tgt, 1, 3);
            if (p[0x5D] != 0) {
                ((struct OrderVars *)p)->timer_6C = 0;
                m->class_byte = 3;
            }
        } else if (st == 3) {
            if (vt->unk_4C != 0) ((VtCall_003326A8)((struct ActorScriptClassTable *)vt)->unk_4C)(tgt, 0, 3);
            if (((struct OrderVars *)p)->timer_6C != 0 && timer_tick_us(p + 0x6C) != 0) {
                m->class_byte = 4;
            } else if (((struct Moby *)tgt)->position.z - ((struct OrderActorData *)work)->unk_220 < 24.0f) {
                ((struct OrderVars *)p)->timer_6C = rand_int_us(1, 10);
            }
        } else if (st == 4) {
            if (vt->unk_50 != 0) ((VtCall_003326A8)((struct ActorScriptClassTable *)vt)->unk_50)(tgt, 1, 3);
            if (p[0x5D] != 0) m->class_byte = 5;
        } else if (st == 5) {
            if (vt->unk_54 != 0) ((VtCall_003326A8)((struct ActorScriptClassTable *)vt)->unk_54)(tgt, 0, 3);
            if (((struct Moby *)tgt)->position.z - ((struct OrderActorData *)work)->unk_220 < 0.5f) m->class_byte = 6;
        } else if (st == 6) {
            if (vt->unk_58 != 0) ((VtCall_003326A8)((struct ActorScriptClassTable *)vt)->unk_58)(tgt, 1, 3);
            if (p[0x5D]) s21 = s18;
        }
        }
        if (s21 != 0) script_node_run_met_link(fp, m, 7);
        else script_node_run_unmet_link(fp, m, 7);
        { if ((s8)p[0x5C] != -1) { if (timer_tick_us(p + 0x7C) != 0) { controller_apply_pending_order(m); go = 0; } } goto tail; }
    case 18:
        if (vt->unk_6C != 0 && ((VtPred_003326A8)((struct ActorScriptClassTable *)vt)->unk_6C)(tgt) != 0 && p[0x5D] == 0) goto tail;
        if (moby_state_entered(m) != 0) {
            if (((struct OrderOrders *)cfg)->cuboid_index != -1 || ((struct OrderOrders *)cfg)->moby_index != ((struct OrderOrders *)cfg)->cuboid_index) m->class_byte = 0;
            else m->class_byte = 1;
        }
        if (m->class_byte == 0) {
            if (order_turn_to_face_us(tgt, work, cfg, vt, 0xA) == 0) m->class_byte = 1;
        } else if (m->class_byte == 1) {
            if (vt->unk_44 != 0) ((VtCall_003326A8)((struct ActorScriptClassTable *)vt)->unk_44)(tgt, 1, 10);
        }
        if ((s8)p[0x5C] == -1) goto tail;
        if (m->class_byte != 1) { if (timer_tick_us(p + 0x7C) != 0) { controller_apply_pending_order(m); go = 0; } goto tail; }
        if (p[0x5D] == 0) goto tail;
        { if (timer_tick_us(p + 0x7C) != 0) { controller_apply_pending_order(m); go = 0; } goto tail; }
    case 19:
        if (moby_state_entered(m) != 0) (*(VtCall_003326A8 *)&((ActorScriptUpdateClassTable *)vt)->unk_7C)(tgt, 0, 10);
        if ((s8)p[0x5C] == -1) goto tail;
        if (timer_tick_us(p + 0x7C) == 0) goto tail;
        if (p[0x5D] != 0) goto a88;
        (*(VtCall_003326A8 *)&((ActorScriptUpdateClassTable *)vt)->unk_7C)(tgt, 1, 10);
        goto tail;
    case 20:
        if (moby_state_entered(m) != 0) (*(VtCall_003326A8 *)&((ActorScriptUpdateClassTable *)vt)->unk_80)(tgt, 0, 10);
        if ((s8)p[0x5C] == -1) goto tail;
        if (timer_tick_us(p + 0x7C) == 0) goto tail;
        if (p[0x5D] != 0) goto a88;
        (*(VtCall_003326A8 *)&((ActorScriptUpdateClassTable *)vt)->unk_80)(tgt, 1, 10);
        goto tail;
    case 21:
        if (moby_state_entered(m) != 0) (*(VtCall_003326A8 *)&((ActorScriptUpdateClassTable *)vt)->unk_84)(tgt, 0, 10);
        if (((struct OrderVars *)p)->class_id == 0x1AE6) controller_update_target(m, p, tgt, work, fp, cfg, vt);
        if ((s8)p[0x5C] == -1) goto tail;
        if (timer_tick_us(p + 0x7C) == 0) goto tail;
        if (p[0x5D] != 0) goto a88;
        (*(VtCall_003326A8 *)&((ActorScriptUpdateClassTable *)vt)->unk_84)(tgt, 1, 10);
        goto tail;
    a88:
        controller_apply_pending_order(m);
        go = 0;
        goto tail;
    case 27:
        if (vt->unk_6C != 0 && ((VtPred_003326A8)((struct ActorScriptClassTable *)vt)->unk_6C)(tgt) != 0 && p[0x5D] == 0) goto tail;
        go = 0;
        if (order_turn_to_face_us(tgt, work, cfg, vt, 10) == 0) script_node_run_met_link(fp, m, 7);
        else script_node_run_unmet_link(fp, m, 7);
        if ((s8)p[0x5C] == -1) goto tail;
        if (timer_tick_us(p + 0x7C) == 0) goto tail;
        controller_apply_pending_order(m);
        goto tail;
    case 28:
        if (vt->unk_6C != 0 && ((VtPred_003326A8)((struct ActorScriptClassTable *)vt)->unk_6C)(tgt) != 0 && p[0x5D] == 0) goto tail;
        if (moby_state_entered(m) != 0) {
            if (((struct OrderOrders *)cfg)->cuboid_index != -1) m->class_byte = 0;
            else if (((struct OrderOrders *)cfg)->moby_index != ((struct OrderOrders *)cfg)->cuboid_index) m->class_byte = 0;
            else m->class_byte = 1;
        }
        if (m->class_byte == 0) {
            if (order_turn_to_face_us(tgt, work, cfg, vt, 0xA) == 0) m->class_byte = 1;
        } else if (m->class_byte == 1) {
            if (vt->unk_18 != 0) ((VtCall_003326A8)((struct ActorScriptClassTable *)vt)->unk_18)(tgt, 1, 10);
        }
        if ((s8)p[0x5C] == -1) goto tail;
        if (m->class_byte == 1 && p[0x5D] == 0) goto tail;
        if (timer_tick_us(p + 0x7C) == 0) goto tail;
        controller_apply_pending_order(m); go = 0;
        goto tail;
    }
tail:
    switch (m->behavior) {
    case 1:
        if (sound_stream_state_us.channels[1].handle == 0 && sound_stream_state_us.voice_request == -1 && sound_stream_state_us.channels[2].handle == 0) {
            stream_voice_request_us(((struct OrderVars *)p)->unk_70 + 0x7D0, m);
        }
        if (sound_stream_state_us.channels[1].state == 0 && sound_stream_state_us.channels[2].state == 3 && sound_stream_state_us.channels[2].track < 0x1B58) {
            stream_voice_play_preloaded_us();
            m->behavior = 2;
        }
        break;
    case 2:
        if (sound_stream_state_us.channels[1].handle == 0 && sound_stream_state_us.voice_request == -1 && sound_stream_state_us.channels[2].handle == 0) {
            m->behavior = 0;
        }
        break;
    }
    if (tgt != 0) {
        if (cfg != 0 && cfg[0x92] != 0) enemy_roster_add(tgt, 1);
    }
    if (go != 0) controller_check_conditions(m, p, tgt, work, fp, cfg, vt);
    if (tgt != 0) m->position = ((struct Moby *)tgt)->position;
}
/* localdecomp:end func_L01_003320A0 */
