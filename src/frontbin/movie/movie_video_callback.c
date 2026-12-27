#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/movie/movie_video_callback.h"
#include "structs/movie_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct { u8 unk_00[8]; s32 unk_08; s32 size; unsigned long unk_10; unsigned long unk_18; } DemuxVideoPacket;
/* localdecomp:start func_003B0FF0 */
extern s32 movie_video_decoder;
extern u8 D_001D87C8_003B0FF0[];
extern s32 video_dec_begin_put();
extern s32 video_dec_put_time_stamp();
extern s32 movie_error_message_front();
extern s32 video_dec_end_put();
extern s32 copy_two_spans_003B0FF0();
/* Stream callback for the movie's video data: copies the packet, which may wrap around the read
   buffer, into the video decoder's input ring and records its time stamps. Returns 1 if any
   bytes were stored. */
s32 movie_video_callback(s32 unused, DemuxVideoPacket *packet, u8 *read_buffer) {
    s32 put_area[4];
    s32 ring_size, data, size, first_size, wrap_size, copied;
    ring_size = ((MovieReadRing *)read_buffer)->control.size;
    data = packet->unk_08;
    size = packet->size;
    first_size = (s32)read_buffer + ring_size - data;
    first_size = (size < first_size) ? size : first_size;
    wrap_size = size - first_size;
    video_dec_begin_put(movie_video_decoder, &put_area[0], &put_area[1], &put_area[2], &put_area[3]);
    copied = copy_two_spans_003B0FF0((put_area[0] & 0xFFFFFFF) | 0x20000000, put_area[1], (put_area[2] & 0xFFFFFFF) | 0x20000000, put_area[3], data, first_size, read_buffer, wrap_size);
    if (copied > 0) {
        if (video_dec_put_time_stamp(movie_video_decoder, packet->unk_10, packet->unk_18, put_area[0], copied) == 0) {
            movie_error_message_front(D_001D87C8_003B0FF0);
        }
    }
    video_dec_end_put(movie_video_decoder, copied);
    return copied > 0;
}
/* localdecomp:end func_003B0FF0 */

typedef struct {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ s32 unk_0C;
} DemuxAudioPacket;
/* localdecomp:start func_003B1108 */
extern s32 movie_audio_decoder;
extern s32 copy_two_spans_003B1108();
/* Stream callback for the movie's audio data: like `movie_video_callback`, but skips the packet's 4-byte
   header and hands the data to the audio decoder. Returns 1 if any bytes were stored. */
s32 movie_audio_callback(s32 unused, DemuxAudioPacket *packet, u8 *read_buffer) {
    s32 put_area[4];
    s32 a0, a1, a2, a3;
    s32 ring_size, size, wrap_size, first_size, copied;
    u32 data, end;
    ring_size = ((MovieReadRing *)read_buffer)->control.size;
    data = packet->unk_08 + 4;
    end = (u32)read_buffer + ring_size;
    data = (data >= end) ? data - ring_size : data;
    size = packet->unk_0C - 4;
    first_size = end - data;
    first_size = (size < first_size) ? size : first_size;
    wrap_size = size - first_size;
    audio_dec_begin_put(movie_audio_decoder, put_area, &put_area[1], &put_area[2], &put_area[3]);
    a1 = put_area[1];
    a0 = put_area[0];
    a2 = put_area[2];
    a3 = put_area[3];
    copied = copy_two_spans_003B1108(a0, a1, a2, a3, data, first_size, read_buffer, wrap_size);
    audio_decoder_end_put(movie_audio_decoder, copied);
    return copied > 0;
}
/* localdecomp:end func_003B1108 */
