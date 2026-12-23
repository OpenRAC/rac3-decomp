#include "common.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0060A638 */
void mp_mpeg_finish_stub(s32);
s32 vi_buf_delete_mp(s32);

/* Destroys the video decoder: deletes its input buffer and the MPEG instance. Returns 1. */
s32 video_dec_delete_mp(s32 video_dec) {
    vi_buf_delete_mp(video_dec + 0x48);
    mp_mpeg_finish_stub(video_dec);
    return 1;
}
/* localdecomp:end func_L39_0060A638 */
