#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/render/gif_reference_prepared_packet.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern int front_dma_cursor[];
/* localdecomp:start func_003A9F70 */
extern int front_dma_cursor[];
extern u32 *front_dma_cursor_g;
extern u8 front_prepared_gif_packet;
/* Appends a reference to the prepared 3-quadword GIF packet `front_prepared_gif_packet` at the write pointer
   (probably a preset of GS register state). */
void gif_reference_prepared_packet(void) {
    ((u32 *)front_dma_cursor[0])[0] = 0x30000003;
    ((u32 *)front_dma_cursor[0])[1] = (u32)&front_prepared_gif_packet;
    ((u32 *)front_dma_cursor[0])[2] = 0;
    ((u32 *)front_dma_cursor[0])[3] = 0x50000003;
    front_dma_cursor_g = (u32 *)front_dma_cursor[0] + 4;
}
/* localdecomp:end func_003A9F70 */
