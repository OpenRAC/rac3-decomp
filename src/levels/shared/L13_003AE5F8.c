#include "common.h"

typedef struct {
    void (*f0)(void *);
    void (*f4)(void *);
} S_3AC810;

/* localdecomp:start func_L13_003AE5F8 */

extern S_3AC810 *func_L01_0043B548(s32, s32);
extern void func_003C2880(void *);

/* Removes the moby: if the word at pvars +0x260 is set, hands it to class 0x19E1's routines (the
   second only when b is non-zero), else deletes it. */
void func_L13_003AE5F8(u8 *moby, s32 run_second) {
    if (*(s32 *)(*(u8 **)(moby + 0x68) + 0x260) != 0) {
        S_3AC810 *handlers = func_L01_0043B548(6625, 108);
        handlers->f0(moby);
        if (run_second) {
            handlers->f4(moby);
        }
    } else {
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L13_003AE5F8 */

/* localdecomp:start func_L13_003AE678 */
extern void func_L13_003AE5F8_003AE678(u8 *, s32);

/* from rac2-decomp's func_0012B3C0, renamed (constants adapted) */
void func_L13_003AE678(u8 *moby)
{
    func_L13_003AE5F8_003AE678(moby, 1);
}
/* localdecomp:end func_L13_003AE678 */
