#include "common.h"

/* localdecomp:start func_L39_00591B38 */
void func_0038DE18(s32, void *, void *);
void func_0038E150(s32);
extern u8 D_001A7100[];
extern u8 D_001A7700[];
extern u8 D_001AD500[];
extern u8 D_001ADB00[];

/* Loads the two fonts into slots 0 and 1 and selects font 0. */
void func_L39_00591B38(void) {
    func_0038DE18(0, D_001A7700, D_001A7100);
    func_0038DE18(1, D_001ADB00, D_001AD500);
    func_0038E150(0);
}
/* localdecomp:end func_L39_00591B38 */
