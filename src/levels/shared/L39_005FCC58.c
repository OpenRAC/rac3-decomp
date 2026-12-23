#include "common.h"

/* localdecomp:start func_L39_005FCC58 */
extern u32 D_L39_002412DC;
extern s32 D_L39_0049A680[];
extern s32 D_L39_00242920;
extern s32 D_L39_0024CAD8_b;
extern s32 D_L39_0024CAD8;
extern void func_003A90A0(void);

/* Sets the display list buffer size from a per-level table (0x120000 for levels 39 to 59) and a
   second size of 0x1E000, then calls the video buffer setup. */
void func_L39_005FCC58(void) {
    u32 level = D_L39_002412DC;
    u32 level_raw = level;
    if (level >= 37) {
        level = 0;
    }
    D_L39_00242920 = 0x1E000;
    D_L39_0024CAD8_b = D_L39_0049A680[level];
    if (level_raw - 39 < 21) {
        D_L39_0024CAD8 = 0x120000;
    }
    func_003A90A0();
}
/* localdecomp:end func_L39_005FCC58 */
