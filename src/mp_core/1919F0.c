#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00125F40();
extern void func_001919F0(void);
/* --- end of declarations from other files --- */

extern s32 D_001A37B0;
extern s32 func_00191A40(void);
extern s32 func_00125F40(s32 cause, s32 (*handler)(void), s32 next);
extern s32 func_00126D68(s32 cause);

/* localdecomp:start func_001919F0 */
void func_001919F0(void) {
    D_001A37B0 = func_00125F40(9, func_00191A40, 0);
    *(volatile u32 *)0x10000000 = 0;
    *(volatile u32 *)0x10000010 = 0x282;
    func_00126D68(9);
}
/* localdecomp:end func_001919F0 */
