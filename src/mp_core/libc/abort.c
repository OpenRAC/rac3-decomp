#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00118E80 */
extern void func_0011FEF8(s32);
extern void mp_exit(s32) __attribute__((noreturn));
/* abort: Raise signal 6 (SIGABRT) and terminate with status 1 if the handler returns. Never
 * returns. */
void func_00118E80(void) {
    while (1) {
        func_0011FEF8(6);
        mp_exit(1);
    }
}
/* localdecomp:end func_00118E80 */

/* localdecomp:start assert_failed */
typedef struct AssertContext_116F98 {
    u8 pad0[0xC];
    void *errorStream;
} AssertContext_116F98;
extern void *mp_libc_context[];
extern char mp_assert_format[];
extern s32 func_0011AD78(void *, char *, ...);
extern void func_00118E80(void);

/* assert_failed: Print the failed expression, source file and line on the current error
 * stream, then abort. */
void assert_failed(char *file, s32 line, char *expression) {
    func_0011AD78(((AssertContext_116F98 *)mp_libc_context[0])->errorStream, mp_assert_format, expression, file, line);
    func_00118E80();
}
/* localdecomp:end assert_failed */
TEXT_FILL(1);
