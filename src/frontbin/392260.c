#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00392260(s32, long, long);
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00392260 */
/* the copy of func_00392640 */
extern unsigned long D_001D07E8[];
/* Sets the color in the prebuilt packet at D_001D07B0 (probably the screen clear color), with
   alpha 0x80. */
void func_00392260(s32 red, long green, long blue) {
    D_001D07E8[0] = red | (green << 8) | (blue << 0x10) | (unsigned long)0x80000000;
}
/* localdecomp:end func_00392260 */

extern unsigned long D_001D07E8[];
