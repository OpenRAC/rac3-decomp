#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003D6AE0(long **, s32, s32, s32, s32, s32, s32, s32, s32);
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void func_003D8640(void);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003D8640();



/* func_003D7D30: from the US C of func_003D27C0 (rac3-uya-decomp, commit 13cf5c5), matched here with
   this file's flags.

   PAL: retail reaches D_001D5608/D_001D5610/D_001D5614/D_001D561C through $gp and
   D_001D5624/D_001D560C/D_001D5620/D_001D55EC with lui/%lo, so the second group is declared
   to the assembler as not small data (the same trick the matched func_003D9100 of this
   file uses for its own globals). */
/* localdecomp:start func_003D78E0 */
/* Draws four copies of a texture, each with its own texture coordinates and at weight 50/128,
   into an off-screen buffer and adds them up: a four-sample blur. Same code as func_003D7C98. */
void func_003D78E0(long **packet, s32 tex_addr, s32 a2, s32 a3, s32 tex_pages, s32 tex_log_w, s32 tex_log_h, s32 dest_addr, s32 dest_width, s32 dest_height, s32 dest_pages, s32 x0, s32 y0, s32 x1, s32 y1, s32 u0_a, s32 v0_a, s32 u1_a, s32 v1_a, s32 u0_b, s32 v0_b, s32 u1_b, s32 v1_b, s32 u0_c, s32 v0_c, s32 u1_c, s32 v1_c, s32 u0_d, s32 v0_d, s32 u1_d, s32 v1_d) {
    *(*packet)++ = 0x3000000000000001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = ((long)(dest_width - 1) << 16) | ((long)(dest_height - 1) << 48);
    *(*packet)++ = 0x41;
    *(*packet)++ = (tex_addr >> 8) | ((long)tex_pages << 14) | ((long)tex_log_w << 26) | ((long)tex_log_h << 30) | 0x400000000UL;
    *(*packet)++ = 7;
    *(*packet)++ = (dest_addr >> 13) | ((long)dest_pages << 16);
    *(*packet)++ = 0x4D;
    *(*packet)++ = 0x1000000000008001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = 0x32000000A8UL;
    *(*packet)++ = 0x43;
    *(*packet)++ = 0x2400000000000001UL;
    *(*packet)++ = 1;
    *(*packet)++ = 0x80808080;
    *(*packet)++ = 0x356;
    func_003D6AE0(packet, x0, y0, u0_a, v0_a, x1, y1, u1_a, v1_a);
    *(*packet)++ = 0x1000000000008001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = 0;
    *(*packet)++ = 0x3F;
    *(*packet)++ = 0x1000000000008001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = 0x3200000068UL;
    *(*packet)++ = 0x43;
    *(*packet)++ = 0x2400000000000001UL;
    *(*packet)++ = 1;
    *(*packet)++ = 0x80808080;
    *(*packet)++ = 0x356;
    func_003D6AE0(packet, x0, y0, u0_b, v0_b, x1, y1, u1_b, v1_b);
    *(*packet)++ = 0x1000000000008001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = 0;
    *(*packet)++ = 0x3F;
    *(*packet)++ = 0x2400000000000001UL;
    *(*packet)++ = 1;
    *(*packet)++ = 0x80808080;
    *(*packet)++ = 0x356;
    func_003D6AE0(packet, x0, y0, u0_c, v0_c, x1, y1, u1_c, v1_c);
    *(*packet)++ = 0x1000000000008001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = 0;
    *(*packet)++ = 0x3F;
    *(*packet)++ = 0x2400000000000001UL;
    *(*packet)++ = 1;
    *(*packet)++ = 0x80808080;
    *(*packet)++ = 0x356;
    func_003D6AE0(packet, x0, y0, u0_d, v0_d, x1, y1, u1_d, v1_d);
    *(*packet)++ = 0x1000000000008001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = 0;
    *(*packet)++ = 0x3F;
}
/* localdecomp:end func_003D78E0 */
