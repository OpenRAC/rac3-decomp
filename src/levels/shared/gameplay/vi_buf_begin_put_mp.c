#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/vi_buf_begin_put_mp.h"
#include "structs/shared_gameplay_records.h"

typedef struct {
    /* 0x00 */ u32 data;
    /* 0x04 */ u32 tags;
    /* 0x08 */ s32 block_count;
    /* 0x0C */ s32 read_index;
    /* 0x10 */ s32 queued_blocks;
    /* 0x14 */ s32 pending_bytes;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u32 saved_in_madr;
    /* 0x20 */ u32 saved_in_tadr;
    /* 0x24 */ u32 saved_in_qwc;
    /* 0x28 */ u32 saved_in_chcr;
    /* 0x2C */ u32 saved_out_madr;
    /* 0x30 */ u32 saved_out_qwc;
    /* 0x34 */ u32 saved_out_chcr;
    /* 0x38 */ u32 saved_ipu_bp;
    /* 0x3C */ u32 saved_ipu_ctrl;
    /* 0x40 */ s32 sema;
    /* 0x44 */ s32 active;
} ViBufMp;

extern s32 mp_wait_sema(s32 a0);
extern void mp_signal_sema(s32 a0);
extern void dma_ipu_to_set_chcr_mp(s32);
extern void dma_ipu_from_set_chcr_mp(s32);

/* localdecomp:start func_L39_006098A8 */

/* Returns, as up to two pointer and length pairs, the free space of the video input buffer,
   keeping two blocks in reserve. */
void vi_buf_begin_put_mp(struct ViBufBeginRecord *vi_buf, s32 *first_ptr, s32 *first_len, s32 *second_ptr, s32 *second_len) {
    s32 write_pos, free_bytes;
    mp_wait_sema(vi_buf->unk_40);
    free_bytes = (s32)(vi_buf->unk_08 - (long)(vi_buf->unk_10+2)) * 2048 - vi_buf->unk_14;
    write_pos = ((vi_buf->unk_0C + vi_buf->unk_10) * 2048 + vi_buf->unk_14) % vi_buf->unk_18;
    if (free_bytes <= vi_buf->unk_18-write_pos) {
        *first_ptr = vi_buf->unk_00+write_pos;
        *first_len = free_bytes;
        *second_ptr = 0;
        *second_len = 0;
    } else {
        *first_ptr = vi_buf->unk_00+write_pos;
        *first_len = vi_buf->unk_18-write_pos;
        *second_ptr = vi_buf->unk_00;
        *second_len = free_bytes - (vi_buf->unk_18-write_pos);
    }
    mp_signal_sema(vi_buf->unk_40);
}
/* localdecomp:end func_L39_006098A8 */

/* localdecomp:start func_L39_00609998 */
extern s32 mp_wait_sema(s32);

/* from rac2-decomp's func_00350B70, renamed */
/* Commits bytes written into the video input buffer, under its semaphore. */
void vi_buf_end_put_mp(struct ViBufEndRecord *vi_buf, s32 bytes) {
    mp_wait_sema(vi_buf->unk_40);
    vi_buf->unk_14 += bytes;
    vi_buf->unk_48 = bytes + vi_buf->unk_48;
    mp_signal_sema(vi_buf->unk_40);
}
/* localdecomp:end func_L39_00609998 */

/* localdecomp:start func_L39_006099F0 */
extern void vendor_skin_step_empty(void *);
extern s32 vi_buf_dma_index(void *s, u32 madr);
extern void make_dma_tag(u32 p, u32 a, s32 b, s32 c);
extern u8 D_L39_002457A0[];

/* from the front end's `video_input_ring_add_dma` */
/* Feeds the IPU: stops its input DMA, retires the blocks already consumed, appends tags for
   newly filled 2 KB blocks and restarts the channel. Returns 0 if the buffer has been stopped,
   else 1. */
s32 vi_buf_add_dma_mp(ViBufMp *vi_buf) {
    s32 relink = 0;
    u32 chcr;
    s32 dma_index;
    s32 consumed;
    s32 new_blocks;
    s32 next_index;
    s32 i;

    mp_wait_sema(vi_buf->sema);
    if (vi_buf->active == 0) {
        vendor_skin_step_empty(D_L39_002457A0);
        return 0;
    }
    dma_ipu_to_set_chcr_mp(5);
    chcr = *(volatile u32 *)0x1000B400;
    dma_index = vi_buf_dma_index(vi_buf, *(volatile u32 *)0x1000B410);
    consumed = (dma_index + vi_buf->block_count - vi_buf->read_index) % vi_buf->block_count;
    new_blocks = vi_buf->pending_bytes / 0x800;
    vi_buf->pending_bytes = vi_buf->pending_bytes - new_blocks * 0x800;
    vi_buf->read_index = (vi_buf->read_index + consumed) % vi_buf->block_count;
    vi_buf->queued_blocks = vi_buf->queued_blocks - consumed;
    next_index = (vi_buf->read_index + vi_buf->queued_blocks) % vi_buf->block_count;
    if (new_blocks > 0) {
        s32 m1 = vi_buf->block_count - 1;
        s32 last_index = (vi_buf->read_index + vi_buf->queued_blocks + m1) % vi_buf->block_count;
        make_dma_tag(vi_buf->tags + last_index * 16, vi_buf->data + last_index * 0x800, 3, 0x80);
        relink = 1;
    }
    {
        s32 index = next_index;
        for (i = 0; i < new_blocks; i++) {
            s32 tag_id = i != new_blocks - 1 ? 3 : 0;
            make_dma_tag(vi_buf->tags + index * 16, vi_buf->data + index * 0x800, tag_id, 0x80);
            index = (index + 1) % vi_buf->block_count;
        }
    }
    vi_buf->queued_blocks = vi_buf->queued_blocks + new_blocks;
    if (vi_buf->queued_blocks != 0) {
        if (relink) {
            chcr = (chcr & 0xFFFFFFF) | 0x30000000;
        }
        dma_ipu_to_set_chcr_mp(chcr | 0x100);
    }
    mp_signal_sema(vi_buf->sema);
    return 1;
}
/* localdecomp:end func_L39_006099F0 */

/* localdecomp:start func_L39_00609BD8 */

/* Stops the IPU's DMA channels and saves their registers and the IPU's state in the buffer, so
   that `vi_buf_restart_dma_mp` can resume. Returns 1. */
int vi_buf_stop_dma_mp(struct ClassL39_00609bd8ViBuf *vi_buf)
{
    mp_wait_sema(vi_buf->unk_40);
    vi_buf->unk_44 = 0;
    dma_ipu_to_set_chcr_mp(5);
    vi_buf->unk_1C = *(volatile int *)0x1000B410;
    vi_buf->unk_20 = *(volatile int *)0x1000B430;
    vi_buf->unk_24 = *(volatile int *)0x1000B420;
    vi_buf->unk_28 = *(volatile int *)0x1000B400;
    if (*(volatile int *)0x10002010 & 0xF0)
        while (*(volatile int *)0x10002010 & 0xF0)
            ;
    dma_ipu_from_set_chcr_mp(0);
    vi_buf->unk_2C = *(volatile int *)0x1000B010;
    vi_buf->unk_30 = *(volatile int *)0x1000B020;
    vi_buf->unk_34 = *(volatile int *)0x1000B000;
    vi_buf->unk_38 = *(volatile int *)0x10002020;
    vi_buf->unk_3C = *(volatile int *)0x10002010;
    mp_signal_sema(vi_buf->unk_40);
    return 1;
}
/* localdecomp:end func_L39_00609BD8 */

/* localdecomp:start func_L39_00609CE8 */
extern s32 vi_buf_dma_index();
/* Resumes decoding after `vi_buf_stop_dma_mp`: rewinds the input DMA by the data the IPU had
   buffered but not decoded, then restores both DMA channels and the IPU bit position. Returns 1. */
s32 vi_buf_restart_dma_mp(ViBufMp *vi_buf) {
    u32 saved_bp = vi_buf->saved_ipu_bp;
    u32 bit_pos = saved_bp & 0x7F;
    u32 fifo_qwords = ((saved_bp >> 16) & 3) + ((saved_bp >> 8) & 0xF);
    u32 madr = vi_buf->saved_in_madr - fifo_qwords * 16;
    u32 qwc = vi_buf->saved_in_qwc + fifo_qwords;
    u32 chcr = vi_buf->saved_in_chcr | 0x100;
    u32 tadr = vi_buf->saved_in_tadr;
    mp_wait_sema(vi_buf->sema);
    if (madr < vi_buf->data) {
        s32 tag;
        s32 m;
        qwc = (vi_buf->data - madr) >> 4;
        tadr = vi_buf->tags & 0xFFFFFFF;
        madr += vi_buf->block_count << 11;
        tag = 0;
        if (vi_buf->saved_in_madr != vi_buf->data) {
            tag = vi_buf->saved_in_madr == vi_buf->data + (vi_buf->block_count << 11) ? 0 : 3;
        }
        chcr = (vi_buf->saved_in_chcr & 0xFFFFFFF) | (tag << 28) | 0x100;
        m = (vi_buf->block_count - vi_buf->read_index) % vi_buf->block_count;
        if (m < 0 || m >= vi_buf->queued_blocks) {
            vi_buf->read_index = vi_buf->block_count - 1;
            vi_buf->queued_blocks = vi_buf->queued_blocks + 1;
        }
    } else {
        s32 saved_index = vi_buf_dma_index(vi_buf, vi_buf->saved_in_madr);
        s32 rewound_index = vi_buf_dma_index(vi_buf, madr);
        if (saved_index != rewound_index) {
            s32 tag;
            s32 m;
            tadr = (vi_buf->tags + saved_index * 16) & 0xFFFFFFF;
            qwc = (vi_buf->data + (saved_index << 11) - madr) >> 4;
            tag = vi_buf->data + (vi_buf->saved_in_madr - vi_buf->data) % (u32)(vi_buf->block_count << 11) == vi_buf->data + (((vi_buf->read_index + vi_buf->queued_blocks) % vi_buf->block_count) << 11) ? 0 : 3;
            chcr = (vi_buf->saved_in_chcr & 0xFFFFFFF) | (tag << 28) | 0x100;
            m = (rewound_index + vi_buf->block_count - vi_buf->read_index) % vi_buf->block_count;
            if (m < 0 || m >= vi_buf->queued_blocks) {
                vi_buf->read_index = rewound_index;
                vi_buf->queued_blocks = vi_buf->queued_blocks + 1;
            }
        }
    }
    if (vi_buf->saved_out_madr != 0 && vi_buf->saved_out_qwc != 0) {
        *(volatile u32 *)0x1000B010 = vi_buf->saved_out_madr;
        *(volatile u32 *)0x1000B020 = vi_buf->saved_out_qwc;
        dma_ipu_from_set_chcr_mp(vi_buf->saved_out_chcr | 0x100);
    }
    if (vi_buf->queued_blocks != 0) {
        if (*(volatile s32 *)0x10002010 < 0) { do {} while (*(volatile s32 *)0x10002010 < 0); }
        *(volatile u32 *)0x10002000 = bit_pos;
        if (*(volatile s32 *)0x10002010 < 0) { do {} while (*(volatile s32 *)0x10002010 < 0); }
    }
    *(volatile u32 *)0x1000B410 = madr;
    *(volatile u32 *)0x1000B430 = tadr;
    *(volatile u32 *)0x1000B420 = qwc;
    if (vi_buf->queued_blocks != 0) {
        dma_ipu_to_set_chcr_mp(chcr);
    }
    *(volatile u32 *)0x10002010 = vi_buf->saved_ipu_ctrl;
    vi_buf->active = 1;
    mp_signal_sema(vi_buf->sema);
    return 1;
}
/* localdecomp:end func_L39_00609CE8 */

/* localdecomp:start func_L39_00609FF8 */
extern void mp_delete_sema(s32);
/* Shuts down the video input buffer: stops the IPU input DMA and deletes its semaphore. Returns
   1. */
s32 vi_buf_delete_mp(struct ViBufFlushViBuf *vi_buf) {
    dma_ipu_to_set_chcr_mp(5);
    *(volatile u32 *)0x1000B420 = 0;
    *(volatile u32 *)0x1000B410 = 0;
    *(volatile u32 *)0x1000B430 = 0;
    mp_delete_sema(vi_buf->unk_40);
    return 1;
}
/* localdecomp:end func_L39_00609FF8 */

/* localdecomp:start func_L39_0060A050 */
/* Returns the number of bytes held in the video input buffer: whole queued blocks plus the
   pending bytes. */
s32 vi_buf_count_mp(struct ViBufCountRecord3 *vi_buf) {
    s32 bytes;

    mp_wait_sema((vi_buf->unk_40));
    bytes = ((vi_buf->unk_10) << 0xB) + (vi_buf->unk_14);
    mp_signal_sema((vi_buf->unk_40));
    return bytes;
}
/* localdecomp:end func_L39_0060A050 */

/* localdecomp:start func_L39_0060A0A0 */

/* from rac2-decomp's func_003512B8, renamed */
/* Rounds the pending byte count up to a whole 2 KB block so that the last data can be sent. */
void vi_buf_flush_mp(struct ViBufFlushViBuf *vi_buf) {
    mp_wait_sema(vi_buf->unk_40);
    vi_buf->unk_14 = (vi_buf->unk_14 + 0x7ff) / 0x800 * 0x800;
    mp_signal_sema(vi_buf->unk_40);
}
/* localdecomp:end func_L39_0060A0A0 */
