#include "common.h"

/* localdecomp:start func_L39_00598720 */
void func_00193590();
void func_00193E50(s32);
s32 func_003A0EA8(s32);
void func_003A1D00();
void func_L01_004606A8(s32);
extern s32 D_L39_0025F480[];

/* Closes the overlay: unless func_003A0EA8(3) is nonzero, resumes the paused sound groups and
   pumps the sound system, then clears the pad history and sets the overlay state to 0. */
void func_L39_00598720(void) {
    if (func_003A0EA8(3) == 0) {
        func_00193E50(0x4D);
        func_003A1D00();
        func_00193590();
    }
    func_L01_004606A8(0);
    D_L39_0025F480[0] = 0;
}
/* localdecomp:end func_L39_00598720 */
