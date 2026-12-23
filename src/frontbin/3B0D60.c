#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003B0F90(s32);
extern void func_003B0FE0(void);
extern void func_003B0D60();
/* --- end of declarations from other files --- */

ASM_FUNC("asm/handwritten", func_003B0D60);

/* localdecomp:start func_003B0F50 */
#include "cpu.h"
extern volatile s32 D_001DA0D8;
__asm__(".extern D_001DA0D8, 16");
extern volatile s32 *D_001DA088;

s32 func_003B0F50(void);

/* Vertical blank handler of the movie player: when D_001DA0D8 is set, drops the oldest frame
   from the decoded frame queue and clears the flag. Returns 0. */
s32 func_003B0F50(void) {
    extern void func_003B2DA0(volatile s32 *);

    if (D_001DA0D8) {
        func_003B2DA0(D_001DA088);
        D_001DA0D8 = 0;
    }
    CpuSync();
    CpuEnableInt();
    return 0;
}
/* localdecomp:end func_003B0F50 */

/* localdecomp:start func_003B0F90 */
extern s32 func_12C908(s32);
extern s32 D_001D5520;
extern volatile s32 D_001DA0D0_003B0F90[];
extern volatile s32 D_001DA0D4[];
/* Starts showing movie frames. Unless the display mode flag D_001D5520 is set, it first waits
   until func_0012C908 (vertical sync) stops returning field, then sets D_001DA0D0 and clears
   D_001DA0D4. */
void func_003B0F90(s32 field) {
    while (func_12C908(0) == field && D_001D5520 == 0) {
    }
    D_001DA0D0_003B0F90[0] = 1;
    D_001DA0D4[0] = 0;
}
/* localdecomp:end func_003B0F90 */

/* localdecomp:start func_003B0FE0 */
extern s32 D_001DA0D0[];

/* Stops showing movie frames by clearing D_001DA0D0. */
void func_003B0FE0(void) {
    D_001DA0D0[0] = 0;
}
/* localdecomp:end func_003B0FE0 */
