#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/movie/movie_video_callback.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
/* --- end of declarations from other files --- */

typedef struct { u8 p0[8]; s32 f8; s32 fC; unsigned long f10; unsigned long f18; } DemuxVideoPacket;
extern s32 movie_video_decoder_003B0FF0;
extern u8 D_001D87C8[];
extern s32 video_dec_begin_put_003B0FF0();
extern s32 video_dec_put_time_stamp_003B0FF0();
extern s32 movie_error_message_front();
extern s32 video_dec_end_put_003B0FF0();
/* localdecomp:start func_003B0FF0 */
typedef struct { u8 p0[8]; s32 f8; s32 fC; unsigned long f10; unsigned long f18; } O_ABA48_003B0FF0;
extern s32 movie_video_decoder_003B0FF0_003B0FF0;
extern u8 D_001D87C8_003B0FF0[];
extern s32 video_dec_begin_put_003B0FF0_003B0FF0();
extern s32 video_dec_put_time_stamp_003B0FF0_003B0FF0();
extern s32 movie_error_message_front_003B0FF0();
extern s32 video_dec_end_put_003B0FF0_003B0FF0();
extern s32 copy_two_spans_003B0FF0();
/* Stream callback for the movie's video data: copies the packet, which may wrap around the read
   buffer, into the video decoder's input ring and records its time stamps. Returns 1 if any
   bytes were stored. */
s32 movie_video_callback(s32 unused, O_ABA48_003B0FF0 *packet, u8 *read_buffer) {
    s32 put_area[4];
    s32 ring_size, data, size, first_size, wrap_size, copied;
    ring_size = *(s32 *)(read_buffer + 0x50008);
    data = packet->f8;
    size = packet->fC;
    first_size = (s32)read_buffer + ring_size - data;
    first_size = (size < first_size) ? size : first_size;
    wrap_size = size - first_size;
    video_dec_begin_put_003B0FF0_003B0FF0(movie_video_decoder_003B0FF0_003B0FF0, &put_area[0], &put_area[1], &put_area[2], &put_area[3]);
    copied = copy_two_spans_003B0FF0((put_area[0] & 0xFFFFFFF) | 0x20000000, put_area[1], (put_area[2] & 0xFFFFFFF) | 0x20000000, put_area[3], data, first_size, read_buffer, wrap_size);
    if (copied > 0) {
        if (video_dec_put_time_stamp_003B0FF0_003B0FF0(movie_video_decoder_003B0FF0_003B0FF0, packet->f10, packet->f18, put_area[0], copied) == 0) {
            movie_error_message_front_003B0FF0(D_001D87C8_003B0FF0);
        }
    }
    video_dec_end_put_003B0FF0_003B0FF0(movie_video_decoder_003B0FF0_003B0FF0, copied);
    return copied > 0;
}
/* localdecomp:end func_003B0FF0 */

typedef struct { u8 p0[8]; u32 f8; s32 fC; } DemuxAudioPacket;
extern s32 movie_audio_decoder;
/* localdecomp:start func_003B1108 */
typedef struct { u8 p0[8]; u32 f8; s32 fC; } O_ABB60_003B1108;
extern s32 movie_audio_decoder_003B1108;
extern s32 copy_two_spans_003B1108();
/* Stream callback for the movie's audio data: like `movie_video_callback`, but skips the packet's 4-byte
   header and hands the data to the audio decoder. Returns 1 if any bytes were stored. */
s32 movie_audio_callback(s32 unused, O_ABB60_003B1108 *packet, u8 *read_buffer) {
    s32 put_area[4];
    s32 a0, a1, a2, a3;
    s32 ring_size, size, wrap_size, first_size, copied;
    u32 data, end;
    ring_size = *(s32 *)(read_buffer + 0x50008);
    data = packet->f8 + 4;
    end = (u32)read_buffer + ring_size;
    data = (data >= end) ? data - ring_size : data;
    size = packet->fC - 4;
    first_size = end - data;
    first_size = (size < first_size) ? size : first_size;
    wrap_size = size - first_size;
    audio_dec_begin_put(movie_audio_decoder_003B1108, put_area, &put_area[1], &put_area[2], &put_area[3]);
    a1 = put_area[1];
    a0 = put_area[0];
    a2 = put_area[2];
    a3 = put_area[3];
    copied = copy_two_spans_003B1108(a0, a1, a2, a3, data, first_size, read_buffer, wrap_size);
    audio_decoder_end_put(movie_audio_decoder_003B1108, copied);
    return copied > 0;
}
/* localdecomp:end func_003B1108 */
