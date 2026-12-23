#include "common.h"
#include "names/levels/shared.h"

/* declared by functions of L39_00637D38.c, which this file was cut from */
extern void hero_face_camera_mp(void *);

/* localdecomp:start func_L39_00637E10 */
extern void hero_turn_towards_mp(void *, s32, f32, f32, f32);

typedef int Q_00637E10 __attribute__((mode(TI)));

/* Turns the multiplayer hero towards the camera's yaw: makes it his move angle (+0xFD0) with the
   camera's forward row as move vector, runs hero_turn_towards_mp, and counts the frames with no
   turn error left at +0x3FC. Does nothing for a local hero whose camera target has 0x21 at
   +0x86. */
void hero_face_camera_mp(void *hero_ptr) {
    u8 *ratchet = hero_ptr;
    f32 turn_rate;
    f32 turn_error;
    Q_00637E10 forward;

    if (ratchet[0x1A14] != 0 && *(s16 *)(*(u8 **)(*(u8 **)(ratchet + 0x2530) + 0x50) + 0x86) == 0x21) {
        return;
    }
    forward = *(Q_00637E10 *)(ratchet + 0x23C0);
    *(f32 *)(ratchet + 0xFD0) = *(f32 *)(ratchet + 0x23B8);
    *(f32 *)(ratchet + 0xFD4) = *(f32 *)(ratchet + 0x3EC);
    *(Q_00637E10 *)(ratchet + 0xFC0) = forward;
    hero_turn_towards_mp(ratchet, 0, 0.1296f, 0.36f, 0.45378562808f);
    turn_error = *(f32 *)(ratchet + 0xFD8);
    turn_rate = *(f32 *)(ratchet + 0xFD4);
    *(f32 *)(ratchet + 0x41C) = turn_error;
    *(f32 *)(ratchet + 0x3EC) = turn_rate;
    if (turn_error == 0.0f) {
        *(s32 *)(ratchet + 0x3FC) = *(s32 *)(ratchet + 0x3FC) + 1;
    } else {
        *(s32 *)(ratchet + 0x3FC) = 0;
    }
}
/* localdecomp:end func_L39_00637E10 */
