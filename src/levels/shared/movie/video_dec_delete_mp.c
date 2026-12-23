#include "common.h"

/* localdecomp:start func_L39_0060A638 */
void func_00143280(s32);
s32 func_L39_00609FF8(s32);

/* Destroys the video decoder: deletes its input buffer and the MPEG instance. Returns 1. */
s32 func_L39_0060A638(s32 video_dec) {
    func_L39_00609FF8(video_dec + 0x48);
    func_00143280(video_dec);
    return 1;
}
/* localdecomp:end func_L39_0060A638 */
