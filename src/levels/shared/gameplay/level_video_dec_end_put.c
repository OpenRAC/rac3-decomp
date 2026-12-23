#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_004D55C0 */
extern void vi_buf_begin_put();
/* Asks the video input ring at +0x48 of the video decoder for its free space; the span pointers
   pass through in the argument registers. */
void level_video_dec_begin_put(s32 video_decoder) {
    vi_buf_begin_put(video_decoder + 0x48);
}
/* localdecomp:end func_L01_004D55C0 */

/* localdecomp:start func_L01_004D55E0 */
extern void vi_buf_end_put();
/* Tells the video input ring at +0x48 of the video decoder how many bytes were written; the
   count passes through in the argument registers. */
void level_video_dec_end_put(s32 video_decoder) {
    vi_buf_end_put(video_decoder + 0x48);
}
/* localdecomp:end func_L01_004D55E0 */
