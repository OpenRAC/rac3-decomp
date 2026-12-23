#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 3B0048.c's earlier functions */
extern void func_003B0950(s32 *);
extern void func_003B0728(u8 *o, s32 a, s32 b, s32 c);

typedef struct { s32 x0; u8 p4[0x14]; s32 x18; s32 x1C; u8 p20[0x14]; s32 x34; s32 x38; s32 x3C; s32 x40; u8 p44[0xC]; s32 x50; u8 p54[0xC]; s32 x60; } S_3AB3A8;
extern s32 func_13D1B0();
typedef struct { u8 pad[0x7F00]; u8 buf[0x100]; } S_2224A0;
extern S_2224A0 D_00222420;
extern u8 D_0022E320[];
/* localdecomp:start func_003B0950 */
extern void func_003B0728(u8 *, s32, s32, s32);
extern S_2224A0 D_00226420;
/* Sends buffered audio for stream type 3, whose channels are interleaved: gathers 0x100 bytes
   per channel into a staging buffer, sets flag bytes at the start and end of each 0x1000-byte
   loop (probably sound processor loop flags) and sends the block. */
void func_003B0950(s32 *decoder_ptr) {
    S_3AB3A8 *decoder = (S_3AB3A8 *)decoder_ptr;
    s32 pending = 0;
    s32 channel, byte_index, gathered;
    u8 *source, *dest;
    switch (decoder->x0) {
    case 1:
        if (decoder->x3C < 0x1000) return;
        pending = 0x1000 - decoder->x50;
        break;
    case 2:
        pending = (func_13D1B0() - decoder->x60) & 0xFFF;
        break;
    case 3:
        return;
    }
    while (pending >= 0x100 && decoder->x3C >= decoder->x18 << 8) {
        s32 pending_after = pending - 0x100;
        for (channel = 0; channel < decoder->x18; channel++) {
            S_2224A0 *staging = &D_00226420;
            u8 *block = staging->buf;
            dest = &D_0022E320[0];
            gathered = 0;
            source = (u8 *)decoder->x34 + (decoder->x38 - decoder->x3C + decoder->x40) % decoder->x40;
            source += channel * decoder->x1C;
            do {
                for (byte_index = 0; byte_index < decoder->x1C; byte_index++) {
                    *dest++ = *source++;
                    gathered++;
                }
                source += decoder->x1C * (decoder->x18 - 1);
            } while (gathered < 0x100);
            if (decoder->x60 + 0x100 == 0x1000) staging->buf[0xF1] = 3;
            if (decoder->x60 == 0) {
                block[1] = 6;
                block[0x11] = 2;
            }
            func_003B0728((u8 *)decoder, (s32)&D_0022E320[0], 0x100, (channel << 12) + decoder->x60);
        }
        decoder->x60 = (decoder->x60 + 0x100) % 0x1000;
        decoder->x3C -= decoder->x18 << 8;
        decoder->x50 += 0x100;
        pending = pending_after;
    }
}
/* localdecomp:end func_003B0950 */
