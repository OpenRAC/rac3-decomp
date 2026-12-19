#include "common.h"
#include "cpu.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00137E40 */
extern s32 func_001384E0(s32);
extern s32 func_0012CD60(void);
extern s32 func_0012CDB0(void);
extern s32 D_001CADC0;
extern void *D_001CADC4;

s32 func_00137E40(s32 a) {
    s32 old;
    s32 r;

    if (func_001384E0(1) != 0) {
        return 0;
    }
    r = func_0012CD60();
    old = D_001CADC0;
    D_001CADC0 = a;
    *(void * volatile *)&D_001CADC4 = CpuGp();
    if (r != 0) {
        func_0012CDB0();
    }
    return old;
}
/* localdecomp:end func_00137E40 */

/* localdecomp:start func_00137EA8 */
extern volatile int D_0019FC14;
extern volatile int D_0019FC20;
extern volatile int D_0019FC28;
extern volatile int D_0019FC34;
extern volatile int D_0019FC60;
extern volatile int D_0019FC64;
extern int D_001CADC0;
extern void func_00126290(s32);

void func_00137EA8(s32 *p) {
    u64 new_var;

    D_0019FC60 = p[0];
    D_0019FC64 = D_0019FC60;
    if (D_0019FC60 == 11) {
        D_0019FC60 = 0;
        D_0019FC34 = 0;
        return;
    }
    func_00126290(D_0019FC28);
    new_var = D_0019FC14;
    if (new_var != 0 && D_001CADC0 != 0) {
        func_00126290(D_0019FC20);
    } else {
        D_0019FC34 = 0;
    }
    D_0019FC60 = 0;
}
/* localdecomp:end func_00137EA8 */
