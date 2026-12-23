#include "common.h"

/* localdecomp:start func_L01_00498F18 */
extern s32 func_003B9E50(void *, s32, s32);
extern s32 func_003E7F20(s32, s32);

/* Sets the font of one column's text elements in every visible row of a list widget. */
void func_L01_00498F18(u8 *list, s32 column, s32 font)
{
    s32 row;

    for (row = 0; row < *(s32 *)(list + 16) + 2; row++) {
        func_003E7F20(func_003B9E50(list, column, row), font);
    }
}
/* localdecomp:end func_L01_00498F18 */
