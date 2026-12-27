#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/display_list_add_image_upload.h"

/* localdecomp:start func_L39_005FD458 */
#include "vu0.h"
/* from boot_elf's `packet_upload_texture` */
__asm__(".extern D_L39_0024CAD0, 16");
__asm__(".extern D_L39_0024CAD0_b, 4");
extern u32 *draw_chain_next_mp;
extern u32 *draw_chain_next_mp_b;
extern void sce_gs_set_def_load_image(void *, short, short, int, int, int, short, short);

/* Appends to the display list the transfer of a w by h 32-bit image from src to GS memory at
   dst, in strips of 32 rows, and returns the matching TEX0 value. */
unsigned long display_list_add_image_upload(u32 src, s32 dst, s32 width, s32 height) {
    s32 bytes_left;
    s32 log2_width;
    s32 log2_height;
    s32 strip_bytes;
    s32 offset;
    s32 t, t2, t3;

    t = plzcw_asm(width);
    log2_width = 30 - t;
    if (width & (width - 1)) log2_width++;
    strip_bytes = width << 7;
    t2 = plzcw_asm(height);
    log2_height = 30 - t2;
    if (height & (height - 1)) log2_height++;
    bytes_left = width * (height << 2);
    t3 = bytes_left - 1;
    bytes_left = (t3 + strip_bytes) & -strip_bytes;
    for (offset = 0; bytes_left > 0; offset += strip_bytes) {
        draw_chain_next_mp[0] = 0x10000006;
        draw_chain_next_mp[1] = 0;
        draw_chain_next_mp[2] = 0;
        draw_chain_next_mp[3] = 0x50000006;
        bytes_left -= strip_bytes;
        draw_chain_next_mp_b = draw_chain_next_mp + 4;
        sce_gs_set_def_load_image(draw_chain_next_mp_b, (dst + offset) >> 8, width >> 6, 0, 0, 0, width, 32);
        draw_chain_next_mp += 0x18;
        draw_chain_next_mp[0] = 0x30000000 | (strip_bytes >> 4);
        draw_chain_next_mp[1] = src + offset;
        draw_chain_next_mp[2] = 0;
        draw_chain_next_mp[3] = 0x50000000 | (strip_bytes >> 4);
        draw_chain_next_mp_b = draw_chain_next_mp + 4;
    }
    return (unsigned long)(dst >> 8) | ((unsigned long)(width >> 6) << 14) | ((unsigned long)log2_width << 26) | ((unsigned long)log2_height << 30) | ((unsigned long)1 << 34);
}
/* localdecomp:end func_L39_005FD458 */

/* localdecomp:start func_L39_005FD668 */
extern s32 vif1_dma_handler_id_mp;
extern s32 dma_channel15_handler_id_mp;
__asm__(".extern D_L39_0024CAE8, 16");
__asm__(".extern D_L39_0024CAEC, 16");
extern void vif1_dma_irq_handler(void);
extern void dmac_bus_error_handler(void);
extern s32 mp_add_dmac_handler(s32, void (*)(void), s32);
extern void mp_unmask_dma_interrupt(s32);

/* Installs the DMA interrupt handlers for VIF1 (channel 1) and channel 15 and enables them,
   unless they are already installed. */
void dmac_vif1_enable(void)
{
    if (vif1_dma_handler_id_mp == 0 && dma_channel15_handler_id_mp == 0) {
        if ((*(volatile u32 *)0x1000E010 & 0x20000) == 0) { /* D_STAT */
            *(u32 *)0x1000E010 = 0x20000;
        }
        vif1_dma_handler_id_mp = mp_add_dmac_handler(1, vif1_dma_irq_handler, 0);
        dma_channel15_handler_id_mp = mp_add_dmac_handler(0xF, dmac_bus_error_handler, 0);
        mp_unmask_dma_interrupt(1);
    }
}
/* localdecomp:end func_L39_005FD668 */
