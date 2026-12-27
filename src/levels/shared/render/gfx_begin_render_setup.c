#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/render/gfx_begin_render_setup.h"

/* localdecomp:start func_L39_005EDE28 */
__asm__(".extern D_L39_0024CAD0, 16");
__asm__(".extern D_L39_0024C910, 16");
__asm__(".extern D_002402F4, 16");
__asm__(".extern D_002402F0, 16");
__asm__(".extern D_L39_0024CAD0_b, 4");
extern char *draw_chain_next_mp;
extern char *draw_chain_next_mp_b;
extern char *setup_draw_chain_start_mp;
extern int mp_texture_cursor;
extern int mp_texture_allocation_base;
extern char D_L39_002B85A0[];
extern void mp_flush_cache(int);
extern void shrub_proc(void);
extern void spr_dma_from_start(void *first, int second, int third);
extern void shrub_build_texture_dma(void);

/* Prepares the frame's draw buffer: reserves 16 bytes at the DMA cursor, rewinds the texture
   cursor to its base, flushes the cache, then copies a buffer and sets up the texture DMA. */
void gfx_begin_render_setup(void)
{
    char *dma_cursor = draw_chain_next_mp;
    int texture_base = mp_texture_allocation_base;
    setup_draw_chain_start_mp = dma_cursor;
    dma_cursor += 0x10;
    mp_texture_cursor = texture_base;
    draw_chain_next_mp_b = dma_cursor;
    mp_flush_cache(0);
    shrub_proc();
    spr_dma_from_start(D_L39_002B85A0, 0x3200, 0x40);
    shrub_build_texture_dma();
}
/* localdecomp:end func_L39_005EDE28 */
