#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0058B1B8 (src/levels/shared/L39_0058B0D8.c) */
typedef struct { u8 p0[8]; s32 w8; } MpVramLayoutView;
extern MpVramLayoutView D_L39_001FC5D0;
extern void func_003A3EF0(s32, unsigned long);

/* localdecomp:start func_L39_00589FE8 */
__asm__(".extern D_L39_0024CBD0_b, 4");
extern u32 *draw_chain_next_mp_us;
extern u32 *D_L39_0024CBD0_b;
extern u8 mp_darken_packet_us[];

/* Builds a small DMA packet that sets the GS register 1 to the packed r, g, b, a colour (bracketed
 * by two GS register 0x4E writes through func_003A3EF0) and advances the packet write pointer. */
void screen_fill_rgba_mp_us(s32 r, s32 g, s32 b, s32 a) {
    func_003A3EF0(0x4E, ((long)(D_L39_001FC5D0.w8 >> 13) | 0x31000000) | (1L << 32));
    func_003A3EF0(1, r | ((long)g << 8) | ((long)b << 16) | ((long)a << 24));
    draw_chain_next_mp_us[0] = 0x30000014;
    draw_chain_next_mp_us[1] = (u32)mp_darken_packet_us;
    draw_chain_next_mp_us[2] = 0;
    draw_chain_next_mp_us[3] = 0x50000014;
    D_L39_0024CBD0_b = draw_chain_next_mp_us + 4;
    func_003A3EF0(0x4E, 0x31000000 | (D_L39_001FC5D0.w8 >> 13));
}
/* localdecomp:end func_L39_00589FE8 */
