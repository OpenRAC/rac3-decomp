#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00193820 */
__asm__(".extern D_00240B80, 4");
__asm__(".extern D_00240B84, 4");
extern s32 D_00240B84;
extern s32 *D_00240B80;
extern void func_00126B28(void *, void *);
void func_00193820(s32 *p, s32 n) {
    D_00240B84 = n;
    D_00240B80 = p;
    p[n + 1] = 0;
    p[0] = 0;
    func_00126B28(p, (u8 *)p + 3);
    p = &p[n + 1];
    func_00126B28(p, (u8 *)p + 3);
}
/* localdecomp:end func_00193820 */
