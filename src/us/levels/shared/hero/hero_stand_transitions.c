#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"
#include "structs/pad.h"
#include "structs/hero.h"


/* localdecomp:start func_L04_0050E6F0 */
extern struct Hero D_1A4BE0;
extern u8 D_1A4D40[];
extern s32 hero_walk_seq4_start_keyframe_marcadia_us;
extern struct Pad *hero_pad_us;

extern void hero_stick_move(s32, f32);
extern s32 pad_button_for_us(s32, s32);
extern s32 hero_change_state_marcadia_us(s32, s32);
extern void hero_anim_set(s32, s32, f32);
extern void hero_queue_sequence(s32, s32);
extern s32 hero_idle_anim(s32);
extern void vec_clamp_length_us(void *, f32);

/* Chooses what the hero does next from the game state (timer, speed, level, flags): queues one of
 * several actions via `hero_change_state_marcadia_us` and `hero_anim_set` with different amounts, or returns
 * without doing anything. */
void hero_stand_transitions_us(void) {
    D_1A4BE0.camera_request = 0;
    hero_stick_move(0, 1.0f);
    if (hero_pad_us->held & pad_button_for_us(8, 0)) {
        hero_change_state_marcadia_us(4, 0);
        hero_anim_set(0xD, 2, -2.0f);
        hero_queue_sequence(3, 0x12);
        return;
    }
    if (0.3f < D_1A4BE0.stick_mag && D_1A4BE0.land_lockout == 0) {
        if (D_1A4BE0.strafe_flag_wade != 0 || D_1A4BE0.wading != 0) {
            hero_change_state_marcadia_us(2, 1);
        } else {
            s32 amount;
            if (!hero_change_state_marcadia_us(2, 0)) return;
            D_1A4BE0.substate = 1;
            amount = 8;
            if (D_1A4BE0.landed_frames > 5) amount = 14;
            hero_anim_set(4, hero_walk_seq4_start_keyframe_marcadia_us, (f32)amount);
            D_1A4BE0.run_start_blending = 1;
        }
        return;
    }
    if ((0.050000004f < D_1A4BE0.forward_speed && D_1A4BE0.landed_frames > 3) || D_1A4BE0.state == 0x10) {
        if (hero_change_state_marcadia_us(3, 0)) {
            hero_anim_set(5, 0, -1.0f);
            vec_clamp_length_us(D_1A4D40, 0.0833333358f);
        }
        return;
    }
    if (D_1A4BE0.landed_frames < 13 && (D_1A4BE0.anim_flags & 2) == 0) return;
    if (!hero_change_state_marcadia_us(0, 0)) return;
    if (hero_idle_anim(0) == 0x4A) {
        hero_anim_set(hero_idle_anim(0), 0, 15.0f);
    } else if (D_1A4BE0.anim_flags & 2) {
        hero_anim_set(hero_idle_anim(0), 0, -2.0f);
    }
}
/* localdecomp:end func_L04_0050E6F0 */
