#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/render/draw_environment_emit_mp.h"

/* localdecomp:start func_L39_00587E80 */
__asm__(".extern D_L39_0024CAD0, 16");
extern u32 *draw_chain_next_mp;
extern u8 mp_draw_setup_packet[];
extern u8 mp_draw_environment_packet[];
extern s32 mp_view_context[];
extern long scissor_packet_mp[];
extern u32 *draw_chain_next_mp_b;
extern void copy_memory_aligned(void *, void *, s32);
extern void packet_set_gs_register(s32, long);

/* Appends to the draw chain the fixed setup packet, the draw environment and the view's scissor
   rectangle, then sets the fog color from the view and register 0x51 to 0. */
void draw_environment_emit_mp(void) {
    draw_chain_next_mp[0] = 0x30000013;
    draw_chain_next_mp[1] = (u32)mp_draw_setup_packet;
    draw_chain_next_mp[2] = 0;
    draw_chain_next_mp[3] = 0x50000013;
    draw_chain_next_mp += 4;
    draw_chain_next_mp[0] = 0x30000009;
    draw_chain_next_mp[1] = (u32)mp_draw_environment_packet;
    draw_chain_next_mp[2] = 0;
    draw_chain_next_mp[3] = 0x50000009;
    draw_chain_next_mp += 4;
    draw_chain_next_mp[0] = 0x10000003;
    draw_chain_next_mp[1] = 0;
    draw_chain_next_mp[2] = 0;
    draw_chain_next_mp[3] = 0x50000003;
    scissor_packet_mp[2] = mp_view_context[0x90] | ((long)mp_view_context[0x91] << 16) | ((long)mp_view_context[0x92] << 32) | ((long)mp_view_context[0x93] << 48);
    draw_chain_next_mp += 4;
    scissor_packet_mp[4] = mp_view_context[0x90] | ((long)mp_view_context[0x91] << 16) | ((long)mp_view_context[0x92] << 32) | ((long)mp_view_context[0x93] << 48);
    copy_memory_aligned(draw_chain_next_mp, scissor_packet_mp, 0x30);
    draw_chain_next_mp_b = draw_chain_next_mp + 12;
    packet_set_gs_register(0x3D, mp_view_context[0x94] | ((long)mp_view_context[0x95] << 8) | ((long)mp_view_context[0x96] << 16));
    packet_set_gs_register(0x51, 0);
}
/* localdecomp:end func_L39_00587E80 */
