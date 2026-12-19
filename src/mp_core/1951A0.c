#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 D_002414D0;
extern char D_002414D8[];
extern char D_002414E0[];
extern s32 func_001262A0(void);
extern s32 func_001261D0(s32);
extern void func_00137520(void);
extern void func_00139E08(s32);
extern void func_001950A8(void);
extern s32 func_0012B610(char *, s32, s32, s32, s32, s32);
extern s32 func_0011E718(const char *, ...);
extern s32 func_00139198(s32 *);

/* localdecomp:start func_001951A0 */
void func_001951A0(void)
{
    s32 status;
    s32 i;
    char *message;

    func_001262A0();
    func_001261D0(D_002414D0);
    func_00137520();
    for (i = 30; i > 0; i--) {
        func_00139E08(0);
    }
    func_001950A8();
    for (;;) {
        message = D_002414E0;
        if (func_0012B610(D_002414D8, 0x4402, 0, 0, 0, 0) < 0) {
            continue;
        }
        func_0011E718(message);
        while (!func_00139198(&status) || status != 0) {
        }
        break;
    }
    /* The PAL shutdown thread stops here and never returns. */
    for (;;) {
    }
}
/* localdecomp:end func_001951A0 */
