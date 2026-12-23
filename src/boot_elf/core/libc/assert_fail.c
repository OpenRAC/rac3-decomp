#include "common.h"
#include "names/boot_elf.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00116F80 */
extern void libc_raise(s32);
extern void program_terminate(s32) __attribute__((noreturn));
/* Raises signal 6 and then exits with status 1. Never returns. */
void libc_abort(void) {
    while (1) {
        libc_raise(6);
        program_terminate(1);
    }
}
/* localdecomp:end func_00116F80 */

/* localdecomp:start func_00116F98 */
typedef struct AssertReent {
    u8 pad0[0xC];
    void *err;
} AssertReent;
extern void *libc_impure_ptr[];
extern char libc_assert_format[];
extern s32 libc_fprintf(void *, char *, ...);
extern void libc_abort(void);

/* Reports a failed assertion on the current error stream (expression, file and line) and aborts. */
void assert_fail(char *file, s32 line, char *expr) {
    libc_fprintf(((AssertReent *)libc_impure_ptr[0])->err, libc_assert_format, expr, file, line);
    libc_abort();
}
/* localdecomp:end func_00116F98 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00116FCC);
