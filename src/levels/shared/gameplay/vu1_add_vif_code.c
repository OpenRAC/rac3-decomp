#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

LINKER_REMNANT("asm/levels", func_L01_004C5B40);

/* localdecomp:start func_L01_004C5B48 */
extern s32 *dma_packet_cursor;

/* Appends an empty DMA tag to the packet at `dma_packet_cursor` whose last word is the given VIF
   code. */
void vu1_add_vif_code(s32 vif_code) {
    dma_packet_cursor[0] = 0x10000000;
    dma_packet_cursor[1] = 0;
    dma_packet_cursor[2] = 0;
    dma_packet_cursor[3] = vif_code;
    dma_packet_cursor += 4;
}
/* localdecomp:end func_L01_004C5B48 */
