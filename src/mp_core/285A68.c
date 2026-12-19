#include "common.h"
#include "enums/image_header.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void func_00285A68(void);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00285A68 */
typedef struct { s32 state; u8 pad4[0xA9]; u8 mode; u8 padAE[9]; u8 language; } State_00285A68;
typedef struct { u8 pad0[0x64C]; s32 base; u8 pad650[8]; s32 offset; s32 sectors; } Disc_00285A68;
typedef struct { u8 pad[0x24]; s32 a, b, c, d, e, f, g, h; } Sizes_00285A68;
typedef struct { u8 pad[0x18]; s32 a; u8 pad1C[0x14]; s32 b; } Cache_00285A68;
typedef struct { s32 a; s32 b; } Seg_00285A68;
typedef struct { u8 pad[0x40]; s32 off; s32 size; Seg_00285A68 seg[13]; } Img_00285A68;
typedef struct { u16 c[15]; } N30_00285A68;
typedef struct { u16 c[16]; } N32_00285A68;
typedef struct { u16 c[17]; } N34_00285A68;
typedef struct {
    u8 pad0[0x18];
    s32 f18;
    s32 f1C;
    u8 pad20[0x5E - 0x20];
    u8 name5E[0x17C - 0x5E];
    s32 f17C;
    u8 b180;
    u8 pad181[0x1A2 - 0x181];
    N30_00285A68 n1A2;
    u8 pad1C0[0x202 - 0x1C0];
    N32_00285A68 n202;
    u8 pad222[0x262 - 0x222];
    N34_00285A68 n262;
    u8 pad284[0x2C4 - 0x284];
    s32 f2C4;
    u8 b2C8;
} Prof_00285A68;

extern State_00285A68 D_001A5810;
extern u8 D_0024139D;
__asm__(".extern D_0024139D, 16");
extern s32 D_002413A0;
__asm__(".extern D_002413A0, 16");
extern u8 D_00241F30[];
extern Disc_00285A68 D_001F0A00;
extern u8 D_0010F1A0[];
extern u8 D_01F2BEF8[];
extern u8 D_01F38000[];

extern Prof_00285A68 D_001A5CD0;
extern N30_00285A68 D_00241F48;
extern N32_00285A68 D_00241F68;
extern N34_00285A68 D_00241F88;
extern Sizes_00285A68 D_001FC450;
extern Cache_00285A68 D_001FC340;
extern s32 D_002402A0;
__asm__(".extern D_002402A0, 16");
extern s32 D_002402A4;
__asm__(".extern D_002402A4, 16");
extern s32 D_002402D0;
__asm__(".extern D_002402D0, 16");
extern s32 D_002402E0;
__asm__(".extern D_002402E0, 16");
extern u8 D_002475C0[];
extern u8 D_00247300[];

extern void func_00133100(void);
extern void func_00285888(void);
extern void func_00285960(void);
extern void func_00285A48(void);
extern void func_002858B0(s32, s32, s32, s32, s32);
extern void func_00285888(void);
extern void func_00285960(void);
extern void func_00285A48(void);
extern void func_002858B0(s32, s32, s32, s32, s32);
extern s32 func_0013AB78(s32);
extern void func_002833E0(void);
extern void func_0028B918(void);
extern void func_0027DA40(s32);
extern void func_00194E50();
extern void func_0013A9D8(void *);
extern void func_00298E30(void);
extern void func_00298F08(void);
extern void func_00299410(void);
extern void func_0027DE90(void);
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
extern void func_00288AF0(unsigned char *);
extern void func_00298D70(u32);
extern void func_00194F28(void *);
extern void func_0028BBE0(u8 *, u32);
extern s32 func_0012B9B0(s32, s32, s32);
extern void func_00195010(void);
extern s32 func_0027B918(s32);
extern void func_001206F4(void *, s32);
extern void func_002947C0(void);
extern void func_0028DF38(void);
extern void func_0028B128(void);
extern void func_0027D190(void);
extern void func_0027D2E8(void);
extern void func_00293DB0(void);
extern void func_0028C5B8(void);
extern void func_00287A08(void);
extern s32 func_00191F40(void);
extern s32 func_00191FA8(void);
extern void func_00280130(void *, s32, s32);
extern void func_00139EA0(void *, s16, s16, s16, s16, s16, s16, s16);
extern void func_0013A1C8(void *, u8 *);
extern s32 func_001331A0(s32, s32);
extern void func_0027BB30(void);
extern s32 func_00286240(s32);
extern void func_002845F8(void *);
void func_00285A68(void) {
    u32 work[512];
    u32 sentinel;
    Img_00285A68 *image;
    Img_00285A68 *copy;
    Prof_00285A68 *p;
    u8 *heap;
    s32 result;

    func_00133100();
    func_0013AB78(1);
    if (!D_0024139D) {
        D_002413A0 = 0;
        D_001A5810.mode = 0;
    }
    func_002833E0();
    func_0028B918();
    func_0027DA40(1);
    func_0013A9D8(func_00194E50);
    func_00298E30();
    func_00285960();
    func_00298E30();
    func_00298F08();
    func_00299410();
    func_0027DE90();
    func_00138748(0);
    func_00138C48(0);
    while (!func_0012C740(D_00241F30)) {}
    while (!func_0012C6F0()) {}
    func_00129490(0);
    func_0012CD60();
    func_0012B8B8();
    func_0012CDB0();
    func_0012BD48();
    func_00138748(0);
    func_00138C48(0);
    func_00285A48();
    func_0012AA00();
    func_00194ED8(1000, 1, &work);
    func_001264E0(0);
    D_001A5810.state = 1;
    func_00288AF0(&work);
    func_00298D70((u32)D_0010F1A0);
    func_00194F28(D_01F2BEF8);
    heap = D_01F38000 - (D_001F0A00.sectors << 11);
    func_00194ED8(D_001F0A00.offset + D_001F0A00.base, D_001F0A00.sectors, heap);
    func_001264E0(0);
    image = (Img_00285A68 *)IMAGE_HEADER_ADDRESS;
    func_0028BBE0(heap, (u32)image);
    result = func_0012B9B0(0, 0x4E900, 0);
    sentinel = 0x132400;
    func_002858B0(image->off + (s32)image, image->size, result, 0x51, (s32)&sentinel - 1);
    func_00285888();
    p = &D_001A5CD0;
    p->f18 = 0;
    p->f1C = 1;
    p->name5E[0] = 0;
    p->f17C = 0;
    p->n1A2 = D_00241F48;
    p->n202 = D_00241F68;
    p->n262 = D_00241F88;
    p->f2C4 = 0x275B;
    p->f1C = p->f1C % 22;
    p->f18 = p->f18 % 2;
    p->b2C8 = 1;
    p->b180 = 1;
    if (p->name5E[0] == 0) {
        func_001206F4(p->name5E, func_0027B918(0x14BE));
    }
    func_00285888();
    func_00195010();
    copy = (Img_00285A68 *)D_01F38000;
    copy->seg[0] = image->seg[0];
    copy->seg[0].a -= (s32)copy - (s32)heap;
    copy->seg[1] = image->seg[1];
    copy->seg[1].a -= (s32)copy - (s32)heap;
    copy->seg[2] = image->seg[2];
    copy->seg[2].a -= (s32)copy - (s32)heap;
    copy->seg[3] = image->seg[3];
    copy->seg[3].a -= (s32)copy - (s32)heap;
    copy->seg[4] = image->seg[4];
    copy->seg[4].a -= (s32)copy - (s32)heap;
    copy->seg[5] = image->seg[5];
    copy->seg[5].a -= (s32)copy - (s32)heap;
    copy->seg[6] = image->seg[6];
    copy->seg[6].a -= (s32)copy - (s32)heap;
    copy->seg[7] = image->seg[7];
    copy->seg[7].a -= (s32)copy - (s32)heap;
    copy->seg[8] = image->seg[8];
    copy->seg[8].a -= (s32)copy - (s32)heap;
    copy->seg[9] = image->seg[9];
    copy->seg[9].a -= (s32)copy - (s32)heap;
    copy->seg[10] = image->seg[10];
    copy->seg[10].a -= (s32)copy - (s32)heap;
    copy->seg[11] = image->seg[11];
    copy->seg[11].a -= (s32)copy - (s32)heap;
    copy->seg[12] = image->seg[12];
    copy->seg[12].a -= (s32)copy - (s32)heap;
    func_002947C0();
    func_00138C48(0);
    func_0028DF38();
    D_001FC450.a = 0;
    D_001FC450.b = 0x60000;
    D_001FC450.c = 0x70000;
    D_001FC450.d = 0xB0000;
    D_001FC450.e = 0xF0000;
    D_001FC450.f = 0x160000;
    D_001FC450.g = 0x1D0000;
    D_001FC450.h = 0x1E0000;
    D_002402A4 = 0;
    D_002402A0 = -1;
    D_002402D0 = -1;
    D_002402E0 = -1;
    D_001FC340.b = -1;
    D_001FC340.a = -1;
    func_00138C48(0);
    func_0028B128();
    func_0027D190();
    func_0027D2E8();
    func_00298F08();
    func_00285888();
    func_00138C48(0);
    func_00293DB0();
    func_00285888();
    func_0028C5B8();
    func_00285888();
    func_00287A08();
    if (!D_0024139D) {
        switch (func_00191F40()) {
        case 2: D_001A5810.language = 2; break;
        case 3: D_001A5810.language = 4; break;
        case 4: D_001A5810.language = 3; break;
        case 5: D_001A5810.language = 5; break;
        case 1: default: D_001A5810.language = 0; break;
        }
    }
    if (!D_0024139D) {
        switch (func_00191FA8()) {
        case 1: D_001A5810.mode = 1; break;
        case 0: case 2: D_001A5810.mode = 0; break;
        }
    }
    func_00280130(D_002475C0, 0x80808080, 0x100);
    func_00139EA0(&work, 0x3FFB, 1, 0, 0, 0, 8, 8);
    func_001264E0(0);
    func_0013A1C8(&work, D_002475C0);
    func_001331A0(0, 0);
    func_0027BB30();
    func_00286240(0);
    *(volatile u32 *)0x10000810 = 0x82;
    *(volatile u32 *)0x10000800 = 0;
    func_002845F8(D_00247300);
    func_00285888();
}
/* localdecomp:end func_00285A68 */
