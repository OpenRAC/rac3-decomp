#include "common.h"
#include "names/boot_elf.h"
#include "structs/globals_system.h"
#include "structs/libc_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 116F80.c's earlier functions */


/* `get_reent`: returns the global pointer stored at `libc_impure_ptr`.
   Retail reaches `libc_impure_ptr` through lui/%lo, so the global is declared as an
   unsized array (never small data) and read at offset 0. */


typedef char *va_list_11AF48;


typedef void (*SigFn_11B168)(s32);


/* declarations of 11B2E8.c's earlier functions */


/* localdecomp:start func_0011BD18 */
/* Returns the first occurrence of lookfor within searchee, or 0 if there is none. An empty
   searchee matches only an empty lookfor. */
char *find_substring(const char *searchee, const char *lookfor) {
    if (*searchee == 0) {
        if (*lookfor) {
            return 0;
        }
        return (char *)searchee;
    }
    while (*searchee) {
        s32 i = 0;
        while (1) {
            if (lookfor[i] == 0) {
                return (char *)searchee;
            }
            if (lookfor[i] != searchee[i]) {
                break;
            }
            i++;
        }
        searchee++;
    }
    return 0;
}
/* localdecomp:end func_0011BD18 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0011BD9C);
