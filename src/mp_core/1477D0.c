#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
void func_001477D0(void *s, char *fmt, int x);
/* --- end of declarations from other files --- */

/* localdecomp:start func_001477D0 */
extern s32 func_00147778();
int func_00128BA8(char *buf, int n, const char *fmt, ...);
void func_001477D0(void *s, char *fmt, int x) {
    char buf[0x100];
    func_00128BA8(buf, 0x100, fmt, x);
    func_00147778(s, buf);
}
/* localdecomp:end func_001477D0 */

/* localdecomp:start func_00147810 */
extern s32 func_0012CD60(void);
int func_0012CD60(void);
int func_0012CDB0(void);
extern s32 func_0012CDB0(void);
void func_00147810(s32 a) {
    s32 r;
    r = func_0012CD60();
    *(volatile s32 *)0x1000F590 = *(volatile s32 *)0x1000F520 | 0x10000;
    *(volatile s32 *)0x1000B000 = a;
    *(volatile s32 *)0x1000F590 = *(volatile s32 *)0x1000F520 & 0xFFFEFFFF;
    if (r != 0) {
        func_0012CDB0();
    }
}
/* localdecomp:end func_00147810 */
