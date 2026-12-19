#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
extern void func_0028C5B8(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0028C5B8 */
typedef struct {
    u8 p0[0x24];
    s32 f24;
    u8 p28[0x3C - 0x28];
    s16 f3C;
    u8 p3E[2];
    u8 f40;
    u8 f41;
    u8 f42;
    u8 f43;
    s32 f44;
    u8 p48[0x4E - 0x48];
    s16 f4E;
    u8 p50[0x6C - 0x50];
    s32 f6C;
    u8 p70[0x76 - 0x70];
    s16 f76;
    u8 p78[0xBC - 0x78];
    s32 fBC;
    u8 pC0[0xC6 - 0xC0];
    s16 fC6;
} S_1CCFD0_003A1590;
extern S_1CCFD0_003A1590 D_00225660_0028C5B8;
extern void func_0028C440(void);
extern void func_0028C618(void);

void func_0028C5B8(void) {
    s32 m = -1;
    D_00225660_0028C5B8.f40 = 0x20;
    D_00225660_0028C5B8.f41 = 0;
    D_00225660_0028C5B8.f42 = 0;
    D_00225660_0028C5B8.f43 = 0;
    D_00225660_0028C5B8.f44 = 0;
    D_00225660_0028C5B8.f4E = 0;
    D_00225660_0028C5B8.f6C = 0;
    D_00225660_0028C5B8.f76 = 0;
    D_00225660_0028C5B8.fBC = 0;
    D_00225660_0028C5B8.fC6 = 0;
    D_00225660_0028C5B8.f24 = m;
    D_00225660_0028C5B8.f3C = m;
    func_0028C440();
    func_0028C618();
}
/* localdecomp:end func_0028C5B8 */
