#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00294380 */
#include "vu0.h"

extern u8 D_001FE020[];
extern u8 D_001FE070[];
extern s32 D_002426FC;
extern void func_00194670(void);
extern s32 func_00193590(void);
extern void func_00193DF0(void);
extern s32 func_00139E08(s32);
extern void func_002944D8(void);

void func_00294380(void) {
    s32 i;
    u8 *p;

    func_00194670();
    func_00193590();
    func_00193DF0();
    D_002426FC = 0xB4;
    while (func_00193590() != 0) {
        func_00139E08(0);
        if (D_002426FC == 0) {
            break;
        }
        D_002426FC--;
    }
    for (i = 3; i >= 0; i--) {
        qzero(D_001FE070 + i * 0x10);
    }
    p = D_001FE020;
    *(s32 *)(p + 0x48) = 0;
    for (i = 0x33; i >= 0; i--) {
        *(s32 *)(p + 0xC0) = 0;
        p[0xD0] = 0;
        p += 0x80;
    }
    func_002944D8();
}
/* localdecomp:end func_00294380 */
TEXT_PADDING(2);
