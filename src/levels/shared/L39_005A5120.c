#include "common.h"

/* localdecomp:start func_L39_005A5120 */
extern s32 D_001A43F0[];
extern s32 D_001D4CE8_sda;

/* Save screen state 0: clears the card's last info result and goes to state 4. */
void func_L39_005A5120(void) {
    D_001A43F0[0] = 0;
    D_001D4CE8_sda = 4;
}
/* localdecomp:end func_L39_005A5120 */

/* localdecomp:start func_L39_005A5138 */
extern s32 D_001A43E8[];
extern s32 D_L39_002403F8;
__asm__(".extern D_L39_002403F8, 16");
extern s32 D_L39_002403FC;
__asm__(".extern D_L39_002403FC, 16");

/* Save screen state 1, the card has a usable save: moves on for a load or save request or a
   failure, and to state 4 when the card stops being ready. */
void func_L39_005A5138(void) {
    s32 flags, next_state, new_flags;
    if (D_001A43E8[0] != 2) {
        D_L39_002403F8 = 4;
    } else if (D_L39_002403FC & 4) {
        D_L39_002403F8 = 0x1E;
    } else if (D_L39_002403FC & 2) {
        D_L39_002403F8 = 0x1D;
    }
    flags = D_L39_002403FC;
    if (flags & 0x80) {
        next_state = 0x18;
        new_flags = flags ^ 0x80;
    } else if (flags & 0x100) {
        next_state = 0x16;
        new_flags = flags ^ 0x100;
    } else {
        return;
    }
    new_flags |= 0x40;
    D_L39_002403F8 = next_state;
    D_L39_002403FC = new_flags;
}
/* localdecomp:end func_L39_005A5138 */

/* localdecomp:start func_L39_005A51C0 */
typedef struct {
    u8 pad0[0x16C];
    s32 error_code;
    u8 pad170[0x17C - 0x170];
    s32 w17C;
} S_1A43E0_005A51C0;

extern void (*D_001D79A0_sda)(void);
extern S_1A43E0_005A51C0 D_001A43E0;
extern s32 D_L39_002403F8;
__asm__(".extern D_L39_002403F8, 16");

/* Save screen state 2: runs the pending after-load callback once and goes to state 1. */
void func_L39_005A51C0(void) {
    if (D_001D79A0_sda != 0) {
        D_001D79A0_sda();
        D_001D79A0_sda = 0;
    }
    if (D_001A43E0.error_code == 0) {
        D_001A43E0.w17C = 1;
    }
    D_L39_002403F8 = 1;
}
/* localdecomp:end func_L39_005A51C0 */
