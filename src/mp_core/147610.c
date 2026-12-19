#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
void func_00147610(void);
extern void func_00147610();
extern void func_00147610(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00147610 */
extern s32 func_0012CD60(void);
extern s32 func_0012CDB0(void);

void func_00147610(void) {
    s32 r;
    volatile s32 *p7;
    volatile s32 *p8;

    r = func_0012CD60();
    p7 = (volatile s32 *)0x1000F520;
    p8 = (volatile s32 *)0x1000F590;
    *p8 = *p7 | 0x10000;
    *(volatile s32 *)0x1000B000 = 0;
    *(volatile s32 *)0x1000B400 = 0;
    *p8 = *p7 & 0xFFFEFFFF;
    if (r != 0) {
        func_0012CDB0();
    }
    *(volatile s32 *)0x1000B020 = 0;
    *(volatile s32 *)0x1000B420 = 0;
    *(volatile s32 *)0x10002010 = 0x40000000;
}
/* localdecomp:end func_00147610 */
