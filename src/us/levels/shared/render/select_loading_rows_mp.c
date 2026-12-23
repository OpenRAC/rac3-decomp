/* NTSC-U counterpart of func_L39_006787B0 (src/levels/shared/L39_00677F28.c). */
#include "common.h"
typedef struct {
    u8 pad0[0xC];
    s32 f0C;
    s32 f10;
    s32 f14;
    u8 pad18[8];
    f32 f20;
    f32 f24;
    s32 f28;
    u8 pad2C[4];
    f32 f30;
    f32 f34;
    f32 f38;
    u8 pad3C[4];
    char s40[0x20];
    char s60[0x20];
    char s80[0x20];
    char sA0[0x20];
    char sC0[0x20];
    char sE0[0x20];
    char s100[0x20];
    char s120[0x20];
    char s140[0x20];
    char s160[0x20];
    char s180[0x20];
    char s1A0[0x20];
    char s1C0[0x20];
    char s1E0[0x20];
    char s200[0x20];
    char s220[0x20];
    char s240[0x21];
    char s261[0x20];
    char s281[0x20];
    char s2A1[0x20];
    char s2C1[0x20];
    char s2E1[0x20];
    char s301[0x20];
    char s321[0x20];
    char s341[0x20];
    char s361[0x20];
    char s381[0x20];
    char s3A1[0x20];
    char s3C1[0x20];
    char s3E1[0x20];
    char s401[0x20];
    char s421[0x20];
    u8 pad441[0x160];
    char s5A1[0x20];
    u8 pad5C1[0xE3];
    s32 f6A4;
    s32 f6A8;
    u8 f6AC;
    u8 f6AD;
    u8 f6AE;
    u8 f6AF;
    u8 f6B0;
    u8 f6B1;
    u8 f6B2;
    u8 f6B3;
} G_00677FD8;
extern G_00677FD8 D_L39_00352DE0;
extern void func_L39_00675DC8(void);


/* localdecomp:start func_L39_00675DC8 */
#include "vu0.h"
typedef struct {
    u8 b0, b1, b2, b3, b4, b5, b6, b7, b8, b9, bA;
    u8 pad[0x6A4 - 0xB];
    s32 f6A4;
} T_006787B0;
typedef struct {
    u8 pad0[0x180];
    s32 f180;
    s8 s184[4];
    s8 s188;
    u8 pad189[6];
    s8 s18F;
    u8 pad190[4];
    s8 s194;
    u8 pad195[5];
    s8 s19A;
    s8 s19B;
    s8 s19C;
    u8 pad19D[2];
    u8 u19F;
} O_006787B0;
extern O_006787B0 *D_L39_002417C0;
__asm__(".extern D_L39_002417C0, 16");

void func_L39_00675DC8(void) {
    O_006787B0 *o = D_L39_002417C0;
    switch (o->f180) {
    case 0: {
        T_006787B0 *t;
        *(u8 *)&D_L39_00352DE0 = 0;
        t = (T_006787B0 *)&D_L39_00352DE0;
        t->b1 = 0;
        t->b2 = 1;
        t->b3 = t->f6A4 == 0;
        t->b4 = o->u19F != 0;
        t->b5 = o->s188 != 0;
        t->b6 = o->s18F != 0;
        t->b7 = o->s194 != 0;
        t->b8 = o->s19B == 0;
        t->b9 = o->s19A == 0;
        t->bA = o->s19C == 0;
        break;
    }
    case 1: {
        T_006787B0 *t;
        *(u8 *)&D_L39_00352DE0 = 0;
        t = (T_006787B0 *)&D_L39_00352DE0;
        t->b1 = 0;
        t->b2 = 0;
        t->b3 = t->f6A4 == 0;
        t->b4 = o->u19F != 0;
        t->b5 = o->s188 != 0;
        t->b6 = o->s18F != 0;
        t->b7 = o->s194 == 0;
        t->b8 = o->s19B == 0;
        t->b9 = o->s19A == 0;
        t->bA = o->s19C == 0;
        break;
    }
    case 2: {
        T_006787B0 *t;
        *(u8 *)&D_L39_00352DE0 = 0;
        t = (T_006787B0 *)&D_L39_00352DE0;
        t->b1 = 0;
        t->b2 = 0;
        t->b3 = t->f6A4 == 0;
        t->b4 = o->u19F != 0;
        t->b5 = o->s188 != 0;
        t->b6 = o->s18F == 0;
        t->b7 = o->s194 == 0;
        t->b8 = o->s19B == 0;
        t->b9 = o->s19A == 0;
        t->bA = o->s19C == 0;
        break;
    }
    }
}
/* localdecomp:end func_L39_00675DC8 */
