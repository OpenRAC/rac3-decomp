#include "common.h"

typedef struct {
    void (*f0)(void *);
    void (*f4)(void *);
} S_3E40A0;

/* localdecomp:start func_L12_003E6160 */

extern S_3E40A0 *func_L01_0043B548(s32, s32);
extern void func_003C2880(void *);

/* Removes the moby: if the word at pvars +0x30 is set, hands it to class 0x19E1's routines (the
   second only when b is non-zero), else deletes it. */
void func_L12_003E6160(u8 *moby, s32 run_second) {
    if (*(s32 *)(*(u8 **)(moby + 0x68) + 0x30) != 0) {
        S_3E40A0 *handlers = func_L01_0043B548(6625, 108);
        handlers->f0(moby);
        if (run_second) {
            handlers->f4(moby);
        }
    } else {
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L12_003E6160 */
