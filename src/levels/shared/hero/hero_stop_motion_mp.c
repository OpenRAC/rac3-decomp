#include "common.h"
#include "names/levels/shared.h"

/* declared by functions of L39_00637D38.c, which this file was cut from */
extern void hero_face_camera_mp(void *);

/* localdecomp:start func_L39_00638458 */
#include "vu0.h"

extern void mp_hero_clear_move_speeds(void *);

/* Stops the multiplayer hero: zeroes his motion vectors and speeds, calling `mp_hero_clear_move_speeds`
   along the way. */
void hero_stop_motion_mp(u8 *ratchet) {
    qzero(ratchet + 0x140);
    mp_hero_clear_move_speeds(ratchet);
    *(s32 *)(ratchet + 0x1A0) = 0;
    *(s32 *)(ratchet + 0xFD4) = 0;
    *(s32 *)(ratchet + 0x1A8) = 0;
    qzero(ratchet + 0x120);
    qzero(ratchet + 0x140);
    qzero(ratchet + 0x150);
    qzero(ratchet + 0x160);
    qzero(ratchet + 0x190);
    qzero(ratchet + 0xC0);
    qzero(ratchet + 0x130);
}
/* localdecomp:end func_L39_00638458 */
