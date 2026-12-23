#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L32_00348900 */
/* Returns a moby's position in its animation: the value at +4 of the keyframe data, divided by
   16 (probably a frame number), interpolated between the previous and current keyframes by
   anim_time. While blending between sequences, or when the key numbers wrap, it returns one end
   only. */
f32 moby_anim_frame_position(u8 *moby) {
    f32 frame[2];
    f32 blend;
    s32 prev_offset;
    u8 *prev_keyframe;
    u8 *cur_keyframe;
    u8 **keyframes;
    prev_offset = 4;
    if (moby[66] != 0xFF) prev_offset = 0;
    keyframes = (u8 **)(moby + 88);
    blend = *(f32 *)(moby + 68);
    prev_keyframe = *(u8 **)((u8 *)keyframes + prev_offset);
    cur_keyframe = *(u8 **)(moby + 92);
    frame[0] = (f32)*(s16 *)(prev_keyframe + 4) * 0.0625f;
    frame[1] = (f32)*(s16 *)(cur_keyframe + 4) * 0.0625f;
    if (blend == 0.0f) {
        return frame[0];
    }
    if (moby[66] != moby[67]) {
        return frame[1];
    }
    if (moby[64] <= moby[65]) {
        return frame[0] * (1.0f - blend) + frame[1] * blend;
    }
    return frame[1];
}
/* localdecomp:end func_L32_00348900 */
