#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/system/copy_two_spans.h"
#include "structs/boot_elf_records.h"
#include "structs/frontbin_records.h"
#include "structs/globals_system.h"
#include "structs/movie_types.h"
#include "structs/system_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */


extern s32 video_dec_get_state(struct VideoDecMpeg *);

/* declarations carried from the file this was cut from */
extern void video_dec_abort(struct VideoDecMpeg *);
extern s32 read_buf_begin_put(u8 *, void **);
extern s32 movie_file_read();
extern void read_buffer_end_put(u8 *, s32);
extern s32 read_buf_begin_get(u8 *, u8 **);
extern s32 read_buf_end_get();
extern s32 video_dec_flush();
extern s32 video_dec_is_flushed(void *);
extern void read_buffer_create();
extern s32 video_dec_create(s32, s32, s32, s32, s32, s32, s32, s32);
extern void video_dec_thread();
extern s32 read_buffer_delete();
extern s32 video_dec_delete();
extern s32 movie_file_close();


/* localdecomp:start func_003B11D8 */
extern void mem_copy();
/* Copies two source spans, one after the other, into two destination spans, splitting them at
   the end of the first destination. Returns the number of bytes copied, or 0 if both sources do
   not fit. */
s32 copy_two_spans(u8 *dst1, s32 dst1_size, u8 *dst2, s32 dst2_size, u8 *src1, s32 len1, u8 *src2, s32 len2) {
    s32 first_room;
    if (dst1_size + dst2_size < len1 + len2) return 0;
    if (len1 >= dst1_size) {
        first_room = dst1_size - len1;
        mem_copy(dst1, src1, dst1_size);
        mem_copy(dst2, src1 + dst1_size, len1 - dst1_size);
        mem_copy(dst2 + len1 - dst1_size, src2, len2);
    } else {
        first_room = dst1_size - len1;
        if (len2 >= first_room) {
            mem_copy(dst1, src1, len1);
            mem_copy(dst1 + len1, src2, first_room);
            mem_copy(dst2, src2 + dst1_size - len1, len2 - first_room);
        } else {
            mem_copy(dst1, src1, len1);
            mem_copy(dst1 + len1, src2, len2);
        }
    }
    return len1 + len2;
}
/* localdecomp:end func_003B11D8 */

/* localdecomp:start func_003B1308 */
/* Resets the movie read buffer: a 0x50000-byte ring followed by its write offset, byte count and
   size. */
void read_buffer_create(void *read_buffer) {
    MovieReadRingControl *state = &((MovieReadRing *)read_buffer)->control;
    state->size = 0x50000;
    state->put_pos = 0;
    state->count = 0;
}
/* localdecomp:end func_003B1308 */

/* localdecomp:start func_003B1320 */
/* Releases the movie read buffer; there is nothing to do. */
s32 read_buffer_delete(void) {
}
/* localdecomp:end func_003B1320 */

/* localdecomp:start func_003B1328 */
/* Returns the free space in the read buffer and, if there is any, stores the write position in
   *out. */
s32 read_buf_begin_put(u8 *read_buffer, void **out) {
    MovieReadRingControl *state = &((MovieReadRing *)read_buffer)->control;
    s32 free_size = state->size - state->count;
    if (free_size != 0) {
        *out = read_buffer + state->put_pos;
    }
    return free_size;
}
/* localdecomp:end func_003B1328 */

/* localdecomp:start func_003B1358 */
/* Records that bytes have been written to the read buffer: advances the write offset and count,
   limited to the free space. */
void read_buffer_end_put(u8 *read_buffer, s32 size) {
    MovieReadRingControl *state = &((MovieReadRing *)read_buffer)->control;
    s32 free_size = state->size - state->count;
    if (size < free_size) free_size = size;
    state->count += free_size;
    state->put_pos = (state->put_pos + free_size) % state->size;
}
/* localdecomp:end func_003B1358 */

/* localdecomp:start func_003B1398 */
/* Returns the number of bytes waiting in the read buffer and, if there are any, stores the read
   position in *out. */
s32 read_buf_begin_get(u8 *read_buffer, u8 **out) {
    MovieReadRingControl *state = &((MovieReadRing *)read_buffer)->control;
    if (state->count != 0) *out = read_buffer + (state->put_pos - state->count + state->size) % state->size;
    return state->count;
}
/* localdecomp:end func_003B1398 */

/* localdecomp:start func_003B13D8 */
/* Consumes up to the given number of bytes from the read buffer and returns how many were
   consumed. */
s32 read_buf_end_get(MovieReadRing *read_buffer, s32 size) {
    s32 used = read_buffer->control.count;
    if (size < used) used = size;
    read_buffer->control.count -= used;
    return used;
}
/* localdecomp:end func_003B13D8 */

/* localdecomp:start func_003B1400 */
extern s32 movie_file_read_pending;
/* Opens the movie file as a run of disc sectors: stores its first sector and size and clears the
   read-pending flag. Returns 1. */
s32 movie_file_open(s32 *file, s32 start_sector, s32 size) { movie_file_read_pending = 0; file[2] = start_sector; file[0] = size; return 1; }
/* localdecomp:end func_003B1400 */

/* localdecomp:start func_003B1418 */
extern s32 CdStopRead();
extern void snd_CheckLoadInProgress(s32);
 
/* Closes the movie file: stops the disc read. Returns 1. */
s32 movie_file_close(void) {
    CdStopRead();
    snd_CheckLoadInProgress(0);
    return 1;
}
/* localdecomp:end func_003B1418 */

/* localdecomp:start func_003B1440 */
__asm__(".extern D_001D87E0, 4");
typedef struct {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ s32 lba;
} MovieStreamFile;
extern char movie_cd_sync_error_message[];
extern char movie_cd_start_error_message[];
extern void flush_cache_syscall();
extern s32 sce_cd_get_error();
extern void libc_printf();
extern s32 cd_start_read();
/* Reads the next part of the movie file without blocking. The first call starts a disc read; a
   later call returns the number of bytes read (whole 2048-byte sectors) once it has finished,
   and 0 until then. */
s32 movie_file_read(MovieStreamFile *file, s32 dest, s32 size) {
    s32 bytes_read;
    u8 buf[3];
    bytes_read = 0;
    if (movie_file_read_pending != 0) {
        flush_cache_syscall(2);
        if (((s32 (*)(s32))snd_CheckLoadInProgress)(1) == 0) {
            movie_file_read_pending = 0;
            if (sce_cd_get_error() == 0) {
                bytes_read = (size >> 11) << 11;
                file->lba = file->lba + (size >> 11);
            } else {
                libc_printf(movie_cd_sync_error_message);
            }
        }
    } else {
        buf[0] = 100;
        buf[1] = 0;
        buf[2] = 0;
        snd_CheckLoadInProgress(0);
        if (cd_start_read(file->lba, size >> 11, dest, buf) != 0) {
            movie_file_read_pending = 1;
        } else {
            libc_printf(movie_cd_start_error_message);
        }
        bytes_read = 0;
    }
    return bytes_read;
}
/* localdecomp:end func_003B1440 */

/* localdecomp:start func_003B1530 */
typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
} ViBufAddressView;
/* Returns which 2048-byte block of the video input ring a DMA address is in, or 0 for the
   address just past the ring's tag list. */
s32 vi_buf_dma_index(ViBufAddressView *vi_buf, s32 address) {
    s32 tags_size = vi_buf->unk_08 * 0x10 + 0x10;
    s32 tags_end = (vi_buf->unk_04 + tags_size) & 0xFFFFFFF;
    if (address == tags_end) {
        return 0;
    }
    return (u32)(address - vi_buf->unk_00) >> 11;
}
/* localdecomp:end func_003B1530 */

/* localdecomp:start func_003B1578 */
extern void DIntr(void);
extern void EIntr(void);
/* Writes value to the control register of the IPU output DMA channel (channel 3), with the DMA
   controller suspended. */
void dma_ipu_from_set_chcr(s32 value) {
    DIntr();
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 | 0x10000;
    *(volatile u32 *)0x1000B000 = value;
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 & ~0x10000;
    EIntr();
}
/* localdecomp:end func_003B1578 */

/* localdecomp:start func_003B15E8 */
/* Writes value to the control register of the IPU input DMA channel (channel 4), with the DMA
   controller suspended. */
void dma_ipu_to_set_chcr(s32 value) {
    DIntr();
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 | 0x10000;
    *(volatile u32 *)0x1000B400 = value;
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 & ~0x10000;
    EIntr();
}
/* localdecomp:end func_003B15E8 */

/* localdecomp:start func_003B1658 */
/* Builds a DMA source chain tag from a data address, tag id and quadword count. */
void make_dma_tag(unsigned long *tag, unsigned long address, unsigned long id, unsigned long qwc) {
    *tag = (address << 32) | ((id << 32) >> 4) | ((qwc << 32) >> 32);
}
/* localdecomp:end func_003B1658 */

/* localdecomp:start func_003B1680 */
extern s32 create_sema_syscall();
extern s32 vi_buf_reset();
/* Sets up the movie's video input ring: data blocks of 2048 bytes, their DMA tag list and a time
   stamp queue, and creates its semaphore. Returns 1. */
s32 vi_buf_create(ViBufCreateView *vi_buf, s32 data, s32 tags, s32 block_count, s32 time_stamps, s32 time_stamp_count)
{  ViBufSemaParam *new_var;
  ViBufSemaParam semaphore_param;
  vi_buf->unk_00 = data;
  vi_buf->block_count = block_count;
  vi_buf->timestamps = time_stamps;
  vi_buf->timestamp_capacity = time_stamp_count;
  semaphore_param.unk_08 = 1;
  vi_buf->tags = (tags & 0xFFFFFFF) | 0x20000000;
  semaphore_param.unk_04 = 1;
  new_var = &semaphore_param;
  vi_buf->total_size = block_count << 11;
  vi_buf->sema = create_sema_syscall(new_var);
  ((s32 (*)(void *))vi_buf_reset)(vi_buf);
  vi_buf->unk_48 = 0;
  return 1;
}
/* localdecomp:end func_003B1680 */

/* localdecomp:start func_003B16F8 */
extern void make_dma_tag_003B16F8();

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ long unk_08;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
} CopyTwoSpansUnk50;

/* Empties the video input ring and its time stamp queue, rebuilds the tag list as a loop and
   points the IPU input DMA at it. Returns 1. */
s32 vi_buf_reset(ViBufResetView *vi_buf) {
    s32 i = 0;
    vi_buf->unk_44 = 1;
    vi_buf->unk_0C = 0;
    vi_buf->unk_10 = 0;
    vi_buf->unk_14 = 0;
    vi_buf->unk_58 = 0;
    vi_buf->unk_5C = 0;
    if (vi_buf->unk_54 > 0) {
        long none = -1;
        s32 off = 0;
        do {
            i++;
            *(long *)(off + vi_buf->unk_50) = none;
            ((CopyTwoSpansUnk50 *)(off + vi_buf->unk_50))->unk_08 = none;
            ((CopyTwoSpansUnk50 *)(off + vi_buf->unk_50))->unk_10 = 0;
            ((CopyTwoSpansUnk50 *)(off + vi_buf->unk_50))->unk_14 = 0;
            off += 0x18;
        } while (i < vi_buf->unk_54);
    }
    i = 0;
    while (i < vi_buf->unk_08) {
        make_dma_tag_003B16F8((vi_buf->unk_04 + i * 16), (vi_buf->unk_00 + i * 0x800) & 0xFFFFFFF, 3, 0x80);
        i++;
    }
    make_dma_tag_003B16F8((vi_buf->unk_04 + i * 16), vi_buf->unk_04 & 0xFFFFFFF, 2, 0);
    *(volatile u32 *)0x1000B420 = 0;
    *(volatile u32 *)0x1000B410 = vi_buf->unk_00 & 0xFFFFFFF;
    *(volatile u32 *)0x1000B430 = vi_buf->unk_04 & 0xFFFFFFF;
    dma_ipu_to_set_chcr(5);
    return 1;
}
/* localdecomp:end func_003B16F8 */

/* localdecomp:start func_003B1858 */
extern void signal_sema_syscall(s32);
extern void wait_sema_syscall(s32);
/* Returns the free space of the video input ring as up to two spans (the second is used when the
   space wraps around). */
void vi_buf_begin_put(vi_buf, span1, size1, span2, size2)
    void *vi_buf;
    s32 *span1;
    s32 *size1;
    s32 *span2;
    s32 *size2;
{
  s32 temp_2;
  s32 buffer_size;
  s32 dma_blocks;
  s32 pending_size;
  s32 free_size;
  s32 reserved_blocks;
  s32 write_offset;
  wait_sema_syscall(((ViBuf *) vi_buf)->sema);
  dma_blocks = ((ViBuf *) vi_buf)->queued_blocks;
  pending_size = ((ViBuf *) vi_buf)->unk_14;
  reserved_blocks = dma_blocks + 2;
  buffer_size = ((ViBuf *) vi_buf)->unk_18;
  write_offset = ((s32) ((((((ViBuf *) vi_buf)->rewound_index) + dma_blocks) << 0xB) + pending_size)) % buffer_size;
  free_size = (((((ViBuf *) vi_buf)->block_count) - reserved_blocks) << 0xB) - pending_size;
  ;
  if ((buffer_size - write_offset) >= free_size)
  {
    *span1 = (((ViBuf *) vi_buf)->unk_00) + write_offset;
    *size1 = free_size;
    *span2 = 0;
    *size2 = 0;
  }
  else
  {
    *span1 = (((ViBuf *) vi_buf)->unk_00) + write_offset;
    *size1 = (((ViBuf *) vi_buf)->unk_18) - write_offset;
    *span2 = ((ViBuf *) vi_buf)->unk_00;
    *size2 = free_size - ((((ViBuf *) vi_buf)->unk_18) - write_offset);
  }
  dma_blocks = reserved_blocks;
  ((void (*)(s32, s32, s32, s32)) signal_sema_syscall)(((ViBuf *) vi_buf)->sema, free_size, dma_blocks, write_offset);
}
/* localdecomp:end func_003B1858 */

/* localdecomp:start func_003B1948 */
extern s32 wait_sema_syscall_short(s32);
extern void signal_sema_syscall_short(s32);
/* Records that size bytes have been written to the video input ring. */
void vi_buf_end_put(vi_buf, size) ViBufEndPutView *vi_buf; s32 size; {  /* K&R: older callers use unprototyped calls */
    wait_sema_syscall_short(vi_buf->unk_40);
    vi_buf->unk_14 += size;
    vi_buf->unk_48 = size + vi_buf->unk_48;
    signal_sema_syscall_short(vi_buf->unk_40);
}
/* localdecomp:end func_003B1948 */

/* localdecomp:start func_003B19A0 */
extern void make_dma_tag_003B19A0();
extern s32 movie_error_message_front();
extern u8 movie_dma_add_inactive_message[];
/* Retires the blocks the IPU input DMA has finished with, adds DMA tags for newly filled
   2048-byte blocks and restarts the transfer. Returns 0 if the ring is not active. */
s32 video_input_ring_add_dma(ViBufAddDmaView *vi_buf) {
    s32 patched_last = 0;
    u32 chcr;
    s32 dma_block;
    s32 done_blocks;
    s32 new_blocks;
    s32 cur;
    s32 first_new;
    s32 i;
    wait_sema_syscall_short(vi_buf->unk_40);
    if (vi_buf->unk_44 == 0) {
        movie_error_message_front(movie_dma_add_inactive_message);
        return 0;
    }
    dma_ipu_to_set_chcr(5);
    chcr = *(volatile u32 *)0x1000B400;
    dma_block = vi_buf_dma_index(vi_buf, *(volatile u32 *)0x1000B410);
    done_blocks = (dma_block + vi_buf->unk_08 - vi_buf->unk_0C) % vi_buf->unk_08;
    new_blocks = vi_buf->unk_14 / 0x800;
    vi_buf->unk_14 = vi_buf->unk_14 - new_blocks * 0x800;
    vi_buf->unk_0C = (vi_buf->unk_0C + done_blocks) % vi_buf->unk_08;
    vi_buf->unk_10 = vi_buf->unk_10 - done_blocks;
    first_new = (vi_buf->unk_0C + vi_buf->unk_10) % vi_buf->unk_08;
    /* The old last tag must no longer end the chain, so it is rewritten to continue into the new
       blocks. */
    if (new_blocks > 0) {
        s32 last_offset = vi_buf->unk_08 - 1;
        s32 last_block = (vi_buf->unk_0C + vi_buf->unk_10 + last_offset) % vi_buf->unk_08;
        make_dma_tag_003B19A0(vi_buf->unk_04 + last_block * 16, vi_buf->unk_00 + last_block * 0x800, 3, 0x80);
        patched_last = 1;
    }
    {
        s32 block = first_new;
        for (i = 0; i < new_blocks; i++) {
            s32 tag_id = i != new_blocks - 1 ? 3 : 0;
        make_dma_tag_003B19A0(vi_buf->unk_04 + block * 16, vi_buf->unk_00 + block * 0x800, tag_id, 0x80);
            block = (block + 1) % vi_buf->unk_08;
        }
    }
    vi_buf->unk_10 = vi_buf->unk_10 + new_blocks;
    if (vi_buf->unk_10 != 0) {
        if (patched_last) {
            chcr = (chcr & 0xFFFFFFF) | 0x30000000;
        }
        dma_ipu_to_set_chcr(chcr | 0x100);
    }
    signal_sema_syscall_short(vi_buf->unk_40);
    return 1;
}
/* localdecomp:end func_003B19A0 */

/* localdecomp:start func_003B1B88 */
extern void dma_ipu_to_set_chcr(s32);
extern void dma_ipu_from_set_chcr(s32);
/* Stops the IPU input and output DMA channels and saves their registers and the IPU's state so
   that `vi_buf_restart_dma` can resume them. Returns 1. */
s32 vi_buf_stop_dma(struct ViBufStopRecord2 *vi_buf) {
    wait_sema_syscall_short(vi_buf->unk_40);
    vi_buf->unk_44 = 0;
    dma_ipu_to_set_chcr(5);
    vi_buf->unk_1C = *(volatile s32 *)0x1000B410;
    vi_buf->unk_20 = *(volatile s32 *)0x1000B430;
    vi_buf->unk_24 = *(volatile s32 *)0x1000B420;
    vi_buf->unk_28 = *(volatile s32 *)0x1000B400;
    if (*(volatile s32 *)0x10002010 & 0xF0) { do {} while (*(volatile s32 *)0x10002010 & 0xF0); }
    dma_ipu_from_set_chcr(0);
    vi_buf->unk_2C = *(volatile s32 *)0x1000B010;
    vi_buf->unk_30 = *(volatile s32 *)0x1000B020;
    vi_buf->unk_34 = *(volatile s32 *)0x1000B000;
    vi_buf->unk_38 = *(volatile s32 *)0x10002020;
    vi_buf->unk_3C = *(volatile s32 *)0x10002010;
    signal_sema_syscall_short(vi_buf->unk_40);
    return 1;
}
/* localdecomp:end func_003B1B88 */

/* localdecomp:start func_003B1C98 */
extern s32 vi_buf_dma_index();
/* Resumes the DMA saved by `vi_buf_stop_dma`. It backs the input address up over the data the IPU
   had buffered but not decoded, then restores both channels and the IPU bit position. Returns 1. */
s32 vi_buf_restart_dma(ViBuf *vi_buf) {
    u32 saved_bp = vi_buf->saved_bp;
    u32 bit_position = saved_bp & 0x7F;
    u32 buffered_qwords = ((saved_bp >> 16) & 3) + ((saved_bp >> 8) & 0xF);
    u32 madr = vi_buf->dma - buffered_qwords * 16;
    u32 qwc = vi_buf->saved_in_qwc + buffered_qwords;
    u32 chcr = vi_buf->saved_in_chcr | 0x100;
    u32 tadr = vi_buf->tadr;
    wait_sema_syscall_short(vi_buf->sema);
    if (madr < vi_buf->unk_00) {
        s32 tag;
        s32 m;
        qwc = (vi_buf->unk_00 - madr) >> 4;
        tadr = vi_buf->tags & 0xFFFFFFF;
        madr += vi_buf->block_count << 11;
        tag = 0;
        if (vi_buf->dma != vi_buf->unk_00) {
            tag = vi_buf->dma == vi_buf->unk_00 + (vi_buf->block_count << 11) ? 0 : 3;
        }
        chcr = (vi_buf->saved_in_chcr & 0xFFFFFFF) | (tag << 28) | 0x100;
        m = (vi_buf->block_count - vi_buf->rewound_index) % vi_buf->block_count;
        if (m < 0 || m >= vi_buf->queued_blocks) {
            vi_buf->rewound_index = vi_buf->block_count - 1;
            vi_buf->queued_blocks = vi_buf->queued_blocks + 1;
        }
    } else {
        s32 a = vi_buf_dma_index(vi_buf, vi_buf->dma);
        s32 b = vi_buf_dma_index(vi_buf, madr);
        if (a != b) {
            s32 tag;
            s32 m;
            tadr = (vi_buf->tags + a * 16) & 0xFFFFFFF;
            qwc = (vi_buf->unk_00 + (a << 11) - madr) >> 4;
            tag = vi_buf->unk_00 + (vi_buf->dma - vi_buf->unk_00) % (u32)(vi_buf->block_count << 11) == vi_buf->unk_00 + (((vi_buf->rewound_index + vi_buf->queued_blocks) % vi_buf->block_count) << 11) ? 0 : 3;
            chcr = (vi_buf->saved_in_chcr & 0xFFFFFFF) | (tag << 28) | 0x100;
            m = (b + vi_buf->block_count - vi_buf->rewound_index) % vi_buf->block_count;
            if (m < 0 || m >= vi_buf->queued_blocks) {
                vi_buf->rewound_index = b;
                vi_buf->queued_blocks = vi_buf->queued_blocks + 1;
            }
        }
    }
    if (vi_buf->saved_out_madr != 0 && vi_buf->saved_out_qwc != 0) {
        *(volatile u32 *)0x1000B010 = vi_buf->saved_out_madr;
        *(volatile u32 *)0x1000B020 = vi_buf->saved_out_qwc;
        dma_ipu_from_set_chcr(vi_buf->saved_out_chcr | 0x100);
    }
    if (vi_buf->queued_blocks != 0) {
        if (*(volatile s32 *)0x10002010 < 0) { do {} while (*(volatile s32 *)0x10002010 < 0); }
        *(volatile u32 *)0x10002000 = bit_position;
        if (*(volatile s32 *)0x10002010 < 0) { do {} while (*(volatile s32 *)0x10002010 < 0); }
    }
    *(volatile u32 *)0x1000B410 = madr;
    *(volatile u32 *)0x1000B430 = tadr;
    *(volatile u32 *)0x1000B420 = qwc;
    if (vi_buf->queued_blocks != 0) {
        dma_ipu_to_set_chcr(chcr);
    }
    *(volatile u32 *)0x10002010 = vi_buf->saved_ipu_ctrl;
    vi_buf->active = 1;
    signal_sema_syscall_short(vi_buf->sema);
    return 1;
}
/* localdecomp:end func_003B1C98 */

/* localdecomp:start func_003B1FA8 */
extern void delete_sema_syscall(s32);
/* Shuts down the video input ring: stops the IPU input DMA and deletes its semaphore. Returns 1. */
s32 vi_buf_delete(struct ViBufStopRecord2 *vi_buf) {
    dma_ipu_to_set_chcr(5);
    *(volatile u32 *)0x1000B420 = 0;
    *(volatile u32 *)0x1000B410 = 0;
    *(volatile u32 *)0x1000B430 = 0;
    delete_sema_syscall(vi_buf->unk_40);
    return 1;
}
/* localdecomp:end func_003B1FA8 */

/* localdecomp:start func_003B2000 */
/* Returns the number of bytes held in the video input ring. */
s32 vi_buf_count(struct ViBufCountRecord2 *vi_buf) {
    s32 count;
    wait_sema_syscall(vi_buf->unk_40);
    count = (vi_buf->unk_10 << 11) + vi_buf->unk_14;
    signal_sema_syscall(vi_buf->unk_40);
    return count;
}
/* localdecomp:end func_003B2000 */

/* localdecomp:start func_003B2050 */
typedef struct {
    /* 0x00 */ u8 pad[0x14];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 pad2[0x28];
    /* 0x40 */ s32 unk_40;
} ViBufPadView;
/* Rounds the video input ring's pending byte count up to a whole 2048-byte block, so that the
   last partial block is sent. */
void video_input_ring_pad_block(ViBufPadView *vi_buf) {
    wait_sema_syscall_short(vi_buf->unk_40);
    vi_buf->unk_14 = (vi_buf->unk_14 + 0x7FF) / 0x800 * 0x800;
    signal_sema_syscall_short(vi_buf->unk_40);
}
/* localdecomp:end func_003B2050 */

/* localdecomp:start func_003B20A8 */
typedef struct { long pts; long dts; s32 position; s32 size; } ViBufTimeStamp;
typedef struct {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 unk_0C[0x44];
    /* 0x50 */ ViBufTimeStamp *unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ s32 count;
    /* 0x5C */ s32 unk_5C;
} ViBufTrimView;
/* Trims queued time stamps whose data the new entry's data overwrites, emptying any that are
   wholly covered. Returns 0. */
s32 vi_buf_trim_time_stamps(ViBufTrimView *vi_buf, ViBufTimeStamp *new_stamp) {
    s32 buffer_size;
    s32 index;
    s32 ok;
    ViBufTimeStamp *entry;
    s32 t;
    s32 position;
    s32 remaining;
    s32 c;
    long lim;

    ok = 1;
    index = (vi_buf->unk_5C - vi_buf->count + vi_buf->unk_54) % vi_buf->unk_54;
    buffer_size = vi_buf->unk_08 << 11;
    if (vi_buf->count > 0) {
        entry = &vi_buf->unk_50[index];
        if (entry->size != 0 && new_stamp->size != 0) {
            lim = -1;
            do {
                position = entry->position;
                if ((position + buffer_size - new_stamp->position) % buffer_size < new_stamp->size) {
                    t = new_stamp->position + new_stamp->size - position;
                    if (entry->size < t) t = entry->size;
                    remaining = entry->size - t;
                    entry->size = remaining;
                    entry->position = (position + t) % buffer_size;
                    if (remaining == 0) {
                        if (entry->pts >= 0) {
                            entry->pts = lim;
                            entry->dts = lim;
                            entry->position = 0;
                            entry->size = 0;
                        }
                        c = vi_buf->count - 1;
                        if (c < 0) c = 0;
                        vi_buf->count = c;
                    }
                } else {
                    ok = 0;
                }
                index = (index + 1) % vi_buf->unk_54;
                if (!ok) break;
                {
                    s32 off = index * sizeof(ViBufTimeStamp);
                    /* fence: keeps retail's $v0/$v1 for the offset and the f50 load */
                    __asm__("" : "+r"(off));
                    entry = (ViBufTimeStamp *)((u8 *)vi_buf->unk_50 + off);
                }
                position = entry->size;
                if (position == 0) break;
            } while (new_stamp->size != 0);
        }
    }
    return 0;
}
/* localdecomp:end func_003B20A8 */

/* localdecomp:start func_003B21D8 */
typedef struct { long unk_00; long unk_08; s32 unk_10; s32 unk_14; } S_CCb;
typedef struct {
    /* 0x00 */ u8 unk_00[0x40];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ u8 unk_44[0xC];
    /* 0x50 */ S_CCb *unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ s32 unk_5C;
} S_CCa;
extern s32 vi_buf_trim_time_stamps();
/* Adds a time stamp entry to the video input ring's queue. Returns 0 if the queue is full. */
s32 vi_buf_put_time_stamp(S_CCa *vi_buf, S_CCb *stamp) {
    s32 ok = 0;
    wait_sema_syscall_short(vi_buf->unk_40);
    if (vi_buf->unk_58 < vi_buf->unk_54) {
        vi_buf_trim_time_stamps(vi_buf, stamp);
        if (stamp->unk_00 >= 0 || stamp->unk_08 >= 0) {
        vi_buf->unk_50[vi_buf->unk_5C].unk_00 = stamp->unk_00;
        vi_buf->unk_50[vi_buf->unk_5C].unk_08 = stamp->unk_08;
        vi_buf->unk_50[vi_buf->unk_5C].unk_10 = stamp->unk_10;
        vi_buf->unk_50[vi_buf->unk_5C].unk_14 = stamp->unk_14;
        vi_buf->unk_58 = vi_buf->unk_58 + 1;
        vi_buf->unk_5C = (vi_buf->unk_5C + 1) % vi_buf->unk_54;
        }
        ok = 1;
    }
    signal_sema_syscall_short(vi_buf->unk_40);
    return ok;
}
/* localdecomp:end func_003B21D8 */

/* localdecomp:start func_003B22E0 */
typedef struct {
    /* 0x00 */ u8 *unk_00;
    /* 0x04 */ u8 unk_04[4];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 unk_0C[0x2C];
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ u8 unk_3C[4];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ u8 unk_44[0xC];
    /* 0x50 */ S_CCb *unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ s32 count;
    /* 0x5C */ s32 write_index;
} ViBufStampLookupView;
typedef struct { long a, b; } MpegPtsDts;
/* Looks for the queued time stamp that belongs to the data the IPU is decoding now, stores its
   PTS and DTS in out (-1 for both if none) and removes it from the queue. Returns 1. */
s32 vi_buf_get_timestamp(ViBufStampLookupView *vi_buf, MpegPtsDts *stamp) {
    s32 found = 0;
    u32 address;
    s32 buffer_size;
    s32 count, i, index;
    u32 ipu_bp;
    s32 bit_position;
    s32 offset, write_index;
    address = *(volatile u32 *)0x1000B410;
    ipu_bp = *(volatile u32 *)0x10002020;
    bit_position = vi_buf->unk_38 & 0x7F;
    buffer_size = vi_buf->unk_08 << 11;
    address -= (((ipu_bp >> 16) & 3) + ((ipu_bp >> 8) & 0xF)) << 4;
    wait_sema_syscall_short(vi_buf->unk_40);
    stamp->a = -1;
    stamp->b = -1;
    offset = (address + (bit_position >> 3) + buffer_size - (u32)vi_buf->unk_00) % buffer_size;
    count = vi_buf->count;
    write_index = vi_buf->write_index;
    for (i = 0; i < count && !found; i++) {
        index = (write_index - count + vi_buf->unk_54 + i) % vi_buf->unk_54;
        if ((offset + buffer_size - vi_buf->unk_50[index].unk_10) % buffer_size < vi_buf->unk_50[index].unk_14) {
            found = 1;
            stamp->a = vi_buf->unk_50[index].unk_00;
            stamp->b = vi_buf->unk_50[index].unk_08;
            vi_buf->unk_50[index].unk_00 = -1;
            vi_buf->unk_50[index].unk_08 = -1;
            vi_buf->count -= vi_buf->count < 2 ? vi_buf->count : 1;
        }
    }
    signal_sema_syscall_short(vi_buf->unk_40);
    return 1;
}
/* localdecomp:end func_003B22E0 */

/* localdecomp:start func_003B2478 */
extern void video_dec_clear_state(struct VideoDecMpeg *);
extern s32 video_dec_error_callback();
extern s32 mpeg_nodata_callback();
extern s32 mpeg_stop_dma_callback();
extern s32 mpeg_restart_dma_callback();
extern s32 mpeg_time_stamp_callback();
extern void vi_buf_create_003B2478(s32, s32, s32, s32, s32, s32);
extern void func_001350A8(void);
extern void mpeg_add_callback(s32, s32, void *, s32);
/*
 * Creates the movie's video decoder: the MPEG decoder with its callbacks and the video input ring.
 * Returns 1.
 */
s32 video_dec_create(s32 video_dec, s32 mpeg_work, s32 mpeg_work_size, s32 vi_data, s32 vi_tags, s32 vi_block_count, s32 time_stamps, s32 time_stamp_count) {
    func_001350A8();
    mpeg_add_callback(video_dec, 0, &video_dec_error_callback, 0);
    mpeg_add_callback(video_dec, 1, &mpeg_nodata_callback, 0);
    mpeg_add_callback(video_dec, 2, &mpeg_stop_dma_callback, 0);
    mpeg_add_callback(video_dec, 3, &mpeg_restart_dma_callback, 0);
    mpeg_add_callback(video_dec, 5, &mpeg_time_stamp_callback, 0);
    video_dec_clear_state((void *)video_dec);
    vi_buf_create_003B2478(video_dec + 0x48, vi_data, vi_tags, vi_block_count, time_stamps, time_stamp_count);
    return 1;
}
/* localdecomp:end func_003B2478 */

LINKER_REMNANT("asm/remnants", func_003B2578);

/* localdecomp:start func_003B2580 */
extern void mpeg_add_stream_callback();
 
/* Registers a stream callback with the movie demultiplexer, passing its arguments straight to
   `mpeg_add_stream_callback`. Returns 1. */
s32 video_dec_set_stream(void) {
    mpeg_add_stream_callback();
    return 1;
}
/* localdecomp:end func_003B2580 */

/* localdecomp:start func_003B25A0 */
/* Gets the free spans of the video decoder's input ring. */
s32 video_dec_begin_put(s32 video_dec) {
    vi_buf_begin_put(video_dec + 0x48);
}
/* localdecomp:end func_003B25A0 */

/* localdecomp:start func_003B25C0 */
/* Records data written to the video decoder's input ring. */
s32 video_dec_end_put(s32 video_dec) {
    vi_buf_end_put(video_dec + 0x48);
}
/* localdecomp:end func_003B25C0 */

/* localdecomp:start func_003B25E0 */
/* Sets the video decoder's state to 0, running normally. */
void video_dec_clear_state(struct VideoDecMpeg *video_dec) {
    video_dec->state = 0;
}
/* localdecomp:end func_003B25E0 */

/* localdecomp:start func_003B25E8 */
extern void mpeg_finish_stub_boot(u8 *);
/* Destroys the video decoder: shuts down its input ring and the MPEG decoder. Returns 1. */
s32 video_dec_delete(u8 *video_dec) {
    vi_buf_delete(video_dec + 0x48);
    mpeg_finish_stub_boot(video_dec);
    return 1;
}
/* localdecomp:end func_003B25E8 */

/* localdecomp:start func_003B2620 */
/* Sets the video decoder's state to 1, which makes the decode loop abort. */
void video_dec_abort(struct VideoDecMpeg *video_dec) {
    video_dec->state = 1;
}
/* localdecomp:end func_003B2620 */

/* localdecomp:start func_003B2630 */
/* Returns the video decoder's state: 0 running, 1 aborted, 2 flushing, 3 finished. */
s32 video_dec_get_state(struct VideoDecMpeg *video_dec) {
    return video_dec->state;
}
/* localdecomp:end func_003B2630 */

/* localdecomp:start func_003B2638 */
/* Sets the video decoder's state and returns the previous one. */
s32 video_dec_set_state(struct VideoDecMpeg *video_dec, s32 state) {
    s32 old_state = video_dec->state;
    video_dec->state = state;
    return old_state;
}
/* localdecomp:end func_003B2638 */

/* localdecomp:start func_003B2648 */
extern u8 *movie_video_decoder_003B2648;

typedef struct {
    /* 0x00 */ u8 pad_00[0x48];
    /* 0x48 */ s32 unk_48;
} CopyTwoSpansVideoDec;

__asm__(".extern D_001DA0B4_003B2648, 16");
/* Queues a PTS/DTS time stamp for a packet just written to the video decoder's input ring. The
   data pointer is converted to an offset in the ring. */
void video_dec_put_time_stamp(CopyTwoSpansVideoDec *video_dec, unsigned long pts, unsigned long dts, s32 data, s32 size) {
    VideoDecStampArgs stamp;
    stamp.a = pts;
    stamp.b = dts;
    stamp.c = data - video_dec->unk_48;
    stamp.d = size;
    vi_buf_put_time_stamp((S_CCa *)(movie_video_decoder_003B2648 + 0x48), (S_CCb *)&stamp);
}
/* localdecomp:end func_003B2648 */

/* localdecomp:start func_003B2688 */
/* Returns the number of bytes waiting in the video decoder's input ring. */
s32 video_dec_input_count(s32 video_dec) {
    vi_buf_count(video_dec + 0x48);
}
/* localdecomp:end func_003B2688 */

LINKER_REMNANT("asm/remnants", func_003B26A8);

extern MpegEndCode mpeg_sequence_end_code[];
extern s32 movie_video_decoder_003B26B0;
extern s32 copy_two_spans_video();
/* localdecomp:start func_003B26B0 */
extern s32 video_dec_begin_put(s32);
extern s32 video_dec_end_put(s32);
extern void video_input_ring_pad_block(ViBufPadView *);
__asm__(".extern D_001DA0B4_003B26B0, 16");

/* Ends the video stream: appends the 4 bytes at `mpeg_sequence_end_code` (probably the MPEG sequence end code)
   to the input ring, flushes it and sets the state to flushing. Returns 0 if there is no room
   yet. */
s32 video_dec_flush(struct VideoDecMpeg *video_dec)
{
    MpegEndCode end_code[4];
    s32 first_address, first_count, second_address, second_count;
    s32 copied;
    end_code[0] = mpeg_sequence_end_code[0];
    ((void (*)(u8 *, s32 *, s32 *, s32 *, s32 *))video_dec_begin_put)(video_dec, &first_address, &first_count, &second_address, &second_count);
    if (first_count + second_count < 4) {
        return 0;
    }
    copied = copy_two_spans_video((first_address & 0x0FFFFFFF) | 0x20000000, first_count,
                            (second_address & 0x0FFFFFFF) | 0x20000000, second_count,
                            end_code, 4, 0, 0);
    ((void (*)(s32, s32))video_dec_end_put)(movie_video_decoder_003B26B0, copied);
    video_input_ring_pad_block(video_dec->unk_48);
    if (video_dec->state == 0) {
        video_dec->state = 2;
    }
    return 1;
}
/* localdecomp:end func_003B26B0 */

/* localdecomp:start func_003B2780 */
extern s32 mpeg_is_ref_buffer_empty(void *);
/* Returns whether the video decoder has drained: its input ring is empty and `mpeg_is_ref_buffer_empty`
   reports done. */
s32 video_dec_is_flushed(void *video_dec) {
    s32 done = 0;
    if (video_dec_input_count(video_dec) == 0) done = mpeg_is_ref_buffer_empty(video_dec) != 0;
    return done;
}
/* localdecomp:end func_003B2780 */

extern void vo_buf_reset();
extern s32 movie_vo_buf;
extern s32 *movie_vo_buf_003B27C8[];
/* localdecomp:start func_003B27C8 */
extern s32 video_dec_set_state();
extern s32 video_dec_decode_pictures();
/* The video decoding thread: resets the input ring and the frame queue, decodes the stream,
   waits for the queued frames to be shown and marks the decoder finished. */
void video_dec_thread(s32 video_dec) {
    volatile s32 *vo_buf;
    s32 frames_left;
    vi_buf_reset(video_dec + 0x48);
    vo_buf_reset(movie_vo_buf);
    video_dec_decode_pictures(video_dec);
    vo_buf = (volatile s32 *)movie_vo_buf_003B27C8[0];
    do { frames_left = vo_buf[3]; } while (frames_left != 0);
    video_dec_set_state(video_dec, 3);
}
/* localdecomp:end func_003B27C8 */

/* localdecomp:start func_003B2830 */
__asm__(".extern D_001DA088_003B2830, 16");
extern struct MovieVoBuf *movie_vo_buf_003B2830;
extern u8 movie_picture_decode_error_message[];
extern u8 movie_decode_aborted_message[];
extern s32 vo_buf_get_data();
extern void movie_yield();
extern s32 sce_mpeg_get_picture();
extern s32 mpeg_is_end();
extern void mpeg_reset();
extern void vo_buf_inc_count();
extern void movie_build_frame_upload();
extern s32 video_dec_get_state();
/* Decodes pictures into the frame queue until the stream ends, yielding while the queue is full.
   The first picture also builds the upload packets of every frame buffer. Returns 1, or -1 if
   aborted. */
s32 video_dec_decode_pictures(struct VideoDecMpeg *video_dec) {
    s32 result = 1;
    s32 image, i, height, width;
    while (mpeg_is_end(video_dec) == 0) {
        if (video_dec_get_state(video_dec) == 1) {
            result = -1;
            libc_printf(movie_decode_aborted_message);
            break;
        }
        while ((image = vo_buf_get_data(movie_vo_buf)) == 0) {
            movie_yield();
        }
        if (sce_mpeg_get_picture(video_dec, image, 0x340) < 0) {
            movie_error_message_front(movie_picture_decode_error_message);
        }
        if (video_dec->unk_08 == 0) {
            struct MovieVoBuf *p;
            width = video_dec->width;
            height = video_dec->height;
            i = 0;
            p = (struct MovieVoBuf *)movie_vo_buf;
            if (i < p->capacity) {
                do {
                    movie_build_frame_upload(p->tags + i * 0x27E40 + 0x40, p->frames + i * 0xD0000, 0, width, height);
                    movie_build_frame_upload(movie_vo_buf_003B2830->tags + i * 0x27E40 + 0x13F40, movie_vo_buf_003B2830->frames + i * 0xD0000, 1, width, height);
                    i++;
                    p = movie_vo_buf_003B2830;
                } while (i < p->capacity);
            }
        }
        vo_buf_inc_count(movie_vo_buf);
        movie_yield();
    }
    mpeg_reset(video_dec);
    return result;
}
/* localdecomp:end func_003B2830 */
