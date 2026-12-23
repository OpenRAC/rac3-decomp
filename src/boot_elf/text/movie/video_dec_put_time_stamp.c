#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/movie/video_dec_put_time_stamp.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

typedef struct { unsigned long a, b; s32 c, d; } VideoDecStampArgs;
extern u8 *movie_video_dec[];
/* localdecomp:start func_003B2A00 */
extern u8 *movie_video_dec[];
extern s32 vi_buf_put_time_stamp(u8 *, VideoDecStampArgs *);
/* Records the timestamps of `length` bytes just written at `write_ptr` in the video input buffer
   of the global decoder (`movie_video_dec`). */
void video_dec_put_time_stamp(u8 *dec, unsigned long pts, unsigned long dts, s32 write_ptr, s32 length) {
    VideoDecStampArgs stamp;
    stamp.a = pts;
    stamp.b = dts;
    stamp.c = write_ptr - *(s32 *)(dec + 0x48);
    stamp.d = length;
    vi_buf_put_time_stamp(movie_video_dec[0] + 0x48, &stamp);
}
/* localdecomp:end func_003B2A00 */
