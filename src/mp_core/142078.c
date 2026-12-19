#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00142078();
/* --- end of declarations from other files --- */

/* localdecomp:start func_00142078 */
/* libmpeg: walk the extension and user data start codes (0x1B5 / 0x1B2); 2.9-ee-991111 */
typedef struct { u8 pad[0x878]; s32 x878; } S_1349F8;
typedef struct { void (*f[11])(S_1349F8 *); } T_1349F8;

extern void func_001423E8_00142078(S_1349F8 *);
extern void func_001423E0_00142078(S_1349F8 *);
extern void func_00142280_00142078(S_1349F8 *, s32);
extern s32 func_0013FFF0_00142078(S_1349F8 *, s32);
extern u32 func_0013FF08_00142078(S_1349F8 *, s32);
extern u8 D_001B6788[];

static __inline__ void next_1349F8(S_1349F8 *p) {
    func_001423E8_00142078(p);
    while (func_0013FFF0_00142078(p, 0x18) != 1) {
        if (p->x878 != 0) {
            break;
        }
        func_00142280_00142078(p, 8);
    }
}

void func_00142078(S_1349F8 *p) {
    T_1349F8 tbl = *(T_1349F8 *)D_001B6788;
    s32 c;

    next_1349F8(p);
    while ((c = func_0013FFF0_00142078(p, 0x20)) == 0x1B5 || c == 0x1B2) {
        if (c == 0x1B5) {
            u32 n;
            func_001423E0_00142078(p);
            n = func_0013FF08_00142078(p, 4);
            n = n > 10 ? 0 : n;
            tbl.f[n](p);
            next_1349F8(p);
        } else {
            func_001423E0_00142078(p);
            next_1349F8(p);
        }
    }
}
/* localdecomp:end func_00142078 */
