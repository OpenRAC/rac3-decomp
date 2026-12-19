#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00126780 */
#include "cpu.h"
extern s32 func_0012CD60(void);
extern s32 func_0012CDB0(void);
extern void func_001265D0(volatile s32 *flag, volatile long *out);

long func_00126780(void)
{
    volatile s32 flag;
    volatile long out;
    s32 di;

    flag = 0;
    func_001265D0(&flag, &out);
    di = func_0012CD60();
    *(volatile u32 *)0x1000F000 = 4;
    CpuSync();
    if (di) {
        func_0012CDB0();
    }
    while ((*(volatile u32 *)0x1000F000 & 4) == 0) {
        if (flag != 0) {
            break;
        }
    }
    di = func_0012CD60();
    *(volatile u32 *)0x1000F000 = 4;
    CpuSync();
    if (di) {
        func_0012CDB0();
    }
    return out;
}
/* localdecomp:end func_00126780 */
