#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0012A0E8 */
extern void func_00126280(s32);
extern s32 D_0019DDA0;
extern s32 func_001262A0_0012A0E8(s32);
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } F_122AE0;
extern F_122AE0 D_001C6800_0012A0E8[32];
void *func_0012A0E8(void) {
    F_122AE0 *p;
    func_0012A070();
    func_001262A0_0012A0E8(D_0019DDA0);
    for (p = D_001C6800_0012A0E8; p < &D_001C6800_0012A0E8[32]; p++) {
        if (p->x4 == 0) {
            p->x4 = 0x10000000;
            func_00126280(D_0019DDA0);
            return p;
        }
    }
    func_00126280(D_0019DDA0);
    return 0;
}
/* localdecomp:end func_0012A0E8 */
