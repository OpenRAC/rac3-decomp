#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00193B50 */
extern s32 func_001941C0(s32, s32, void *, s32, long);
s32 func_00193B50(void) {
    return func_001941C0(0x8, 0, 0, 0, 0);
}
/* localdecomp:end func_00193B50 */

/* localdecomp:start func_00193B80 */
extern s32 func_001941C0(s32, s32, void *, s32, long);
s32 func_00193B80(s32 a) {
    s32 buf[4];
    buf[0] = a;
    return func_001941C0(0x6, 4, buf, 0, 0);
}
/* localdecomp:end func_00193B80 */

/* localdecomp:start func_00193BB0 */
extern s32 func_001941C0(s32, s32, void *, s32, long);
s32 func_00193BB0(s32 a, s32 b) {
    s32 buf[4];
    buf[0] = a;
    buf[1] = b;
    return func_001941C0(0x9, 8, buf, 0, 0);
}
/* localdecomp:end func_00193BB0 */

/* localdecomp:start func_00193BE8 */
typedef struct { u8 b[0x18]; } V_13BF68;
typedef struct { s32 a; V_13BF68 v; } B_13BF68;
extern s32 func_001941C0(s32, s32, void *, s32, long);
s32 func_00193BE8(s32 a, V_13BF68 *p) {
    B_13BF68 buf;
    buf.a = a;
    if (p != 0) {
        buf.v = *p;
    } else {
        *(s32 *)&buf.v = -1;
    }
    return func_001941C0(0x60, 0x1C, &buf, 0, 0);
}
/* localdecomp:end func_00193BE8 */

/* localdecomp:start func_00193C60 */
extern s32 func_001941C0(s32, s32, void *, s32, long);
s32 func_00193C60(s32 a) {
    s32 buf[4];
    buf[0] = a;
    return func_001941C0(0xB, 4, buf, 0, 0);
}
/* localdecomp:end func_00193C60 */
