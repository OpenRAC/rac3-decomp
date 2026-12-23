/* NTSC-U counterpart of func_L03_0032CBD8 (src/levels/03_starship_phoenix/L03_0032C918.c). */
#include "common.h"

typedef struct S_Foo_0032D228 {
    u8 pad0[0xF2];
    u16 f2;
    u8 f4;
    u8 pad1[0x108 - 0xF5];
    s32 f108;
} S_Foo_0032D228;

typedef struct S_0032D598 {
    u8 pad[0xB4];
    s32 cnt[16];
} S_0032D598;

typedef struct { u8 pad0[0x30]; u8 b30[0x40]; u8 b70[0x10]; } Ent_32CF78;
typedef struct { u8 pad0[0x68]; struct { u8 pad[0xD0]; s32 idx; } *p68; } Obj_32CF78;

/* declared by functions of L03_0032C3A8.c, which this file was cut from */
extern void *D_001DD104_sda;

typedef struct S_0032C918 {
    char pad0[0x20];
    u8 f20;
    char pad1[0x68 - 0x21];
    struct S_0032C918b *p;
} S_0032C918;
typedef struct S_0032C918b {
    s32 pad0[0xC];
    struct { s32 a; s32 b; } a30[4];
    s32 a50[4];
    char pad1[0xA8 - 0x60];
    s32 aA8[3];
    s32 pB4[1];
    char pad2[0xC4 - 0xB8];
    s32 fC4;
    char pad3[0xDC - 0xC8];
    s32 fDC;
    s32 aE0[2];
    s32 fE8;
    s32 fEC;
    char pad4[0xF5 - 0xF0];
    u8 fF5;
    char pad5[0xFE - 0xF6];
    u8 fFE;
    char pad6[0x104 - 0xFF];
    s32 f104;
} S_0032C918b;
extern u8 D_001BBB30[];
extern u8 *D_L03_001DF99C;
extern s32 D_L03_001DF9D8;
extern void *D_001DD104_sda;
extern s32 D_001DCF18_sda[1];
extern int D_L03_0021C620[];
extern u8 D_001426E0[];
extern s32 D_00142848[];
extern char D_001A4C60[];
void func_L03_0032F520(void);
void *func_L03_0032F6A8(void *);
void func_L03_0032EC38(int);
void func_L03_0032CED0(void *);
s32 func_L01_0044C078(void *, s32);
void func_L01_004450F0(void *, s32, s32);


/* localdecomp:start func_L03_0032C530 */
typedef struct S_0032CBD8 { u8 p0[0x1200]; s32 f1200; u8 p1[0x24]; s32 f1228; u8 p2[0x25CC-0x122C]; s32 f25CC; u8 p3[0x2824-0x25D0]; f32 f2824; u8 p4[0x28C9-0x2828]; u8 f28C9; } S_0032CBD8;
extern S_0032CBD8 D_001A4BE0;
__asm__(".extern D_001A4BE0, 16");
extern u8 D_L03_002AE550[];
extern s32 D_001D4C38_sda;
__asm__(".extern D_001D4C38_sda, 4");
extern s32 D_L03_001D7C20;
__asm__(".extern D_L03_001D7C20, 16");
extern s32 D_L03_001DFB18;
__asm__(".extern D_L03_001DFB18, 16");
void func_L03_0032C790(void *a);
s32 func_L01_004A72A8(s32 a, s32 b, void *c, s32 d);
void func_L03_0032FCB0(u8 *a);
s32 func_00388398(void *a);
void func_L03_0032CB68(u8 *a);
void func_L01_0044F2E8(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);
void func_L01_00449AE8(s32 a);
s32 func_L03_0032DA18(void *a, s32 b);
void func_L01_00402498(void *a, void *b);
void func_L03_00330100(void *a);
s32 func_L03_0032EF90(void *a);
void func_L01_00410098(void);

void func_L03_0032C530(u8 *arg0) {
    u8 *s3 = *(u8 **)(arg0 + 0x68);
    s32 v, q, r;
    func_L03_0032C790(arg0);
    if ((u8)(arg0[0x20] - 5) < 4) {
        v = *(s32 *)(s3 + 0xEC);
        if (v != -1) {
            q = v / 60;
            r = v % 60;
            if (r == 0) {
                if (q == 5) func_L01_004A72A8(2, 0, arg0, 0x1936);
                else if (q == 4) func_L01_004A72A8(3, 0, arg0, 0x1936);
                else if (q == 3) func_L01_004A72A8(4, 0, arg0, 0x1936);
                else if (q == 2) func_L01_004A72A8(5, 0, arg0, 0x1936);
                else if (q == 1) func_L01_004A72A8(6, 0, arg0, 0x1936);
                func_L03_0032FCB0(arg0);
            }
            if (func_00388398(s3 + 0xEC)) {
                *(s32 *)(s3 + 0x104) = func_L01_004A72A8(6, 0, arg0, 0x1936);
                *(s32 *)(s3 + 0xEC) = 0x14;
                func_L03_0032CB68(arg0);
            }
        }
    }
    if ((u8)(arg0[0x20] - 4) < 5) {

        u8 *t = D_L03_002AE550 + s3[0xF1] * 0x28;
        if (*(s32 *)(t + 0x18) != -1) {
            func_L01_0044F2E8(0, 5, 0, 1, 0, 0, 0);
            if (D_001A4BE0.f1200 == 0 || D_001A4BE0.f1228 != *(s32 *)(t + 0x18)) {
                func_L01_00449AE8(*(s32 *)(t + 0x18));
                D_001A4BE0.f28C9 = 0;
            } else {
                D_001A4BE0.f28C9 = 1;
            }
            if (func_L03_0032DA18(arg0, *(s32 *)(t + 0x18))) func_L03_0032CB68(arg0);
        }
        D_001A4BE0.f2824 = 25.0f;
    }
    if (arg0[0x20] >= 2) func_L01_00402498(func_L03_00330100, arg0);
    if (func_L03_0032EF90(arg0)) {
        s32 w = D_001D4C38_sda;
        if (s3[0xF1] < 9) D_L03_001D7C20 = s3[0xF1]; else D_L03_001D7C20 = 9;
        D_L03_001DFB18 = w;
    }
    if (D_001A4BE0.f25CC == 0x14 && s3[0xF5] == 0) {
        s3[0xF5] = 1;
        func_L01_00410098();
    }
}
/* localdecomp:end func_L03_0032C530 */
