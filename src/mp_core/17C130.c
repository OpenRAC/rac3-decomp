#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern void *func_00175EA8(void);
extern s32 func_00175FB8(void *, void *);

/* localdecomp:start func_0017C130 */
void func_0017C130(void **out, void *params) {
    void *peer = func_00175EA8();

    func_00175FB8(peer, params);
    *out = peer;
}
/* localdecomp:end func_0017C130 */
