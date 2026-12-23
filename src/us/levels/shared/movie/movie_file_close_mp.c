#include "common.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_00606D68 */
extern void func_00194BE8(void);
extern void func_00194B28(s32);

/* Calls func_00194BE8 and func_00194B28 with 0, then returns 1. */
s32 movie_file_close_mp_us(void) {
    func_00194BE8();
    func_00194B28(0);
    return 1;
}
/* localdecomp:end func_L39_00606D68 */
