#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/render/sky_draw_begin.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void sky_draw_begin(void);


typedef struct SkyDrawHeader {
    unsigned char padding[0xC];
    short count;
    unsigned char padding2[2];
    unsigned char *buffer;
} SkyDrawHeader;
extern int front_dma_cursor;
extern SkyDrawHeader *sky_data;
extern int sky_dma_reserved_qword;
extern int front_vram_free_start;
extern int front_vram_next_free;
extern int texture_upload_count;
/* localdecomp:start func_003CE250 */
/* Begins sky drawing: reserves a quadword at the DMA write position (remembered in `sky_dma_reserved_qword`)
   and clears the first 8 bytes of each of the sky's 16-byte entries. */
void sky_draw_begin(void) {
    s32 i;
    s32 dma_ptr = front_dma_cursor;
    SkyDrawHeader *sky = sky_data;
    sky_dma_reserved_qword = dma_ptr;
    dma_ptr += 0x10;
    front_dma_cursor = dma_ptr;
    front_vram_next_free = front_vram_free_start;
    texture_upload_count = 0;
    for (i = 0; i < sky->count; i++) {
        *(unsigned long *)(sky->buffer + i * 16) = 0;
    }
}
/* localdecomp:end func_003CE250 */
