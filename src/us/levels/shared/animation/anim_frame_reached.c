#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L01_0044AF40 */

extern f32 moby_anim_frame_number(struct Moby *moby);

/*
 * Whether the moby's animation passed frame on the last tick (never while it blends), in 1/4096ths
 * of a frame.
 */
s32 anim_frame_reached_us(struct Moby *moby, f32 frame) {
    f32 now;
    f32 last;
    s32 frame_q;
    s32 now_q;
    s32 last_q;

    if (moby->prev_seq != moby->cur_seq) return 0;
    now = moby_anim_frame_number(moby);
    last = now - moby->anim_speed * 0.5f;
    frame_q = (s32)(frame * 4096.0f + 0.5f);
    now_q = (s32)(now * 4096.0f + 0.5f);
    last_q = (s32)(last * 4096.0f + 0.5f);
    if (moby->anim_speed < 0.0f) {
        if (frame_q >= now_q && frame_q < last_q) return 1;
        return 0;
    } else {
        if (now_q >= frame_q && last_q < frame_q) return 1;
        return 0;
    }
}
/* localdecomp:end func_L01_0044AF40 */
