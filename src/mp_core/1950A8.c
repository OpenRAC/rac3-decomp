#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_001950A8 */
extern void func_00194670(void);
extern s32 func_00193590(void);
extern void func_00193DF0(void);
extern s32 func_001372E8(s32);
extern s32 func_00136E48(void);
extern s32 func_001331A0(s32, s32);
extern s32 func_0013A9D8(s32 a0);
extern void func_00126D00(int n);
extern s32 func_0013C878(s32 port, s32 slot);
extern s32 func_0013C120(s32 request);
extern s32 func_0013C4E8(void);
extern void func_0013C090(void);
extern s32 func_0013B838(s32 mode, s32 *cmd, s32 *result);
extern s32 func_0013B188(void);

void func_001950A8(void) {
    s32 i;

    func_00194670();
    func_00193590();
    func_00193DF0();
    func_001372E8(0);
    func_00136E48();
    func_001331A0(0, 0);
    func_0013A9D8(0);
    func_00126D00(2);
    for (i = 0; i < 8; i++) {
        func_0013C878(i >= 4, i % 4);
    }
    func_0013C120(0);
    func_0013C120(1);
    func_0013C4E8();
    func_0013C090();
    func_0013B838(0, 0, 0);
    func_0013B188();
    *(volatile unsigned long *)0x12000000 = 4;
    *(volatile unsigned long *)0x120000E0 = 0;
}
/* localdecomp:end func_001950A8 */
