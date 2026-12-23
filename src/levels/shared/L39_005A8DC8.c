#include "common.h"

/* localdecomp:start func_L39_005A8DC8 */
extern s32 D_L39_00242A50;
extern s32 *D_L39_00241120;
__asm__(".extern D_L39_00242A50, 16");
__asm__(".extern D_L39_00241120, 16");
extern void func_L39_006073C8(void *, s32);

/* Calls func_L39_006073C8 on the interface object's block at +0x1FCA8 once for each local
   player. */
void func_L39_005A8DC8(void) {
    s32 i;
    if (D_L39_00242A50 != 0) {
        for (i = 0; i < *D_L39_00241120; i++) {
            func_L39_006073C8((void *)(D_L39_00242A50 + 0x1FCA8), i);
        }
    }
}
/* localdecomp:end func_L39_005A8DC8 */
