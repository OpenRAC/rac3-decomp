#include "common.h"
#include "cpu.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0013C3A8 */
typedef struct Req_0012EDD0 {
    u8 pad0[0xC];
    s32 arg;
} Req_0012EDD0;
extern s32 D_001A1860;
extern void *D_001CCA80;

void func_0013C3A8(Req_0012EDD0 *req) {
    void (*fn)(s32) = (void (*)(s32))D_001A1860;

    if (fn != 0) {
        void *old = CpuLoadGp(&D_001CCA80);
        fn(req->arg);
        CpuSetGp(old);
    }
    CpuSync();
    CpuEnableInt();
}
/* localdecomp:end func_0013C3A8 */
