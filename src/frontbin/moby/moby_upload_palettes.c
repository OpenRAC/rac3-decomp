#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_003C33C8 */
typedef struct { u8 pB_[0xB]; u8 bB; u8 pC[0x14]; s32 f20; } T_3BDEA8;
typedef struct { u8 p0[0x24]; T_3BDEA8 *f24; } O_3BDEA8;
extern u8 *D_001DA530;
extern u8 D_002FC1A0[];
extern u8 D_00380120[];
extern u8 D_001D7830[];
extern void func_0038CD28();
extern void (*D_001D9A40[2])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern int D_001DA050;
typedef struct { u8 pB_[0xB]; u8 bB; u8 pC[0x14]; s32 f20; } T_3BDEA8_3C33C8;
typedef struct { u8 p0[0x24]; T_3BDEA8_3C33C8 *f24; } O_3BDEA8_3C33C8;
extern u8 *D_001DA530;
extern u8 D_002FC1A0[];
extern u8 D_00380120[];
extern u8 D_001D7830[];
extern void func_0038CD28();
extern void func_0038CD28(u32 *, s32, s32);

/* For each 8-byte entry queued between D_002FC1A0 and D_001DA530 (a DMA packet to patch, and a
   moby with a palette number in its low 4 bits), builds uploads of that alternate palette for
   each of the moby class's textures and splices them into the DMA chain at the packet. Probably
   the color variants of mobys. */
void func_003C33C8(void) {
    u32 *skip_tag;
    u8 *entry;
    if (D_001DA530 == D_002FC1A0) return;
    skip_tag = (u32 *)D_001DA050;
    D_001DA050 = (int)(skip_tag + 4);
    for (entry = D_002FC1A0; entry < D_001DA530; entry += 8) {
        u32 *tag = *(u32 **)entry;
        u32 b = *(u32 *)(entry + 4);
        O_3BDEA8_3C33C8 *moby;
        T_3BDEA8_3C33C8 *moby_class;
        s32 palettes_per_texture, texture_count, palette;
        s32 palette_data;
        s32 i;
        tag[0] = 0x20000000;
        palette = b & 0xF;
        moby = (O_3BDEA8_3C33C8 *)(b & ~0xF);
        tag[1] = D_001DA050;
        tag[3] = 0x11000000;
        moby_class = moby->f24;
        texture_count = moby_class->bB >> 4;
        palettes_per_texture = moby_class->bB & 0xF;
        palette_data = moby_class->f20 - ((palettes_per_texture * texture_count) << 10) - 0x10;
        for (i = 0; i < texture_count; i++) {
            s16 h = ((s16 *)palette_data)[i];
            func_0038CD28(D_001DA050, D_00380120, 0x70);
            ((s16 *)D_001DA050)[0x12] = h;
            ((u32 *)D_001DA050)[0x19] = palette_data + (palette << 10) + 0x10 + ((i * palettes_per_texture) << 10);
            D_001DA050 = D_001DA050 + 0x70;
        }
        ((u32 *)D_001DA050)[0] = 0x30000003;
        ((u32 *)D_001DA050)[1] = (u32)D_001D7830;
        ((u32 *)D_001DA050)[2] = 0;
        ((u32 *)D_001DA050)[3] = 0x50000003;
        D_001DA050 = D_001DA050 + 0x10;
        ((u32 *)D_001DA050)[0] = 0x20000000;
        ((u32 *)D_001DA050)[1] = (u32)(tag + 4);
        ((u32 *)D_001DA050)[2] = 0;
        ((u32 *)D_001DA050)[3] = 0;
        D_001DA050 = D_001DA050 + 0x10;
    }
    skip_tag[0] = 0x20000000;
    skip_tag[1] = D_001DA050;
    skip_tag[2] = 0;
    skip_tag[3] = 0;
}
/* localdecomp:end func_003C33C8 */

/* func_003C35F0: from the US C of func_003BE0D0 (rac3-uya-decomp, commit 13cf5c5), matched here with
   this file's flags. */

/* Retail reaches the word at 0x001D9D30 through lui/lw in the destination register, not $gp: the
   assembler's expansion, through an alias declared sized with an `.extern X, 16` hint (docs/wiki/Matching-Patterns.md: gcc leaves the access to the assembler as one macro, which the hint makes it expand with lui, as SN's single-pass Ps2EeAs did). */


/* localdecomp:start func_003C35F0 */
extern s32 D_001D9D30_003C35F0;
__asm__(".extern D_001D9D30_003C35F0, 16");
extern u8 D_00380250[];
extern s32 D_001D9D38;
extern void func_11F0A0(s32);
extern void func_0038CD28(u32 *, s32, s32);
extern void func_003CB300();
/* Flushes the cache, copies 0x800 bytes from D_00380250 to the scratchpad at 0x70003800, then
   runs the moby animation processor on D_001D9D30 and D_001D9D38. */
void func_003C35F0(void) {
    func_11F0A0(0);
    func_0038CD28((u32 *)0x70003800, (s32)D_00380250, 0x800);
    func_003CB300(D_001D9D30_003C35F0, D_001D9D38);
}
/* localdecomp:end func_003C35F0 */
