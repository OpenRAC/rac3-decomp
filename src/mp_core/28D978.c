#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern s32 func_0028D978(s32, s32, s32);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0028D978 */
#include "vu0.h"
s32 func_00194970(s32, s32, s32, void *);             /* extern */
typedef struct { u8 pad0[0x4]; s16 f4; u8 pad6[0x2]; s32 f8; u8 padC[0x4]; s32 f10; s32 f14; s32 f18; s32 f1C; } S_001CCFD0_0039D510_0039D510;
extern S_001CCFD0_0039D510_0039D510 D_00225660_0028D978[];

s32 func_0028D978(s32 arg0, s32 arg1, s32 arg2) {
    if ((D_00225660_0028D978->f4 == 0) && (arg2 != 0)) {
        D_00225660_0028D978->f18 = 0;
        D_00225660_0028D978->f1C = 0;
        if (func_00194970(arg1, arg2, arg0, (u8 *)D_00225660_0028D978 + 0x40) != 0) {
            D_00225660_0028D978->f14 = arg0;
            D_00225660_0028D978->f4 = 1;
            D_00225660_0028D978->f8 = arg1;
            D_00225660_0028D978->f10 = arg2;
            return arg2 << 0xB;
        }
    }
    return 0;
}
/* localdecomp:end func_0028D978 */
