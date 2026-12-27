#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"

#include "vu0.h"
void arena_beam_enemy_set_state_us(void *, s32);
void arena_beam_enemy_set_state_us(void *, s32);

/* localdecomp:start func_L07_003A9210 */

/* Puts the beam enemy into a state: picks the animation, walking speed and timers that go with
   it. State 9 chooses at random which of the two arms fires. */
void arena_beam_enemy_set_state_us(void *moby, s32 state) {
    extern void moby_anim_blend_us(void *, s32, s32, s32);
    extern s32 rand_below_us(s32);
    extern void class_sound_play(s32, s32, void *, s32);
    extern void arena_beam_enemy_pick_aim(struct Moby *);
    extern void moby_set_state(void *, s32, s32);
    struct Moby *obj = moby;
    struct ArenaBeamEnemyL07Vars *s = obj->pvar;

    switch (state) {
    case 1:
        break;
    case 2:
        if (obj->cur_seq != 0) {
            moby_anim_blend_us(obj, 0, 0, 0);
        }
        break;
    case 4:
        if (obj->cur_seq != 4) {
            moby_anim_blend_us(obj, 4, 0, 5);
        }
        s->walker.accel = 6.5f / 60.0f / 60.0f;
        s->walker.max_speed = 6.5f * 0.016666668f;
        s->walker.brake = 6.5f / 60.0f / 60.0f;
        obj->mode_flags |= 0x5000;
        break;
    case 6:
        s->walker.flags &= ~0x10;
        if (obj->cur_seq != 3) {
            moby_anim_blend_us(obj, 3, 0, 5);
        }
        break;
    case 7:
        s->walker.flags &= ~0x10;
        s->walker.accel = 6.5f / 60.0f / 60.0f;
        s->walker.brake = 6.5f / 60.0f / 60.0f;
        s->walker.max_speed = 6.5f * 0.016666668f;
        if (obj->cur_seq != 4) {
            moby_anim_blend_us(obj, 4, 0, 5);
        }
        break;
    case 8:
        s->walker.flags |= 0x10;
        s->walker.accel = 3.5f / 60.0f / 60.0f;
        s->walker.brake = 3.5f / 60.0f / 60.0f;
        s->walker.max_speed = 3.5f * 0.016666668f;
        if (obj->cur_seq != 3) {
            moby_anim_blend_us(obj, 3, 0, 5);
        }
        break;
    case 9:
        s->beam_hit_hero = 0;
        s->beam_extent = 0;
        s->beam_scroll = 0;
        if (rand_below_us(2) != 0) {
            s->firing_arm = 0;
            if (obj->cur_seq != 5) {
                moby_anim_blend_us(obj, 5, 0, 3);
            }
        } else {
            s->firing_arm = 1;
            if (obj->cur_seq != 9) {
                moby_anim_blend_us(obj, 9, 0, 3);
            }
        }
        break;
    case 10:
        class_sound_play(2, 0, obj, 0x19BD);
        s->attack_timer = 0x2D;
        if (s->firing_arm == 0) {
            if (obj->cur_seq != 6) {
                moby_anim_blend_us(obj, 6, 0, 3);
            }
        } else {
            if (obj->cur_seq != 0xA) {
                moby_anim_blend_us(obj, 0xA, 0, 3);
            }
        }
        break;
    case 11:
        arena_beam_enemy_pick_aim(obj);
        s->attack_timer = 0x2D;
        if (s->firing_arm == 0) {
            if (obj->cur_seq != 7) {
                moby_anim_blend_us(obj, 7, 0, 3);
            }
        } else {
            if (obj->cur_seq != 0xB) {
                moby_anim_blend_us(obj, 0xB, 0, 3);
            }
        }
        break;
    case 12:
        s->walker.flags |= 0x10;
        if (s->firing_arm == 0) {
            if (obj->cur_seq != 8) {
                moby_anim_blend_us(obj, 8, 0, 3);
            }
        } else {
            if (obj->cur_seq != 0xC) {
                moby_anim_blend_us(obj, 0xC, 0, 3);
            }
        }
        break;
    case 13:
        if (obj->cur_seq != 0xE) {
            moby_anim_blend_us(obj, 0xE, 0, 3);
        }
        break;
    case 14:
        s->walker.flags |= 0x10;
        s->walker.accel = 3.5f / 60.0f / 60.0f;
        s->walker.brake = 3.5f / 60.0f / 60.0f;
        s->walker.max_speed = 3.5f * 0.016666668f;
        if (obj->cur_seq != 3) {
            moby_anim_blend_us(obj, 3, 0, 5);
        }
        break;
    }
    moby_set_state(obj, state, -1);
}
/* localdecomp:end func_L07_003A9210 */
