#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/hero_types.h"

typedef unsigned long u64l;


void func_L01_004E0160(JointSpringBytes *);
extern void hero_footstep_sound(s32, s32, s32, s32);
extern struct Hero hero_us;
/* localdecomp:start func_L01_004DD508 */
extern s32 anim_frame_crossed(f32);

/* Checks the hero's current weapon-like value (3, 4 or 20): unless blocked, tests with
 * anim_frame_crossed whether two animation frames were crossed and calls `hero_footstep_sound` for side
 * 0 and side 1. */
void hero_footsteps_update_us(void) {
    s32 selector;

    if (hero_us.state == 2) {
        if (hero_us.state_timer < 15)
            return;
    }

    selector = hero_us.ground_sound_class;

    switch (hero_us.body_moby->cur_seq) {
    case 3:
        if (hero_us.anim_changing != 0)
            return;
        if (anim_frame_crossed(49.5f) != 0)
            hero_footstep_sound(selector, 0, 1, 30);
        if (anim_frame_crossed(17.0f) != 0)
            hero_footstep_sound(selector, 1, 1, 30);
        return;
    case 4:
        if (hero_us.anim_changing != 0)
            return;
        if (anim_frame_crossed(12.5f) != 0)
            hero_footstep_sound(selector, 0, 1, 30);
        if (anim_frame_crossed(1.0f) != 0)
            hero_footstep_sound(selector, 1, 1, 30);
        return;
    case 20:
        if (hero_us.anim_changing != 0)
            return;
        if (anim_frame_crossed(8.0f) != 0)
            hero_footstep_sound(selector, 0, 1, 30);
        if (anim_frame_crossed(21.0f) != 0)
            hero_footstep_sound(selector, 1, 1, 30);
        return;
    }
}
/* localdecomp:end func_L01_004DD508 */
