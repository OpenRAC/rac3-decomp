#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"
#include "pvars/insomniac_museum.h"
#include "structs/moby.h"

#include "vu0.h"
#include "structs/gameplay_types.h"
extern u8 hero_position_us[];
extern f32 vec_distance_xy_us(void *, void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);

/* localdecomp:start func_L24_00358600 */
extern f32 D_L24_001DD630_00358600;
extern f32 D_L24_001DD62C_00358600;
extern f32 D_L24_001DD64C_00358600;
extern f32 D_L24_001DD648_00358600;
extern f32 D_L24_001DD5FC_00358600;
extern f32 D_L24_001DD614_00358600;
extern f32 hover_enemy_tilt_limit_inverse_us;
extern s32 hover_enemy_recover_delay_max_us;
extern s32 hover_enemy_mode_delay_max_us;
extern s32 hover_enemy_calm_delay_min_us;
extern s32 hover_enemy_attack_delay_min_us;
extern s32 hover_enemy_charge_time_us;
__asm__(".extern D_L24_001DD630_00358600, 4");
__asm__(".extern D_L24_001DD62C_00358600, 4");
__asm__(".extern D_L24_001DD64C_00358600, 4");
__asm__(".extern D_L24_001DD648_00358600, 4");
__asm__(".extern D_L24_001DD5FC_00358600, 4");
__asm__(".extern D_L24_001DD614_00358600, 4");
__asm__(".extern D_L24_001DD678, 4");
__asm__(".extern D_L24_001DD67C, 4");
__asm__(".extern D_L24_001DD680, 4");
__asm__(".extern D_L24_001DD684, 4");
__asm__(".extern D_L24_001DD688, 4");
__asm__(".extern D_L24_001DD68C, 4");
extern u8 museum_up_vector_us[] __attribute__((section(".sdata")));
extern void hover_enemy_end_charge(void *, s32);
extern void hover_enemy_try_change_mode(void *);
extern void hover_enemy_common_update_us(struct Moby *);
extern s32 hover_enemy_can_see_target(struct Moby *);
extern s32 timer_tick_short_us(void *);
extern s32 rand_int_us(s32, s32);
extern s32 rand_below_us(s32);
extern f32 rand_range_us(f32, f32);
extern s32 moby_substate_entered(void *);
extern s32 enemy_knockback_update(void *, void *);
extern void flying_enemy_report_killed(s32);
extern void death_list_add(void *, s32, s32);
extern s32 anim_frame_reached_us(void *, f32);
extern f32 moby_anim_frame_number(void *);
extern s32 mover_step(void *, void *, void *, f32);
extern void mover_stop_and_fall(void *, void *);
extern void hover_enemy_enter_mode(void *, s32);
extern s32 pick_random_reachable_point(void *);
extern s32 museum_enemy_set_state_us(void *, s32, s32);
extern void hover_enemy_steer_by_anim_frame(void *, s32);
extern s32 hover_enemy_charge_step_us(void *);
extern f32 vec3_dot_us(void *, void *);
extern f32 fast_asin_us(f32);
extern void start_five_frame_turn_us(void *, f32);
extern void vec_set_length_us(void *, void *, f32);

/* Per-frame behavior update of a hovering enemy: picks a new behavior as its timers and target
   sighting change, then runs the current state, covering wandering, aiming, a flying charge at
   the hero and recovery. */
void hover_enemy_update_us(struct Moby *obj)
{
    struct HoverEnemyVars *v = obj->pvar;
    HoverEnemyTargetPvarsUs *sv = (HoverEnemyTargetPvarsUs *)v;
    s32 st;
    s32 r;
    f32 d[4] __attribute__((aligned(16)));
    f32 *o;

    hover_enemy_common_update_us(obj);
    st = obj->behavior;
    switch (st) {
    case 1:
        if (v->unk_199 != 0 && v->unk_198 != 2) {
            v->unk_198 = 2;
            r = rand_int_us(0, hover_enemy_mode_delay_max_us);
            v->unk_199 = 0;
            v->unk_194 = r;
        }
        if (hover_enemy_can_see_target(obj) != 0 && timer_tick_short_us(v->unk_222) != 0 && v->unk_198 != 2) {
            v->unk_198 = 2;
            r = rand_int_us(0, hover_enemy_mode_delay_max_us);
            v->unk_194 = r;
        }
        break;
    case 2:
        if (moby_substate_entered(obj) != 0) {
            v->unk_198 = 1;
            r = rand_int_us(0, hover_enemy_mode_delay_max_us);
            v->unk_194 = hover_enemy_calm_delay_min_us + r;
        }
        if (hover_enemy_can_see_target(obj) != 0 && timer_tick_short_us(v->unk_226) != 0 && v->unk_198 != 3) {
            v->unk_198 = 3;
            r = rand_int_us(0, hover_enemy_mode_delay_max_us);
            v->unk_194 = r;
        }
        break;
    case 3:
        if (hover_enemy_can_see_target(obj) == 0 && v->unk_198 != 2) {
            hover_enemy_end_charge(obj, 0);
            v->unk_198 = 2;
            r = rand_int_us(0, hover_enemy_mode_delay_max_us);
            v->unk_194 = r;
        }
        break;
    case 4:
        if (moby_substate_entered(obj) != 0) {
            v->unk_198 = st;
        }
        r = enemy_knockback_update(obj, &v->reaction.pulse.timer);
        if (r & 1) {
            flying_enemy_report_killed((s32)obj);
            death_list_add(obj, 0, 0);
            return;
        }
        if (r & 2) {
            if (v->target_info.valid == 1 && hover_enemy_can_see_target(obj) != 0) {
                v->unk_198 = 3;
            } else {
                v->unk_198 = 2;
            }
            r = rand_int_us(0, hover_enemy_recover_delay_max_us);
            v->unk_194 = r;
        }
        break;
    }
    hover_enemy_try_change_mode(obj);
    switch (obj->state) {
    case 1:
        if (anim_frame_reached_us(obj, 29.0f) != 0) {
            hover_enemy_enter_mode(obj, 1);
            return;
        }
        break;
    case 2:
        if (anim_frame_reached_us(obj, 89.0f) != 0) {
            hover_enemy_enter_mode(obj, 1);
            return;
        }
        break;
    case 3:
        if ((mover_step(&v->mover, obj, &v->target_160, -9999999827968.0f) & 0xA) != 0) {
            *(vu0_q *)&v->target_160 = *(vu0_q *)&v->position;
            sv->unk_160 += rand_range_us(-D_L24_001DD630_00358600, D_L24_001DD630_00358600);
            sv->unk_164 += rand_range_us(-D_L24_001DD630_00358600, D_L24_001DD630_00358600);
        }
        if (vec_distance_xy_us(&obj->position, &v->target_160) < D_L24_001DD62C_00358600) {
            hover_enemy_enter_mode(obj, 1);
            return;
        }
        break;
    case 4:
        if ((mover_step(&v->mover, obj, &v->target_160, -9999999827968.0f) & 0xA) != 0) {
            *(vu0_q *)&v->target_160 = *(vu0_q *)&v->position;
            sv->unk_160 += rand_range_us(-D_L24_001DD64C_00358600, D_L24_001DD64C_00358600);
            sv->unk_164 += rand_range_us(-D_L24_001DD64C_00358600, D_L24_001DD64C_00358600);
        }
        if (vec_distance_xy_us(&obj->position, &v->target_160) < D_L24_001DD648_00358600) {
            hover_enemy_enter_mode(obj, 1);
            return;
        }
        break;
    case 5:
        if (anim_frame_reached_us(obj, 89.0f) != 0) {
            hover_enemy_enter_mode(obj, 2);
            return;
        }
        break;
    case 6:
        if (anim_frame_reached_us(obj, 23.0f) != 0) {
            mover_stop_and_fall(&v->mover, obj);
            if (timer_tick_short_us(&v->timer) == 0) {
                return;
            }
            if (rand_below_us(2) != 0) {
                if (pick_random_reachable_point(obj) == 0) {
                    museum_enemy_set_state_us(obj, 4, 2);
                    return;
                }
                r = rand_int_us(0, hover_enemy_mode_delay_max_us);
                v->timer = hover_enemy_attack_delay_min_us + r;
                break;
            }
            hover_enemy_enter_mode(obj, 2);
            return;
        }
        hover_enemy_steer_by_anim_frame(obj, (s32)(&v->target_160));
        return;
    case 7:
        if (moby_anim_frame_number(obj) < 8.0f || 23.0f <= moby_anim_frame_number(obj)) {
            v->target_160 = v->target_info.position;
            if (vec_distance_xy_us(hero_position_us, &obj->position) < D_L24_001DD5FC_00358600) {
                museum_enemy_set_state_us(obj, 8, 3);
            }
        }
        hover_enemy_steer_by_anim_frame(obj, (s32)(&v->target_160));
        return;
    case 8:
        if (anim_frame_reached_us(obj, 25.0f) != 0) {
            vec_sub_ba(d, hero_position_us, &obj->position);
            d[2] = 0.0f;
            vec_set_length_us(d, d, D_L24_001DD614_00358600);
            o = (f32 *)v->unk_1B0;
            o[0] = d[0];
            o[1] = d[1];
            o[2] = d[2];
            vec_add_ab(&v->target_160, &obj->position, d);
            v->timer = hover_enemy_charge_time_us;
            museum_enemy_set_state_us(obj, 9, 3);
        }
        mover_step(&v->mover, obj, &v->target_info.position, -9999999827968.0f);
        return;
    case 9:
        if (timer_tick_short_us(&v->timer) == 0) {
            f32 q;
            f32 lim;
            if (hover_enemy_charge_step_us(obj) != 0) {
                return;
            }
            q = fast_asin_us(vec3_dot_us(&obj->matrix[2], museum_up_vector_us));
            lim = 1.0f / hover_enemy_tilt_limit_inverse_us;
            if (1.5707964f - q < lim) {
                start_five_frame_turn_us(obj, 1.5707964f - q);
                museum_enemy_set_state_us(obj, 0xB, 3);
                return;
            }
            start_five_frame_turn_us(obj, 1.5707964f - q);
            museum_enemy_set_state_us(obj, 0xB, 3);
            qzero(&v->mover);
            return;
        }
        start_five_frame_turn_us(obj, 1.5707964f - fast_asin_us(vec3_dot_us(&obj->matrix[2], museum_up_vector_us)));
        museum_enemy_set_state_us(obj, 0xB, 3);
        mover_stop_and_fall(&v->mover, obj);
        return;
    case 10:
    case 11: {
        s32 f = 0;
        if (v->timer != 0) {
            f = 1;
            if (obj->prev_seq == obj->cur_seq) {
                if (6.5f < moby_anim_frame_number(obj)) {
                    hover_enemy_charge_step_us(obj);
                    if (timer_tick_short_us(&v->timer) != 0) {
                        obj->mode_flags = obj->mode_flags & 0xFEFF;
                    }
                }
            }
        }
        if (anim_frame_reached_us(obj, 29.0f) != 0) {
            museum_enemy_set_state_us(obj, 7, 3);
        }
        if (f != 0) {
            return;
        }
        mover_step(&v->mover, obj, &v->target_info.position, -9999999827968.0f);
        return;
    }
    case 12:
        if (obj->anim_flags & 2) {
            obj->anim_speed = 1.0f;
            if (obj->cur_seq != 5) {
                moby_anim_blend_us(obj, 5, 0, 3);
            }
            moby_set_state(obj, 0xD, -1);
        }
        break;
    case 13:
    case 14:
        break;
    }
}
/* localdecomp:end func_L24_00358600 */
