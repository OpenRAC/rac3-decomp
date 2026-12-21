#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern u8 mp_locale_conventions[];

LINKER_REMNANT("asm/mp_core/remnants", func_0011C208);

/* localdecomp:start locale_conventions */
/* locale_conventions: Return the fixed locale record used by formatted output. Its first
 * pointer supplies the decimal separator. */
u8 *locale_conventions(void *context) {
    return mp_locale_conventions;
}
/* localdecomp:end locale_conventions */

LINKER_REMNANT("asm/mp_core/remnants", func_0011C220);

/* localdecomp:start func_0011C228 */
extern void *mp_libc_context[];
extern u8 *locale_conventions(void *);
/* localeconv: Fetch the locale record for the current context and return it to the floating
 * point formatter. */
void *func_0011C228(void) {
    return locale_conventions(mp_libc_context[0]);
}
/* localdecomp:end func_0011C228 */
TEXT_FILL(1);
