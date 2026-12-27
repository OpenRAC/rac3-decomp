#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/render/append_dma_tag.h"
#include "structs/globals_movie.h"
#include "structs/globals_render.h"
#include "structs/globals_system.h"
#include "structs/network_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */


/* localdecomp:start func_003A9C70 */

extern DmaTag *front_dma_cursor;
/* Appends an empty DMA cnt tag with the interrupt bit set, for `qwords` quadwords of following
   data. */
void packet_add_irq_tag(u32 qwords) {
    DmaTag *tag = front_dma_cursor++;
    tag->a = qwords + 0x90000000;
    tag->b = 0; tag->c = 0; tag->d = 0;
}
/* localdecomp:end func_003A9C70 */
