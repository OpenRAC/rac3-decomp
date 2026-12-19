#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0012CEC0 */
extern u32 D_0019E410[4];
extern u32 D_0019E408;
extern void func_0012CFC0(u32, u32);
extern u32 func_0012CEA8(u32, u32, void *);
extern u32 *func_0012CE68(void);
extern s32 func_0012CE30(u32 *, const u32 *, u32);

void func_0012CEC0(void) {
    u32 a;
    u32 b;
    u32 pa;
    u32 pb;

    func_0012CFC0(D_0019E410[0], D_0019E410[1]);
    func_0012CFC0(D_0019E410[2], D_0019E410[3]);
    a = func_0012CEA8(0x80000000, 0x80080000, func_0012CE68);
    b = func_0012CEA8(0x80000000, 0x80080000, func_0012CE30);
    pa = a - 0x20C;
    pb = b - 0x168;
    while (pa != pb) {
        if (pa < pb) {
            a = func_0012CEA8(a + 4, 0x80080000, func_0012CE68);
            pa = a - 0x20C;
        } else {
            b = func_0012CEA8(b + 4, 0x80080000, func_0012CE30);
            pb = b - 0x168;
        }
    }
    D_0019E408 = pa;
}
/* localdecomp:end func_0012CEC0 */
