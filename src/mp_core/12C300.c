#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    s32 f0;
    s32 f4;
    char path[0xFC];
    char args[0xFC];
} L_12C300;

typedef struct {
    char b[0xFC];
} A_12C300;

extern L_12C300 D_001C6CC0;
extern u8 D_001C6EC0[];
extern s32 func_0012BBB8();
extern s32 func_0012BCB8();
extern s32 func_00129E18();
extern void func_0011D380(void *, void *, s32);
extern char *func_00120D28(char *, const char *, u32);

/* localdecomp:start func_0012C300 */
s32 func_0012C300(const char *path, s32 len, s32 args, s32 *res, s32 cmd)
{
    if (func_0012BBB8() < 0) {
        return 0xFFFF0000;
    }
    if (func_0012BCB8() != 0) {
        return 0xFFFEFFFC;
    }
    func_00120D28(D_001C6CC0.path, path, 0xFC);
    D_001C6CC0.path[0xFB] = 0;
    if (args != 0) {
        if (len > 0xFC) {
            *(A_12C300 *)D_001C6CC0.args = *(A_12C300 *)args;
            D_001C6CC0.f0 = 0xFC;
        } else {
            func_0011D380(D_001C6CC0.args, (void *)args, len);
            D_001C6CC0.f0 = len;
        }
    } else {
        D_001C6CC0.args[0] = 0;
        D_001C6CC0.f0 = 0;
    }
    if (func_00129E18(D_001C6EC0, cmd, 0, &D_001C6CC0, 0x200, &D_001C6CC0, 8, 0, 0) < 0) {
        return 0xFFFEFFFF;
    }
    {
        s32 r = D_001C6CC0.f0;
        *res = D_001C6CC0.f4;
        return r;
    }
}
/* localdecomp:end func_0012C300 */
