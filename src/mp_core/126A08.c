#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00126A10();
extern s32 func_00126A08();
extern s32 func_00126A30(s32, s32);
extern s32 func_00126A28(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00126A08 */
#include "cpu.h"
s32 func_00126A08(void) {
    return 1;
}
/* localdecomp:end func_00126A08 */

/* localdecomp:start func_00126A10 */
typedef struct { s32 x0; s32 x4; u8 pad[0x40]; long x48; } S_11F5A8;
s32 func_00126A10(s32 a, S_11F5A8 *b) {
    b->x4 = 0x2000;
    b->x48 = 0;
    return 0;
}
/* localdecomp:end func_00126A10 */

/* localdecomp:start func_00126A28 */
s32 func_00126A28(void) {
    return 1;
}
/* localdecomp:end func_00126A28 */

/* localdecomp:start func_00126A30 */
extern void func_0012D360(s32);
s32 func_00126A30(s32 a, s32 b) {
    if (a == 1) {
        func_0012D360(b);
    }
    return 0;
}
/* localdecomp:end func_00126A30 */
