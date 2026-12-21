#include "common.h"

/* localdecomp:start func_L39_005C2960 */
/*
 * If the first record of D_00225660 has a nonzero value at +4, calls func_00194AF8 and sets the
 * record's byte at +6 to 1. Run by the start-up (func_L39_0059D978).
 */
typedef struct S_005C2960 {
    s16 pad0;
    s16 pad2;
    s16 f4;
    u8 f6;
} S_005C2960;
extern S_005C2960 D_00225660[];
extern s32 func_00194AF8(void);

void func_L39_005C2960(void)
{
    S_005C2960 *rec = D_00225660;
    if (rec->f4 != 0) {
        func_00194AF8();
        rec->f6 = 1;
    }
}
/* localdecomp:end func_L39_005C2960 */
