#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_0045E690 */
extern int func_00133350(int, int, int, int, int, int, int, int, int, int,
                         void (*)(int, long), unsigned long);
extern void func_001325E8(int, void (*)(int, long), unsigned long);
extern void func_001336D0(void (*)(s32));

/* from rac2-decomp's func_002B6770, renamed */
/* Completion callback that writes the result to the address passed as user data, if it is not 0. */
void store_result_callback(int result, long user_data) {
    int *out = (int *)(int)user_data;
    if (out != 0) {
        *out = result;
    }
}
/* localdecomp:end func_L01_0045E690 */
