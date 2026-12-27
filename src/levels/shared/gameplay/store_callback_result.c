#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_004AB2C0 */

/* from rac2-decomp's func_002B6770, renamed */
void store_callback_result(int value, long user_data) {
    int *out = (int *)(int)user_data;
    if (out != 0) {
        *out = value;
    }
}
/* localdecomp:end func_L01_004AB2C0 */
