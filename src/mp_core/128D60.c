#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00128D60 */
typedef struct {
    void *f0;
    void *f4;
    s32 f8;
    void *fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 *f1C;
} S_1218B8;
typedef struct {
    void (*fn)(void *, void *);
    void *arg;
    s32 pad;
} H_1218B8;
typedef struct {
    u8 pad0[0xC];
    s32 fC;
    void *f10;
} P_1218B8;
extern s32 D_0019DD08[];
extern s32 D_001C3A00[];
extern s32 D_001C3854[];
extern u8 D_001C3780[];
extern u8 D_001C3800[];
extern S_1218B8 D_001C3858;
extern H_1218B8 D_001C3880[];
extern P_1218B8 D_001C3840;
extern s32 func_0012CD60(void);
extern s32 func_0012CDB0(void);
extern void func_001264E0(s32);
extern void func_00126640(void);
extern s32 func_00125F70(s32, void *, s32);
extern s32 func_00126E38(s32);
extern u32 func_00126670();
extern s32 func_00126660(s32, s32);
extern s32 func_00129218(s32, s32, s32, s32, s32, s32);
extern void func_00128D10();
extern void func_00128CF0();
extern void func_00129298();

void func_00128D60(void)
{
    s32 i;
    s32 r;

    func_0012CD60();
    if (D_0019DD08[0] != 0) {
        func_0012CDB0();
        return;
    }
    D_0019DD08[0] = 1;
    D_001C3858.f0 = (void *)((u32)D_001C3780 | 0x20000000);
    D_001C3858.f4 = (void *)((u32)D_001C3800 | 0x20000000);
    D_001C3858.f8 = 0;
    D_001C3858.fC = D_001C3880;
    D_001C3858.f10 = 0x20;
    D_001C3858.f14 = 0;
    D_001C3858.f18 = 0;
    D_001C3858.f1C = D_001C3A00;
    for (i = 0; i < 0x20; i++) {
        D_001C3880[i].fn = 0;
        D_001C3880[i].arg = 0;
    }
    for (i = 0; i < 0x20; i++) {
        D_001C3A00[i] = 0;
    }
    D_001C3880[0].fn = func_00128D10;
    D_001C3880[1].fn = func_00128CF0;
    D_001C3880[0].arg = &D_001C3858;
    D_001C3880[1].arg = &D_001C3858;
    func_0012CDB0();
    func_001264E0(0);
    if (*(volatile u32 *)0x1000E010 & 0x20) {
        *(volatile u32 *)0x1000E010 = 0x20;
    }
    if (!(*(volatile u32 *)0x1000C000 & 0x100)) {
        func_00126640();
    }
    D_001C3854[0] = func_00125F70(5, func_00129298, 0);
    func_00126E38(5);
    r = func_00126670(0x80000000);
    D_001C3858.f8 = r;
    if (r != 0) {
        D_001C3840.f10 = D_001C3780;
        func_00129218(0x80000000, (s32)&D_001C3840, 0x14, 0, 0, 0);
        return;
    }
    while (!(func_00126670(4) & 0x20000)) {
    }
    r = func_00126670(2);
    D_001C3858.f8 = r;
    func_00126660(0x80000000, r);
    func_00126660(0x80000001, (s32)&D_001C3858);
    D_001C3840.f10 = D_001C3780;
    D_001C3840.fC = 0;
    func_00129218(0x80000002, (s32)&D_001C3840, 0x14, 0, 0, 0);
}
/* localdecomp:end func_00128D60 */
