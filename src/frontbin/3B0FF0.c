#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

typedef struct { u8 p0[8]; s32 f8; s32 fC; unsigned long f10; unsigned long f18; } O_ABA48;
extern s32 D_001DA0B4_003B0FF0;
extern u8 D_001D87C8[];
extern s32 func_003B25A0_003B0FF0();
extern s32 func_003B2648_003B0FF0();
extern s32 func_003B0040();
extern s32 func_003B25C0_003B0FF0();
/* localdecomp:start func_003B0FF0 */
typedef struct { u8 p0[8]; s32 f8; s32 fC; unsigned long f10; unsigned long f18; } O_ABA48_003B0FF0;
extern s32 D_001DA0B4_003B0FF0_003B0FF0;
extern u8 D_001D87C8_003B0FF0[];
extern s32 func_003B25A0_003B0FF0_003B0FF0();
extern s32 func_003B2648_003B0FF0_003B0FF0();
extern s32 func_003B0040_003B0FF0();
extern s32 func_003B25C0_003B0FF0_003B0FF0();
extern s32 func_003B11D8_003B0FF0();
/* Stream callback for the movie's video data: copies the packet, which may wrap around the read
   buffer, into the video decoder's input ring and records its time stamps. Returns 1 if any
   bytes were stored. */
s32 func_003B0FF0(s32 unused, O_ABA48_003B0FF0 *packet, u8 *read_buffer) {
    s32 put_area[4];
    s32 ring_size, data, size, first_size, wrap_size, copied;
    ring_size = *(s32 *)(read_buffer + 0x50008);
    data = packet->f8;
    size = packet->fC;
    first_size = (s32)read_buffer + ring_size - data;
    first_size = (size < first_size) ? size : first_size;
    wrap_size = size - first_size;
    func_003B25A0_003B0FF0_003B0FF0(D_001DA0B4_003B0FF0_003B0FF0, &put_area[0], &put_area[1], &put_area[2], &put_area[3]);
    copied = func_003B11D8_003B0FF0((put_area[0] & 0xFFFFFFF) | 0x20000000, put_area[1], (put_area[2] & 0xFFFFFFF) | 0x20000000, put_area[3], data, first_size, read_buffer, wrap_size);
    if (copied > 0) {
        if (func_003B2648_003B0FF0_003B0FF0(D_001DA0B4_003B0FF0_003B0FF0, packet->f10, packet->f18, put_area[0], copied) == 0) {
            func_003B0040_003B0FF0(D_001D87C8_003B0FF0);
        }
    }
    func_003B25C0_003B0FF0_003B0FF0(D_001DA0B4_003B0FF0_003B0FF0, copied);
    return copied > 0;
}
/* localdecomp:end func_003B0FF0 */

typedef struct { u8 p0[8]; u32 f8; s32 fC; } O_ABB60;
extern s32 D_001DA0B8;
/* localdecomp:start func_003B1108 */
typedef struct { u8 p0[8]; u32 f8; s32 fC; } O_ABB60_003B1108;
extern s32 D_001DA0B8_003B1108;
extern s32 func_003B11D8_003B1108();
/* Stream callback for the movie's audio data: like func_003B0FF0, but skips the packet's 4-byte
   header and hands the data to the audio decoder. Returns 1 if any bytes were stored. */
s32 func_003B1108(s32 unused, O_ABB60_003B1108 *packet, u8 *read_buffer) {
    s32 put_area[4];
    s32 a0, a1, a2, a3;
    s32 ring_size, size, wrap_size, first_size, copied;
    u32 data, end;
    ring_size = *(s32 *)(read_buffer + 0x50008);
    data = packet->f8 + 4;
    end = (u32)read_buffer + ring_size;
    data = (data >= end) ? data - ring_size : data;
    size = packet->fC - 4;
    first_size = end - data;
    first_size = (size < first_size) ? size : first_size;
    wrap_size = size - first_size;
    func_003B0218(D_001DA0B8_003B1108, put_area, &put_area[1], &put_area[2], &put_area[3]);
    a1 = put_area[1];
    a0 = put_area[0];
    a2 = put_area[2];
    a3 = put_area[3];
    copied = func_003B11D8_003B1108(a0, a1, a2, a3, data, first_size, read_buffer, wrap_size);
    func_003B02E8(D_001DA0B8_003B1108, copied);
    return copied > 0;
}
/* localdecomp:end func_003B1108 */
