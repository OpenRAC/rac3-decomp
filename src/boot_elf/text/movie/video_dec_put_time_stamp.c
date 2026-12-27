#include "common.h"
#include "names/boot_elf.h"
#include "structs/movie_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern u8 *movie_video_dec[];
/* localdecomp:start func_003B2A00 */
extern s32 vi_buf_put_time_stamp(u8 *, VideoDecStampArgs *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x48];
    /* 0x48 */ s32 unk_48;
} VideoDecPutTimeStampDec;

/* Records the timestamps of `length` bytes just written at `write_ptr` in the video input buffer
   of the global decoder (`movie_video_dec`). */
void video_dec_put_time_stamp(VideoDecPutTimeStampDec *dec, unsigned long pts, unsigned long dts, s32 write_ptr, s32 length) {
    VideoDecStampArgs stamp;
    stamp.a = pts;
    stamp.b = dts;
    stamp.c = write_ptr - dec->unk_48;
    stamp.d = length;
    vi_buf_put_time_stamp(movie_video_dec[0] + 0x48, &stamp);
}
/* localdecomp:end func_003B2A00 */
