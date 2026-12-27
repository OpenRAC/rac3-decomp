#include "common.h"
#include "names/boot_elf.h"
#include "structs/globals_system.h"
#include "structs/libc_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 116F80.c's earlier functions */

extern void *libc_impure_ptr[];


/* `get_reent`: returns the global pointer stored at `libc_impure_ptr`.
   Retail reaches `libc_impure_ptr` through lui/%lo, so the global is declared as an
   unsized array (never small data) and read at offset 0. */


LINKER_REMNANT("asm/boot_elf/remnants", func_001192F0);

/* localdecomp:start func_001192F8 */
/* newlib's _localeconv_r (locale.c): the C locale's struct lconv, for any reent */
extern u8 libc_c_locale_lconv[];
/* Returns the C locale, the only one there is. */
void *localeconv_r(void *reent) {
    return libc_c_locale_lconv;
}
/* localdecomp:end func_001192F8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00119308);

/* localdecomp:start func_00119310 */
extern void *localeconv_r(void *);
/* Returns the locale's numeric and monetary formatting table for the current reentrancy
   structure. */
void *libc_localeconv(void) {
    return localeconv_r(libc_impure_ptr[0]);
}
/* localdecomp:end func_00119310 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0011932C);
