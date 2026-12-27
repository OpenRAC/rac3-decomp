#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/kernel/deci2_putchar.h"
#include "structs/kernel_request.h"
#include "structs/kernel_thread_params.h"
#include "structs/kernel_semaphore_params.h"
#include "structs/kernel_thread_status.h"
#include "structs/globals_system.h"
#include "structs/kernel_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */


/* localdecomp:start func_001205B8 */
extern int deci2_line_length;
extern char deci2_line_buffer[];
extern s32 kputs();

/* Adds a character to a line buffer and prints the buffer when a newline arrives or it is nearly
   full. */
void deci2Putchar(int ch)
{
    int length;

    if (deci2_line_length >= 0x7E) {
        deci2_line_length = 0;
        deci2_line_buffer[0x7F] = 0;
        kputs(deci2_line_buffer);
    }
    length = deci2_line_length;
    if (ch == '\n') {
        deci2_line_length = 0;
        deci2_line_buffer[length] = ch;
        deci2_line_buffer[length + 1] = 0;
        kputs(deci2_line_buffer);
        return;
    }
    deci2_line_length = length + 1;
    deci2_line_buffer[length] = ch;
}
/* localdecomp:end func_001205B8 */
