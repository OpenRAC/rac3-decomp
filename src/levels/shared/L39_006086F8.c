#include "common.h"

/* localdecomp:start func_L39_006086F8 */
extern void func_001264E0(s32);
extern s32 func_00126620(s32 *, s32);

/* Copies size bytes from src in EE memory to iop_dest over the SIF, retrying until the transfer
   is queued. Returns size, or 0 without transferring if size is not positive. */
s32 func_L39_006086F8(void *a0, s32 iop_dest, s32 src, s32 size) {
    s32 transfer[4];
    s32 transfer_id;

    if (size <= 0) {
        return 0;
    }
    func_001264E0(0);
    transfer[0] = src;
    transfer[1] = iop_dest;
    transfer[2] = size;
    transfer[3] = 0;
    do {
        transfer_id = func_00126620(transfer, 1);
    } while (transfer_id == 0);
    return size;
}
/* localdecomp:end func_L39_006086F8 */

/* localdecomp:start func_L39_00608778 */
extern void func_001264E0(s32 a0);
extern s32 func_00126620(s32 *a0, s32 a1);
extern s32 func_00126600(s32 a0);
extern void func_00194DC8(s32 a0, s32 a1);

/* Copies size bytes into the decoder's IOP buffer, waits for the DMA to finish, then has the
   sound driver move them to spu_offset (probably in sound memory). */
void func_L39_00608778(void *dec, u8 *src, s32 size, s32 spu_offset) {
    s32 transfer[4], transfer_id;
    func_001264E0(0);
    transfer[0] = (s32)src; transfer[1] = *(s32 *)((u8 *)dec + 0x48); transfer[2] = size; transfer[3] = 0;
    do { transfer_id = func_00126620(transfer, 1); } while (transfer_id == 0);
    while (func_00126600(transfer_id) >= 0) {}
    func_00194DC8(size, spu_offset);
}
/* localdecomp:end func_L39_00608778 */

/* localdecomp:start func_L39_00608818 */
extern s32 func_003B0470();
extern s32 func_003B0530();
typedef struct { s32 state; u8 p4[0x30]; s32 buffer; s32 put_pos; s32 buffered; s32 buffer_size; s32 x44; s32 iop_buffer; s32 iop_size; s32 iop_sent; s32 x54; s32 iop_write_pos; } Type1;
extern u32 func_00194DA0();

/* from rac4-decomp's func_004EFE28, renamed */
/* Refills the IOP playback ring from the decoder's buffer: before playback starts it fills what
   is left of the ring, during playback what the play position has freed, and does nothing when
   paused (state 3). */
void func_L39_00608818(s32 *words) {
    Type1 *dec = (Type1 *)words;
    s32 dst0, dst0_len, dst1, dst1_len;
    s32 sent = 0;
    s32 buffer, src0;
    s32 buffered, whole_bytes, read_pos, src0_len, src1_len;
    s32 play_pos;
    switch (dec->state) {
    case 1:
        dst0 = dec->iop_buffer + dec->iop_sent % dec->iop_size;
        dst0_len = dec->iop_size - dec->iop_sent;
        dst1 = 0;
        dst1_len = 0;
        break;
    case 2:
        play_pos = func_00194DA0() & 0xFFFFFF;
        func_003B0470(&dst0, &dst0_len, &dst1, &dst1_len, dec, play_pos - dec->iop_buffer);
        break;
    case 3:
        return;
    }
    buffered = dec->buffered;
    whole_bytes = buffered / 1024 * 1024;
    read_pos = (dec->put_pos - buffered + dec->buffer_size) % dec->buffer_size;
    src0_len = dec->buffer_size - read_pos;
    if (whole_bytes < src0_len) src0_len = whole_bytes;
    src1_len = whole_bytes - src0_len;
    buffer = dec->buffer;
    src0 = buffer + read_pos;
    if (dst0_len + dst1_len >= 0x400 && src0_len + src1_len >= 0x400) {
        sent = func_003B0530(dec, dst0, dst0_len, dst1, dst1_len, src0, src0_len, buffer, src1_len);
    }
    dec->buffered -= sent;
    dec->iop_sent += sent;
    dec->iop_write_pos = (dec->iop_write_pos + sent) % dec->iop_size;
}
/* localdecomp:end func_L39_00608818 */

/* localdecomp:start func_L39_006089A0 */
extern u8 D_L39_002DD4E0[];
extern u8 D_L39_002E53E0[];
extern s32 func_00194DF8(void);
extern void func_L39_00608778(void *obj, u8 *buf, s32 size, s32 off);

/* Multi-channel refill: while the playback ring has 256 free bytes and enough sound is buffered,
   takes 256 bytes for each channel out of the interleaved buffer, sets the loop flags at the
   ends of the 0x1000-byte ring and sends each block to that channel's area. */
void func_L39_006089A0(void *dec) {
    s32 *words = dec;
    s32 space = 0;
    s32 space_left, channel, copied;
    u8 *src;
    u8 *dst;

    switch (words[0]) {
    case 1:
        if (words[15] < 0x1000)
            return;
        space = 0x1000 - words[20];
        break;
    case 2:
        space = (func_00194DF8() - words[24]) & 0xFFF;
        break;
    case 3:
        return;
    default:
        break;
    }
    while (space >= 0x100 && words[15] >= words[6] * 256) {
        space_left = space - 0x100;
        for (channel = 0; channel < words[6]; channel++) {
            dst = D_L39_002E53E0;
            copied = 0;
            src = (u8 *)words[13] + (words[14] - words[15] + words[16]) % words[16];
            src += channel * words[7];
            do {
                s32 byte_index;
                for (byte_index = 0; byte_index < words[7]; byte_index++) {
                    *dst++ = *src++;
                    copied++;
                }
                src += words[7] * (words[6] - 1);
            } while (copied < 0x100);
            if (words[24] + 0x100 == 0x1000)
                D_L39_002DD4E0[0x7FF1] = 3;
            if (words[24] == 0) {
                u8 *p = D_L39_002DD4E0 + 0x7F00;
                p[1] = 6;
                p[0x11] = 2;
            }
            func_L39_00608778(words, D_L39_002E53E0, 0x100, (channel << 12) + words[24]);
        }
        space = space_left;
        words[15] -= words[6] * 256;
        words[24] = (words[24] + 0x100) % 0x1000;
        words[20] += 0x100;
    }
}
/* localdecomp:end func_L39_006089A0 */
