#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/display_list_send.h"

/* localdecomp:start func_L39_005FCDF8 */
/* The max store goes through $gp to the same word the lui loads read (0x24CAE0 in level 39, 0x248F60 in 45):
 * level data, so it is the per-function alias `display_list_size_max_mp_005FCDF8` (D_001E13D0_sda failed in level 45). */
__asm__(".extern D_L39_0024CAD0, 16");
__asm__(".extern D_L39_0024CAD8, 16");
__asm__(".extern D_L39_0024CADC, 16");
__asm__(".extern D_L39_0024CAE0, 16");
extern s32 *display_list_buffers_mp[];
extern s32 *draw_chain_next_mp;
extern s32 display_list_size_limit_mp;
extern s32 display_list_buffer_index_mp;
extern s32 display_list_size_max_mp;

__asm__(".extern D_001D9794_sda, 8");
extern s32 D_001D9794_sda[2];
__asm__(".extern D_L39_0024CAE0_005FCDF8, 4");
extern s32 display_list_size_max_mp_005FCDF8;
extern u32 *mp_sce_dma_get_chan(s32);
extern void mp_sce_dma_send(u32 *, s32 *);
extern void mp_flush_cache(s32);
extern void func_L39_005FCF18(s32);
extern void func_L39_005FCD78(void);
extern void instance_draw_state_reset(void);

/* Ends the frame's display list and sends it to VIF1 by DMA, tracking the largest size used. A
   list that overflowed the buffer is dropped, except from buffer 0, which is sent and followed
   by recovery calls. */
void display_list_send(void) {
    s32 list_start = (s32)display_list_buffers_mp[display_list_buffer_index_mp];
    s32 list_size = (s32)draw_chain_next_mp - list_start;
    u32 *channel;
    s32 overflowed;
    D_001D9794_sda[1] |= 0x1F;
    display_list_size_max_mp_005FCDF8 = list_size < display_list_size_max_mp ? display_list_size_max_mp : list_size;
    overflowed = display_list_size_limit_mp < list_size;
    if (!overflowed || display_list_buffer_index_mp == 0) {
        draw_chain_next_mp[0] = 0x70000000;
        draw_chain_next_mp[1] = 0;
        draw_chain_next_mp[2] = 0;
        draw_chain_next_mp[3] = 0;
        channel = mp_sce_dma_get_chan(1);
        channel[0] |= 0xC0;
        mp_flush_cache(0);
        mp_sce_dma_send(channel, display_list_buffers_mp[display_list_buffer_index_mp]);
        if (overflowed) {
            func_L39_005FCF18(1);
            func_L39_005FCD78();
        }
    } else {
        D_001D9794_sda[1] = 0;
        instance_draw_state_reset();
    }
}
/* localdecomp:end func_L39_005FCDF8 */
