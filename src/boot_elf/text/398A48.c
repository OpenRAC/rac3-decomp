#include "common.h"
#include "vu0.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_003A96A8(s32);
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 398040.c's earlier functions (tools/port_from_us.py) */
extern s32 D_001D5F00[];
extern s32 D_001D5EE8[];
extern s32 D_001D9F4C;
extern s32 D_001D9F48;
extern void func_13B0C8();
extern void func_003980A0();
typedef struct { u8 pad[0x10]; s32 a; u16 b; u8 pad2[0x1A]; } S_3934E8;
extern void func_00123C90(void);
extern void func_00123C20(void);
extern s32 func_11F1E0();
extern s32 func_11F1C0();
extern s32 func_001240E0();
extern void func_003981B0(void);
extern u8 D_00227580_00398288[];
extern u8 D_3F3777[];
extern u8 D_01FF8000[];
extern u8 D_01FFC000[];
extern u32 D_001DA058;
extern s32 func_0011A264(s32, s32, s32);
extern void func_0038E4C8();
extern u8 D_002FD0F0[];
extern s32 D_002FCE98[];
typedef struct { s32 a, b; } P_3936A8;
extern P_3936A8 D_002FC840[];
extern s32 D_001DA5D4;
extern void func_0038D068();

/* localdecomp:start func_00398A48 */
typedef struct { unsigned long z; s16 h8; s16 hA; s16 hC; s16 hE; } E_393878;
typedef struct { s16 h0; s16 h2; s16 h4; u8 p6[0x1A]; s32 f20; } F_393878;
typedef struct { u8 p0[4]; s16 h4; s16 h6; u8 p8[4]; s16 hC; u8 pE[2]; s32 f10; s32 f14; s32 f18; s32 f1C; s32 f20[1]; } H_393878;
extern H_393878 *D_001DA5F0;
/* Prepares a loaded sky: turns its offsets into pointers, rewrites each 16-byte texture entry
   (two words shifted down by 4, then the log2 of two sizes) with its cached TEX0 cleared, and
   relocates every layer and the layer's batches. */
void func_00398A48(H_393878 *sky) {
    H_393878 *loaded;
    s32 tex_index, layer_index;
    D_001DA5F0 = sky;
    sky->h4 = 1;
    sky->f10 += (s32)sky;
    sky->f14 += (s32)sky;
    sky->f18 += (s32)sky;
    if (sky->f1C) sky->f1C += (s32)sky;
    loaded = D_001DA5F0;
    {
        s32 *src = (s32 *)loaded->f10;
        for (tex_index = 0; tex_index < loaded->hC; tex_index++) {
            s32 a = *src++ >> 4;
            s32 b = *src++ >> 4;
            s32 c, d;
            c = 30 - plzcw_asm(*src++);
            d = 30 - plzcw_asm(*src++);
            ((E_393878 *)loaded->f10)[tex_index].hA = a;
            ((E_393878 *)loaded->f10)[tex_index].h8 = b;
            ((E_393878 *)loaded->f10)[tex_index].hC = c;
            ((E_393878 *)loaded->f10)[tex_index].hE = d;
            ((E_393878 *)loaded->f10)[tex_index].z = 0;
        }
    }
    for (layer_index = 0; layer_index < D_001DA5F0->h6; layer_index++) {
        F_393878 *layer = (F_393878 *)(D_001DA5F0->f20[layer_index] + (s32)sky);
        s32 batch;
        if (!(layer->h2 & 1)) {
            if (layer->h4) {
                layer->h2 = layer->h4;
                layer->h4 = 0;
            }
        }
        D_001DA5F0->f20[layer_index] = (s32)layer;
        for (batch = 0; batch < layer->h0; batch++) {
            ((F_393878 *)((u8 *)layer + batch * 0x20))->f20 += (s32)sky;
        }
    }
}
/* localdecomp:end func_00398A48 */

/* localdecomp:start func_00398BE8 */
typedef struct { s32 a, b, c, d; } E_00393A18;
typedef struct { u8 p0[0x1EB4]; s32 x1EB4; E_00393A18 e[1]; } S_160C40_00393A18;
typedef struct { u8 p0[0x10]; s32 x10; u8 p14[0x10]; s32 x24; } S_1A1ED0_00393A18;
typedef struct { u8 p0[8]; s16 h8; u8 pA[2]; s16 hC; } T_00393A18;
extern S_160C40_00393A18 D_160C40_00398BE8;
extern S_1A1ED0_00393A18 D_1A1ED0_00398BE8;
extern unsigned long D_1D4B70[1];
extern s32 func_003A2B50(s32);
extern s32 func_003A2AF0(s32, s32, s32);
extern s32 func_00381BC0(void);
extern void func_12C9A0(void *, s16, s16, s32, s32, s32, s16, s16);
extern void func_11F0A0(s32);
extern void func_12CCC8(void *, void *);
extern s32 func_12A9F0(s32, s32);
/* Loads an armor: reads its textures from disc into the armor buffer, sends each one's palette
   and pixels to the GS and records its TEX0 value in D_1D4B70, then reads the armor's model over
   them. A non-zero func_00381BC0 overrides the armor asked for. */
void func_00398BE8(s32 requested_armor) {
    s32 armor;
    u8 buf[0x60];
    u8 *buffer;
    s32 *texture_offset;
    S_160C40_00393A18 *disc_toc;
    S_1A1ED0_00393A18 *vram;
    s32 tex_index, tex_addr, clut_addr;
    func_003A96A8(1);
    armor = requested_armor;
    buffer = *(u8 **)0x1D4B64;
    func_003A2B50(1);
    if (func_00381BC0() > 0) armor = func_00381BC0();
    disc_toc = &D_160C40_00398BE8;
    func_003A2AF0((s32)buffer, disc_toc->e[armor].c + disc_toc->x1EB4, disc_toc->e[armor].d);
    texture_offset = (s32 *)(buffer + 4);
    vram = &D_1A1ED0_00398BE8;
    clut_addr = vram->x24;
    tex_addr = vram->x10;
    *(s32 *)0x1D4B68 = *(s32 *)buffer;
    for (tex_index = 0; tex_index < *(s32 *)0x1D4B68; tex_index++) {
        {
            s32 tex_block = tex_addr >> 8;
            u8 *image = buffer + *texture_offset;
            u8 *q20 = image + 0x20;
            s32 clut_block, width, buffer_width, width_log2, lz;
            func_12C9A0(buf, tex_block, 1, 0, 0, 0, 0x10, 0x10);
            clut_block = clut_addr >> 8;
            tex_addr += 0x400;
            func_11F0A0(0);
            texture_offset++;
            func_12CCC8(buf, q20);
            func_12A9F0(0, 0);
            width = *(s32 *)(image + 8);
            lz = plzcw_asm(width);
            width_log2 = 30 - lz;
            buffer_width = width >> 6;
            if (buffer_width <= 0) buffer_width = 1;
            func_12C9A0(buf, clut_block, buffer_width, 0x1B, 0, 0, ((T_00393A18 *)image)->h8, ((T_00393A18 *)image)->hC);
            func_11F0A0(0);
            func_12CCC8(buf, image + 0x420);
            func_12A9F0(0, 0);
            D_1D4B70[tex_index] = (unsigned long)clut_block | ((unsigned long)buffer_width << 14) | ((unsigned long)0x1B << 20)
                | ((unsigned long)width_log2 << 26) | ((unsigned long)width_log2 << 30) | ((unsigned long)1 << 34)
                | ((unsigned long)tex_block << 37) | ((unsigned long)4 << 61);
            clut_addr += *(s32 *)(image + 8) * *(s32 *)(image + 0xC) * 4;
        }
    }
    func_003A2AF0((s32)buffer, D_160C40_00398BE8.e[armor].a + D_160C40_00398BE8.x1EB4, D_160C40_00398BE8.e[armor].b);
}
/* localdecomp:end func_00398BE8 */

/* localdecomp:start func_00398E68 */
extern unsigned long D_0022CAD0[3];
extern s32 D_002DDC30[];
extern s32 D_002DA740[];
extern s32 D_001D4B64;
extern s32 D_001D4B68;
extern unsigned long D_001D4B70[1];
__asm__(".extern D_001D5F40, 4");
extern s32 D_001D5F40;
extern s32 D_002DE3B0[];
typedef struct { u8 p0[8]; u8 f8; u8 f9; u8 pa[5]; u8 fF; u8 p10[4]; s32 f14; } S_393C98;
typedef struct { s32 a; s32 b; } E_393C98;
extern E_393C98 D_00337480[];
extern void func_00399D08();
extern void func_0038CF58();
extern s32 func_00381BC0();
extern void func_0038D108();
/* Installs the loaded armor: copies its textures' TEX0 values into the preset texture table,
   relocates the model, sets up class 0's texture remap and copies the armor's D_00337480 block
   in front of the class's data at +0x14. */
void func_00398E68(s32 armor) {
    s32 tex_index, texture_count;
    S_393C98 *p;
    texture_count = D_001D4B68;
    for (tex_index = 0; tex_index < texture_count; tex_index++) {
        D_0022CAD0[tex_index * 3] = D_001D4B70[tex_index];
        D_0022CAD0[tex_index * 3 + 1] = 0xFFA0000000E0;
        D_0022CAD0[tex_index * 3 + 2] = 0x40000400004000;
    }
    func_00399D08(D_001D4B64, 0, &D_001D5F40);
    D_002DDC30[0] = 0xFFFC0000;
    func_0038CF58(D_002DE3B0, -1, 0x10);
    {
        S_393C98 *p1 = ((S_393C98 **)D_002DA740)[0];
        p1->f9 = p1->f8;
    }
    if (func_00381BC0() > 0) armor = func_00381BC0();
    p = ((S_393C98 **)D_002DA740)[0];
    func_0038D108(p->f14 - (p->fF << 4), D_00337480[armor].a, D_00337480[armor].b);
}
/* localdecomp:end func_00398E68 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00398F80);

/* localdecomp:start func_00398F98 */
typedef struct { u8 p0[0x18]; s32 f18; u8 p1c[0x1C]; unsigned long f38; } S_16C580_00393DC8;
typedef struct { u8 p0[0x1284]; s32 f1284; u8 p1[0xAD8]; struct { s32 a; s32 b; } e[1]; } S_160C40_00393DC8;
extern S_16C580_00393DC8 D_16C580;
extern S_160C40_00393DC8 D_160C40;
extern s32 D_002275F0[];
extern unsigned long D_0022CAD0[3];
__asm__(".extern D_001D5F30, 4");
extern s32 D_001D5F30;
extern void func_003A96A8(s32);
extern s32 func_003A2AF0(s32, s32, s32);
extern void func_00399E28(s32, s32, void *, s32);
/* Loads ship hull n: reads its moby class from disc, gives it the current paint's TEX0 as its
   preset texture and relocates it. The number is kept in D_16C580. */
void func_00398F98(s32 hull) {
    S_160C40_00393DC8 *disc_toc;
    s32 buffer;
    D_16C580.f18 = hull;
    func_003A96A8(1);
    disc_toc = &D_160C40;
    buffer = D_002275F0[0];
    func_003A2AF0(buffer, disc_toc->e[hull].a + disc_toc->f1284, disc_toc->e[hull].b);
    D_0022CAD0[0] = D_16C580.f38;
    D_0022CAD0[1] = 0xFFA0000000E0;
    D_0022CAD0[2] = 0x40000400004000;
    func_00399E28(buffer, 0, &D_001D5F30, -1);
}
/* localdecomp:end func_00398F98 */

/* localdecomp:start func_00399060 */
/* MATCH */
typedef struct { u8 p0[0x30]; s32 x30; u8 p34[4]; unsigned long x38; } S_16C580_00393E90;
typedef struct { u8 p0[0x1284]; s32 f1284; u8 p1[0xAF0]; struct { s32 a; s32 b; } e[1]; } S_160C40_00393E90;
typedef struct { u8 p0[0x18]; s32 x18; u8 p1c[0x10]; s32 x2C; } S_1A1ED0_00393E90;
typedef struct { u8 p0[8]; s16 h8; u8 pA[2]; s16 hC; } T_00393E90;
extern S_16C580_00393E90 D_16C580_00399060;
extern S_160C40_00393E90 D_160C40_00399060;
extern S_1A1ED0_00393E90 D_1A1ED0_00399060;
__asm__(".extern D_001DA05C, 16");
extern s32 D_001DA05C;
extern s32 D_001DA048[];
extern s32 func_003A2B50(s32);
extern s32 func_003A2AF0(s32, s32, s32);
extern void func_12C9A0(void *, s16, s16, s32, s32, s32, s16, s16);
extern void func_11F0A0(s32);
extern void func_12CCC8(void *, void *);
extern s32 func_12A9F0(s32, s32);
/* Loads ship paint job n: reads the image from disc into the spare buffer, sends its palette and
   pixels to the paint's GS slot and keeps its TEX0 value. The number is kept in D_16C580. */
void func_00399060(s32 paint_job) {
    u8 buf[0x60];
    S_16C580_00393E90 *ship = &D_16C580_00399060;
    S_160C40_00393E90 *disc_toc;
    S_1A1ED0_00393E90 *vram;
    u8 *buffer;
    u8 *pixels;
    s32 width, buffer_width, width_log2, lz;
    ship->x30 = paint_job;
    func_003A96A8(1);
    buffer = (u8 *)D_001DA048[1 - D_001DA05C];
    func_003A2B50(1);
    disc_toc = &D_160C40_00399060;
    pixels = buffer + 0x20;
    func_003A2AF0((s32)buffer, disc_toc->e[paint_job].a + disc_toc->f1284, disc_toc->e[paint_job].b);
    vram = &D_1A1ED0_00399060;
    func_12C9A0(buf, vram->x18 >> 8, 1, 0, 0, 0, 0x10, 0x10);
    func_11F0A0(0);
    func_12CCC8(buf, pixels);
    func_12A9F0(0, 0);
    width = *(s32 *)(buffer + 8);
    lz = plzcw_asm(width);
    width_log2 = 30 - lz;
    buffer_width = width >> 6;
    if (buffer_width <= 0) buffer_width = 1;
    func_12C9A0(buf, vram->x2C >> 8, buffer_width, 0x1B, 0, 0, ((T_00393E90 *)buffer)->h8, ((T_00393E90 *)buffer)->hC);
    func_11F0A0(0);
    func_12CCC8(buf, buffer + 0x420);
    func_12A9F0(0, 0);
    ship->x38 = (unsigned long)(vram->x2C >> 8) | ((unsigned long)buffer_width << 14) | ((unsigned long)0x1B << 20)
           | ((unsigned long)width_log2 << 26) | ((unsigned long)width_log2 << 30) | ((unsigned long)1 << 34)
           | ((unsigned long)(vram->x18 >> 8) << 37) | ((unsigned long)4 << 61);
}
/* localdecomp:end func_00399060 */
