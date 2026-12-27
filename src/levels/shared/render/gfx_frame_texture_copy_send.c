#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/render_types.h"

/* localdecomp:start func_L01_00415728 */
extern s32 dma_packet_cursor;
extern u8 gfx_frame_texture_copy_packet_veldin[];


/* Appends a DMA tag to the display list that sends the prebuilt 38-quadword GIF packet at
   `gfx_frame_texture_copy_packet_veldin` to the GS. */
void gfx_frame_texture_copy_send(void) {
    *(s32 *)&((DmaPacketCursorData *)dma_packet_cursor)->unk_00 = 0x30000026;
    *(s32 *)&((DmaPacketCursorData *)dma_packet_cursor)->unk_04 = (s32)gfx_frame_texture_copy_packet_veldin;
    *(s32 *)&((DmaPacketCursorData *)dma_packet_cursor)->unk_08 = 0;
    *(s32 *)&((DmaPacketCursorData *)dma_packet_cursor)->unk_0C = 0x50000026;
    dma_packet_cursor = dma_packet_cursor + 0x10;
}
/* localdecomp:end func_L01_00415728 */
