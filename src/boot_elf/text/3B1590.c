#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003B29D8(void *);
extern s32 func_003B16E0(u8 *, void **);
extern s32 func_003B17F8();
extern void func_003B1710(u8 *, s32);
extern s32 func_003B1750(u8 *, u8 **);
extern s32 func_003B1790();
extern s32 func_003B29E8(void *);
extern void func_003B16C0();
extern s32 func_003B2830(s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 func_003B16D8();
extern s32 func_003B29A0();
extern s32 func_003B17D0();
extern s32 func_003B1590();
/* --- end of declarations from other files --- */

/* declarations of 3B1208.c's earlier functions (tools/port_from_us.py) */
typedef struct { u8 p0[8]; s32 f8; s32 fC; unsigned long f10; unsigned long f18; } O_ABA48;
extern s32 D_001DA0B4_003B13A8;
extern u8 D_001D87C8[];
extern s32 func_003B2958_003B13A8();
extern s32 func_003B2A00_003B13A8();
extern s32 func_003B03F8();
extern s32 func_003B2978_003B13A8();
typedef struct { u8 p0[8]; u32 f8; s32 fC; } O_ABB60;
extern s32 D_001DA0B8;

/* localdecomp:start func_003B1590 */
extern void func_11A0B0();
/* Copies two source spans into two destination spans (the two halves of a ring buffer's free
   space). Returns the number of bytes copied, or 0 without copying if they do not all fit. */
s32 func_003B1590(u8 *dst0, s32 dst0_len, u8 *dst1, s32 dst1_len, u8 *first_src, s32 first_len, u8 *second_src, s32 second_len) {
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
/* localdecomp:end func_003B1590 */

/* localdecomp:start func_003B16C0 */
/* Initializes a read ring: 0x50000 bytes of data followed by its put position, byte count and
   size. */
void func_003B16C0(void *ring) {
    u8 *control = (u8 *)ring + 0x50000;
    *(s32 *)(control + 8) = 0x50000;
    *(s32 *)(control + 0) = 0;
    *(s32 *)(control + 4) = 0;
}
/* localdecomp:end func_003B16C0 */

/* localdecomp:start func_003B16D8 */
/* Empty: a read ring needs no cleanup. */
s32 func_003B16D8(void) {
}
/* localdecomp:end func_003B16D8 */

/* localdecomp:start func_003B16E0 */
/* Returns the ring's free byte count and, when there is room, the address to write at. */
s32 func_003B16E0(u8 *ring, void **write_ptr) {
    u8 *control = ring + 0x50000;
    s32 free_bytes = *(s32 *)(control + 8) - *(s32 *)(control + 4);
    if (free_bytes != 0) {
        *write_ptr = ring + *(s32 *)control;
    }
    return free_bytes;
}
/* localdecomp:end func_003B16E0 */

/* localdecomp:start func_003B1710 */
typedef struct { s32 put_pos, count, size; } R_3ABDB0;
/* Commits up to `bytes` bytes written to the ring. */
void func_003B1710(u8 *ring, s32 bytes) {
    R_3ABDB0 *control = (R_3ABDB0 *)(ring + 0x50000);
    s32 accepted = control->size - control->count;
    if (bytes < accepted) accepted = bytes;
    control->count += accepted;
    control->put_pos = (control->put_pos + accepted) % control->size;
}
/* localdecomp:end func_003B1710 */

/* localdecomp:start func_003B1750 */
typedef struct { s32 put_pos, count, size; } R_3ABDF0;
/* Returns the number of buffered bytes and, when there are any, the address of the oldest. */
s32 func_003B1750(u8 *ring, u8 **read_ptr) {
    R_3ABDF0 *control = (R_3ABDF0 *)(ring + 0x50000);
    if (control->count != 0) *read_ptr = ring + (control->put_pos - control->count + control->size) % control->size;
    return control->count;
}
/* localdecomp:end func_003B1750 */

/* localdecomp:start func_003B1790 */
typedef struct { u8 pad[0x50004]; s32 count; } S_3ABE30;
/* Consumes up to `bytes` buffered bytes and returns how many were consumed. */
s32 func_003B1790(S_3ABE30 *ring, s32 bytes) {
    s32 consumed = ring->count;
    if (bytes < consumed) consumed = bytes;
    ring->count -= consumed;
    return consumed;
}
/* localdecomp:end func_003B1790 */

/* localdecomp:start func_003B17B8 */
extern s32 D_001D87E0;
/* Opens a disc stream of size_bytes starting at start_sector, with no read pending. Returns 1. */
s32 func_003B17B8(s32 *file, s32 start_sector, s32 size_bytes) { D_001D87E0 = 0; file[2] = start_sector; file[0] = size_bytes; return 1; }
/* localdecomp:end func_003B17B8 */

/* localdecomp:start func_003B17D0 */
extern s32 func_13CEB0();
extern void func_13CDF0(s32);
 
/* Closes the disc stream: stops the drive read and waits for it to finish. Returns 1. */
s32 func_003B17D0(void) {
    func_13CEB0();
    func_13CDF0(0);
    return 1;
}
/* localdecomp:end func_003B17D0 */

/* localdecomp:start func_003B17F8 */
__asm__(".extern D_001D87E0, 4");
extern s32 D_001D87E0;
typedef struct { u8 p0[8]; s32 sector; } P_3ABE98;
extern char D_001D87E8[];
extern char D_001D8800[];
extern void func_11F0A0();
extern s32 func_12BC00();
extern void func_11AF48();
extern s32 func_13CD28();
/* Asynchronous disc read of `bytes` into `dest`: the first call starts a read, later calls poll
   it. Returns the number of bytes read once it has finished without error (advancing the
   stream's sector), else 0. */
s32 func_003B17F8(P_3ABE98 *file, s32 dest, s32 bytes) {
    s32 result;
    u8 read_mode[3];
    result = 0;
    if (D_001D87E0 != 0) {
        func_11F0A0(2);
        if (((s32 (*)(s32))func_13CDF0)(1) == 0) {
            D_001D87E0 = 0;
            if (func_12BC00() == 0) {
                result = (bytes >> 11) << 11;
                file->sector = file->sector + (bytes >> 11);
            } else {
                func_11AF48(D_001D87E8);
            }
        }
    } else {
        read_mode[0] = 100;
        read_mode[1] = 0;
        read_mode[2] = 0;
        func_13CDF0(0);
        if (func_13CD28(file->sector, bytes >> 11, dest, read_mode) != 0) {
            D_001D87E0 = 1;
        } else {
            func_11AF48(D_001D8800);
        }
        result = 0;
    }
    return result;
}
/* localdecomp:end func_003B17F8 */

/* localdecomp:start func_003B18E8 */
typedef struct { s32 f0; s32 f4; s32 f8; } S_ABF88;
/* Converts an input DMA address to the index of the 2 KB block it lies in; the address just past
   the tag list counts as block 0. */
s32 func_003B18E8(S_ABF88 *vi, s32 dma_addr) {
    s32 tags_size = vi->f8 * 0x10 + 0x10;
    s32 tags_end = (vi->f4 + tags_size) & 0xFFFFFFF;
    if (dma_addr == tags_end) {
        return 0;
    }
    return (u32)(dma_addr - vi->f0) >> 11;
}
/* localdecomp:end func_003B18E8 */

/* localdecomp:start func_003B1930 */
extern void func_124920(void);
extern void func_124970(void);
/* Writes `chcr` to the IPU output DMA channel's control register with the DMA controller
   suspended and interrupts off. */
void func_003B1930(s32 chcr) {
    func_124920();
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 | 0x10000;
    *(volatile u32 *)0x1000B000 = chcr;
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 & ~0x10000;
    func_124970();
}
/* localdecomp:end func_003B1930 */

/* localdecomp:start func_003B19A0 */
extern void func_124920(void);
extern void func_124970(void);
/* Writes `chcr` to the IPU input DMA channel's control register with the DMA controller
   suspended and interrupts off. */
void func_003B19A0(s32 chcr) {
    func_124920();
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 | 0x10000;
    *(volatile u32 *)0x1000B400 = chcr;
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 & ~0x10000;
    func_124970();
}
/* localdecomp:end func_003B19A0 */

/* localdecomp:start func_003B1A10 */
/* Packs a DMA source chain tag from an address, a tag ID and a quadword count. */
void func_003B1A10(unsigned long *tag, unsigned long address, unsigned long id, unsigned long qwc) {
    *tag = (address << 32) | ((id << 32) >> 4) | ((qwc << 32) >> 32);
}
/* localdecomp:end func_003B1A10 */

/* localdecomp:start func_003B1A38 */
typedef struct { s32 f0; s32 f4; s32 f8; u8 pC[0xC]; s32 f18; u8 p1C[0x24]; s32 f40; u8 p44[4]; long f48; s32 f50; s32 f54; } O_3AC0D8;
typedef struct { s32 w0; s32 w4; s32 w8; s32 pad[5]; } St_3AC0D8;
extern s32 func_11EE20();
extern s32 func_003B1AB0();
/* Creates the video input buffer over `data` (block_count blocks of 2 KB) with its DMA tag list
   and timestamp array, creates its semaphore and resets it. Returns 1. */
s32 func_003B1A38(O_3AC0D8 *vi, s32 data, s32 tags, s32 block_count, s32 timestamps, s32 timestamp_count)
{  St_3AC0D8 *new_var;
  St_3AC0D8 sema_params;
  vi->f0 = data;
  vi->f8 = block_count;
  vi->f50 = timestamps;
  vi->f54 = timestamp_count;
  sema_params.w8 = 1;
  vi->f4 = (tags & 0xFFFFFFF) | 0x20000000;
  sema_params.w4 = 1;
  new_var = &sema_params;
  vi->f18 = block_count << 11;
  vi->f40 = func_11EE20(new_var);
  ((s32 (*)(void *))func_003B1AB0)(vi);
  vi->f48 = 0;
  return 1;
}
/* localdecomp:end func_003B1A38 */

/* localdecomp:start func_003B1AB0 */
extern void func_003B1A10_003B1AB0();
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; s32 f14; u8 p18[0x2C]; s32 f44; u8 p48[8]; s32 f50; s32 f54; s32 f58; s32 f5C; } O_3AC150;
/* Resets the video input buffer: empties it and the timestamp array, builds the looping DMA tag
   chain over its 2 KB blocks and starts the IPU input channel on it. */
s32 func_003B1AB0(O_3AC150 *vi) {
    s32 i = 0;
    vi->f44 = 1;
    vi->fC = 0;
    vi->f10 = 0;
    vi->f14 = 0;
    vi->f58 = 0;
    vi->f5C = 0;
    if (vi->f54 > 0) {
        long no_timestamp = -1;
        s32 offset = 0;
        do {
            i++;
            *(long *)(offset + vi->f50) = no_timestamp;
            *(long *)(offset + vi->f50 + 8) = no_timestamp;
            *(s32 *)(offset + vi->f50 + 0x10) = 0;
            *(s32 *)(offset + vi->f50 + 0x14) = 0;
            offset += 0x18;
        } while (i < vi->f54);
    }
    i = 0;
    while (i < vi->f8) {
        func_003B1A10_003B1AB0((unsigned long *)(vi->f4 + i * 16), (vi->f0 + i * 0x800) & 0xFFFFFFF, 3, 0x80);
        i++;
    }
    func_003B1A10_003B1AB0((unsigned long *)(vi->f4 + i * 16), vi->f4 & 0xFFFFFFF, 2, 0);
    *(volatile u32 *)0x1000B420 = 0;
    *(volatile u32 *)0x1000B410 = vi->f0 & 0xFFFFFFF;
    *(volatile u32 *)0x1000B430 = vi->f4 & 0xFFFFFFF;
    func_003B19A0(5);
    return 1;
}
/* localdecomp:end func_003B1AB0 */

/* localdecomp:start func_003B1C10 */
extern void func_0011EE40(s32);
extern void func_0011EE60(s32);
/* Returns, as up to two pointer and length pairs, the free space of the video input buffer,
   keeping two blocks in reserve. */
void func_003B1C10(vi, first_ptr, first_len, second_ptr, second_len)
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
  func_0011EE60(*((s32 *) (((u8 *) vi) + 0x40)));
  queued_blocks = *((s32 *) (((u8 *) vi) + 0x10));
  partial_bytes = *((s32 *) (((u8 *) vi) + 0x14));
  reserved_blocks = queued_blocks + 2;
  total_bytes = *((s32 *) (((u8 *) vi) + 0x18));
  write_pos = ((s32) ((((*((s32 *) (((u8 *) vi) + 0xC))) + queued_blocks) << 0xB) + partial_bytes)) % total_bytes;
  free_bytes = (((*((s32 *) (((u8 *) vi) + 8))) - reserved_blocks) << 0xB) - partial_bytes;
  ;
  if ((total_bytes - write_pos) >= free_bytes)
  {
    *first_ptr = (*((s32 *) (((u8 *) vi) + 0))) + write_pos;
    *first_len = free_bytes;
    *second_ptr = 0;
    *second_len = 0;
  }
  else
  {
    *first_ptr = (*((s32 *) (((u8 *) vi) + 0))) + write_pos;
    *first_len = (*((s32 *) (((u8 *) vi) + 0x18))) - write_pos;
    *second_ptr = *((s32 *) (vi + 0));
    *second_len = free_bytes - ((*((s32 *) (((u8 *) vi) + 0x18))) - write_pos);
  }
  queued_blocks = reserved_blocks;
  ((void (*)(s32, s32, s32, s32)) func_0011EE40)(*((s32 *) (((u8 *) vi) + 0x40)), free_bytes, queued_blocks, write_pos);
}
/* localdecomp:end func_003B1C10 */

/* localdecomp:start func_003B1D00 */
typedef struct { u8 pad[0x14]; s32 w14; u8 pad2[0x28]; s32 w40; u8 pad3[4]; unsigned long d48; } S_AC3A0;
extern s32 func_11EE60(s32);
extern void func_11EE40(s32);
/* Commits `bytes` bytes written into the video input buffer. */
void func_003B1D00(vi, bytes) S_AC3A0 *vi; s32 bytes; {  /* K&R: older callers use unprototyped calls */
    func_11EE60(vi->w40);
    vi->w14 += bytes;
    vi->d48 = bytes + vi->d48;
    func_11EE40(vi->w40);
}
/* localdecomp:end func_003B1D00 */

/* localdecomp:start func_003B1D58 */
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; s32 f14; u8 p18[0x28]; s32 f40; s32 f44; } O_3AC3F8;
extern void func_003B1A10_003B1D58();
extern s32 func_003B03F8();
extern u8 D_001D8818[];
/* Feeds the IPU: stops its input DMA, retires the blocks already consumed, appends tags for
   newly filled 2 KB blocks and restarts the channel. Returns 0 if the buffer has been stopped,
   else 1. */
s32 func_003B1D58(O_3AC3F8 *vi) {
    s32 relink = 0;
    u32 chcr;
    s32 dma_index;
    s32 consumed;
    s32 new_blocks;
    s32 cur;
    s32 next_index;
    s32 i;
    func_11EE60(vi->f40);
    if (vi->f44 == 0) {
        func_003B03F8(D_001D8818);
        return 0;
    }
    func_003B19A0(5);
    chcr = *(volatile u32 *)0x1000B400;
    dma_index = func_003B18E8(vi, *(volatile u32 *)0x1000B410);
    consumed = (dma_index + vi->f8 - vi->fC) % vi->f8;
    new_blocks = vi->f14 / 0x800;
    vi->f14 = vi->f14 - new_blocks * 0x800;
    vi->fC = (vi->fC + consumed) % vi->f8;
    vi->f10 = vi->f10 - consumed;
    next_index = (vi->fC + vi->f10) % vi->f8;
    if (new_blocks > 0) {
        s32 m1 = vi->f8 - 1;
        s32 last_index = (vi->fC + vi->f10 + m1) % vi->f8;
        func_003B1A10_003B1D58(vi->f4 + last_index * 16, vi->f0 + last_index * 0x800, 3, 0x80);
        relink = 1;
    }
    {
        s32 index = next_index;
        for (i = 0; i < new_blocks; i++) {
            s32 tag_id = i != new_blocks - 1 ? 3 : 0;
        func_003B1A10_003B1D58(vi->f4 + index * 16, vi->f0 + index * 0x800, tag_id, 0x80);
            index = (index + 1) % vi->f8;
        }
    }
    vi->f10 = vi->f10 + new_blocks;
    if (vi->f10 != 0) {
        if (relink) {
            chcr = (chcr & 0xFFFFFFF) | 0x30000000;
        }
        func_003B19A0(chcr | 0x100);
    }
    func_11EE40(vi->f40);
    return 1;
}
/* localdecomp:end func_003B1D58 */

/* localdecomp:start func_003B1F40 */
extern s32 func_11EE60(s32);
extern void func_11EE40(s32);
extern void func_003B19A0(s32);
extern void func_003B1930(s32);
/* Stops the IPU's DMA channels and saves the channel registers and IPU state in the buffer, so
   that func_003B2050 can resume. Returns 1. */
s32 func_003B1F40(s32 *vi) {
    func_11EE60(vi[0x10]);
    vi[0x11] = 0;
    func_003B19A0(5);
    vi[7] = *(volatile s32 *)0x1000B410;
    vi[8] = *(volatile s32 *)0x1000B430;
    vi[9] = *(volatile s32 *)0x1000B420;
    vi[10] = *(volatile s32 *)0x1000B400;
    if (*(volatile s32 *)0x10002010 & 0xF0) { do {} while (*(volatile s32 *)0x10002010 & 0xF0); }
    func_003B1930(0);
    vi[11] = *(volatile s32 *)0x1000B010;
    vi[12] = *(volatile s32 *)0x1000B020;
    vi[13] = *(volatile s32 *)0x1000B000;
    vi[14] = *(volatile s32 *)0x10002020;
    vi[15] = *(volatile s32 *)0x10002010;
    func_11EE40(vi[0x10]);
    return 1;
}
/* localdecomp:end func_003B1F40 */

/* localdecomp:start func_003B2050 */
typedef struct { u32 f0; u32 f4; s32 f8; s32 fC; s32 f10; s32 f14; s32 f18; u32 f1C; u32 f20; u32 f24; u32 f28; u32 f2C; u32 f30; u32 f34; u32 f38; u32 f3C; s32 f40; s32 f44; } O_3AC6F0;
extern s32 func_11EE60(s32);
extern void func_11EE40(s32);
extern void func_003B19A0(s32);
extern void func_003B1930(s32);
extern s32 func_003B18E8();
/* Resumes decoding after func_003B1F40: rewinds the input DMA by the data still in the IPU's
   input FIFO, clears the IPU to the saved bit position and restores both DMA channels. Returns
   1. */
s32 func_003B2050(O_3AC6F0 *vi) {
    u32 saved_bp = vi->f38;
    u32 bit_pos = saved_bp & 0x7F;
    u32 fifo_qwords = ((saved_bp >> 16) & 3) + ((saved_bp >> 8) & 0xF);
    u32 madr = vi->f1C - fifo_qwords * 16;
    u32 qwc = vi->f24 + fifo_qwords;
    u32 chcr = vi->f28 | 0x100;
    u32 tadr = vi->f20;
    func_11EE60(vi->f40);
    if (madr < vi->f0) {
        s32 tag;
        s32 m;
        qwc = (vi->f0 - madr) >> 4;
        tadr = vi->f4 & 0xFFFFFFF;
        madr += vi->f8 << 11;
        tag = 0;
        if (vi->f1C != vi->f0) {
            tag = vi->f1C == vi->f0 + (vi->f8 << 11) ? 0 : 3;
        }
        chcr = (vi->f28 & 0xFFFFFFF) | (tag << 28) | 0x100;
        m = (vi->f8 - vi->fC) % vi->f8;
        if (m < 0 || m >= vi->f10) {
            vi->fC = vi->f8 - 1;
            vi->f10 = vi->f10 + 1;
        }
    } else {
        s32 saved_index = func_003B18E8(vi, vi->f1C);
        s32 rewound_index = func_003B18E8(vi, madr);
        if (saved_index != rewound_index) {
            s32 tag;
            s32 m;
            tadr = (vi->f4 + saved_index * 16) & 0xFFFFFFF;
            qwc = (vi->f0 + (saved_index << 11) - madr) >> 4;
            tag = vi->f0 + (vi->f1C - vi->f0) % (u32)(vi->f8 << 11) == vi->f0 + (((vi->fC + vi->f10) % vi->f8) << 11) ? 0 : 3;
            chcr = (vi->f28 & 0xFFFFFFF) | (tag << 28) | 0x100;
            m = (rewound_index + vi->f8 - vi->fC) % vi->f8;
            if (m < 0 || m >= vi->f10) {
                vi->fC = rewound_index;
                vi->f10 = vi->f10 + 1;
            }
        }
    }
    if (vi->f2C != 0 && vi->f30 != 0) {
        *(volatile u32 *)0x1000B010 = vi->f2C;
        *(volatile u32 *)0x1000B020 = vi->f30;
        func_003B1930(vi->f34 | 0x100);
    }
    if (vi->f10 != 0) {
        if (*(volatile s32 *)0x10002010 < 0) { do {} while (*(volatile s32 *)0x10002010 < 0); }
        *(volatile u32 *)0x10002000 = bit_pos;
        if (*(volatile s32 *)0x10002010 < 0) { do {} while (*(volatile s32 *)0x10002010 < 0); }
    }
    *(volatile u32 *)0x1000B410 = madr;
    *(volatile u32 *)0x1000B430 = tadr;
    *(volatile u32 *)0x1000B420 = qwc;
    if (vi->f10 != 0) {
        func_003B19A0(chcr);
    }
    *(volatile u32 *)0x10002010 = vi->f3C;
    vi->f44 = 1;
    func_11EE40(vi->f40);
    return 1;
}
/* localdecomp:end func_003B2050 */

/* localdecomp:start func_003B2360 */
extern void func_003B19A0(s32);
extern void func_11EE30(s32);
/* Stops the input DMA channel and deletes the buffer's semaphore. Returns 1. */
s32 func_003B2360(u8 *vi) {
    func_003B19A0(5);
    *(volatile u32 *)0x1000B420 = 0;
    *(volatile u32 *)0x1000B410 = 0;
    *(volatile u32 *)0x1000B430 = 0;
    func_11EE30(*(s32 *)(vi + 0x40));
    return 1;
}
/* localdecomp:end func_003B2360 */

/* localdecomp:start func_003B23B8 */
extern void func_0011EE60(s32);
extern void func_0011EE40(s32);
/* Returns the number of bytes held in the video input buffer: whole queued blocks plus the
   pending bytes. */
s32 func_003B23B8(u8 *vi) {
    s32 bytes;
    func_0011EE60(*(s32 *)(vi + 0x40));
    bytes = (*(s32 *)(vi + 0x10) << 11) + *(s32 *)(vi + 0x14);
    func_0011EE40(*(s32 *)(vi + 0x40));
    return bytes;
}
/* localdecomp:end func_003B23B8 */

/* localdecomp:start func_003B2408 */
typedef struct { u8 pad[0x14]; s32 w14; u8 pad2[0x28]; s32 w40; } S_ACAA8;
extern s32 func_11EE60(s32);
extern void func_11EE40(s32);
/* Rounds the pending byte count up to a whole 2 KB block so that the last data can be sent. */
void func_003B2408(S_ACAA8 *vi) {
    func_11EE60(vi->w40);
    vi->w14 = (vi->w14 + 0x7FF) / 0x800 * 0x800;
    func_11EE40(vi->w40);
}
/* localdecomp:end func_003B2408 */

/* localdecomp:start func_003B2460 */
typedef struct { long pts; long dts; s32 pos; s32 len; } S_ACB00b;
typedef struct { u8 p0[0x8]; s32 f8; u8 pC[0x44]; S_ACB00b *f50; s32 f54; s32 f58; s32 f5C; } S_ACB00a;
/* Trims or drops the oldest queued timestamps whose data the new entry's bytes overwrite.
   Returns 0. */
s32 func_003B2460(S_ACB00a *vi, S_ACB00b *new_stamp) {
    s32 total_bytes;
    s32 index;
    s32 overlapping;
    S_ACB00b *entry;
    s32 overlap;
    s32 pos;
    s32 rem;
    s32 count;
    long lim;

    overlapping = 1;
    index = (vi->f5C - vi->f58 + vi->f54) % vi->f54;
    total_bytes = vi->f8 << 11;
    if (vi->f58 > 0) {
        entry = &vi->f50[index];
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
                        count = vi->f58 - 1;
                        if (count < 0) count = 0;
                        vi->f58 = count;
                    }
                } else {
                    overlapping = 0;
                }
                index = (index + 1) % vi->f54;
                if (!overlapping) break;
                {
                    s32 off = index * sizeof(S_ACB00b);
                    /* fence: keeps retail's $v0/$v1 for the offset and the f50 load */
                    __asm__("" : "+r"(off));
                    entry = (S_ACB00b *)((u8 *)vi->f50 + off);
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
typedef struct { long pts; long dts; s32 pos; s32 len; } S_CCb;
typedef struct { u8 p0[0x40]; s32 f40; u8 p44[0xC]; S_CCb *f50; s32 f54; s32 f58; s32 f5C; } S_CCa;
extern s32 func_11EE60(s32);
extern void func_11EE40(s32);
extern s32 func_003B2460();
/* Queues a timestamp entry for a span of video input data, skipping one with neither a PTS nor a
   DTS. Returns 0 if the queue is full. */
s32 func_003B2590(S_CCa *vi, S_CCb *stamp) {
    s32 accepted = 0;
    func_11EE60(vi->f40);
    if (vi->f58 < vi->f54) {
        func_003B2460(vi, stamp);
        if (stamp->pts >= 0 || stamp->dts >= 0) {
        vi->f50[vi->f5C].pts = stamp->pts;
        vi->f50[vi->f5C].dts = stamp->dts;
        vi->f50[vi->f5C].pos = stamp->pos;
        vi->f50[vi->f5C].len = stamp->len;
        vi->f58 = vi->f58 + 1;
        vi->f5C = (vi->f5C + 1) % vi->f54;
        }
        accepted = 1;
    }
    func_11EE40(vi->f40);
    return accepted;
}
/* localdecomp:end func_003B2590 */

/* localdecomp:start func_003B2698 */
typedef struct { long f0; long f8; s32 f10; s32 f14; } E_3ACD38;
typedef struct { u8 *f0; u8 p4[4]; s32 f8; u8 pC[0x2C]; s32 f38; u8 p3C[4]; s32 f40; u8 p44[0xC]; E_3ACD38 *f50; s32 f54; s32 f58; s32 f5C; } S_3ACD38;
typedef struct { long pts, dts; } R_3ACD38;
extern s32 func_11EE60(s32);
extern void func_11EE40(s32);
/* Finds the queued timestamp for the position the IPU is reading, writes its PTS and DTS to
   `out` (-1 for both if there is none) and removes them from the queue. Returns 1. */
s32 func_003B2698(S_3ACD38 *vi, R_3ACD38 *out) {
    s32 found = 0;
    u32 dma_addr;
    s32 total_bytes;
    s32 count, i, index;
    u32 ipu_bp;
    s32 bit_pos;
    s32 read_pos, head;
    dma_addr = *(volatile u32 *)0x1000B410;
    ipu_bp = *(volatile u32 *)0x10002020;
    bit_pos = vi->f38 & 0x7F;
    total_bytes = vi->f8 << 11;
    dma_addr -= (((ipu_bp >> 16) & 3) + ((ipu_bp >> 8) & 0xF)) << 4;
    func_11EE60(vi->f40);
    out->pts = -1;
    out->dts = -1;
    read_pos = (dma_addr + (bit_pos >> 3) + total_bytes - (u32)vi->f0) % total_bytes;
    count = vi->f58;
    head = vi->f5C;
    for (i = 0; i < count && !found; i++) {
        index = (head - count + vi->f54 + i) % vi->f54;
        if ((read_pos + total_bytes - vi->f50[index].f10) % total_bytes < vi->f50[index].f14) {
            found = 1;
            out->pts = vi->f50[index].f0;
            out->dts = vi->f50[index].f8;
            vi->f50[index].f0 = -1;
            vi->f50[index].f8 = -1;
            vi->f58 -= vi->f58 < 2 ? vi->f58 : 1;
        }
    }
    func_11EE40(vi->f40);
    return 1;
}
/* localdecomp:end func_003B2698 */

/* localdecomp:start func_003B2830 */
extern void func_003B2998(void *);
extern s32 func_003B2D90();
extern s32 func_003B2DB8();
extern s32 func_003B2DE8();
extern s32 func_003B2E10();
extern s32 func_003B2E38();
extern void func_003B1A38_003B2830(s32, s32, s32, s32, s32, s32);
extern void func_001350A8(void);
extern void func_00135D08(s32, s32, void *, s32);
/* Creates the video decoder: initializes the MPEG library instance with its work area, installs
   the error, no-data, stop-DMA, restart-DMA and timestamp callbacks and creates the video input
   buffer. Returns 1. */
s32 func_003B2830(s32 dec, s32 work_area, s32 work_size, s32 data, s32 tags, s32 block_count, s32 timestamps, s32 timestamp_count) {
    func_001350A8();
    func_00135D08(dec, 0, &func_003B2D90, 0);
    func_00135D08(dec, 1, &func_003B2DB8, 0);
    func_00135D08(dec, 2, &func_003B2DE8, 0);
    func_00135D08(dec, 3, &func_003B2E10, 0);
    func_00135D08(dec, 5, &func_003B2E38, 0);
    func_003B2998((void *)dec);
    func_003B1A38_003B2830(dec + 0x48, data, tags, block_count, timestamps, timestamp_count);
    return 1;
}
/* localdecomp:end func_003B2830 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003B2930);

/* localdecomp:start func_003B2938 */
extern void func_139E50();
 
/* Registers a stream callback with the MPEG decoder through func_139E50, passing the arguments
   on, and returns 1. */
s32 func_003B2938(void) {
    func_139E50();
    return 1;
}
/* localdecomp:end func_003B2938 */

/* localdecomp:start func_003B2958 */
/* Gets the free space of the decoder's video input buffer; the output pointers are passed
   through. */
s32 func_003B2958(s32 dec) {
    func_003B1C10(dec + 0x48);
}
/* localdecomp:end func_003B2958 */

/* localdecomp:start func_003B2978 */
/* Commits bytes written to the decoder's video input buffer. */
s32 func_003B2978(s32 dec) {
    func_003B1D00(dec + 0x48);
}
/* localdecomp:end func_003B2978 */

/* localdecomp:start func_003B2998 */
/* Sets the video decoder's state (+0xA8) to 0, normal. */
void func_003B2998(void *dec) {
    *(s32 *)((u8 *)dec + 0xA8) = 0;
}
/* localdecomp:end func_003B2998 */

/* localdecomp:start func_003B29A0 */
extern void func_00135C00(u8 *);
/* Destroys the video decoder: deletes its input buffer and the MPEG instance. Returns 1. */
s32 func_003B29A0(u8 *dec) {
    func_003B2360(dec + 0x48);
    func_00135C00(dec);
    return 1;
}
/* localdecomp:end func_003B29A0 */

/* localdecomp:start func_003B29D8 */
/* Asks the video decoder to abort (state 1). */
void func_003B29D8(void *dec) {
    *(s32 *)((u8 *)dec + 168) = 1;
}
/* localdecomp:end func_003B29D8 */

/* localdecomp:start func_003B29E8 */
/* Returns the video decoder's state (+0xA8): 0 normal, 1 aborting, 2 flushing, 3 finished. */
s32 func_003B29E8(void *dec) {
    return *(s32 *)((u8 *)dec + 0xA8);
}
/* localdecomp:end func_003B29E8 */

/* localdecomp:start func_003B29F0 */
/* Sets the video decoder's state and returns the previous one. */
s32 func_003B29F0(void *dec, s32 state) {
    s32 previous = *(s32 *)((u8 *)dec + 168);
    *(s32 *)((u8 *)dec + 168) = state;
    return previous;
}
/* localdecomp:end func_003B29F0 */
