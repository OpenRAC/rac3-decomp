#include "common.h"

/* localdecomp:start func_L01_004D56A8 */
extern void func_003B2000();
/* Calls func_003B2000 for the video input ring at +0x48 of the video decoder, which counts the
   bytes it holds; the count is left in the return register. */
void func_L01_004D56A8(s32 video_decoder) {
    func_003B2000(video_decoder + 0x48);
}
/* localdecomp:end func_L01_004D56A8 */

LINKER_REMNANT("asm/levels", func_L01_004D56C8);
