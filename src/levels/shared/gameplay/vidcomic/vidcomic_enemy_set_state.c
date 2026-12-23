#include "common.h"

typedef struct { u8 pad[0x30]; u8 x30[0x20]; s32 x50; u8 pad54[0x6C - 0x54]; f32 x6C; u8 pad70[8]; f32 x78; } V_3A1500;
typedef struct { u8 pad[0x68]; V_3A1500 *x68; u8 pad6C[0xF0 - 0x6C]; f32 xF0; } O_3A1500;

/* localdecomp:start func_L30_003A2C68 */
extern s32 D_L30_001DE978;
extern void func_L01_004450F0(void *, s32, s32);
extern void func_003C3A10(void *, s32, s32, s32);

/* Puts the vid-comic enemy into a state and blends in that state's animation unless it is
   already playing; states 0x42, 4, 5 and 7 also set the word at +0x48 to 1.0. */
void func_L30_003A2C68(O_3A1500 *moby, s32 state) {
    u8 *bytes = (u8 *)moby;

    func_L01_004450F0(moby, state, -1);
    switch (bytes[0x20]) {
    case 1:
        if (bytes[0x43] == 1) {
            return;
        }
        func_003C3A10(moby, 1, 0, (D_L30_001DE978 * 5 + 2) / 6);
        return;
    case 66:
        if (bytes[0x43] != 5) {
            func_003C3A10(moby, 5, 0, (D_L30_001DE978 * 5 + 2) / 6);
        }
        *(f32 *)(bytes + 0x48) = 1.0f;
        return;
    case 2:
    case 3:
        if (bytes[0x43] == 3) {
            return;
        }
        func_003C3A10(moby, 3, 0, (D_L30_001DE978 * 5 + 2) / 6);
        return;
    case 4:
        if (bytes[0x43] != 0) {
            func_003C3A10(moby, 0, 0, 0);
        }
        *(f32 *)(bytes + 0x48) = 1.0f;
        return;
    case 5:
        if (bytes[0x43] != 4) {
            func_003C3A10(moby, 4, 0, (D_L30_001DE978 * 5 + 2) / 6);
        }
        *(f32 *)(bytes + 0x48) = 1.0f;
        return;
    case 6:
        if (bytes[0x43] == 5) {
            return;
        }
        func_003C3A10(moby, 5, 0, 2);
        return;
    case 7:
        if (bytes[0x43] != 2) {
            func_003C3A10(moby, 2, 0, (D_L30_001DE978 * 5 + 2) / 6);
        }
        *(f32 *)(bytes + 0x48) = 1.0f;
        return;
    case 0:
        break;
    }
}
/* localdecomp:end func_L30_003A2C68 */
