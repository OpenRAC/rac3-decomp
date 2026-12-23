#include "common.h"
#include "names/levels/shared.h"
#include "vu0.h"

typedef struct { u8 pad[0x10]; f32 x; f32 y; } WalkerMoby;
typedef struct {
    u8 pad[0xDC];
    f32 fDC;
    s16 hE0;
    s16 hE2;
    s16 hE4;
} MobyWalker;

/* localdecomp:start func_L01_0045D218 */
extern s32 walker_frame_step(void *, void *, void *);

/* Calls walker_frame_step with goal and the direction from the moby to it. */
s32 walker_frame_move_to(u8 *moby, u8 *goal) {
    vu0_v4 direction;

    vec_sub_ab(&direction, goal, moby + 0x10);
    return walker_frame_step(moby, goal, &direction);
}
/* localdecomp:end func_L01_0045D218 */
