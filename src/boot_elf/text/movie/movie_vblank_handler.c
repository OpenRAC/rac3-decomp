#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003B1348(s32);
extern void func_003B1398(void);
extern void func_003B1118();
/* --- end of declarations from other files --- */

ASM_FUNC("asm/boot_elf/handwritten", func_003B1118);

/* localdecomp:start func_003B1308 */
#include "cpu.h"
extern volatile s32 D_001DA0D8;
__asm__(".extern D_001DA0D8, 16");
extern volatile s32 *D_001DA088;
extern s32 func_003B1308(void);

/* GIF DMA completion handler for movie playback: if D_001DA0D8 is set, releases the frame at the
   head of the output queue and clears the flag. */
s32 func_003B1308(void) {
    extern void func_003B3158(volatile s32 *);

    if (D_001DA0D8) {
        func_003B3158(D_001DA088);
        D_001DA0D8 = 0;
    }
    CpuSync();
    CpuEnableInt();
    return 0;
}
/* localdecomp:end func_003B1308 */

/* localdecomp:start func_003B1348 */
extern s32 func_12C908(s32);
extern s32 D_001D5520;
extern volatile s32 D_001DA0D0_003B1348[];
extern volatile s32 D_001DA0D4[];
/* Waits until the field reported by func_12C908 differs from `field` (or D_001D5520 is set),
   then turns on movie frame display. */
void func_003B1348(s32 field) {
    while (func_12C908(0) == field && D_001D5520 == 0) {
    }
    D_001DA0D0_003B1348[0] = 1;
    D_001DA0D4[0] = 0;
}
/* localdecomp:end func_003B1348 */

/* localdecomp:start func_003B1398 */
extern s32 D_001DA0D0[];

/* Turns movie frame display off by clearing D_001DA0D0. */
void func_003B1398(void) {
    D_001DA0D0[0] = 0;
}
/* localdecomp:end func_003B1398 */
