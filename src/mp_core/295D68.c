#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
extern void func_00295D68(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00295D68 */
extern s32 func_00295CB8_00295D68(s32, s32, s32);
extern u8 D_0024140C_00295D68;
void func_00295D68(void) {
    if (func_00295CB8_00295D68(0x1C, 8, 0)) return;
    if (func_00295CB8_00295D68(8, 8, 0)) return;
    if (func_00295CB8_00295D68(8, 0x1B, 0)) return;
    if (func_00295CB8_00295D68(8, 0x1C, 0)) return;
    if (func_00295CB8_00295D68(-1, 8, 0x11)) return;
    if (D_0024140C_00295D68 != 0) func_00295CB8_00295D68(8, -1, 0x12);
}
/* localdecomp:end func_00295D68 */
