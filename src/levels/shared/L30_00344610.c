#include "common.h"

/* localdecomp:start func_L30_00344610 */
typedef struct {
    u8 pad0[0x160];
    f32 progress;
    u8 pad164[0x17C - 0x164];
    s32 f17C;
    s32 timer;
    u8 pad184[0x18C - 0x184];
    s32 f18C;
    s32 f190;
    u8 pad194[0x1A4 - 0x194];
    f32 f1A4;
    f32 f1A8;
} S_00344610;

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[2];
    u8 b23;
    u8 *p24;
    u8 pad28[0x34 - 0x28];
    u16 h34;
    u8 pad36[0x68 - 0x36];
    S_00344610 *p68;
    u8 pad6C[0x98 - 0x6C];
    s32 f98;
    u8 pad9C[0xAA - 0x9C];
    s16 hAA;
} M_00344610;

typedef struct {
    s16 x;
    s16 y;
} P_00344610;

__asm__(".extern D_L30_001DCEC8, 4");
extern f32 D_L30_001DCEC8;
__asm__(".extern D_L30_001DCF10, 4");
extern s32 D_L30_001DCF10;
__asm__(".extern D_L30_001DCF0C, 4");
extern s32 D_L30_001DCF0C;
__asm__(".extern D_L30_001DCF08, 4");
extern s32 D_L30_001DCF08;
__asm__(".extern D_L30_001DCEB4, 2");
extern u16 D_L30_001DCEB4;
extern s32 D_L30_001DF2C0;
extern P_00344610 D_L30_001E1128;
extern u8 D_001A4BE0[];

extern f32 func_0038DB48(f32);
extern f32 func_0038D098(f32);
extern s32 func_0038DBD8(s32, s32, f32);
extern void func_L01_0043B9E8(void *, s32, s32, s32);
extern s32 func_L01_004561B8(void *);
extern void func_003A52A0(s32, s32, void *);
extern f32 func_L03_0034B148(s32, s32, f32);
extern s32 func_0038CAD0(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L30_0034C8A8(void *, void *);
extern void func_L01_00404A10(void *, void *);
extern void func_L30_00345BD0(void);
extern void func_L01_004AA7E8(void *, s32);

/* Update of a disappearing platform. It pulses its tint and cycles: full size until the hero
   stands on it (state 4), a warning delay (5), shrinking away (2), gone with no collision (3),
   then growing back (1). */
void func_L30_00344610(M_00344610 *moby) {
    S_00344610 *pvars;
    s32 pulse_period;
    s32 color;
    f32 scale;
    u8 *hero;

    moby->b23 = D_L30_001DCEC8;
    pulse_period = D_L30_001DCF10;
    pvars = moby->p68;
    color = func_0038DBD8(D_L30_001DCF0C, D_L30_001DCF08,
                      func_0038D098(func_0038DB48((f32)(D_L30_001DF2C0 % pulse_period) * 6.2831855f / (f32)pulse_period)) * 0.5f + 0.5f);
    func_L01_0043B9E8(moby, color & 0xFF, (color >> 8) & 0xFF, (color >> 16) & 0xFF);

    switch (moby->state) {
    case 1:
        if (func_L01_004561B8(moby)) {
            if (moby->hAA == 0x1AED) {
                func_003A52A0(0, 0, moby);
            }
            pvars->timer = pvars->f190;
            moby->h34 &= ~0x41;
            moby->h34 |= *(u16 *)(moby->p24 + 0x44) & 0x1000;
            moby->f98 = *(s32 *)(moby->p24 + 0x10);
        }
        pvars->progress = func_L03_0034B148(pvars->f190 - pvars->timer, pvars->f190, 0.0f);
        pvars->f1A8 = pvars->f1A4 = 1.0f - pvars->progress;
        if (func_0038CAD0(&pvars->timer)) {
            func_L01_004450F0(moby, 4, -1);
        } else {
            if (pvars->timer == pvars->f190 - 1) {
                D_L30_001E1128.x = (u16)pvars->timer + D_L30_001DCEB4;
                D_L30_001E1128.y = (u16)pvars->timer + D_L30_001DCEB4;
                func_L30_0034C8A8(&D_L30_001E1128, moby);
            }
            func_L01_00404A10(func_L30_00345BD0, moby);
        }
        break;
    case 2:
        if (func_L01_004561B8(moby)) {
            pvars->timer = pvars->f190;
            if (moby->hAA == 0x1AED) {
                func_003A52A0(1, 0, moby);
            }
        }
        scale = func_L03_0034B148(pvars->f190 - pvars->timer, pvars->f190, 0.0f);
        pvars->progress = scale;
        pvars->f1A4 = scale;
        pvars->f1A8 = scale;
        if (func_0038CAD0(&pvars->timer)) {
            func_L01_004450F0(moby, 3, -1);
        } else {
            if (pvars->timer == pvars->f190 - 1) {
                D_L30_001E1128.x = (u16)pvars->timer + D_L30_001DCEB4;
                D_L30_001E1128.y = (u16)pvars->timer + D_L30_001DCEB4;
                func_L30_0034C8A8(&D_L30_001E1128, moby);
            }
            func_L01_00404A10(func_L30_00345BD0, moby);
        }
        break;
    case 3:
        if (func_L01_004561B8(moby)) {
            pvars->f1A4 = 0.0f;
            pvars->timer = pvars->f17C;
            pvars->f1A8 = 0.0f;
            moby->f98 = 0;
            moby->h34 = (moby->h34 | 0x41) & ~0x1000;
            func_L01_004AA7E8(moby, 1);
        }
        pvars->progress = func_L03_0034B148(pvars->f17C - pvars->timer, pvars->f17C, 0.0f);
        if (func_0038CAD0(&pvars->timer)) {
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    case 4:
        if (func_L01_004561B8(moby)) {
            pvars->f1A4 = 1.0f;
            pvars->f1A8 = 1.0f;
        }
        hero = D_001A4BE0;
        if (*(s16 *)(hero + 0x36E) == 0 && *(void **)(hero + 0x35C) == moby) {
            if (moby->hAA == 0x1AED) {
                func_003A52A0(2, 0, moby);
            }
            func_L01_004450F0(moby, 5, -1);
        }
        break;
    case 5:
        if (func_L01_004561B8(moby)) {
            pvars->timer = pvars->f18C;
        }
        pvars->progress = func_L03_0034B148(pvars->f18C - pvars->timer, pvars->f18C, 0.0f);
        if (func_0038CAD0(&pvars->timer)) {
            func_L01_004450F0(moby, 2, -1);
        }
        break;
    }
}
/* localdecomp:end func_L30_00344610 */
