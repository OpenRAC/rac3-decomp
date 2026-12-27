#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/render/sky_draw_begin.h"
#include "structs/globals_render.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void sky_draw_begin(void);


extern int front_dma_cursor;
extern struct SkyData *sky_data;
extern int sky_dma_reserved_qword;
extern int front_vram_free_start;
extern int front_vram_next_free;
extern int texture_upload_count;

typedef struct {
    /* 0x00 */ unsigned long unk_00;
    /* 0x08 */ u8 pad_08[0x8];
} SkyDrawBeginBufferEntry;

/* localdecomp:start func_003CE250 */
/* Begins sky drawing: reserves a quadword at the DMA write position (remembered in `sky_dma_reserved_qword`)
   and clears the first 8 bytes of each of the sky's 16-byte entries. */
void sky_draw_begin(void) {
    s32 i;
    s32 dma_ptr = front_dma_cursor;
    struct SkyData *sky = sky_data;
    sky_dma_reserved_qword = dma_ptr;
    dma_ptr += 0x10;
    front_dma_cursor = dma_ptr;
    front_vram_next_free = front_vram_free_start;
    texture_upload_count = 0;
    for (i = 0; i < sky->count; i++) {
        ((SkyDrawBeginBufferEntry *)sky->buffer)[i].unk_00 = 0;
    }
}
/* localdecomp:end func_003CE250 */
