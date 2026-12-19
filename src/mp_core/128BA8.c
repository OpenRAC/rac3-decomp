#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00128C70(const char *, ...);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00128BA8 */
extern s32 func_00127D98_00128BA8(void *, void *, s32, s32, void *);
extern s32 func_00128AB0(void);

s32 func_00128BA8(s32 a0, s32 a1, s32 a2, ...) {
    return func_00127D98_00128BA8(func_00128AB0, &a0, a1, a2, (char *)__builtin_next_arg(a2) - 0x28);
}
/* localdecomp:end func_00128BA8 */

/* localdecomp:start func_00128BF0 */
extern s32 func_00128B08();
extern s32 func_00127D98();
extern s32 func_0012CD60();
extern s32 func_0012CDB0();
void func_00128BF0(char *fmt, ...) {
    s32 cnt;
    s32 s;
    char *ap;
    cnt = 0;
    s = func_0012CD60();
    ap = (char *)__builtin_next_arg(fmt) - 0x38;
    func_00127D98(func_00128B08, &cnt, 0xFFFFFFFF, fmt, ap);
    if (s != 0) {
        func_0012CDB0();
    }
}
/* localdecomp:end func_00128BF0 */

/* localdecomp:start func_00128C70 */
extern s32 func_00128B30();
extern s32 func_00127D98();
extern s32 func_0012CD60();
extern s32 func_0012CDB0();
void func_00128C70(const char *fmt, ...) {
    s32 cnt;
    s32 s;
    char *ap;
    cnt = 0;
    s = func_0012CD60();
    ap = (char *)__builtin_next_arg(fmt) - 0x38;
    func_00127D98(func_00128B30, &cnt, 0xFFFFFFFF, fmt, ap);
    if (s != 0) {
        func_0012CDB0();
    }
}
/* localdecomp:end func_00128C70 */
