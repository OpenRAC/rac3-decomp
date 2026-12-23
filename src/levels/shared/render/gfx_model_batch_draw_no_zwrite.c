#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/render/gfx_model_batch_draw_no_zwrite.h"

/* localdecomp:start func_L39_005F0790 */
typedef struct { u8 pad[0x10]; u8 *base; s16 h14; s16 h16; s16 h18; s16 h1A; s16 h1C; s16 h1E; } NoZwriteBatchItem;
typedef struct { s16 count; u16 flags; u8 pad[0xC]; NoZwriteBatchItem items[1]; } NoZwriteBatch;
typedef struct { u8 p0[8]; s32 w8; } NoZwriteVramLayout;
__asm__(".extern D_L39_0024CAD0, 16");
__asm__(".extern D_L39_0024CAD0_b, 4");
extern u32 *draw_chain_next_mp;
extern u32 *draw_chain_next_mp_b;
extern NoZwriteVramLayout mp_vram_layout;
extern u8 gfx_model_batch_no_zwrite_packet[];
extern void sky_clusters_cull(void *, s32, u8 *);
extern void sky_shell_combine_matrix(void);
extern s32 sky_cluster_project_vertices(u8 *, u8 *, s32);
extern void sky_cluster_emit_gouraud(s32, u8 *, u8 *, u8 *);
extern void packet_set_gs_register(s32, unsigned long);

/* Draws a batch of models like the other batch drawer, with a different setup packet and
   per-item emitter, then restores the GS test and depth buffer registers. */
void gfx_model_batch_draw_no_zwrite(NoZwriteBatch *batch) {
    s32 i;
    NoZwriteBatchItem *items;
    NoZwriteBatchItem *item;
    u8 *culled;
    if (batch->count != 0) {
        items = batch->items;
        sky_clusters_cull(items, batch->count, (u8 *)0x70003F00); /* scratchpad */
        sky_shell_combine_matrix();
        draw_chain_next_mp[0] = 0x30000007;
        draw_chain_next_mp[1] = (u32)gfx_model_batch_no_zwrite_packet;
        draw_chain_next_mp[2] = 0;
        draw_chain_next_mp[3] = 0x50000007;
        draw_chain_next_mp_b = draw_chain_next_mp + 4;
        culled = (u8 *)0x70003F00; /* scratchpad */
        item = items;
        for (i = 0; i < batch->count; i++, item++, culled++) {
            if (*culled == 0) {
                u8 *a = item->base + item->h1C;
                u8 *c = item->base + item->h18;
                u8 *b = item->base + item->h1A;
                if (sky_cluster_project_vertices(c, (u8 *)0x70000000, item->h14) == 0) {
                    sky_cluster_emit_gouraud(batch->items[i].h16, a, b, (u8 *)0x70000000);
                }
            }
        }
        packet_set_gs_register(0x47, 0x3180B);
        packet_set_gs_register(0x4E, ((long)(mp_vram_layout.w8 >> 13) | 0x1000000) | (1L << 32));
    }
}
/* localdecomp:end func_L39_005F0790 */
