#include "common.h"

/* localdecomp:start func_L39_005BD300 */
typedef struct { s32 w0; s32 w4; s32 w8; s32 wC; u8 pad[0xC]; } E_005BD300;
extern E_005BD300 D_L39_004840A0[];
/* Ticks the 8 request slots: counts idle frames (up to 10) in free ones, and counts down each
   timer, freeing the slot when it reaches 0. */
void func_L39_005BD300(void) {
    s32 i;
    E_005BD300 *slot;
    for (i = 0; i < 8; i++) {
        slot = &D_L39_004840A0[i];
        if (slot->w0 == 0) {
            slot->wC++;
            if (slot->wC > 10) slot->wC = 10;
        } else {
            slot->wC = 0;
        }
        if (slot->w8 != 0) {
            slot->w8--;
            if (slot->w8 == 0) slot->w0 = 0;
        }
    }
}
/* localdecomp:end func_L39_005BD300 */

/* localdecomp:start func_L39_005BD368 */
typedef struct S_005BD368 {
    s32 f00;
    s32 f04;
    s32 f08;
    s32 f0C;
    s32 f10;
    s32 f14;
    s32 f18;
} S_005BD368;

/* Asks for request slot idx. Returns 2 if it already holds the same request (the timer is
   renewed), 1 if it was free and is now taken, 0 if another request holds it. Probably used for
   on-screen prompts. */
s32 func_L39_005BD368(s32 idx, s32 request, s32 param, s32 frames, s32 unused, s32 extra_a, s32 extra_b) {
    S_005BD368 *slot = (S_005BD368 *)&D_L39_004840A0[idx];

    if (slot->f00 == request && slot->f14 == extra_a && slot->f18 == extra_b && slot->f04 == param) {
        slot->f08 = frames;
        slot->f04 = param;
        slot->f14 = extra_a;
        slot->f18 = extra_b;
        return 2;
    }
    if (slot->f00 == 0) {
        slot->f08 = frames;
        slot->f00 = request;
        slot->f04 = param;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_005BD368 */
