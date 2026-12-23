/* NTSC-U counterpart of func_L03_0039AA48 (src/levels/shared/L03_0039AA48.c). */
#include "common.h"

/* localdecomp:start func_L03_00399368 */
extern f32 D_L03_001DE394;
__asm__(".extern D_L03_001DE394, 4");
extern f32 D_L03_001DE398;
__asm__(".extern D_L03_001DE398, 4");
extern f32 D_L03_001DE39C;
__asm__(".extern D_L03_001DE39C, 4");
extern f32 D_L03_001DE3A0;
__asm__(".extern D_L03_001DE3A0, 4");
extern f32 D_L03_001DE3A4;
__asm__(".extern D_L03_001DE3A4, 4");
extern f32 D_L03_001DE3A8;
__asm__(".extern D_L03_001DE3A8, 4");
extern f32 D_L03_001DE3AC;
__asm__(".extern D_L03_001DE3AC, 4");
extern f32 D_L03_001DE3B0;
__asm__(".extern D_L03_001DE3B0, 4");

extern void func_L03_00399790(u8 *m);
extern void func_L01_0044C1D0(void *, void *);
extern f32 func_003BEC60(void *, void *, f32, f32, f32, f32);
extern void func_L01_00441FB8(u8 *o, s32 a, s32 b);
extern s32 func_L03_003998B0();
extern f32 func_L01_00445758(void *, void *, s32, f32, f32, f32, f32);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);

typedef struct T_0039AA48 {
    u8 p0[0x4B0];
    f32 f4B0;
    u8 p4B4[0x1C];
    f32 f4D0;
    u8 p4D4[0x10];
    f32 f4E4;
    f32 f4E8;
    u8 p4EC[0x10];
    f32 f4FC;
    u8 p500[8];
    f32 f508;
} T_0039AA48;

void func_L03_00399368(u8 *o) {
    T_0039AA48 *t;
    f32 s;
    f32 w;

    t = *(T_0039AA48 **)(o + 0x68);
    func_L03_00399790(o);
    func_L01_0044C1D0(o, t);
    switch (o[0x20]) {
    case 1:
        break;
    case 2:
        func_003BEC60(o + 0x18, (u8 *)t + 0x500, D_L03_001DE39C, D_L03_001DE398 * 0.000277777785f, D_L03_001DE398 * 0.000277777785f, D_L03_001DE394 * 0.0166666675f);
        if (*(f32 *)(o + 0x18) <= D_L03_001DE39C) {
            func_L01_00441FB8(o, 3, -1);
        }
        if (func_L03_003998B0(o) != 0) {
            return;
        }
        func_L01_00441FB8(o, 8, -1);
        return;
    case 3:
        func_L01_00445758(&t->f4B0, (u8 *)t + 0x504, 0, D_L03_001DE3A8 * 0.017453292f, D_L03_001DE3A4 * 0.017453292f * 0.000277777785f, D_L03_001DE3A4 * 0.017453292f * 0.000277777785f, D_L03_001DE3A0 * 0.017453292f * 0.0166666675f);
        t->f4D0 = t->f4B0;
        if (t->f4B0 == D_L03_001DE3A8 * 0.017453292f) {
            func_L01_00441FB8(o, 4, -1);
        }
        if (func_L03_003998B0(o) != 0) {
            return;
        }
        func_L01_00441FB8(o, 7, -1);
        return;
    case 4:
        t->f508 = t->f508 + D_L03_001DE3B0;
        if (1.0f <= t->f508) {
            t->f508 = 1.0f;
            func_L01_00441FB8(o, 5, -1);
        }
        s = (1.0f - func_00388960(t->f508 * 3.1415927f)) * 0.5f;
        t->f4E4 = -D_L03_001DE3AC * func_00388978(t->f4D0) * s;
        t->f4E8 = D_L03_001DE3AC * func_00388960(t->f4D0) * s;
        if (func_L03_003998B0(o) != 0) {
            return;
        }
        func_L01_00441FB8(o, 6, -1);
        return;
    case 5:
        if (func_L03_003998B0(o) != 0) {
            return;
        }
        func_L01_00441FB8(o, 6, -1);
        return;
    case 6:
        t->f508 = t->f508 - D_L03_001DE3B0;
        if (t->f508 <= 0.0f) {
            t->f508 = 0.0f;
            func_L01_00441FB8(o, 7, -1);
        }
        w = (1.0f - func_00388960(t->f508 * 3.1415927f)) * 0.5f;
        t->f4E4 = -D_L03_001DE3AC * func_00388978(t->f4D0) * w;
        t->f4E8 = D_L03_001DE3AC * func_00388960(t->f4D0) * w;
        if (func_L03_003998B0(o) == 0) {
            return;
        }
        func_L01_00441FB8(o, 4, -1);
        return;
    case 7:
        func_L01_00445758(&t->f4B0, (u8 *)t + 0x504, 0, 0.0f, D_L03_001DE3A4 * 0.017453292f * 0.000277777785f, D_L03_001DE3A4 * 0.017453292f * 0.000277777785f, D_L03_001DE3A0 * 0.017453292f * 0.0166666675f);
        t->f4D0 = t->f4B0;
        if (t->f4B0 == 0.0f) {
            func_L01_00441FB8(o, 8, -1);
        }
        if (func_L03_003998B0(o) == 0) {
            return;
        }
        func_L01_00441FB8(o, 3, -1);
        return;
    case 8:
        func_003BEC60(o + 0x18, (u8 *)t + 0x500, t->f4FC, D_L03_001DE398 * 0.000277777785f, D_L03_001DE398 * 0.000277777785f, D_L03_001DE394 * 0.0166666675f);
        if (t->f4FC <= *(f32 *)(o + 0x18)) {
            func_L01_00441FB8(o, 1, -1);
        }
        if (func_L03_003998B0(o) != 0) {
            func_L01_00441FB8(o, 2, -1);
        }
        return;
    }
}
/* localdecomp:end func_L03_00399368 */
