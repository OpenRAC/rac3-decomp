#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/movie/video_dec_nodata_callback.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern s32 vo_buf_is_full(void *);
extern void vo_buf_create();
extern s32 vo_buf_delete();
extern s32 mpeg_nodata_callback();
extern s32 mpeg_stop_dma_callback();
extern s32 mpeg_restart_dma_callback();
extern s32 mpeg_time_stamp_callback();
extern s32 copy_two_spans_video();
extern void vo_buf_reset();
extern s32 vo_buf_get_data();
extern void vo_buf_inc_count();
/* --- end of declarations from other files --- */

/* localdecomp:start func_003B2DB8 */
extern void movie_yield(void);
extern s32 video_input_ring_add_dma(u8 *);
extern u8 *movie_video_dec[];
/* MPEG no-data callback: yields to other threads and then feeds the IPU more of the input
   buffer. Returns 1. */
s32 mpeg_nodata_callback(void) {
    movie_yield();
    video_input_ring_add_dma(movie_video_dec[0] + 0x48);
    return 1;
}
/* localdecomp:end func_003B2DB8 */

/* localdecomp:start func_003B2DE8 */
extern s32 vi_buf_stop_dma(void *);
extern u8 *movie_video_dec[];

/* MPEG stop-DMA callback: stops the input DMA of the global video decoder. Returns 1. */
s32 mpeg_stop_dma_callback(void) {
    vi_buf_stop_dma(movie_video_dec[0] + 0x48);
    return 1;
}
/* localdecomp:end func_003B2DE8 */

/* localdecomp:start func_003B2E10 */
extern s32 vi_buf_restart_dma(void *);
extern u8 *movie_video_dec[];

/* MPEG restart-DMA callback: resumes the input DMA of the global video decoder. Returns 1. */
s32 mpeg_restart_dma_callback(void) {
    vi_buf_restart_dma(movie_video_dec[0] + 0x48);
    return 1;
}
/* localdecomp:end func_003B2E10 */

/* localdecomp:start func_003B2E38 */
typedef struct { unsigned long a, b, c; } MpegTimeStampResult;
extern u8 *movie_video_dec[];
extern s32 vi_buf_get_timestamp(u8 *, MpegTimeStampResult *);
/* MPEG timestamp callback: stores the PTS and DTS of the data being decoded in the callback data
   at +8 and +0x10. Returns 1. */
s32 mpeg_time_stamp_callback(s32 mpeg, u8 *callback_data) {
    MpegTimeStampResult stamp;
    vi_buf_get_timestamp(movie_video_dec[0] + 0x48, &stamp);
    *(unsigned long *)(callback_data + 8) = stamp.a;
    *(unsigned long *)(callback_data + 0x10) = stamp.b;
    return 1;
}
/* localdecomp:end func_003B2E38 */

/* localdecomp:start func_003B2E80 */
extern void func_11A0B0();
/* Copies two source spans into two destination spans, as `copy_two_spans` does. Returns the number
   of bytes copied, or 0 if they do not all fit. */
s32 copy_two_spans_video(u8 *dst0, s32 dst0_len, u8 *dst1, s32 dst1_len, u8 *first_src, s32 first_len, u8 *second_src, s32 second_len) {
    s32 dst0_left;
    if (dst0_len + dst1_len < first_len + second_len) return 0;
    if (first_len >= dst0_len) {
        dst0_left = dst0_len - first_len;
        func_11A0B0(dst0, first_src, dst0_len);
        func_11A0B0(dst1, first_src + dst0_len, first_len - dst0_len);
        func_11A0B0(dst1 + first_len - dst0_len, second_src, second_len);
    } else {
        dst0_left = dst0_len - first_len;
        if (second_len >= dst0_left) {
            func_11A0B0(dst0, first_src, first_len);
            func_11A0B0(dst0 + first_len, second_src, dst0_left);
            func_11A0B0(dst1, second_src + dst0_len - first_len, second_len - dst0_left);
        } else {
            func_11A0B0(dst0, first_src, first_len);
            func_11A0B0(dst0 + first_len, second_src, second_len);
        }
    }
    return first_len + second_len;
}
/* localdecomp:end func_003B2E80 */

typedef struct {
    s32 frame_data;
    u8 *entries;
    s32 write_index;
    s32 count;
    s32 capacity;
} VoBuf;
/* localdecomp:start func_003B2FB0 */
/* Same source as its frontbin twin func_003B2BF8, in src/frontbin/3B2A00.c. */
void vo_buf_create(volatile VoBuf *queue, s32 frame_data, u8 *tags, s32 capacity) {
    s32 index = 0;
    queue->count = 0;
    queue->frame_data = frame_data;
    do { queue->entries = tags; queue->capacity = capacity; } while (0);
    queue->write_index = 0;
    if (capacity > 0) {
        do {
            *(s32 *)(index * 0x27E40 + (s32)queue->entries) = 0;
            *(s32 *)(index * 0x27E40 + (s32)queue->entries + 4) = index;
            index++;
        } while (index < capacity);
    }
}
/* localdecomp:end func_003B2FB0 */

/* localdecomp:start func_003B3008 */
/* Empty: the video output queue needs no cleanup. */
s32 vo_buf_delete(void) {
}
/* localdecomp:end func_003B3008 */

/* localdecomp:start func_003B3010 */
/* Empties the video output queue. */
void vo_buf_reset(void *queue) {
    *(volatile s32 *)((u8 *)queue + 0xC) = 0;
    *(volatile s32 *)((u8 *)queue + 0x8) = 0;
}
/* localdecomp:end func_003B3010 */

/* localdecomp:start func_003B3020 */
/* Returns whether the video output queue is full. */
s32 vo_buf_is_full(void *queue) {
    return *(s32 *)((u8 *)queue + 0xc) == *(s32 *)((u8 *)queue + 0x10);
}
/* localdecomp:end func_003B3020 */

/* localdecomp:start func_003B3038 */
typedef struct { s32 frames; s32 tags; volatile s32 write_index; volatile s32 count; s32 capacity; } S_3AD6D8;
void DIntr(void);
void EIntr(void);
/* Commits the frame just decoded: marks it ready (status 2), then advances the write index and
   count with interrupts off. */
void vo_buf_inc_count(S_3AD6D8 *queue) {
    DIntr();
    *(s32 *)(queue->write_index * 0x27E40 + queue->tags) = 2;
    queue->count++;
    queue->write_index = (queue->write_index + 1) % queue->capacity;
    EIntr();
}
/* localdecomp:end func_003B3038 */

/* localdecomp:start func_003B30A8 */
/* Returns the frame to decode into next, or 0 if the queue is full. */
s32 vo_buf_get_data(s32 *queue) {
    if (vo_buf_is_full(queue)) return 0;
    return queue[0] + queue[2] * 0xD0000;
}
/* localdecomp:end func_003B30A8 */

/* localdecomp:start func_003B30E8 */
/* Returns whether the video output queue is empty. */
s32 vo_buf_is_empty(void *queue) {
    return *(s32 *)((u8 *)queue + 0xC) == 0;
}
/* localdecomp:end func_003B30E8 */

/* localdecomp:start func_003B30F8 */
typedef struct { s32 x0; s32 tags; volatile s32 write_index; volatile s32 count; s32 capacity; } S_3AD798;
/* Returns the packet entry of the oldest queued frame, or 0 if the queue is empty. */
s32 vo_buf_get_tag(S_3AD798 *queue) {
 if (vo_buf_is_empty(queue)) return 0; return queue->tags + ((queue->write_index - queue->count + queue->capacity) % queue->capacity) * 0x27E40;
}
/* localdecomp:end func_003B30F8 */

/* localdecomp:start func_003B3158 */
/* Releases the oldest queued frame by lowering the count, if the queue is not empty. */
void vo_buf_dec_count(volatile s32 *queue) {
    if (queue[3] > 0) {
        queue[3]--;
    }
}
/* localdecomp:end func_003B3158 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003B3178);

/* localdecomp:start func_003B3180 */
extern s32 gui_static_pages;
extern s32 gui_static_pages_built;
extern s32 *gui_context_construct(s32 *);
/* Returns GUI page `page_index` of four static page objects, constructing them all on first use. */
s32 *gui_context_get(s32 page_index) {
    s32 i;
    s32 *page;
    if (gui_static_pages_built == 0) {
        page = &gui_static_pages;
        i = 4;
        do {
            gui_context_construct(page);
            i--;
            page++;
        } while (i != -1);
        gui_static_pages_built = 1;
    }
    return &gui_static_pages + page_index;
}
/* localdecomp:end func_003B3180 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003B3200);
