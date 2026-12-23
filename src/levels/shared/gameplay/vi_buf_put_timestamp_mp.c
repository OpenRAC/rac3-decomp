#include "common.h"

typedef struct {
    long pts;
    long dts;
    s32 pos;
    s32 len;
} Ent_0060A330;
typedef struct {
    u32 data;
    u32 pad4;
    u32 block_count;
    u8 pad0C[0x2C];
    u32 f38;
    u8 pad3C[4];
    void *sema;
    u8 pad44[0xC];
    Ent_0060A330 *timestamps;
    s32 timestamp_capacity;
    s32 timestamp_count;
    s32 write_index;
} VB_0060A330;
typedef struct {
    long pts;
    long dts;
} TS_0060A330;

/* localdecomp:start func_L39_0060A228 */
typedef struct { long pts; long dts; s32 pos; s32 len; } Type1;
typedef struct { u8 p0[0x40]; s32 sema; u8 p44[0xC]; Type1 *timestamps; s32 timestamp_capacity; s32 timestamp_count; s32 write_index; } Type2;
extern s32 func_001262A0(s32);
extern void func_00126280(s32);
extern s32 func_003B20A8();

/* from rac4-decomp's func_004F1848, renamed */
/* Queues a timestamp entry for a span of video input data, skipping one with neither a PTS nor a
   DTS. Returns 0 if the queue is full, else 1. */
s32 func_L39_0060A228(Type2 *vi_buf, Type1 *new_stamp) {
    s32 accepted = 0;
    func_001262A0(vi_buf->sema);
    if (vi_buf->timestamp_count < vi_buf->timestamp_capacity) {
        func_003B20A8(vi_buf, new_stamp);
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
    func_00126280(vi_buf->sema);
    return accepted;
}
/* localdecomp:end func_L39_0060A228 */

/* localdecomp:start func_L39_0060A330 */
extern s32 func_1262A0(void *);
extern void func_126280(void *);

/* Finds the queued timestamp for the position the IPU is reading, writes its PTS and DTS to ts
   (-1 for both if there is none) and removes them from the queue. Returns 1. */
s32 func_L39_0060A330(VB_0060A330 *vi_buf, TS_0060A330 *ts) {
    u32 dma_addr = *(volatile u32 *)0x1000B410;
    u32 ipu_bp = *(volatile u32 *)0x10002020;
    s32 bit_pos = vi_buf->f38 & 0x7F;
    s32 total_bytes = vi_buf->block_count << 11;
    s32 found = 0;
    s32 read_pos;
    s32 count;
    s32 write_index;
    s32 j;

    dma_addr -= (((ipu_bp >> 16) & 3) + ((ipu_bp >> 8) & 0xF)) << 4;
    func_1262A0(vi_buf->sema);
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
    func_126280(vi_buf->sema);
    return 1;
}
/* localdecomp:end func_L39_0060A330 */

/* localdecomp:start func_L39_0060A4C8 */
extern int func_L39_0060AA28(void *, int *);
extern int func_003B2A00(void);
extern int func_L01_004D5A50(void);
extern int func_L01_004D5A78(void);
extern int func_003B2A80(void *, void *);
extern void func_003B25E0(u8 *);
extern void func_00142728(void *);
extern void func_00143388(void *, int, void *, int);
extern void func_L39_006096D0(void *, int, int, int, int, int);

/* from rac2-decomp's func_00351720, renamed */
/* Creates the video decoder: creates the MPEG library instance, installs the error, no-data,
   stop-DMA, restart-DMA and timestamp callbacks and creates the video input buffer at +0x48.
   Returns 1. */
int func_L39_0060A4C8(char *video_dec, int work_area, int work_size, int data, int tags, int block_count, int timestamps, int timestamp_count)
{
    func_00142728(video_dec);
    func_00143388(video_dec, 0, func_L39_0060AA28, 0);
    func_00143388(video_dec, 1, func_003B2A00, 0);
    func_00143388(video_dec, 2, func_L01_004D5A50, 0);
    func_00143388(video_dec, 3, func_L01_004D5A78, 0);
    func_00143388(video_dec, 5, func_003B2A80, 0);
    func_003B25E0((u8 *)video_dec);
    func_L39_006096D0(video_dec + 0x48, data, tags, block_count, timestamps, timestamp_count);
    return 1;
}
/* localdecomp:end func_L39_0060A4C8 */
