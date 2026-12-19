#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00192548(s32 mode);
/* --- end of declarations from other files --- */

extern s32 D_001A37F0;
extern s32 func_00128D38(s32, s32);
extern s32 D_001A37F0;
extern void func_00129090(u32);
extern void func_0012E668(u32);

/* localdecomp:start func_00192548 */
void func_00192548(s32 mode) {
    if (mode == 1) {
        D_001A37F0 = 0;
        func_00128D38(1, 0);
    }
}
/* localdecomp:end func_00192548 */

/* localdecomp:start func_00192570 */
void func_00192570(void) {
    D_001A37F0 = 0;
    func_00129090(0x80000018);
    func_0012E668(0x80000014);
}
/* localdecomp:end func_00192570 */
