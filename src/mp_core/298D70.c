#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00298D70(u32);
extern void func_00298D70(u32 a);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00298D70 */
extern void func_00280108();
void func_00298D70(u32 a) {
    while (*(volatile u32 *)0x10008000 & 0x100) {
        func_00280108(0x10);
    }
    *(volatile u32 *)0x10008020 = 0;
    *(volatile u32 *)0x10008030 = a & 0xFFFFFFF;
    *(volatile u32 *)0x10008000 = 0x145;
    while (*(volatile u32 *)0x10008000 & 0x100) {
        func_00280108(0x10);
    }
}
/* localdecomp:end func_00298D70 */
