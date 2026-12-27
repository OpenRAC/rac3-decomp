#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/system/copy_to_ring_areas.h"
#include "structs/boot_elf_records.h"
#include "structs/movie_types.h"
#include "structs/system_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 read_buf_begin_put(u8 *, void **);
extern s32 movie_file_read();
extern void read_buffer_end_put(u8 *, s32);
extern s32 read_buf_begin_get(u8 *, u8 **);
extern s32 read_buf_end_get();
extern void read_buffer_create();
extern s32 video_dec_create(s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 read_buffer_delete();
extern s32 video_dec_delete();
extern s32 movie_file_close();
extern s32 copy_two_spans();
/* --- end of declarations from other files --- */

extern void video_dec_abort(struct VideoDecMpeg *);
extern s32 video_dec_get_state(struct VideoDecMpeg *);

extern s32 movie_error_message_front();

/* localdecomp:start func_003B1590 */
extern void mem_copy();
/* Copies two source spans into two destination spans (the two halves of a ring buffer's free
   space). Returns the number of bytes copied, or 0 without copying if they do not all fit. */
s32 copy_two_spans(u8 *dst0, s32 dst0_len, u8 *dst1, s32 dst1_len, u8 *first_src, s32 first_len, u8 *second_src, s32 second_len) {
    s32 dst0_left;
    if (dst0_len + dst1_len < first_len + second_len) return 0;
    if (first_len >= dst0_len) {
        dst0_left = dst0_len - first_len;
        mem_copy(dst0, first_src, dst0_len);
        mem_copy(dst1, first_src + dst0_len, first_len - dst0_len);
        mem_copy(dst1 + first_len - dst0_len, second_src, second_len);
    } else {
        dst0_left = dst0_len - first_len;
        if (second_len >= dst0_left) {
            mem_copy(dst0, first_src, first_len);
            mem_copy(dst0 + first_len, second_src, dst0_left);
            mem_copy(dst1, second_src + dst0_len - first_len, second_len - dst0_left);
        } else {
            mem_copy(dst0, first_src, first_len);
            mem_copy(dst0 + first_len, second_src, second_len);
        }
    }
    return first_len + second_len;
}
/* localdecomp:end func_003B1590 */

/* localdecomp:start func_003B16C0 */
/* Initializes a read ring: 0x50000 bytes of data followed by its put position, byte count and
   size. */
void read_buffer_create(void *ring) {
    MovieReadRingControl *control = &((MovieReadRing *)ring)->control;
    control->size = 0x50000;
    control->put_pos = 0;
    control->count = 0;
}
/* localdecomp:end func_003B16C0 */

/* localdecomp:start func_003B16D8 */
/* Empty: a read ring needs no cleanup. */
s32 read_buffer_delete(void) {
}
/* localdecomp:end func_003B16D8 */

/* localdecomp:start func_003B16E0 */
/* Returns the ring's free byte count and, when there is room, the address to write at. */
s32 read_buf_begin_put(u8 *ring, void **write_ptr) {
    MovieReadRingControl *control = &((MovieReadRing *)ring)->control;
    s32 free_bytes = control->size - control->count;
    if (free_bytes != 0) {
        *write_ptr = ring + control->put_pos;
    }
    return free_bytes;
}
/* localdecomp:end func_003B16E0 */

/* localdecomp:start func_003B1710 */
/* Commits up to `bytes` bytes written to the ring. */
void read_buffer_end_put(u8 *ring, s32 bytes) {
    MovieReadRingControl *control = &((MovieReadRing *)ring)->control;
    s32 accepted = control->size - control->count;
    if (bytes < accepted) accepted = bytes;
    control->count += accepted;
    control->put_pos = (control->put_pos + accepted) % control->size;
}
/* localdecomp:end func_003B1710 */

/* localdecomp:start func_003B1750 */
/* Returns the number of buffered bytes and, when there are any, the address of the oldest. */
s32 read_buf_begin_get(u8 *ring, u8 **read_ptr) {
    MovieReadRingControl *control = &((MovieReadRing *)ring)->control;
    if (control->count != 0) *read_ptr = ring + (control->put_pos - control->count + control->size) % control->size;
    return control->count;
}
/* localdecomp:end func_003B1750 */

/* localdecomp:start func_003B1790 */
/* Consumes up to `bytes` buffered bytes and returns how many were consumed. */
s32 read_buf_end_get(MovieReadRing *ring, s32 bytes) {
    s32 consumed = ring->control.count;
    if (bytes < consumed) consumed = bytes;
    ring->control.count -= consumed;
    return consumed;
}
/* localdecomp:end func_003B1790 */

/* localdecomp:start func_003B17B8 */
extern s32 movie_stream_read_pending;
/* Opens a disc stream of size_bytes starting at start_sector, with no read pending. Returns 1. */
s32 movie_file_open(s32 *file, s32 start_sector, s32 size_bytes) { movie_stream_read_pending = 0; file[2] = start_sector; file[0] = size_bytes; return 1; }
/* localdecomp:end func_003B17B8 */

/* localdecomp:start func_003B17D0 */
extern s32 CdStopRead();
extern void snd_CheckLoadInProgress(s32);
 
/* Closes the disc stream: stops the drive read and waits for it to finish. Returns 1. */
s32 movie_file_close(void) {
    CdStopRead();
    snd_CheckLoadInProgress(0);
    return 1;
}
/* localdecomp:end func_003B17D0 */

/* localdecomp:start func_003B17F8 */
__asm__(".extern D_001D87E0, 4");
typedef struct {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ s32 sector;
} MovieStreamFile;
extern char movie_sync_read_error_message[];
extern char movie_start_read_error_message[];
extern void flush_cache_syscall();
extern s32 sce_cd_get_error();
extern void libc_printf();
extern s32 cd_start_read();
/* Asynchronous disc read of `bytes` into `dest`: the first call starts a read, later calls poll
   it. Returns the number of bytes read once it has finished without error (advancing the
   stream's sector), else 0. */
s32 movie_file_read(MovieStreamFile *file, s32 dest, s32 bytes) {
    s32 result;
    u8 read_mode[3];
    result = 0;
    if (movie_stream_read_pending != 0) {
        flush_cache_syscall(2);
        if (((s32 (*)(s32))snd_CheckLoadInProgress)(1) == 0) {
            movie_stream_read_pending = 0;
            if (sce_cd_get_error() == 0) {
                result = (bytes >> 11) << 11;
                file->sector = file->sector + (bytes >> 11);
            } else {
                libc_printf(movie_sync_read_error_message);
            }
        }
    } else {
        read_mode[0] = 100;
        read_mode[1] = 0;
        read_mode[2] = 0;
        snd_CheckLoadInProgress(0);
        if (cd_start_read(file->sector, bytes >> 11, dest, read_mode) != 0) {
            movie_stream_read_pending = 1;
        } else {
            libc_printf(movie_start_read_error_message);
        }
        result = 0;
    }
    return result;
}
/* localdecomp:end func_003B17F8 */

/* localdecomp:start func_003B18E8 */
typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
} S_ABF88;
/* Converts an input DMA address to the index of the 2 KB block it lies in; the address just past
   the tag list counts as block 0. */
s32 vi_buf_dma_index(S_ABF88 *vi, s32 dma_addr) {
    s32 tags_size = vi->unk_08 * 0x10 + 0x10;
    s32 tags_end = (vi->unk_04 + tags_size) & 0xFFFFFFF;
    if (dma_addr == tags_end) {
        return 0;
    }
    return (u32)(dma_addr - vi->unk_00) >> 11;
}
/* localdecomp:end func_003B18E8 */

/* localdecomp:start func_003B1930 */
extern void DIntr(void);
extern void EIntr(void);
/* Writes `chcr` to the IPU output DMA channel's control register with the DMA controller
   suspended and interrupts off. */
void dma_ipu_from_set_chcr(s32 chcr) {
    DIntr();
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 | 0x10000;
    *(volatile u32 *)0x1000B000 = chcr;
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 & ~0x10000;
    EIntr();
}
/* localdecomp:end func_003B1930 */

/* localdecomp:start func_003B19A0 */
/* Writes `chcr` to the IPU input DMA channel's control register with the DMA controller
   suspended and interrupts off. */
void dma_ipu_to_set_chcr(s32 chcr) {
    DIntr();
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 | 0x10000;
    *(volatile u32 *)0x1000B400 = chcr;
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 & ~0x10000;
    EIntr();
}
/* localdecomp:end func_003B19A0 */

/* localdecomp:start func_003B1A10 */
/* Packs a DMA source chain tag from an address, a tag ID and a quadword count. */
void make_dma_tag(unsigned long *tag, unsigned long address, unsigned long id, unsigned long qwc) {
    *tag = (address << 32) | ((id << 32) >> 4) | ((qwc << 32) >> 32);
}
/* localdecomp:end func_003B1A10 */

/* localdecomp:start func_003B1A38 */
extern s32 create_sema_syscall();
extern s32 vi_buf_reset();
/* Creates the video input buffer over `data` (block_count blocks of 2 KB) with its DMA tag list
   and timestamp array, creates its semaphore and resets it. Returns 1. */
s32 vi_buf_create(ViBufCreateView *vi, s32 data, s32 tags, s32 block_count, s32 timestamps, s32 timestamp_count)
{  ViBufSemaParam *new_var;
  ViBufSemaParam sema_params;
  vi->unk_00 = data;
  vi->block_count = block_count;
  vi->timestamps = timestamps;
  vi->timestamp_capacity = timestamp_count;
  sema_params.unk_08 = 1;
  vi->tags = (tags & 0xFFFFFFF) | 0x20000000;
  sema_params.unk_04 = 1;
  new_var = &sema_params;
  vi->total_size = block_count << 11;
  vi->sema = create_sema_syscall(new_var);
  ((s32 (*)(void *))vi_buf_reset)(vi);
  vi->unk_48 = 0;
  return 1;
}
/* localdecomp:end func_003B1A38 */

/* localdecomp:start func_003B1AB0 */
extern void make_dma_tag_003B1AB0();

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ long no_timestamp;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
} CopyToRingAreasUnk50;

/* Resets the video input buffer: empties it and the timestamp array, builds the looping DMA tag
   chain over its 2 KB blocks and starts the IPU input channel on it. */
s32 vi_buf_reset(ViBufResetView *vi) {
    s32 i = 0;
    vi->unk_44 = 1;
    vi->unk_0C = 0;
    vi->unk_10 = 0;
    vi->unk_14 = 0;
    vi->unk_58 = 0;
    vi->unk_5C = 0;
    if (vi->unk_54 > 0) {
        long no_timestamp = -1;
        s32 offset = 0;
        do {
            i++;
            *(long *)(offset + vi->unk_50) = no_timestamp;
            ((CopyToRingAreasUnk50 *)(offset + vi->unk_50))->no_timestamp = no_timestamp;
            ((CopyToRingAreasUnk50 *)(offset + vi->unk_50))->unk_10 = 0;
            ((CopyToRingAreasUnk50 *)(offset + vi->unk_50))->unk_14 = 0;
            offset += 0x18;
        } while (i < vi->unk_54);
    }
    i = 0;
    while (i < vi->unk_08) {
        make_dma_tag_003B1AB0((vi->unk_04 + i * 16), (vi->unk_00 + i * 0x800) & 0xFFFFFFF, 3, 0x80);
        i++;
    }
    make_dma_tag_003B1AB0((vi->unk_04 + i * 16), vi->unk_04 & 0xFFFFFFF, 2, 0);
    *(volatile u32 *)0x1000B420 = 0;
    *(volatile u32 *)0x1000B410 = vi->unk_00 & 0xFFFFFFF;
    *(volatile u32 *)0x1000B430 = vi->unk_04 & 0xFFFFFFF;
    dma_ipu_to_set_chcr(5);
    return 1;
}
/* localdecomp:end func_003B1AB0 */

/* localdecomp:start func_003B1C10 */
extern void signal_sema_syscall(s32);
extern void wait_sema_syscall(s32);
/* Returns, as up to two pointer and length pairs, the free space of the video input buffer,
   keeping two blocks in reserve. */
void vi_buf_begin_put(vi, first_ptr, first_len, second_ptr, second_len)
    void *vi;
    s32 *first_ptr;
    s32 *first_len;
    s32 *second_ptr;
    s32 *second_len;
{
  s32 temp_2;
  s32 total_bytes;
  s32 queued_blocks;
  s32 partial_bytes;
  s32 free_bytes;
  s32 reserved_blocks;
  s32 write_pos;
  wait_sema_syscall(((ViBuf *) vi)->sema);
  queued_blocks = ((ViBuf *) vi)->queued_blocks;
  partial_bytes = ((ViBuf *) vi)->unk_14;
  reserved_blocks = queued_blocks + 2;
  total_bytes = ((ViBuf *) vi)->unk_18;
  write_pos = ((s32) ((((((ViBuf *) vi)->rewound_index) + queued_blocks) << 0xB) + partial_bytes)) % total_bytes;
  free_bytes = (((((ViBuf *) vi)->block_count) - reserved_blocks) << 0xB) - partial_bytes;
  ;
  if ((total_bytes - write_pos) >= free_bytes)
  {
    *first_ptr = (((ViBuf *) vi)->unk_00) + write_pos;
    *first_len = free_bytes;
    *second_ptr = 0;
    *second_len = 0;
  }
  else
  {
    *first_ptr = (((ViBuf *) vi)->unk_00) + write_pos;
    *first_len = (((ViBuf *) vi)->unk_18) - write_pos;
    *second_ptr = ((ViBuf *) vi)->unk_00;
    *second_len = free_bytes - ((((ViBuf *) vi)->unk_18) - write_pos);
  }
  queued_blocks = reserved_blocks;
  ((void (*)(s32, s32, s32, s32)) signal_sema_syscall)(((ViBuf *) vi)->sema, free_bytes, queued_blocks, write_pos);
}
/* localdecomp:end func_003B1C10 */

/* localdecomp:start func_003B1D00 */
extern s32 wait_sema_syscall_short(s32);
extern void signal_sema_syscall_short(s32);
/* Commits `bytes` bytes written into the video input buffer. */
void vi_buf_end_put(vi, bytes) ViBufEndPutView *vi; s32 bytes; {  /* K&R: older callers use unprototyped calls */
    wait_sema_syscall_short(vi->unk_40);
    vi->unk_14 += bytes;
    vi->unk_48 = bytes + vi->unk_48;
    signal_sema_syscall_short(vi->unk_40);
}
/* localdecomp:end func_003B1D00 */

/* localdecomp:start func_003B1D58 */
extern void make_dma_tag_003B1D58();
extern u8 vi_buf_dma_inactive_message[];
/* Feeds the IPU: stops its input DMA, retires the blocks already consumed, appends tags for
   newly filled 2 KB blocks and restarts the channel. Returns 0 if the buffer has been stopped,
   else 1. */
s32 video_input_ring_add_dma(ViBufAddDmaView *vi) {
    s32 relink = 0;
    u32 chcr;
    s32 dma_index;
    s32 consumed;
    s32 new_blocks;
    s32 cur;
    s32 next_index;
    s32 i;
    wait_sema_syscall_short(vi->unk_40);
    if (vi->unk_44 == 0) {
        movie_error_message_front(vi_buf_dma_inactive_message);
        return 0;
    }
    dma_ipu_to_set_chcr(5);
    chcr = *(volatile u32 *)0x1000B400;
    dma_index = vi_buf_dma_index(vi, *(volatile u32 *)0x1000B410);
    consumed = (dma_index + vi->unk_08 - vi->unk_0C) % vi->unk_08;
    new_blocks = vi->unk_14 / 0x800;
    vi->unk_14 = vi->unk_14 - new_blocks * 0x800;
    vi->unk_0C = (vi->unk_0C + consumed) % vi->unk_08;
    vi->unk_10 = vi->unk_10 - consumed;
    next_index = (vi->unk_0C + vi->unk_10) % vi->unk_08;
    if (new_blocks > 0) {
        s32 m1 = vi->unk_08 - 1;
        s32 last_index = (vi->unk_0C + vi->unk_10 + m1) % vi->unk_08;
        make_dma_tag_003B1D58(vi->unk_04 + last_index * 16, vi->unk_00 + last_index * 0x800, 3, 0x80);
        relink = 1;
    }
    {
        s32 index = next_index;
        for (i = 0; i < new_blocks; i++) {
            s32 tag_id = i != new_blocks - 1 ? 3 : 0;
        make_dma_tag_003B1D58(vi->unk_04 + index * 16, vi->unk_00 + index * 0x800, tag_id, 0x80);
            index = (index + 1) % vi->unk_08;
        }
    }
    vi->unk_10 = vi->unk_10 + new_blocks;
    if (vi->unk_10 != 0) {
        if (relink) {
            chcr = (chcr & 0xFFFFFFF) | 0x30000000;
        }
        dma_ipu_to_set_chcr(chcr | 0x100);
    }
    signal_sema_syscall_short(vi->unk_40);
    return 1;
}
/* localdecomp:end func_003B1D58 */

/* localdecomp:start func_003B1F40 */
extern void dma_ipu_to_set_chcr(s32);
extern void dma_ipu_from_set_chcr(s32);
/* Stops the IPU's DMA channels and saves the channel registers and IPU state in the buffer, so
   that `vi_buf_restart_dma` can resume. Returns 1. */
s32 vi_buf_stop_dma(struct ViBufStopRecord *vi) {
    wait_sema_syscall_short(vi->unk_40);
    vi->unk_44 = 0;
    dma_ipu_to_set_chcr(5);
    vi->unk_1C = *(volatile s32 *)0x1000B410;
    vi->unk_20 = *(volatile s32 *)0x1000B430;
    vi->unk_24 = *(volatile s32 *)0x1000B420;
    vi->unk_28 = *(volatile s32 *)0x1000B400;
    if (*(volatile s32 *)0x10002010 & 0xF0) { do {} while (*(volatile s32 *)0x10002010 & 0xF0); }
    dma_ipu_from_set_chcr(0);
    vi->unk_2C = *(volatile s32 *)0x1000B010;
    vi->unk_30 = *(volatile s32 *)0x1000B020;
    vi->unk_34 = *(volatile s32 *)0x1000B000;
    vi->unk_38 = *(volatile s32 *)0x10002020;
    vi->unk_3C = *(volatile s32 *)0x10002010;
    signal_sema_syscall_short(vi->unk_40);
    return 1;
}
/* localdecomp:end func_003B1F40 */

/* localdecomp:start func_003B2050 */
extern s32 vi_buf_dma_index();
/* Resumes decoding after `vi_buf_stop_dma`: rewinds the input DMA by the data still in the IPU's
   input FIFO, clears the IPU to the saved bit position and restores both DMA channels. Returns
   1. */
s32 vi_buf_restart_dma(ViBuf *vi) {
    u32 saved_bp = vi->saved_bp;
    u32 bit_pos = saved_bp & 0x7F;
    u32 fifo_qwords = ((saved_bp >> 16) & 3) + ((saved_bp >> 8) & 0xF);
    u32 madr = vi->dma - fifo_qwords * 16;
    u32 qwc = vi->saved_in_qwc + fifo_qwords;
    u32 chcr = vi->saved_in_chcr | 0x100;
    u32 tadr = vi->tadr;
    wait_sema_syscall_short(vi->sema);
    if (madr < vi->unk_00) {
        s32 tag;
        s32 m;
        qwc = (vi->unk_00 - madr) >> 4;
        tadr = vi->tags & 0xFFFFFFF;
        madr += vi->block_count << 11;
        tag = 0;
        if (vi->dma != vi->unk_00) {
            tag = vi->dma == vi->unk_00 + (vi->block_count << 11) ? 0 : 3;
        }
        chcr = (vi->saved_in_chcr & 0xFFFFFFF) | (tag << 28) | 0x100;
        m = (vi->block_count - vi->rewound_index) % vi->block_count;
        if (m < 0 || m >= vi->queued_blocks) {
            vi->rewound_index = vi->block_count - 1;
            vi->queued_blocks = vi->queued_blocks + 1;
        }
    } else {
        s32 saved_index = vi_buf_dma_index(vi, vi->dma);
        s32 rewound_index = vi_buf_dma_index(vi, madr);
        if (saved_index != rewound_index) {
            s32 tag;
            s32 m;
            tadr = (vi->tags + saved_index * 16) & 0xFFFFFFF;
            qwc = (vi->unk_00 + (saved_index << 11) - madr) >> 4;
            tag = vi->unk_00 + (vi->dma - vi->unk_00) % (u32)(vi->block_count << 11) == vi->unk_00 + (((vi->rewound_index + vi->queued_blocks) % vi->block_count) << 11) ? 0 : 3;
            chcr = (vi->saved_in_chcr & 0xFFFFFFF) | (tag << 28) | 0x100;
            m = (rewound_index + vi->block_count - vi->rewound_index) % vi->block_count;
            if (m < 0 || m >= vi->queued_blocks) {
                vi->rewound_index = rewound_index;
                vi->queued_blocks = vi->queued_blocks + 1;
            }
        }
    }
    if (vi->saved_out_madr != 0 && vi->saved_out_qwc != 0) {
        *(volatile u32 *)0x1000B010 = vi->saved_out_madr;
        *(volatile u32 *)0x1000B020 = vi->saved_out_qwc;
        dma_ipu_from_set_chcr(vi->saved_out_chcr | 0x100);
    }
    if (vi->queued_blocks != 0) {
        if (*(volatile s32 *)0x10002010 < 0) { do {} while (*(volatile s32 *)0x10002010 < 0); }
        *(volatile u32 *)0x10002000 = bit_pos;
        if (*(volatile s32 *)0x10002010 < 0) { do {} while (*(volatile s32 *)0x10002010 < 0); }
    }
    *(volatile u32 *)0x1000B410 = madr;
    *(volatile u32 *)0x1000B430 = tadr;
    *(volatile u32 *)0x1000B420 = qwc;
    if (vi->queued_blocks != 0) {
        dma_ipu_to_set_chcr(chcr);
    }
    *(volatile u32 *)0x10002010 = vi->saved_ipu_ctrl;
    vi->active = 1;
    signal_sema_syscall_short(vi->sema);
    return 1;
}
/* localdecomp:end func_003B2050 */

/* localdecomp:start func_003B2360 */
extern void delete_sema_syscall(s32);
/* Stops the input DMA channel and deletes the buffer's semaphore. Returns 1. */
s32 vi_buf_delete(struct ViBufStopRecord *vi) {
    dma_ipu_to_set_chcr(5);
    *(volatile u32 *)0x1000B420 = 0;
    *(volatile u32 *)0x1000B410 = 0;
    *(volatile u32 *)0x1000B430 = 0;
    delete_sema_syscall(vi->unk_40);
    return 1;
}
/* localdecomp:end func_003B2360 */

/* localdecomp:start func_003B23B8 */
/* Returns the number of bytes held in the video input buffer: whole queued blocks plus the
   pending bytes. */
s32 vi_buf_count(struct ViBufCountRecord *vi) {
    s32 bytes;
    wait_sema_syscall(vi->unk_40);
    bytes = (vi->unk_10 << 11) + vi->unk_14;
    signal_sema_syscall(vi->unk_40);
    return bytes;
}
/* localdecomp:end func_003B23B8 */

/* localdecomp:start func_003B2408 */
/* Rounds the pending byte count up to a whole 2 KB block so that the last data can be sent. */
void video_input_ring_pad_block(VideoDecInputCountView *vi) {
    wait_sema_syscall_short(vi->unk_40);
    vi->unk_14 = (vi->unk_14 + 0x7FF) / 0x800 * 0x800;
    signal_sema_syscall_short(vi->unk_40);
}
/* localdecomp:end func_003B2408 */

/* localdecomp:start func_003B2460 */
typedef struct { long pts; long dts; s32 pos; s32 len; } ViBufTimeStamp;
typedef struct {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 unk_0C[0x44];
    /* 0x50 */ ViBufTimeStamp *unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ s32 count;
    /* 0x5C */ s32 unk_5C;
} S_ACB00a;
/* Trims or drops the oldest queued timestamps whose data the new entry's bytes overwrite.
   Returns 0. */
s32 vi_buf_trim_time_stamps(S_ACB00a *vi, ViBufTimeStamp *new_stamp) {
    s32 total_bytes;
    s32 index;
    s32 overlapping;
    ViBufTimeStamp *entry;
    s32 overlap;
    s32 pos;
    s32 rem;
    s32 count;
    long lim;

    overlapping = 1;
    index = (vi->unk_5C - vi->count + vi->unk_54) % vi->unk_54;
    total_bytes = vi->unk_08 << 11;
    if (vi->count > 0) {
        entry = &vi->unk_50[index];
        if (entry->len != 0 && new_stamp->len != 0) {
            lim = -1;
            do {
                pos = entry->pos;
                if ((pos + total_bytes - new_stamp->pos) % total_bytes < new_stamp->len) {
                    overlap = new_stamp->pos + new_stamp->len - pos;
                    if (entry->len < overlap) overlap = entry->len;
                    rem = entry->len - overlap;
                    entry->len = rem;
                    entry->pos = (pos + overlap) % total_bytes;
                    if (rem == 0) {
                        if (entry->pts >= 0) {
                            entry->pts = lim;
                            entry->dts = lim;
                            entry->pos = 0;
                            entry->len = 0;
                        }
                        count = vi->count - 1;
                        if (count < 0) count = 0;
                        vi->count = count;
                    }
                } else {
                    overlapping = 0;
                }
                index = (index + 1) % vi->unk_54;
                if (!overlapping) break;
                {
                    s32 off = index * sizeof(ViBufTimeStamp);
                    /* fence: keeps retail's $v0/$v1 for the offset and the f50 load */
                    __asm__("" : "+r"(off));
                    entry = (ViBufTimeStamp *)((u8 *)vi->unk_50 + off);
                }
                pos = entry->len;
                if (pos == 0) break;
            } while (new_stamp->len != 0);
        }
    }
    return 0;
}
/* localdecomp:end func_003B2460 */

/* localdecomp:start func_003B2590 */
typedef struct {
    /* 0x00 */ u8 unk_00[0x40];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ u8 unk_44[0xC];
    /* 0x50 */ ViBufTimeStamp *unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ s32 unk_5C;
} S_CCa;
extern s32 vi_buf_trim_time_stamps();
/* Queues a timestamp entry for a span of video input data, skipping one with neither a PTS nor a
   DTS. Returns 0 if the queue is full. */
s32 vi_buf_put_time_stamp(S_CCa *vi, ViBufTimeStamp *stamp) {
    s32 accepted = 0;
    wait_sema_syscall_short(vi->unk_40);
    if (vi->unk_58 < vi->unk_54) {
        vi_buf_trim_time_stamps(vi, stamp);
        if (stamp->pts >= 0 || stamp->dts >= 0) {
        vi->unk_50[vi->unk_5C].pts = stamp->pts;
        vi->unk_50[vi->unk_5C].dts = stamp->dts;
        vi->unk_50[vi->unk_5C].pos = stamp->pos;
        vi->unk_50[vi->unk_5C].len = stamp->len;
        vi->unk_58 = vi->unk_58 + 1;
        vi->unk_5C = (vi->unk_5C + 1) % vi->unk_54;
        }
        accepted = 1;
    }
    signal_sema_syscall_short(vi->unk_40);
    return accepted;
}
/* localdecomp:end func_003B2590 */

/* localdecomp:start func_003B2698 */
typedef struct { long unk_00; long dts; s32 unk_10; s32 unk_14; } E_3ACD38;
typedef struct {
    /* 0x00 */ u8 *unk_00;
    /* 0x04 */ u8 unk_04[4];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 unk_0C[0x2C];
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ u8 unk_3C[4];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ u8 unk_44[0xC];
    /* 0x50 */ E_3ACD38 *unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ s32 count;
    /* 0x5C */ s32 head;
} S_3ACD38;
typedef struct { long pts, dts; } MpegPtsDts;
/* Finds the queued timestamp for the position the IPU is reading, writes its PTS and DTS to
   `out` (-1 for both if there is none) and removes them from the queue. Returns 1. */
s32 vi_buf_get_timestamp(S_3ACD38 *vi, MpegPtsDts *out) {
    s32 found = 0;
    u32 dma_addr;
    s32 total_bytes;
    s32 count, i, index;
    u32 ipu_bp;
    s32 bit_pos;
    s32 read_pos, head;
    dma_addr = *(volatile u32 *)0x1000B410;
    ipu_bp = *(volatile u32 *)0x10002020;
    bit_pos = vi->unk_38 & 0x7F;
    total_bytes = vi->unk_08 << 11;
    dma_addr -= (((ipu_bp >> 16) & 3) + ((ipu_bp >> 8) & 0xF)) << 4;
    wait_sema_syscall_short(vi->unk_40);
    out->pts = -1;
    out->dts = -1;
    read_pos = (dma_addr + (bit_pos >> 3) + total_bytes - (u32)vi->unk_00) % total_bytes;
    count = vi->count;
    head = vi->head;
    for (i = 0; i < count && !found; i++) {
        index = (head - count + vi->unk_54 + i) % vi->unk_54;
        if ((read_pos + total_bytes - vi->unk_50[index].unk_10) % total_bytes < vi->unk_50[index].unk_14) {
            found = 1;
            out->pts = vi->unk_50[index].unk_00;
            out->dts = vi->unk_50[index].dts;
            vi->unk_50[index].unk_00 = -1;
            vi->unk_50[index].dts = -1;
            vi->count -= vi->count < 2 ? vi->count : 1;
        }
    }
    signal_sema_syscall_short(vi->unk_40);
    return 1;
}
/* localdecomp:end func_003B2698 */

/* localdecomp:start func_003B2830 */
extern void video_dec_clear_state(struct VideoDecMpeg *);
extern s32 video_dec_error_callback();
extern s32 mpeg_nodata_callback();
extern s32 mpeg_stop_dma_callback();
extern s32 mpeg_restart_dma_callback();
extern s32 mpeg_time_stamp_callback();
extern void vi_buf_create_003B2830(s32, s32, s32, s32, s32, s32);
extern void sce_mpeg_create(void);
extern void mpeg_add_callback(s32, s32, void *, s32);
/* Creates the video decoder: initializes the MPEG library instance with its work area, installs
   the error, no-data, stop-DMA, restart-DMA and timestamp callbacks and creates the video input
   buffer. Returns 1. */
s32 video_dec_create(s32 dec, s32 work_area, s32 work_size, s32 data, s32 tags, s32 block_count, s32 timestamps, s32 timestamp_count) {
    sce_mpeg_create();
    mpeg_add_callback(dec, 0, &video_dec_error_callback, 0);
    mpeg_add_callback(dec, 1, &mpeg_nodata_callback, 0);
    mpeg_add_callback(dec, 2, &mpeg_stop_dma_callback, 0);
    mpeg_add_callback(dec, 3, &mpeg_restart_dma_callback, 0);
    mpeg_add_callback(dec, 5, &mpeg_time_stamp_callback, 0);
    video_dec_clear_state((void *)dec);
    vi_buf_create_003B2830(dec + 0x48, data, tags, block_count, timestamps, timestamp_count);
    return 1;
}
/* localdecomp:end func_003B2830 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003B2930);

/* localdecomp:start func_003B2938 */
extern void mpeg_add_stream_callback();
 
/* Registers a stream callback with the MPEG decoder through `mpeg_add_stream_callback`, passing the arguments
   on, and returns 1. */
s32 video_dec_set_stream(void) {
    mpeg_add_stream_callback();
    return 1;
}
/* localdecomp:end func_003B2938 */

/* localdecomp:start func_003B2958 */
/* Gets the free space of the decoder's video input buffer; the output pointers are passed
   through. */
s32 video_dec_begin_put(s32 dec) {
    vi_buf_begin_put(dec + 0x48);
}
/* localdecomp:end func_003B2958 */

/* localdecomp:start func_003B2978 */
/* Commits bytes written to the decoder's video input buffer. */
s32 video_dec_end_put(s32 dec) {
    vi_buf_end_put(dec + 0x48);
}
/* localdecomp:end func_003B2978 */

/* localdecomp:start func_003B2998 */
/* Sets the video decoder's state to 0, normal. */
void video_dec_clear_state(struct VideoDecMpeg *dec) {
    dec->state = 0;
}
/* localdecomp:end func_003B2998 */

/* localdecomp:start func_003B29A0 */
extern void mpeg_finish_stub_boot(u8 *);
/* Destroys the video decoder: deletes its input buffer and the MPEG instance. Returns 1. */
s32 video_dec_delete(u8 *dec) {
    vi_buf_delete(dec + 0x48);
    mpeg_finish_stub_boot(dec);
    return 1;
}
/* localdecomp:end func_003B29A0 */

/* localdecomp:start func_003B29D8 */
/* Asks the video decoder to abort (state 1). */
void video_dec_abort(struct VideoDecMpeg *dec) {
    dec->state = 1;
}
/* localdecomp:end func_003B29D8 */

/* localdecomp:start func_003B29E8 */
/* Returns the video decoder's state: 0 normal, 1 aborting, 2 flushing, 3 finished. */
s32 video_dec_get_state(struct VideoDecMpeg *dec) {
    return dec->state;
}
/* localdecomp:end func_003B29E8 */

/* localdecomp:start func_003B29F0 */
/* Sets the video decoder's state and returns the previous one. */
s32 video_dec_set_state(struct VideoDecMpeg *dec, s32 state) {
    s32 previous = dec->state;
    dec->state = state;
    return previous;
}
/* localdecomp:end func_003B29F0 */
