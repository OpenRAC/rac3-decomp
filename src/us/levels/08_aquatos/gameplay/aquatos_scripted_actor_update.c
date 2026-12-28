#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_08.h"
#include "names/us/levels/shared.h"
#include "pvars/aquatos.h"
#include "structs/aquatos_records.h"
#include "structs/shared_gameplay_records.h"
#include "structs/hero.h"
#include "structs/moby.h"

#include "vu0.h"

/* KEPT: these accesses go through a type of their own; the named field moves instructions. */
#define FLD(base, T, off) (((struct { u8 pad[off]; T v; } *)(base))->v)

/* localdecomp:start func_L08_00397F78 */
__asm__(".extern D_L08_001E13B0_00397F78, 4");
__asm__(".extern D_L08_001E13B4_00397F78, 4");
__asm__(".extern D_L08_001E13B8_00397F78, 4");
__asm__(".extern D_L08_001E13BC_00397F78, 4");
__asm__(".extern D_L08_001DDFF0_00397F78, 4");
__asm__(".extern D_L08_001DE000_00397F78, 8");
__asm__(".extern D_L08_001DE010_00397F78, 8");
__asm__(".extern D_L08_001DE020_00397F78, 1");

extern s32 D_L08_001D6694_00397F78;
extern s32 D_L08_001E13B0_00397F78;
extern s32 D_L08_001E13B4_00397F78;
extern s32 D_L08_001E13B8_00397F78;
extern s32 D_L08_001E13BC_00397F78;
extern f32 D_L08_001DDFF0_00397F78;
extern s32 D_L08_001DE000_00397F78[2];
extern s32 D_L08_001DE010_00397F78[2];
extern u8 D_L08_001DE020_00397F78;
extern u8 *D_L08_001DF21C_00397F78;
extern u8 D_L08_001D9A60[] __attribute__((section(".sdata")));
extern u8 D_L08_001E1D40_00397F78[];
extern struct Hero hero_us;
extern u8 hero_position_us[];
extern s32 player_bolts_us[];

extern void aquatos_scripted_actor_joints_update_us(struct Moby *);
extern s32 game_mode_in_cutscene(void);
extern s32 moby_state_entered(struct Moby *);
extern s32 moby_phase_entered(struct Moby *);
extern void controller_set_action_done(u8 *, s32);
extern s32 controller_queue_line(void *, s32);
extern void moby_anim_blend_us(struct Moby *, s32, s32, s32);
extern void moby_sounds_stop(struct Moby *, s32);
extern void moby_set_state(struct Moby *, s32, s32);
extern void moby_set_phase(struct Moby *, s32);
extern void moby_attach_to_joint(struct Moby *, s32, s32, s32);
extern s32 walker_step_in_place(struct Moby *);
extern void walker_set_params(f32, f32, f32, f32, struct Moby *);
extern s32 walker_jump_step_us(f32, f32, f32, struct Moby *);
extern s32 anim_frame_reached_us(f32, struct Moby *);
extern f32 angle_approach(void *, f32, f32, f32, f32, void *, s32);
extern void enemy_find_target(struct Moby *, s32, f32, f32, void *, s32, s32, s32, f32, s32, s32, s32, s32);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern s32 rand_below_us(s32);
extern s32 timer_tick_short_us(void *);
extern f32 vec_distance_xy_us(void *, void *);
extern void vec_scale_us(void *, void *, f32);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_between_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern void vec_rotate_axis_us(void *, void *, void *, f32);
extern void math_lerp_vec4_us(void *, void *, void *, f32);
extern f32 lerp_us(f32, f32, f32);
extern void moby_change_to_state_2(u8 *);
extern s32 moby_is_in_state_3_aquatos(u8 *);


/*
 * Update of a controller-driven character. It reports finished actions to its controller and plays
 * voice lines, including a periodic one. Ps2EeAs only uses $gp for these if it knows they are
 * small before the use.
 */
void aquatos_scripted_actor_update_us(struct Moby *a) {
    vu0_v4 sp10;
    vu0_v4 sp20;
    struct AquatosScriptedActorVars *v;
    f32 r;
    s32 s17;
    s32 one;

    aquatos_scripted_actor_joints_update_us(a);
    v = (a->pvar);
    if (D_L08_001D6694_00397F78 == 2) {
        (a->in_view) = 0;
        (a->mode_flags) |= 1;
        return;
    }
    if (game_mode_in_cutscene() == 0) {
        (a->in_view) = 1;
        (a->mode_flags) &= 0xFFFE;
    }
    if (D_L08_001E13B4_00397F78 == 0) {
        D_L08_001E13B4_00397F78 = 1;
        D_L08_001E13B0_00397F78 = hero_us.health;
    }
    if (D_L08_001E13BC_00397F78 == 0) {
        D_L08_001E13BC_00397F78 = 1;
        D_L08_001E13B8_00397F78 = player_bolts_us[2];
    }

    switch ((a->state)) {
    case 0:
        (a->collision) = 0;
        (a->mode_flags) = ((a->mode_flags) | 0x43) & 0xEFFF;
        moby_sounds_stop(a, 1);
        moby_set_state(a, 1, -1);
        break;
    case 2:
        if (moby_state_entered(a) != 0) {
            controller_set_action_done((a->parent), 0);
            moby_anim_blend_us(a, 0, 0, 0);
        }
        break;
    case 3:
        if (moby_state_entered(a) != 0) {
            controller_set_action_done(((u8 *)a->parent), 0);
            moby_anim_blend_us(a, 0, 0, (v->unk_47C));
        }
        (v->phase) = 1;
        (v->unk_3CC) = 2;
        walker_step_in_place(a);
        if ((v->unk_490) != 0 && ((a->anim_flags) & 2) != 0) {
            controller_set_action_done(((u8 *)a->parent), 1);
        }
        break;
    case 4:
        if (moby_state_entered(a) != 0) {
            controller_set_action_done(((u8 *)a->parent), 0);
            moby_anim_blend_us(a, 1, 0, (v->unk_47C));
        }
        (v->unk_3CC) = 0;
        (v->phase) = 1;
        walker_step_in_place(a);
        if ((v->unk_490) != 0 && ((a->anim_flags) & 2) != 0) {
            controller_set_action_done(((u8 *)a->parent), 1);
        }
        break;
    case 5:
        if (moby_state_entered(a) != 0) {
            controller_set_action_done(((u8 *)a->parent), 0);
            moby_anim_blend_us(a, 2, 0, (v->unk_47C));
        }
        (v->unk_3CC) = 0;
        (v->phase) = 1;
        walker_step_in_place(a);
        if ((v->unk_490) != 0 && ((a->anim_flags) & 2) != 0) {
            controller_set_action_done(((u8 *)a->parent), 1);
        }
        break;
    case 6:
        if (moby_state_entered(a) != 0) {
            controller_set_action_done(((u8 *)a->parent), 0);
            moby_anim_blend_us(a, 0xC, 0, (v->unk_47C));
        }
        (v->phase) = 1;
        (*(vu0_q *)&v->look) = (*(vu0_q *)&v->unk_4A0);
        walker_step_in_place(a);
        if (((a->anim_flags) & 2) != 0) {
            controller_set_action_done(((u8 *)a->parent), 1);
        }
        break;
    case 7:
        if (moby_state_entered(a) != 0) {
            controller_set_action_done(((u8 *)a->parent), 0);
            walker_set_params(0.0019444444915279746f, 0.0416666679084301f, DEG_TO_RAD(48.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(5760.0f) * NTSC_FRAME_TIME, a);
            moby_anim_blend_us(a, 3, 0, (v->unk_47C));
        }
        {
            f32 q = (v->walker_speed) / (v->max_speed);
            if (q < 0.7f) {
                q = 0.7f;
            }
            (a->anim_speed) = q;
        }
        (v->phase) = 0;
        if ((v->unk_490) != 0 && ((a->anim_flags) & 2) != 0) {
            controller_set_action_done(((u8 *)a->parent), 1);
        }
        break;
    case 8:
        if (moby_state_entered(a) != 0) {
            controller_set_action_done(((u8 *)a->parent), 0);
            walker_set_params(0.004444444552063942f, 0.10833334177732468f, DEG_TO_RAD(48.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(5760.0f) * NTSC_FRAME_TIME, a);
            moby_anim_blend_us(a, 4, 0, (v->unk_47C));
        }
        {
            f32 q = (v->walker_speed) / (v->max_speed);
            if (q < 0.7f) {
                q = 0.7f;
            }
            (a->anim_speed) = q;
        }
        (v->phase) = 0;
        if ((v->unk_490) != 0 && ((a->anim_flags) & 2) != 0) {
            controller_set_action_done(((u8 *)a->parent), 1);
        }
        break;
    case 9:
    case 15: {
        u8 *rot;
        struct ControllerOrders *w;
        if (moby_state_entered(a) != 0) {
            controller_set_action_done(((u8 *)a->parent), 0);
            walker_set_params(0.004444444552063942f, 0.10833334177732468f, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(1440.0f) * NTSC_FRAME_TIME, a);
            moby_anim_blend_us(a, 3, 0, (v->unk_47C));
        }
        rot = &a->rotation.z;
        w = a->parent->pvar;
        r = fast_atan2_us((v->unk_4A0.x) - (a->position.x), (v->unk_4A0.y) - (a->position.y));
        angle_approach(rot, r, (v->goal), (v->slew), (v->accel), &w->turn_speed, 0);
        (a->anim_speed) = w->turn_speed / (v->accel) * D_L08_001DDFF0_00397F78;
        (v->phase) = 1;
        (*(vu0_q *)&v->look) = (*(vu0_q *)&v->unk_4A0);
        if ((a->state) == 9 && (v->unk_490) != 0 && ((a->anim_flags) & 2) != 0) {
            controller_set_action_done(((u8 *)a->parent), 1);
            break;
        }
        if ((a->state) == 0xF) {
            r = fast_atan2_us((v->unk_4A0.x) - (a->position.x), (v->unk_4A0.y) - (a->position.y));
            if (angle_between_us((a->rotation.z), r) <= DEG_TO_RAD(2.0f)) {
                moby_set_state(a, 0x10, -1);
            }
        }
        break;
    }
    case 10:
        if (moby_state_entered(a) != 0) {
            controller_set_action_done(((u8 *)a->parent), 0);
            walker_set_params(0.004444444552063942f, 0.10833334177732468f, DEG_TO_RAD(48.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(5760.0f) * NTSC_FRAME_TIME, a);
            moby_anim_blend_us(a, 0xE, 0, (v->unk_47C));
            vec_scale_us(&v->walker_velocity, a->matrix, 0.13333334028720856f);
            (v->ground_material) = -1;
            qzero(&v->ground_normal);
            (v->walker_velocity.z) = 0.8000000715255737f;
            (v->unk_220) = 0;
            (v->ground_moby) = 0;
            (v->walker_count) = 0;
        }
        r = (v->walker_velocity.z) - 0.013333333656191826f;
        (v->walker_velocity.x) = (v->walker_velocity.x) * 0.99000001f;
        (v->walker_velocity.y) = (v->walker_velocity.y) * 0.99000001f;
        (v->phase) = 1;
        (v->unk_3CC) = 1;
        (v->walker_velocity.z) = r;
        if (r < -0.6666666865348816f) {
            (v->walker_velocity.z) = -0.6666666865348816f;
        }
        if (walker_jump_step_us(11.0f, 18.0f, 28.0f, a) != 0) {
            (a->anim_speed) = 1.0f;
            walker_step_in_place(a);
            if ((v->unk_490) != 0) {
                controller_set_action_done(((u8 *)a->parent), 1);
            }
        }
        break;
    case 11:
        if (moby_state_entered(a) != 0) {
            controller_set_action_done(((u8 *)a->parent), 0);
            walker_set_params(0.004444444552063942f, 0.10833334177732468f, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(1440.0f) * NTSC_FRAME_TIME, a);
            D_L08_001DE020_00397F78 = 0;
            moby_set_phase(a, 0);
        }
        enemy_find_target(a, -1, 10.0f, 10.0f, 0, 0, 1, 1, 1.0f, 3, 0, 0, 0);
        walker_step_in_place(a);
        s17 = (a->class_byte);
        if (s17 == 0) {
            if (moby_phase_entered(a) != 0 || ((a->anim_flags) & 2) != 0) {
                if (rand_below_us(5) != 0) {
                    moby_anim_blend_us(a, 0, 0, (v->unk_47C));
                } else {
                    moby_anim_blend_us(a, 1, 0, (v->unk_47C));
                }
            }
            (v->phase) = 1;
            (v->unk_3CC) = 2;
            if ((v->target_info.valid) == 1) {
                moby_set_phase(a, 2);
            } else {
                r = fast_atan2_us(hero_us.pos.x - (a->position.x), hero_us.pos.y - (a->position.y));
                if (DEG_TO_RAD(75.0f) < angle_between_us((a->rotation.z), r)) {
                    moby_set_phase(a, 1);
                }
            }
            if (vec_distance_xy_us(&a->position, hero_position_us) < 10.0f) {
                if (D_L08_001DE020_00397F78 == 0) {
                    u8 *h = v->unk_5EC;
                    controller_queue_line(a, ((s32 *)h)[rand_below_us(5)]);
                    D_L08_001DE020_00397F78 = 1;
                }
            }
            if ((v->unk_490) != 0) {
                controller_set_action_done(((u8 *)a->parent), 1);
            }
        } else if (one = 1, s17 == one) {
            struct ControllerOrders *u = a->parent->pvar;
            struct Hero *hero;
            u8 *rot;
            if (moby_phase_entered(a) != 0) {
                moby_anim_blend_us(a, 3, 0, (v->unk_47C));
            }
            hero = &hero_us;
            rot = &a->rotation.z;
            r = fast_atan2_us(hero->pos.x - (a->position.x), hero->pos.y - (a->position.y));
            angle_approach(rot, r, (v->goal), (v->slew), (v->accel), &u->turn_speed, 0);
            (a->anim_speed) = u->turn_speed / (v->accel) * D_L08_001DDFF0_00397F78;
            (v->phase) = s17;
            (*(vu0_q *)&v->look) = (*(vu0_q *)&hero->pos);
            if ((v->target_info.valid) == s17) {
                moby_set_phase(a, 2);
            } else {
                r = fast_atan2_us(hero->pos.x - (a->position.x), hero->pos.y - (a->position.y));
                if (angle_between_us((a->rotation.z), r) <= DEG_TO_RAD(2.0f)) {
                    moby_set_phase(a, 0);
                }
            }
            if ((v->unk_490) != 0) {
                controller_set_action_done(((u8 *)a->parent), 1);
            }
        } else if (s17 == 2) {
            if (moby_phase_entered(a) != 0) {
                moby_anim_blend_us(a, 5, 0, (v->unk_47C));
            }
            (v->phase) = 0;
            if (((a->anim_flags) & 2) != 0) {
                moby_set_phase(a, 3);
            }
        } else if (s17 == 3) {
            if (moby_phase_entered(a) != 0) {
                (v->timer_5D4) = 0x3C;
                moby_anim_blend_us(a, 6, 0, 0);
            }
            (v->phase) = 0;
            if ((v->unk_490) != 0 || ((v->target_info.valid) != one && timer_tick_short_us(&v->timer_5D4) != 0)) {
                moby_set_phase(a, 4);
            } else if ((v->target_info.valid) == one) {
                (v->timer_5D4) = 0x3C;
            }
        } else if (s17 == 4) {
            if (moby_phase_entered(a) != 0) {
                moby_anim_blend_us(a, 7, 0, 0);
            }
            (v->phase) = 0;
            if (anim_frame_reached_us(28.0f, a) != 0) {
                if ((v->unk_490) != 0) {
                    controller_set_action_done(((u8 *)a->parent), 1);
                } else {
                    moby_set_phase(a, 0);
                }
            }
        }
        break;
    case 12:
        if (moby_state_entered(a) != 0) {
            controller_set_action_done(((u8 *)a->parent), 0);
            moby_anim_blend_us(a, 5, 0, (v->unk_47C));
        }
        (v->phase) = 0;
        if (((a->anim_flags) & 2) != 0) {
            moby_set_state(a, 0xD, -1);
        }
        break;
    case 13:
        if (moby_state_entered(a) != 0) {
            controller_set_action_done(((u8 *)a->parent), 0);
            moby_anim_blend_us(a, 6, 0, 0);
        }
        (v->phase) = 0;
        if ((v->unk_490) != 0) {
            moby_set_state(a, 0xE, -1);
        }
        break;
    case 14:
        if (moby_state_entered(a) != 0) {
            controller_set_action_done(((u8 *)a->parent), 0);
            moby_anim_blend_us(a, 7, 0, 0);
        }
        (v->phase) = 0;
        if ((v->unk_490) != 0 && anim_frame_reached_us(28.0f, a) != 0) {
            controller_set_action_done(((u8 *)a->parent), 1);
        }
        break;
    case 16: {
        struct AquatosScriptedActorRecord2 *w;
        f32 f20;
        s32 idx;
        if (moby_state_entered(a) != 0) {
            controller_set_action_done(((u8 *)a->parent), 0);
            controller_queue_line(((u8 *)a->parent), rand_below_us(2) == 0 ? (v->unk_5E8) : (v->unk_5E4));
            (v->timer_5D4) = ((u16)v->unk_47C);
            (v->unk_5D8) = 1.0f / (f32)((s16)v->unk_47C);
            moby_anim_blend_us(a, 9, 0, (v->unk_47C));
        }
        idx = ((struct AquatosSquadVars *)a->parent->parent->pvar)->moby_index;
        (v->phase) = 0;
        FLD(v, vu0_q, 0x530) = *(vu0_q *)D_L08_001DE000_00397F78;
        w = D_L08_001DF21C_00397F78 + (idx << 8);
        if (timer_tick_short_us(&v->timer_5D4) == 0) {
            f20 = (f32)(v->timer_5D4) * (v->unk_5D8);
            vec_rotate_axis_us(&sp10, D_L08_001DE010_00397F78, D_L08_001D9A60, (w->angle));
            vec_add_ba(&sp10, &w->unk_10, &sp10);
            *(vu0_q *)&sp20 = (*(vu0_q *)&a->position);
            math_lerp_vec4_us(&a->position, &sp10, &sp20, f20);
            (a->rotation.z) = lerp_us(angle_add_us((w->angle), DEG_TO_RAD(180.0f)), (a->rotation.z), f20);
        } else {
            vec_rotate_axis_us(&sp10, D_L08_001DE010_00397F78, D_L08_001D9A60, (w->angle));
            vec_add_ab(&sp10, &w->unk_10, &sp10);
            (*(vu0_q *)&a->position) = *(vu0_q *)&sp10;
            (a->rotation.z) = angle_add_us((w->angle), DEG_TO_RAD(180.0f));
        }
        if (((a->anim_flags) & 2) != 0) {
            s32 j = ((struct AquatosSquadVars *)a->parent->parent->pvar)->moby_index;
            if (j != -1) {
                moby_change_to_state_2(D_L08_001DF21C_00397F78 + (j << 8));
            }
            moby_set_state(a, 0x11, -1);
        }
        break;
    }
    case 17: {
        s32 idx;
        if (moby_state_entered(a) != 0) {
            controller_set_action_done(((u8 *)a->parent), 0);
            moby_anim_blend_us(a, 0xA, 0, 0);
        }
        {
            struct AquatosSquadVars *m = (struct MobyClass *)a->parent->parent->pvar;
            (v->phase) = 0;
            (*(vu0_q *)&v->layer.target) = *(vu0_q *)D_L08_001DE000_00397F78;
            idx = m->moby_index;
        }
        if (idx != -1) {
            if (moby_is_in_state_3_aquatos(D_L08_001DF21C_00397F78 + (idx << 8)) != 0) {
                moby_set_state(a, 0x12, -1);
            }
        }
        break;
    }
    case 18:
        if (moby_state_entered(a) != 0) {
            controller_set_action_done(((u8 *)a->parent), 0);
            moby_anim_blend_us(a, 0xB, 0, 3);
        }
        (v->phase) = 0;
        if (anim_frame_reached_us(26.0f, a) != 0) {
            controller_set_action_done(((u8 *)a->parent), 1);
        }
        break;
    }

    if ((a->in_view) != 0) {
        if (vec_distance_squared(D_L08_001E1D40_00397F78, &a->position) < 576.0f) {
            moby_ground_probe(a);
            (a->shadow_range) = 0x16;
        }
    }
    if ((a->state) >= 2) {
        if (timer_tick_short_us(&v->timer_5D6) != 0) {
            if (D_L08_001E13B8_00397F78 == player_bolts_us[2]) {
                if ((f32)D_L08_001E13B8_00397F78 * 0.1f <= (f32)(D_L08_001E13B0_00397F78 - hero_us.health)) {
                    controller_queue_line(((u8 *)a->parent), rand_below_us(2) == 0 ? (v->unk_5DC) : (v->unk_5E0));
                    (v->timer_5D6) = 0x708;
                }
            }
        }
    }
    D_L08_001E13B0_00397F78 = hero_us.health;
    D_L08_001E13B8_00397F78 = player_bolts_us[2];
    *(s32 *)&((struct Moby *)a)->rotation = 0;
    *(s32 *)&((struct Moby *)a)->rotation.y = 0;
    if ((a->state) >= 2) {
        moby_attach_to_joint(a, (v->part), 0, 2);
    }
}
/* localdecomp:end func_L08_00397F78 */
