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

/* Calls func_00123C90 and then func_00123C20. */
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
/* Copies size bytes from src to iop_address over SIF DMA, waits for the transfer, then calls
   func_001240E0(iop_address, d, e), probably to load an IOP module from that buffer. Returns
   that call's result, or -1 if the DMA could not be queued. */
s32 func_003981D8(s32 src, s32 size, s32 iop_address, s32 d, s32 e) {
    s32 transfer[4];
    s32 dma_id;
    s32 result;
    result = -1;
    transfer[0] = src;
    transfer[1] = iop_address;
    transfer[2] = size;
    transfer[3] = 0;
    dma_id = func_11F1E0(transfer, 1);
    if (dma_id != 0) {
        do {} while (func_11F1C0(dma_id) >= 0);
        result = func_001240E0(iop_address, d, e);
    }
    func_003981B0();
    return result;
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
/* Fills the table of memory region addresses: the areas after the program image (two level-sized
   buffers and a 1 MiB block) and the reservations counted down from the top of memory. */
void func_00398288(void) {
    u32 *slots = (u32 *)D_00227580_00398288_00398288;
    u32 high_end;
    func_0011A264_00398288((s32)slots, 0, 0xA0);
    high_end = (u32)D_01FFC000_00398288;
    slots[0] = 0;
    slots[1] = 0x100000;
    slots[2] = (u32)D_003F3777 & 0xFFFFF000;
    slots[3] = slots[2];
    slots[4] = slots[3] + D_001DA058_00398288;
    slots[5] = slots[4] + D_001DA058_00398288;
    slots[6] = slots[5] + 0x100000;
    slots[0x22] = (u32)D_01FF8000_00398288;
    slots[0x21] = slots[0x22] - 0x40000;
    slots[0x20] = slots[0x21] - 0x64000;
    slots[0x1F] = slots[0x20];
    slots[0x1E] = slots[0x1F] - 0x2C000;
    slots[0x1D] = slots[0x1E] - 0x8000;
    slots[0x1C] = slots[0x1D] - 0x14000;
    slots[0x1A] = slots[6];
    slots[0x23] = high_end;
    slots[0x1B] = slots[0x1C];
    slots[0x24] = 0x7000000;
    slots[0x25] = 0x7100000;
    slots[0x26] = 0x7180000;
    slots[0x27] = 0x7200000;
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
/* One-time startup: resets DMA and video, reboots the IOP and loads its modules, reads the disc
   table of contents and the first data from disc, sets up memory and GS areas, and takes the
   language and display aspect from the console settings. */
void func_003983C8(void)
{
    extern void func_0039C458(void *);
    u32 work_buffer[512];
    u32 sentinel;
    ImgHdr_003983C8 *image_header;
    u8 *load_buffer;
    s32 iop_address;
    s32 armor_heap;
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
    func_0013D290(1000, 1, &work_buffer);
    func_0011F0A0(0);
    D_00143950.state = 1;
    func_0039C458(&work_buffer);
    func_003A9348((u32)D_0010F1A0);
    func_0013D2E0(D_01FEBEF8);
    load_buffer = D_01FF8000 - (D_00160C40.sectors << 11);
    func_0013D290(D_00160C40.offset + D_00160C40.base, D_00160C40.sectors, load_buffer);
    func_0011F0A0(0);
    image_header = (ImgHdr_003983C8 *)IMAGE_HEADER_ADDRESS;
    func_003A0B60(load_buffer, (u32)image_header);
    iop_address = func_00123B98(0, 0x78000, 0);
    sentinel = 0x8012FC00;
    func_003981D8(image_header->off + (s32)image_header, image_header->size, iop_address, 0x51, (s32)&sentinel - 1);
    func_003A8900(); func_0012B800(0); func_003A2FC0();
    armor_heap = D_00227580.heap;
    D_001A1ED0.a = 0;
    D_001A1ED0.b = 0x60000; D_001A1ED0.c = 0x70000; D_001A1ED0.d = 0xB0000;
    D_001A1ED0.e = 0xF0000; D_001A1ED0.f = 0x160000; D_001A1ED0.g = 0x1D0000; D_001A1ED0.h = 0x1E0000;
    D_001D4B64 = armor_heap;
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
    func_0012C9A0(&work_buffer, 0x3FFB, 1, 0, 0, 0, 8, 8);
    func_0011F0A0(0);
    func_0012CCC8(&work_buffer, D_002276C0);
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
/* Calls func_0038E4C8 and returns p unchanged. */
s32 func_00398850(s32 value) {
    func_0038E4C8(value);
    return value;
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
void func_00398878(s32 *header, s32 base, s32 *source, s32 count) {
    s32 *offsets = header + 4;
    s32 entry_count = header[0];
    s32 data_offset = header[2];
    s32 data_size = header[3];
    s32 i;
    for (i = 0; i < entry_count; i++, offsets++) {
        s32 offset = *offsets;
        if (offset == 0) D_002FCE98[i] = (s32)D_002FD0F0;
        else D_002FCE98[i] = offset - (data_offset - (s32)D_002FD0F0);
    }
    func_0038D068(D_002FD0F0, (u8 *)header + data_offset, data_size);
    for (D_001DA5D4 = 0; D_001DA5D4 < count; D_001DA5D4++) {
        s32 first_page = *source++;
        s32 low_bits = *source++;
        s32 second_page = *source++;
        s32 extent = *source++;
        s32 log_extent;
        log_extent = plzcw_asm(extent);
        log_extent = 30 - log_extent;
        D_002FC840[D_001DA5D4].a = ((base + first_page) << 4) + low_bits;
        D_002FC840[D_001DA5D4].b = ((base + second_page) << 4) + log_extent;
    }
}
/* localdecomp:end func_00398878 */

ASM_FUNC("asm/boot_elf/handwritten", func_00398998);
