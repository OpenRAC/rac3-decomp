#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3BD648.c's earlier functions */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);

extern u8 D_001DA2A0[];
extern s32 D_001DA2B0[];
extern f32 D_001DA2B4[];
extern f32 D_001DA2B8[];
/* localdecomp:start func_003BD760 */
extern u8 D_001DA2A0[];
extern s32 D_001DA2B0[];
extern f32 D_001DA2B4[];
extern f32 D_001DA2B8[];
extern void func_003C5458(void *, s32, f32, f32);
/* Draw callback that renders the glow sprite whose position, color, size and offset toward the
   camera were stored by func_003BD938. */
void func_003BD760(void) {
    func_003C5458(D_001DA2A0, D_001DA2B0[0], D_001DA2B4[0], D_001DA2B8[0]);
}
/* localdecomp:end func_003BD760 */
