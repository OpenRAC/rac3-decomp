#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_00506E30 (src/levels/shared/L01_005063E8.c) */
typedef struct {
    u8 pad0[0x1A0];
    u32 held;                       
    s32 pressed;                    
    u8 pad1A8[0x1B8 - 0x1A8];
    s32 released;                   
} HeroPad;
extern u8 hero_us[];
extern u8 hero_us[];
extern s32 hero_item_in_slot(s32 slot);

/* localdecomp:start func_L01_00502ED8 */
typedef struct {
    u8 pad0[0x178];
    f32 ground_speed;              /* 0x178: the speed the crouch jumps test (not named in hero.h) */
    u8 pad17C[0x1B8 - 0x17C];
    s32 state_timer;               /* 0x1B8: frames since the state began */
    u8 pad1BC[0x1E4 - 0x1BC];
    s16 thruster_wait;             /* 0x1E4: non-zero keeps the thruster dash from starting */
    u8 pad1E6[0x298 - 0x1E6];
    f32 f298;                      /* 0x298 */
    u8 pad29C[0x2A0 - 0x29C];
    f32 f2A0;                      /* 0x2A0 */
    u8 f2A4;                       /* 0x2A4: flag for the thruster dash */
    u8 pad2A5[0x25C4 - 0x2A5];
    s32 state;                     /* 0x25C4 */
    u8 pad25C8[0x2838 - 0x25C8];
    f32 stick_mag;                 /* 0x2838 */
    u8 pad283C[0x2884 - 0x283C];
    s16 unk_2884;                  /* 0x2884: must be 0 for the back-item jumps */
} HeroCrouchJump;
extern u8 hero_us[];
extern HeroPad *hero_pad_us;      /* a sized extern with no hint: Ps2EeAs reads it with `lui` */
extern u8 heli_pack_owned_us[];
extern s32 hero_flip_window_us(void);
extern s32 func_0039E928(s32, s32);
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern s32 pad_pressed_together(s32, s32, s32, s32, s32);
extern s32 hero_item_in_slot(s32);
extern void hero_change_state_us(s32, s32);

/* hero_crouch_jump: X from a crouch (or a jump's first frames) starts a jump; the back item
   says which. The flip and the back-item jumps share one state change (`change`); the standing
   jump (state 7) has its own, called as the value-returning function it is. With both calls of
   one type the compiler merges the two tails into one, which retail does not have. */
s32 hero_crouch_jump_us(void) {
    s32 state;
    s32 window;
    u32 r1;
    s32 item;

    if (((HeroCrouchJump *)hero_us)->state == 14) {
        return 0;
    }
    window = hero_flip_window_us();
    r1 = func_0039E928(8, 0);
    if (!((hero_pad_us->held & r1) != 0 && window > 0
          && pad_pressed_together(func_0039E928(64, 0), 0x1F000, window + 5, window, 0) != 0)) {
        goto rest;
    }
    state = 11;
change:
    hero_change_state_us(state, 1);
    return 1;
rest:
    if (((HeroCrouchJump *)hero_us)->state_timer < 7) {
        return 0;
    }
    if (pad_pressed_within(func_0039E928(64, 0), 9, 0, 0) == 0) {
        return 0;
    }
    item = hero_item_in_slot(3);
    if (item == 2 && heli_pack_owned_us[0] != 0 && ((HeroCrouchJump *)hero_us)->unk_2884 == 0) {
        if ((2.5f < ((HeroCrouchJump *)hero_us)->f298 || ((HeroCrouchJump *)hero_us)->f2A0 < 0.78539819f)
            && 0.7f < ((HeroCrouchJump *)hero_us)->stick_mag
            && 0.015000001f < ((HeroCrouchJump *)hero_us)->ground_speed) {
            state = 10;
            goto change;
        }
    }
    item = hero_item_in_slot(3);
    if (item == 3 && ((HeroCrouchJump *)hero_us)->unk_2884 == 0) {
        if (0.7f < ((HeroCrouchJump *)hero_us)->stick_mag
            && (2.5f < ((HeroCrouchJump *)hero_us)->f298 || ((HeroCrouchJump *)hero_us)->f2A4 != 0)
            && 0.015000001f < ((HeroCrouchJump *)hero_us)->ground_speed) {
            if (((HeroCrouchJump *)hero_us)->thruster_wait != 0) {
                return 1;
            }
            state = 16;
            goto change;
        }
    }
    item = hero_item_in_slot(3);
    if (item == 3 && ((HeroCrouchJump *)hero_us)->unk_2884 == 0) {
        state = 13;
        goto change;
    }
    item = hero_item_in_slot(3);
    if (item == 2 && ((HeroCrouchJump *)hero_us)->unk_2884 == 0 && heli_pack_owned_us[0] != 0) {
        state = 15;
        goto change;
    }
    ((s32 (*)(s32, s32))hero_change_state_us)(7, 1);
    return 1;
}
/* localdecomp:end func_L01_00502ED8 */
