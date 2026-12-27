#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/kernel/ksnprintf.h"
#include "structs/kernel_request.h"
#include "structs/kernel_thread_params.h"
#include "structs/kernel_semaphore_params.h"
#include "structs/kernel_thread_status.h"
#include "structs/globals_system.h"
#include "structs/kernel_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void boot_serial_printf(const char *, ...);
/* --- end of declarations from other files --- */

extern s32 DIntr(void);
extern s32 EIntr(void);

/* localdecomp:start func_00121718 */
extern s32 kprintf_format_00121718(void *, void *, s32, s32, void *);
extern s32 kprintf_string_putc(void);

/* Formats the trailing arguments according to the format in a2 into the buffer at a0, of size
   a1, and returns the formatter's count. Probably a small snprintf. */
s32 ksnprintf(s32 buffer, s32 size, s32 format, ...) {
    return kprintf_format_00121718(kprintf_string_putc, &buffer, size, format, (char *)__builtin_next_arg(format) - 0x28);
}
/* localdecomp:end func_00121718 */

/* localdecomp:start func_00121760 */
extern s32 deci2_putchar_output();
extern s32 kprintf_format();
extern s32 DIntr();
extern s32 EIntr();
/* printf that writes through the DECI2 putchar callback, with interrupts disabled while it
   formats; they are re-enabled only if they were on before. */
void kprintf(char *format, ...) {
    s32 cursor;
    s32 interrupts_were_on;
    char *args;
    cursor = 0;
    interrupts_were_on = DIntr();
    args = (char *)__builtin_next_arg(format) - 0x38;
    kprintf_format(deci2_putchar_output, &cursor, 0xFFFFFFFF, format, args);
    if (interrupts_were_on != 0) {
        EIntr();
    }
}
/* localdecomp:end func_00121760 */

/* localdecomp:start func_001217E0 */
extern s32 serial_putchar_output();
/* printf that writes through the serial putchar callback, with interrupts disabled while it
   formats; they are re-enabled only if they were on before. */
void boot_serial_printf(const char *format, ...) {
    s32 cursor;
    s32 interrupts_were_on;
    char *args;
    cursor = 0;
    interrupts_were_on = DIntr();
    args = (char *)__builtin_next_arg(format) - 0x38;
    kprintf_format(serial_putchar_output, &cursor, 0xFFFFFFFF, format, args);
    if (interrupts_were_on != 0) {
        EIntr();
    }
}
/* localdecomp:end func_001217E0 */
