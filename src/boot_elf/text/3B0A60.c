#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003B0B80(s32 *);
extern s32 func_003B0A60();
/* --- end of declarations from other files --- */

/* localdecomp:start func_003B0A60 */
extern void func_0011F0A0(s32);
extern s32 func_0011F1E0(s32 *, s32);
/* Flushes the data cache and queues a DMA transfer of `length` bytes to IOP address `dst`,
   retrying until it is accepted. Returns the length, or 0 if it was not positive. The first
   argument is unused. */
s32 func_003B0A60(s32 unused, s32 dst, s32 src, s32 length) {
    s32 transfer[4];
    s32 transfer_id;
    if (length <= 0) return 0;
    func_0011F0A0(0);
    transfer[0] = src; transfer[1] = dst; transfer[2] = length; transfer[3] = 0;
    do { transfer_id = func_0011F1E0(transfer, 1); } while (transfer_id == 0);
    return length;
}
/* localdecomp:end func_003B0A60 */

/* localdecomp:start func_003B0AE0 */
extern void func_11F0A0();
extern s32 func_11F1E0();
extern s32 func_11F1C0();
extern s32 func_13D180();
/* Copies `size` bytes into the decoder's IOP buffer, waits for the DMA to finish, then calls
   func_13D180 to pass them on to offset spu_offset (probably in sound memory). */
void func_003B0AE0(u8 *dec, s32 src, s32 size, s32 spu_offset) {
    s32 transfer[4];
    s32 transfer_id;
    func_11F0A0(0);
    transfer[0] = src;
    transfer[1] = *(s32 *)(dec + 0x48);
    transfer[2] = size;
    transfer[3] = 0;
    do {
        transfer_id = func_11F1E0(transfer, 1);
    } while (transfer_id == 0);
    do {
    } while (func_11F1C0(transfer_id) >= 0);
    func_13D180(size, spu_offset);
}
/* localdecomp:end func_003B0AE0 */

/* localdecomp:start func_003B0B80 */
typedef struct { s32 x0; u8 p4[0x30]; s32 x34; s32 x38; s32 x3C; s32 x40; s32 x44; s32 x48; s32 x4C; s32 x50; s32 x54; s32 x58; } S_3AB220;
extern u32 func_13D158();
/* Mode 2 refill: finds the free space in the IOP ring buffer (all that is left to fill before
   playback, else what the play position has freed) and copies buffered sound into it once at
   least 0x400 bytes fit. */
void func_003B0B80(s32 *dec) {
    S_3AB220 *ring = (S_3AB220 *)dec;
    s32 dst0, dst0_len, dst1, dst1_len;
    s32 sent = 0;
    s32 buffer, src0;
    s32 buffered, whole_bytes, read_pos, src0_len, src1_len;
    s32 play_pos;
    switch (ring->x0) {
    case 1:
        dst0 = ring->x48 + ring->x50 % ring->x4C;
        dst0_len = ring->x4C - ring->x50;
        dst1 = 0;
        dst1_len = 0;
        break;
    case 2:
        play_pos = func_13D158() & 0xFFFFFF;
        func_003B0828(&dst0, &dst0_len, &dst1, &dst1_len, ring, play_pos - ring->x48);
        break;
    case 3:
        return;
    }
    buffered = ring->x3C;
    whole_bytes = buffered / 1024 * 1024;
    read_pos = (ring->x38 - buffered + ring->x40) % ring->x40;
    src0_len = ring->x40 - read_pos;
    if (whole_bytes < src0_len) src0_len = whole_bytes;
    src1_len = whole_bytes - src0_len;
    buffer = ring->x34;
    src0 = buffer + read_pos;
    if (dst0_len + dst1_len >= 0x400 && src0_len + src1_len >= 0x400) {
        sent = func_003B08E8(ring, dst0, dst0_len, dst1, dst1_len, src0, src0_len, buffer, src1_len);
    }
    ring->x3C -= sent;
    ring->x50 += sent;
    ring->x58 = (ring->x58 + sent) % ring->x4C;
}
/* localdecomp:end func_003B0B80 */
