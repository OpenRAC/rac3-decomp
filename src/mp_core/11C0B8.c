#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern char *func_0011C0B8(void *, const char *, s32 *);
/* --- end of declarations from other files --- */

extern char ***D_0019D588;
extern void func_0011A6D0(void *);
extern void func_0011A6D8(void *);
extern s32 func_00120B70(const char *, const char *, u32);

/* localdecomp:start func_0011C0B8 */
char *func_0011C0B8(void *reent_ptr, const char *name, s32 *offset) {
    const char *c;
    s32 len;
    char **p;

    func_0011A6D0(reent_ptr);
    if (*D_0019D588 == 0)
        return 0;
    len = 0;
    for (c = name; *c && *c != '='; ++c)
        len++;
    for (p = *D_0019D588; *p; ++p)
        if (!func_00120B70(*p, name, len) && *(c = *p + len) == '=') {
            *offset = p - *D_0019D588;
            func_0011A6D8(reent_ptr);
            return (char *)(++c);
        }
    func_0011A6D8(reent_ptr);
    return 0;
}
/* localdecomp:end func_0011C0B8 */
LINKER_REMNANT("asm/mp_core/remnants", func_0011C200);
