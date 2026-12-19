#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    void *src;
    void *dst;
    s32 size;
    s32 flags;
} Transfer;

extern s32 func_00126620(Transfer *, s32);
extern s32 func_00126600(s32);
extern s32 func_0012C2C0(void *, s32, void *);

/* localdecomp:start func_00198100 */
s32 func_00198100(void *src, s32 size, void *dst, s32 argSize, void *args)
{
    Transfer transfer;
    s32 id;
    s32 result = -1;

    transfer.src = src;
    transfer.dst = dst;
    transfer.size = size;
    transfer.flags = 0;
    id = func_00126620(&transfer, 1);
    if (id) {
        while (func_00126600(id) >= 0) {
        }
        result = func_0012C2C0(dst, argSize, args);
    }
    return result;
}
/* localdecomp:end func_00198100 */
