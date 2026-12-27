#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/movie/video_dec_error_callback.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 video_dec_error_callback();
/* --- end of declarations from other files --- */

/* localdecomp:start func_003B29D8 */
extern s32 libc_printf(void *, s32);
extern u8 video_dec_error_format[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
} VideoDecErrorCallbackErrorDataView;

 
/* MPEG decoder error callback: prints the error message. Returns 1. */
s32 video_dec_error_callback(s32 mpeg, VideoDecErrorCallbackErrorDataView *error_data) {
    libc_printf(video_dec_error_format, error_data->unk_04);
    return 1;
}
/* localdecomp:end func_003B29D8 */
