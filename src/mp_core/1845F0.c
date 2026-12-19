#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_001845F0(s32);
/* --- end of declarations from other files --- */

extern s32 D_00240790;
extern s32 D_00240794;
extern u32 D_001A33E0[];
extern u32 D_001A3410[];
extern u32 D_001A3430[];
extern u32 D_001A3460[];
extern u8 D_00116F30[];
extern u8 D_00117EE0[];
extern u8 D_00118E40[];
extern u8 D_001BD780[];
extern void func_001264E0(s32);
extern void func_00184558(u32 *address);

/* localdecomp:start func_001845F0 */
void func_001845F0(s32 which) {
    s32 size;

    if (D_00240790 == 0) {
        size = (D_00117EE0 - D_00116F30) >> 4;
        D_001A33E0[1] = (u32)D_00116F30;
        D_001A33E0[0] |= size;
        D_001A33E0[4] |= 0x7E;
        D_001A33E0[5] = (u32)D_001BD780;
        D_001A33E0[7] = 0x6C7E0080;
        D_001A3410[0] |= size;
        D_001A3410[1] = (u32)D_00116F30;
        func_001264E0(0);
        D_00240790 = 1;
    }
    if (which != 0) {
        func_00184558(D_001A3410);
    } else {
        func_00184558(D_001A33E0);
    }
}
/* localdecomp:end func_001845F0 */
/* localdecomp:start func_001846B8 */
void func_001846B8(s32 which) {
    s32 size;

    if (D_00240794 == 0) {
        size = (D_00118E40 - D_00117EE0) >> 4;
        D_001A3430[1] = (u32)D_00117EE0;
        D_001A3430[0] |= size;
        D_001A3430[4] |= 0x7E;
        D_001A3430[5] = (u32)D_001BD780;
        D_001A3430[7] = 0x6C7E0080;
        D_001A3460[0] |= size;
        D_001A3460[1] = (u32)D_00117EE0;
        func_001264E0(0);
        D_00240794 = 1;
    }
    if (which != 0) {
        func_00184558(D_001A3460);
    } else {
        func_00184558(D_001A3430);
    }
}
/* localdecomp:end func_001846B8 */
