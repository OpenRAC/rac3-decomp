#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00295378 */
typedef struct {
    u8 pad0[0x18];
    s16 f18;
    u8 pad1A[0x15C - 0x1A];
    s32 f15C;
    u8 pad160[4];
    s32 f164;
    u8 pad168[0x17C - 0x168];
    s32 f17C;
} S_00295378;
typedef struct {
    u8 pad0[0x10];
    u32 f10;
} T_00295378;
typedef struct {
    u8 pad0[7];
    u8 b7;
    u8 pad8[0x38];
} U_00295378;
typedef struct {
    u8 pad0[0x90];
    s32 handles[6];
} V_00295378;
extern S_00295378 D_001A43E0_00295378;
extern T_00295378 D_00247540_00295378;
extern U_00295378 D_00225660_00295378;
extern V_00295378 D_001FE020_00295378;
extern u8 D_00247380[];
extern s32 D_002442EC;
extern s32 D_002403FC;
extern s32 D_002412DC;
__asm__(".extern D_002412DC, 4");
extern s32 D_002442C0;
extern void func_00280130(void *, s32, s32);
extern void func_0028C328(s32, s32, s32, s32, s32);
extern void func_0028C1C8(void);
extern void func_001264E0(s32);
extern s32 func_00194BC8(s32 a, s32 b, s32 c, s32 d, s32 e);
extern void func_00194670(void);
extern s32 func_00193590(void);
extern void func_00294380();
extern void func_0028CE58(void);
extern s32 func_00193B80(s32 a);
extern void func_00193B50(void);
extern void func_00288CA8(void);
extern void func_00287B50(void);
extern s32 func_00194B88(s32 a);
extern s16 func_0028DAE8(s32);
extern s32 func_001959F8(void);
extern void func_0027EC18(s32);
extern s32 func_00287718(void);
extern s32 func_00194A38(s32);
extern void func_002994A0(void);

void func_00295378(void)
{
    s32 i;

    func_00280130(D_00247380, -1, 0x80);
    func_0028C328(6, 2, 0, 0, 0);
    func_0028C1C8();
    D_00247540_00295378.f10 |= 0x80000000;
    func_001264E0(0);
    func_00194BC8(2, 0, 0, 0, 0);
    func_00194670();
    func_00193590();
    func_00294380();
    func_0028CE58();
    D_00225660_00295378.b7 = 1;
    for (i = 0; i < 6; i++) {
        if (D_001FE020_00295378.handles[i] != 0) {
            func_00193B80(D_001FE020_00295378.handles[i]);
            func_00193B50();
            D_002442EC = 0;
            D_001FE020_00295378.handles[i] = 0;
        }
    }
    while (D_001A43E0_00295378.f15C >= 3 || D_001A43E0_00295378.f164 >= 0) {
        func_00288CA8();
        func_00287B50();
    }
    if (D_001A43E0_00295378.f17C != 0)
        D_001A43E0_00295378.f17C = 0;
    if (D_001A43E0_00295378.f18 >= 0)
        D_001A43E0_00295378.f18 = -1;
    D_002403FC &= ~0x200;
    func_00194B88(0);
    D_00225660_00295378.b7 = 0;
    func_0028DAE8(1);
    while (func_00193590() != 0)
        func_001959F8();
    D_00225660_00295378.b7 = 1;
    func_0027EC18(5);
    D_002412DC = D_002442C0;
    func_00287718();
    func_00194A38(0);
    D_00225660_00295378.b7 = 0;
    func_002994A0();
}
/* localdecomp:end func_00295378 */

/* localdecomp:start func_00295568 */
void func_00295568(void) {
}
/* localdecomp:end func_00295568 */
