#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0012C740 */
extern char D_001B45A0[];
extern char D_001B45B0[];
s32 func_0012C740(char *s) {
    extern void func_00128BF0(char *, ...);
    extern void func_00129490(s32);
    extern void func_00129630(void);
    extern s32 func_0012C570(const char *, s32);
    char buf[0x50];
    char *q = D_001B45A0;
    char *p = s;
    char *d;
    while (*p) {
        p++;
    }
    if ((unsigned int)(p + 11 - s) > 80) {
        func_00128BF0(D_001B45B0, s);
        return 0;
    }
    func_00129490(0);
    func_00129630();
    d = buf;
    while (*q) {
        *d++ = *q++;
    }
    while (*s) {
        *d++ = *s++;
    }
    *d = 0;
    return func_0012C570(buf, 0);
}
/* localdecomp:end func_0012C740 */
