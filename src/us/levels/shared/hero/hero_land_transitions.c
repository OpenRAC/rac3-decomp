#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "common.h"
#include "structs/pad.h"
extern struct Hero hero_us;
extern void hero_anim_set(s32, s32, f32);

/* localdecomp:start func_L01_00502C58 */
extern void func_L01_004EAA78_00502C58(s32, f32);
extern void hero_queue_sequence(s32, s32);
extern void vec_clamp_length_us(void *, f32);
extern s32 func_L01_004DC0D0_00502C58(s32);
extern s32 hero_land_run_start_keyframe_us;
extern struct Pad *hero_pad_us;
extern s32 pad_button_for_us(s32, s32);
extern void func_L01_004FC518_00502C58(s32, s32);

/* Chooses what follows a landed jump from the buttons, the stick, his ground speed and how long
   ago he landed: state 0x2E, crouch, walk, skid or idle. May leave him in the current state. */
void hero_land_transitions_us(void) {
    hero_us.camera_request = 0;
    if (hero_us.strafe_flag_wade != 0 && 0.00833333377f < hero_us.speed_own_b) {
        func_L01_004FC518_00502C58(0x2E, 1);
        return;
    }
    func_L01_004EAA78_00502C58(0, 1.0f);
    if (hero_pad_us->held & pad_button_for_us(8, 0)) {
        func_L01_004FC518_00502C58(4, 0);
        hero_anim_set(13, 2, -2.0f);
        hero_queue_sequence(3, 18);
        return;
    }
    if (0.3f < hero_us.stick_mag && hero_us.land_lockout == 0) {
        if (hero_us.strafe_flag_wade != 0 || hero_us.wading != 0) {
            func_L01_004FC518_00502C58(2, 1);
            return;
        }
        if (((s32 (*)(s32, s32))func_L01_004FC518_00502C58)(2, 0)) {
            s32 frames = hero_us.landed_frames >= 6 ? 14 : 8;
            hero_us.substate = 1;
            hero_anim_set(4, hero_land_run_start_keyframe_us, frames);
            hero_us.run_start_blending = 1;
        }
        return;
    }
    if ((0.0500000045f < hero_us.forward_speed && hero_us.landed_frames >= 4)
        || hero_us.state == 16) {
        if (((s32 (*)(s32, s32))func_L01_004FC518_00502C58)(3, 0)) {
            hero_anim_set(5, 0, -1.0f);
            vec_clamp_length_us(&hero_us.momentum, 0.0833333358f);
        }
        return;
    }
    if (hero_us.landed_frames < 13 && !(hero_us.anim_flags & 2)) {
        return;
    }
    if (!((s32 (*)(s32, s32))func_L01_004FC518_00502C58)(0, 0)) {
        return;
    }
    if (func_L01_004DC0D0_00502C58(0) == 0x4A) {
        hero_anim_set(func_L01_004DC0D0_00502C58(0), 0, 15.0f);
        return;
    }
    if (hero_us.anim_flags & 2) {
        hero_anim_set(func_L01_004DC0D0_00502C58(0), 0, -2.0f);
    }
}
/* localdecomp:end func_L01_00502C58 */
