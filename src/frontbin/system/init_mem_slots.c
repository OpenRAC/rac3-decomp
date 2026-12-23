#include "common.h"
#include "enums/image_header.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00397D48(s32, s32);
extern void func_003A9050(void);
extern void func_00397EA8(void);
extern void func_00387268(void);
extern void func_003A9108(void);
extern void func_003A9A40(void);
extern void func_0039A6E0(void);
extern void func_00387F68(void);
extern void func_003A0760(u8 *, u32);
extern void func_0038CB78(void *, s32, s32);
extern void func_003873C0();
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void func_0038CB78();
typedef struct { u8 b[0x60]; } LoadImage_00387B18;
extern void func_0011F0A0(s32);
extern s32 func_0012A9F0(s32, s32);
extern void func_0012C9A0(LoadImage_00387B18 *, s16, s16, s16, s16, s16, s16, s16);
extern void func_0012CCC8(LoadImage_00387B18 *, u8 *);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_0012A950(void), func_0012BEE8(s32, s32, s32, s32);
extern void *func_00392A38();
/* --- end of declarations from other files --- */

extern s32 D_001D5F00[];
extern s32 D_001D5EE8[];
extern s32 D_001D9F4C;
extern s32 D_001D9F48;
extern void func_13B0C8();
extern void func_00397CC0();
typedef struct { u8 pad[0x10]; s32 a; u16 b; u8 pad2[0x1A]; } S_3934E8;
/* localdecomp:start func_00397D48 */
__asm__(".extern D_001D9F48_f, 4");
extern s32 D_001D5F00_f[];
extern s32 D_001D5EE8_f[];
extern s32 D_001D9F4C_f;
extern s32 D_001D9F48_f;
extern void func_13B0C8_f();
extern void func_00397CC0_f();
typedef struct { u8 pad[0x10]; s32 a; u16 b; u8 pad2[0x1A]; } S_3934E8_f;
/* Builds a two-entry argument list (a buffer, and a copy of the 6 bytes at D_001D5F00 that
   func_13B0C8 extends from offset 5) and hands it with the path D_001D5EE8 to func_00397CC0,
   probably to launch another executable. Both arguments are unused. */
void func_00397D48(s32 x, s32 y) {
    S_3934E8_f arg_buffer;
    s32 *path;
    s32 *second_arg;
    path = D_001D5EE8_f;
    second_arg = &arg_buffer.a;
    D_001D9F4C_f = (s32)second_arg;
    arg_buffer.a = D_001D5F00_f[0];
    arg_buffer.b = ((u16 *)D_001D5F00_f)[2];
    D_001D9F48_f = (s32)&arg_buffer;
    func_13B0C8_f((u8 *)second_arg + 5);
    func_00397CC0_f(path, 2, &D_001D9F48_f);
}
/* localdecomp:end func_00397D48 */

LINKER_REMNANT("asm/remnants", func_00397DB0);

/* localdecomp:start func_00397DD0 */
extern void func_00123C90(void);
extern void func_00123C20(void);

/* Calls func_00123C90 and then func_00123C20. */
void func_00397DD0(void) {
    func_00123C90();
    func_00123C20();
}
/* localdecomp:end func_00397DD0 */

/* localdecomp:start func_00397DF8 */
extern s32 func_11F1E0();
extern s32 func_11F1C0();
extern s32 func_001240E0();
extern void func_00397DD0_00397DF8(void);
/* Copies size bytes from src to iop_address over SIF DMA, waits for the transfer, then calls
   func_001240E0(iop_address, d, e), probably to load an IOP module from that buffer. Returns
   that call's result, or -1 if the DMA could not be queued. */
s32 func_00397DF8(s32 src, s32 size, s32 iop_address, s32 d, s32 e) {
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
    func_00397DD0_00397DF8();
    return result;
}
/* localdecomp:end func_00397DF8 */

/* func_00397EA8: from the US C of func_00393580 (rac3-uya-decomp, commit 13cf5c5), matched here with
   this file's flags. */


/* localdecomp:start func_00397EA8 */
extern u8 D_00227580_00397EA8[];
extern u8 D_3F33BF[];
extern u8 D_01FF8000[];
extern u8 D_01FFC000[];
/* Retail reaches D_001DA058 with lui/lw in one register (the low half folded into the load
   offset), not through $gp: the assembler's expansion of a load from a global it does not know
   to be small (SN's single-pass Ps2EeAs had not seen its size yet). It is declared sized (gcc
   leaves the load to the assembler as one macro) with an `.extern X, 16` hint before its first use (docs/wiki/Matching-Patterns.md). */
extern u32 D_001DA058;
__asm__(".extern D_001DA058, 16");
extern s32 func_0011A264(s32, s32, s32);
/* Fills the table of memory region addresses: the areas after the program image (two level-sized
   buffers and a 1 MiB block) and the reservations counted down from the top of memory. */
void func_00397EA8(void) {
    u32 *slots = (u32 *)D_00227580_00397EA8;
    u32 high_end;
    func_0011A264((s32)slots, 0, 0xA0);
    high_end = (u32)D_01FFC000;
    slots[0] = 0;
    slots[1] = 0x100000;
    slots[2] = (u32)D_3F33BF & 0xFFFFF000;
    slots[3] = slots[2];
    slots[4] = slots[3] + D_001DA058;
    slots[5] = slots[4] + D_001DA058;
    slots[6] = slots[5] + 0x100000;
    slots[0x22] = (u32)D_01FF8000;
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
/* localdecomp:end func_00397EA8 */

/* localdecomp:start func_00397FC8 */
extern void func_12BD50(s32);

/* Calls func_12BD50 with 2. */
void func_00397FC8(void) {
	func_12BD50(2);
}
/* localdecomp:end func_00397FC8 */

/* localdecomp:start func_00397FE8 */
typedef struct { s32 state; u8 pad4[0xA9]; u8 mode; u8 padAE[9]; u8 language; } State_00397FE8;
typedef struct { u8 pad0[0x64C]; s32 base; u8 pad650[8]; s32 offset; s32 sectors; } Disc_00397FE8;
typedef struct { u8 pad[0x78]; s32 heap; } Heap_00397FE8;
typedef struct { u8 pad[0x24]; s32 a,b,c,d,e,f,g,h; } Sizes_00397FE8;
typedef struct { u8 pad[0x18]; s32 a; u8 pad1C[0x14]; s32 b; } Cache_00397FE8;
typedef struct { u8 pad[0x40]; s32 off; s32 size; } Img_00397FE8;
extern State_00397FE8 D_00143950;
extern Disc_00397FE8 D_00160C40;
extern u8 D_00227580_00397EA8[];
extern Sizes_00397FE8 D_001A1ED0;
extern Cache_00397FE8 D_0016C580;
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
/* One-time startup: resets DMA and video, reboots the IOP and loads its modules, reads the disc
   table of contents and the first data from disc, sets up memory and GS areas, and takes the
   language and display aspect from the console settings. */
void func_00397FE8(void)
{
    extern void func_0012A950(void);
    extern s32 func_0012D678(s32);
    extern void func_00391328(void);
    extern void func_003A0258(void);
    extern void func_00387B18(s32);
    extern void func_0013D208();
    extern void func_0012D4D8(void *);
    extern void func_003A9050(void);
    extern void func_00397EA8(void);
    extern void func_003A9108(void);
    extern void func_003A9A40(void);
    extern void func_00387F68(void);
    extern void func_0012B300(s32);
    extern void func_0012B800(s32);
    extern s32 func_00124308(void *);
    extern s32 func_001242B8(void);
    extern void func_00121FE8(s32);
    extern void func_00124920(void);
    extern void func_00123B10(void);
    extern void func_00124970(void);
    extern s32 func_00123EA0(void);
    extern void func_00397FC8(void);
    extern s32 func_001233F8(void);
    extern s32 func_0013D290(s32, s32, void *);
    extern void func_0011F0A0(s32);
    extern void func_0039C078(void *);
    extern void func_003A8F90(u32);
    extern void func_0013D2E0(void *);
    extern void func_003A0760(u8 *, u32);
    extern s32 func_00123B98(s32, s32, s32);
    extern s32 func_00397DF8(s32, s32, s32, s32, s32);
    extern void func_003A8500(void);
    extern void func_003A2BC0(void);
    extern void func_0039E688(void);
    extern void func_00387268(void);
    extern void func_003873C0();
    extern void func_003A40D0(void);
    extern void func_00397DD0(void);
    extern void func_003A12D0(void);
    extern void func_0039A6E0(void);
    extern s32 func_0013A880(void);
    extern s32 func_0013A8E8(void);
    extern void func_0038CB78(void *, s32, s32);
    extern s32 func_0012A9F0(s32, s32);
    extern void func_003822C8(void);
    extern s32 func_00398470(s32);
    extern void *func_00392A38();
    u32 work_buffer[512];
    u32 sentinel;
    Img_00397FE8 *image_header;
    u8 *load_buffer;
    s32 iop_address;
    s32 armor_heap;
    func_0012A950();
    func_0012D678(1);
    if (!D_001D551D) { D_001D5520=0; D_00143950.mode=0; }
    func_00391328();
    func_003A0258();
    func_00387B18(1);
    func_0012D4D8(func_0013D208);
    func_003A9050(); func_00397EA8(); func_003A9050();
    func_003A9108(); func_003A9A40(); func_00387F68();
    func_0012B300(0); func_0012B800(0);
    while (!func_00124308(D_001D5F08)) {}
    while (!func_001242B8()) {}
    func_00121FE8(0); func_00124920(); func_00123B10(); func_00124970();
    func_00123EA0(); func_0012B300(0); func_0012B800(0); func_00397FC8(); func_001233F8();
    func_0013D290(1000, 1, &work_buffer);
    func_0011F0A0(0);
    D_00143950.state=1;
    func_0039C078(&work_buffer);
    func_003A8F90((u32)D_0010F1A0);
    func_0013D2E0(D_01FEBEF8);
    load_buffer=D_01FF8000-(D_00160C40.sectors<<11);
    func_0013D290(D_00160C40.offset+D_00160C40.base, D_00160C40.sectors, load_buffer);
    func_0011F0A0(0);
    image_header=(Img_00397FE8 *)IMAGE_HEADER_ADDRESS;
    func_003A0760(load_buffer, (u32)image_header);
    iop_address=func_00123B98(0,0x78000,0);
    sentinel=0x8012FC00;
    func_00397DF8(image_header->off+(s32)image_header,image_header->size,iop_address,0x51,(s32)&sentinel-1);
    func_003A8500(); func_0012B800(0); func_003A2BC0();
    armor_heap=((Heap_00397FE8 *)D_00227580_00397EA8)->heap;
    D_001A1ED0.a=0;
    D_001A1ED0.b=0x60000; D_001A1ED0.c=0x70000; D_001A1ED0.d=0xB0000;
    D_001A1ED0.e=0xF0000; D_001A1ED0.f=0x160000; D_001A1ED0.g=0x1D0000; D_001A1ED0.h=0x1E0000;
    D_001D4B64=armor_heap;
    D_001D4B60=-1; D_001D4B90=-1; D_001D4BA0=-1;
    D_0016C580.b=-1; D_0016C580.a=-1;
    func_0012B800(0); func_0039E688(); func_00387268(); func_003873C0(); func_003A9108();
    func_00397DD0(); func_0012B800(0); func_003A40D0(); func_00397DD0();
    func_003A12D0(); func_00397DD0(); func_0039A6E0();
    if (!D_001D551D) {
        switch(func_0013A880()) {
        case 2: D_00143950.language=2;break;
        case 3: D_00143950.language=4;break;
        case 4: D_00143950.language=3;break;
        case 5: D_00143950.language=5;break;
        case 1: default: D_00143950.language=0;break;
        }
    }
    if (!D_001D551D) {
        switch(func_0013A8E8()) {
        case 1: D_00143950.mode=1;break;
        case 0: case 2: D_00143950.mode=0;break;
        }
    }
    func_0038CB78(D_002276C0,0x80808080,0x100);
    func_0012C9A0(&work_buffer,0x3FFB,1,0,0,0,8,8);
    func_0011F0A0(0);
    func_0012CCC8(&work_buffer,D_002276C0);
    func_0012A9F0(0,0); func_003822C8(); func_00398470(0);
    *(volatile u32 *)0x10000810 = 0x82;
    *(volatile u32 *)0x10000800 = 0;
    func_00392A38(D_00227400);
    func_00397DD0();
}
/* localdecomp:end func_00397FE8 */

/* localdecomp:start func_00398470 */
extern void func_0038E0E8();
/* Calls func_0038E0E8 with p and returns p unchanged. */
s32 func_00398470(s32 value) {
    func_0038E0E8(value);
    return value;
}
/* localdecomp:end func_00398470 */

extern u8 D_002FD0F0[];
extern s32 D_002FCE98[];
typedef struct { s32 a, b; } P_3936A8;
extern P_3936A8 D_002FC840[];
extern s32 D_001DA5D4;
extern void func_0038CC88();
/* localdecomp:start func_00398498 */
#include "vu0.h"
/* Copies the data block of header to a fixed buffer, turning its directory of offsets into
   pointers (zero means the start of the buffer). Then converts count four-word entries of source
   into pairs of packed addresses relative to base. Twin of func_00398878 in boot_elf. */
void func_00398498(s32 *header, s32 base, s32 *source, s32 count) {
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
    func_0038CC88(D_002FD0F0, (u8 *)header + data_offset, data_size);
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
/* localdecomp:end func_00398498 */

ASM_FUNC("asm/handwritten", func_003985B8);

typedef struct { unsigned long z; s16 h8; s16 hA; s16 hC; s16 hE; } E_393878;
typedef struct { s16 h0; s16 h2; s16 h4; u8 p6[0x1A]; s32 f20; } F_393878;
typedef struct { u8 p0[4]; s16 h4; s16 h6; u8 p8[4]; s16 hC; u8 pE[2]; s32 f10; s32 f14; s32 f18; s32 f1C; s32 f20[1]; } H_393878;
extern H_393878 *D_001DA5F0;
/* localdecomp:start func_00398668 */
/* Prepares a loaded sky: turns its offsets into pointers, rewrites each 16-byte texture entry
   (two words shifted down by 4, then the log2 of two sizes) with its cached TEX0 cleared, and
   relocates every layer and the layer's batches. Twin of func_00398A48 in boot_elf. */
void func_00398668(H_393878 *sky) {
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
/* localdecomp:end func_00398668 */

typedef struct { s32 a, b, c, d; } E_00393A18;
typedef struct { u8 p0[0x1EB4]; s32 x1EB4; E_00393A18 e[1]; } S_160C40_00393A18;
typedef struct { u8 p0[0x10]; s32 x10; u8 p14[0x10]; s32 x24; } S_1A1ED0_00393A18;
typedef struct { u8 p0[8]; s16 h8; u8 pA[2]; s16 hC; } T_00393A18;
extern S_160C40_00393A18 D_160C40_00398808;
extern S_1A1ED0_00393A18 D_1A1ED0_00398808;
extern unsigned long D_1D4B70[1];
extern s32 func_003A2750(s32);
extern s32 func_003A26F0(s32, s32, s32);
extern s32 func_00381CB0(void);
extern void func_12C9A0(void *, s16, s16, s32, s32, s32, s16, s16);
extern void func_11F0A0(s32);
extern void func_12CCC8(void *, void *);
extern s32 func_12A9F0(s32, s32);
/* localdecomp:start func_00398808 */
#include "vu0.h"
/* from boot_elf's func_00398BE8 (src/boot_elf/text/398A48.c), its twin */
typedef struct { s32 x0; u8 *buf; s32 count; s32 xC; unsigned long regs[1]; } G_00398808;
extern G_00398808 D_001D4B60_00398808 __attribute__((section(".sdata")));
extern void func_003A92F0(s32);
/* Loads an armor: reads its textures from disc into the armor buffer, sends each one's palette
   and pixels to the GS and records its TEX0 value, then reads the armor's model over them. A
   positive func_00381CB0 (the worn skin) overrides the armor asked for. */
void func_00398808(s32 requested_armor) {
    s32 armor;
    u8 buf[0x60];
    u8 *buffer;
    s32 *texture_offset;
    S_160C40_00393A18 *disc_toc;
    S_1A1ED0_00393A18 *vram;
    s32 tex_index, tex_addr, clut_addr;
    func_003A92F0(1);
    armor = requested_armor;
    buffer = D_001D4B60_00398808.buf;
    func_003A2750(1);
    if (func_00381CB0() > 0) armor = func_00381CB0();
    disc_toc = &D_160C40_00398808;
    func_003A26F0((s32)buffer, disc_toc->e[armor].c + disc_toc->x1EB4, disc_toc->e[armor].d);
    texture_offset = (s32 *)(buffer + 4);
    vram = &D_1A1ED0_00398808;
    clut_addr = vram->x24;
    tex_addr = vram->x10;
    D_001D4B60_00398808.count = *(s32 *)buffer;
    for (tex_index = 0; tex_index < D_001D4B60_00398808.count; tex_index++) {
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
            D_001D4B60_00398808.regs[tex_index] = (unsigned long)clut_block | ((unsigned long)buffer_width << 14) | ((unsigned long)0x1B << 20)
                | ((unsigned long)width_log2 << 26) | ((unsigned long)width_log2 << 30) | ((unsigned long)1 << 34)
                | ((unsigned long)tex_block << 37) | ((unsigned long)4 << 61);
            clut_addr += *(s32 *)(image + 8) * *(s32 *)(image + 0xC) * 4;
        }
    }
    func_003A26F0((s32)buffer, D_160C40_00398808.e[armor].a + D_160C40_00398808.x1EB4, D_160C40_00398808.e[armor].b);
}
/* localdecomp:end func_00398808 */

extern unsigned long D_0022CAD0[3];
extern s32 D_002DDC30[];
extern s32 D_002DA740[];
extern s32 D_001D4B64;
extern s32 D_001D4B68;
extern unsigned long D_001D4B70[1];
extern s32 D_001D5F40;
extern s32 D_002DE3B0[];
typedef struct { u8 p0[8]; u8 f8; u8 f9; u8 pa[5]; u8 fF; u8 p10[4]; s32 f14; } S_393C98;
typedef struct { s32 a; s32 b; } E_393C98;
extern E_393C98 D_00337480[];
extern void func_0038CB78();
extern s32 func_00381CB0();
extern void func_0038CD28();
/* localdecomp:start func_00398A88 */
extern unsigned long D_0022CAD0_f[3];
extern s32 D_002DDC30_f[];
extern s32 D_002DA740_f[];
extern s32 D_001D4B64_f;
extern s32 D_001D4B68_f;
extern unsigned long D_001D4B70_f[1];
__asm__(".extern D_001D5F40_f, 4");
extern s32 D_001D5F40_f;
extern s32 D_002DE3B0_f[];
typedef struct { u8 p0[8]; u8 f8; u8 f9; u8 pa[5]; u8 fF; u8 p10[4]; s32 f14; } S_393C98_f;
typedef struct { s32 a; s32 b; } E_393C98_f;
extern E_393C98_f D_00337480_f[];
extern void func_00399928_f();
extern void func_0038CB78_f();
extern s32 func_00381CB0_ff();
extern void func_0038CD28_f();
/* Installs the loaded armor: copies its textures' TEX0 values into the preset texture table,
   relocates the model, sets up class 0's texture remap and copies the armor's D_00337480 block
   in front of the class's data at +0x14. */
void func_00398A88(s32 armor) {
    s32 tex_index, texture_count;
    S_393C98_f *p;
    texture_count = D_001D4B68_f;
    for (tex_index = 0; tex_index < texture_count; tex_index++) {
        D_0022CAD0_f[tex_index * 3] = D_001D4B70_f[tex_index];
        D_0022CAD0_f[tex_index * 3 + 1] = 0xFFA0000000E0;
        D_0022CAD0_f[tex_index * 3 + 2] = 0x40000400004000;
    }
    func_00399928_f(D_001D4B64_f, 0, &D_001D5F40_f);
    D_002DDC30_f[0] = 0xFFFC0000;
    func_0038CB78_f(D_002DE3B0_f, -1, 0x10);
    {
        S_393C98_f *p1 = ((S_393C98_f **)D_002DA740_f)[0];
        p1->f9 = p1->f8;
    }
    if (func_00381CB0_ff() > 0) armor = func_00381CB0_ff();
    p = ((S_393C98_f **)D_002DA740_f)[0];
    func_0038CD28_f(p->f14 - (p->fF << 4), D_00337480_f[armor].a, D_00337480_f[armor].b);
}
/* localdecomp:end func_00398A88 */

LINKER_REMNANT("asm/remnants", func_00398BA0);

typedef struct { u8 p0[0x18]; s32 f18; u8 p1c[0x1C]; unsigned long f38; } S_16C580_00393DC8;
typedef struct { u8 p0[0x1284]; s32 f1284; u8 p1[0xAD8]; struct { s32 a; s32 b; } e[1]; } S_160C40_00393DC8;
extern S_16C580_00393DC8 D_16C580;
extern S_160C40_00393DC8 D_160C40;
extern s32 D_002275F0[];
extern unsigned long D_0022CAD0[3];
extern s32 D_001D5F30;
extern void func_003A92F0(s32);
extern s32 func_003A26F0(s32, s32, s32);
/* localdecomp:start func_00398BB8 */
typedef struct {
    u8 p0[0x18];
    s32 f18;
    u8 p1c[0x1C];
    unsigned long f38;
} SelectState;
typedef struct {
    u8 p0[0x1284];
    s32 base;
    u8 p3e28[0x1D60 - 0x1288];
    struct {
        s32 a;
        s32 b;
    } e[1];
} SelectTable;
extern SelectState D_0016C580_00398BB8;
extern SelectTable D_00160C40_00398BB8;
extern s32 D_002275F0[];
extern unsigned long D_0022CAD0[3];
__asm__(".extern D_001D5F30, 4");
extern s32 D_001D5F30;
extern void func_003A92F0(s32);
extern s32 func_003A26F0(s32, s32, s32);
extern void func_00399A48(s32, s32, void *, s32);

/* Loads ship hull n: reads its moby class from disc, gives it the current paint's TEX0 as its
   preset texture and relocates it. The number is kept in D_0016C580. */
void func_00398BB8(s32 hull) {
    SelectTable *disc_toc;
    s32 buffer;
    D_0016C580_00398BB8.f18 = hull;
    func_003A92F0(1);
    disc_toc = &D_00160C40_00398BB8;
    buffer = D_002275F0[0];
    func_003A26F0(buffer, disc_toc->e[hull].a + disc_toc->base, disc_toc->e[hull].b);
    D_0022CAD0[0] = D_0016C580_00398BB8.f38;
    D_0022CAD0[1] = 0xFFA0000000E0;
    D_0022CAD0[2] = 0x40000400004000;
    func_00399A48(buffer, 0, &D_001D5F30, -1);
}
/* localdecomp:end func_00398BB8 */

typedef struct { u8 p0[0x30]; s32 x30; u8 p34[4]; unsigned long x38; } S_16C580_00393E90;
typedef struct { u8 p0[0x1284]; s32 f1284; u8 p1[0xAF0]; struct { s32 a; s32 b; } e[1]; } S_160C40_00393E90;
typedef struct { u8 p0[0x18]; s32 x18; u8 p1c[0x10]; s32 x2C; } S_1A1ED0_00393E90;
typedef struct { u8 p0[8]; s16 h8; u8 pA[2]; s16 hC; } T_00393E90;
extern S_16C580_00393E90 D_16C580_00398C80;
extern S_160C40_00393E90 D_160C40_00398C80;
extern S_1A1ED0_00393E90 D_1A1ED0_00398C80;
extern s32 D_001DA05C;
extern s32 D_001DA048[];
extern s32 func_003A2750(s32);
extern s32 func_003A26F0(s32, s32, s32);
extern void func_12C9A0(void *, s16, s16, s32, s32, s32, s16, s16);
extern void func_11F0A0(s32);
extern void func_12CCC8(void *, void *);
extern s32 func_12A9F0(s32, s32);
/* localdecomp:start func_00398C80 */
#include "vu0.h"
/* log func_00398C80: from boot_elf twin func_00399060 (398A48.c), callees renamed via frontend_pairs (3A96A8->3A92F0, 3A2B50->3A2750, 3A2AF0->3A26F0), aliases _00398C80. */
/* MATCH */
__asm__(".extern D_001DA05C, 16");
extern s32 D_001DA05C;
/* Loads ship paint job n: reads the image from disc into the spare buffer, sends its palette and
   pixels to the paint's GS slot and keeps its TEX0 value. The number is kept in D_0016C580. */
void func_00398C80(s32 paint_job) {
    u8 buf[0x60];
    S_16C580_00393E90 *ship = &D_16C580_00398C80;
    S_160C40_00393E90 *disc_toc;
    S_1A1ED0_00393E90 *vram;
    u8 *buffer;
    u8 *pixels;
    s32 width, buffer_width, width_log2, lz;
    ship->x30 = paint_job;
    func_003A92F0(1);
    buffer = (u8 *)D_001DA048[1 - D_001DA05C];
    func_003A2750(1);
    disc_toc = &D_160C40_00398C80;
    pixels = buffer + 0x20;
    func_003A26F0((s32)buffer, disc_toc->e[paint_job].a + disc_toc->f1284, disc_toc->e[paint_job].b);
    vram = &D_1A1ED0_00398C80;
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
/* localdecomp:end func_00398C80 */

typedef struct { s32 off; s32 size; } E_94060;
typedef struct { u8 p0[0x18]; s32 f18; s32 f1C; E_94060 e[5]; } B_94060;
typedef struct { u8 p0[4]; s32 f4; s32 f8; s32 fC; s32 f10; u8 p14[0x40]; s32 f54; s32 f58; s32 f5C; s32 f60; s32 f64; u8 p68[0x2C]; s32 f94; u8 p98[4]; s32 f9C; s32 fA0; s32 fA4; } G_94060;
typedef struct { u8 p0[0x10]; s32 f10; } Q_94060;
extern B_94060 *D_001D4B50_00398E50;
extern int D_001D9EA0_00398E50;
extern s32 D_001D9EC8[5];
extern u8 D_001D5F50[];
extern u8 D_001D5F60[];
extern u8 D_001D5F70[];
extern u8 D_001D5F80[];
extern u8 D_001D5F90[];
extern s32 D_001D9EA4;
extern s32 D_001D9EA8;
extern s32 D_001D9EAC;
extern s32 D_001D9EB0;
extern Q_94060 D_00227580[];
extern s32 func_003932C0();
extern void func_0038CD28();
extern void func_003990F0();
extern s32 func_003A8678();
extern void func_00393168();
extern void func_11F0A0();
extern void func_00392FD0();
extern void func_00393138();
