#include "common.h"
#include "vu0.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003D6F78 */
extern void func_003D6E98(long **, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 D_001D5600;
extern s32 D_001D5604;
extern s32 D_001D4BD0_003D6F78;
extern s32 D_001D4BD4_003D6F78;
/* Draws the buffer at tex_address (width by height) over the whole screen, then restores state.
   The blend is source times alpha, unless additive (source times alpha plus the frame) or
   dest_alpha (blend by the frame's alpha) is set. */
void func_003D6F78(u8 **packet_ptr, s32 tex_address, s32 width, s32 height, s32 additive, s32 dest_alpha, s32 alpha) {
    long **packet = (long **)packet_ptr;
    s32 log2_width, log2_height, blend_b, blend_c, blend_d;
    s32 u_end, v_end;
    u_end = (width << 4) + 8;
    v_end = (height << 4) + 8;
    width = (width > 0x3F) ? width : 0x40;
    height = (height > 0x3F) ? height : 0x40;
    if (width & (width - 1)) {
        log2_width = 0x1F - plzcw_asm(width);
    } else {
        log2_width = 0x1E - plzcw_asm(width);
    }
    if (height & (height - 1)) {
        log2_height = 0x1F - plzcw_asm(height);
    } else {
        log2_height = 0x1E - plzcw_asm(height);
    }
    if (additive != 0) {
        blend_b = 2; blend_c = 2; blend_d = 1;
    } else if (dest_alpha != 0) {
        blend_b = 1; blend_c = 1; blend_d = 1;
    } else {
        blend_b = 2; blend_c = 2; blend_d = 2;
    }
    *(*packet)++ = 0x4000000000000001UL;
    *(*packet)++ = 0xEEEE;
    *(*packet)++ = ((long)blend_b << 2) | ((long)blend_c << 4) | ((long)blend_d << 6) | ((long)alpha << 32);
    *(*packet)++ = 0x42;
    *(*packet)++ = 5;
    *(*packet)++ = 8;
    *(*packet)++ = (tex_address >> 8) | ((long)(width >> 6) << 14) | ((long)log2_width << 26) | ((long)log2_height << 30) | 0x400000000UL;
    *(*packet)++ = 6;
    *(*packet)++ = 0x31001;
    *(*packet)++ = 0x47;
    *(*packet)++ = 0x2400000000000001UL;
    *(*packet)++ = 1;
    *(*packet)++ = 0x80808080;
    *(*packet)++ = 0x156;
    func_003D6E98(packet, D_001D4BD0_003D6F78 - 8, D_001D4BD4_003D6F78 - 8, 8, 8,
                  (D_001D5600 << 4) + D_001D4BD0_003D6F78 - 8, (D_001D5604 << 4) + D_001D4BD4_003D6F78 - 8, u_end, v_end);
    *(*packet)++ = 0x1000000000008001UL;
    *(*packet)++ = 0xE;
    *(*packet)++ = 0;
    *(*packet)++ = 0x3F;
    *(*packet)++ = 0x1400000000000001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = 0x60;
    *(*packet)++ = 0x14;
}
/* localdecomp:end func_003D6F78 */
