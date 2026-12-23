#include "common.h"

/* localdecomp:start func_L01_00480EB8 */
extern s32 D_L01_001D8390;

extern s32 func_0039BC70(s32, void *);
extern void func_003B6578();
/* Asks the save system to create the save data in slot 0, restarting the save screen afterwards,
   and sets D_L01_001D8390. Returns 0 for a bad slot. */
s32 func_L01_00480EB8(void) {
    s32 result = func_0039BC70(0, func_003B6578);
    D_L01_001D8390 = 1;
    return result;
}
/* localdecomp:end func_L01_00480EB8 */

/* localdecomp:start func_L01_00480EE8 */
extern s32 D_L01_001D8390;

extern s32 func_0039BC70(s32, void *);
extern void func_003B6578();
/* Same as func_L01_00480EB8. */
s32 func_L01_00480EE8(void) {
    s32 result = func_0039BC70(0, func_003B6578);
    D_L01_001D8390 = 1;
    return result;
}
/* localdecomp:end func_L01_00480EE8 */
