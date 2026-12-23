#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/render/mpeg_stop_dma_callback.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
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

/* localdecomp:start func_003B2A00 */
extern void movie_yield(void);
extern s32 video_input_ring_add_dma(u8 *);
extern u8 *movie_video_decoder[];
/* MPEG decoder callback for running out of data: yields to the other threads and feeds more of
   the input ring to the DMA. Returns 1. */
s32 mpeg_nodata_callback(void) {
    movie_yield();
    video_input_ring_add_dma(movie_video_decoder[0] + 0x48);
    return 1;
}
/* localdecomp:end func_003B2A00 */

/* localdecomp:start func_003B2A30 */
extern s32 vi_buf_stop_dma(void *);
extern u8 *movie_video_decoder[];

/* MPEG decoder callback that stops the input DMA. Returns 1. */
s32 mpeg_stop_dma_callback(void) {
    vi_buf_stop_dma(movie_video_decoder[0] + 0x48);
    return 1;
}
/* localdecomp:end func_003B2A30 */

/* localdecomp:start func_003B2A58 */
extern s32 vi_buf_restart_dma(void *);
extern u8 *movie_video_decoder[];

/* MPEG decoder callback that restarts the input DMA. Returns 1. */
s32 mpeg_restart_dma_callback(void) {
    vi_buf_restart_dma(movie_video_decoder[0] + 0x48);
    return 1;
}
/* localdecomp:end func_003B2A58 */

/* localdecomp:start func_003B2A80 */
typedef struct { unsigned long a, b, c; } MpegTimeStampResult;
extern u8 *movie_video_decoder[];
extern s32 vi_buf_get_timestamp(u8 *, MpegTimeStampResult *);
/* MPEG decoder time stamp callback: stores the current picture's PTS and DTS in the request.
   Returns 1. */
s32 mpeg_time_stamp_callback(s32 unused, u8 *request) {
    MpegTimeStampResult stamp;
    vi_buf_get_timestamp(movie_video_decoder[0] + 0x48, &stamp);
    *(unsigned long *)(request + 8) = stamp.a;
    *(unsigned long *)(request + 0x10) = stamp.b;
    return 1;
}
/* localdecomp:end func_003B2A80 */

/* localdecomp:start func_003B2AC8 */
extern void func_11A0B0();
/* A second copy of `copy_two_spans`: copies two source spans into two destination spans and returns
   the number of bytes copied, or 0 if they do not fit. */
s32 copy_two_spans_video(u8 *dst1, s32 dst1_size, u8 *dst2, s32 dst2_size, u8 *src1, s32 len1, u8 *src2, s32 len2) {
    s32 first_room;
    if (dst1_size + dst2_size < len1 + len2) return 0;
    if (len1 >= dst1_size) {
        first_room = dst1_size - len1;
        func_11A0B0(dst1, src1, dst1_size);
        func_11A0B0(dst2, src1 + dst1_size, len1 - dst1_size);
        func_11A0B0(dst2 + len1 - dst1_size, src2, len2);
    } else {
        first_room = dst1_size - len1;
        if (len2 >= first_room) {
            func_11A0B0(dst1, src1, len1);
            func_11A0B0(dst1 + len1, src2, first_room);
            func_11A0B0(dst2, src2 + dst1_size - len1, len2 - first_room);
        } else {
            func_11A0B0(dst1, src1, len1);
            func_11A0B0(dst1 + len1, src2, len2);
        }
    }
    return len1 + len2;
}
/* localdecomp:end func_003B2AC8 */

typedef struct {
    s32 frames;
    u8 *tags;
    s32 write_index;
    s32 count;
    s32 capacity;
} VoBuf;
/* localdecomp:start func_003B2BF8 */
/* Sets up the decoded frame queue over the given frame and tag buffers, marking every tag empty
   and numbering it. */
void vo_buf_create(volatile VoBuf *vo_buf, s32 frames, u8 *tags, s32 frame_count) {
    s32 index = 0;
    vo_buf->count = 0;
    vo_buf->frames = frames;
    do { vo_buf->tags = tags; vo_buf->capacity = frame_count; } while (0);
    vo_buf->write_index = 0;
    if (frame_count > 0) {
        do {
            *(s32 *)(index * 0x27E40 + (s32)vo_buf->tags) = 0;
            *(s32 *)(index * 0x27E40 + (s32)vo_buf->tags + 4) = index;
            index++;
        } while (index < frame_count);
    }
}
/* localdecomp:end func_003B2BF8 */

/* localdecomp:start func_003B2C50 */
/* Releases the decoded frame queue; there is nothing to do. */
s32 vo_buf_delete(void) {
}
/* localdecomp:end func_003B2C50 */

/* localdecomp:start func_003B2C58 */
/* Empties the decoded frame queue. */
void vo_buf_reset(void *vo_buf) {
    *(volatile s32 *)((u8 *)vo_buf + 0xC) = 0;
    *(volatile s32 *)((u8 *)vo_buf + 0x8) = 0;
}
/* localdecomp:end func_003B2C58 */

/* localdecomp:start func_003B2C68 */
/* Returns whether the decoded frame queue is full. */
s32 vo_buf_is_full(void *vo_buf) {
    return *(s32 *)((u8 *)vo_buf + 0xc) == *(s32 *)((u8 *)vo_buf + 0x10);
}
/* localdecomp:end func_003B2C68 */

/* localdecomp:start func_003B2C80 */
typedef struct { s32 x0; s32 x4; volatile s32 x8; volatile s32 xC; s32 x10; } VoBufAddView;
void DIntr(void);
void EIntr(void);
/* Marks the frame just decoded as ready (tag status 2) and adds it to the queue, with interrupts
   disabled. */
void vo_buf_inc_count(VoBufAddView *vo_buf) {
    DIntr();
    *(s32 *)(vo_buf->x8 * 0x27E40 + vo_buf->x4) = 2;
    vo_buf->xC++;
    vo_buf->x8 = (vo_buf->x8 + 1) % vo_buf->x10;
    EIntr();
}
/* localdecomp:end func_003B2C80 */

/* localdecomp:start func_003B2CF0 */
/* Returns the frame buffer to decode into next, or 0 if the queue is full. */
s32 vo_buf_get_data(s32 *vo_buf) {
    if (vo_buf_is_full(vo_buf)) return 0;
    return vo_buf[0] + vo_buf[2] * 0xD0000;
}
/* localdecomp:end func_003B2CF0 */

/* localdecomp:start func_003B2D30 */
/* Returns whether the decoded frame queue is empty. */
s32 vo_buf_is_empty(void *vo_buf) {
    return *(s32 *)((u8 *)vo_buf + 0xC) == 0;
}
/* localdecomp:end func_003B2D30 */

/* localdecomp:start func_003B2D40 */
typedef struct { s32 x0; s32 x4; volatile s32 x8; volatile s32 xC; s32 x10; } VoBufTagView;
/* Returns the tag of the oldest queued frame, or 0 if the queue is empty. */
s32 vo_buf_get_tag(VoBufTagView *vo_buf) {
 if (vo_buf_is_empty(vo_buf)) return 0; return vo_buf->x4 + ((vo_buf->x8 - vo_buf->xC + vo_buf->x10) % vo_buf->x10) * 0x27E40;
}
/* localdecomp:end func_003B2D40 */

/* localdecomp:start func_003B2DA0 */
/* Drops one frame from the decoded frame queue, if it holds any. */
void vo_buf_dec_count(volatile s32 *vo_buf) {
    if (vo_buf[3] > 0) {
        vo_buf[3]--;
    }
}
/* localdecomp:end func_003B2DA0 */

LINKER_REMNANT("asm/remnants", func_003B2DC0);

/* localdecomp:start func_003B2DC8 */
extern s32 front_gui_contexts;
extern s32 front_gui_contexts_built;
extern s32 *gui_context_construct(s32 *);
/* Returns the GUI context object at index, constructing all five on first use. */
s32 *gui_context_get(s32 index) {
    s32 i;
    s32 *context;
    if (front_gui_contexts_built == 0) {
        context = &front_gui_contexts;
        i = 4;
        do {
            gui_context_construct(context);
            i--;
            context++;
        } while (i != -1);
        front_gui_contexts_built = 1;
    }
    return &front_gui_contexts + index;
}
/* localdecomp:end func_003B2DC8 */

LINKER_REMNANT("asm/remnants", func_003B2E48);
