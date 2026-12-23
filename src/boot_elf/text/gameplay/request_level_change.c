#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */


typedef struct { u8 pad[0x18]; s16 h18; u8 pad2[0x17C - 0x1A]; s32 x17C; } S_38E5B8;
extern S_38E5B8 D_00142430_003931D0[];
extern s32 D_001D5B74;
extern s32 D_001D9D04;
extern s32 D_001D545C;
extern s32 D_001D4CF0;
extern s32 D_001D4CEC_003931D0;
extern void func_0039F008(s32, s32);
/* localdecomp:start func_003931D0 */
/* the copy of func_00392DF0 */
/* from the US decomp's func_0038E5B8 (rac3-uya-decomp); the types and externs are the file's */
__asm__(".extern D_001D5B74, 4");
__asm__(".extern D_001D9D04, 4");
extern void func_003932D0(void);
/* Requests a change to the given level, after remapping it. A level of -1 also clears some state
   in D_00142430 and D_001D4CEC. With save set, it calls func_003932D0 and then records the level
   (the current one when the request was 0x18). */
void func_003931D0(s32 level, s32 save) {
    s32 requested = level;
    s32 next_level;
    S_38E5B8 *p;
    func_00393120(&requested);
    next_level = requested;
    D_001D5B74 = 1;
    D_001D4CF0 = D_001D545C;
    D_001D9D04 = next_level;
    if (next_level == -1) {
        p = D_00142430_003931D0;
        if (p->x17C != 0) p->x17C = 0;
        if (p->h18 >= 0) p->h18 = next_level;
        D_001D4CEC_003931D0 &= ~0x200;
    }
    if (save != 0) {
        func_003932D0();
        if (requested != 0x18) func_0039F008(0, D_001D9D04);
        else func_0039F008(0, D_001D4CF0);
    }
}
/* localdecomp:end func_003931D0 */
