#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start mp_finish_sky_chain */
extern u32 *mp_packet_cursor_00292FF0;
extern u32 *mp_sky_chain_head_00292FF0;
extern u32 *mp_sky_chain_tail;
extern s32 mp_texture_cursor_00292FF0;
extern s32 mp_texture_allocation_base_00292FF0;
extern void func_0028B9A8();
extern void mp_queue_texture_upload_tail();
/* from frontbin's `dma_close_draw_section` */
__asm__(".extern mp_sky_chain_head_00292FF0, 16");
__asm__(".extern mp_packet_cursor_00292FF0, 16");
__asm__(".extern mp_sky_chain_tail, 16");
__asm__(".extern mp_texture_cursor_00292FF0, 16");
__asm__(".extern mp_texture_allocation_base_00292FF0, 16");
/*
 * Patch the reserved links to run texture setup before sky drawing and restore the texture cursor
 * for the scene.
 */
void mp_finish_sky_chain(void) {
    u32 *tail = mp_packet_cursor_00292FF0;
    mp_sky_chain_tail = tail;
    tail += 4;
    mp_packet_cursor_00292FF0 = tail;
    mp_sky_chain_head_00292FF0[0] = 0x20000000;
    mp_sky_chain_head_00292FF0[1] = (u32)mp_packet_cursor_00292FF0;
    mp_sky_chain_head_00292FF0[2] = 0;
    mp_sky_chain_head_00292FF0[3] = 0;
    func_0028B9A8();
    mp_queue_texture_upload_tail();
    mp_packet_cursor_00292FF0[0] = 0x20000000;
    mp_packet_cursor_00292FF0[1] = (u32)(mp_sky_chain_head_00292FF0 + 4);
    mp_packet_cursor_00292FF0[2] = 0;
    mp_packet_cursor_00292FF0[3] = 0;
    mp_packet_cursor_00292FF0 += 4;
    mp_sky_chain_tail[0] = 0x20000000;
    mp_sky_chain_tail[1] = (u32)mp_packet_cursor_00292FF0;
    mp_sky_chain_tail[2] = 0;
    mp_sky_chain_tail[3] = 0;
    mp_texture_cursor_00292FF0 = mp_texture_allocation_base_00292FF0;
}
/* localdecomp:end mp_finish_sky_chain */

LINKER_REMNANT("asm/mp_core/remnants", func_00293108);

/* localdecomp:start mp_draw_sky_layer */
typedef struct {
    /* 0x00 */ u16 pad;
    /* 0x02 */ u16 flags;
} SkyLayer;
typedef struct {
    /* 0x00 */ u8 pad[6];
    /* 0x06 */ s16 layerCount;
    /* 0x08 */ u8 pad2[0x18];
    /* 0x20 */ SkyLayer *layers[1];
} SkyHeader;
extern SkyHeader *mp_sky_header[];
extern void mp_draw_sky_overlay_00293110(SkyLayer *);
extern void mp_draw_sky_batches_00293110(SkyLayer *);
/* Dispatch a valid layer index to the drawing path selected by the low flag bit. */
void mp_draw_sky_layer(s32 index) {
    SkyHeader *sky = mp_sky_header[0];
    if (index < sky->layerCount) {
        SkyLayer *layer = sky->layers[index];
        if (layer->flags & 1) mp_draw_sky_overlay_00293110(layer);
        else mp_draw_sky_batches_00293110(layer);
    }
}
/* localdecomp:end mp_draw_sky_layer */
