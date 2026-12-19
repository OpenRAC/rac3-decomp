#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00194550(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00194550 */
extern void func_001264E0(s32);
typedef struct { s32 a, b; } S_1D4900;
extern S_1D4900 D_00240040;
extern void func_0011E718();
extern s32 func_0012A018(void *);
extern s32 func_00129E18();
extern s32 func_0012A018();
extern s32 *D_00240BA0[2];
extern s32 D_00240BA8[2];
extern u8 *D_00240BB8[2];
extern s32 D_00240BC0;
extern s32 D_00240BF8;
extern char D_00240C78[];
__asm__(".extern D_00240040, 16");
void func_00194550(void) {
    extern void func_00193820(void *, s32, void *);
    extern s32 func_0012A018(void *);
    extern void func_0011E718();
    extern void func_001264E0(s32);
    extern s32 func_00129E18();
    func_00193820(D_00240BB8[D_00240BC0], *D_00240BA0[D_00240BC0], D_00240BA0[D_00240BC0]);
    while (func_0012A018(&D_00240040)) {
        if (D_00240BF8 == 0)
            func_0011E718(D_00240C78);
        func_001264E0(0);
    }
    func_00129E18(&D_00240040, 0x4D, 1, D_00240BA0[D_00240BC0], 0x1000-D_00240BA8[D_00240BC0], D_00240BB8[D_00240BC0], (*D_00240BA0[D_00240BC0] << 2)+8, 0, 0);
    {
        int next = (D_00240BC0 ^ 1) != 0;
        D_00240BC0 = next;
        *D_00240BA0[next] = 0;
        D_00240BA8[next] = 0xFFC;
    }
}
/* localdecomp:end func_00194550 */
