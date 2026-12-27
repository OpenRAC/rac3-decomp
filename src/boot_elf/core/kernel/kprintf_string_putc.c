#include "common.h"
#include "names/boot_elf.h"
#include "structs/kernel_request.h"
#include "structs/kernel_thread_params.h"
#include "structs/kernel_semaphore_params.h"
#include "structs/kernel_thread_status.h"
#include "structs/globals_system.h"
#include "structs/kernel_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */


/* localdecomp:start func_00121620 */
/* Character callback that writes into a bounded string. Stores ch and advances the cursor while
   room remains, always using the last slot for the terminating zero; a value of 0x100 or more
   terminates the string and returns 0, otherwise returns 1. */
s32 kprintf_string_putc(char **cursor, s32 *room, s32 ch) {
    char *dest;
    if (*room == 0) {
        return 1;
    }
    if (ch < 0x100) {
        if (*room == 1) {
            ch = 0;
        }
        dest = *cursor;
        *dest = ch;
        dest++;
        *cursor = dest;
        *room = *room - 1;
        return 1;
    }
    *(*cursor) = 0;
    return 0;
}
/* localdecomp:end func_00121620 */
