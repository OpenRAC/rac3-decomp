#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00142438 */
extern u32 func_0013FF08();

typedef struct {
    u8 pad[0x154];
    s32 f154;
    s32 f158;
    s32 f15C;
} S_134DB8;

void func_00142438(S_134DB8 *p) {
    func_0013FF08(p, 3);
    if (func_0013FF08(p, 1)) {
        func_0013FF08(p, 8);
        func_0013FF08(p, 8);
        p->f154 = func_0013FF08(p, 8);
    }
    p->f158 = func_0013FF08(p, 14);
    func_0013FF08(p, 1);
    p->f15C = func_0013FF08(p, 14);
}
/* localdecomp:end func_00142438 */
