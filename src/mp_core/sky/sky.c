#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_draw_sky_batches */
typedef struct { u16 pad; u16 flags; } SkyLayerHeader;
typedef struct { u8 pad[0x10]; u8 *base; s16 vertexCount; s16 drawCount; s16 vertexOffset; s16 indexOffset; s16 drawDataOffset; s16 unused1E; } SkyBatch;
typedef struct { s16 batchCount; u16 flags; u8 pad[0xC]; SkyBatch items[1]; } SkyLayer;
extern u32 *mp_packet_cursor_00293170;
extern s32 mp_glow_requests;
extern u8 mp_alternate_sky_packet[];
extern u8 mp_normal_sky_packet[];
extern void func_00293A38(SkyBatch *, s32, u8 *);
extern void func_002934B0(void);
extern s32 func_00293558(u8 *, u8 *, s32);
extern s32 func_00293750(s32, u8 *, u8 *, u8 *, s32);
/* from rac3-uya-decomp's func_003CE690 */
/* mp_draw_sky_batches: Cull the supplied sky layer's batches and transform visible vertices in
   scratchpad. Request the glow pass if an alternate batch drew. */
void mp_draw_sky_batches(SkyLayerHeader *header) {
    SkyLayer *layer = (SkyLayer *)header;
    SkyBatch *batch;
    u8 *culled;
    s32 index;
    s32 alternate;
    s32 drawn;
    s32 previousState;
    if (layer->batchCount != 0) {
        func_00293A38(layer->items, layer->batchCount, (u8 *)0x70003F00);
        func_002934B0();
        culled = (u8 *)0x70003F00;
        alternate = (layer->flags >> 1) & 1;
        mp_packet_cursor_00293170[0] = 0x30000007;
        drawn = 0;
        mp_packet_cursor_00293170[2] = 0;
        mp_packet_cursor_00293170[3] = 0x50000007;
        if (alternate) mp_packet_cursor_00293170[1] = (u32)mp_alternate_sky_packet;
        else mp_packet_cursor_00293170[1] = (u32)mp_normal_sky_packet;
        previousState = -1;
        mp_packet_cursor_00293170 += 4;
        for (index = 0, batch = layer->items; index < layer->batchCount; index++, batch++, culled++) {
            if (*culled == 0) {
                /* The three stream offsets are relative to the base stored in this batch. */
                u8 *base = batch->base;
                u8 *drawData = base + batch->drawDataOffset;
                u8 *vertices = base + batch->vertexOffset;
                u8 *indices = base + batch->indexOffset;
                if (func_00293558(vertices, (u8 *)0x70000000, batch->vertexCount) == 0) {
                    drawn = 1;
                    previousState = func_00293750(batch->drawCount, drawData, indices, (u8 *)0x70000000, previousState);
                }
            }
        }
        if (alternate && drawn) mp_glow_requests |= 4;
    }
}
/* localdecomp:end mp_draw_sky_batches */

/* localdecomp:start mp_draw_sky_overlay */
typedef SkyBatch SkyOverlayBatch;
typedef struct { s16 batchCount; u16 flags; u8 pad[0xC]; SkyOverlayBatch items[1]; } SkyOverlay;
extern u32 *mp_packet_cursor_00293318;
extern u8 mp_overlay_sky_packet[];
extern s32 mp_vram_layout[];
extern void func_00293A38(SkyOverlayBatch *, s32, u8 *);
extern void func_00293650(s32, u8 *, u8 *, u8 *);
extern void mp_queue_gs_register(s32, unsigned long);
/* mp_draw_sky_overlay: Draw the visible batches of the supplied overlay layer with its own
   setup packet, then restore test and depth state. */
void mp_draw_sky_overlay(SkyLayerHeader *header) {
    SkyOverlay *layer = (SkyOverlay *)header;
    SkyOverlayBatch *batch;
    u8 *culled;
    s32 index;
    if (layer->batchCount != 0) {
        func_00293A38(layer->items, layer->batchCount, (u8 *)0x70003F00);
        func_002934B0();
        culled = (u8 *)0x70003F00;
        batch = layer->items;
        mp_packet_cursor_00293318[0] = 0x30000007;
        mp_packet_cursor_00293318[1] = (u32)mp_overlay_sky_packet;
        mp_packet_cursor_00293318[2] = 0;
        mp_packet_cursor_00293318[3] = 0x50000007;
        mp_packet_cursor_00293318 += 4;
        for (index = 0; index < layer->batchCount; index++, batch++, culled++) {
            if (*culled == 0) {
                u8 *base = batch->base;
                u8 *drawData = base + batch->drawDataOffset;
                u8 *vertices = base + batch->vertexOffset;
                u8 *indices = base + batch->indexOffset;
                if (func_00293558(vertices, (u8 *)0x70000000, batch->vertexCount) == 0) {
                    func_00293650(layer->items[index].drawCount, drawData, indices, (u8 *)0x70000000);
                }
            }
        }
        mp_queue_gs_register(0x47, 0x3180B);
        mp_queue_gs_register(0x4E, ((mp_vram_layout[2] >> 13) | 0x1000000) | 0x100000000L);
    }
}
/* localdecomp:end mp_draw_sky_overlay */

LINKER_REMNANT("asm/mp_core/remnants", func_002934A8);
ASM_FUNC("asm/mp_core/handwritten", func_002934B0);
ASM_FUNC("asm/mp_core/handwritten", func_00293558);
ASM_FUNC("asm/mp_core/handwritten", func_00293650);
ASM_FUNC("asm/mp_core/handwritten", func_00293750);
ASM_FUNC("asm/mp_core/handwritten", func_00293A38);
LINKER_REMNANT("asm/mp_core/remnants", func_00293B28);
