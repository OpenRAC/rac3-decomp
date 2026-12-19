#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00194EA0 */
void func_00194EA0(u8 *d, u8 *s, s32 n) {
    s32 i;
    for (i = 0; i < n; i++) {
        d[i] = s[i];
    }
}
/* localdecomp:end func_00194EA0 */

/* localdecomp:start func_00194ED8 */
extern s32 func_00194A38(s32);
extern s32 func_00193590(void);
extern s32 func_00194970(s32, s32, void *, u8 *);
extern u8 D_002410E4_00194ED8;
__asm__(".extern D_002410E4_00194ED8, 16");
s32 func_00194ED8(s32 lba, s32 sectors, void *buf) {
    u8 mode[4];
    mode[0] = 0x20;
    mode[1] = D_002410E4_00194ED8;
    mode[2] = 0;
    mode[3] = 0;
    func_00194970(lba, sectors, buf, mode);
    func_00194670();
    func_00193590();
    return func_00194A38(0);
}
/* localdecomp:end func_00194ED8 */
