#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start module_load_buffer_wrapper */
extern s32 * module_start_buffer();
/* module_load_buffer_wrapper: Forward to the module buffer loader. The caller supplies
 * address, length, arguments and a status pointer although the matched wrapper has a void
 * signature. */
void module_load_buffer_wrapper(void) {
    module_start_buffer();
}
/* localdecomp:end module_load_buffer_wrapper */
