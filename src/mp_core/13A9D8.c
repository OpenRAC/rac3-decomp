#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0013A9D8 */
extern void *func_00139578(void);
extern void func_00126D00(int n);
extern void func_00125F60(int n, int id);
extern s32 func_00125F40();
extern void func_00126D68();
s32 func_0013A9D8(s32 a0) {
    u8 *p;
    s32 old;
    p = func_00139578();
    old = *(s32 *)(p + 8);
    if (a0 == 0) {
        func_00126D00(2);
        func_00125F60(2, *(s32 *)(p + 0xC));
        *(s32 *)(p + 0xC) = 0;
        *(s32 *)(p + 8) = 0;
    } else {
        if (old != 0) {
            func_00126D00(2);
            func_00125F60(2, *(s32 *)(p + 0xC));
        }
        *(s32 *)(p + 8) = a0;
        *(s32 *)(p + 0xC) = func_00125F40(2, a0, -1);
        func_00126D68(2);
    }
    return old;
}
/* localdecomp:end func_0013A9D8 */
