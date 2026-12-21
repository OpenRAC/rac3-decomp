#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start mp_sce_dma_get_chan */
extern s32 mp_dma_channels[];
/* mp_sce_dma_get_chan: Return the DMA register block for channel index or null for an index
 * of ten or more. */
s32 mp_sce_dma_get_chan(u32 index) {
    if (index >= 10) {
        return 0;
    }
    return mp_dma_channels[index];
}
/* localdecomp:end mp_sce_dma_get_chan */
