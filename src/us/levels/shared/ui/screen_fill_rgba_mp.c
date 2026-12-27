#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/ui_types.h"

extern MpVramLayoutView D_L39_001FC5D0;
extern void random_point_near_us(s32, unsigned long);

/* localdecomp:start func_L39_00589FE8 */
__asm__(".extern D_L39_0024CBD0_b, 4");
extern u32 *draw_chain_next_mp_us;
extern u32 *D_L39_0024CBD0_b;
extern u8 mp_darken_packet_us[];

/* Builds a small DMA packet that sets the GS register 1 to the packed r, g, b, a colour (bracketed
 * by two GS register 0x4E writes through `random_point_near_us`) and advances the packet write pointer. */
void screen_fill_rgba_mp_us(s32 r, s32 g, s32 b, s32 a) {
    random_point_near_us(0x4E, ((long)(D_L39_001FC5D0.unk_08 >> 13) | 0x31000000) | (1L << 32));
    random_point_near_us(1, r | ((long)g << 8) | ((long)b << 16) | ((long)a << 24));
    draw_chain_next_mp_us[0] = 0x30000014;
    draw_chain_next_mp_us[1] = (u32)mp_darken_packet_us;
    draw_chain_next_mp_us[2] = 0;
    draw_chain_next_mp_us[3] = 0x50000014;
    D_L39_0024CBD0_b = draw_chain_next_mp_us + 4;
    random_point_near_us(0x4E, 0x31000000 | (D_L39_001FC5D0.unk_08 >> 13));
}
/* localdecomp:end func_L39_00589FE8 */
