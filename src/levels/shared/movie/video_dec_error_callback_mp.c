#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0060AA28 */
void mp_printf(void *, s32);
extern u8 movie_mpeg_error_format_mp[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
} VideoDecErrorCallbackMpErrorData;


/* MPEG error callback: prints the error message and returns 1. */
s32 video_dec_error_callback_mp(s32 mpeg, VideoDecErrorCallbackMpErrorData *error_data) {
    mp_printf(movie_mpeg_error_format_mp, (error_data->unk_04));
    return 1;
}
/* localdecomp:end func_L39_0060AA28 */
