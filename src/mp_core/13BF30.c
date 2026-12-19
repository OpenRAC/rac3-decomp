#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0013BF30 */
extern s32 func_00129E18();
extern s32 D_001CC680_0013BF30[];
extern s32 D_001CC6C0[];

s32 func_0013BF30(s32 x) {
    s32 r;
    D_001CC6C0[1] = x;
    r = func_00129E18(D_001CC680_0013BF30, 6, 0, D_001CC6C0, 0x80, D_001CC6C0, 0x80, 0, 0);
    if (r >= 0) {
        return D_001CC6C0[0];
    }
    return 0;
}
/* localdecomp:end func_0013BF30 */

/* localdecomp:start func_0013BF90 */
extern void func_00129490(s32);
extern s32 func_00129C38(void *, s32, s32);
extern int func_00128BF0();
typedef struct {
    u8 pad0[0x24];
    int serve;
} Cd_12EA38;
extern Cd_12EA38 D_001CC680;
extern u8 D_001CC740[];
extern char D_001B61E0[];
extern char D_001B61F8[];
extern char D_001B6220[];
extern int func_0013C200(void);
extern void func_0013BF08();
extern s32 func_0013BF30();
extern s32 func_0011D534();

int func_0013BF90(void)
{
    int i;
    int ver;

    func_00129490(0);
    for (;;) {
        if (func_00129C38(&D_001CC680, 0x80000900, 0) < 0) {
            func_0013BF08(D_001B61E0);
            return 0;
        }
        if (D_001CC680.serve != 0) {
            break;
        }
        i = 0x10000;
        while (i--) {
        }
    }
    ver = func_0013C200();
    if ((ver >> 4) != 0x31) {
        func_00128BF0(D_001B61F8);
        func_00128BF0(D_001B6220, 3, 0x10, ver >> 8, ver & 0xFF);
        return 0;
    }
    func_0011D534(D_001CC740, 0, 0x80);
    func_0013BF30((s32)D_001CC740);
    return 1;
}
/* localdecomp:end func_0013BF90 */
