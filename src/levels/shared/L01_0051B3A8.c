#include "common.h"

/* localdecomp:start func_L01_0051B3A8 */
typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); u8 pad14[0x20 - 0x14]; void (*fn)(void *, void *, void *, s32); } VT_0051B3A8;
typedef struct { u8 b[16]; } Raw16_0051B3A8;
extern s32 func_L01_0051B3A8(u8 *p, f32 *a, f32 *b, f32 *c, f32 *d);
__asm__(".extern D_L01_001DC210_0051B3A8, 4");
extern s32 D_L01_001DC210_0051B3A8;
extern Raw16_0051B3A8 D_L01_001DC110;

/* Computes the element's bounds with D_L01_001DC110 as the parent rectangle and writes left,
   top, right and bottom to the four outputs if it is a text block element. Returns 1 then, else
   0. */
s32 func_L01_0051B3A8(u8 *element, f32 *left_out, f32 *top_out, f32 *right_out, f32 *bottom_out) {
    Raw16_0051B3A8 parent_rect;
    f32 rect[4];
    if ((*(VT_0051B3A8 **)(element + 8))->isA(element, D_L01_001DC210_0051B3A8)) {
        parent_rect = D_L01_001DC110;
        (*(VT_0051B3A8 **)(element + 8))->fn(element, &parent_rect, rect, 1);
        *left_out = rect[0];
        *top_out = rect[1];
        *right_out = rect[2];
        *bottom_out = rect[3];
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051B3A8 */
