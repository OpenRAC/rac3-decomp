#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/movie/video_dec_input_count.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern s32 video_dec_flush();
extern s32 video_dec_is_flushed(void *);
extern void video_dec_thread();
extern s32 vi_buf_reset();
typedef struct { u8 pad[0x14]; s32 w14; u8 pad2[0x28]; s32 w40; } S_ACAA8;
/* --- end of declarations from other files --- */

/* localdecomp:start func_003B2A40 */
/* Returns the number of bytes waiting in the decoder's video input buffer. */
s32 video_dec_input_count(s32 dec) {
    vi_buf_count(dec + 0x48);
}
/* localdecomp:end func_003B2A40 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003B2A60);

typedef struct { char c[4]; } MpegEndCode;
typedef struct { u8 p0[0x48]; u8 p48[0x60]; s32 fA8; } VideoDecStateView;
extern MpegEndCode mpeg_sequence_end_code[];
extern s32 movie_video_dec;
extern s32 copy_two_spans_video();
/* localdecomp:start func_003B2A68 */
extern s32 video_dec_begin_put(s32);
extern s32 video_dec_end_put(s32);
extern void video_input_ring_pad_block(S_ACAA8 *);
__asm__(".extern D_001DA0B4_003B2A68, 16");

/* Appends the 4-byte end code at `mpeg_sequence_end_code` to the video input and flushes it, putting a normal
   decoder into the flushing state. Returns 0 if there is no room yet. */
s32 video_dec_flush(u8 *dec)
{
    MpegEndCode end_code[4];
    s32 first_address, first_count, second_address, second_count;
    s32 copied;
    end_code[0] = mpeg_sequence_end_code[0];
    ((void (*)(u8 *, s32 *, s32 *, s32 *, s32 *))video_dec_begin_put)(dec, &first_address, &first_count, &second_address, &second_count);
    if (first_count + second_count < 4) {
        return 0;
    }
    copied = copy_two_spans_video((first_address & 0x0FFFFFFF) | 0x20000000, first_count,
                            (second_address & 0x0FFFFFFF) | 0x20000000, second_count,
                            end_code, 4, 0, 0);
    ((void (*)(s32, s32))video_dec_end_put)(movie_video_dec, copied);
    video_input_ring_pad_block((S_ACAA8 *)(dec + 0x48));
    if (*(s32 *)(dec + 0xA8) == 0) {
        *(s32 *)(dec + 0xA8) = 2;
    }
    return 1;
}
/* localdecomp:end func_003B2A68 */

/* localdecomp:start func_003B2B38 */
extern s32 mpeg_is_ref_buffer_empty(void *);
/* Returns 1 once the video input buffer is empty and `mpeg_is_ref_buffer_empty` reports the decoder's
   reference buffers drained. */
s32 video_dec_is_flushed(void *dec) {
    s32 flushed = 0;
    if (video_dec_input_count(dec) == 0) flushed = mpeg_is_ref_buffer_empty(dec) != 0;
    return flushed;
}
/* localdecomp:end func_003B2B38 */

extern void vo_buf_reset();
extern s32 movie_vo_buf;
extern s32 *movie_vo_buf_003B2B80[];
/* localdecomp:start func_003B2B80 */
extern s32 video_dec_set_state();
extern s32 video_dec_decode_pictures();
/* Entry point of the video decode thread: resets the input buffer and output queue, decodes the
   stream, waits for every queued frame to be shown, then marks the decoder finished. */
void video_dec_thread(s32 dec) {
    volatile s32 *queue;
    s32 queued;
    vi_buf_reset(dec + 0x48);
    vo_buf_reset(movie_vo_buf);
    video_dec_decode_pictures(dec);
    queue = (volatile s32 *)movie_vo_buf_003B2B80[0];
    do { queued = queue[3]; } while (queued != 0);
    video_dec_set_state(dec, 3);
}
/* localdecomp:end func_003B2B80 */

/* localdecomp:start func_003B2BE8 */
typedef struct { s32 frames; s32 tags; s32 x8; s32 xC; s32 capacity; } VoBufDecodeView;
__asm__(".extern D_001DA088_003B2BE8, 16");
extern VoBufDecodeView *movie_vo_buf_003B2BE8;
extern u8 mpeg_get_picture_error_message[];
extern u8 decode_thread_aborted_message[];
extern s32 vo_buf_get_data();
extern void movie_yield();
extern s32 sce_mpeg_get_picture();
extern s32 mpeg_is_end();
extern void mpeg_reset();
extern void vo_buf_inc_count();
extern void movie_build_frame_upload();
extern s32 video_dec_get_state();
extern void libc_printf();
extern s32 movie_error_message_front();
/* Decodes pictures into free frames of the output queue until the stream ends, building every
   frame's upload packets when the first picture gives the movie's size. Returns -1 if aborted,
   else 1, and resets the decoder. */
s32 video_dec_decode_pictures(s32 *mpeg) {
    s32 status = 1;
    s32 frame, i, height, width;
    while (mpeg_is_end(mpeg) == 0) {
        if (video_dec_get_state(mpeg) == 1) {
            status = -1;
            libc_printf(decode_thread_aborted_message);
            break;
        }
        while ((frame = vo_buf_get_data(movie_vo_buf)) == 0) {
            movie_yield();
        }
        if (sce_mpeg_get_picture(mpeg, frame, 0x340) < 0) {
            movie_error_message_front(mpeg_get_picture_error_message);
        }
        if (mpeg[2] == 0) {
            VoBufDecodeView *queue;
            width = mpeg[0];
            height = mpeg[1];
            i = 0;
            queue = (VoBufDecodeView *)movie_vo_buf;
            if (i < queue->capacity) {
                do {
                    movie_build_frame_upload(queue->tags + i * 0x27E40 + 0x40, queue->frames + i * 0xD0000, 0, width, height);
                    movie_build_frame_upload(movie_vo_buf_003B2BE8->tags + i * 0x27E40 + 0x13F40, movie_vo_buf_003B2BE8->frames + i * 0xD0000, 1, width, height);
                    i++;
                    queue = movie_vo_buf_003B2BE8;
                } while (i < queue->capacity);
            }
        }
        vo_buf_inc_count(movie_vo_buf);
        movie_yield();
    }
    mpeg_reset(mpeg);
    return status;
}
/* localdecomp:end func_003B2BE8 */
