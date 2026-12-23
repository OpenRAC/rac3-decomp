#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_005FD368 (src/levels/shared/L39_005FD368.c) */
/* localdecomp:start func_L39_005FABD0 */
__asm__(".extern D_L39_0024CBD0, 16");
extern u32 *draw_chain_next_mp_us;
extern u32 *D_L39_0024CBD0_005FABD0 __attribute__((section(".sdata")));
extern u8 mp_draw_environment_packet_us[];
extern u8 mp_scissor_packet_us[];
extern void func_00388550(u32 *, u8 *, s32);

/* Appends two small DMA-style packet headers to the display list at `draw_chain_next_mp_us`, copies 0x30
 * bytes from `mp_scissor_packet_us` after them, and advances the list pointer by 12 words. */
void display_list_add_draw_env_us(void) {
    draw_chain_next_mp_us[0] = 0x30000009;
    draw_chain_next_mp_us[1] = (u32)mp_draw_environment_packet_us;
    draw_chain_next_mp_us[2] = 0;
    draw_chain_next_mp_us[3] = 0x50000009;
    draw_chain_next_mp_us += 4;
    draw_chain_next_mp_us[0] = 0x10000003;
    draw_chain_next_mp_us[1] = 0;
    draw_chain_next_mp_us[2] = 0;
    draw_chain_next_mp_us[3] = 0x50000003;
    D_L39_0024CBD0_005FABD0 = draw_chain_next_mp_us + 4;
    func_00388550(D_L39_0024CBD0_005FABD0, mp_scissor_packet_us, 0x30);
    draw_chain_next_mp_us += 12;
}
/* localdecomp:end func_L39_005FABD0 */
