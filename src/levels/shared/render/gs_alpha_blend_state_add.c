#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/render_types.h"

/* localdecomp:start func_L01_004C5D68 */
extern s32 dma_packet_cursor;
extern u8 D_L01_001DA2B0[];


/* Appends a DMA reference tag that sends the 3 quadwords at D_L01_001DA2B0, probably a GS state
   packet, to the GIF, and advances the packet pointer. */
void gs_state_packet_add_1da2b0(void) {
    *(s32 *)&((DmaPacketCursorData *)dma_packet_cursor)->unk_00 = 0x30000003;
    *(s32 *)&((DmaPacketCursorData *)dma_packet_cursor)->unk_04 = (s32)D_L01_001DA2B0;
    *(s32 *)&((DmaPacketCursorData *)dma_packet_cursor)->unk_08 = 0;
    *(s32 *)&((DmaPacketCursorData *)dma_packet_cursor)->unk_0C = 0x50000003;
    dma_packet_cursor = dma_packet_cursor + 0x10;
}
/* localdecomp:end func_L01_004C5D68 */

/* localdecomp:start func_L01_004C5DC8 */
extern u8 D_L01_001D9D80[];

/* Appends a DMA reference tag that sends the 3 quadwords at D_L01_001D9D80, probably a GS state
   packet, to the GIF, and advances the packet pointer. */
void gs_state_packet_add_1d9d80(void) {
    *(s32 *)&((DmaPacketCursorData *)dma_packet_cursor)->unk_00 = 0x30000003;
    *(s32 *)&((DmaPacketCursorData *)dma_packet_cursor)->unk_04 = (s32)D_L01_001D9D80;
    *(s32 *)&((DmaPacketCursorData *)dma_packet_cursor)->unk_08 = 0;
    *(s32 *)&((DmaPacketCursorData *)dma_packet_cursor)->unk_0C = 0x50000003;
    dma_packet_cursor = dma_packet_cursor + 0x10;
}
/* localdecomp:end func_L01_004C5DC8 */

/* localdecomp:start func_L01_004C5E28 */
extern u8 gs_alpha_blend_packet[];

/* Appends a DMA reference tag that sends the 4 quadwords at `gs_alpha_blend_packet` (alpha test, alpha
   blend and texture filter registers) to the GIF, and advances the packet pointer. */
void gs_alpha_blend_state_add(void) {
    *(s32 *)&((DmaPacketCursorData *)dma_packet_cursor)->unk_00 = 0x30000004;
    *(s32 *)&((DmaPacketCursorData *)dma_packet_cursor)->unk_04 = (s32)gs_alpha_blend_packet;
    *(s32 *)&((DmaPacketCursorData *)dma_packet_cursor)->unk_08 = 0;
    *(s32 *)&((DmaPacketCursorData *)dma_packet_cursor)->unk_0C = 0x50000004;
    dma_packet_cursor = dma_packet_cursor + 0x10;
}
/* localdecomp:end func_L01_004C5E28 */

LINKER_REMNANT("asm/levels", func_L01_004C5E88);
