#include "common.h"
#include "vu0.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);


/* localdecomp:start func_003D72B0 */
#include "vu0.h"
/* Copies the w by h buffer at src_addr, scaled, into the w2 by h2 buffer at dst_addr. */
void func_003D72B0(u8 **packet, s32 src_addr, s32 w, s32 h, s32 dst_addr, s32 dst_width, s32 dst_height) {
    s32 log_w, log_h;
    s32 src_right, src_bottom, dst_right, dst_bottom;
    s32 dst_left, dst_top;
    src_right = w << 4;
    src_bottom = h << 4;
    dst_right = (dst_width << 4) + 0x98;
    dst_bottom = (dst_height << 4) + 0x98;
    dst_left = 0x98;
    dst_top = 0x98;
    w = (w > 0x3F) ? w : 0x40;
    h = (h > 0x3F) ? h : 0x40;
    dst_width = (dst_width > 0x3F) ? dst_width : 0x40;
    dst_height = (dst_height > 0x3F) ? dst_height : 0x40;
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
    func_003D7080((long **)packet, src_addr, w, h, w >> 6, log_w, log_h, dst_addr, dst_width, dst_height, dst_width >> 6, dst_left, dst_top,
                  dst_right, dst_bottom, 0, 0, src_right, src_bottom);
}
/* localdecomp:end func_003D72B0 */

/* localdecomp:start func_003D73D8 */
/* from boot_elf's func_003D7790 */
extern void func_003D6AE0(long **, s32, s32, s32, s32, s32, s32, s32, s32);

/* Blurs a w by h buffer: draws it into the buffer at temp_addr, then draws that back with the
   texture shifted by one pixel. */
void func_003D73D8(s32 packet_ptr, s32 buffer_addr, s32 w, s32 h, s32 temp_addr) {
    long **packet = (long **)packet_ptr;
    s32 log_w, log_h;
    s32 ow, oh, sw, sh, ow1, oh1;
    sw = w << 4;
    ow = sw + 0xA0;
    sh = h << 4;
    ow1 = (w + 1) << 4;
    oh = sh + 0xA0;
    oh1 = (h + 1) << 4;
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
    *(*packet)++ = 0x5000000000000001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = ((long)(w - 1) << 16) | ((long)(h - 1) << 48);
    *(*packet)++ = 0x41;
    *(*packet)++ = (buffer_addr >> 8) | ((long)(w >> 6) << 14) | ((long)log_w << 26) | ((long)log_h << 30) | 0x400000000UL;
    *(*packet)++ = 7;
    *(*packet)++ = (temp_addr >> 13) | ((long)(w >> 6) << 16);
    *(*packet)++ = 0x4D;
    *(*packet)++ = 0x60;
    *(*packet)++ = 0x15;
    *(*packet)++ = 5;
    *(*packet)++ = 9;
    *(*packet)++ = 0x2400000000000001UL;
    *(*packet)++ = 1;
    *(*packet)++ = 0x80808080;
    *(*packet)++ = 0x316;
    func_003D6AE0(packet, 0xA0, 0xA0, 0, 0, ow, oh, sw, sh);
    *(*packet)++ = 0x1000000000000001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = 0;
    *(*packet)++ = 0x3F;
    *(*packet)++ = 0x2000000000000001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = (temp_addr >> 8) | ((long)(w >> 6) << 14) | ((long)log_w << 26) | ((long)log_h << 30) | 0x400000000UL;
    *(*packet)++ = 7;
    *(*packet)++ = (buffer_addr >> 13) | ((long)(w >> 6) << 16);
    *(*packet)++ = 0x4D;
    *(*packet)++ = 0x2400000000000001UL;
    *(*packet)++ = 1;
    *(*packet)++ = 0x80808080;
    *(*packet)++ = 0x316;
    func_003D6AE0(packet, 0xA0, 0xA0, 0x10, 0x10, ow, oh, ow1, oh1);
    *(*packet)++ = 0x1000000000008001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = 0;
    *(*packet)++ = 0x3F;
}
/* localdecomp:end func_003D73D8 */

LINKER_REMNANT("asm/remnants", func_003D7848);

/* localdecomp:start func_003D7850 */
extern void func_003D73D8(s32, s32, s32, s32, s32);
 
/* Blurs a 256 by 256 buffer (func_003D73D8). */
void func_003D7850(s32 packet_ptr, s32 buffer_addr, s32 temp_addr) {
    func_003D73D8(packet_ptr, buffer_addr, 0x100, 0x100, temp_addr);
}
/* localdecomp:end func_003D7850 */

/* localdecomp:start func_003D7878 */
extern void func_003D73D8(s32, s32, s32, s32, s32);
 
/* Blurs a 128 by 128 buffer (func_003D73D8). */
void func_003D7878(s32 packet_ptr, s32 buffer_addr, s32 temp_addr) {
    func_003D73D8(packet_ptr, buffer_addr, 0x80, 0x80, temp_addr);
}
/* localdecomp:end func_003D7878 */

/* localdecomp:start func_003D78A0 */
extern void func_003D73D8(s32, s32, s32, s32, s32);
 
/* Blurs a 64 by 64 buffer (func_003D73D8). */
void func_003D78A0(s32 packet_ptr, s32 buffer_addr, s32 temp_addr) {
    func_003D73D8(packet_ptr, buffer_addr, 0x40, 0x40, temp_addr);
}
/* localdecomp:end func_003D78A0 */

LINKER_REMNANT("asm/remnants", func_003D78C8);
