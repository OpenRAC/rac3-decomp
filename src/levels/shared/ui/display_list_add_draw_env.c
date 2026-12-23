#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/display_list_add_draw_env.h"

/* localdecomp:start func_L39_005FD368 */
__asm__(".extern D_L39_0024CAD0, 16");
extern u32 *draw_chain_next_mp;
extern u32 *draw_chain_next_mp_005FD368 __attribute__((section(".sdata")));
extern u8 mp_draw_environment_packet[];
extern u8 mp_scissor_packet[];
extern void copy_memory_aligned(u32 *, u8 *, s32);

/* Appends to the display list a reference to the draw environment packet, then an inline copy of
   the scissor packet. */
void display_list_add_draw_env(void) {
    draw_chain_next_mp[0] = 0x30000009;
    draw_chain_next_mp[1] = (u32)mp_draw_environment_packet;
    draw_chain_next_mp[2] = 0;
    draw_chain_next_mp[3] = 0x50000009;
    draw_chain_next_mp += 4;
    draw_chain_next_mp[0] = 0x10000003;
    draw_chain_next_mp[1] = 0;
    draw_chain_next_mp[2] = 0;
    draw_chain_next_mp[3] = 0x50000003;
    draw_chain_next_mp_005FD368 = draw_chain_next_mp + 4;
    copy_memory_aligned(draw_chain_next_mp_005FD368, mp_scissor_packet, 0x30);
    draw_chain_next_mp += 12;
}
/* localdecomp:end func_L39_005FD368 */
