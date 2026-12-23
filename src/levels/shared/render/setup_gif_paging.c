#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00589538 */
extern int *draw_chain_next_mp;
extern int *texture_paging_dma_tag_mp;
extern int mp_texture_cursor;
extern int mp_texture_allocation_base;
extern int mp_vram_layout[];
extern int texture_upload_count_mp;
extern int texture_tex0_cache_count_mp;
__asm__(".extern D_L39_0024CAD0, 16");
__asm__(".extern D_L39_0024B9F4, 16");
__asm__(".extern D_002402F0, 16");
__asm__(".extern D_002402F4, 16");
__asm__(".extern D_L39_0024BA00, 16");
extern long D_001D6E20_sda;
extern long D_001D6E28_sda;
extern int D_001D6E30_sda;
extern long texture_table_mp[];
extern char level_texture_tables_mp[] __attribute__((section(".sdata")));

extern void func_L39_00591B88(void);

/* Starts a new round of texture paging: reserves a DMA tag in the chain, resets the VRAM texture
   cursor and upload count and forgets the cached TEX0 words. With keep_tables zero it also
   clears the level tables' record of pages that are no longer in VRAM. */
void texture_paging_begin_mp(int keep_tables) {
    int *chain = draw_chain_next_mp;
    int i;
    texture_paging_dma_tag_mp = chain;
    chain += 4;
    draw_chain_next_mp = chain;
    mp_texture_cursor = mp_texture_allocation_base;
    texture_upload_count_mp = 0;
    {
        int k;
        for (k = 0; k < texture_tex0_cache_count_mp; k++) {
            texture_table_mp[k * 2] = 0;
        }
    }
    D_001D6E20_sda = 0;
    D_001D6E28_sda = 0;
    D_001D6E30_sda = 0;
    if (keep_tables == 0) {
        for (i = 0; i < *(int *)(*(char **)(level_texture_tables_mp + 0x18) + 0x44); i++) {
            unsigned short *page = (unsigned short *)(i * 8 + *(int *)(level_texture_tables_mp + 0x24) + 4);
            if (*page >= (mp_vram_layout[1] >> 8)) {
                *page = 0;
            }
        }
        {
            int j;
            for (j = 0; j < *(int *)(*(char **)(level_texture_tables_mp + 0x18) + 0x24); j++) {
                *(short *)(*(char **)(level_texture_tables_mp + 0x28) + j * 8 + 4) = 0;
            }
        }
    }
    func_L39_00591B88();
}
/* localdecomp:end func_L39_00589538 */
