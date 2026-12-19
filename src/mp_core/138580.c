#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00138580 */
extern s32 D_0019FC10_00138580[];
extern u8 D_001A1780_00138580[];
extern char D_001B5BD8_00138580[];
extern s32 func_0012A018(void *);
extern s32 func_00127108(s32);
extern void func_00128BF0_00138580(const char *, ...);

s32 func_00138580(s32 flag) {
    if (flag == 0) {
        if (D_0019FC10_00138580[0] > 0) {
            func_00128BF0_00138580(D_001B5BD8_00138580);
        }
        while (func_0012A018(D_001A1780_00138580) != 0) {
            func_00127108(0xFA0);
        }
        return 0;
    }
    return func_0012A018(D_001A1780_00138580);
}
/* localdecomp:end func_00138580 */

/* localdecomp:start func_001385F0 */
typedef struct {
    u8 pad[0x24];
    s32 serve;
} Cd_12B1A8;

extern volatile s32 D_0019FC2C;
extern s32 D_0019FC10;
extern s32 D_0019FC18;
extern s32 D_0019FC54;
extern Cd_12B1A8 D_001A1780_001385F0;
extern char D_001B5BE8[];
extern char D_001B5C10[];
extern void func_00138008_001385F0(void);
extern s32 func_001262B0(s32);
extern s32 func_00126280(s32);
extern void func_00128BF0_001385F0(const char *, ...);
extern s32 func_00138580(s32);
extern void func_00129490(s32);
extern s32 func_00129C38_001385F0(Cd_12B1A8 *, u32, s32);

s32 func_001385F0(s32 mode) {
    s32 i;

    func_00138008_001385F0();
    if (D_0019FC2C != func_001262B0(D_0019FC2C)) {
        if (D_0019FC10 > 0) {
            func_00128BF0_001385F0(D_001B5BE8, mode, D_0019FC18);
        }
        return 0;
    }
    D_0019FC18 = mode;
    if (func_00138580(1) != 0) {
        func_00126280(D_0019FC2C);
        return 0;
    }
    func_00129490(0);
    if (D_0019FC54 >= 0) {
        return 1;
    }
    while (1) {
        if (func_00129C38_001385F0(&D_001A1780_001385F0, 0x80000593, 0) < 0) {
            if (D_0019FC10 > 0) {
                func_00128BF0_001385F0(D_001B5C10);
            }
            i = 0x100000;
            do {
                i--;
            } while (i != -1);
            continue;
        }
        if (D_001A1780_001385F0.serve != 0) {
            break;
        }
        i = 0x100000;
        do {
            i--;
        } while (i != -1);
    }
    D_0019FC54 = 0;
    return 1;
}
/* localdecomp:end func_001385F0 */
