#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005F05E8 */
typedef struct ModelBatchItem {
    u8 pad[0x10];
    u8 *base;
    s16 h14;
    s16 h16;
    s16 h18;
    s16 h1A;
    s16 h1C;
    s16 h1E;
} ModelBatchItem;

typedef struct ModelBatch {
    s16 count;
    u16 flags;
    u8 pad4[0xC];
    ModelBatchItem items[1];
} ModelBatch;

extern u32 *draw_chain_next_mp;
extern u8 gfx_model_batch_setup_packet[];
extern u8 gfx_model_batch_glow_setup_packet[];
extern u32 glow_pending_mp;
extern void sky_clusters_cull(void *, s32, u8 *);
extern void sky_shell_combine_matrix(void);
extern s32 sky_cluster_project_vertices(u8 *, u8 *, s32);
extern s32 sky_cluster_emit_textured(s32, u8 *, u8 *, u8 *, s32);

/* Draws a batch of models: culls them all against the view into the scratchpad, then appends
   each visible one to the DMA list, choosing the setup packet from the batch flags. */
void gfx_model_batch_draw(ModelBatch *batch) {
    ModelBatchItem *item;
    u8 *culled;
    s32 i;
    s32 previous;
    s32 drew_any;
    s32 alternate;

    if (batch->count != 0) {
        sky_clusters_cull(batch->items, batch->count, (u8 *)0x70003F00); /* scratchpad */
        sky_shell_combine_matrix();
        culled = (u8 *)0x70003F00; /* scratchpad */
        alternate = (batch->flags >> 1) & 1;
        draw_chain_next_mp[0] = 0x30000007;
        drew_any = 0;
        draw_chain_next_mp[2] = 0;
        draw_chain_next_mp[3] = 0x50000007;
        if (alternate != 0) {
            draw_chain_next_mp[1] = (u32)gfx_model_batch_glow_setup_packet;
        } else {
            draw_chain_next_mp[1] = (u32)gfx_model_batch_setup_packet;
        }
        previous = -1;
        draw_chain_next_mp += 4;
        for (i = 0, item = batch->items; i < batch->count; i++, item++, culled++) {
            if (*culled == 0) {
                u8 *base = item->base;
                u8 *b = base + item->h1C;
                u8 *a = base + item->h18;
                u8 *c = base + item->h1A;

                if (sky_cluster_project_vertices(a, (u8 *)0x70000000, item->h14) == 0) {
                    drew_any = 1;
                    previous = sky_cluster_emit_textured(item->h16, b, c, (u8 *)0x70000000, previous);
                }
            }
        }
        if (alternate != 0 && drew_any != 0) {
            glow_pending_mp |= 4;
        }
    }
}
/* localdecomp:end func_L39_005F05E8 */
