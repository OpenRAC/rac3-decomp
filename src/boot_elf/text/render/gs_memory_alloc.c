#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/render/gs_memory_alloc.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003D6DD8 */
/* Rounds the graphics memory cursor up to a multiple of 0x2000 and advances it by size. Callers
   use the return value as the address of the new block (nothing is returned explicitly). */
void vram_reserve(s32 *cursor, s32 size) { s32 aligned = *cursor; aligned = (aligned + 0x1FFF) & -0x2000; *cursor = aligned + size; }
/* localdecomp:end func_003D6DD8 */

/* localdecomp:start func_003D6DF8 */
/* Appends an untextured sprite list that covers the rectangle from (x0, y0) to (x1, y1) in
   columns about 32 pixels wide, at depth z. Coordinates are 12.4 fixed point. */
void emit_rect_strips(long **packet, s32 x0, s32 y0, s32 x1, s32 y1, s32 z) {
    s32 column_count, column_width, i, width;
    unsigned long *p, *q;
    s32 x;
    width = x1 - x0;
    x = x0;
    column_count = width >> 9;
    column_width = width / column_count;
    p = (unsigned long *)*packet;
    *p = (unsigned long)(column_count | 0x8000) | 0x2400000000000000UL;
    p += 1;
    *packet = (long *)p;
    *p = 0x55;
    *packet = (long *)(p + 1);
    for (i = 0; i < column_count; i++) {
        q = (unsigned long *)*packet;
        *q = (unsigned long)x | ((long)y0 << 16) | ((long)z << 32);
        q += 1;
        *packet = (long *)q;
        x += column_width;
        *q = (unsigned long)x | ((long)y1 << 16) | ((long)z << 32);
        *packet = (long *)(q + 1);
    }
}
/* localdecomp:end func_003D6DF8 */

/* localdecomp:start func_003D6E98 */
/* Appends a textured sprite list that covers a screen rectangle with a texture rectangle, split
   into columns about 32 pixels wide. Coordinates are 12.4 fixed point. */
void emit_textured_rect_strips(long **packet, s32 x0, s32 y0, s32 u0, s32 v0, s32 x1, s32 y1, s32 u1, s32 v1) {
    s32 column_count, column_width, column_texel_width, i;
    unsigned long *p, *q;
    s32 x, u, next_u, next_x;
    column_width = x1 - x0;
    column_texel_width = u1 - u0;
    x = x0;
    u = u0;
    column_count = column_width >> 9;
    column_width = column_width / column_count;
    column_texel_width = column_texel_width / column_count;
    p = (unsigned long *)*packet;
    *p = (unsigned long)(column_count | 0x8000) | 0x4400000000000000UL;
    p += 1;
    *packet = (long *)p;
    *p = 0x5353;
    *packet = (long *)(p + 1);
    for (i = 0; i < column_count; i++) {
        q = (unsigned long *)*packet;
        *q = (unsigned long)u | ((long)v0 << 16);
        q += 1;
        *packet = (long *)q;
        *q = (unsigned long)x | ((long)y0 << 16);
        *packet = (long *)(q + 1);
        next_u = u + column_texel_width;
        *(q + 1) = (unsigned long)next_u | ((long)v1 << 16);
        *packet = (long *)(q + 2);
        next_x = x + column_width;
        *(q + 2) = (unsigned long)next_x | ((long)y1 << 16);
        *packet = (long *)(q + 3);
        u = next_u;
        x = next_x;
    }
}
/* localdecomp:end func_003D6E98 */
