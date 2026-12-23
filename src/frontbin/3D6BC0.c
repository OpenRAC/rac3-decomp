#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);


extern s32 D_001D5600;
extern s32 D_001D5604;
extern s32 D_001D4BD0_003D6BC0;
extern s32 D_001D4BD4_003D6BC0;
/* localdecomp:start func_003D6BC0 */
#include "vu0.h"
extern void func_003D6AE0(long **, s32, s32, s32, s32, s32, s32, s32, s32);
/* Appends a pass that draws the w by h texture at tex_addr over the whole screen. Blending adds
   it (additive), else mixes by destination alpha (use_dest_alpha), else replaces, scaled by
   alpha_fix. */
void func_003D6BC0(u8 **packet, s32 tex_addr, s32 w, s32 h, s32 additive, s32 use_dest_alpha, s32 alpha_fix) {
    long **pp = (long **)packet;
    s32 log_w, log_h, blend_b, blend_c, blend_d;
    s32 tex_right, tex_bottom;
    tex_right = (w << 4) + 8;
    tex_bottom = (h << 4) + 8;
    w = (w > 0x3F) ? w : 0x40;
    h = (h > 0x3F) ? h : 0x40;
    if (w & (w - 1)) {
        log_w = 0x1F - plzcw_asm(w);
    } else {
        log_w = 0x1E - plzcw_asm(w);
    }
    if (h & (h - 1)) {
        log_h = 0x1F - plzcw_asm(h);
    } else {
        log_h = 0x1E - plzcw_asm(h);
    }
    if (additive != 0) {
        blend_b = 2; blend_c = 2; blend_d = 1;
    } else if (use_dest_alpha != 0) {
        blend_b = 1; blend_c = 1; blend_d = 1;
    } else {
        blend_b = 2; blend_c = 2; blend_d = 2;
    }
    *(*pp)++ = 0x4000000000000001UL;
    *(*pp)++ = 0xEEEE;
    *(*pp)++ = ((long)blend_b << 2) | ((long)blend_c << 4) | ((long)blend_d << 6) | ((long)alpha_fix << 32);
    *(*pp)++ = 0x42;
    *(*pp)++ = 5;
    *(*pp)++ = 8;
    *(*pp)++ = (tex_addr >> 8) | ((long)(w >> 6) << 14) | ((long)log_w << 26) | ((long)log_h << 30) | 0x400000000UL;
    *(*pp)++ = 6;
    *(*pp)++ = 0x31001;
    *(*pp)++ = 0x47;
    *(*pp)++ = 0x2400000000000001UL;
    *(*pp)++ = 1;
    *(*pp)++ = 0x80808080;
    *(*pp)++ = 0x156;
    func_003D6AE0(pp, D_001D4BD0_003D6BC0 - 8, D_001D4BD4_003D6BC0 - 8, 8, 8,
                  (D_001D5600 << 4) + D_001D4BD0_003D6BC0 - 8, (D_001D5604 << 4) + D_001D4BD4_003D6BC0 - 8, tex_right, tex_bottom);
    *(*pp)++ = 0x1000000000008001UL;
    *(*pp)++ = 0xE;
    *(*pp)++ = 0;
    *(*pp)++ = 0x3F;
    *(*pp)++ = 0x1400000000000001UL;
    *(*pp)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*pp)++ = 0x60;
    *(*pp)++ = 0x14;
}
/* localdecomp:end func_003D6BC0 */
