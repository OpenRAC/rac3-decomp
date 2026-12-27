#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "pvars/starship_phoenix.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L03_003CF7B0 */
extern u8 item_owned_1e_us[];
extern s32 game_mode_current_splitters;
extern s32 hero_state[];
extern u8 hero_position[];
extern void moby_remove(void *);
extern void phoenix_path_walker_init(struct Moby *);
extern void phoenix_path_walker_take_hit(struct Moby *);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern s32 moby_state_entered(void *);
extern void walker_set_spline_index(void *, s32, s32, s32);
extern s32 timer_tick(void *);
extern s32 points_within_radius(f32, void *, void *);
extern f32 vec3_dot(void *, void *);
extern void walker_follow_spline_index(void *, s32);
extern f32 fast_atan2(f32, f32);
extern void walker_turn_towards(void *, f32);
extern void bolts_drop_level(void *, s32, f32);
extern void skill_point_award(s32);
extern void moby_hit_flash_start_front(void *, void *);
extern void walker_step_in_place(void *);
/* Update of a character that walks a path (removed unless the flag at `item_owned_1e_us` is set). State
   1 walks, turning back and pausing when the hero is within 5 units ahead; state 2 is the
   reaction to being hit, with a color flash. It is hidden while the word at 0x1D6694 is 2 or the
   hero is in state 0x65. */
void phoenix_path_walker_update(struct Moby *moby) {
    struct PhoenixPathWalkerVars *pvars = moby->pvar;
    s32 state;
    f32 to_hero[4];
    s32 direction;
    if (item_owned_1e_us[0] == 0) {
        moby_remove(moby);
        return;
    }
    if (game_mode_current_splitters == 2 || hero_state[0] == 0x65) {
        moby->in_view = 0;
        moby->mode_flags |= 1;
    } else {
        moby->in_view = 1;
        moby->mode_flags &= ~1;
    }
    state = moby->state;
    switch (state) {
    case 0:
        phoenix_path_walker_init(moby);
        moby_set_state(moby, 1, -1);
        if (moby->cur_seq != 2) {
            moby_anim_blend(moby, 2, 0, 10);
        }
        break;
    case 1:
        if (moby_state_entered(moby) != 0) {
            walker_set_spline_index(moby, pvars->spline_index, 1, -1);
        }
        if (timer_tick(&pvars->timer_2C8) != 0) {
            if (points_within_radius(5.0f, &moby->position, hero_position) != 0) {
                vec_sub_ba(to_hero, hero_position, &moby->position);
                if (vec3_dot(to_hero, &pvars->walker.velocity.x) > 0.0f) {
                    direction = -pvars->direction;
                    pvars->direction = direction;
                    walker_set_spline_index(moby, pvars->spline_index, (direction == 1) ? 1 : -1, -1);
                }
                pvars->timer_2C8 = 0x53;
            }
        }
        if (pvars->timer_2C8 != 0) {
            if (moby->cur_seq != 0) {
                moby_anim_blend(moby, 0, 0, 10);
            }
        } else {
            if (moby->cur_seq != 2) {
                moby_anim_blend(moby, 2, 0, 10);
            }
        }
        walker_follow_spline_index(moby, pvars->spline_index);
        walker_turn_towards(moby, fast_atan2(pvars->walker.velocity.x, pvars->walker.velocity.y));
        break;
    case 2:
        if (moby_state_entered(moby) != 0) {
            moby->class_byte = 0;
            pvars->timer_2D0 = (pvars->from_class_47 != 0) ? 0xFA : 0x7D;
            if (moby->cur_seq != 3) {
                moby_anim_blend(moby, 3, 0, 10);
            }
            pvars->unk_2D8 = pvars->unk_2D8 + 1;
            if (pvars->unk_2D8 < 6) {
                bolts_drop_level(moby, 1, 0.0f);
            }
            if (pvars->from_class_47 != 0) {
                skill_point_award(5);
            }
            pvars->pulse.to[0] = 0xFF;
            moby_hit_flash_start_front(moby, &pvars->pulse);
        }
        if (moby->anim_flags & 2) {
            if (moby->class_byte == 0 && pvars->from_class_47 != 0) {
                moby->class_byte = 1;
                if (moby->cur_seq != 1) {
                    moby_anim_blend(moby, 1, 0, 10);
                }
            } else {
                moby_set_state(moby, 1, -1);
            }
        }
        walker_step_in_place(moby);
        break;
    }
    phoenix_path_walker_take_hit(moby);
}
/* localdecomp:end func_L03_003CF7B0 */

/* localdecomp:start func_L03_003CFAE8 */
extern struct MobyHit *damage_queue_get(void *, s32, s32);
extern void moby_colour_pulse_update(void *, void *);

/* Takes a pending hit on the walking character once its hit cooldown at pvars+0x2D0 has run out,
   noting at pvars+0x2D4 whether it came from class 0x47 with the hero not in state 0x15, and
   switches to state 2. Also runs its color pulse. */
void phoenix_path_walker_take_hit(struct Moby *moby) {
    struct PhoenixPathWalkerVars *pvars = moby->pvar;
    struct MobyHit *hit;

    if (timer_tick(&pvars->timer_2D0) != 0) {
        s32 from_class_47;
        hit = damage_queue_get(moby, 0x10000, 0);
        from_class_47 = 0;
        if (hit != 0) {
            struct Moby *attacker = hit->attacker;
            if (attacker != 0 && attacker->oclass == 0x47) {
                from_class_47 = hero_state[0] != 0x15;
            }
        }
        pvars->from_class_47 = from_class_47;
        if (hit != 0) {
            moby_set_state(moby, 2, -1);
        }
    }
    moby->hit = 0xFF;
    moby_colour_pulse_update(moby, &pvars->pulse);
}
/* localdecomp:end func_L03_003CFAE8 */

/* localdecomp:start func_L03_003CFB90 */
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void level_spline_length_get(void *);

/* Sets up the walking character: its walker block's flags and tuning values, speed and turn
   limits, a path direction of 1, and `level_spline_length_get` on the two words at pvars+0x2A0. */
void phoenix_path_walker_init(struct Moby *moby) {
    struct PhoenixPathWalkerVars *pvars = moby->pvar;
    void **p;
    s32 i;

    pvars->walker.flags |= 0x90;
    pvars->walker.radius = 0.3f;
    pvars->walker.step_up = 0.8f;
    pvars->walker.clearance = 0.3f;
    pvars->walker.stop_distance = 0.2f;
    pvars->walker.step_down = 0.8f;
    pvars->walker.max_slope = 1.4835298f;
    pvars->walker.turn_limit = 0.08726646f;
    pvars->walker.gravity = 0.00392f;
    walker_set_params(moby, 0.051200002f, 0.16000001f, 0.015079645f, 0.33510324f);
    pvars->direction = 1;
    p = (void **)&pvars->spline_index;
    i = 1;
    do {
        i--;
        level_spline_length_get(*p);
        p++;
    } while (i >= 0);
}
/* localdecomp:end func_L03_003CFB90 */
