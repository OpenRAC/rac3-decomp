#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern s32 func_003B2630(void *);
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003B2620(void *);
extern s32 func_003B1328(u8 *, void **);
extern s32 func_003B1440();
extern void func_003B1358(u8 *, s32);
extern s32 func_003B1398(u8 *, u8 **);
extern s32 func_003B13D8();
extern s32 func_003B26B0();
extern s32 func_003B2780(void *);
extern void func_003B1308();
extern s32 func_003B2478(s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_003B27C8();
extern s32 func_003B1320();
extern s32 func_003B25E8();
extern s32 func_003B1418();


/* localdecomp:start func_003B11D8 */
extern void func_11A0B0();
/* Copies two source spans, one after the other, into two destination spans, splitting them at
   the end of the first destination. Returns the number of bytes copied, or 0 if both sources do
   not fit. */
s32 func_003B11D8(u8 *dst1, s32 dst1_size, u8 *dst2, s32 dst2_size, u8 *src1, s32 len1, u8 *src2, s32 len2) {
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
/* localdecomp:end func_003B11D8 */

/* localdecomp:start func_003B1308 */
/* Resets the movie read buffer: a 0x50000-byte ring followed by its write offset, byte count and
   size. */
void func_003B1308(void *read_buffer) {
    u8 *state = (u8 *)read_buffer + 0x50000;
    *(s32 *)(state + 8) = 0x50000;
    *(s32 *)(state + 0) = 0;
    *(s32 *)(state + 4) = 0;
}
/* localdecomp:end func_003B1308 */

/* localdecomp:start func_003B1320 */
/* Releases the movie read buffer; there is nothing to do. */
s32 func_003B1320(void) {
}
/* localdecomp:end func_003B1320 */

/* localdecomp:start func_003B1328 */
/* Returns the free space in the read buffer and, if there is any, stores the write position in
   *out. */
s32 func_003B1328(u8 *read_buffer, void **out) {
    u8 *state = read_buffer + 0x50000;
    s32 free_size = *(s32 *)(state + 8) - *(s32 *)(state + 4);
    if (free_size != 0) {
        *out = read_buffer + *(s32 *)state;
    }
    return free_size;
}
/* localdecomp:end func_003B1328 */

/* localdecomp:start func_003B1358 */
typedef struct { s32 a, b, c; } R_3ABDB0;
/* Records that bytes have been written to the read buffer: advances the write offset and count,
   limited to the free space. */
void func_003B1358(u8 *read_buffer, s32 size) {
    R_3ABDB0 *state = (R_3ABDB0 *)(read_buffer + 0x50000);
    s32 free_size = state->c - state->b;
    if (size < free_size) free_size = size;
    state->b += free_size;
    state->a = (state->a + free_size) % state->c;
}
/* localdecomp:end func_003B1358 */

/* localdecomp:start func_003B1398 */
typedef struct { s32 a, b, c; } R_3ABDF0;
/* Returns the number of bytes waiting in the read buffer and, if there are any, stores the read
   position in *out. */
s32 func_003B1398(u8 *read_buffer, u8 **out) {
    R_3ABDF0 *state = (R_3ABDF0 *)(read_buffer + 0x50000);
    if (state->b != 0) *out = read_buffer + (state->a - state->b + state->c) % state->c;
    return state->b;
}
/* localdecomp:end func_003B1398 */

/* localdecomp:start func_003B13D8 */
typedef struct { u8 pad[0x50004]; s32 x; } S_3ABE30;
/* Consumes up to the given number of bytes from the read buffer and returns how many were
   consumed. */
s32 func_003B13D8(S_3ABE30 *read_buffer, s32 size) {
    s32 used = read_buffer->x;
    if (size < used) used = size;
    read_buffer->x -= used;
    return used;
}
/* localdecomp:end func_003B13D8 */

/* localdecomp:start func_003B1400 */
extern s32 D_001D87E0;
/* Opens the movie file as a run of disc sectors: stores its first sector and size and clears the
   read-pending flag. Returns 1. */
s32 func_003B1400(s32 *file, s32 start_sector, s32 size) { D_001D87E0 = 0; file[2] = start_sector; file[0] = size; return 1; }
/* localdecomp:end func_003B1400 */

/* localdecomp:start func_003B1418 */
extern s32 func_13CEB0();
extern void func_13CDF0(s32);
 
/* Closes the movie file: stops the disc read. Returns 1. */
s32 func_003B1418(void) {
    func_13CEB0();
    func_13CDF0(0);
    return 1;
}
/* localdecomp:end func_003B1418 */

/* localdecomp:start func_003B1440 */
__asm__(".extern D_001D87E0, 4");
extern s32 D_001D87E0;
typedef struct { u8 p0[8]; s32 f8; } P_3ABE98;
extern char D_001D87E8[];
extern char D_001D8800[];
extern void func_11F0A0();
extern s32 func_12BC00();
extern void func_11AF48();
extern s32 func_13CD28();
/* Reads the next part of the movie file without blocking. The first call starts a disc read; a
   later call returns the number of bytes read (whole 2048-byte sectors) once it has finished,
   and 0 until then. */
s32 func_003B1440(P_3ABE98 *file, s32 dest, s32 size) {
    s32 bytes_read;
    u8 buf[3];
    bytes_read = 0;
    if (D_001D87E0 != 0) {
        func_11F0A0(2);
        if (((s32 (*)(s32))func_13CDF0)(1) == 0) {
            D_001D87E0 = 0;
            if (func_12BC00() == 0) {
                bytes_read = (size >> 11) << 11;
                file->f8 = file->f8 + (size >> 11);
            } else {
                func_11AF48(D_001D87E8);
            }
        }
    } else {
        buf[0] = 100;
        buf[1] = 0;
        buf[2] = 0;
        func_13CDF0(0);
        if (func_13CD28(file->f8, size >> 11, dest, buf) != 0) {
            D_001D87E0 = 1;
        } else {
            func_11AF48(D_001D8800);
        }
        bytes_read = 0;
    }
    return bytes_read;
}
/* localdecomp:end func_003B1440 */

/* localdecomp:start func_003B1530 */
typedef struct { s32 f0; s32 f4; s32 f8; } S_ABF88;
/* Returns which 2048-byte block of the video input ring a DMA address is in, or 0 for the
   address just past the ring's tag list. */
s32 func_003B1530(S_ABF88 *vi_buf, s32 address) {
    s32 tags_size = vi_buf->f8 * 0x10 + 0x10;
    s32 tags_end = (vi_buf->f4 + tags_size) & 0xFFFFFFF;
    if (address == tags_end) {
        return 0;
    }
    return (u32)(address - vi_buf->f0) >> 11;
}
/* localdecomp:end func_003B1530 */

/* localdecomp:start func_003B1578 */
extern void func_124920(void);
extern void func_124970(void);
/* Writes value to the control register of the IPU output DMA channel (channel 3), with the DMA
   controller suspended. */
void func_003B1578(s32 value) {
    func_124920();
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 | 0x10000;
    *(volatile u32 *)0x1000B000 = value;
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 & ~0x10000;
    func_124970();
}
/* localdecomp:end func_003B1578 */

/* localdecomp:start func_003B15E8 */
extern void func_124920(void);
extern void func_124970(void);
/* Writes value to the control register of the IPU input DMA channel (channel 4), with the DMA
   controller suspended. */
void func_003B15E8(s32 value) {
    func_124920();
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 | 0x10000;
    *(volatile u32 *)0x1000B400 = value;
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 & ~0x10000;
    func_124970();
}
/* localdecomp:end func_003B15E8 */

/* localdecomp:start func_003B1658 */
/* Builds a DMA source chain tag from a data address, tag id and quadword count. */
void func_003B1658(unsigned long *tag, unsigned long address, unsigned long id, unsigned long qwc) {
    *tag = (address << 32) | ((id << 32) >> 4) | ((qwc << 32) >> 32);
}
/* localdecomp:end func_003B1658 */

/* localdecomp:start func_003B1680 */
typedef struct { s32 f0; s32 f4; s32 f8; u8 pC[0xC]; s32 f18; u8 p1C[0x24]; s32 f40; u8 p44[4]; long f48; s32 f50; s32 f54; } O_3AC0D8;
typedef struct { s32 w0; s32 w4; s32 w8; s32 pad[5]; } St_3AC0D8;
extern s32 func_11EE20();
extern s32 func_003B16F8();
/* Sets up the movie's video input ring: data blocks of 2048 bytes, their DMA tag list and a time
   stamp queue, and creates its semaphore. Returns 1. */
s32 func_003B1680(O_3AC0D8 *vi_buf, s32 data, s32 tags, s32 block_count, s32 time_stamps, s32 time_stamp_count)
{  St_3AC0D8 *new_var;
  St_3AC0D8 semaphore_param;
  vi_buf->f0 = data;
  vi_buf->f8 = block_count;
  vi_buf->f50 = time_stamps;
  vi_buf->f54 = time_stamp_count;
  semaphore_param.w8 = 1;
  vi_buf->f4 = (tags & 0xFFFFFFF) | 0x20000000;
  semaphore_param.w4 = 1;
  new_var = &semaphore_param;
  vi_buf->f18 = block_count << 11;
  vi_buf->f40 = func_11EE20(new_var);
  ((s32 (*)(void *))func_003B16F8)(vi_buf);
  vi_buf->f48 = 0;
  return 1;
}
/* localdecomp:end func_003B1680 */

/* localdecomp:start func_003B16F8 */
extern void func_003B1658_003B16F8();
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; s32 f14; u8 p18[0x2C]; s32 f44; u8 p48[8]; s32 f50; s32 f54; s32 f58; s32 f5C; } O_3AC150;
/* Empties the video input ring and its time stamp queue, rebuilds the tag list as a loop and
   points the IPU input DMA at it. Returns 1. */
s32 func_003B16F8(O_3AC150 *vi_buf) {
    s32 i = 0;
    vi_buf->f44 = 1;
    vi_buf->fC = 0;
    vi_buf->f10 = 0;
    vi_buf->f14 = 0;
    vi_buf->f58 = 0;
    vi_buf->f5C = 0;
    if (vi_buf->f54 > 0) {
        long none = -1;
        s32 off = 0;
        do {
            i++;
            *(long *)(off + vi_buf->f50) = none;
            *(long *)(off + vi_buf->f50 + 8) = none;
            *(s32 *)(off + vi_buf->f50 + 0x10) = 0;
            *(s32 *)(off + vi_buf->f50 + 0x14) = 0;
            off += 0x18;
        } while (i < vi_buf->f54);
    }
    i = 0;
    while (i < vi_buf->f8) {
        func_003B1658_003B16F8((unsigned long *)(vi_buf->f4 + i * 16), (vi_buf->f0 + i * 0x800) & 0xFFFFFFF, 3, 0x80);
        i++;
    }
    func_003B1658_003B16F8((unsigned long *)(vi_buf->f4 + i * 16), vi_buf->f4 & 0xFFFFFFF, 2, 0);
    *(volatile u32 *)0x1000B420 = 0;
    *(volatile u32 *)0x1000B410 = vi_buf->f0 & 0xFFFFFFF;
    *(volatile u32 *)0x1000B430 = vi_buf->f4 & 0xFFFFFFF;
    func_003B15E8(5);
    return 1;
}
/* localdecomp:end func_003B16F8 */

/* localdecomp:start func_003B1858 */
extern void func_0011EE40(s32);
extern void func_0011EE60(s32);
/* Returns the free space of the video input ring as up to two spans (the second is used when the
   space wraps around). */
void func_003B1858(vi_buf, span1, size1, span2, size2)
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
  func_0011EE60(*((s32 *) (((u8 *) vi_buf) + 0x40)));
  dma_blocks = *((s32 *) (((u8 *) vi_buf) + 0x10));
  pending_size = *((s32 *) (((u8 *) vi_buf) + 0x14));
  reserved_blocks = dma_blocks + 2;
  buffer_size = *((s32 *) (((u8 *) vi_buf) + 0x18));
  write_offset = ((s32) ((((*((s32 *) (((u8 *) vi_buf) + 0xC))) + dma_blocks) << 0xB) + pending_size)) % buffer_size;
  free_size = (((*((s32 *) (((u8 *) vi_buf) + 8))) - reserved_blocks) << 0xB) - pending_size;
  ;
  if ((buffer_size - write_offset) >= free_size)
  {
    *span1 = (*((s32 *) (((u8 *) vi_buf) + 0))) + write_offset;
    *size1 = free_size;
    *span2 = 0;
    *size2 = 0;
  }
  else
  {
    *span1 = (*((s32 *) (((u8 *) vi_buf) + 0))) + write_offset;
    *size1 = (*((s32 *) (((u8 *) vi_buf) + 0x18))) - write_offset;
    *span2 = *((s32 *) (vi_buf + 0));
    *size2 = free_size - ((*((s32 *) (((u8 *) vi_buf) + 0x18))) - write_offset);
  }
  dma_blocks = reserved_blocks;
  ((void (*)(s32, s32, s32, s32)) func_0011EE40)(*((s32 *) (((u8 *) vi_buf) + 0x40)), free_size, dma_blocks, write_offset);
}
/* localdecomp:end func_003B1858 */

/* localdecomp:start func_003B1948 */
typedef struct { u8 pad[0x14]; s32 w14; u8 pad2[0x28]; s32 w40; u8 pad3[4]; unsigned long d48; } S_AC3A0;
extern s32 func_11EE60(s32);
extern void func_11EE40(s32);
/* Records that size bytes have been written to the video input ring. */
void func_003B1948(vi_buf, size) S_AC3A0 *vi_buf; s32 size; {  /* K&R: older callers use unprototyped calls */
    func_11EE60(vi_buf->w40);
    vi_buf->w14 += size;
    vi_buf->d48 = size + vi_buf->d48;
    func_11EE40(vi_buf->w40);
}
/* localdecomp:end func_003B1948 */

/* localdecomp:start func_003B19A0 */
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; s32 f14; u8 p18[0x28]; s32 f40; s32 f44; } O_3AC3F8;
extern void func_003B1658_003B19A0();
extern s32 func_003B0040();
extern u8 D_001D8818[];
/* Retires the blocks the IPU input DMA has finished with, adds DMA tags for newly filled
   2048-byte blocks and restarts the transfer. Returns 0 if the ring is not active. */
s32 func_003B19A0(O_3AC3F8 *vi_buf) {
    s32 patched_last = 0;
    u32 chcr;
    s32 dma_block;
    s32 done_blocks;
    s32 new_blocks;
    s32 cur;
    s32 first_new;
    s32 i;
    func_11EE60(vi_buf->f40);
    if (vi_buf->f44 == 0) {
        func_003B0040(D_001D8818);
        return 0;
    }
    func_003B15E8(5);
    chcr = *(volatile u32 *)0x1000B400;
    dma_block = func_003B1530(vi_buf, *(volatile u32 *)0x1000B410);
    done_blocks = (dma_block + vi_buf->f8 - vi_buf->fC) % vi_buf->f8;
    new_blocks = vi_buf->f14 / 0x800;
    vi_buf->f14 = vi_buf->f14 - new_blocks * 0x800;
    vi_buf->fC = (vi_buf->fC + done_blocks) % vi_buf->f8;
    vi_buf->f10 = vi_buf->f10 - done_blocks;
    first_new = (vi_buf->fC + vi_buf->f10) % vi_buf->f8;
    /* The old last tag must no longer end the chain, so it is rewritten to continue into the new
       blocks. */
    if (new_blocks > 0) {
        s32 last_offset = vi_buf->f8 - 1;
        s32 last_block = (vi_buf->fC + vi_buf->f10 + last_offset) % vi_buf->f8;
        func_003B1658_003B19A0(vi_buf->f4 + last_block * 16, vi_buf->f0 + last_block * 0x800, 3, 0x80);
        patched_last = 1;
    }
    {
        s32 block = first_new;
        for (i = 0; i < new_blocks; i++) {
            s32 tag_id = i != new_blocks - 1 ? 3 : 0;
        func_003B1658_003B19A0(vi_buf->f4 + block * 16, vi_buf->f0 + block * 0x800, tag_id, 0x80);
            block = (block + 1) % vi_buf->f8;
        }
    }
    vi_buf->f10 = vi_buf->f10 + new_blocks;
    if (vi_buf->f10 != 0) {
        if (patched_last) {
            chcr = (chcr & 0xFFFFFFF) | 0x30000000;
        }
        func_003B15E8(chcr | 0x100);
    }
    func_11EE40(vi_buf->f40);
    return 1;
}
/* localdecomp:end func_003B19A0 */

/* localdecomp:start func_003B1B88 */
extern s32 func_11EE60(s32);
extern void func_11EE40(s32);
extern void func_003B15E8(s32);
extern void func_003B1578(s32);
/* Stops the IPU input and output DMA channels and saves their registers and the IPU's state so
   that func_003B1C98 can resume them. Returns 1. */
s32 func_003B1B88(s32 *vi_buf) {
    func_11EE60(vi_buf[0x10]);
    vi_buf[0x11] = 0;
    func_003B15E8(5);
    vi_buf[7] = *(volatile s32 *)0x1000B410;
    vi_buf[8] = *(volatile s32 *)0x1000B430;
    vi_buf[9] = *(volatile s32 *)0x1000B420;
    vi_buf[10] = *(volatile s32 *)0x1000B400;
    if (*(volatile s32 *)0x10002010 & 0xF0) { do {} while (*(volatile s32 *)0x10002010 & 0xF0); }
    func_003B1578(0);
    vi_buf[11] = *(volatile s32 *)0x1000B010;
    vi_buf[12] = *(volatile s32 *)0x1000B020;
    vi_buf[13] = *(volatile s32 *)0x1000B000;
    vi_buf[14] = *(volatile s32 *)0x10002020;
    vi_buf[15] = *(volatile s32 *)0x10002010;
    func_11EE40(vi_buf[0x10]);
    return 1;
}
/* localdecomp:end func_003B1B88 */

/* localdecomp:start func_003B1C98 */
typedef struct { u32 f0; u32 f4; s32 f8; s32 fC; s32 f10; s32 f14; s32 f18; u32 f1C; u32 f20; u32 f24; u32 f28; u32 f2C; u32 f30; u32 f34; u32 f38; u32 f3C; s32 f40; s32 f44; } O_3AC6F0;
extern s32 func_11EE60(s32);
extern void func_11EE40(s32);
extern void func_003B15E8(s32);
extern void func_003B1578(s32);
extern s32 func_003B1530();
/* Resumes the DMA saved by func_003B1B88. It backs the input address up over the data the IPU
   had buffered but not decoded, then restores both channels and the IPU bit position. Returns 1. */
s32 func_003B1C98(O_3AC6F0 *vi_buf) {
    u32 saved_bp = vi_buf->f38;
    u32 bit_position = saved_bp & 0x7F;
    u32 buffered_qwords = ((saved_bp >> 16) & 3) + ((saved_bp >> 8) & 0xF);
    u32 madr = vi_buf->f1C - buffered_qwords * 16;
    u32 qwc = vi_buf->f24 + buffered_qwords;
    u32 chcr = vi_buf->f28 | 0x100;
    u32 tadr = vi_buf->f20;
    func_11EE60(vi_buf->f40);
    if (madr < vi_buf->f0) {
        s32 tag;
        s32 m;
        qwc = (vi_buf->f0 - madr) >> 4;
        tadr = vi_buf->f4 & 0xFFFFFFF;
        madr += vi_buf->f8 << 11;
        tag = 0;
        if (vi_buf->f1C != vi_buf->f0) {
            tag = vi_buf->f1C == vi_buf->f0 + (vi_buf->f8 << 11) ? 0 : 3;
        }
        chcr = (vi_buf->f28 & 0xFFFFFFF) | (tag << 28) | 0x100;
        m = (vi_buf->f8 - vi_buf->fC) % vi_buf->f8;
        if (m < 0 || m >= vi_buf->f10) {
            vi_buf->fC = vi_buf->f8 - 1;
            vi_buf->f10 = vi_buf->f10 + 1;
        }
    } else {
        s32 a = func_003B1530(vi_buf, vi_buf->f1C);
        s32 b = func_003B1530(vi_buf, madr);
        if (a != b) {
            s32 tag;
            s32 m;
            tadr = (vi_buf->f4 + a * 16) & 0xFFFFFFF;
            qwc = (vi_buf->f0 + (a << 11) - madr) >> 4;
            tag = vi_buf->f0 + (vi_buf->f1C - vi_buf->f0) % (u32)(vi_buf->f8 << 11) == vi_buf->f0 + (((vi_buf->fC + vi_buf->f10) % vi_buf->f8) << 11) ? 0 : 3;
            chcr = (vi_buf->f28 & 0xFFFFFFF) | (tag << 28) | 0x100;
            m = (b + vi_buf->f8 - vi_buf->fC) % vi_buf->f8;
            if (m < 0 || m >= vi_buf->f10) {
                vi_buf->fC = b;
                vi_buf->f10 = vi_buf->f10 + 1;
            }
        }
    }
    if (vi_buf->f2C != 0 && vi_buf->f30 != 0) {
        *(volatile u32 *)0x1000B010 = vi_buf->f2C;
        *(volatile u32 *)0x1000B020 = vi_buf->f30;
        func_003B1578(vi_buf->f34 | 0x100);
    }
    if (vi_buf->f10 != 0) {
        if (*(volatile s32 *)0x10002010 < 0) { do {} while (*(volatile s32 *)0x10002010 < 0); }
        *(volatile u32 *)0x10002000 = bit_position;
        if (*(volatile s32 *)0x10002010 < 0) { do {} while (*(volatile s32 *)0x10002010 < 0); }
    }
    *(volatile u32 *)0x1000B410 = madr;
    *(volatile u32 *)0x1000B430 = tadr;
    *(volatile u32 *)0x1000B420 = qwc;
    if (vi_buf->f10 != 0) {
        func_003B15E8(chcr);
    }
    *(volatile u32 *)0x10002010 = vi_buf->f3C;
    vi_buf->f44 = 1;
    func_11EE40(vi_buf->f40);
    return 1;
}
/* localdecomp:end func_003B1C98 */

/* localdecomp:start func_003B1FA8 */
extern void func_003B15E8(s32);
extern void func_11EE30(s32);
/* Shuts down the video input ring: stops the IPU input DMA and deletes its semaphore. Returns 1. */
s32 func_003B1FA8(u8 *vi_buf) {
    func_003B15E8(5);
    *(volatile u32 *)0x1000B420 = 0;
    *(volatile u32 *)0x1000B410 = 0;
    *(volatile u32 *)0x1000B430 = 0;
    func_11EE30(*(s32 *)(vi_buf + 0x40));
    return 1;
}
/* localdecomp:end func_003B1FA8 */

/* localdecomp:start func_003B2000 */
extern void func_0011EE60(s32);
extern void func_0011EE40(s32);
/* Returns the number of bytes held in the video input ring. */
s32 func_003B2000(u8 *vi_buf) {
    s32 count;
    func_0011EE60(*(s32 *)(vi_buf + 0x40));
    count = (*(s32 *)(vi_buf + 0x10) << 11) + *(s32 *)(vi_buf + 0x14);
    func_0011EE40(*(s32 *)(vi_buf + 0x40));
    return count;
}
/* localdecomp:end func_003B2000 */

/* localdecomp:start func_003B2050 */
typedef struct { u8 pad[0x14]; s32 w14; u8 pad2[0x28]; s32 w40; } S_ACAA8;
extern s32 func_11EE60(s32);
extern void func_11EE40(s32);
/* Rounds the video input ring's pending byte count up to a whole 2048-byte block, so that the
   last partial block is sent. */
void func_003B2050(S_ACAA8 *vi_buf) {
    func_11EE60(vi_buf->w40);
    vi_buf->w14 = (vi_buf->w14 + 0x7FF) / 0x800 * 0x800;
    func_11EE40(vi_buf->w40);
}
/* localdecomp:end func_003B2050 */

/* localdecomp:start func_003B20A8 */
typedef struct { long pts; long dts; s32 position; s32 size; } S_ACB00b;
typedef struct { u8 p0[0x8]; s32 f8; u8 pC[0x44]; S_ACB00b *f50; s32 f54; s32 f58; s32 f5C; } S_ACB00a;
/* Trims queued time stamps whose data the new entry's data overwrites, emptying any that are
   wholly covered. Returns 0. */
s32 func_003B20A8(S_ACB00a *vi_buf, S_ACB00b *new_stamp) {
    s32 buffer_size;
    s32 index;
    s32 ok;
    S_ACB00b *entry;
    s32 t;
    s32 position;
    s32 remaining;
    s32 c;
    long lim;

    ok = 1;
    index = (vi_buf->f5C - vi_buf->f58 + vi_buf->f54) % vi_buf->f54;
    buffer_size = vi_buf->f8 << 11;
    if (vi_buf->f58 > 0) {
        entry = &vi_buf->f50[index];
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
                        c = vi_buf->f58 - 1;
                        if (c < 0) c = 0;
                        vi_buf->f58 = c;
                    }
                } else {
                    ok = 0;
                }
                index = (index + 1) % vi_buf->f54;
                if (!ok) break;
                {
                    s32 off = index * sizeof(S_ACB00b);
                    /* fence: keeps retail's $v0/$v1 for the offset and the f50 load */
                    __asm__("" : "+r"(off));
                    entry = (S_ACB00b *)((u8 *)vi_buf->f50 + off);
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
typedef struct { long f0; long f8; s32 f10; s32 f14; } S_CCb;
typedef struct { u8 p0[0x40]; s32 f40; u8 p44[0xC]; S_CCb *f50; s32 f54; s32 f58; s32 f5C; } S_CCa;
extern s32 func_11EE60(s32);
extern void func_11EE40(s32);
extern s32 func_003B20A8();
/* Adds a time stamp entry to the video input ring's queue. Returns 0 if the queue is full. */
s32 func_003B21D8(S_CCa *vi_buf, S_CCb *stamp) {
    s32 ok = 0;
    func_11EE60(vi_buf->f40);
    if (vi_buf->f58 < vi_buf->f54) {
        func_003B20A8(vi_buf, stamp);
        if (stamp->f0 >= 0 || stamp->f8 >= 0) {
        vi_buf->f50[vi_buf->f5C].f0 = stamp->f0;
        vi_buf->f50[vi_buf->f5C].f8 = stamp->f8;
        vi_buf->f50[vi_buf->f5C].f10 = stamp->f10;
        vi_buf->f50[vi_buf->f5C].f14 = stamp->f14;
        vi_buf->f58 = vi_buf->f58 + 1;
        vi_buf->f5C = (vi_buf->f5C + 1) % vi_buf->f54;
        }
        ok = 1;
    }
    func_11EE40(vi_buf->f40);
    return ok;
}
/* localdecomp:end func_003B21D8 */

/* localdecomp:start func_003B22E0 */
typedef struct { long f0; long f8; s32 f10; s32 f14; } E_3ACD38;
typedef struct { u8 *f0; u8 p4[4]; s32 f8; u8 pC[0x2C]; s32 f38; u8 p3C[4]; s32 f40; u8 p44[0xC]; E_3ACD38 *f50; s32 f54; s32 f58; s32 f5C; } S_3ACD38;
typedef struct { long a, b; } R_3ACD38;
extern s32 func_11EE60(s32);
extern void func_11EE40(s32);
/* Looks for the queued time stamp that belongs to the data the IPU is decoding now, stores its
   PTS and DTS in out (-1 for both if none) and removes it from the queue. Returns 1. */
s32 func_003B22E0(S_3ACD38 *vi_buf, R_3ACD38 *stamp) {
    s32 found = 0;
    u32 address;
    s32 buffer_size;
    s32 count, i, index;
    u32 ipu_bp;
    s32 bit_position;
    s32 offset, write_index;
    address = *(volatile u32 *)0x1000B410;
    ipu_bp = *(volatile u32 *)0x10002020;
    bit_position = vi_buf->f38 & 0x7F;
    buffer_size = vi_buf->f8 << 11;
    address -= (((ipu_bp >> 16) & 3) + ((ipu_bp >> 8) & 0xF)) << 4;
    func_11EE60(vi_buf->f40);
    stamp->a = -1;
    stamp->b = -1;
    offset = (address + (bit_position >> 3) + buffer_size - (u32)vi_buf->f0) % buffer_size;
    count = vi_buf->f58;
    write_index = vi_buf->f5C;
    for (i = 0; i < count && !found; i++) {
        index = (write_index - count + vi_buf->f54 + i) % vi_buf->f54;
        if ((offset + buffer_size - vi_buf->f50[index].f10) % buffer_size < vi_buf->f50[index].f14) {
            found = 1;
            stamp->a = vi_buf->f50[index].f0;
            stamp->b = vi_buf->f50[index].f8;
            vi_buf->f50[index].f0 = -1;
            vi_buf->f50[index].f8 = -1;
            vi_buf->f58 -= vi_buf->f58 < 2 ? vi_buf->f58 : 1;
        }
    }
    func_11EE40(vi_buf->f40);
    return 1;
}
/* localdecomp:end func_003B22E0 */

/* localdecomp:start func_003B2478 */
extern void func_003B25E0(void *);
extern s32 func_003B29D8();
extern s32 func_003B2A00();
extern s32 func_003B2A30();
extern s32 func_003B2A58();
extern s32 func_003B2A80();
extern void func_003B1680_003B2478(s32, s32, s32, s32, s32, s32);
extern void func_001350A8(void);
extern void func_00135D08(s32, s32, void *, s32);
/* Creates the movie's video decoder: the MPEG decoder with its callbacks and the video input
   ring at +0x48. Returns 1. */
s32 func_003B2478(s32 video_dec, s32 mpeg_work, s32 mpeg_work_size, s32 vi_data, s32 vi_tags, s32 vi_block_count, s32 time_stamps, s32 time_stamp_count) {
    func_001350A8();
    func_00135D08(video_dec, 0, &func_003B29D8, 0);
    func_00135D08(video_dec, 1, &func_003B2A00, 0);
    func_00135D08(video_dec, 2, &func_003B2A30, 0);
    func_00135D08(video_dec, 3, &func_003B2A58, 0);
    func_00135D08(video_dec, 5, &func_003B2A80, 0);
    func_003B25E0((void *)video_dec);
    func_003B1680_003B2478(video_dec + 0x48, vi_data, vi_tags, vi_block_count, time_stamps, time_stamp_count);
    return 1;
}
/* localdecomp:end func_003B2478 */

LINKER_REMNANT("asm/remnants", func_003B2578);

/* localdecomp:start func_003B2580 */
extern void func_139E50();
 
/* Registers a stream callback with the movie demultiplexer, passing its arguments straight to
   func_00139E50. Returns 1. */
s32 func_003B2580(void) {
    func_139E50();
    return 1;
}
/* localdecomp:end func_003B2580 */

/* localdecomp:start func_003B25A0 */
/* Gets the free spans of the video decoder's input ring. */
s32 func_003B25A0(s32 video_dec) {
    func_003B1858(video_dec + 0x48);
}
/* localdecomp:end func_003B25A0 */

/* localdecomp:start func_003B25C0 */
/* Records data written to the video decoder's input ring. */
s32 func_003B25C0(s32 video_dec) {
    func_003B1948(video_dec + 0x48);
}
/* localdecomp:end func_003B25C0 */

/* localdecomp:start func_003B25E0 */
/* Sets the video decoder's state (+0xA8) to 0, running normally. */
void func_003B25E0(void *video_dec) {
    *(s32 *)((u8 *)video_dec + 0xA8) = 0;
}
/* localdecomp:end func_003B25E0 */

/* localdecomp:start func_003B25E8 */
extern void func_00135C00(u8 *);
/* Destroys the video decoder: shuts down its input ring and the MPEG decoder. Returns 1. */
s32 func_003B25E8(u8 *video_dec) {
    func_003B1FA8(video_dec + 0x48);
    func_00135C00(video_dec);
    return 1;
}
/* localdecomp:end func_003B25E8 */

/* localdecomp:start func_003B2620 */
/* Sets the video decoder's state to 1, which makes the decode loop abort. */
void func_003B2620(void *video_dec) {
    *(s32 *)((u8 *)video_dec + 168) = 1;
}
/* localdecomp:end func_003B2620 */

/* localdecomp:start func_003B2630 */
/* Returns the video decoder's state: 0 running, 1 aborted, 2 flushing, 3 finished. */
s32 func_003B2630(void *video_dec) {
    return *(s32 *)((u8 *)video_dec + 0xA8);
}
/* localdecomp:end func_003B2630 */

/* localdecomp:start func_003B2638 */
/* Sets the video decoder's state and returns the previous one. */
s32 func_003B2638(void *video_dec, s32 state) {
    s32 old_state = *(s32 *)((u8 *)video_dec + 168);
    *(s32 *)((u8 *)video_dec + 168) = state;
    return old_state;
}
/* localdecomp:end func_003B2638 */

typedef struct { unsigned long a, b; s32 c, d; } S_3AD0A0;
extern u8 *D_001DA0B4[];
/* localdecomp:start func_003B2648 */
extern u8 *D_001DA0B4_003B2648;
__asm__(".extern D_001DA0B4_003B2648, 16");
/* Queues a PTS/DTS time stamp for a packet just written to the video decoder's input ring. The
   data pointer is converted to an offset in the ring. */
void func_003B2648(u8 *video_dec, unsigned long pts, unsigned long dts, s32 data, s32 size) {
    S_3AD0A0 stamp;
    stamp.a = pts;
    stamp.b = dts;
    stamp.c = data - *(s32 *)(video_dec + 0x48);
    stamp.d = size;
    func_003B21D8((S_CCa *)(D_001DA0B4_003B2648 + 0x48), (S_CCb *)&stamp);
}
/* localdecomp:end func_003B2648 */

/* localdecomp:start func_003B2688 */
/* Returns the number of bytes waiting in the video decoder's input ring. */
s32 func_003B2688(s32 video_dec) {
    func_003B2000(video_dec + 0x48);
}
/* localdecomp:end func_003B2688 */

LINKER_REMNANT("asm/remnants", func_003B26A8);

typedef struct { char c[4]; } S4_3AD108;
typedef struct { u8 p0[0x48]; u8 p48[0x60]; s32 fA8; } S_3AD108;
extern S4_3AD108 D_001D8830[];
extern s32 D_001DA0B4_003B26B0;
extern s32 func_003B2AC8();
/* localdecomp:start func_003B26B0 */
extern s32 func_003B25A0(s32);
extern s32 func_003B25C0(s32);
extern void func_003B2050(S_ACAA8 *);
__asm__(".extern D_001DA0B4_003B26B0, 16");

/* Ends the video stream: appends the 4 bytes at D_001D8830 (probably the MPEG sequence end code)
   to the input ring, flushes it and sets the state to flushing. Returns 0 if there is no room
   yet. */
s32 func_003B26B0(u8 *video_dec)
{
    S4_3AD108 end_code[4];
    s32 first_address, first_count, second_address, second_count;
    s32 copied;
    end_code[0] = D_001D8830[0];
    ((void (*)(u8 *, s32 *, s32 *, s32 *, s32 *))func_003B25A0)(video_dec, &first_address, &first_count, &second_address, &second_count);
    if (first_count + second_count < 4) {
        return 0;
    }
    copied = func_003B2AC8((first_address & 0x0FFFFFFF) | 0x20000000, first_count,
                            (second_address & 0x0FFFFFFF) | 0x20000000, second_count,
                            end_code, 4, 0, 0);
    ((void (*)(s32, s32))func_003B25C0)(D_001DA0B4_003B26B0, copied);
    func_003B2050((S_ACAA8 *)(video_dec + 0x48));
    if (*(s32 *)(video_dec + 0xA8) == 0) {
        *(s32 *)(video_dec + 0xA8) = 2;
    }
    return 1;
}
/* localdecomp:end func_003B26B0 */

/* localdecomp:start func_003B2780 */
extern s32 func_00135CF0(void *);
/* Returns whether the video decoder has drained: its input ring is empty and func_00135CF0
   reports done. */
s32 func_003B2780(void *video_dec) {
    s32 done = 0;
    if (func_003B2688(video_dec) == 0) done = func_00135CF0(video_dec) != 0;
    return done;
}
/* localdecomp:end func_003B2780 */

extern void func_003B2C58();
extern s32 D_001DA088;
extern s32 *D_001DA088_003B27C8[];
/* localdecomp:start func_003B27C8 */
extern s32 func_003B2638();
extern s32 func_003B2830();
/* The video decoding thread: resets the input ring and the frame queue, decodes the stream,
   waits for the queued frames to be shown and marks the decoder finished. */
void func_003B27C8(s32 video_dec) {
    volatile s32 *vo_buf;
    s32 frames_left;
    func_003B16F8(video_dec + 0x48);
    func_003B2C58(D_001DA088);
    func_003B2830(video_dec);
    vo_buf = (volatile s32 *)D_001DA088_003B27C8[0];
    do { frames_left = vo_buf[3]; } while (frames_left != 0);
    func_003B2638(video_dec, 3);
}
/* localdecomp:end func_003B27C8 */

/* localdecomp:start func_003B2830 */
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; s32 x10; } S_3AD288;
__asm__(".extern D_001DA088_003B2830, 16");
extern S_3AD288 *D_001DA088_003B2830;
extern u8 D_001D8850[];
extern u8 D_001D8838[];
extern s32 func_003B2CF0();
extern void func_003AFD88();
extern s32 func_135C10();
extern s32 func_135CE0();
extern void func_135C60();
extern void func_003B2C80();
extern void func_003B0BB8();
extern s32 func_003B2630();
extern void func_11AF48();
extern s32 func_003B0040();
/* Decodes pictures into the frame queue until the stream ends, yielding while the queue is full.
   The first picture also builds the upload packets of every frame buffer. Returns 1, or -1 if
   aborted. */
s32 func_003B2830(s32 *video_dec) {
    s32 result = 1;
    s32 image, i, height, width;
    while (func_135CE0(video_dec) == 0) {
        if (func_003B2630(video_dec) == 1) {
            result = -1;
            func_11AF48(D_001D8838);
            break;
        }
        while ((image = func_003B2CF0(D_001DA088)) == 0) {
            func_003AFD88();
        }
        if (func_135C10(video_dec, image, 0x340) < 0) {
            func_003B0040(D_001D8850);
        }
        if (video_dec[2] == 0) {
            S_3AD288 *p;
            width = video_dec[0];
            height = video_dec[1];
            i = 0;
            p = (S_3AD288 *)D_001DA088;
            if (i < p->x10) {
                do {
                    func_003B0BB8(p->x4 + i * 0x27E40 + 0x40, p->x0 + i * 0xD0000, 0, width, height);
                    func_003B0BB8(D_001DA088_003B2830->x4 + i * 0x27E40 + 0x13F40, D_001DA088_003B2830->x0 + i * 0xD0000, 1, width, height);
                    i++;
                    p = D_001DA088_003B2830;
                } while (i < p->x10);
            }
        }
        func_003B2C80(D_001DA088);
        func_003AFD88();
    }
    func_135C60(video_dec);
    return result;
}
/* localdecomp:end func_003B2830 */
