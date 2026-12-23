#include "common.h"

/* declared by functions of L39_00637D38.c, which this file was cut from */
extern void func_L39_00637E10(void *);

/* localdecomp:start func_L39_00637E10 */
extern void func_L39_00633308(void *, s32, f32, f32, f32);

typedef int Q_00637E10 __attribute__((mode(TI)));

/* Turns the multiplayer hero towards the camera's yaw: makes it his move angle (+0xFD0) with the
   camera's forward row as move vector, runs hero_turn_towards_mp, and counts the frames with no
   turn error left at +0x3FC. Does nothing for a local hero whose camera target has 0x21 at
   +0x86. */
void func_L39_00637E10(void *hero_ptr) {
    u8 *hero = hero_ptr;
    f32 turn_rate;
    f32 turn_error;
    Q_00637E10 forward;

    if (hero[0x1A14] != 0 && *(s16 *)(*(u8 **)(*(u8 **)(hero + 0x2530) + 0x50) + 0x86) == 0x21) {
        return;
    }
    forward = *(Q_00637E10 *)(hero + 0x23C0);
    *(f32 *)(hero + 0xFD0) = *(f32 *)(hero + 0x23B8);
    *(f32 *)(hero + 0xFD4) = *(f32 *)(hero + 0x3EC);
    *(Q_00637E10 *)(hero + 0xFC0) = forward;
    func_L39_00633308(hero, 0, 0.1296f, 0.36f, 0.45378562808f);
    turn_error = *(f32 *)(hero + 0xFD8);
    turn_rate = *(f32 *)(hero + 0xFD4);
    *(f32 *)(hero + 0x41C) = turn_error;
    *(f32 *)(hero + 0x3EC) = turn_rate;
    if (turn_error == 0.0f) {
        *(s32 *)(hero + 0x3FC) = *(s32 *)(hero + 0x3FC) + 1;
    } else {
        *(s32 *)(hero + 0x3FC) = 0;
    }
}
/* localdecomp:end func_L39_00637E10 */
