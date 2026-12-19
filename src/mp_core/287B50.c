#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00287B50(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00287B50 */
__asm__(".extern D_002444F8, 16");
__asm__(".extern D_002444F4, 16");
__asm__(".extern D_002403FC, 16");
__asm__(".extern D_002403F8_00287B50, 16");
typedef struct {
    char pad00[8];
    int f08;
    char pad0c[4];
    int f10;
    char pad14[0x10];
    int f24;
    char pad28[0x144];
    int f16c;
} S_5A5010;
extern S_5A5010 D_001A43E0;
extern char D_002444F8;
extern int D_002444F4;
extern int D_002403FC;
extern int D_002403F8_00287B50;
extern int D_002403F8_00287B50 __attribute__((section(".sdata")));
extern void (*D_00279F48[])(void);

void func_00287B50(void) {
    int old;
    if (D_001A43E0.f16c != 0 || (D_001A43E0.f08 == 2 && D_001A43E0.f10 != 0) || D_001A43E0.f24 > 0)
        D_002444F8 = 1;
    old = D_002403F8_00287B50;
    if (D_002403FC & 0x80) {
        D_002403F8_00287B50 = 24;
        D_002403FC = (D_002403FC & ~0x80) | 0x40;
    }
    if (D_002403FC & 0x100) {
        D_002403F8_00287B50 = 22;
        D_002403FC = (D_002403FC & ~0x100) | 0x40;
    }
    D_00279F48[D_002403F8_00287B50]();
    D_002444F4++;
    if (D_002403F8_00287B50 != old)
        D_002444F4 = 0;
}
/* localdecomp:end func_00287B50 */
