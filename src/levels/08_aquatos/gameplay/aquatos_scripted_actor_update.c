#include "common.h"
#include "names/levels/data_08.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"
#include "names/variants/levels/08_aquatos/gameplay/aquatos_scripted_actor_update.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/aquatos_records.h"
#include "structs/shared_gameplay_records.h"

/* KEPT: these accesses go through a type of their own; the named field moves instructions. */
#define FLD(base, T, off) (((struct { u8 pad[off]; T v; } *)(base))->v)

LINKER_REMNANT("asm/levels", func_L08_00399950);

/* localdecomp:start func_L08_00399970 */
/* Returns 0x600, probably the size of this class's pvars. */
s32 aquatos_scripted_actor_vars_size_get(void) {
    return 0x600;
}
/* localdecomp:end func_L08_00399970 */

/* localdecomp:start func_L08_00399978 */
/* Ps2EeAs only uses $gp for these if it knows they are small before the use. */
__asm__(".extern D_L08_001E13B0, 4");
__asm__(".extern D_L08_001E13B4, 4");
__asm__(".extern D_L08_001E13B8, 4");
__asm__(".extern D_L08_001E13BC, 4");
__asm__(".extern D_L08_001DDFB0, 4");
__asm__(".extern D_L08_001DDFC0, 8");
__asm__(".extern D_L08_001DDFD0, 8");
__asm__(".extern D_L08_001DDFE0, 1");

extern s32 game_mode_current_aquatos_us;
extern s32 aquatos_actor_last_hero_health;
extern s32 aquatos_actor_last_health_set;
extern s32 aquatos_actor_last_max_health;
extern s32 aquatos_actor_last_max_health_set;
extern f32 aquatos_actor_walk_anim_rate;
extern s32 D_L08_001DDFC0[2];
extern s32 aquatos_actor_attach_offset[2];
extern u8 aquatos_actor_near_line_played;
extern u8 *moby_array;
extern u8 D_L08_001D9A20[] __attribute__((section(".sdata")));
extern u8 camera_position[];
extern struct Hero hero;
extern u8 hero_position[];
extern s32 player_bolts[];

extern void aquatos_actor_joints_update(struct Moby *);
extern s32 game_mode_in_cutscene(void);
extern s32 moby_state_entered(struct Moby *);
extern s32 moby_phase_entered(struct Moby *);
extern void controller_set_action_done(u8 *, s32);
extern s32 controller_queue_line(void *, s32);
extern void moby_anim_blend(struct Moby *, s32, s32, s32);
extern void moby_sounds_stop(struct Moby *, s32);
extern void moby_set_state(struct Moby *, s32, s32);
extern void moby_set_phase(struct Moby *, s32);
extern void moby_attach_to_joint(struct Moby *, s32, s32, s32);
extern s32 walker_step_in_place(struct Moby *);
extern void walker_set_params(f32, f32, f32, f32, struct Moby *);
extern s32 walker_jump_step(f32, f32, f32, struct Moby *);
extern s32 anim_frame_reached(f32, struct Moby *);
extern f32 angle_approach(void *, f32, f32, f32, f32, void *, s32);
extern void enemy_find_target(struct Moby *, s32, f32, f32, void *, s32, s32, s32, f32, s32, s32, s32, s32);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern s32 rand_below(s32);
extern s32 timer_tick_short(void *);
extern f32 vec_distance_xy(void *, void *);
extern void vec_scale(void *, void *, f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern f32 angle_add(f32, f32);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void math_lerp_vec4(void *, void *, void *, f32);
extern f32 lerp(f32, f32, f32);
extern void moby_change_to_state_2(u8 *);
extern s32 moby_is_in_state_3_aquatos(u8 *);


/* Update of a controller-driven character. Its state selects what it does: wait, walk to a
   point, jump, probably fight (in phases kept at +0xBC), or move onto another moby. It reports
   finished actions to its controller and plays voice lines, including a periodic one. */
void aquatos_scripted_actor_update(struct Moby *moby) {
    vu0_v4 goal;
    vu0_v4 start;
    struct AquatosScriptedActorVars2 *v;
    f32 angle;
    s32 phase;
    s32 one;

    aquatos_actor_joints_update(moby);
    v = moby->pvar;
    if (game_mode_current_aquatos_us == 2) {
        moby->in_view = 0;
        moby->mode_flags |= 1;
        return;
    }
    if (game_mode_in_cutscene() == 0) {
        moby->in_view = 1;
        moby->mode_flags &= 0xFFFE;
    }
    if (aquatos_actor_last_health_set == 0) {
        aquatos_actor_last_health_set = 1;
        aquatos_actor_last_hero_health = hero.health;
    }
    if (aquatos_actor_last_max_health_set == 0) {
        aquatos_actor_last_max_health_set = 1;
        aquatos_actor_last_max_health = player_bolts[2];
    }

    switch (moby->state) {
    case 0:
        moby->collision = 0;
        moby->mode_flags = (moby->mode_flags | 0x43) & 0xEFFF;
        moby_sounds_stop(moby, 1);
        moby_set_state(moby, 1, -1);
        break;
    case 2:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(moby->parent, 0);
            moby_anim_blend(moby, 0, 0, 0);
        }
        break;
    case 3:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(moby->parent, 0);
            moby_anim_blend(moby, 0, 0, v->ticks);
        }
        v->unk_3AC = 1;
        v->unk_3CC = 2;
        walker_step_in_place(moby);
        if (v->unk_490 != 0 && (moby->anim_flags & 2) != 0) {
            controller_set_action_done(moby->parent, 1);
        }
        break;
    case 4:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(moby->parent, 0);
            moby_anim_blend(moby, 1, 0, v->ticks);
        }
        v->unk_3CC = 0;
        v->unk_3AC = 1;
        walker_step_in_place(moby);
        if (v->unk_490 != 0 && (moby->anim_flags & 2) != 0) {
            controller_set_action_done(moby->parent, 1);
        }
        break;
    case 5:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(moby->parent, 0);
            moby_anim_blend(moby, 2, 0, v->ticks);
        }
        v->unk_3CC = 0;
        v->unk_3AC = 1;
        walker_step_in_place(moby);
        if (v->unk_490 != 0 && (moby->anim_flags & 2) != 0) {
            controller_set_action_done(moby->parent, 1);
        }
        break;
    case 6:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(moby->parent, 0);
            moby_anim_blend(moby, 0xC, 0, v->ticks);
        }
        v->unk_3AC = 1;
        v->unk_280 = v->unk_4A0;
        walker_step_in_place(moby);
        if ((moby->anim_flags & 2) != 0) {
            controller_set_action_done(moby->parent, 1);
        }
        break;
    case 7:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(moby->parent, 0);
            walker_set_params(0.0028000001f, 0.050000004f, 0.020106195f, 2.0106194f, moby);
            moby_anim_blend(moby, 3, 0, v->ticks);
        }
        {
            f32 q = v->walker_speed / v->max_speed;
            if (q < 0.7f) {
                q = 0.7f;
            }
            moby->anim_speed = q;
        }
        v->unk_3AC = 0;
        if (v->unk_490 != 0 && (moby->anim_flags & 2) != 0) {
            controller_set_action_done(moby->parent, 1);
        }
        break;
    case 8:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(moby->parent, 0);
            walker_set_params(0.0064000003f, 0.13000001f, 0.020106195f, 2.0106194f, moby);
            moby_anim_blend(moby, 4, 0, v->ticks);
        }
        {
            f32 q = v->walker_speed / v->max_speed;
            if (q < 0.7f) {
                q = 0.7f;
            }
            moby->anim_speed = q;
        }
        v->unk_3AC = 0;
        if (v->unk_490 != 0 && (moby->anim_flags & 2) != 0) {
            controller_set_action_done(moby->parent, 1);
        }
        break;
    case 9:
    case 15: {
        u8 *rot;
        struct ControllerOrders *w;
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(moby->parent, 0);
            walker_set_params(0.0064000003f, 0.13000001f, 0.0050265486f, 0.50265485f, moby);
            moby_anim_blend(moby, 3, 0, v->ticks);
        }
        rot = &moby->rotation.z;
        w = moby->parent->pvar;
        angle = fast_atan2(v->unk_4A0.x - moby->position.x, v->unk_4A0.y - moby->position.y);
        angle_approach(rot, angle, v->turn_accel, v->turn_brake, v->max_turn_speed, &w->turn_speed, 0);
        moby->anim_speed = w->turn_speed / v->max_turn_speed * aquatos_actor_walk_anim_rate;
        v->unk_3AC = 1;
        v->unk_280 = v->unk_4A0;
        if (moby->state == 9 && v->unk_490 != 0 && (moby->anim_flags & 2) != 0) {
            controller_set_action_done(moby->parent, 1);
            break;
        }
        if (moby->state == 0xF) {
            angle = fast_atan2(v->unk_4A0.x - moby->position.x, v->unk_4A0.y - moby->position.y);
            if (angle_between(moby->rotation.z, angle) <= 0.034906585f) {
                moby_set_state(moby, 0x10, -1);
            }
        }
        break;
    }
    case 10:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(moby->parent, 0);
            walker_set_params(0.0064000003f, 0.13000001f, 0.020106195f, 2.0106194f, moby);
            moby_anim_blend(moby, 0xE, 0, v->ticks);
            vec_scale(&v->unk_230, moby->matrix, 0.16000001f);
            v->ground_material = -1;
            qzero(&v->unk_1BC[36]);
            v->unk_238 = 0.96000004f;
            v->unk_220 = 0;
            v->ground_moby = 0;
            v->walker_count = 0;
        }
        angle = v->unk_238 - 0.019200001f;
        v->unk_230 = v->unk_230 * 0.99000001f;
        v->unk_234 = v->unk_234 * 0.99000001f;
        v->unk_3AC = 1;
        v->unk_3CC = 1;
        v->unk_238 = angle;
        if (angle < -0.80000007f) {
            v->unk_238 = -0.80000007f;
        }
        if (walker_jump_step(11.0f, 18.0f, 28.0f, moby) != 0) {
            moby->anim_speed = 1.0f;
            walker_step_in_place(moby);
            if (v->unk_490 != 0) {
                controller_set_action_done(moby->parent, 1);
            }
        }
        break;
    case 11:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(moby->parent, 0);
            walker_set_params(0.0064000003f, 0.13000001f, 0.0050265486f, 0.50265485f, moby);
            aquatos_actor_near_line_played = 0;
            moby_set_phase(moby, 0);
        }
        enemy_find_target(moby, -1, 10.0f, 10.0f, 0, 0, 1, 1, 1.0f, 3, 0, 0, 0);
        walker_step_in_place(moby);
        phase = moby->class_byte;
        if (phase == 0) {
            if (moby_phase_entered(moby) != 0 || (moby->anim_flags & 2) != 0) {
                if (rand_below(5) != 0) {
                    moby_anim_blend(moby, 0, 0, v->ticks);
                } else {
                    moby_anim_blend(moby, 1, 0, v->ticks);
                }
            }
            v->unk_3AC = 1;
            v->unk_3CC = 2;
            if (v->target_info.valid == 1) {
                moby_set_phase(moby, 2);
            } else {
                angle = fast_atan2(hero.pos.x - moby->position.x, hero.pos.y - moby->position.y);
                if (1.3089969f < angle_between(moby->rotation.z, angle)) {
                    moby_set_phase(moby, 1);
                }
            }
            if (vec_distance_xy(&moby->position, hero_position) < 10.0f) {
                if (aquatos_actor_near_line_played == 0) {
                    u8 *h = v->unk_5EC;
                    controller_queue_line(moby, ((s32 *)h)[rand_below(5)]);
                    aquatos_actor_near_line_played = 1;
                }
            }
            if (v->unk_490 != 0) {
                controller_set_action_done(moby->parent, 1);
            }
        } else if (one = 1, phase == one) {
            struct ControllerOrders *u = moby->parent->pvar;
            struct Hero *ratchet;
            u8 *rot;
            if (moby_phase_entered(moby) != 0) {
                moby_anim_blend(moby, 3, 0, v->ticks);
            }
            ratchet = &hero;
            rot = &moby->rotation.z;
            angle = fast_atan2(ratchet->pos.x - moby->position.x, ratchet->pos.y - moby->position.y);
            angle_approach(rot, angle, v->turn_accel, v->turn_brake, v->max_turn_speed, &u->turn_speed, 0);
            moby->anim_speed = u->turn_speed / v->max_turn_speed * aquatos_actor_walk_anim_rate;
            v->unk_3AC = phase;
            v->unk_280 = ratchet->pos;
            if (v->target_info.valid == phase) {
                moby_set_phase(moby, 2);
            } else {
                angle = fast_atan2(ratchet->pos.x - moby->position.x, ratchet->pos.y - moby->position.y);
                if (angle_between(moby->rotation.z, angle) <= 0.034906585f) {
                    moby_set_phase(moby, 0);
                }
            }
            if (v->unk_490 != 0) {
                controller_set_action_done(moby->parent, 1);
            }
        } else if (phase == 2) {
            if (moby_phase_entered(moby) != 0) {
                moby_anim_blend(moby, 5, 0, v->ticks);
            }
            v->unk_3AC = 0;
            if ((moby->anim_flags & 2) != 0) {
                moby_set_phase(moby, 3);
            }
        } else if (phase == 3) {
            if (moby_phase_entered(moby) != 0) {
                v->timer = 0x32;
                moby_anim_blend(moby, 6, 0, 0);
            }
            v->unk_3AC = 0;
            if (v->unk_490 != 0 || (v->target_info.valid != one && timer_tick_short(&v->timer) != 0)) {
                moby_set_phase(moby, 4);
            } else if (v->target_info.valid == one) {
                v->timer = 0x32;
            }
        } else if (phase == 4) {
            if (moby_phase_entered(moby) != 0) {
                moby_anim_blend(moby, 7, 0, 0);
            }
            v->unk_3AC = 0;
            if (anim_frame_reached(28.0f, moby) != 0) {
                if (v->unk_490 != 0) {
                    controller_set_action_done(moby->parent, 1);
                } else {
                    moby_set_phase(moby, 0);
                }
            }
        }
        break;
    case 12:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(moby->parent, 0);
            moby_anim_blend(moby, 5, 0, v->ticks);
        }
        v->unk_3AC = 0;
        if ((moby->anim_flags & 2) != 0) {
            moby_set_state(moby, 0xD, -1);
        }
        break;
    case 13:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(moby->parent, 0);
            moby_anim_blend(moby, 6, 0, 0);
        }
        v->unk_3AC = 0;
        if (v->unk_490 != 0) {
            moby_set_state(moby, 0xE, -1);
        }
        break;
    case 14:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(moby->parent, 0);
            moby_anim_blend(moby, 7, 0, 0);
        }
        v->unk_3AC = 0;
        if (v->unk_490 != 0 && anim_frame_reached(28.0f, moby) != 0) {
            controller_set_action_done(moby->parent, 1);
        }
        break;
    /* States 16-18 ease onto the moby named by the linked moby's pvars +0x60, then wait for it
       to reach state 3. */
    case 16: {
        struct Moby *w;
        f32 f20;
        s32 idx;
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(moby->parent, 0);
            controller_queue_line(moby->parent, rand_below(2) == 0 ? v->unk_5E8 : v->unk_5E4);
            v->timer = (u16)(v)->ticks;
            v->unk_5D8 = 1.0f / (f32)(s16)(v)->ticks;
            moby_anim_blend(moby, 9, 0, v->ticks);
        }
        idx = ((struct AquatosSquadVars *)moby->parent->parent->pvar)->moby_index;
        v->unk_3AC = 0;
        FLD((v), vu0_q, 0x530) = *(vu0_q *)D_L08_001DDFC0;
        w = (struct Moby *)(moby_array + (idx << 8));
        if (timer_tick_short(&v->timer) == 0) {
            f20 = (f32)(v)->timer * v->unk_5D8;
            vec_rotate_axis(&goal, aquatos_actor_attach_offset, D_L08_001D9A20, w->rotation.z);
            vec_add_ba(&goal, &w->position, &goal);
            start = moby->position;
            math_lerp_vec4(&moby->position, &goal, &start, f20);
            moby->rotation.z = lerp(angle_add(w->rotation.z, 3.1415927f), moby->rotation.z, f20);
        } else {
            vec_rotate_axis(&goal, aquatos_actor_attach_offset, D_L08_001D9A20, w->rotation.z);
            vec_add_ab(&goal, &w->position, &goal);
            moby->position = goal;
            moby->rotation.z = angle_add(w->rotation.z, 3.1415927f);
        }
        if ((moby->anim_flags & 2) != 0) {
            s32 j = ((struct AquatosSquadVars *)moby->parent->parent->pvar)->moby_index;
            if (j != -1) {
                moby_change_to_state_2(moby_array + (j << 8));
            }
            moby_set_state(moby, 0x11, -1);
        }
        break;
    }
    case 17: {
        s32 idx;
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(moby->parent, 0);
            moby_anim_blend(moby, 0xA, 0, 0);
        }
        {
            struct AquatosSquadVars *m = moby->parent->parent->pvar;
            v->unk_3AC = 0;
            *(vu0_q *)&v->unk_530 = *(vu0_q *)D_L08_001DDFC0;
            idx = m->moby_index;
        }
        if (idx != -1) {
            if (moby_is_in_state_3_aquatos(moby_array + (idx << 8)) != 0) {
                moby_set_state(moby, 0x12, -1);
            }
        }
        break;
    }
    case 18:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(moby->parent, 0);
            moby_anim_blend(moby, 0xB, 0, 2);
        }
        v->unk_3AC = 0;
        if (anim_frame_reached(26.0f, moby) != 0) {
            controller_set_action_done(moby->parent, 1);
        }
        break;
    }

    if (moby->in_view != 0) {
        if (vec_distance_squared(camera_position, &moby->position) < 576.0f) {
            moby_ground_probe(moby);
            moby->shadow_range = 0x16;
        }
    }
    if (moby->state >= 2) {
        if (timer_tick_short(&v->timer2) != 0) {
            if (aquatos_actor_last_max_health == player_bolts[2]) {
                if ((f32)aquatos_actor_last_max_health * 0.1f <= (f32)(aquatos_actor_last_hero_health - hero.health)) {
                    controller_queue_line(moby->parent, rand_below(2) == 0 ? v->unk_5DC : v->unk_5E0);
                    v->timer2 = 0x5DC;
                }
            }
        }
    }
    aquatos_actor_last_hero_health = hero.health;
    aquatos_actor_last_max_health = player_bolts[2];
    *(s32 *)&((struct Moby *)moby)->rotation = 0;
    *(s32 *)&((struct Moby *)moby)->rotation.y = 0;
    if (moby->state >= 2) {
        moby_attach_to_joint(moby, v->unk_5D0, 0, 2);
    }
}
/* localdecomp:end func_L08_00399978 */
