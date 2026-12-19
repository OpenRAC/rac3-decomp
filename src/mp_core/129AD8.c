#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00129AD8 */
typedef struct U_1224D0 { s32 x0; u8 pad[0x34]; struct U_1224D0 *x38; } U_1224D0;
typedef struct T_1224D0 { u8 pad[8]; U_1224D0 *x8; u8 pad2[8]; struct T_1224D0 *x14; } T_1224D0;
typedef struct { u8 pad[0x28]; T_1224D0 *x28; } S_1224D0;
U_1224D0 *func_00129AD8(s32 key, S_1224D0 *p) {
    T_1224D0 *t;
    U_1224D0 *u;
    for (t = p->x28; t != 0; t = t->x14) {
        for (u = t->x8; u != 0; u = u->x38) {
            if (u->x0 == key) {
                return u;
            }
        }
    }
    return 0;
}
/* localdecomp:end func_00129AD8 */

/* localdecomp:start func_00129B28 */
extern s32 func_00129258(s32, s32, s32, s32, s32, s32);
s32 func_00129B28(s32 a, s32 b, s32 c, s32 d) {
    s32 r;
    if (func_00129258(0x80000008, d, 0x40, 0, 0, 0) != 0) {
        r = 0;
    } else {
        r = 0x800;
    }
    return r;
}
/* localdecomp:end func_00129B28 */
