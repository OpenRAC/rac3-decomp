#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_001380F0 */
extern s32 func_0012CD60(void);
extern s32 func_0012CDB0(void);
extern int func_00126270();
extern int func_00126280();
extern void func_00129090(s32);
extern volatile int D_0019FC14;
extern volatile int D_0019FC20;
extern volatile int D_0019FC28;
extern volatile int D_0019FC2C;
extern volatile int D_0019FC30;
extern volatile int D_0019FC60;

void func_001380F0(void)
{
    s32 di;

    if (D_0019FC14 != 0) {
        D_0019FC60 = -1;
        func_00126280(D_0019FC20);
    }
    func_00126270(D_0019FC28);
    func_00126270(D_0019FC2C);
    func_00126270(D_0019FC30);
    func_00126270(D_0019FC20);
    di = func_0012CD60();
    func_00129090(0x80000012);
    if (di) {
        func_0012CDB0();
    }
}
/* localdecomp:end func_001380F0 */
