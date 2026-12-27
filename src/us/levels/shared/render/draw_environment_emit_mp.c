#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_00586D40 */
__asm__(".extern D_L39_0024CBD0, 16");
extern u32 *draw_chain_next_mp_us;
extern u8 D_001A42E0[];
extern u8 mp_draw_environment_packet_us[];
extern s32 mp_view_context_us[];
extern long mp_scissor_packet_us[];
extern u32 *D_L39_0024CBD0_b;
extern void copy_memory_aligned_us(void *, void *, s32);
extern void random_point_near_us(s32, long);

/* Appends three display-list packet tags (two pointing at global buffers) to the packet list,
 * copies a 0x30-byte block into it, and then sends two register writes with `random_point_near_us` (0x3D and
 * 0x51). */
void draw_environment_emit_mp_us(void) {
    draw_chain_next_mp_us[0] = 0x30000013;
    draw_chain_next_mp_us[1] = (u32)D_001A42E0;
    draw_chain_next_mp_us[2] = 0;
    draw_chain_next_mp_us[3] = 0x50000013;
    draw_chain_next_mp_us += 4;
    draw_chain_next_mp_us[0] = 0x30000009;
    draw_chain_next_mp_us[1] = (u32)mp_draw_environment_packet_us;
    draw_chain_next_mp_us[2] = 0;
    draw_chain_next_mp_us[3] = 0x50000009;
    draw_chain_next_mp_us += 4;
    draw_chain_next_mp_us[0] = 0x10000003;
    draw_chain_next_mp_us[1] = 0;
    draw_chain_next_mp_us[2] = 0;
    draw_chain_next_mp_us[3] = 0x50000003;
    mp_scissor_packet_us[2] = mp_view_context_us[0x90] | ((long)mp_view_context_us[0x91] << 16) | ((long)mp_view_context_us[0x92] << 32) | ((long)mp_view_context_us[0x93] << 48);
    draw_chain_next_mp_us += 4;
    mp_scissor_packet_us[4] = mp_view_context_us[0x90] | ((long)mp_view_context_us[0x91] << 16) | ((long)mp_view_context_us[0x92] << 32) | ((long)mp_view_context_us[0x93] << 48);
    copy_memory_aligned_us(draw_chain_next_mp_us, mp_scissor_packet_us, 0x30);
    D_L39_0024CBD0_b = draw_chain_next_mp_us + 12;
    random_point_near_us(0x3D, mp_view_context_us[0x94] | ((long)mp_view_context_us[0x95] << 8) | ((long)mp_view_context_us[0x96] << 16));
    random_point_near_us(0x51, 0);
}
/* localdecomp:end func_L39_00586D40 */
