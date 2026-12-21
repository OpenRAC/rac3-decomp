#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/mp_core/remnants", func_00290320);

/* localdecomp:start mp_advance_vram_cursor */
/* mp_advance_vram_cursor: Round the cursor up to an 8 KiB page and advance it by bytes. Packet
   builders use the aligned base through an integer prototype. */
void mp_advance_vram_cursor(s32 *cursor, s32 bytes) { s32 aligned = *cursor; aligned = (aligned + 0x1FFF) & -0x2000; *cursor = aligned + bytes; }
/* localdecomp:end mp_advance_vram_cursor */

/* localdecomp:start mp_emit_solid_strips */
/* mp_emit_solid_strips: Append strips covering the rectangle from x0,y0 to x1,y1 at depth z.
   Advance the packet pointer after each vertex pair. */
void mp_emit_solid_strips(long **packet, s32 x0, s32 y0, s32 x1, s32 y1, s32 z) {
    s32 strips, step, index, span;
    unsigned long *tag, *vertices;
    s32 x;
    span = x1 - x0;
    x = x0;
    strips = span >> 9;
    step = span / strips;
    tag = (unsigned long *)*packet;
    *tag = (unsigned long)(strips | 0x8000) | 0x2400000000000000UL;
    tag += 1;
    *packet = (long *)tag;
    *tag = 0x55;
    *packet = (long *)(tag + 1);
    for (index = 0; index < strips; index++) {
        vertices = (unsigned long *)*packet;
        *vertices = (unsigned long)x | ((long)y0 << 16) | ((long)z << 32);
        vertices += 1;
        *packet = (long *)vertices;
        x += step;
        *vertices = (unsigned long)x | ((long)y1 << 16) | ((long)z << 32);
        *packet = (long *)(vertices + 1);
    }
}
/* localdecomp:end mp_emit_solid_strips */

/* localdecomp:start mp_emit_textured_strips */
/* mp_emit_textured_strips: Append strips across the given XY rectangle while interpolating U
   between the two UV corners. Advance the packet pointer. */
void mp_emit_textured_strips(long **packet, s32 x0, s32 y0, s32 u0, s32 v0, s32 x1, s32 y1, s32 u1, s32 v1) {
    s32 strips, dx, du, index;
    unsigned long *tag, *vertices;
    s32 x, u, nextU, nextX;
    dx = x1 - x0;
    du = u1 - u0;
    x = x0;
    u = u0;
    /* A span of 512 fixed-point units is 32 pixels. */
    strips = dx >> 9;
    dx = dx / strips;
    du = du / strips;
    tag = (unsigned long *)*packet;
    *tag = (unsigned long)(strips | 0x8000) | 0x4400000000000000UL;
    tag += 1;
    *packet = (long *)tag;
    *tag = 0x5353;
    *packet = (long *)(tag + 1);
    for (index = 0; index < strips; index++) {
        vertices = (unsigned long *)*packet;
        *vertices = (unsigned long)u | ((long)v0 << 16);
        vertices += 1;
        *packet = (long *)vertices;
        *vertices = (unsigned long)x | ((long)y0 << 16);
        *packet = (long *)(vertices + 1);
        nextU = u + du;
        *(vertices + 1) = (unsigned long)nextU | ((long)v1 << 16);
        *packet = (long *)(vertices + 2);
        nextX = x + dx;
        *(vertices + 2) = (unsigned long)nextX | ((long)y1 << 16);
        *packet = (long *)(vertices + 3);
        u = nextU;
        x = nextX;
    }
}
/* localdecomp:end mp_emit_textured_strips */
