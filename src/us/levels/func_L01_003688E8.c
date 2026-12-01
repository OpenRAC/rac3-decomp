/* NTSC-U counterpart of func_L01_00369700 (src/levels/shared/L01_00363E68.c). */
#include "common.h"
#include "vu0.h"
#include "vu0.h"
extern u8 D_001425C0[];
typedef int s128 __attribute__((mode(TI)));
extern void func_003886E8(s128 *, s128 *, f32);
#include "vu0.h"
extern void fe_func_003A4F28(s32);
#define slot_free_00366400(self, h) { \
    if ((h) != -1 && *(u8 **)(slot_00366400(h) + 0xDC) == (self) && slot_00366400(h)[0xD0] != 0) { \
        fe_func_003A4F28(h); \
    } \
    (h) = -1; \
}
#define slot_bad_00366400(self, h) ((h) == -1 || *(u8 **)(slot_00366400(h) + 0xDC) != (self) || slot_00366400(h)[0xD0] == 0)
#include "vu0.h"
typedef struct {
    u8 pad[0x1200];
    u8 *p1200;
    u8 pad2[0x24];
    s32 mode1228;
} State_00366240;
extern State_00366240 D_001A4BE0;
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern void func_00388830(void *, void *, f32);
#include "vu0.h"
extern void func_003886E8(s128 *, s128 *, f32);
#include "vu0.h"
extern void func_00388830(void *, void *, f32);
extern s32 func_00388398(void *);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"


/* localdecomp:start func_L01_003688E8 */
#include "vu0.h"
typedef struct { u8 pad0; u8 kind; u8 pad2[0xEE]; } Row_00369700;
typedef struct { u8 pad0[0x1A4]; u8 *table; } Table_00369700;
extern s32 D_L01_001E1D90;
extern u16 D_001A8BB0[];
extern u8 D_001425C0[];
extern Row_00369700 D_L01_002C5640[];
__asm__(".extern D_L01_001DD830, 4");
extern s128 D_L01_001DD830[] __attribute__((section(".sdata")));

extern s32 D_L01_001D6694;
extern u8 *D_001D52FC;
extern s128 D_L01_001E2A60[];
extern Table_00369700 D_L01_00221118;
extern u8 D_L01_001D66B0[] __attribute__((section(".sdata")));
typedef struct {
    u8 p0[0x80];
    s128 x80;
    u8 p90[0x1210 - 0x90];
    s32 x1210;
    u8 p1214[0x1220 - 0x1214];
    s32 x1220;
    u8 p1224[0x16B0 - 0x1224];
    s32 x16B0;
    u8 p16B4[0x25C0 - 0x16B4];
    u8 *x25C0;
    s32 x25C4;
    u8 p25C8[0x25ED - 0x25C8];
    u8 x25ED;
    u8 p25EE[0x2874 - 0x25EE];
    s16 x2874;
} H_00369700;
#define H369700 (*(H_00369700 *)&D_001A4BE0)
/* The speed is the y component of the offset vector D_L01_001DD830. */
void func_L01_003688E8(u8 *moby) {
    extern s32 func_L01_004C7670(u8 *);
    extern void func_L01_00417F60(s32, s32);
    extern void func_L01_004FC518_003688E8(s32, s32);
    extern void func_003888C8(void *, void *, void *);
    extern s32 func_00388398(void *);
    extern void func_L01_00441E00(u8 *, s32, s32, s32, s32);
    extern s32 func_L01_0050D8F8(s32, s32);
    extern s32 func_0039FE80(s32, s32, u8 *);
    extern void func_L01_004E6A08(s32);
    extern void func_003BE4F0(u8 *, s32, s32, s32);
    extern void func_L01_00369D80_00369700(void *, void *, void *) __asm__("func_L01_00368F58");
    extern void func_L01_00368FE8(u8 *, void *, void *);
    extern void func_L01_004E6CB0(void);
    extern s32 func_L01_0050DA08(s32);
    extern s32 func_0037E208(s32, s32);
    extern u8 *func_L01_0046DCB8(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
    extern void func_L01_004C41E8(void *, void *);
    extern f32 func_0037E250(f32, f32);
    extern void func_00388830(void *, void *, f32);
    extern s32 func_0013D3E0(void);
    extern void func_L01_00463938(void *, void *, s32, f32, f32);
    Row_00369700 *row;
    s128 pos;
    s128 direction;
    u8 *vars = *(u8 **)(moby + 0x68);
    func_L01_004C7670(moby);
    if (moby[0x20] == 0) {
        *(s32 *)vars = 0;
        moby[0x20] = 1;
        *(s32 *)(vars + 12) = 0;
        D_L01_001E1D90 = 1;
        *(s32 *)(vars + 24) = 30;
    }
    if (D_001A8BB0[0] == 0 && (&D_L01_002C5640[D_001425C0[0x37]])->kind == 0) func_L01_00417F60(0x1517, 0x122);
    if (H369700.x25C4 == 1) func_L01_004FC518_003688E8(29, 1);
    func_003888C8(&pos, D_L01_001DD830, moby + 0xC0);
    vec_add_ab(&pos, &pos, moby + 0x10);
    row = &D_L01_002C5640[D_001425C0[0x37]];
    if (row->kind >= 3) *(s16 *)(moby + 0x7C) = 7;
    if ((&D_L01_002C5640[D_001425C0[0x37]])->kind == 2) *(s16 *)(moby + 0x7C) = 3;
    else if ((&D_L01_002C5640[D_001425C0[0x37]])->kind == 1) *(s16 *)(moby + 0x7C) = 1;
    if ((&D_L01_002C5640[D_001425C0[0x37]])->kind != 0) ((f32 *)D_L01_001DD830)[1] = -0.8199999928474426f;
    else ((f32 *)D_L01_001DD830)[1] = -0.75f;
    func_00388398(vars);
    if (moby[0x42] == moby[0x43] && (moby[0x60] & 2)) func_L01_00441E00(moby, 1, 0, 2, 0);
    if (D_L01_001D6694 == 0 && H369700.x25ED == 0 &&
        ((*(s32 *)(D_001D52FC + 0x1A4) & H369700.x1210) ||
         ((*(s32 *)(D_001D52FC + 0x1A0) & 8) && H369700.x25C4 == 29)) &&
        H369700.x1220 >= 23) {
        if (*(s32 *)vars == 0) {
            if (func_L01_0050D8F8(-1, 1)) {
                func_0039FE80(0, 0, moby);
                D_L01_001E1D90 = 1;
                func_L01_004E6A08(-1);
                func_003BE4F0(moby, 2, 0, 0);
                *(s32 *)vars = 45;
                if (H369700.x2874) func_003886E8(&direction, (s128 *)(moby + 0xD0), -1.0f);
                else if (H369700.x25C4 == 29 || H369700.x16B0 != 0) direction = D_L01_001E2A60[0];
                else direction = *(s128 *)(H369700.x25C0 + 0xC0);
                func_L01_00369D80_00369700(moby, &pos, &direction);
                func_L01_00368FE8(moby, &pos, &direction);
            } else {
                if ((*(s32 *)(D_001D52FC + 0x1A4) & H369700.x1210) || D_L01_001E1D90 == 1) {
                    func_0039FE80(2, 0, moby);
                    D_L01_001E1D90 = 0;
                }
                func_L01_004E6CB0();
            }
        }
    } else func_L01_004E6CB0();
    if (H369700.x25ED == 0 && H369700.x1220 >= 23 && func_L01_0050DA08(-1)) {
        s32 i;
        for (i = 0; i < 1; i++) {
            s32 life = (func_0037E208(10, 20));
            u8 *particle = func_L01_0046DCB8(&pos, D_L01_001D66B0, life, 0x5A182, func_0037E208(1, 4), 0x30, 0, 0, 63000.00390625f, 31500.001953125f, 0.000555555569f);
            if (particle) particle[2] = *D_L01_00221118.table;
        }
        func_L01_004C41E8(&H369700.x80, &direction);
        func_00388830(&direction, &direction, func_0037E250(0.004999999888241291f, 0.014999999664723873f));
        ((f32 *)&pos)[0] += func_0037E250(-0.07500000298023224f, 0.07500000298023224f);
        ((f32 *)&pos)[1] += func_0037E250(-0.07500000298023224f, 0.07500000298023224f);
        ((f32 *)&pos)[2] += func_0037E250(-0.07500000298023224f, 0.07500000298023224f);
        if (func_0013D3E0() % 12 == 0) func_L01_00463938(&pos, &direction, 0x4005A182, -1.0f, 0.0f);
    }
}
/* localdecomp:end func_L01_003688E8 */
