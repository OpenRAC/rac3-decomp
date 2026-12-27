#include "common.h"
#include "names/boot_elf.h"
#include "structs/globals_movie.h"
#include "structs/pad.h"
#include "structs/movie_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3AF4B8.c's earlier functions (tools/port_from_us.py) */
typedef s32 (*FN_A9EF0)();
typedef s32 (*FN_AA0B8)();

/* localdecomp:start func_003B03F8 */
/* Empty here: called with an error message string when a movie player step fails, so probably a
   stripped error report. */
s32 movie_error_message_front(void) {
}
/* localdecomp:end func_003B03F8 */
