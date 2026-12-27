#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/render/setup_gif_paging.h"
#include "structs/shared_render_records.h"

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

extern void font_textures_invalidate(void);

typedef struct {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ char *unk_18;
    /* 0x1C */ u8 pad_1C[0x8];
    /* 0x24 */ int unk_24;
    /* 0x28 */ char *unk_28;
} LevelTextureTablesData;

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ short unk_04;
    /* 0x06 */ u8 pad_06[0x2];
} SetupGifPagingUnk28Entry;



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
        for (i = 0; i < ((struct TexturePagingBeginRecord *)*(char **)&((LevelTextureTablesData *)level_texture_tables_mp)->unk_18)->unk_44; i++) {
            unsigned short *page = (unsigned short *)(i * 8 + *(int *)&((LevelTextureTablesData *)level_texture_tables_mp)->unk_24 + 4);
            if (*page >= (mp_vram_layout[1] >> 8)) {
                *page = 0;
            }
        }
        {
            int j;
            for (j = 0; j < ((struct TexturePagingBeginRecord *)*(char **)&((LevelTextureTablesData *)level_texture_tables_mp)->unk_18)->unk_24; j++) {
                ((SetupGifPagingUnk28Entry *)(*(char **)&((LevelTextureTablesData *)level_texture_tables_mp)->unk_28))[j].unk_04 = 0;
            }
        }
    }
    font_textures_invalidate();
}
/* localdecomp:end func_L39_00589538 */
