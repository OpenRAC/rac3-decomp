#include "common.h"

/* localdecomp:start func_L39_006044E0 */
typedef struct { u8 p0[0x18]; f32 f18; s32 f1C; s32 f20; f32 f24; s8 b28; u8 p29[3]; s32 f2C; u8 p30[0x50]; s32 f80; s32 f84; } S_3A7E80_006044E0;
typedef struct { u8 pad[0x30]; f32 m[4][4]; f32 v[4]; } S_3A7F90_006044E0;
typedef struct { f32 a[3]; f32 b[3]; } V_7FC8_006044E0;
typedef struct { s32 pad0[0xE]; u8 pad38[2]; u8 flag3A; u8 pad3B; } T3C_003AD7D8;
typedef struct { s32 pad0[0xC]; } T30_003AD7D8;
typedef struct { s32 pad0[0x10]; } T40_003AD7D8;
typedef struct { s32 pad0[0x22]; } T88_003AD7D8;
typedef struct {
    T3C_003AD7D8 w000;
    T3C_003AD7D8 w03C;
    T3C_003AD7D8 w078;
    u8 bufB4[0x18];
    u8 padCC[4];
    T40_003AD7D8 w0D0;
    T30_003AD7D8 w110;
    T3C_003AD7D8 w140;
    T3C_003AD7D8 w17C;
    u8 buf1B8[0x18];
    T40_003AD7D8 w1D0;
    T30_003AD7D8 w210;
    u8 pad240[4];
    T3C_003AD7D8 w244;
    T3C_003AD7D8 w280;
    T3C_003AD7D8 items[8];
    T3C_003AD7D8 w49C;
    T3C_003AD7D8 w4D8;
    T3C_003AD7D8 w514;
    T3C_003AD7D8 w550;
    T3C_003AD7D8 w58C;
    T30_003AD7D8 w5C8;
    T30_003AD7D8 w5F8;
    T3C_003AD7D8 w628;
    T30_003AD7D8 rings[8];
    f32 *f7E4;
    T88_003AD7D8 fx7E8;
    T88_003AD7D8 fx870;
    T88_003AD7D8 fx8F8;
    T88_003AD7D8 fx980;
    T88_003AD7D8 fxA08;
    T88_003AD7D8 fxA90;
    void *fB18;
    void *fB1C;
    u8 padB20[8];
    s32 fB28;
    s32 fB2C;
    s32 fB30;
    s32 fB34;
    s32 fB38;
    s32 fB3C;
    u8 fB40;
    u8 padB41[3];
    s32 fB44;
} S_003AD7D8;

extern u8 D_L39_002454E8[];
extern u8 D_L39_002454F8[];
extern u8 D_L39_00245508[];
extern u8 D_L39_00245510[];
extern u8 D_L39_00245520[];
extern u8 D_L39_00245530[];
extern u8 D_L39_00245540[];
extern u8 D_L39_00245550[];
extern u8 D_L39_00245560[];
extern u8 D_L39_00245570[];
extern u8 D_L39_00245580[];
extern u8 D_L39_00245590[];
extern u8 D_L39_002455A0[];
extern u8 D_L39_002455B0[];
extern u8 D_L39_002455C0[];
extern u8 D_L39_002455D0[];
extern u8 D_L39_002455E8[];
extern u8 D_L39_002455F8[];
extern u8 D_L39_00245608[];
extern u8 D_L39_00245618[];
extern u8 D_L39_00245628[];
extern s32 D_L39_00245634;
extern s32 D_L39_00245638;
extern f32 D_L39_0024563C;
extern f32 D_L39_00245640;
extern f32 D_L39_00245644;
extern s32 D_L39_00245648;
extern s32 D_L39_0024564C;
extern s32 D_L39_00245650;
extern s32 D_L39_00245654;
extern f32 D_L39_00245658;
extern f32 D_L39_0024565C;
extern f32 D_L39_00245660;
extern s32 D_L39_00245664;
extern s32 D_L39_00245668;
extern s32 D_L39_0024566C;
extern s32 D_001A5810_006044E0[];
__asm__(".extern D_L39_00245634, 4");
__asm__(".extern D_L39_00245638, 4");
__asm__(".extern D_L39_0024563C, 4");
__asm__(".extern D_L39_00245640, 4");
__asm__(".extern D_L39_00245644, 4");
__asm__(".extern D_L39_00245648, 4");
__asm__(".extern D_L39_0024564C, 4");
__asm__(".extern D_L39_00245650, 4");
__asm__(".extern D_L39_00245654, 4");
__asm__(".extern D_L39_00245658, 4");
__asm__(".extern D_L39_0024565C, 4");
__asm__(".extern D_L39_00245660, 4");
__asm__(".extern D_L39_00245664, 4");
__asm__(".extern D_L39_00245668, 4");
__asm__(".extern D_L39_0024566C, 4");


extern void func_0011D534(void *, s32, s32);
extern void func_00120048();
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern s32 func_L39_006010D8(void *);
extern s32 *func_L39_006010E0();
extern void func_003AAED0(void *, f32, f32, f32, f32);
extern void func_003AAF20(void *, s32);
extern void func_003AAF90(void *, s32);
extern void func_003AAFF8(void *, f32, f32, f32, f32);
extern void func_003AB250();
extern void func_003AB428(u8 *, u8 *, s32);
extern void func_003AB778();
extern void func_003AB988(u8 *, s32, s32);
extern void func_003AB9F8();
extern void func_003ABA80(void *, s32);
extern void func_L01_004CD398(void *, s32);
extern void *func_L39_00602190();
extern s32 func_L01_00521C90(s32, s32);

extern void func_003AD428(S_3A7E80_006044E0 *);
extern void func_L01_004CF390(void *, s32);
extern void func_003AD520(void *, s32);
extern u8 func_003AD528(void *, u8);
extern void func_003AD538(S_3A7F90_006044E0 *, s32, f32, f32, f32, f32, f32);
extern void func_003AD570(V_7FC8_006044E0 *, s32, f32, f32);
extern void func_003AD588(void *, s32);
extern void func_003AD590(u8 *, s32);
extern void func_003AD5D0(void *, s32);
extern void func_003AD5D8(void *, f32);

typedef void (*Init_003AD7D8)(void *, s32);

/* Builds one player's radial selection menu: its models, text, sprites, eight slots placed
   around a circle and the tweens that animate them. */
void func_L39_006044E0(S_003AD7D8 *menu, u8 *archive_base, s32 pool) {
    char buf[16];
    s32 j;
    f32 *block;
    f32 x, y, angle;
    s32 col;
    f32 fcf;

    menu->fB40 = 0;
    menu->fB44 = 0;
    func_003AB250(&menu->w000, D_L39_002454E8, pool);
    func_003AB428((u8 *)&menu->w000, archive_base + 0x7090, 0);
    func_003AAED0(&menu->w000, 10.0f, 10.0f, 0.0f, 0.0f);
    menu->w000.flag3A = 1;
    func_003AB250(&menu->w03C, D_L39_002454F8, pool);
    func_003AAED0(&menu->w03C, 10.0f, 10.0f, 0.0f, 0.0f);
    func_003AB428((u8 *)&menu->w03C, archive_base + 0x7090, 0);
    menu->w03C.flag3A = 1;
    func_003AB250(&menu->w078, D_L39_00245508, pool);
    func_003AAED0(&menu->w078, 10.0f, 18.5f, 0.0f, 0.0f);
    func_003AB428((u8 *)&menu->w078, archive_base + 0x7090, 0);
    menu->w078.flag3A = 1;

    func_0011D534(menu->bufB4, 0, 0x18);
    func_003AB9F8(&menu->w0D0, D_L39_00245510, pool);
    func_003AAFF8(&menu->w0D0, 0.9f, 0.0f, 0.0f, 0.0f);
    func_L01_004CD398(&menu->w0D0, (s32)menu->bufB4);
    func_003AAED0(&menu->w0D0, 64.0f, 15.0f, 0.0f, 0.0f);
    func_003ABA80(&menu->w0D0, 0);
    func_003AB778(&menu->w110, D_L39_00245520, pool);
    func_003AAFF8(&menu->w110, 32.0f, 32.0f, 0.0f, 0.0f);
    func_003AAED0(&menu->w110, 20.0f, 15.0f, 0.0f, 0.0f);
    *(s32 *)func_L39_006010E0(&menu->w110) = 0x60F0F0B0;

    func_003AB250(&menu->w140, D_L39_00245530, pool);
    func_003AAED0(&menu->w140, 498.0f, 10.0f, 0.0f, 0.0f);
    func_003AB428((u8 *)&menu->w140, archive_base + 0x7090, 0);
    func_003AB250(&menu->w17C, D_L39_00245540, pool);
    func_003AAED0(&menu->w17C, 498.0f, 10.0f, 0.0f, 0.0f);
    func_003AB428((u8 *)&menu->w17C, archive_base + 0x7090, 0);

    func_0011D534(menu->buf1B8, 0, 0x18);
    func_003AB9F8(&menu->w1D0, D_L39_00245550, pool);
    func_003AAFF8(&menu->w1D0, 0.9f, 0.0f, 0.0f, 0.0f);
    func_L01_004CD398(&menu->w1D0, (s32)menu->buf1B8);
    func_003AAED0(&menu->w1D0, 440.0f, 15.0f, 0.0f, 0.0f);
    func_003ABA80(&menu->w1D0, 2);
    func_003AB778(&menu->w210, D_L39_00245560, pool);
    func_003AAFF8(&menu->w210, 32.0f, 32.0f, 0.0f, 0.0f);
    func_003AAED0(&menu->w210, 457.0f, 15.0f, 0.0f, 0.0f);
    func_003AB988((u8 *)&menu->w210, 0x7567, 0);

    if (pool != 0) {
        block = (f32 *)func_L01_00521C90(0x10, (s32)func_L39_00602190(pool));
        menu->f7E4 = block;
        block[1] = 0.0f;
        block[2] = 0.0f;
        block[3] = 0.0f;
        block[0] = 0.0f;
    }

    col = 0x1465B7;
    func_003AB250(&menu->w244, D_L39_00245570, pool);
    func_003AB428((u8 *)&menu->w244, archive_base + 0x7090, 0x29);
    func_003AAFF8(&menu->w244, 1.0f, 1.0f, 0.0f, 0.0f);
    func_003AAED0(&menu->w244, 125.0f, 208.0f, 0.0f, 0.0f);
    *(s32 *)func_L39_006010E0(&menu->w244) = col;
    func_003AAF90(&menu->w244, (s32)menu->f7E4);
    menu->w244.flag3A = 1;

    col = 0x2299DE;
    func_003AB250(&menu->w280, D_L39_00245580, pool);
    func_003AB428((u8 *)&menu->w280, archive_base + 0x7090, 0x25);
    func_003AAFF8(&menu->w280, 1.0f, 1.0f, 0.0f, 0.0f);
    func_003AAED0(&menu->w280, 125.0f, 208.0f, 0.0f, 0.0f);
    *(s32 *)func_L39_006010E0(&menu->w280) = col;
    func_003AAF90(&menu->w280, (s32)menu->f7E4);
    menu->w280.flag3A = 1;

    col = 0xFFFEED;
    func_003AB250(&menu->w628, D_L39_00245590, pool);
    func_003AB428((u8 *)&menu->w628, archive_base + 0x7090, 0x2A);
    func_003AAED0(&menu->w628, 125.0f, 208.0f, 0.0f, 0.0f);
    *(s32 *)func_L39_006010E0(&menu->w628) = col;
    func_003AAF00(&menu->w628, 0);
    menu->w628.flag3A = 1;

    col = 0x8000FFFF;
    func_003AB250(&menu->w49C, D_L39_002455A0, pool);
    func_003AB428((u8 *)&menu->w49C, archive_base + 0x7090, 0x27);
    func_003AAED0(&menu->w49C, 125.0f, 208.0f, 0.0f, 0.0f);
    *(s32 *)func_L39_006010E0(&menu->w49C) = col;
    func_003AAF90(&menu->w49C, (s32)menu->f7E4);
    menu->w49C.flag3A = 1;

    col = 0x80FFFF00;
    func_003AB250(&menu->w4D8, D_L39_002455B0, pool);
    func_003AB428((u8 *)&menu->w4D8, archive_base + 0x7090, 0x28);
    func_003AAED0(&menu->w4D8, 125.0f, 208.0f, 0.0f, 0.0f);
    *(s32 *)func_L39_006010E0(&menu->w4D8) = col;
    func_003AAF90(&menu->w4D8, (s32)menu->f7E4);
    menu->w4D8.flag3A = 1;

    col = 0x800000FF;
    func_003AB250(&menu->w514, D_L39_002455C0, pool);
    func_003AB428((u8 *)&menu->w514, archive_base + 0x7090, 0x26);
    func_003AAED0(&menu->w514, 125.0f, 208.0f, 0.0f, 0.0f);
    *(s32 *)func_L39_006010E0(&menu->w514) = col;
    func_003AAF90(&menu->w514, (s32)menu->f7E4);
    menu->w514.flag3A = 1;

    col = 0x800000FF;
    func_003AB250(&menu->w550, D_L39_002455D0, pool);
    func_003AB428((u8 *)&menu->w550, archive_base + 0x7090, 0x8B);
    func_003AAED0(&menu->w550, 52.0f, 281.0f, 0.0f, 0.0f);
    *(s32 *)func_L39_006010E0(&menu->w550) = col;
    func_003AAF90(&menu->w550, (s32)menu->f7E4);
    menu->w550.flag3A = 1;
    block = (f32 *)func_L39_006010D8(&menu->w550);
    *block = -*block;

    col = 0x800000FF;
    func_003AB250(&menu->w58C, D_L39_002455E8, pool);
    func_003AB428((u8 *)&menu->w58C, archive_base + 0x7090, 0x8A);
    func_003AAED0(&menu->w58C, 52.0f, 281.0f, 0.0f, 0.0f);
    *(s32 *)func_L39_006010E0(&menu->w58C) = col;
    func_003AAF90(&menu->w58C, (s32)menu->f7E4);
    menu->w58C.flag3A = 1;
    block = (f32 *)func_L39_006010D8(&menu->w58C);
    *block = -*block;

    func_003AB778(&menu->w5C8, D_L39_002455F8, pool);
    func_003AAFF8(&menu->w5C8, 32.0f, 32.0f, 0.0f, 0.0f);
    func_003AAED0(&menu->w5C8, 24.0f, 278.0f, 0.0f, 0.0f);
    func_003AB988((u8 *)&menu->w5C8, 0xED51, 0);
    func_003AAF00(&menu->w5C8, 0);
    *(s32 *)func_L39_006010E0(&menu->w5C8) = 0xF0F0B0;

    func_003AB778(&menu->w5F8, D_L39_00245608, pool);
    func_003AAFF8(&menu->w5F8, 32.0f, 32.0f, 0.0f, 0.0f);
    func_003AAED0(&menu->w5F8, 23.0f, 277.0f, 0.0f, 0.0f);
    func_003AB988((u8 *)&menu->w5F8, 0xED56, 0);
    func_003AAF00(&menu->w5F8, 0);
    *(s32 *)func_L39_006010E0(&menu->w5F8) = 0xF0F0B0;

    {
    s32 i;
    for (i = 0; i < 8; i++) {
        col = 0x1465B7;
        func_00120048(buf, D_L39_00245618, i);
        func_003AB250(&menu->items[i], buf, pool);
        func_003AB428((u8 *)&menu->items[i], archive_base + 0x7090, i + 3);
        func_003AAFF8(&menu->items[i], 1.0f, 1.0f, 0.0f, 0.0f);
        func_003AAED0(&menu->items[i], 125.0f, 208.0f, 0.0f, 0.0f);
        func_003AAF90(&menu->items[i], (s32)menu->f7E4);
        menu->items[i].flag3A = 1;
        *(s32 *)func_L39_006010E0(&menu->items[i]) = col;

        col = 0xF0F0B0;
        func_00120048(buf, D_L39_00245628, i);
        func_003AB778(&menu->rings[i], buf, pool);
        func_003AAF00(&menu->rings[i], 0);
        angle = func_0038DAB8((f32)i * 2.0f * 3.1415927f * 0.125f - 3.1415927f, 1.5707964f);
        x = (f32)(D_L39_00245648 + D_L39_00245634 + (s32)(D_L39_0024563C * func_0038D098(angle) * D_L39_00245640));
        y = (f32)(D_L39_0024564C + D_L39_00245638 + (s32)(D_L39_0024563C * func_0038D0B0(angle) * D_L39_00245644));
        func_003AAED0(&menu->rings[i], x, y, 0.0f, 0.0f);
        func_003AAFF8(&menu->rings[i], 32.0f, 32.0f, 0.0f, 0.0f);
        *(s32 *)func_L39_006010E0(&menu->rings[i]) = col;
    }
    }

    {
        s32 *q = (s32 *)func_L39_006010E0(&menu->w5C8);
        *q = (*q & 0xFF000000) | 0x1465B7;
    }
    {
        s32 *q = (s32 *)func_L39_006010E0(&menu->w5F8);
        *q = (*q & 0xFF000000) | 0x1465B7;
    }

    for (j = 0; j < 8; j++) {
        angle = func_0038DAB8((f32)j * 2.0f * 3.1415927f * 0.125f - 3.1415927f, 1.5707964f);
        x = (f32)(D_L39_00245664 + D_L39_00245650 + (s32)(D_L39_00245658 * func_0038D098(angle) * D_L39_0024565C));
        y = (f32)(D_L39_00245668 + D_L39_00245654 + (s32)(D_L39_00245658 * func_0038D0B0(angle) * D_L39_00245660));
        func_003AAED0(&menu->rings[j], x, y, 0.0f, 0.0f);
        func_003AAFF8(&menu->rings[j], 32.0f, 32.0f, 0.0f, 0.0f);
        {
            s32 *q = (s32 *)func_L39_006010E0(&menu->rings[j]);
            *q = (*q & 0xFF000000) | (D_L39_0024566C & 0xFFFFFF);
        }
    }

    for (j = 1; j < 8; j++) {
        func_003AAF20(&menu->items[j], func_L39_006010D8(&menu->items[0]));
        func_003AAF20(&menu->rings[j], func_L39_006010D8(&menu->rings[0]));
    }
    func_003AAF20(&menu->w244, func_L39_006010D8(&menu->items[0]));

    ((Init_003AD7D8)func_003AD428)(&menu->fx7E8, pool);
    func_003AD588(&menu->fx7E8, 3);
    *(u32 *)&fcf = 0x442D00;
    func_003AD538((S_3A7F90_006044E0 *)&menu->fx7E8, 0, 0.0f, fcf, 0.0f, 0.0f, 0.0f);
    *(u32 *)&fcf = 0x331465B7;
    func_003AD538((S_3A7F90_006044E0 *)&menu->fx7E8, 1, 0.3f, fcf, 0.0f, 0.0f, 0.0f);
    *(u32 *)&fcf = 0x331465B7;
    func_003AD538((S_3A7F90_006044E0 *)&menu->fx7E8, 2, 1.0f, fcf, 0.0f, 0.0f, 0.0f);
    func_003AD570((V_7FC8_006044E0 *)&menu->fx7E8, 1, 0.0f, 2.0f);
    func_L01_004CF390(&menu->fx7E8, (s32)func_L39_006010E0(&menu->items[0]));
    func_003AD5D0(&menu->fx7E8, 0);
    func_003AD520(&menu->fx7E8, (s32)&menu->fB1C);
    func_003AD590((u8 *)&menu->fx7E8, -1);
    func_003AD5D8(&menu->fx7E8, D_001A5810_006044E0[0] ? 1.0f : 0.8333333f);
    func_003AD528(&menu->fx7E8, 0);

    ((Init_003AD7D8)func_003AD428)(&menu->fx870, pool);
    func_003AD588(&menu->fx870, 3);
    func_003AD538((S_3A7F90_006044E0 *)&menu->fx870, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    func_003AD538((S_3A7F90_006044E0 *)&menu->fx870, 1, 0.3f, 1.0f, 1.0f, 0.0f, 0.0f);
    func_003AD538((S_3A7F90_006044E0 *)&menu->fx870, 2, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    func_L01_004CF390(&menu->fx870, func_L39_006010D8(&menu->items[0]));
    func_003AD5D0(&menu->fx870, 0);
    func_003AD520(&menu->fx870, (s32)&menu->fB18);
    func_003AD590((u8 *)&menu->fx870, -1);
    func_003AD5D8(&menu->fx870, D_001A5810_006044E0[0] ? 1.0f : 0.8333333f);
    func_003AD528(&menu->fx870, 0);

    ((Init_003AD7D8)func_003AD428)(&menu->fxA08, pool);
    func_003AD588(&menu->fxA08, 3);
    *(u32 *)&fcf = 0xF0F0B0;
    func_003AD538((S_3A7F90_006044E0 *)&menu->fxA08, 0, 0.0f, fcf, 0.0f, 0.0f, 0.0f);
    *(u32 *)&fcf = 0xF0F0B0;
    func_003AD538((S_3A7F90_006044E0 *)&menu->fxA08, 1, 0.5f, fcf, 0.0f, 0.0f, 0.0f);
    func_003AD570((V_7FC8_006044E0 *)&menu->fxA08, 0, 0.0f, 0.0f);
    *(u32 *)&fcf = 0x80FFFFFF;
    func_003AD538((S_3A7F90_006044E0 *)&menu->fxA08, 2, 1.0f, fcf, 0.0f, 0.0f, 0.0f);
    func_003AD570((V_7FC8_006044E0 *)&menu->fxA08, 1, 0.0f, 0.0f);
    func_L01_004CF390(&menu->fxA08, (s32)func_L39_006010E0(&menu->rings[0]));
    func_003AD5D0(&menu->fxA08, 0);
    func_003AD520(&menu->fxA08, (s32)&menu->fB1C);
    func_003AD590((u8 *)&menu->fxA08, -1);
    func_003AD5D8(&menu->fxA08, D_001A5810_006044E0[0] ? 1.0f : 0.8333333f);
    func_003AD528(&menu->fxA08, 0);

    ((Init_003AD7D8)func_003AD428)(&menu->fx8F8, pool);
    func_003AD588(&menu->fx8F8, 3);
    *(u32 *)&fcf = 0xF0C070;
    func_003AD538((S_3A7F90_006044E0 *)&menu->fx8F8, 0, 0.0f, fcf, 0.0f, 0.0f, 0.0f);
    *(u32 *)&fcf = 0x332299DE;
    func_003AD538((S_3A7F90_006044E0 *)&menu->fx8F8, 1, 0.3f, fcf, 0.0f, 0.0f, 0.0f);
    *(u32 *)&fcf = 0x332299DE;
    func_003AD538((S_3A7F90_006044E0 *)&menu->fx8F8, 2, 1.0f, fcf, 0.0f, 0.0f, 0.0f);
    func_003AD570((V_7FC8_006044E0 *)&menu->fx8F8, 1, 0.0f, 3.0f);
    func_L01_004CF390(&menu->fx8F8, (s32)func_L39_006010E0(&menu->w280));
    func_003AD5D0(&menu->fx8F8, 0);
    func_003AD520(&menu->fx8F8, (s32)&menu->fB1C);
    func_003AD590((u8 *)&menu->fx8F8, -1);
    func_003AD5D8(&menu->fx8F8, D_001A5810_006044E0[0] ? 1.0f : 0.8333333f);
    func_003AD528(&menu->fx8F8, 0);

    ((Init_003AD7D8)func_003AD428)(&menu->fx980, pool);
    func_003AD588(&menu->fx980, 3);
    func_003AD538((S_3A7F90_006044E0 *)&menu->fx980, 0, 0.0f, 1.2f, 1.2f, 0.0f, 0.0f);
    func_003AD538((S_3A7F90_006044E0 *)&menu->fx980, 1, 0.3f, 1.0f, 1.0f, 0.0f, 0.0f);
    func_003AD538((S_3A7F90_006044E0 *)&menu->fx980, 2, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    func_L01_004CF390(&menu->fx980, func_L39_006010D8(&menu->w280));
    func_003AD5D0(&menu->fx980, 0);
    func_003AD520(&menu->fx980, (s32)&menu->fB18);
    func_003AD590((u8 *)&menu->fx980, -1);
    func_003AD5D8(&menu->fx980, D_001A5810_006044E0[0] ? 1.0f : 0.8333333f);
    func_003AD528(&menu->fx980, 0);

    ((Init_003AD7D8)func_003AD428)(&menu->fxA90, pool);
    func_003AD588(&menu->fxA90, 3);
    func_003AD538((S_3A7F90_006044E0 *)&menu->fxA90, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    func_003AD538((S_3A7F90_006044E0 *)&menu->fxA90, 1, 0.01f, 1.0f, 1.0f, 0.0f, 0.0f);
    func_003AD538((S_3A7F90_006044E0 *)&menu->fxA90, 2, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    func_L01_004CF390(&menu->fxA90, (s32)menu->f7E4);
    func_003AD5D0(&menu->fxA90, 0);
    func_003AD520(&menu->fxA90, (s32)&menu->fB18);
    func_003AD590((u8 *)&menu->fxA90, -1);
    func_003AD5D8(&menu->fxA90, D_001A5810_006044E0[0] ? 1.0f : 0.8333333f);
    func_003AD528(&menu->fxA90, 0);

    menu->fB28 = 0;
    menu->fB2C = -1;
    menu->fB30 = 0;
    menu->fB34 = -1;
    menu->fB38 = 0;
    menu->fB3C = -1;
}
/* localdecomp:end func_L39_006044E0 */
