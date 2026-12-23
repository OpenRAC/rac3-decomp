#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_10.h"

/* localdecomp:start func_L10_003B9078 */
extern void moby_anim_blend(u8 *, s32, s32, s32);

/* Blends the armed enemy and its weapon moby to the same animation sequence, unless the body is
   already playing it. */
void armed_walker_anim_blend(u8 *moby, s32 sequence, s32 frame, s32 blend_frames) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    if (*(u8 *)(moby + 0x43) != sequence) {
        moby_anim_blend(moby, sequence, frame, blend_frames);
        moby_anim_blend(*(u8 **)(pvars + 0x2DC), sequence, frame, blend_frames);
    }
}
/* localdecomp:end func_L10_003B9078 */
