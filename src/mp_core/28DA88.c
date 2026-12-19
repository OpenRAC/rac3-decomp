#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern s32 func_0028DA88(s32, s32, s32);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

extern s16 func_0028DAE8(s32);
extern s32 func_0028D978(s32, s32, s32);

/* localdecomp:start func_0028DA88 */
s32 func_0028DA88(s32 first, s32 second, s32 third) {
    s32 result;

    func_0028DAE8(1);
    result = func_0028D978(first, second, third);
    func_0028DAE8(1);
    return result;
}
/* localdecomp:end func_0028DA88 */
