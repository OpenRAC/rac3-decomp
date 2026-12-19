#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    u8 b[4];
} B4_12BBB8;

extern s32 D_0019DDB0[];
extern u8 D_001C6EC0[];
extern u8 D_001C6EE8[];
extern u8 D_001C6CC0_12BBB8[];
extern s32 func_00129C38(void *, u32, s32);
extern s32 func_00129E18();

LINKER_REMNANT("asm/mp_core/remnants", func_0012BBA8);
/* localdecomp:start func_0012BBB8 */
s32 func_0012BBB8(void)
{
    s32 i;

    if (D_0019DDB0[0] < 0) {
        for (;;) {
            if (func_00129C38(D_001C6EC0, 0x80000006, 0) < 0) {
                return -1;
            }
            if (*(s32 *)(D_001C6EC0 + 0x24) != 0) {
                D_0019DDB0[0] = 0;
                if (func_00129E18(D_001C6EC0, 0xFF, 0, 0, 0, D_001C6CC0_12BBB8, 4, 0, 0) < 0) {
                    return 0xFFFEFFFF;
                }
                *(B4_12BBB8 *)D_001C6EE8 = *(B4_12BBB8 *)D_001C6CC0_12BBB8;
                return 0;
            }
            i = 0x100000;
            while (--i != -1) {
            }
        }
    }
    return 0;
}
/* localdecomp:end func_0012BBB8 */
