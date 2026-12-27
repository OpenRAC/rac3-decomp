#include "common.h"
#include "names/boot_elf.h"
#include "structs/kernel_print_output.h"
#include "structs/kernel_request.h"
#include "structs/kernel_thread_params.h"
#include "structs/kernel_semaphore_params.h"
#include "structs/kernel_thread_status.h"
#include "structs/globals_system.h"
#include "structs/kernel_types.h"
#include "structs/sif_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 format_to_output(PrintOutput *, s32, s32 *, char *, ...);
/* --- end of declarations from other files --- */


/* localdecomp:start func_00121678 */
extern void deci2Putchar(s32);
/* Character output callback for the formatter: sends c through `deci2Putchar` (the DECI2 putchar)
   unless it is 0. Always returns 1; the first two arguments are unused. */
s32 deci2_putchar_output(s32 cursor, s32 remaining, s32 ch) {
    if (ch != 0) {
        deci2Putchar(ch);
    }
    return 1;
}
/* localdecomp:end func_00121678 */

/* localdecomp:start func_001216A0 */
extern void serialPutchar(s32);
/* Character output callback for the formatter: sends c through `serialPutchar` (the serial
   putchar) unless it is 0. Always returns 1; the first two arguments are unused. */
s32 serial_putchar_output(s32 cursor, s32 remaining, s32 ch) {
    if (ch != 0) {
        serialPutchar(ch);
    }
    return 1;
}
/* localdecomp:end func_001216A0 */

/* localdecomp:start func_001216C8 */
typedef char *va_list_1216C8;
/* Runs the formatter with the trailing arguments, sending characters to out with context ctx and
   a limit of *remaining. Subtracts the number of characters produced from *remaining and returns
   that number. */
s32 format_to_output(PrintOutput *out, s32 ctx, s32 *remaining, char *fmt, ...) {
    extern s32 kprintf_format();
    va_list_1216C8 ap;
    s32 written;
    ap = (char *)__builtin_next_arg(fmt)
         - (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8);
    written = kprintf_format(out, ctx, *remaining, fmt, ap);
    *remaining -= written;
    return written;
}
/* localdecomp:end func_001216C8 */
