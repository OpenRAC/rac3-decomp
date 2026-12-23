#include "common.h"

/* declared by functions of L04_003D0968.c, which this file was cut from */
typedef void (*Fn_003CF2A0)(u8 *);
extern Fn_003CF2A0 *func_L01_0043B548(s32, s32);

/* localdecomp:start func_L04_003D3018 */
typedef void (*Fn_003D3018)(u8 *);

typedef struct {
    u8 pad0[0x30];
    f32 f30;
    s16 h34;
    u8 pad36[0x44 - 0x36];
    u8 b44;
    u8 pad45[0x70 - 0x45];
    s32 w70;
    u8 pad74[0x7E - 0x74];
    u8 b7E;
    u8 pad7F;
    u8 b80;
    u8 pad81[0x84 - 0x81];
    s32 w84;
    s32 w88;
    f32 f8C;
    s32 w90;
    s32 w94;
    s32 w98;
    f32 f9C;
    s32 wA0;
    s32 wA4;
    s32 wA8;
    u8 padAC[0xB8 - 0xAC];
    f32 fB8;
    u8 padBC[0xC8 - 0xBC];
    s32 wC8;
    u8 padCC[0xD0 - 0xCC];
    s32 wD0;
    s32 wD4;
} P_003D3018;

extern u8 *D_001A30F4 __attribute__((section(".data")));
extern s32 D_001D545C_003D3018;
__asm__(".extern D_001D545C_003D3018, 16");
extern u8 D_0014275B[];
extern f32 D_L04_001DA8B8;
__asm__(".extern D_L04_001DA8B8, 4");
extern f32 D_L04_001DA8B0;
__asm__(".extern D_L04_001DA8B0, 4");
extern f32 D_L04_002F1F70[];
extern f32 D_L04_002F1D90[];
extern f32 func_00382538(void);
extern s32 func_L01_0041A4F0(void);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_00456230(void *, s32);

/* Sets up a mountable object (probably a turret): default health 50 and a byte at +0x44 of 9,
   both scaled in challenge mode, then picks its starting state. If pvar +0x70 is positive, hands
   over to class 0x19E1's handler instead. */
void func_L04_003D3018(u8 *moby, P_003D3018 *pvars) {
    s32 scaled_value;

    moby[0xBC] = 0;
    pvars->fB8 = *(f32 *)(moby + 0x18);
    pvars->wC8 = -1;
    pvars->f8C = 1.0f;
    pvars->wA0 = 0;
    pvars->w94 = 0;
    pvars->w98 = 0;
    pvars->wA4 = 0;
    pvars->wA8 = 0;
    pvars->w88 = 0;
    pvars->wD4 = 0;
    D_001A30F4 = moby;
    pvars->f9C = func_00382538();
    if (pvars->h34 == 0) {
        pvars->h34 = 50;
        if (func_L01_0041A4F0() != 0) {
            pvars->h34 = pvars->h34 * ((D_001D545C_003D3018 == 7 && D_0014275B[0] != 0) ? D_L04_001DA8B8 : D_L04_002F1F70[D_001D545C_003D3018]);
        }
    }
    pvars->f30 = pvars->h34;
    if (pvars->b44 == 0) {
        pvars->b44 = 9;
        if (func_L01_0041A4F0() != 0) {
            scaled_value = pvars->b44 * ((D_001D545C_003D3018 == 7 && D_0014275B[0] != 0) ? D_L04_001DA8B0 : D_L04_002F1D90[D_001D545C_003D3018]);
            if (scaled_value > 255) {
                scaled_value = 255;
            }
            pvars->b44 = scaled_value;
        }
    }
    pvars->w84 = 0;
    pvars->w90 = 0;
    func_L01_004450F0(moby, 1, -1);
    func_L01_00456230(moby, 0);
    if (pvars->w70 > 0) {
        Fn_003CF2A0 *handlers = func_L01_0043B548(6625, 108);
        pvars->w70 = -1;
        pvars->b7E = 4;
        (*handlers)(moby);
    } else if (pvars->b80 != 0) {
        func_L01_004450F0(moby, 5, -1);
    } else if (pvars->wD0 != -1) {
        func_L01_004450F0(moby, 3, -1);
    }
}
/* localdecomp:end func_L04_003D3018 */
