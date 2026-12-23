#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003B13A8 */
typedef struct { u8 p0[8]; s32 data; s32 length; unsigned long pts; unsigned long dts; } O_ABA48;
extern s32 D_001DA0B4_003B13A8;
extern u8 D_001D87C8[];
extern s32 func_003B2958_003B13A8();
extern s32 func_003B2A00_003B13A8();
extern s32 func_003B03F8();
extern s32 func_003B2978_003B13A8();
extern s32 func_003B1590();
/* Video stream callback: copies a demuxed packet, which may wrap round the read ring, into the
   video input buffer and records its timestamps. Returns nonzero if anything was copied. */
s32 func_003B13A8(s32 mpeg, O_ABA48 *packet, u8 *read_ring) {
    s32 areas[4];
    s32 ring_size, data, length, first_len, second_len, copied;
    ring_size = *(s32 *)(read_ring + 0x50008);
    data = packet->data;
    length = packet->length;
    first_len = (s32)read_ring + ring_size - data;
    first_len = (length < first_len) ? length : first_len;
    second_len = length - first_len;
    func_003B2958_003B13A8(D_001DA0B4_003B13A8, &areas[0], &areas[1], &areas[2], &areas[3]);
    copied = func_003B1590((areas[0] & 0xFFFFFFF) | 0x20000000, areas[1], (areas[2] & 0xFFFFFFF) | 0x20000000, areas[3], data, first_len, read_ring, second_len);
    if (copied > 0) {
        if (func_003B2A00_003B13A8(D_001DA0B4_003B13A8, packet->pts, packet->dts, areas[0], copied) == 0) {
            func_003B03F8(D_001D87C8);
        }
    }
    func_003B2978_003B13A8(D_001DA0B4_003B13A8, copied);
    return copied > 0;
}
/* localdecomp:end func_003B13A8 */

/* localdecomp:start func_003B14C0 */
typedef struct { u8 p0[8]; u32 data; s32 length; } O_ABB60;
extern s32 D_001DA0B8;
extern s32 func_003B1590();
/* Audio stream callback: copies a demuxed packet, less its 4-byte prefix and possibly wrapping
   round the read ring, into the audio decoder. Returns nonzero if anything was copied. */
s32 func_003B14C0(s32 mpeg, O_ABB60 *packet, u8 *read_ring) {
    s32 v[4];
    s32 dst0, dst0_len, dst1, dst1_len;
    s32 ring_size, length, second_len, first_len, copied;
    u32 data, ring_end;
    ring_size = *(s32 *)(read_ring + 0x50008);
    data = packet->data + 4;
    ring_end = (u32)read_ring + ring_size;
    data = (data >= ring_end) ? data - ring_size : data;
    length = packet->length - 4;
    first_len = ring_end - data;
    first_len = (length < first_len) ? length : first_len;
    second_len = length - first_len;
    func_003B05D0(D_001DA0B8, v, &v[1], &v[2], &v[3]);
    dst0_len = v[1];
    dst0 = v[0];
    dst1 = v[2];
    dst1_len = v[3];
    copied = func_003B1590(dst0, dst0_len, dst1, dst1_len, data, first_len, read_ring, second_len);
    func_003B06A0(D_001DA0B8, copied);
    return copied > 0;
}
/* localdecomp:end func_003B14C0 */
