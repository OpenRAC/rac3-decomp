#include "common.h"

/* localdecomp:start func_L39_0059DCD8 */
void func_0012BAC8();
void func_0012BB38();

/* Calls func_0012BB38 and then func_0012BAC8, two IOP heap queries, and ignores their results. */
void func_L39_0059DCD8(void) {
    func_0012BB38();
    func_0012BAC8();
}
/* localdecomp:end func_L39_0059DCD8 */

/* localdecomp:start func_L39_0059DD00 */
extern s32 func_00126620(s32 *, s32);
extern s32 func_00126600(s32);
extern s32 func_0012C2C0(s32, s32, s32);
extern void func_L39_0059DCD8(void);

/* Copies an IOP module of size bytes from EE memory at ee_data to IOP memory at iop_address,
   waits for the transfer and starts it with the argument block args of length args_length.
   Returns the load result, or -1 if the transfer could not be queued. */
s32 func_L39_0059DD00(s32 ee_data, s32 size, s32 iop_address, s32 args_length, s32 args) {
    s32 dma[4];
    s32 id;
    s32 result;
    result = -1;
    dma[0] = ee_data;
    dma[1] = iop_address;
    dma[2] = size;
    dma[3] = 0;
    id = func_00126620(dma, 1);
    if (id != 0) {
        while (func_00126600(id) >= 0) {
        }
        result = func_0012C2C0(iop_address, args_length, args);
    }
    func_L39_0059DCD8();
    return result;
}
/* localdecomp:end func_L39_0059DD00 */

/* localdecomp:start func_L39_0059DDB0 */
/* from rac1-decomp's InitMemSlots (initonce.c), the slot table and its sizes adapted */
extern void func_0011D534(void *, s32, s32);
extern s32 D_L39_0025F680[];
extern u8 D_L39_006F277F[];
extern u8 D_01F38000[];
extern u8 D_01FFC000[];
extern s32 D_L39_0024CAD8;
__asm__(".extern D_L39_0024CAD8, 16");

/* Clears and fills the table of memory areas at D_L39_0025F680: the start address of each
   buffer, stacked up from just past the program and down from the top of memory, and fixed
   scratch addresses. */
void func_L39_0059DDB0(void) {
    s32 base;
    s32 size;
    s32 a, b, c;
    s32 e, f, g;
    s32 h;

    func_0011D534(D_L39_0025F680, 0, 0xA0);
    D_L39_0025F680[0] = 0;
    base = (s32)D_L39_006F277F & 0xFFFFF000;
    size = D_L39_0024CAD8;
    D_L39_0025F680[3] = base;
    a = base + size;
    D_L39_0025F680[4] = a;
    b = a + size;
    D_L39_0025F680[5] = b;
    c = b + 0x100000;
    D_L39_0025F680[6] = c;
    e = (s32)D_01F38000;
    h = (s32)D_01FFC000;
    D_L39_0025F680[34] = e;
    f = e - 0x40000;
    D_L39_0025F680[33] = f;
    g = f - 0x64000;
    D_L39_0025F680[32] = g;
    D_L39_0025F680[31] = g;
    D_L39_0025F680[26] = c;
    D_L39_0025F680[35] = h;
    D_L39_0025F680[27] = g;
    D_L39_0025F680[36] = 0x7000000;
    D_L39_0025F680[37] = 0x7100000;
    D_L39_0025F680[38] = 0x7180000;
    D_L39_0025F680[1] = 0x100000;
    D_L39_0025F680[2] = base;
    D_L39_0025F680[39] = 0x7200000;
}
/* localdecomp:end func_L39_0059DDB0 */

/* localdecomp:start func_L39_0059DE98 */
void func_00139250(s32);

/* Sets the disc drive's media mode to 2, probably DVD. */
void func_L39_0059DE98(void) {
    func_00139250(2);
}
/* localdecomp:end func_L39_0059DE98 */

/* localdecomp:start func_L39_0059DEB8 */
/* The multiplayer levels' boot initialisation, the level copy of frontbin's func_00397FE8
 * (src/frontbin/397D48.c) and boot_elf's func_003983C8 (src/boot_elf/text/398190.c). As in both
 * matched twins, the loaded image header is read at its fixed load address 0x01000000: retail
 * builds it with a lone `lui $s0, 0x100`, which a named extern cannot give (its %lo adds an addiu). */
typedef struct { s32 state; u8 pad4[0xA9]; u8 mode; u8 padAE[9]; u8 language; } State_0059DEB8;
typedef struct { u8 pad0[0x64C]; s32 base; u8 pad650[8]; s32 offset; s32 sectors; } Disc_0059DEB8;
typedef struct { u8 pad[0x24]; s32 a, b, c, d, e, f, g, h; } Sizes_0059DEB8;
typedef struct { u8 pad[0x18]; s32 a; u8 pad1C[0x14]; s32 b; } Cache_0059DEB8;
typedef struct { s32 a; s32 b; } Seg_0059DEB8;
typedef struct { u8 pad[0x40]; s32 off; s32 size; Seg_0059DEB8 seg[13]; } Img_0059DEB8;
typedef struct { u16 c[15]; } N30_0059DEB8;
typedef struct { u16 c[16]; } N32_0059DEB8;
typedef struct { u16 c[17]; } N34_0059DEB8;
typedef struct {
    u8 pad0[0x18];
    s32 f18;
    s32 f1C;
    u8 pad20[0x5E - 0x20];
    u8 name5E[0x17C - 0x5E];
    s32 f17C;
    u8 b180;
    u8 pad181[0x1A2 - 0x181];
    N30_0059DEB8 n1A2;
    u8 pad1C0[0x202 - 0x1C0];
    N32_0059DEB8 n202;
    u8 pad222[0x262 - 0x222];
    N34_0059DEB8 n262;
    u8 pad284[0x2C4 - 0x284];
    s32 f2C4;
    u8 b2C8;
} Prof_0059DEB8;

extern State_0059DEB8 D_001A5810_0059DEB8;
extern u8 D_L39_0024139D;
__asm__(".extern D_L39_0024139D, 16");
extern s32 D_L39_002413A0;
__asm__(".extern D_L39_002413A0, 16");
extern u8 D_L39_00242B98[];
extern Disc_0059DEB8 D_001F0A00_0059DEB8;
extern u8 D_0010F1A0[];
extern u8 D_01F2BEF8[];
extern u8 D_01F38000[];

extern Prof_0059DEB8 D_001A5CD0_0059DEB8;
extern N30_0059DEB8 D_L39_00242BB0;
extern N32_0059DEB8 D_L39_00242BD0;
extern N34_0059DEB8 D_L39_00242BF0;
extern Sizes_0059DEB8 D_001FC450_0059DEB8;
extern Cache_0059DEB8 D_001FC340_0059DEB8;
extern s32 D_L39_002402A0;
__asm__(".extern D_L39_002402A0, 16");
extern s32 D_L39_002402A4;
__asm__(".extern D_L39_002402A4, 16");
extern s32 D_L39_002402D0;
__asm__(".extern D_L39_002402D0, 16");
extern s32 D_L39_002402E0;
__asm__(".extern D_L39_002402E0, 16");
extern u8 D_L39_0025F7C0[];
extern u8 D_L39_0025F500[];

void func_L39_0059DEB8(void) {
    extern void func_00133100(void);
    extern s32 func_0013AB78(s32);
    extern void func_L39_00596EE0(void);
    extern void func_003A0258(void);
    extern void func_L39_00587A30(s32);
    extern void func_00194E50();
    extern void func_0013A9D8(void *);
    extern void func_L39_005FCC58(void);
    extern void func_003A9108(void);
    extern void func_L39_005FD668(void);
    extern void func_L39_00587E80(void);
    extern void func_00138748(s32);
    extern void func_00138C48(s32);
    extern s32 func_0012C740(void *);
    extern s32 func_0012C6F0(void);
    extern void func_00129490(s32);
    extern void func_0012CD60(void);
    extern void func_0012B8B8(void);
    extern void func_0012CDB0(void);
    extern s32 func_0012BD48(void);
    extern s32 func_0012AA00(void);
    extern s32 func_00194ED8(s32, s32, void *);
    extern void func_001264E0(s32);
    extern void func_L39_005A6020(void *);
    extern void func_003A8F90(u32);
    extern void func_00194F28(void *);
    extern void func_003A0760(u8 *, u32);
    extern s32 func_0012B9B0(s32, s32, s32);
    extern void func_00195010(void);
    extern s32 func_00381FF0(s32);
    extern void func_001206F4(void *, s32);
    extern void func_L39_005F40B8(void);
    extern void func_L39_005C32A0(void);
    extern void func_L39_005A8658(void);
    extern void func_00387268(void);
    extern void func_L39_005872D8(void);
    extern void func_L39_005F1560(void);
    extern void func_003A12D0(void);
    extern void func_L01_003EE638(void);
    extern s32 func_00191F40(void);
    extern s32 func_00191FA8(void);
    extern void func_0038CB78(void *, s32, s32);
    extern void func_00139EA0(void *, s16, s16, s16, s16, s16, s16, s16);
    extern void func_0013A1C8(void *, u8 *);
    extern s32 func_001331A0(s32, s32);
    extern void func_L39_005782F0(void);
    extern s32 func_00398470(s32);
    extern void func_L39_0059A280(void *);
    u32 work_buffer[512];
    u32 sentinel;
    Img_0059DEB8 *image_header;
    Img_0059DEB8 *header_copy;
    Prof_0059DEB8 *network_state;
    u8 *load_buffer;
    s32 iop_address;

    func_00133100();
    func_0013AB78(1);
    if (!D_L39_0024139D) {
        D_L39_002413A0 = 0;
        D_001A5810_0059DEB8.mode = 0;
    }
    func_L39_00596EE0();
    func_003A0258();
    func_L39_00587A30(1);
    func_0013A9D8(func_00194E50);
    func_L39_005FCC58();
    func_L39_0059DDB0();
    func_L39_005FCC58();
    func_003A9108();
    func_L39_005FD668();
    func_L39_00587E80();
    func_00138748(0);
    func_00138C48(0);
    while (!func_0012C740(D_L39_00242B98)) {}
    while (!func_0012C6F0()) {}
    func_00129490(0);
    func_0012CD60();
    func_0012B8B8();
    func_0012CDB0();
    func_0012BD48();
    func_00138748(0);
    func_00138C48(0);
    func_L39_0059DE98();
    func_0012AA00();
    func_00194ED8(1000, 1, &work_buffer);
    func_001264E0(0);
    D_001A5810_0059DEB8.state = 1;
    func_L39_005A6020(&work_buffer);
    func_003A8F90((u32)D_0010F1A0);
    func_00194F28(D_01F2BEF8);
    load_buffer = D_01F38000 - (D_001F0A00_0059DEB8.sectors << 11);
    func_00194ED8(D_001F0A00_0059DEB8.offset + D_001F0A00_0059DEB8.base, D_001F0A00_0059DEB8.sectors, load_buffer);
    func_001264E0(0);
    image_header = (Img_0059DEB8 *)0x01000000;
    func_003A0760(load_buffer, (u32)image_header);
    iop_address = func_0012B9B0(0, 0x4E900, 0);
    sentinel = 0x132400;
    func_L39_0059DD00(image_header->off + (s32)image_header, image_header->size, iop_address, 0x51, (s32)&sentinel - 1);
    func_L39_0059DCD8();
    network_state = &D_001A5CD0_0059DEB8;
    network_state->f18 = 0;
    network_state->f1C = 1;
    network_state->name5E[0] = 0;
    network_state->f17C = 0;
    network_state->n1A2 = D_L39_00242BB0;
    network_state->n202 = D_L39_00242BD0;
    network_state->n262 = D_L39_00242BF0;
    network_state->f2C4 = 0x275B;
    network_state->f1C = network_state->f1C % 22;
    network_state->f18 = network_state->f18 % 2;
    network_state->b2C8 = 1;
    network_state->b180 = 1;
    if (network_state->name5E[0] == 0) {
        func_001206F4(network_state->name5E, func_00381FF0(0x14BE));
    }
    func_L39_0059DCD8();
    func_00195010();
    header_copy = (Img_0059DEB8 *)D_01F38000;
    header_copy->seg[0] = image_header->seg[0];
    header_copy->seg[0].a -= (s32)header_copy - (s32)load_buffer;
    header_copy->seg[1] = image_header->seg[1];
    header_copy->seg[1].a -= (s32)header_copy - (s32)load_buffer;
    header_copy->seg[2] = image_header->seg[2];
    header_copy->seg[2].a -= (s32)header_copy - (s32)load_buffer;
    header_copy->seg[3] = image_header->seg[3];
    header_copy->seg[3].a -= (s32)header_copy - (s32)load_buffer;
    header_copy->seg[4] = image_header->seg[4];
    header_copy->seg[4].a -= (s32)header_copy - (s32)load_buffer;
    header_copy->seg[5] = image_header->seg[5];
    header_copy->seg[5].a -= (s32)header_copy - (s32)load_buffer;
    header_copy->seg[6] = image_header->seg[6];
    header_copy->seg[6].a -= (s32)header_copy - (s32)load_buffer;
    header_copy->seg[7] = image_header->seg[7];
    header_copy->seg[7].a -= (s32)header_copy - (s32)load_buffer;
    header_copy->seg[8] = image_header->seg[8];
    header_copy->seg[8].a -= (s32)header_copy - (s32)load_buffer;
    header_copy->seg[9] = image_header->seg[9];
    header_copy->seg[9].a -= (s32)header_copy - (s32)load_buffer;
    header_copy->seg[10] = image_header->seg[10];
    header_copy->seg[10].a -= (s32)header_copy - (s32)load_buffer;
    header_copy->seg[11] = image_header->seg[11];
    header_copy->seg[11].a -= (s32)header_copy - (s32)load_buffer;
    header_copy->seg[12] = image_header->seg[12];
    header_copy->seg[12].a -= (s32)header_copy - (s32)load_buffer;
    func_L39_005F40B8();
    func_00138C48(0);
    func_L39_005C32A0();
    D_001FC450_0059DEB8.a = 0;
    D_001FC450_0059DEB8.b = 0x60000;
    D_001FC450_0059DEB8.c = 0x70000;
    D_001FC450_0059DEB8.d = 0xB0000;
    D_001FC450_0059DEB8.e = 0xF0000;
    D_001FC450_0059DEB8.f = 0x160000;
    D_001FC450_0059DEB8.g = 0x1D0000;
    D_001FC450_0059DEB8.h = 0x1E0000;
    D_L39_002402A4 = 0;
    D_L39_002402A0 = -1;
    D_L39_002402D0 = -1;
    D_L39_002402E0 = -1;
    D_001FC340_0059DEB8.b = -1;
    D_001FC340_0059DEB8.a = -1;
    func_00138C48(0);
    func_L39_005A8658();
    func_00387268();
    func_L39_005872D8();
    func_003A9108();
    func_L39_0059DCD8();
    func_00138C48(0);
    func_L39_005F1560();
    func_L39_0059DCD8();
    func_003A12D0();
    func_L39_0059DCD8();
    func_L01_003EE638();
    if (!D_L39_0024139D) {
        switch (func_00191F40()) {
        case 2: D_001A5810_0059DEB8.language = 2; break;
        case 3: D_001A5810_0059DEB8.language = 4; break;
        case 4: D_001A5810_0059DEB8.language = 3; break;
        case 5: D_001A5810_0059DEB8.language = 5; break;
        case 1: default: D_001A5810_0059DEB8.language = 0; break;
        }
    }
    if (!D_L39_0024139D) {
        switch (func_00191FA8()) {
        case 1: D_001A5810_0059DEB8.mode = 1; break;
        case 0: case 2: D_001A5810_0059DEB8.mode = 0; break;
        }
    }
    func_0038CB78(D_L39_0025F7C0, 0x80808080, 0x100);
    func_00139EA0(&work_buffer, 0x3FFB, 1, 0, 0, 0, 8, 8);
    func_001264E0(0);
    func_0013A1C8(&work_buffer, D_L39_0025F7C0);
    func_001331A0(0, 0);
    func_L39_005782F0();
    func_00398470(0);
    *(volatile u32 *)0x10000810 = 0x82;
    *(volatile u32 *)0x10000800 = 0;
    func_L39_0059A280(D_L39_0025F500);
    func_L39_0059DCD8();
}
/* localdecomp:end func_L39_0059DEB8 */
