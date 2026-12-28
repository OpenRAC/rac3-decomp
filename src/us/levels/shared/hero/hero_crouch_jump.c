#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/pad.h"

extern struct Hero hero_us;
extern s32 hero_item_in_slot(s32 slot);

/* localdecomp:start func_L01_00502ED8 */
extern struct Pad *hero_pad_us;      /* a sized extern with no hint: Ps2EeAs reads it with `lui` */
extern u8 heli_pack_owned_us[];
extern s32 hero_flip_window_us(void);
extern s32 pad_button_for_us(s32, s32);
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern s32 pad_pressed_together(s32, s32, s32, s32, s32);
extern s32 hero_item_in_slot(s32);
extern void hero_change_state_us(s32, s32);

/*
 * X from a crouch (or a jump's first frames) starts a jump; the back item says which. The flip and
 * the back-item jumps share one state change (`change`); the standing jump (state 7) has its own,
 * called as the value-returning function it is. With both calls of one type the compiler merges
 * the two tails into one, which retail does not have.
 */
s32 hero_crouch_jump_us(void) {
    s32 state;
    s32 window;
    u32 r1;
    s32 item;

    if (hero_us.state == 14) {
        return 0;
    }
    window = hero_flip_window_us();
    r1 = pad_button_for_us(8, 0);
    if (!((hero_pad_us->held & r1) != 0 && window > 0
          && pad_pressed_together(pad_button_for_us(64, 0), 0x1F000, window + 5, window, 0) != 0)) {
        goto rest;
    }
    state = 11;
change:
    hero_change_state_us(state, 1);
    return 1;
rest:
    if (hero_us.state_timer < 7) {
        return 0;
    }
    if (pad_pressed_within(pad_button_for_us(64, 0), 9, 0, 0) == 0) {
        return 0;
    }
    item = hero_item_in_slot(3);
    if (item == 2 && heli_pack_owned_us[0] != 0 && hero_us.pack_moves_locked == 0) {
        if ((2.5f < hero_us.wall_height || hero_us.wall_normal_pitch < DEG_TO_RAD(45.0f))
            && 0.7f < hero_us.stick_mag
            && 0.015000001f < hero_us.forward_speed) {
            state = 10;
            goto change;
        }
    }
    item = hero_item_in_slot(3);
    if (item == 3 && hero_us.pack_moves_locked == 0) {
        if (0.7f < hero_us.stick_mag
            && (2.5f < hero_us.wall_height || hero_us.unk_2A4[0] != 0)
            && 0.015000001f < hero_us.forward_speed) {
            if (hero_us.thruster_wait != 0) {
                return 1;
            }
            state = 16;
            goto change;
        }
    }
    item = hero_item_in_slot(3);
    if (item == 3 && hero_us.pack_moves_locked == 0) {
        state = 13;
        goto change;
    }
    item = hero_item_in_slot(3);
    if (item == 2 && hero_us.pack_moves_locked == 0 && heli_pack_owned_us[0] != 0) {
        state = 15;
        goto change;
    }
    ((s32 (*)(s32, s32))hero_change_state_us)(7, 1);
    return 1;
}
/* localdecomp:end func_L01_00502ED8 */
