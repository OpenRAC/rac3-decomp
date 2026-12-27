#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "pvars/shared_effects.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/shared_effects_records.h"
#include "structs/gameplay_types.h"
#include "structs/stream.h"

typedef void (*Fn_335C70)(u8 *);

/* localdecomp:start func_L01_003326A8 */
#include "vu0.h"

typedef s32 (*VtPred_003326A8)(u8 *);
typedef void (*VtCall_003326A8)(u8 *, s32, s32);
extern u8 *moby_array;
extern s32 game_mode_current;
extern s32 level_current;
extern StreamState sound_stream_state;


/* Update of a controller moby that drives another moby (the actor) through scripted behaviors,
   one per state, using the actor class's callback table. It switches to a queued behavior when
   told to, checks the handler's triggers, plays queued voice lines and keeps itself at the
   actor's position. */
void actor_script_update(struct Moby *moby)
{
    extern ActorClassTable *class_vtable_get(s32, s32, s32);
    extern s32 actor_script_setup(struct Moby *);
    extern void controller_apply_pending_order(struct Moby *);
    extern s32 moby_state_entered(void *);
    extern s32 timer_tick(u8 *);
    extern void moby_set_state(struct Moby *, s32, s32);
    extern void moby_set_phase(struct Moby *, u8);
    extern s32 order_start_move(struct Moby *, struct OrderVars *, struct Moby *, u8 *, u8 *, u8 *);
    extern s32 order_update_move(struct Moby *, struct OrderVars *, struct Moby *, u8 *, u8 *, u8 *, u8 *);
    extern s32 controller_update_target(struct Moby *, struct OrderVars *, struct Moby *, u8 *, u8 *, u8 *, u8 *);
    extern s32 order_start_chase_target(struct Moby *, struct OrderVars *, struct Moby *, u8 *, u8 *, u8 *);
    extern s32 order_update_chase(struct Moby *, struct OrderVars *, struct Moby *, u8 *, u8 *, u8 *, u8 *);
    extern s32 order_start_patrol(struct Moby *, struct OrderVars *, struct Moby *, u8 *, u8 *, u8 *);
    extern s32 order_pick_wander_point(struct Moby *, struct OrderVars *, struct Moby *, u8 *, u8 *, u8 *);
    extern s32 order_update_wander(struct Moby *, struct OrderVars *, struct Moby *, u8 *, u8 *, u8 *, u8 *);
    extern s32 order_update_patrol(struct Moby *, struct OrderVars *, struct Moby *, u8 *, u8 *, u8 *, u8 *);
    extern s32 order_update_action_cycle(struct Moby *, struct OrderVars *, struct Moby *, u8 *, u8 *, u8 *);
    extern s32 order_start_chase_moby(struct Moby *, struct OrderVars *, struct Moby *, u8 *, u8 *, u8 *);
    extern s32 order_turn_to_face(struct Moby *, u8 *, u8 *, u8 *, s32);
    extern s32 controller_queue_line(struct Moby *, s32);
    extern s32 controller_line_done(struct Moby *);
    extern s32 controller_check_conditions(struct Moby *, struct OrderVars *, struct Moby *, u8 *, u8 *, u8 *, u8 *);
    extern void script_node_run_met_link(void *, struct Moby *, s32);
    extern void script_node_run_unmet_link(void *, struct Moby *, s32);
    extern s32 rand_below(s32);
    extern s32 rand_int(s32, s32);
    extern s32 moby_phase_entered(struct Moby *);
    extern void enemy_roster_add(void *, s32);
    extern s32 walker_step_in_place(void *);
    extern void walker_step(struct Moby *, void *, f32);
    extern void stream_voice_request(s32, struct Moby *);
    extern s32 stream_voice_play_preloaded(void);
    extern f32 vec_distance_xy(void *, void *);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern f32 fast_atan2(f32, f32);
    extern f32 angle_between(f32, f32);
    extern void vec_scale(void *, void *, f32);
    struct ActorScriptClassTable *class_table;
    struct OrderVars *vars;
    struct Moby *actor;
    struct OrderActorData *actor_data;
    struct LaserRecord *handler;
    u8 *settings;
    s32 st, check_triggers, s18, s21, s23, actor_index;
    f32 distance, angle;
    vu0_v4 goal, heading;

    if (actor_script_setup(moby) != 0) return;
    vars = moby->pvar;
    class_table = (struct ActorScriptClassTable *)class_vtable_get(vars->class_id, 4, 0x9C);
    actor_index = vars->actor_index;
    if (actor_index != -1) actor = moby_array + (actor_index << 8);
    else actor = 0;
    actor_data = 0;
    if (actor != 0) actor_data = (struct OrderActorData *)((ActorClassTable *)class_table)->fn(actor);

    /* pvars +0x5C is the queued behavior (-1 for none) and +0x7C the delay before it takes over. */
    if ((s8)vars->unk_5C != -1) {
        if (((ActorScriptUpdateVars *)moby->parent->pvar)->unk_98 != 0) controller_apply_pending_order(moby);
    }
    if ((s8)vars->unk_5C == -1) {
        handler = (struct LaserRecord *)moby->parent;
    } else {
        s32 handler_index = vars->handler_index;
        if (handler_index != -1) handler = (struct LaserRecord *)(moby_array + (handler_index << 8));
        else handler = 0;
    }
    settings = 0;
    if (handler != 0) settings = handler->settings;
    if (actor != 0) {
        if (class_table->unk_70 != 0 && ((VtPred_003326A8)(class_table)->unk_70)(actor) != 0) return;
    }
    if (game_mode_current == 2) return;
    if (game_mode_current == 6 && level_current == 9 && actor->oclass == 0x1AE6 &&
        (u16)(moby->uid - 0x3D9) < 2) return;
    check_triggers = 1;
    switch (moby->state) {
    case 2:
        check_triggers = 0;
        if ((s8)vars->unk_5C == -1) goto tail;
        controller_apply_pending_order(moby);
        goto tail;
    case 4:
        if (moby_state_entered(moby) != 0) vars->timer_6C = ((struct OrderOrders *)settings)->timer_6C;
        check_triggers = 0;
        if (timer_tick(&vars->timer_6C) != 0) moby_set_state(moby, 0, -1);
        goto tail;
    case 5:
    case 6:
        if (class_table->unk_6C != 0 && ((VtPred_003326A8)(class_table)->unk_6C)(actor) != 0 && vars->unk_5D == 0) goto tail;
        if (moby_state_entered(moby) != 0) order_start_move(moby, vars, actor, (u8 *)actor_data, (u8 *)handler, settings);
        if (moby->class_byte == 0) order_update_move(moby, vars, actor, (u8 *)actor_data, (u8 *)handler, settings, (u8 *)class_table);
    chk5c:
        if ((s8)vars->unk_5C == -1) goto tail;
    timer:
        if (timer_tick(&vars->timer_7C) == 0) goto tail;
        goto a88;
    case 7:
        if (class_table->unk_6C != 0 && ((VtPred_003326A8)(class_table)->unk_6C)(actor) != 0 && vars->unk_5D == 0) goto tail;
        s21 = 0;
        if (moby_state_entered(moby) != 0) {
            moby->class_byte = 0;
            s21 = 1;
        }
        s18 = controller_update_target(moby, vars, actor, (u8 *)actor_data, (u8 *)handler, settings, (u8 *)class_table);
        if ((s32)(actor_data)->target != actor_data->tobj) moby_set_phase(moby, 0);
        {
            u8 *tobj = (u8 *)actor_data->tobj;
            if (tobj == 0 || tobj[0x20] == 0xFE || tobj[0x20] == 0xFD) s18 = 0;
        }
        if (s18 == 1) {
            if (moby->class_byte == 0) {
                order_start_chase_target(moby, vars, actor, (u8 *)actor_data, (u8 *)handler, settings);
                moby_set_phase(moby, 1);
            } else if (moby->class_byte == 1) {
                order_update_chase(moby, vars, actor, (u8 *)actor_data, (u8 *)handler, settings, (u8 *)class_table);
                if (vec_distance_xy(&actor->position, &actor_data->unk_400) < 5.0f) moby_set_phase(moby, 2);
            } else if (moby->class_byte == 2) {
                if (class_table->unk_40 != 0) {
                    ((VtCall_003326A8)(class_table)->unk_40)(actor, 1, 8);
                    if (7.0f < vec_distance_xy(&actor->position, &actor_data->unk_400)) moby_set_phase(moby, 1);
                }
            }
        } else if (s18 == 2 && moby->class_byte == 1) {
            order_update_chase(moby, vars, actor, (u8 *)actor_data, (u8 *)handler, settings, (u8 *)class_table);
            if (7.0f < vec_distance_xy(&actor->position, &actor_data->unk_400)) moby_set_phase(moby, 0);
        } else {
            if (s21 == 0 && vars->unk_5D == 0) {
                moby->class_byte = 0;
            } else {
                if (class_table->unk_08 != 0 && rand_below(0xF) != 0) {
                    ((VtCall_003326A8)(class_table)->unk_08)(actor, 1, 8);
                } else if (class_table->unk_0C != 0) {
                    ((VtCall_003326A8)(class_table)->unk_0C)(actor, 1, 8);
                }
                moby->class_byte = 0;
            }
        }
        if ((s8)vars->unk_5C == -1) goto tail;
        if (s18 != 1) { if (timer_tick(&vars->timer_7C) != 0) { controller_apply_pending_order(moby); check_triggers = 0; } goto tail; }
        if (vars->unk_5D == 0) goto tail;
        { if (timer_tick(&vars->timer_7C) != 0) { controller_apply_pending_order(moby); check_triggers = 0; } goto tail; }
    case 8:
        if (class_table->unk_6C != 0 && ((VtPred_003326A8)(class_table)->unk_6C)(actor) != 0 && vars->unk_5D == 0) goto tail;
        if (moby_state_entered(moby) != 0) {
            if (settings[0x13] == 5) order_pick_wander_point(moby, vars, actor, (u8 *)actor_data, (u8 *)handler, settings);
            else order_start_patrol(moby, vars, actor, (u8 *)actor_data, (u8 *)handler, settings);
            vars->timer_60 = rand_int(0x3C, 0xB4);
        }
        if (moby->class_byte == 0) {
            if (settings[0x13] == 5) order_update_wander(moby, vars, actor, (u8 *)actor_data, (u8 *)handler, settings, (u8 *)class_table);
            else order_update_patrol(moby, vars, actor, (u8 *)actor_data, (u8 *)handler, settings, (u8 *)class_table);
            { if ((s8)vars->unk_5C != -1) { if (timer_tick(&vars->timer_7C) != 0) { controller_apply_pending_order(moby); check_triggers = 0; } } goto tail; }
        }
        if (moby->class_byte == 1) {
            if (class_table->unk_08 != 0) ((VtCall_003326A8)(class_table)->unk_08)(actor, 0, 0x11);
            walker_step_in_place(actor);
            if (timer_tick(&vars->timer_60) == 0) { if ((s8)vars->unk_5C != -1) { if (timer_tick(&vars->timer_7C) != 0) { controller_apply_pending_order(moby); check_triggers = 0; } } goto tail; }
            if (vars->unk_5E != 0) {
                moby_set_state(moby, 8, -1);
                { if ((s8)vars->unk_5C != -1) { if (timer_tick(&vars->timer_7C) != 0) { controller_apply_pending_order(moby); check_triggers = 0; } } goto tail; }
            }
            moby->class_byte = 0;
            vars->timer_60 = rand_int(0x3C, 0xB4);
        }
        { if ((s8)vars->unk_5C != -1) { if (timer_tick(&vars->timer_7C) != 0) { controller_apply_pending_order(moby); check_triggers = 0; } } goto tail; }
    case 9:
        if (class_table->unk_6C != 0 && ((VtPred_003326A8)(class_table)->unk_6C)(actor) != 0 && vars->unk_5D == 0) goto tail;
        if (moby_state_entered(moby) != 0 || vars->unk_5D != 0) {
            if (class_table->unk_08 != 0 && rand_below(0xF) != 0) {
                ((VtCall_003326A8)(class_table)->unk_08)(actor, 1, 8);
            } else if (class_table->unk_0C != 0) {
                ((VtCall_003326A8)(class_table)->unk_0C)(actor, 1, 8);
            }
        }
        walker_step_in_place(actor);
        { if ((s8)vars->unk_5C != -1) { if (timer_tick(&vars->timer_7C) != 0) { controller_apply_pending_order(moby); check_triggers = 0; } } goto tail; }
    case 10:
        if (class_table->unk_6C != 0 && ((VtPred_003326A8)(class_table)->unk_6C)(actor) != 0 && vars->unk_5D == 0) goto tail;
        s21 = 1;
        s18 = moby_state_entered(moby) != 0 ? s21 : 0;
        s23 = controller_update_target(moby, vars, actor, (u8 *)actor_data, (u8 *)handler, settings, (u8 *)class_table);
        if (class_table->unk_40 != 0 && s23 == s21) {
            ((VtCall_003326A8)(class_table)->unk_40)(actor, 1, 8);
        } else if (vars->unk_5D != 0 || s18 != 0) {
            if (class_table->unk_08 != 0 && rand_below(0xF) != 0) {
                ((VtCall_003326A8)(class_table)->unk_08)(actor, 1, 8);
            } else if (class_table->unk_0C != 0) {
                ((VtCall_003326A8)(class_table)->unk_0C)(actor, 1, 8);
            }
        }
        if ((s8)vars->unk_5C == -1) goto tail;
        if (s23 != 1) { if (timer_tick(&vars->timer_7C) != 0) { controller_apply_pending_order(moby); check_triggers = 0; } goto tail; }
        if (vars->unk_5D == 0) goto tail;
        { if (timer_tick(&vars->timer_7C) != 0) { controller_apply_pending_order(moby); check_triggers = 0; } goto tail; }
    case 11:
        if (class_table->unk_6C != 0 && ((VtPred_003326A8)(class_table)->unk_6C)(actor) != 0 && vars->unk_5D == 0) goto tail;
        s21 = 0;
        if (moby_state_entered(moby) != 0) {
            moby->class_byte = 0;
            s21 = 1;
        }
        s18 = controller_update_target(moby, vars, actor, (u8 *)actor_data, (u8 *)handler, settings, (u8 *)class_table);
        if (s18 == 1) {
            order_update_action_cycle(moby, vars, actor, (u8 *)actor_data, settings, (u8 *)class_table);
        } else if (vars->unk_5D != 0 || s21 != 0) {
            if (class_table->unk_08 != 0 && rand_below(0xF) != 0) {
                ((VtCall_003326A8)(class_table)->unk_08)(actor, 1, 8);
            } else if (class_table->unk_0C != 0) {
                ((VtCall_003326A8)(class_table)->unk_0C)(actor, 1, 8);
            }
        }
        if ((s8)vars->unk_5C == -1) goto tail;
        if (s18 != 1) { if (timer_tick(&vars->timer_7C) != 0) { controller_apply_pending_order(moby); check_triggers = 0; } goto tail; }
        if (vars->unk_5D == 0) goto tail;
        { if (timer_tick(&vars->timer_7C) != 0) { controller_apply_pending_order(moby); check_triggers = 0; } goto tail; }
    case 12:
        if (class_table->unk_6C != 0 && ((VtPred_003326A8)(class_table)->unk_6C)(actor) != 0 && vars->unk_5D == 0) goto tail;
        if (moby_state_entered(moby) != 0) {
            moby_set_phase(moby, 0);
            order_start_chase_moby(moby, vars, actor, (u8 *)actor_data, (u8 *)handler, settings);
        }
        s18 = moby->class_byte;
        if (s18 == 0) {
            if (moby_phase_entered(moby) != 0 || vars->unk_5D != 0) {
                if (class_table->unk_08 != 0 && rand_below(0xF) != 0) {
                    ((VtCall_003326A8)(class_table)->unk_08)(actor, 1, 8);
                } else if (class_table->unk_0C != 0) {
                    ((VtCall_003326A8)(class_table)->unk_0C)(actor, 1, 8);
                }
            }
            order_start_chase_moby(moby, vars, actor, (u8 *)actor_data, (u8 *)handler, settings);
            distance = vec_distance_xy(&actor->position, &actor_data->unk_400);
            if (7.0f < distance) {
                moby_set_phase(moby, 2);
            } else {
                angle = fast_atan2(actor_data->unk_4A0.x - actor->position.x,
                                    actor_data->unk_4A0.y - actor->position.y);
                angle = angle_between(actor->rotation.z, angle);
                if (1.3089969f < angle) moby_set_phase(moby, 1);
            }
        } else if (s18 == 1) {
            if (order_turn_to_face(actor, (u8 *)actor_data, settings, (u8 *)class_table, 8) == 0) moby_set_phase(moby, 0);
        } else if (s18 == 2) {
            s21 = order_update_chase(moby, vars, actor, (u8 *)actor_data, (u8 *)handler, settings, (u8 *)class_table);
            if (vec_distance_xy(&actor->position, &actor_data->unk_400) < 5.0f) moby_set_phase(moby, 0);
            if (s21 == 1) moby_set_phase(moby, 3);
            else if (s21 == 2) moby_set_phase(moby, 4);
        } else if (s18 == 3) {
            if (class_table->unk_44 != 0) ((VtCall_003326A8)(class_table)->unk_44)(actor, 1, 8);
            if (moby_phase_entered(moby) == 0 && vars->unk_5D != 0) moby_set_phase(moby, 0);
        } else if (s18 == 4) {
            if (moby_phase_entered(moby) != 0 || vars->unk_5D != 0) {
                if (class_table->unk_08 != 0 && rand_below(0xF) != 0) {
                    ((VtCall_003326A8)(class_table)->unk_08)(actor, 1, 8);
                } else if (class_table->unk_0C != 0) {
                    ((VtCall_003326A8)(class_table)->unk_0C)(actor, 1, 8);
                }
            }
            if (order_update_chase(moby, vars, actor, (u8 *)actor_data, (u8 *)handler, settings, (u8 *)class_table) != 2) moby_set_phase(moby, 0);
        }
        if ((s8)vars->unk_5C == -1) goto tail;
        if (vars->unk_5D == 0) goto tail;
        { if (timer_tick(&vars->timer_7C) != 0) { controller_apply_pending_order(moby); check_triggers = 0; } goto tail; }
    case 15:
        if (class_table->unk_6C != 0 && ((VtPred_003326A8)(class_table)->unk_6C)(actor) != 0 && vars->unk_5D == 0) goto tail;
        s21 = 0;
        s18 = 0x14;
        if (moby_state_entered(moby) != 0) {
            moby->class_byte = 0;
            s18 = 0xA;
        }
        if (moby->class_byte == 0) {
            if (order_turn_to_face(actor, (u8 *)actor_data, settings, (u8 *)class_table, s18) == 0) {
                controller_queue_line(moby, ((struct OrderOrders *)settings)->line);
                moby->class_byte = 1;
            }
        } else if (moby->class_byte == 1) {
            if (class_table->unk_14 != 0) ((VtCall_003326A8)(class_table)->unk_14)(actor, 0, (s18 * 5 + 2) / 6);
            walker_step_in_place(actor);
            if (controller_line_done(moby) != 0 || vars->unk_5D != 0) {
                s21 = 1;
                moby->class_byte = 2;
                vars->unk_5D = s21;
            }
        } else {
            s21 = 1;
        }
        if ((s8)vars->unk_5C == -1) goto tail;
        if (s21 == 0) goto tail;
        { if (timer_tick(&vars->timer_7C) != 0) { controller_apply_pending_order(moby); check_triggers = 0; } goto tail; }
    case 16:
        if (class_table->unk_6C != 0 && ((VtPred_003326A8)(class_table)->unk_6C)(actor) != 0 && vars->unk_5D == 0) goto tail;
        s21 = 0;
        s18 = 0x14;
        if (moby_state_entered(moby) != 0) {
            moby->class_byte = 0;
            s18 = 0xA;
        }
        if (moby->class_byte == 0) {
            u8 *cfg2 = moby->parent->pvar;
            if (order_turn_to_face(actor, (u8 *)actor_data, cfg2[0x8F] == 0 ? settings : cfg2, (u8 *)class_table, s18) == 0) moby->class_byte = 1;
        } else if (moby->class_byte == 1) {
            if (class_table->unk_10 != 0) ((VtCall_003326A8)(class_table)->unk_10)(actor, 1, (s18 * 5 + 2) / 6);
            walker_step_in_place(actor);
            if (vars->unk_5D != 0) {
                s21 = 1;
                moby->class_byte = 2;
            }
        } else {
            s21 = 1;
        }
        if ((s8)vars->unk_5C == -1) goto tail;
        if (s21 == 0) goto tail;
        { if (timer_tick(&vars->timer_7C) != 0) { controller_apply_pending_order(moby); check_triggers = 0; } goto tail; }
    case 17:
        if (class_table->unk_6C != 0 && ((VtPred_003326A8)(class_table)->unk_6C)(actor) != 0 && vars->unk_5D == 0) goto tail;
        s21 = 0;
        check_triggers = 0;
        if (moby_state_entered(moby) != 0) {
            vars->timer_6C = 0;
            moby->class_byte = 0;
        } else if (vars->unk_78 == 0) {
            moby->class_byte = 2;
        }
        st = moby->class_byte;
        if (st == 0) {
            if (class_table->unk_08 != 0) ((VtCall_003326A8)(class_table)->unk_08)(actor, 0, 2);
            if (vars->timer_6C != 0) {
                if (timer_tick(&vars->timer_6C) != 0) moby->class_byte = 1;
            }
            *(vu0_v4 *)&actor->position = *(vu0_v4 *)&moby->position;
            check_triggers = 1;
        } else {
        s18 = 1;
        if (st == s18) {
            do { actor_data->unk_1C8 |= 1; } while (0);
            if (class_table->unk_24 != 0) ((VtCall_003326A8)(class_table)->unk_24)(actor, 0, 8);
            heading.x = fast_cos(actor_data->yaw);
            heading.y = fast_sin(actor_data->yaw);
            heading.z = 0.0f;
            vec_scale(&goal, &heading, 10.0f);
            vec_add_ab(&goal, &goal, &actor->position);
            walker_step(actor, &goal, actor_data->yaw);
            distance = heading.x * actor->position.x + heading.y * actor->position.y;
            if (actor_data->unk_480 < distance) {
                if (15.0f < actor->position.z - actor_data->unk_220) moby->class_byte = 2;
            }
        } else if (st == 2) {
            if (class_table->unk_48 != 0) ((VtCall_003326A8)(class_table)->unk_48)(actor, 1, 2);
            if (vars->unk_5D != 0) {
                vars->timer_6C = 0;
                moby->class_byte = 3;
            }
        } else if (st == 3) {
            if (class_table->unk_4C != 0) ((VtCall_003326A8)(class_table)->unk_4C)(actor, 0, 2);
            if (vars->timer_6C != 0 && timer_tick(&vars->timer_6C) != 0) {
                moby->class_byte = 4;
            } else if (actor->position.z - actor_data->unk_220 < 24.0f) {
                vars->timer_6C = rand_int(1, 10);
            }
        } else if (st == 4) {
            if (class_table->unk_50 != 0) ((VtCall_003326A8)(class_table)->unk_50)(actor, 1, 2);
            if (vars->unk_5D != 0) moby->class_byte = 5;
        } else if (st == 5) {
            if (class_table->unk_54 != 0) ((VtCall_003326A8)(class_table)->unk_54)(actor, 0, 2);
            if (actor->position.z - actor_data->unk_220 < 0.5f) moby->class_byte = 6;
        } else if (st == 6) {
            if (class_table->unk_58 != 0) ((VtCall_003326A8)(class_table)->unk_58)(actor, 1, 2);
            if (vars->unk_5D) s21 = s18;
        }
        }
        if (s21 != 0) script_node_run_met_link(handler, moby, 7);
        else script_node_run_unmet_link(handler, moby, 7);
        { if ((s8)vars->unk_5C != -1) { if (timer_tick(&vars->timer_7C) != 0) { controller_apply_pending_order(moby); check_triggers = 0; } } goto tail; }
    case 18:
        if (class_table->unk_6C != 0 && ((VtPred_003326A8)(class_table)->unk_6C)(actor) != 0 && vars->unk_5D == 0) goto tail;
        if (moby_state_entered(moby) != 0) {
            if (((struct OrderOrders *)settings)->cuboid_index != -1 || ((struct OrderOrders *)settings)->moby_index != ((struct OrderOrders *)settings)->cuboid_index) moby->class_byte = 0;
            else moby->class_byte = 1;
        }
        if (moby->class_byte == 0) {
            if (order_turn_to_face(actor, (u8 *)actor_data, settings, (u8 *)class_table, 0xA) == 0) moby->class_byte = 1;
        } else if (moby->class_byte == 1) {
            if (class_table->unk_44 != 0) ((VtCall_003326A8)(class_table)->unk_44)(actor, 1, 8);
        }
        if ((s8)vars->unk_5C == -1) goto tail;
        if (moby->class_byte != 1) { if (timer_tick(&vars->timer_7C) != 0) { controller_apply_pending_order(moby); check_triggers = 0; } goto tail; }
        if (vars->unk_5D == 0) goto tail;
        { if (timer_tick(&vars->timer_7C) != 0) { controller_apply_pending_order(moby); check_triggers = 0; } goto tail; }
    case 19:
        if (moby_state_entered(moby) != 0) (*(VtCall_003326A8 *)&((ActorScriptUpdateClassTable *)class_table)->unk_7C)(actor, 0, 8);
        if ((s8)vars->unk_5C == -1) goto tail;
        if (timer_tick(&vars->timer_7C) == 0) goto tail;
        if (vars->unk_5D != 0) goto a88;
        (*(VtCall_003326A8 *)&((ActorScriptUpdateClassTable *)class_table)->unk_7C)(actor, 1, 8);
        goto tail;
    case 20:
        if (moby_state_entered(moby) != 0) (*(VtCall_003326A8 *)&((ActorScriptUpdateClassTable *)class_table)->unk_80)(actor, 0, 8);
        if ((s8)vars->unk_5C == -1) goto tail;
        if (timer_tick(&vars->timer_7C) == 0) goto tail;
        if (vars->unk_5D != 0) goto a88;
        (*(VtCall_003326A8 *)&((ActorScriptUpdateClassTable *)class_table)->unk_80)(actor, 1, 8);
        goto tail;
    case 21:
        if (moby_state_entered(moby) != 0) (*(VtCall_003326A8 *)&((ActorScriptUpdateClassTable *)class_table)->unk_84)(actor, 0, 8);
        if (vars->class_id == 0x1AE6) controller_update_target(moby, vars, actor, (u8 *)actor_data, (u8 *)handler, settings, (u8 *)class_table);
        if ((s8)vars->unk_5C == -1) goto tail;
        if (timer_tick(&vars->timer_7C) == 0) goto tail;
        if (vars->unk_5D != 0) goto a88;
        (*(VtCall_003326A8 *)&((ActorScriptUpdateClassTable *)class_table)->unk_84)(actor, 1, 8);
        goto tail;
    a88:
        controller_apply_pending_order(moby);
        check_triggers = 0;
        goto tail;
    case 27:
        if (class_table->unk_6C != 0 && ((VtPred_003326A8)(class_table)->unk_6C)(actor) != 0 && vars->unk_5D == 0) goto tail;
        check_triggers = 0;
        if (order_turn_to_face(actor, (u8 *)actor_data, settings, (u8 *)class_table, 8) == 0) script_node_run_met_link(handler, moby, 7);
        else script_node_run_unmet_link(handler, moby, 7);
        if ((s8)vars->unk_5C == -1) goto tail;
        if (timer_tick(&vars->timer_7C) == 0) goto tail;
        controller_apply_pending_order(moby);
        goto tail;
    case 28:
        if (class_table->unk_6C != 0 && ((VtPred_003326A8)(class_table)->unk_6C)(actor) != 0 && vars->unk_5D == 0) goto tail;
        if (moby_state_entered(moby) != 0) {
            if (((struct OrderOrders *)settings)->cuboid_index != -1) moby->class_byte = 0;
            else if (((struct OrderOrders *)settings)->moby_index != ((struct OrderOrders *)settings)->cuboid_index) moby->class_byte = 0;
            else moby->class_byte = 1;
        }
        if (moby->class_byte == 0) {
            if (order_turn_to_face(actor, (u8 *)actor_data, settings, (u8 *)class_table, 0xA) == 0) moby->class_byte = 1;
        } else if (moby->class_byte == 1) {
            if (class_table->unk_18 != 0) ((VtCall_003326A8)(class_table)->unk_18)(actor, 1, 8);
        }
        if ((s8)vars->unk_5C == -1) goto tail;
        if (moby->class_byte == 1 && vars->unk_5D == 0) goto tail;
        if (timer_tick(&vars->timer_7C) == 0) goto tail;
        controller_apply_pending_order(moby); check_triggers = 0;
        goto tail;
    }
tail:
    /* +0x95 tracks the queued voice line: 1 waiting to start, 2 playing. */
    switch (moby->behavior) {
    case 1:
        if (sound_stream_state.channels[1].handle == 0 && sound_stream_state.voice_request == -1 && sound_stream_state.channels[2].handle == 0) {
            stream_voice_request(vars->unk_70 + 0x7D0, moby);
        }
        if (sound_stream_state.channels[1].state == 0 && sound_stream_state.channels[2].state == 3 && sound_stream_state.channels[2].track < 0x1B58) {
            stream_voice_play_preloaded();
            moby->behavior = 2;
        }
        break;
    case 2:
        if (sound_stream_state.channels[1].handle == 0 && sound_stream_state.voice_request == -1 && sound_stream_state.channels[2].handle == 0) {
            moby->behavior = 0;
        }
        break;
    }
    if (actor != 0) {
        if (settings != 0 && settings[0x92] != 0) enemy_roster_add(actor, 1);
    }
    if (check_triggers != 0) controller_check_conditions(moby, vars, actor, (u8 *)actor_data, (u8 *)handler, settings, (u8 *)class_table);
    if (actor != 0) *(vu0_v4 *)&moby->position = *(vu0_v4 *)&actor->position;
}
/* localdecomp:end func_L01_003326A8 */

/* localdecomp:start func_L01_00333D80 */
/* Sets up a controller moby over its first two states: clears its variables, then spawns its
   actor and links it to the handler moby. Returns 1 while setting up and 0 once done. */
s32 actor_script_setup(struct Moby *moby)
{
    extern void controller_retire(struct Moby *,s32);
    extern void moby_set_state(struct Moby *,s32,s32);
    extern ActorClassTable *class_vtable_get(s32,s32,s32);
    extern void script_node_run(u8 *,struct Moby *);
    struct OrderVars *vars;
    u8 *class_table;
    u8 *actor;
    struct LaserRecord *handler;
    if (moby->state==0) {
        struct OrderVars *init;
        init=moby->pvar;
        init->unk_2C=&init->unk_30;
        init->actor_index=-1;
        init->timer_60=0;
        init->timer_64=0;
        init->timer_68=0;
        init->unk_54=0;
        init->unk_58=0;
        *(s8 *)&init->unk_5C=-1;
        init->unk_5D=0;
        init->unk_5E=0;
        init->unk_5F=0;
        if (init->unk_30>0) {
            init->unk_30=-1;
            init->unk_3E=3;
            controller_retire(moby,0);
        } else {
            moby_set_state(moby,1,-1);
        }
        return 1;
    } else if (moby->state==1) {
        u8 *base;
        vars=moby->pvar;
        class_table=(u8 *)class_vtable_get(vars->class_id,4,156);
        moby->parent=moby_array+(vars->moby_index<<8);
        actor=(*(u8 *(**)(u8 *))class_table)(moby);
        base=moby_array;
        vars->actor_index=(actor-base)>>8;
        script_node_run(base+(vars->moby_index<<8),moby);
        vars->handler_index=-1;
        handler=(struct LaserRecord *)moby->parent;
        if (handler!=0 && actor!=0) {
            u8 *settings=handler->settings;
            if (settings[0x90]!=0 && ((void (*)(u8 *)) ((struct ActorScriptClassTable *) class_table)->unk_90)!=0) {
                (((void (*)(u8 *)) ((struct ActorScriptClassTable *) class_table)->unk_90))(actor);
            }
            vars->mode_flags=((struct Moby *)(*(u8 *(**)(u8 *))(class_table+0x94))(actor))->mode_flags;
        }
        moby_set_state(moby,2,-1);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_00333D80 */
