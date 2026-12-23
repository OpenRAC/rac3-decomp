#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern int D_001DA050[];

/* localdecomp:start func_003AA328 */
extern int D_001DA050[];
extern u32 *D_001DA050_g;
extern u8 D_001D8030;
/* Appends a reference to the prepared 3-quadword GIF packet D_001D8030 at the write pointer
   (probably a preset of GS register state). */
void func_003AA328(void) {
    ((u32 *)D_001DA050[0])[0] = 0x30000003;
    ((u32 *)D_001DA050[0])[1] = (u32)&D_001D8030;
    ((u32 *)D_001DA050[0])[2] = 0;
    ((u32 *)D_001DA050[0])[3] = 0x50000003;
    D_001DA050_g = (u32 *)D_001DA050[0] + 4;
}
/* localdecomp:end func_003AA328 */
