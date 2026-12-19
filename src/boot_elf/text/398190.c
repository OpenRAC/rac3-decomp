#include "common.h"
#include "enums/image_header.h"
#include "vu0.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_003983C8(void);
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

LINKER_REMNANT("asm/boot_elf/remnants", func_00398190);

LINKER_REMNANT("asm/boot_elf/remnants", func_003981AC);

/* localdecomp:start func_003981B0 */
extern void func_00123C90(void);
extern void func_00123C20(void);

void func_003981B0(void) {
    func_00123C90();
    func_00123C20();
}
/* localdecomp:end func_003981B0 */

/* localdecomp:start func_003981D8 */
extern s32 func_11F1E0();
extern s32 func_11F1C0();
extern s32 func_001240E0();
extern void func_003981B0(void);
s32 func_003981D8(s32 a, s32 b, s32 c, s32 d, s32 e) {
    s32 s[4];
    s32 h;
    s32 r;
    r = -1;
    s[0] = a;
    s[1] = c;
    s[2] = b;
    s[3] = 0;
    h = func_11F1E0(s, 1);
    if (h != 0) {
        do {} while (func_11F1C0(h) >= 0);
        r = func_001240E0(c, d, e);
    }
    func_003981B0();
    return r;
}
/* localdecomp:end func_003981D8 */

extern u8 D_00227580_00398288[];
extern u8 D_3F3777[];
extern u8 D_01FF8000[];
extern u8 D_01FFC000[];
extern u32 D_001DA058;
extern s32 func_0011A264(s32, s32, s32);
/* localdecomp:start func_00398288 */
/* func_00398288: from the US C of func_00393580 (rac3-uya-decomp, commit 13cf5c5), matched here with
   this file's flags. */


extern u8 D_00227580_00398288_00398288[];
extern u8 D_003F3777[];
extern u8 D_01FF8000_00398288[];
extern u8 D_01FFC000_00398288[];
/* Retail reaches D_001DA058_00398288 with lui/lw in one register (the low half folded into the load
   offset), not through $gp: the assembler's expansion of a load from a global it does not know
   to be small (SN's single-pass Ps2EeAs had not seen its size yet). It is declared sized (gcc
   leaves the load to the assembler as one macro) with an `.extern X, 16` hint before its first use (docs/wiki/Matching-Patterns.md). */
extern u32 D_001DA058_00398288;
__asm__(".extern D_001DA058_00398288, 16");
extern s32 func_0011A264_00398288(s32, s32, s32);
void func_00398288(void) {
    u32 *s = (u32 *)D_00227580_00398288_00398288;
    u32 c;
    func_0011A264_00398288((s32)s, 0, 0xA0);
    c = (u32)D_01FFC000_00398288;
    s[0] = 0;
    s[1] = 0x100000;
    s[2] = (u32)D_003F3777 & 0xFFFFF000;
    s[3] = s[2];
    s[4] = s[3] + D_001DA058_00398288;
    s[5] = s[4] + D_001DA058_00398288;
    s[6] = s[5] + 0x100000;
    s[0x22] = (u32)D_01FF8000_00398288;
    s[0x21] = s[0x22] - 0x40000;
    s[0x20] = s[0x21] - 0x64000;
    s[0x1F] = s[0x20];
    s[0x1E] = s[0x1F] - 0x2C000;
    s[0x1D] = s[0x1E] - 0x8000;
    s[0x1C] = s[0x1D] - 0x14000;
    s[0x1A] = s[6];
    s[0x23] = c;
    s[0x1B] = s[0x1C];
    s[0x24] = 0x7000000;
    s[0x25] = 0x7100000;
    s[0x26] = 0x7180000;
    s[0x27] = 0x7200000;
}
/* localdecomp:end func_00398288 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003983A8);

/* localdecomp:start func_003983C8 */
typedef struct { s32 state; u8 pad4[0xA9]; u8 mode; u8 padAE[9]; u8 language; } State_003983C8;
typedef struct { u8 pad0[0x64C]; s32 base; u8 pad650[8]; s32 offset; s32 sectors; } Disc_003983C8;
typedef struct { u8 pad[0x78]; s32 heap; } Heap_003983C8;
typedef struct { u8 pad[0x24]; s32 a, b, c, d, e, f, g, h; } Sizes_003983C8;
typedef struct { u8 pad[0x18]; s32 a; u8 pad1C[0x14]; s32 b; } Cache_003983C8;
typedef struct { u8 pad[0x40]; s32 off; s32 size; } ImgHdr_003983C8;
extern State_003983C8 D_00143950;
extern Disc_003983C8 D_00160C40;
extern Heap_003983C8 D_00227580;
extern Sizes_003983C8 D_001A1ED0;
extern Cache_003983C8 D_0016C580;
extern u8 D_0010F1A0[];
extern u8 D_01FEBEF8[];
extern u8 D_01FF8000[];
extern s32 D_001D4B64, D_001D4B60, D_001D4B90, D_001D4BA0;
extern u8 D_002276C0[];
extern u8 D_00227400[];
extern u8 D_001D551D;
extern s32 D_001D5520;
extern u8 D_001D5F08[];
__asm__(".extern D_001D551D, 16");
__asm__(".extern D_001D5520, 16");
__asm__(".extern D_001D4B64, 16");
__asm__(".extern D_001D4B60, 16");
__asm__(".extern D_001D4B90, 16");
__asm__(".extern D_001D4BA0, 16");
extern void func_0012A950(void);
extern s32 func_0012D678(s32);
extern void func_00391708(void);
extern void func_003A0658(void);
extern void func_00387EF8(s32);
extern void func_0013D208();
extern void func_0012D4D8(void *);
extern void func_003A9408(void);
extern void func_00398288(void);
extern void func_003A94C0(void);
extern void func_003A9DF8(void);
extern void func_00388348(void);
extern void func_0012B300(s32);
extern void func_0012B800(s32);
extern s32 func_00124308(void *);
extern s32 func_001242B8(void);
extern void func_00121FE8(s32);
extern void func_00124920(void);
extern void func_00123B10(void);
extern void func_00124970(void);
extern s32 func_00123EA0(void);
extern void func_003983A8(void);
extern s32 func_001233F8(void);
extern s32 func_0013D290(s32, s32, void *);
extern void func_0011F0A0(s32);
extern void func_003A9348(u32);
extern void func_0013D2E0(void *);
extern void func_003A0B60(u8 *, u32);
extern s32 func_00123B98(s32, s32, s32);
extern s32 func_003981D8(s32, s32, s32, s32, s32);
extern void func_003A8900(void);
extern void func_003A2FC0(void);
extern void func_0039EA68(void);
extern void func_00387648(void);
extern void func_003877A0();
extern void func_003A44D0(void);
extern void func_003981B0(void);
extern void func_003A16D0(void);
extern void func_0039AAC0(void);
extern s32 func_0013A880(void);
extern s32 func_0013A8E8(void);
extern void func_0038CF58(void *, s32, s32);
extern void func_0012C9A0(void *, s16, s16, s32, s32, s32, s16, s16);
extern void func_0012CCC8(void *, void *);
extern s32 func_0012A9F0(s32, s32);
extern void func_003826A8(void);
extern s32 func_00398850(s32);
extern void func_00392E18(void *);
void func_003983C8(void)
{
    extern void func_0039C458(void *);
    u32 work[512];
    u32 sentinel;
    ImgHdr_003983C8 *image;
    u8 *heap;
    s32 result;
    s32 savedHeap;
    func_0012A950();
    func_0012D678(1);
    if (!D_001D551D) { D_001D5520 = 0; D_00143950.mode = 0; }
    func_00391708();
    func_003A0658();
    func_00387EF8(1);
    func_0012D4D8(func_0013D208);
    func_003A9408(); func_00398288(); func_003A9408();
    func_003A94C0(); func_003A9DF8(); func_00388348();
    func_0012B300(0); func_0012B800(0);
    while (!func_00124308(D_001D5F08)) {}
    while (!func_001242B8()) {}
    func_00121FE8(0); func_00124920(); func_00123B10(); func_00124970();
    func_00123EA0(); func_0012B300(0); func_0012B800(0); func_003983A8(); func_001233F8();
    func_0013D290(1000, 1, &work);
    func_0011F0A0(0);
    D_00143950.state = 1;
    func_0039C458(&work);
    func_003A9348((u32)D_0010F1A0);
    func_0013D2E0(D_01FEBEF8);
    heap = D_01FF8000 - (D_00160C40.sectors << 11);
    func_0013D290(D_00160C40.offset + D_00160C40.base, D_00160C40.sectors, heap);
    func_0011F0A0(0);
    image = (ImgHdr_003983C8 *)IMAGE_HEADER_ADDRESS;
    func_003A0B60(heap, (u32)image);
    result = func_00123B98(0, 0x78000, 0);
    sentinel = 0x8012FC00;
    func_003981D8(image->off + (s32)image, image->size, result, 0x51, (s32)&sentinel - 1);
    func_003A8900(); func_0012B800(0); func_003A2FC0();
    savedHeap = D_00227580.heap;
    D_001A1ED0.a = 0;
    D_001A1ED0.b = 0x60000; D_001A1ED0.c = 0x70000; D_001A1ED0.d = 0xB0000;
    D_001A1ED0.e = 0xF0000; D_001A1ED0.f = 0x160000; D_001A1ED0.g = 0x1D0000; D_001A1ED0.h = 0x1E0000;
    D_001D4B64 = savedHeap;
    D_001D4B60 = -1; D_001D4B90 = -1; D_001D4BA0 = -1;
    D_0016C580.b = -1; D_0016C580.a = -1;
    func_0012B800(0); func_0039EA68(); func_00387648(); func_003877A0(); func_003A94C0();
    func_003981B0(); func_0012B800(0); func_003A44D0(); func_003981B0();
    func_003A16D0(); func_003981B0(); func_0039AAC0();
    if (!D_001D551D) {
        switch (func_0013A880()) {
        case 2: D_00143950.language = 2; break;
        case 3: D_00143950.language = 4; break;
        case 4: D_00143950.language = 3; break;
        case 5: D_00143950.language = 5; break;
        case 1: default: D_00143950.language = 0; break;
        }
    }
    if (!D_001D551D) {
        switch (func_0013A8E8()) {
        case 1: D_00143950.mode = 1; break;
        case 0: case 2: D_00143950.mode = 0; break;
        }
    }
    func_0038CF58(D_002276C0, 0x80808080, 0x100);
    func_0012C9A0(&work, 0x3FFB, 1, 0, 0, 0, 8, 8);
    func_0011F0A0(0);
    func_0012CCC8(&work, D_002276C0);
    func_0012A9F0(0, 0); func_003826A8(); func_00398850(0);
    *(volatile u32 *)0x10000810 = 0x82;
    *(volatile u32 *)0x10000800 = 0;
    func_00392E18(D_00227400);
    func_003981B0();
}
/* localdecomp:end func_003983C8 */

typedef struct { s32 f0; u8 p4[0xA9]; u8 fAD; u8 pAE[9]; u8 fB7; } S_143950_3982E0;
typedef struct { u8 p0[0x64C]; s32 f64C; u8 p650[8]; s32 f658; s32 f65C; } S_160C40_3982E0;
typedef struct { u8 p0[0x78]; s32 f78; } S_227600_3982E0;
typedef struct { u8 p0[0x24]; s32 f24; s32 f28; s32 f2C; s32 f30; s32 f34; s32 f38; s32 f3C; s32 f40; } S_1A1ED0_3982E0;
typedef struct { u8 p0[0x18]; s32 f18; u8 p1C[0x14]; s32 f30; } S_16C580_3982E0;
extern S_143950_3982E0 D_00143950_003982E0;
extern S_160C40_3982E0 D_160C40_003982E0;
extern S_227600_3982E0 D_227580_003982E0;
extern S_1A1ED0_3982E0 D_1A1ED0_003982E0;
extern S_16C580_3982E0 D_16C580_003982E0;
extern u8 D_001D551D;
extern s32 D_001D5520;
extern u8 D_001D5F08[];
extern u8 D_1FF8000[];
extern u8 D_2276C0[];
extern u8 D_227400[];
extern s32 D_1D4B64;
extern s32 D_1D4B60;
extern s32 D_1D4B90;
extern s32 D_1D4BA0;
extern void func_0012A950(void);
extern s32 func_0012D678(s32);
extern void func_00391708(void);
extern void func_003A0658(void);
extern void func_00387EF8(s32);
extern void func_0013D208();
extern void func_0012D4D8(void *);
extern void func_003A9408(void);
extern void func_00398288(void);
extern void func_003A94C0(void);
extern void func_003A9DF8(void);
extern void func_00388348(void);
extern void func_0012B300(s32);
extern void func_0012B800(s32);
extern s32 func_00124308(void *);
extern s32 func_001242B8(void);
extern void func_00121FE8(s32);
extern void func_00124920(void);
extern void func_00123B10(void);
extern void func_00124970(void);
extern s32 func_00123EA0(void);
extern void func_003983A8(void);
extern s32 func_001233F8(void);
extern s32 func_0013D290(s32, s32, void *);
extern void func_11F0A0(s32);
extern void func_0039C458_003982E0(void *);
extern void func_003A9348(u32);
extern void func_0013D2E0_003982E0(void *);
extern void func_003A0B60(u8 *, u32);
extern s32 func_00123B98(s32, s32, s32);
extern void func_003A8900(void);
extern void func_003A2FC0(void);
extern void func_0039EA68(void);
extern void func_00387648(void);
extern void func_003877A0();
extern void func_003A44D0(void);
extern void func_003A16D0(void);
extern void func_0039AAC0(void);
extern s32 func_0013A880(void);
extern s32 func_0013A8E8(void);
extern void func_0038CF58(void *, s32, s32);
extern void func_12C9A0(void *, s16, s16, s32, s32, s32, s16, s16);
extern void func_12CCC8(void *, void *);
extern s32 func_12A9F0(s32, s32);
extern void func_003826A8(void);
extern void func_00392E18(void *);

/* localdecomp:start func_00398850 */
extern void func_0038E4C8();
s32 func_00398850(s32 p) {
    func_0038E4C8(p);
    return p;
}
/* localdecomp:end func_00398850 */

extern u8 D_002FD0F0[];
extern s32 D_002FCE98[];
typedef struct { s32 a, b; } P_3936A8;
extern P_3936A8 D_002FC840[];
extern s32 D_001DA5D4;
extern void func_0038D068();
/* localdecomp:start func_00398878 */
/* MATCH */
void func_00398878(s32 *hdr, s32 base, s32 *src, s32 n) {
    s32 *list = hdr + 4;
    s32 cnt = hdr[0];
    s32 off = hdr[2];
    s32 size = hdr[3];
    s32 i;
    for (i = 0; i < cnt; i++, list++) {
        s32 v = *list;
        if (v == 0) D_002FCE98[i] = (s32)D_002FD0F0;
        else D_002FCE98[i] = v - (off - (s32)D_002FD0F0);
    }
    func_0038D068(D_002FD0F0, (u8 *)hdr + off, size);
    for (D_001DA5D4 = 0; D_001DA5D4 < n; D_001DA5D4++) {
        s32 a = *src++;
        s32 b = *src++;
        s32 c = *src++;
        s32 d = *src++;
        s32 e;
        e = plzcw_asm(d);
        e = 30 - e;
        D_002FC840[D_001DA5D4].a = ((base + a) << 4) + b;
        D_002FC840[D_001DA5D4].b = ((base + c) << 4) + e;
    }
}
/* localdecomp:end func_00398878 */

ASM_FUNC("asm/boot_elf/handwritten", func_00398998);
