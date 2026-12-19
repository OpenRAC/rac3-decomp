#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00143700();
extern s32 func_00143728();
/* --- end of declarations from other files --- */

/* localdecomp:start func_00143700 */
typedef struct { u8 pad[0x40]; u8 *x40; } S_136080;
extern void func_00147900(u8 *);
s32 func_00143700(S_136080 *p) {
    func_00147900(p->x40 + 0x68);
    return 1;
}
/* localdecomp:end func_00143700 */

/* localdecomp:start func_00143728 */
typedef struct { u8 pad[0x40]; u8 *x40; } S_1360A8;
extern void func_001479E8(u8 *);
s32 func_00143728(S_1360A8 *p) {
    func_001479E8(p->x40 + 0x68);
    return 1;
}
/* localdecomp:end func_00143728 */
TEXT_FILL(1);
