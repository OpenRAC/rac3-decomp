#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/hero/hero_stand_transitions.h"
#include "structs/hero.h"
#include "structs/pad.h"


/* localdecomp:start func_L04_00512970 */
extern struct Hero hero;
extern u8 D_1A4D40[];
extern s32 hero_walk_seq4_start_keyframe_marcadia;
extern struct Pad *hero_pad;

extern void hero_stick_move(s32, f32);
extern s32 pad_button_for(s32, s32);
extern s32 hero_change_state_marcadia(s32, s32);
extern void hero_anim_set(s32, s32, f32);
extern void hero_queue_sequence(s32, s32);
extern s32 hero_idle_anim(s32);
extern void vec_clamp_length(void *, f32);

/* Ground movement checks for the standing hero: changes to the state for a button press, stick
   movement or sliding speed, and otherwise picks the idle state and animation. */
void hero_stand_transitions(void) {
    hero.camera_request = 0;
    hero_stick_move(0, 1.0f);
    if (hero_pad->held & pad_button_for(8, 0)) {
        hero_change_state_marcadia(4, 0);
        hero_anim_set(0xD, 2, -2.0f);
        hero_queue_sequence(3, 0x12);
        return;
    }
    if (0.3f < hero.stick_mag && hero.land_lockout == 0) {
        if (hero.strafe_flag_wade != 0 || hero.wading != 0) {
            hero_change_state_marcadia(2, 1);
        } else {
            s32 blend_frames;
            if (!hero_change_state_marcadia(2, 0)) return;
            hero.substate = 1;
            blend_frames = 7;
            if (hero.landed_frames > 4) blend_frames = 12;
            hero_anim_set(4, hero_walk_seq4_start_keyframe_marcadia, (f32)blend_frames);
            hero.run_start_blending = 1;
        }
        return;
    }
    if ((0.060000002f < hero.forward_speed && hero.landed_frames > 2) || hero.state == 0x10) {
        if (hero_change_state_marcadia(3, 0)) {
            hero_anim_set(5, 0, -1.0f);
            vec_clamp_length(D_1A4D40, 0.10000001f);
        }
        return;
    }
    if (hero.landed_frames < 11 && (hero.anim_flags & 2) == 0) return;
    if (!hero_change_state_marcadia(0, 0)) return;
    if (hero_idle_anim(0) == 0x4A) {
        hero_anim_set(hero_idle_anim(0), 0, 12.0f);
    } else if (hero.anim_flags & 2) {
        hero_anim_set(hero_idle_anim(0), 0, -2.0f);
    }
}
/* localdecomp:end func_L04_00512970 */
