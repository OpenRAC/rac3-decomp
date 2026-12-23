#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3BEE98.c's earlier functions */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003BF0E0();

typedef struct { u8 pad[0x34]; u16 mode_bits; u8 pad2[0x74]; s16 class_id; } S_3B9BE8;
extern s32 D_001D4B60[];
extern u8 func_00381CB0(void);
/* localdecomp:start func_003BF0E0 */
/* Sets up one moby of a newly started scene: sets mode bit 2, and also bit 1 on class 0x50A when
   the current armor is number 4 or a skin is worn. */
void func_003BF0E0(S_3B9BE8 *moby) {
    if (moby->class_id == 0x50A) {
        if (D_001D4B60[0] == 4 || ((s32 (*)(void))func_00381CB0)() > 0) {
            moby->mode_bits |= 1;
        }
    }
    moby->mode_bits |= 2;
}
/* localdecomp:end func_003BF0E0 */
