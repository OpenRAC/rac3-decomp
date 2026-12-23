#include "common.h"

/* localdecomp:start func_L04_003E6308 */
typedef struct {
    void (*f0)(void *);
    void (*f4)(void *);
} S_3E4368;

extern S_3E4368 *func_L01_0043B548(s32, s32);
extern void func_003C2880(void *);

/* Removes a destroyed object: if pvar +0x150 is nonzero, hands it to class 0x19E1's handlers
   (the second only when b is set), otherwise deletes the moby. */
void func_L04_003E6308(u8 *moby, s32 mark) {
    if (*(s32 *)(*(u8 **)(moby + 0x68) + 0x150) != 0) {
        S_3E4368 *handlers = func_L01_0043B548(6625, 108);
        handlers->f0(moby);
        if (mark) {
            handlers->f4(moby);
        }
    } else {
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L04_003E6308 */
