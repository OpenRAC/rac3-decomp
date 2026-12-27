#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "pvars/starship_phoenix.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `phoenix_path_walker_update`. Constants changed from PAL to NTSC-U: 83 -> 100;
 * 125 -> 150; 250 -> 300.
 */
#include "vu0.h"

/* localdecomp:start func_L03_003CD780 */
extern u8 item_owned_1e_us[];
extern s32 D_L03_001D6694_003CD780;
extern s32 hero_state_us[];
extern u8 hero_position_us[];
extern void moby_remove_us(void *);
extern void phoenix_path_walker_init_us(struct Moby *);
extern void phoenix_path_walker_take_hit(struct Moby *);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern s32 moby_state_entered(void *);
extern void walker_set_spline_index(void *, s32, s32, s32);
extern s32 timer_tick_us(void *);
extern s32 points_within_radius(f32, void *, void *);
extern f32 vec3_dot_us(void *, void *);
extern void walker_follow_spline_index(void *, s32);
extern f32 fast_atan2_us(f32, f32);
extern void walker_turn_towards(void *, f32);
extern void bolts_drop_level(void *, s32, f32);
extern void skill_point_award(s32);
extern void func_003BF4F8(void *, void *);
extern void walker_step_in_place(void *);

/* Per-frame update for a moby with a state machine: removes itself when a global flag is clear,
 * toggles visibility, then switches on its state to wander, turn toward the hero and play
 * animations. */
void phoenix_path_walker_update_us(struct Moby *a0) {
    struct PhoenixPathWalkerVars *q = a0->pvar;
    s32 st;
    f32 d[4];
    s32 t;
    if (item_owned_1e_us[0] == 0) {
        moby_remove_us(a0);
        return;
    }
    if (D_L03_001D6694_003CD780 == 2 || hero_state_us[0] == 0x65) {
        a0->in_view = 0;
        a0->mode_flags |= 1;
    } else {
        a0->in_view = 1;
        a0->mode_flags &= ~1;
    }
    st = a0->state;
    switch (st) {
    case 0:
        phoenix_path_walker_init_us(a0);
        moby_set_state(a0, 1, -1);
        if (a0->cur_seq != 2) {
            moby_anim_blend_us(a0, 2, 0, 10);
        }
        break;
    case 1:
        if (moby_state_entered(a0) != 0) {
            walker_set_spline_index(a0, q->spline_index, 1, -1);
        }
        if (timer_tick_us(&q->timer_2C8) != 0) {
            if (points_within_radius(5.0f, &a0->position, hero_position_us) != 0) {
                vec_sub_ba(d, hero_position_us, &a0->position);
                if (vec3_dot_us(d, &q->walker.velocity.x) > 0.0f) {
                    t = -q->direction;
                    q->direction = t;
                    walker_set_spline_index(a0, q->spline_index, (t == 1) ? 1 : -1, -1);
                }
                q->timer_2C8 = 0x64;
            }
        }
        if (q->timer_2C8 != 0) {
            if (a0->cur_seq != 0) {
                moby_anim_blend_us(a0, 0, 0, 10);
            }
        } else {
            if (a0->cur_seq != 2) {
                moby_anim_blend_us(a0, 2, 0, 10);
            }
        }
        walker_follow_spline_index(a0, q->spline_index);
        walker_turn_towards(a0, fast_atan2_us(q->walker.velocity.x, q->walker.velocity.y));
        break;
    case 2:
        if (moby_state_entered(a0) != 0) {
            a0->class_byte = 0;
            q->timer_2D0 = (q->from_class_47 != 0) ? 0x12C : 0x96;
            if (a0->cur_seq != 3) {
                moby_anim_blend_us(a0, 3, 0, 10);
            }
            q->unk_2D8 = q->unk_2D8 + 1;
            if (q->unk_2D8 < 6) {
                bolts_drop_level(a0, 1, 0.0f);
            }
            if (q->from_class_47 != 0) {
                skill_point_award(5);
            }
            q->pulse.to[0] = 0xFF;
            func_003BF4F8(a0, &q->pulse);
        }
        if (a0->anim_flags & 2) {
            if (a0->class_byte == 0 && q->from_class_47 != 0) {
                a0->class_byte = 1;
                if (a0->cur_seq != 1) {
                    moby_anim_blend_us(a0, 1, 0, 10);
                }
            } else {
                moby_set_state(a0, 1, -1);
            }
        }
        walker_step_in_place(a0);
        break;
    }
    phoenix_path_walker_take_hit(a0);
}
/* localdecomp:end func_L03_003CD780 */
