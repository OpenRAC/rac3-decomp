#include "common.h"

/* localdecomp:start func_L39_0059A578 */
typedef struct {
    u8 pad00[0x18];
    s16 saved_level;
    u8 pad1A[0x17C - 0x1A];
    s32 autosave_pending;
} S_0059A578;
extern S_0059A578 D_001A43E0;
extern s32 D_001D71E4_sda;
extern s32 D_L39_0024BB40_0059A578 __attribute__((section(".sdata")));
extern s32 D_L39_002412DC;
__asm__(".extern D_L39_002412DC, 16");
extern s32 D_L39_00240400;
__asm__(".extern D_L39_00240400, 16");
extern s32 D_L39_002403FC;
__asm__(".extern D_L39_002403FC, 16");
extern void func_L01_003D4C00_0059A578(s32 *);

/* Records a level change request for the given level and saves the current level as the previous
   one. For level -1 it also drops a pending autosave, resets a non-negative saved level to -1
   and clears bit 0x200 of the menu flags. */
void func_L39_0059A578(s32 level) {
    s32 level_copy = level;
    s32 new_level;
    func_L01_003D4C00_0059A578(&level_copy);
    new_level = level_copy;
    D_001D71E4_sda = 1;
    D_L39_00240400 = D_L39_002412DC;
    D_L39_0024BB40_0059A578 = new_level;
    if (new_level == -1) {
        if (D_001A43E0.autosave_pending != 0) {
            D_001A43E0.autosave_pending = 0;
        }
        if (D_001A43E0.saved_level >= 0) {
            D_001A43E0.saved_level = new_level;
        }
        D_L39_002403FC &= ~0x200;
    }
}
/* localdecomp:end func_L39_0059A578 */
