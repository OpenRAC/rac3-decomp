#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0012BD80 */
typedef struct {
    s32 f0;
    s32 f4;
    char path[0xFC];
    char args[0xFC];
} L_123ED8;

typedef struct {
    char b[0xFC];
} A_123ED8;

extern L_123ED8 D_001C6CC0;
extern u8 D_001C6EC0[];
extern s32 func_0012BBB8();
extern s32 func_0012BCB8();
extern s32 func_00129E18();
extern void func_0011D380(void *, void *, s32);

s32 func_0012BD80(s32 id, s32 len, s32 args, s32 *res)
{
    if (func_0012BBB8() < 0) {
        return 0xFFFF0000;
    }
    if (func_0012BCB8() != 0) {
        return 0xFFFEFFFC;
    }
    D_001C6CC0.f0 = id;
    if (args != 0) {
        if (len > 0xFC) {
            *(A_123ED8 *)D_001C6CC0.args = *(A_123ED8 *)args;
            D_001C6CC0.f4 = 0xFC;
        } else {
            func_0011D380(D_001C6CC0.args, (void *)args, len);
            D_001C6CC0.f4 = len;
        }
    } else {
        D_001C6CC0.f4 = 0;
    }
    if (func_00129E18(D_001C6EC0, 6, 0, &D_001C6CC0, 0x200, &D_001C6CC0, 8, 0, 0) < 0) {
        return 0xFFFEFFFF;
    }
    {
        s32 r = D_001C6CC0.f0;
        *res = D_001C6CC0.f4;
        return r;
    }
}
/* localdecomp:end func_0012BD80 */
