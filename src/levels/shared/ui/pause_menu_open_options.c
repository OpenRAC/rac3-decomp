#include "common.h"

/* localdecomp:start func_L39_005E7430 */
extern s32 func_L39_005F3548(s32, s32, s32);
extern s32 func_L01_00517688(void);
extern s32 func_L01_0049F168(s32);
extern void func_L01_00517748(s32);
extern s32 func_L01_0049F168(s32);
extern s32 func_L01_004914D0(s32);
extern void func_L01_00353C80(s32);

/* Menu action: plays sound 4, queues the current context's options menu screen and resets its
   pause options screen. */
void func_L39_005E7430(void) {
    s32 value;
    func_L39_005F3548(4, 0, 0);
    value = func_L01_00517688();
    value = func_L01_0049F168(value);
    func_L01_00517748(value);
    value = func_L01_00517688();
    value = func_L01_004914D0(value);
    func_L01_00353C80(value);
}
/* localdecomp:end func_L39_005E7430 */
