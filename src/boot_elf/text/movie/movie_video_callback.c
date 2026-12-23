#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/movie/movie_video_callback.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003B13A8 */
typedef struct { u8 p0[8]; s32 data; s32 length; unsigned long pts; unsigned long dts; } DemuxVideoPacket;
extern s32 movie_video_dec;
extern u8 movie_pts_overflow_message[];
extern s32 video_dec_begin_put();
extern s32 video_dec_put_time_stamp();
extern s32 movie_error_message_front();
extern s32 video_dec_end_put();
extern s32 copy_two_spans();
/* Video stream callback: copies a demuxed packet, which may wrap round the read ring, into the
   video input buffer and records its timestamps. Returns nonzero if anything was copied. */
s32 movie_video_callback(s32 mpeg, DemuxVideoPacket *packet, u8 *read_ring) {
    s32 areas[4];
    s32 ring_size, data, length, first_len, second_len, copied;
    ring_size = *(s32 *)(read_ring + 0x50008);
    data = packet->data;
    length = packet->length;
    first_len = (s32)read_ring + ring_size - data;
    first_len = (length < first_len) ? length : first_len;
    second_len = length - first_len;
    video_dec_begin_put(movie_video_dec, &areas[0], &areas[1], &areas[2], &areas[3]);
    copied = copy_two_spans((areas[0] & 0xFFFFFFF) | 0x20000000, areas[1], (areas[2] & 0xFFFFFFF) | 0x20000000, areas[3], data, first_len, read_ring, second_len);
    if (copied > 0) {
        if (video_dec_put_time_stamp(movie_video_dec, packet->pts, packet->dts, areas[0], copied) == 0) {
            movie_error_message_front(movie_pts_overflow_message);
        }
    }
    video_dec_end_put(movie_video_dec, copied);
    return copied > 0;
}
/* localdecomp:end func_003B13A8 */

/* localdecomp:start func_003B14C0 */
typedef struct { u8 p0[8]; u32 data; s32 length; } DemuxAudioPacket;
extern s32 movie_audio_dec;
extern s32 copy_two_spans();
/* Audio stream callback: copies a demuxed packet, less its 4-byte prefix and possibly wrapping
   round the read ring, into the audio decoder. Returns nonzero if anything was copied. */
s32 movie_audio_callback(s32 mpeg, DemuxAudioPacket *packet, u8 *read_ring) {
    s32 v[4];
    s32 dst0, dst0_len, dst1, dst1_len;
    s32 ring_size, length, second_len, first_len, copied;
    u32 data, ring_end;
    ring_size = *(s32 *)(read_ring + 0x50008);
    data = packet->data + 4;
    ring_end = (u32)read_ring + ring_size;
    data = (data >= ring_end) ? data - ring_size : data;
    length = packet->length - 4;
    first_len = ring_end - data;
    first_len = (length < first_len) ? length : first_len;
    second_len = length - first_len;
    audio_dec_begin_put(movie_audio_dec, v, &v[1], &v[2], &v[3]);
    dst0_len = v[1];
    dst0 = v[0];
    dst1 = v[2];
    dst1_len = v[3];
    copied = copy_two_spans(dst0, dst0_len, dst1, dst1_len, data, first_len, read_ring, second_len);
    audio_decoder_end_put(movie_audio_dec, copied);
    return copied > 0;
}
/* localdecomp:end func_003B14C0 */
