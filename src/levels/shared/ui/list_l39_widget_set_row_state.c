#include "common.h"

/* localdecomp:start func_L39_005E8058 */
extern s32 func_L39_005E7FF8(u8 *a0, s32 a1, s32 a2);
/* Sets the state of every column's cell in one row of a list widget. */
void func_L39_005E8058(u8 *list, s32 row, s32 state) {
    s32 column;
    for (column = 0; column < *(s32 *)(list + 20); column++) {
        *(s32 *)(func_L39_005E7FF8(list, column, row) + 32) = state;
    }
}
/* localdecomp:end func_L39_005E8058 */
