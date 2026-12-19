#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
extern void func_00287A08(void);
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/mp_core/remnants", func_002877A0);
/* localdecomp:start func_002877A8 */
extern s32 func_0028DA18();
typedef struct { u8 p0[0x79A4]; s32 f79A4; u8 p79A8[8]; s32 f79B0; s32 f79B4; u8 p79B8[8]; s32 f79C0; s32 f79C4; } S_160C40_002877A8;
typedef struct { u8 p0[0x90]; u32 f90; u32 f94; } S_1A30B0_002877A8;
extern S_160C40_002877A8 D_001F0A00;
extern S_1A30B0_002877A8 D_001FE020[];
extern s32 D_002474EC[];
extern s32 D_00240428;
extern s32 D_0024042C;
extern s32 D_002410E4;
extern s32 D_00240288;
extern s32 D_0024028C;
extern s32 D_00240294;
typedef struct { s32 f0; s32 f4; } P_002877A8;
extern P_002877A8 D_0024028C_002877A8;
__asm__(".extern D_0024028C_002877A8, 16");
extern void func_00194670(void);
extern s32 func_00193590(void);
extern s32 func_00194A38(s32);
extern s32 func_00194AF8(void);
extern s32 func_00139048(void);
extern void func_00293F40(void);
extern void func_0028C480(void);
extern void func_0028C520(s32);
extern void func_00193B50(void);
s32 func_002877A8(void) {
    func_00194670();
    func_00193590();
    if (func_00194A38(1) != 0) {
        D_00240428++;
        if (D_002410E4 != 1) return 0;
        if (D_00240428 < 0x2D1) return 0;
        D_0024042C = D_002410E4;
        D_002410E4 = 0;
        if (D_00240288 < 3) D_00240288--;
        func_00194AF8();
        return 0;
    }
    if (func_00139048() != 0) {
        if (D_0024042C == 0) {
            D_0024042C = 1;
            D_002410E4 = 0;
            if (D_00240288 < 3) D_00240288--;
        }
    }
    switch (D_00240288) {
    case 0: {
        S_160C40_002877A8 *b = &D_001F0A00;
        u32 m = 0xFFFFF000;
        s32 a, x, c;
        x = ((b->f79C4 << 11) + 0xFFF) & m;
        a = D_002474EC[0] - x;
        D_00240294 = a;
        x = ((b->f79B4 << 11) + 0xFFF) & m;
        c = a - x;
        D_0024028C_002877A8.f4 = c;
        func_0028DA18(c, b->f79B0 + b->f79A4, b->f79B4);
        D_00240288++;
        break;
    }
    case 1: {
        S_160C40_002877A8 *b = &D_001F0A00;
        func_0028DA18(D_00240294, b->f79C0 + b->f79A4, b->f79C4);
        D_00240288++;
        break;
    }
    case 2:
        if (D_0024028C != 0) return 0;
        func_00293F40();
        func_0028C480();
        D_00240288++;
        break;
    case 3:
        func_00193590();
        if (D_001FE020[0].f90 == 0xFFFFFFFF) break;
        D_00240288++;
        break;
    case 4:
        func_0028C520(0);
        D_00240288++;
        break;
    case 5:
        func_00193590();
        if (D_001FE020[0].f94 == 0xFFFFFFFF) return 0;
        func_00193B50();
        return 1;
    }
    return 0;
}
/* localdecomp:end func_002877A8 */
LINKER_REMNANT("asm/mp_core/remnants", func_002879E0);

/* localdecomp:start func_00287A08 */
void func_00287A08(void) {
}
/* localdecomp:end func_00287A08 */

LINKER_REMNANT("asm/mp_core/remnants", func_00287A10);
