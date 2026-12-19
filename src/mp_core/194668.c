#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00194668 */
void func_00194668(void) {
}
/* localdecomp:end func_00194668 */

/* localdecomp:start func_00194670 */
void func_00194670(void) {
}
/* localdecomp:end func_00194670 */

/* localdecomp:start func_00194678 */
extern s32 D_00240B8C;
extern s32 D_00240BC8;
extern s32 func_00193590(void);
extern s32 func_00194A38(s32);
extern s32 func_00193F90(s32, s32, void *);
s32 func_00194678(s32 a, s32 b, s32 c, s32 d) {
    s32 buf[4];
    if (D_00240B8C == 1) return 0;
    if (D_00240BC8 != 0) {
        while (func_00193590() != 0);
    }
    func_00194A38(0);
    buf[0] = a;
    buf[1] = b;
    buf[2] = c;
    buf[3] = d;
    return D_00240B8C = func_00193F90(0x2A, 0x10, buf);
}
/* localdecomp:end func_00194678 */
