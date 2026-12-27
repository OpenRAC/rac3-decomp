#include "common.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L32_00348900 */
/* Returns a moby's position in its animation: the value at +4 of the keyframe data, divided by
   16 (probably a frame number), interpolated between the previous and current keyframes by
   anim_time. While blending between sequences, or when the key numbers wrap, it returns one end
   only. */
f32 moby_anim_frame_position(struct Moby *moby) {
    f32 frame[2];
    f32 blend;
    s32 prev_offset;
    u8 *prev_keyframe;
    u8 *cur_keyframe;
    u8 **keyframes;
    prev_offset = 4;
    if (moby->prev_seq != 0xFF) prev_offset = 0;
    keyframes = (u8 **)&moby->prev_keyframe;
    blend = moby->anim_time;
    prev_keyframe = *(u8 **)((u8 *)keyframes + prev_offset);
    cur_keyframe = moby->cur_keyframe;
    frame[0] = (f32)*(s16 *)&((struct MobyKeyframe *)prev_keyframe)->time_stamp * 0.0625f;
    frame[1] = (f32)*(s16 *)&((struct MobyKeyframe *)cur_keyframe)->time_stamp * 0.0625f;
    if (blend == 0.0f) {
        return frame[0];
    }
    if (moby->prev_seq != moby->cur_seq) {
        return frame[1];
    }
    if (moby->prev_key <= moby->cur_key) {
        return frame[0] * (1.0f - blend) + frame[1] * blend;
    }
    return frame[1];
}
/* localdecomp:end func_L32_00348900 */
