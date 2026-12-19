#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
typedef s32 (*Out_127BC0)(s32, s32 *, s32);
extern s32 func_00128B58(Out_127BC0, s32, s32 *, char *, ...);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00128B08 */
extern void func_00127A48(s32);
s32 func_00128B08(s32 a, s32 b, s32 c) {
    if (c != 0) {
        func_00127A48(c);
    }
    return 1;
}
/* localdecomp:end func_00128B08 */

/* localdecomp:start func_00128B30 */
extern void func_00127AF8(s32);
s32 func_00128B30(s32 a, s32 b, s32 c) {
    if (c != 0) {
        func_00127AF8(c);
    }
    return 1;
}
/* localdecomp:end func_00128B30 */

/* localdecomp:start func_00128B58 */
typedef s32 (*Out_00120730)(s32, s32 *, s32);
typedef char *va_list_1216C8;
s32 func_00128B58(Out_00120730 out, s32 ctx, s32 *p, char *fmt, ...) {
    extern s32 func_00127D98();
    va_list_1216C8 ap;
    s32 n;
    ap = (char *)__builtin_next_arg(fmt)
         - (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8);
    n = func_00127D98(out, ctx, *p, fmt, ap);
    *p -= n;
    return n;
}
/* localdecomp:end func_00128B58 */
