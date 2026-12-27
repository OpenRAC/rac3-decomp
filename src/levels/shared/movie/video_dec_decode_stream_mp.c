#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/movie/video_dec_decode_stream_mp.h"

/* localdecomp:start func_L39_0060A880 */
typedef struct {
    s32 frames;
    u8 *tags;
    s32 unk_08;
    s32 unk_0C;
    s32 capacity;
} VideoOutputQueueMp;

typedef struct {
    s32 width;
    s32 height;
    s32 unk_08;
} MpegPictureInfoMp;

extern VideoOutputQueueMp *movie_video_output_queue_mp;
extern VideoOutputQueueMp *movie_video_output_queue_mp_0060A880;
__asm__(".extern D_L39_0024CBE0_0060A880, 4");
extern u8 movie_decode_aborted_message_mp[];
extern u8 movie_picture_error_message_mp[];
extern s32 mpeg_sequence_ended(void *);
extern s32 video_dec_get_state(void *);
extern s32 vo_buf_get_data(void *);
extern s32 mpeg_decode_rgb(void *, s32, s32);
extern void movie_yield_thread_mp(void);
extern void vendor_skin_step_empty(u8 *);
extern void movie_build_frame_upload_mp(void *, int, int, int, int);
extern void vo_buf_commit_frame_mp(void *);
extern void mpeg_reset_decoder(void *);
extern void mp_printf(void *, s32);

/* Decodes pictures into free frames of the output queue until the stream ends, building every
   frame's upload packets when the first picture gives the movie's size. Returns -1 if aborted,
   else 1, and resets the decoder. */
s32 video_dec_decode_stream_mp(MpegPictureInfoMp *mpeg) {
    s32 status = 1;
    s32 frame;
    s32 i;

    while (mpeg_sequence_ended(mpeg) == 0) {
        if (video_dec_get_state(mpeg) == 1) {
            status = -1;
            ((void (*)(void *))mp_printf)(movie_decode_aborted_message_mp);
            break;
        }
        while ((frame = vo_buf_get_data(movie_video_output_queue_mp_0060A880)) == 0) {
            movie_yield_thread_mp();
        }
        if (mpeg_decode_rgb(mpeg, frame, 0x340) < 0) {
            vendor_skin_step_empty(movie_picture_error_message_mp);
        }
        if (mpeg->unk_08 == 0) {
            s32 width = mpeg->width;
            s32 height = mpeg->height;
            for (i = 0; i < movie_video_output_queue_mp->capacity; i++) {
                movie_build_frame_upload_mp(movie_video_output_queue_mp->tags + i * 0x27E40 + 0x40, movie_video_output_queue_mp->frames + i * 0xD0000, 0, width, height);
                movie_build_frame_upload_mp(movie_video_output_queue_mp->tags + i * 0x27E40 + 0x13F40, movie_video_output_queue_mp->frames + i * 0xD0000, 1, width, height);
            }
        }
        vo_buf_commit_frame_mp(movie_video_output_queue_mp);
        movie_yield_thread_mp();
    }
    mpeg_reset_decoder(mpeg);
    return status;
}
/* localdecomp:end func_L39_0060A880 */
