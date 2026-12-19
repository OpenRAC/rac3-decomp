#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_0012D0F8(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0012D0F8 */
typedef struct { u32 a; u32 b; } P_124CB8;
extern P_124CB8 D_0019EBD0[3];
extern u8 D_0019E428[];
extern void func_0012D028(u32, u32);
extern void func_0012D038(u32, void *, s32);
extern u32 func_0012D080(u32);
extern void func_001264E0(s32);
void func_0012D0F8(void) {
    u32 i;
    P_124CB8 *p;
    if (func_0012D090() == 0) {
        return;
    }
    func_0012D028(D_0019EBD0[0].a, D_0019EBD0[0].b);
    func_0012D038(0x80074000, D_0019E428, 0x7A8);
    func_001264E0(0);
    func_001264E0(2);
    func_0012D028(D_0019EBD0[1].a, D_0019EBD0[1].b);
    for (i = 2, p = &D_0019EBD0[2]; i < 3; i++, p++) {
        func_0012D028(p->a, func_0012D080(p->a));
    }
}
/* localdecomp:end func_0012D0F8 */
TEXT_FILL(1);
