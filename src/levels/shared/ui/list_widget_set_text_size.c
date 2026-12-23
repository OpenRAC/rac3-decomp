#include "common.h"

/* localdecomp:start func_L39_005E8F98 */
extern s32 func_003B9E50(void);
extern s32 func_L01_00517538(s32, f32, f32);
/* Sets the size of the text element of one list widget cell; the list, column and row pass
   straight through to the element lookup. */
void func_L39_005E8F98(f32 width, f32 height) {
    func_L01_00517538(func_003B9E50(), width, height);
}
/* localdecomp:end func_L39_005E8F98 */
