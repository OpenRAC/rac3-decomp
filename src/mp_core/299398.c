#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00299398(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00299398 */
#include "vu0.h"
extern u32 *D_002446A8_00299398;
extern u8 D_00242970[];
void func_00299398(void) {
    D_002446A8_00299398[0] = 0x30000004;
    D_002446A8_00299398[1] = (u32)D_00242970;
    D_002446A8_00299398[2] = 0;
    D_002446A8_00299398[3] = 0x50000004;
    D_002446A8_00299398 += 4;
}
/* localdecomp:end func_00299398 */
