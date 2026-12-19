#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0013C0B0 */
extern s32 func_00129E18();
extern s32 func_00129E18(void *, s32, s32, void *, s32, void *, s32, void *, void *);
typedef struct {
    u8 pad0[0x24];
    int serve;
    u8 pad28[0x28 - 0x28];
} Cd_12EA38;
extern Cd_12EA38 D_001CC680;
extern void func_0013BF08();
extern u8 D_001CC6C0[];
extern u8 D_001B6250[];
s32 func_0013C0B0(void *a) {
    s32 *p;
    s32 r;
    s32 v;
    *(void **)D_001CC6C0 = a;
    p = (s32 *)D_001CC6C0;
    if (func_00129E18(&D_001CC680, 1, 0, p, 0x80, p, 0x80, 0, 0) < 0) {
        func_0013BF08(D_001B6250);
        return 0;
    }
    return p[1];
}
/* localdecomp:end func_0013C0B0 */
