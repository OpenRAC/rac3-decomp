#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00285888 */
#include "vu0.h"
extern void func_0012BB38(void);
extern void func_0012BAC8(void);

void func_00285888(void) {
    func_0012BB38();
    func_0012BAC8();
}
/* localdecomp:end func_00285888 */

/* localdecomp:start func_002858B0 */
extern s32 func_00126620();
extern s32 func_00126600();
extern s32 func_0012C2C0();
extern void func_00285888(void);
s32 func_002858B0(s32 a, s32 b, s32 c, s32 d, s32 e) {
    s32 s[4];
    s32 h;
    s32 r;
    r = -1;
    s[0] = a;
    s[1] = c;
    s[2] = b;
    s[3] = 0;
    h = func_00126620(s, 1);
    if (h != 0) {
        do {} while (func_00126600(h) >= 0);
        r = func_0012C2C0(c, d, e);
    }
    func_00285888();
    return r;
}
/* localdecomp:end func_002858B0 */
