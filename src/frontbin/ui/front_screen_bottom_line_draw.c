#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/front_screen_bottom_line_draw.h"
#include "structs/boot_elf_records.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00381080 */
typedef unsigned int U128_00381080 __attribute__((mode(TI)));
extern struct FrontDmaCursor *front_dma_cursor_00381080;
extern u8 *front_dma_cursor;
__asm__(".extern D_001DA050_00381080, 16");
extern U128_00381080 screen_bottom_line_giftag;


typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} FrontScreenBottomLineDrawData;


/* Appends a four-quadword drawing packet to the display list at `front_dma_cursor`: the GIF tag from
   `screen_bottom_line_giftag`, the value 0x101, a color and two vertices 512 pixels apart at the same height (x
   0x6FF8 and 0x8FF8, y 0x8FE8 in GS 1/16 pixel units), probably a line along the bottom of the
   screen. */
void front_screen_bottom_line_draw(void) {
    *(u32 *)&front_dma_cursor_00381080->unk_00 = 0x10000003;
    *(u32 *)&((FrontDmaCursorData *)front_dma_cursor_00381080)->unk_04 = 0;
    *(u32 *)&front_dma_cursor_00381080->unk_08 = 0;
    *(u32 *)&((FrontDmaCursorData *)front_dma_cursor_00381080)->unk_0C = 0x50000003;
    { u8 *p = (u8 *)front_dma_cursor_00381080; front_dma_cursor_00381080 = (struct FrontDmaCursor *)(p + 16); *(U128_00381080 *)&((FrontScreenBottomLineDrawData *)p)->unk_10 = screen_bottom_line_giftag; }
    { struct FrontDmaCursor *p = front_dma_cursor_00381080; struct FrontDmaCursor *q = (struct FrontDmaCursor *)&p->unk_10; front_dma_cursor_00381080 = q;
    p->unk_10 = 0x101;
    *(unsigned long *)&q->unk_08 = 0x80000000UL;
    *(unsigned long *)&q->unk_10 = 0x8FE86FF8UL;
    *(unsigned long *)&q->unk_18 = 0x8FE88FF8UL;
    }
    front_dma_cursor = &front_dma_cursor_00381080->unk_20;
}
/* localdecomp:end func_00381080 */
