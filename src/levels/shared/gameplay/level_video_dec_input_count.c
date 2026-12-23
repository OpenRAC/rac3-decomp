#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_004D56A8 */
extern void vi_buf_count();
/* Calls `vi_buf_count` for the video input ring at +0x48 of the video decoder, which counts the
   bytes it holds; the count is left in the return register. */
void level_video_dec_input_count(s32 video_decoder) {
    vi_buf_count(video_decoder + 0x48);
}
/* localdecomp:end func_L01_004D56A8 */

LINKER_REMNANT("asm/levels", func_L01_004D56C8);
