#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0012A070 */
typedef struct { s32 f0; s32 f4; s32 f8; s32 fc; s32 f10; s32 f14; } S_122A68;
extern s32 D_0019DDA0_0012A070[];
extern s32 D_0019DDA4_0012A070[];
extern char D_001B42E0_0012A070[];
extern char D_001B42F0_0012A070[];
extern int func_00126260();

void func_0012A070(void) {
    S_122A68 sp;
    if (D_0019DDA0_0012A070[0] == -1) {
        sp.f8 = 1;
        sp.f14 = (s32)D_001B42E0_0012A070;
        sp.f4 = 1;
        D_0019DDA0_0012A070[0] = func_00126260(&sp);
        sp.f14 = (s32)D_001B42F0_0012A070;
        D_0019DDA4_0012A070[0] = func_00126260(&sp);
    }
}
/* localdecomp:end func_0012A070 */
