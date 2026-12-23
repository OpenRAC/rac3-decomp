#include "common.h"

/* localdecomp:start func_L10_003B9078 */
extern void func_003C3A10(u8 *, s32, s32, s32);

/* Blends the armed enemy and its weapon moby to the same animation sequence, unless the body is
   already playing it. */
void func_L10_003B9078(u8 *moby, s32 sequence, s32 frame, s32 blend_frames) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    if (*(u8 *)(moby + 0x43) != sequence) {
        func_003C3A10(moby, sequence, frame, blend_frames);
        func_003C3A10(*(u8 **)(pvars + 0x2DC), sequence, frame, blend_frames);
    }
}
/* localdecomp:end func_L10_003B9078 */
