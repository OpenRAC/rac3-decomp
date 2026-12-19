#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_001382F0 */
/* libcdvd: init-style RPC bind under the sema (D_0019FC28); 2.9-ee-991111 */
typedef struct { u8 pad[0x24]; s32 x24; } S_12AEA8;

extern void func_00138008_001382F0(void);
extern s32 func_001262B0(s32);
extern s32 func_00126280(s32);
extern void func_00128BF0_001382F0();
extern s32 func_001384E0(s32);
extern void func_00129490(s32);
extern s32 func_00129C38(void *, s32, s32);
extern volatile s32 D_0019FC28;
extern s32 D_0019FC10;
extern s32 D_0019FC1C;
extern s32 D_0019FC3C;
extern S_12AEA8 D_001A0DD0;
extern char D_001B5B88[];
extern char D_001B5BB0[];

s32 func_001382F0(s32 mode) {
    func_00138008_001382F0();
    if (D_0019FC28 != func_001262B0(D_0019FC28)) {
        if (D_0019FC10 > 0) {
            func_00128BF0_001382F0(D_001B5B88, mode, D_0019FC1C);
        }
        return 0;
    }
    D_0019FC1C = mode;
    if (func_001384E0(1) != 0) {
        func_00126280(D_0019FC28);
        return 0;
    }
    func_00129490(0);
    if (D_0019FC3C < 0) {
        while (1) {
            s32 i;
            if (func_00129C38(&D_001A0DD0, 0x80000595, 0) < 0) {
                if (D_0019FC10 > 0) {
                    func_00128BF0_001382F0(D_001B5BB0);
                }
                i = 0x100000;
                while (--i != -1) {
                }
            } else if (D_001A0DD0.x24 != 0) {
                D_0019FC3C = 0;
                break;
            } else {
                i = 0x100000;
                while (--i != -1) {
                }
            }
        }
    }
    return 1;
}
/* localdecomp:end func_001382F0 */

/* localdecomp:start func_00138448 */
extern s32 func_00129E18();
extern volatile int D_0019FC28;

extern s32 func_00126280(s32);
extern volatile s32 D_0019FC28;
extern S_12AEA8 D_001A0DD0;
extern u8 D_0019FC80[];
s32 func_00138448(void) {
    s32 r;
    s32 v;

    if (func_001382F0(2) == 0) {
        return 0;
    }
    r = func_00129E18(&D_001A0DD0, 0xE, 0, 0, 0, D_0019FC80, 4, 0, 0);
    if (r < 0) {
        func_00126280(*(s32 *)&D_0019FC28);
        return 0;
    }
    v = *(s32 *)((u32)D_0019FC80 | 0x20000000);
    func_00126280(*(s32 *)&D_0019FC28);
    return v;
}
/* localdecomp:end func_00138448 */
