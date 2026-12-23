#include "common.h"

/* localdecomp:start func_L01_004D55C0 */
extern void func_003B1858();
/* Asks the video input ring at +0x48 of the video decoder for its free space; the span pointers
   pass through in the argument registers. */
void func_L01_004D55C0(s32 video_decoder) {
    func_003B1858(video_decoder + 0x48);
}
/* localdecomp:end func_L01_004D55C0 */

/* localdecomp:start func_L01_004D55E0 */
extern void func_003B1948();
/* Tells the video input ring at +0x48 of the video decoder how many bytes were written; the
   count passes through in the argument registers. */
void func_L01_004D55E0(s32 video_decoder) {
    func_003B1948(video_decoder + 0x48);
}
/* localdecomp:end func_L01_004D55E0 */
