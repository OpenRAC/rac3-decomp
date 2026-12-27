#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/vi_buf_put_timestamp_mp.h"

typedef struct {
    long pts;
    long dts;
    s32 pos;
    s32 len;
} VideoTimestampEntryMp;
typedef struct {
    u32 data;
    u32 pad4;
    u32 block_count;
    u8 pad0C[0x2C];
    u32 unk_38;
    u8 pad3C[4];
    void *sema;
    u8 pad44[0xC];
    VideoTimestampEntryMp *timestamps;
    s32 timestamp_capacity;
    s32 timestamp_count;
    s32 write_index;
} VideoInputBufferMp;
typedef struct {
    long pts;
    long dts;
} VideoTimestampMp;

/* localdecomp:start func_L39_0060A228 */
typedef struct {
    /* 0x00 */ u8 unk_00[0x40];
    /* 0x40 */ s32 sema;
    /* 0x44 */ u8 unk_44[0xC];
    /* 0x50 */ VideoTimestampEntryMp *timestamps;
    /* 0x54 */ s32 timestamp_capacity;
    /* 0x58 */ s32 timestamp_count;
    /* 0x5C */ s32 write_index;
} Type2;
extern s32 mp_wait_sema(s32);
extern void mp_signal_sema(s32);
extern s32 vi_buf_trim_time_stamps();

/* from rac4-decomp's func_004F1848, renamed */
/* Queues a timestamp entry for a span of video input data, skipping one with neither a PTS nor a
   DTS. Returns 0 if the queue is full, else 1. */
s32 vi_buf_put_timestamp_mp(Type2 *vi_buf, VideoTimestampEntryMp *new_stamp) {
    s32 accepted = 0;
    mp_wait_sema(vi_buf->sema);
    if (vi_buf->timestamp_count < vi_buf->timestamp_capacity) {
        vi_buf_trim_time_stamps(vi_buf, new_stamp);
        if (new_stamp->pts >= 0 || new_stamp->dts >= 0) {
        vi_buf->timestamps[vi_buf->write_index].pts = new_stamp->pts;
        vi_buf->timestamps[vi_buf->write_index].dts = new_stamp->dts;
        vi_buf->timestamps[vi_buf->write_index].pos = new_stamp->pos;
        vi_buf->timestamps[vi_buf->write_index].len = new_stamp->len;
        vi_buf->timestamp_count = vi_buf->timestamp_count + 1;
        vi_buf->write_index = (vi_buf->write_index + 1) % vi_buf->timestamp_capacity;
        }
        accepted = 1;
    }
    mp_signal_sema(vi_buf->sema);
    return accepted;
}
/* localdecomp:end func_L39_0060A228 */

/* localdecomp:start func_L39_0060A330 */
extern s32 mp_wait_sema_short(void *);
extern void mp_signal_sema_short(void *);

/* Finds the queued timestamp for the position the IPU is reading, writes its PTS and DTS to ts
   (-1 for both if there is none) and removes them from the queue. Returns 1. */
s32 video_buffer_take_timestamp(VideoInputBufferMp *vi_buf, VideoTimestampMp *ts) {
    u32 dma_addr = *(volatile u32 *)0x1000B410;
    u32 ipu_bp = *(volatile u32 *)0x10002020;
    s32 bit_pos = vi_buf->unk_38 & 0x7F;
    s32 total_bytes = vi_buf->block_count << 11;
    s32 found = 0;
    s32 read_pos;
    s32 count;
    s32 write_index;
    s32 j;

    dma_addr -= (((ipu_bp >> 16) & 3) + ((ipu_bp >> 8) & 0xF)) << 4;
    mp_wait_sema_short(vi_buf->sema);
    ts->pts = -1;
    ts->dts = -1;
    dma_addr += bit_pos >> 3;
    dma_addr += total_bytes;
    read_pos = (dma_addr - vi_buf->data) % total_bytes;
    count = vi_buf->timestamp_count;
    write_index = vi_buf->write_index;
    for (j = 0; j < count && !found; j++) {
        s32 index = (write_index - count + vi_buf->timestamp_capacity + j) % vi_buf->timestamp_capacity;
        if ((read_pos + total_bytes - vi_buf->timestamps[index].pos) % total_bytes < vi_buf->timestamps[index].len) {
            found = 1;
            ts->pts = vi_buf->timestamps[index].pts;
            ts->dts = vi_buf->timestamps[index].dts;
            vi_buf->timestamps[index].pts = -1;
            vi_buf->timestamps[index].dts = -1;
            vi_buf->timestamp_count -= (vi_buf->timestamp_count < 2) ? vi_buf->timestamp_count : 1;
        }
    }
    mp_signal_sema_short(vi_buf->sema);
    return 1;
}
/* localdecomp:end func_L39_0060A330 */

/* localdecomp:start func_L39_0060A4C8 */
extern int video_dec_error_callback_mp(void *, int *);
extern int mpeg_nodata_callback(void);
extern int level_mpeg_stop_dma_callback(void);
extern int level_mpeg_restart_dma_callback(void);
extern int mpeg_time_stamp_callback(void *, void *);
extern void video_dec_clear_state(u8 *);
extern void mpeg_create_decoder(void *);
extern void mpeg_set_callback(void *, int, void *, int);
extern void vi_buf_create_mp(void *, int, int, int, int, int);

/* from rac2-decomp's func_00351720, renamed */
/*
 * Creates the video decoder: creates the MPEG library instance, installs the error, no-data,
 * stop-DMA, restart-DMA and timestamp callbacks and creates the video input buffer. Returns 1.
 */
int video_dec_create_mp(char *video_dec, int work_area, int work_size, int data, int tags, int block_count, int timestamps, int timestamp_count)
{
    mpeg_create_decoder(video_dec);
    mpeg_set_callback(video_dec, 0, video_dec_error_callback_mp, 0);
    mpeg_set_callback(video_dec, 1, mpeg_nodata_callback, 0);
    mpeg_set_callback(video_dec, 2, level_mpeg_stop_dma_callback, 0);
    mpeg_set_callback(video_dec, 3, level_mpeg_restart_dma_callback, 0);
    mpeg_set_callback(video_dec, 5, mpeg_time_stamp_callback, 0);
    video_dec_clear_state(video_dec);
    vi_buf_create_mp(video_dec + 0x48, data, tags, block_count, timestamps, timestamp_count);
    return 1;
}
/* localdecomp:end func_L39_0060A4C8 */
