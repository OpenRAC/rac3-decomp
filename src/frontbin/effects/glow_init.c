#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void func_003D8640(void);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003D8640();
/* --- end of declarations from other files --- */

/* localdecomp:start func_003D7D30 */
extern s32 func_003D6A20_003D7D30(s32 *, s32);
extern void func_003D7DE8(void);
extern void func_003D8500(void);
__asm__(".extern D_001D5608, 4");
__asm__(".extern D_001D5610, 4");
__asm__(".extern D_001D5614, 4");
__asm__(".extern D_001D561C, 4");
__asm__(".extern D_001D5624, 16");
__asm__(".extern D_001D560C, 16");
__asm__(".extern D_001D5620, 16");
__asm__(".extern D_001D55EC, 16");
extern s32 D_001D5608, D_001D5610, D_001D5614, D_001D561C;
extern s32 D_001D5624, D_001D560C, D_001D5620, D_001D55EC;
extern s32 D_001A1ED4[];
/* Sets up the glow effect: assigns VRAM addresses to its buffers, builds its two DMA chains and
   sets bit 0 of D_001D55EC. */
void func_003D7D30(void) {
    s32 vram_next, r1, r2, r3;
    D_001D5608 = 0x3FA000;
    D_001D560C = 0x3FE000;
    D_001D5624 = 0x400000;
    vram_next = 0x379000;
    r1 = func_003D6A20_003D7D30(&vram_next, 0x40000);
    vram_next = 0x379000;
    D_001D5614 = r1;
    r2 = func_003D6A20_003D7D30(&vram_next, 0x40000);
    D_001D561C = r2;
    r3 = func_003D6A20_003D7D30(&vram_next, 0x40000);
    D_001D5620 = r3;
    D_001D5610 = D_001A1ED4[0];
    func_003D7DE8();
    func_003D8500();
    D_001D55EC = D_001D55EC | 1;
}
/* localdecomp:end func_003D7D30 */

extern s32 D_001D0A50[];
extern s32 D_001D5600, D_001D5604, D_001D5608_003D7DE8, D_001D5610_003D7DE8, D_001D5614_003D7DE8, D_001D561C_003D7DE8, D_001D5620, D_001D55F0;
extern u8 D_001D936C;
extern s32 D_001D9350, D_001D9354, D_001D9358, D_001D935C;
extern void func_003D6EE8(long **, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_003D78E0(long **, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
/* localdecomp:start func_003D7DE8 */
#include "vu0.h"
/* func_003D7DE8 log:
   1. boot_elf twin func_003D81A0 (src/boot_elf/text/3D80E8.c) with callees renamed through
      config/frontend_pairs.tsv, func_003D6AE0 declared: MATCH (PAL and --version us), try_in_context
      MATCH + file compiles; but it needs the twin's four `__asm__("plzcw ...")`, which the rules forbid.
   2. SN cc1's __builtin_plzcw (probe_plzcw.c, probe_plzcw2.c here): it takes and returns TImode;
      s32 -> TI adds move+por before plzcw, TI -> s32 adds por+dsll32+dsra32 after (or dsubu when kept
      64-bit); a plain s32 operand is "unsupported wide integer operation". Retail is a bare
      `plzcw $3,$3` + `subu`. No C form: BLOCKED on plzcw. */
__asm__(".extern D_001D936C, 1");
__asm__(".extern D_001D9350, 4");
__asm__(".extern D_001D9354, 4");
__asm__(".extern D_001D9358, 4");
__asm__(".extern D_001D935C, 4");
extern s32 D_001D0A50[];
extern s32 D_001D5600, D_001D5604, D_001D5608_003D7DE8, D_001D5610_003D7DE8, D_001D5614_003D7DE8, D_001D561C_003D7DE8, D_001D5620, D_001D55F0;
extern u8 D_001D936C;
extern s32 D_001D9350, D_001D9354, D_001D9358, D_001D935C;
extern void func_003D6A40(long **, s32, s32, s32, s32, s32);
extern void func_003D72B0(u8 **, s32, s32, s32, s32, s32, s32);
extern void func_003D6EE8(long **, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_003D6AE0(long **, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_003D7850(s32, s32, s32);
extern void func_003D7878(s32, s32, s32);
extern void func_003D78A0(s32, s32, s32);
extern void func_003D78E0(long **, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
/* Builds the glow's first DMA chain at D_001D0A50 (clear, copy the screen to a small buffer,
   blur at falling sizes and blend together) and stores its length in D_001D55F0. */
void func_003D7DE8(void) {
    long *chain = (long *)D_001D0A50;
    long *out;
    s32 log_w, log_h, size;
    chain[0] = 0x5000000000000001UL;
    chain[1] = 0xEEEEEEEEEEEEEEEEUL;
    chain[2] = 0;
    chain[3] = 0x3F;
    chain[4] = 0xA0000000A0UL;
    chain[5] = 0x19;
    chain[6] = 0x100000000UL;
    chain[7] = 0x4F;
    chain[8] = 0x60;
    chain[9] = 0x15;
    chain[10] = 5;
    chain[11] = 9;
    chain[12] = 0x3000000000000001UL;
    chain[13] = 0xEEEEEEEEEEEEEEEEUL;
    chain[14] = (D_001D5614_003D7DE8 >> 13) | 0x40000;
    chain[15] = 0x4D;
    chain[16] = 0xFF000000FF0000UL;
    chain[17] = 0x41;
    chain[18] = 0x3040C;
    chain[19] = 0x48;
    chain[20] = 0x2400000000000001UL;
    chain[21] = 1;
    chain[22] = 0;
    chain[23] = 0x306;
    out = chain + 24;
    func_003D6A40(&out, 0xA0, 0xA0, 0x10A0, 0x10A0, 0);
    *out++ = 0x5000000000000001UL;
    *out++ = 0xEEEEEEEEEEEEEEEEUL;
    size = D_001D5600;
    if (size & (size - 1)) {
        log_w = 0x1F - plzcw_asm(size);
    } else {
        log_w = 0x1E - plzcw_asm(size);
    }
    size = D_001D5604;
    if (size & (size - 1)) {
        log_h = 0x1F - plzcw_asm(size);
    } else {
        log_h = 0x1E - plzcw_asm(size);
    }
    *out++ = ((long)D_001D5610_003D7DE8 >> 8) | (((long)D_001D5600 >> 6) << 14) | ((long)log_w << 26) | ((long)log_h << 30) | 0x400000000UL;
    *out++ = 7;
    *out++ = (D_001D5614_003D7DE8 >> 13) | 0x40000;
    *out++ = 0x4D;
    *out++ = 0xFF000000FF0000UL;
    *out++ = 0x41;
    *out++ = 0x3040D;
    *out++ = 0x48;
    *out++ = 0x8000000088UL;
    *out++ = 0x43;
    *out++ = 0x2400000000000001UL;
    *out++ = 1;
    *out++ = D_001D9350 | ((long)D_001D9354 << 8) | ((long)D_001D9358 << 16) | ((long)D_001D935C << 24);
    *out++ = 0x316;
    func_003D6AE0(&out, 0x98, 0x98, 0, 0, 0x1098, 0x1098, D_001D5600 << 4, D_001D5604 << 4);
    *out++ = 0x1000000000008001UL;
    *out++ = 0xEEEEEEEEEEEEEEEEUL;
    *out++ = 0;
    *out++ = 0x3F;
    *out++ = 0x1000000000000001UL;
    *out++ = 0xEEEEEEEEEEEEEEEEUL;
    *out++ = 0x30802;
    *out++ = 0x48;
    if (D_001D936C == 1) {
        func_003D7850((s32)&out, D_001D5614_003D7DE8, D_001D5620);
        func_003D7850((s32)&out, D_001D5614_003D7DE8, D_001D5620);
    }
    func_003D72B0((u8 **)&out, D_001D5614_003D7DE8, 0x100, 0x100, D_001D5620, 0x80, 0x80);
    func_003D7878((s32)&out, D_001D5620, D_001D561C_003D7DE8);
    if (D_001D936C == 1) {
        func_003D7878((s32)&out, D_001D5620, D_001D561C_003D7DE8);
    }
    func_003D72B0((u8 **)&out, D_001D561C_003D7DE8, 0x80, 0x80, D_001D5620, 0x40, 0x40);
    func_003D78A0((s32)&out, D_001D5620, D_001D561C_003D7DE8);
    func_003D78A0((s32)&out, D_001D5620, D_001D561C_003D7DE8);
    func_003D78A0((s32)&out, D_001D5620, D_001D561C_003D7DE8);
    func_003D6EE8(&out, D_001D561C_003D7DE8, 0x40, 0x40, 1, 0xA0, 0xA0, 0x4A0, 0x4A0, 0, 0, 0, 0);
    func_003D6EE8(&out, D_001D5608_003D7DE8, 0x40, 0x40, 1, 0xA0, 0xA0, 0x4A0, 0x4A0, 0, 0, 0, 0);
    func_003D78E0(&out, D_001D5620, 0x40, 0x40, 1, 6, 6, D_001D561C_003D7DE8, 0x40, 0x40, 1, 0xA0, 0xA0, 0x4A0, 0x4A0, 0, 0,
                  0x400, 0x400, 0x10, 0, 0x410, 0x400, 0, 0x10, 0x400, 0x410, 0x10, 0x10, 0x410, 0x410);
    func_003D78E0(&out, D_001D561C_003D7DE8, 0x40, 0x40, 1, 6, 6, D_001D5608_003D7DE8, 0x40, 0x40, 1, 0xA0, 0xA0, 0x4A0, 0x4A0, 0, 0,
                  0x400, 0x400, 0x10, 0, 0x410, 0x400, 0, 0x10, 0x400, 0x410, 0x10, 0x10, 0x410, 0x410);
    D_001D55F0 = (u8 *)out - (u8 *)chain;
}
/* localdecomp:end func_003D7DE8 */

extern s32 D_001D5608_003D8500, D_001D5620, D_001D561C_003D8500, D_001D9360, D_001D55F4;
extern u8 D_001D2A50[];
extern void func_003D6BC0(u8 **, s32, s32, s32, s32, s32, s32);
/* localdecomp:start func_003D8500 */
__asm__(".extern D_001D9360, 4");
extern s32 D_001D5608_003D8500, D_001D5620, D_001D561C_003D8500, D_001D9360, D_001D55F4;
extern u8 D_001D2A50[];
extern void func_003D72B0(u8 **, s32, s32, s32, s32, s32, s32);
extern void func_003D7850();
extern void func_003D6BC0(u8 **, s32, s32, s32, s32, s32, s32);
/* Builds the glow's second DMA chain at D_001D2A50, which scales and blurs the result and draws
   it over the screen additively, and stores its length in D_001D55F4. */
void func_003D8500(void) {
    u8 *out = D_001D2A50;
    func_003D72B0(&out, D_001D5608_003D8500, 0x40, 0x40, D_001D5620, 0x80, 0x80);
    func_003D72B0(&out, D_001D5620, 0x80, 0x80, D_001D561C_003D8500, 0x100, 0x100);
    func_003D7850(&out, D_001D561C_003D8500, D_001D5620);
    func_003D6BC0(&out, D_001D561C_003D8500, 0x100, 0x100, 1, 0, D_001D9360);
    D_001D55F4 = out - D_001D2A50;
}
/* localdecomp:end func_003D8500 */

extern s32 D_001D55F0;
extern u32 *D_001DA050;
extern s32 D_001D934C;
extern s32 D_001D0A50[];
/* localdecomp:start func_003D85C0 */
extern s32 D_001D55F0_003D85C0;
extern u32 *D_001DA050_003D85C0;
__asm__(".extern D_001D934C_003D85C0, 4");
extern s32 D_001D934C_003D85C0;
extern s32 D_001D0A50_003D85C0[];
/* Appends a reference to the glow's blur chain to the frame's DMA chain and sets D_001D934C to
   0x6000. */
void func_003D85C0(void) {
    D_001D934C_003D85C0 = 0x6000;
    D_001DA050_003D85C0[0] = (D_001D55F0_003D85C0 >> 4) | 0x30000000;
    D_001DA050_003D85C0[1] = (u32)D_001D0A50_003D85C0;
    D_001DA050_003D85C0[2] = 0;
    D_001DA050_003D85C0[3] = (D_001D55F0_003D85C0 >> 4) | 0x50000000;
    D_001DA050_003D85C0 += 4;
}
/* localdecomp:end func_003D85C0 */

/* localdecomp:start func_003D8640 */
__asm__(".extern D_001D934C, 4");
extern u32 *D_001DA050;
extern s32 D_001D55F4;
extern u8 D_001D2A50[];
extern s32 D_001D934C;
/* Appends a reference to the glow's composite chain to the frame's DMA chain and clears
   D_001D934C. */
void func_003D8640(void) {
    D_001DA050[0] = (D_001D55F4 >> 4) | 0x30000000;
    D_001DA050[1] = (u32)D_001D2A50;
    D_001DA050[2] = 0;
    D_001DA050[3] = (D_001D55F4 >> 4) | 0x50000000;
    D_001D934C = 0;
    D_001DA050 += 4;
}
/* localdecomp:end func_003D8640 */

extern s32 D_001A1ED0[];
/* localdecomp:start func_003D86B8 */
extern s32 D_001A1ED0_003D86B8[];
/* Appends a blended width by height rectangle drawn with the buffer at D_001A1ED0[2] as a 24-bit
   target, leaving its alpha unchanged. */
void func_003D86B8(unsigned long **packet, s32 width, s32 height, s32 buffer_pages, s32 x0, s32 y0, s32 x1, s32 y1) {
    *(*packet)++ = 0x7000000000000001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = 0;
    *(*packet)++ = 0x3F;
    *(*packet)++ = 0;
    *(*packet)++ = 0x19;
    *(*packet)++ = ((long)(width - 1) << 16) | ((long)(height - 1) << 48);
    *(*packet)++ = 0x41;
    *(*packet)++ = ((long)D_001A1ED0_003D86B8[2] >> 13) | ((long)buffer_pages << 16) | 0xFF00000001000000UL;
    *(*packet)++ = 0x4D;
    *(*packet)++ = 0x30802;
    *(*packet)++ = 0x48;
    *(*packet)++ = (D_001A1ED0_003D86B8[2] >> 13) | 0x31000000 | 0x100000000UL;
    *(*packet)++ = 0x4F;
    *(*packet)++ = 0x80000000A4UL;
    *(*packet)++ = 0x43;
    *(*packet)++ = 0x4400000000000001UL;
    *(*packet)++ = 0x5510;
    *(*packet)++ = 0x346;
    *(*packet)++ = 0xFFFFFFFFUL;
    *(*packet)++ = (long)x0 | ((long)y0 << 16);
    *(*packet)++ = (long)x1 | ((long)y1 << 16);
    *(*packet)++ = 0x3000000000000001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = 0;
    *(*packet)++ = 0x3F;
    *(*packet)++ = (D_001A1ED0_003D86B8[2] >> 13) | 0x31000000;
    *(*packet)++ = 0x4F;
    *(*packet)++ = 0;
    *(*packet)++ = 0x3F;
}
/* localdecomp:end func_003D86B8 */

extern s32 D_001A1ED0[];
/* localdecomp:start func_003D8998 */
extern s32 D_001A1ED0_003D8998[];
/* Appends a channel shuffle in 32 narrow columns: reads the buffer at D_001A1ED0[2] (probably
   depth) as a palette texture and writes it into masked channels of the buffer at D_001A1ED0[1].
   half_strength halves the vertex color. */
void func_003D8998(unsigned long **packet, s32 half_strength) {
    s32 i;
    s32 column, tex_column;
    long step_x, step_u; /* steps kept in registers, not folded into the adds */
    *(*packet)++ = 0x8000000000000001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = (D_001A1ED0_003D8998[1] >> 13) | 0x2080000 | 0x3FFF00000000UL;
    *(*packet)++ = 0x4D;
    *(*packet)++ = (D_001A1ED0_003D8998[2] >> 13) | 0x31000000 | 0x100000000UL;
    *(*packet)++ = 0x4F;
    *(*packet)++ = 0x30000;
    *(*packet)++ = 0x48;
    *(*packet)++ = 0;
    *(*packet)++ = 0x19;
    *(*packet)++ = 0x33F000001FF0000UL;
    *(*packet)++ = 0x41;
    *(*packet)++ = 0;
    *(*packet)++ = 0x3F;
    *(*packet)++ = 0;
    *(*packet)++ = 0x15;
    if (half_strength) {
        *(*packet)++ = (D_001A1ED0_003D8998[2] >> 8) | 0x2B220000 | 0x680000000UL;
        *(*packet)++ = 7;
    } else {
        *(*packet)++ = 7;
        *(*packet)++ = (D_001A1ED0_003D8998[2] >> 8) | 0x2B220000 | 0xE80000000UL;
    }
    *(*packet)++ = 0x2400000000000001UL;
    *(*packet)++ = 1;
    if (half_strength) {
        *(*packet)++ = 0x3F80000040808080UL;
    } else {
        *(*packet)++ = 0x3F80000080808080UL;
    }
    *(*packet)++ = 0x316;
    *(*packet)++ = 0x4400000000008020UL;
    *(*packet)++ = 0x5353;
    column = 8;
    tex_column = 8;
    step_x = 0x10;
    step_u = 0x10;
    for (i = 0; i < 32; i++) {
        *(*packet)++ = ((column << 4) - 0x78) | 0x80000;
        *(*packet)++ = tex_column << 4;
        *(*packet)++ = ((column << 4) + 8) | 0x34080000;
        *(*packet)++ = ((tex_column << 4) + 0x80) | 0x34000000;
        column += step_x;
        tex_column += step_u;
    }
}
/* localdecomp:end func_003D8998 */
