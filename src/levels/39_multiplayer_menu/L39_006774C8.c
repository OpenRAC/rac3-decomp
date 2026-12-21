#include "common.h"

/* localdecomp:start func_L39_006774C8 */
/*
 * Part of the per-player GUI setup run at the lobby screens (see func_L39_0067C408): calls
 * func_L39_005DEDD8 and then func_L39_005DBF90 with -1.
 */
void func_L39_005DBF90(s32);
void func_L39_005DEDD8();

void func_L39_006774C8(void) {
    func_L39_005DEDD8();
    func_L39_005DBF90(-1);
}
/* localdecomp:end func_L39_006774C8 */
