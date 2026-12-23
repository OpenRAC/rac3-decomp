#include "common.h"

/* localdecomp:start func_L39_00598780 */
typedef struct S_00598780 {
    /* 0x00 */ char pad0[0x40];
    /* 0x40 */ s32 state;
    /* 0x44 */ char pad44[0x10];
    /* 0x54 */ s32 arg;
    /* 0x58 */ s32 step;
    /* 0x5C */ s32 a5C[4];
    /* 0x6C */ s32 a6C[4];
    /* 0x7C */ s16 hide_frames;
    /* 0x7E */ s16 no_dim;
    /* 0x80 */ s32 f80;
    /* 0x84 */ char pad84[4];
    /* 0x88 */ s32 f88;
} S_00598780;
extern S_00598780 D_L39_0025F440;
extern s32 D_001D718C_sda;
extern s32 D_001A455C[];
extern s32 D_L39_00241128;
__asm__(".extern D_L39_00241128, 16");
extern s32 func_L01_0045A6F0(void);
extern void func_00193E20(s32);
extern s32 func_003E3DF0(void);
extern void func_L01_0045F328(s32);
extern void func_L39_005F3548(s32, s32, s32);

/* Opens the overlay in the given state with argument arg: resets its step and timers, pauses
   sound groups and usually the music, and clears the two four-word arrays. State 12 does not dim
   the screen, and state 10 plays level sound 18. */
void func_L39_00598780(s32 state, s32 arg) {
    s32 i;
    s32 flag88;
    S_00598780 *overlay;
    D_001D718C_sda = state;
    if (state == 5) {
        D_L39_0025F440.f80 = D_001A455C[0];
    } else {
        D_L39_0025F440.f80 = 0;
    }
    overlay = &D_L39_0025F440;
    overlay->arg = arg;
    overlay->no_dim = (state == 12);
    overlay->state = state;
    overlay->hide_frames = 0;
    overlay->step = 0;
    if (func_L01_0045A6F0() != 3 && func_L01_0045A6F0() != 18) {
        flag88 = 1;
    } else {
        flag88 = 0;
    }
    overlay->f88 = flag88;
    if (D_L39_00241128 != 3) {
        func_00193E20(0x4D);
        if (func_003E3DF0() == 0 && state != 12) {
            func_L01_0045F328(0);
        }
    }
    for (i = 3; i >= 0; i--) {
        D_L39_0025F440.a5C[3 - i] = 0;
        D_L39_0025F440.a6C[3 - i] = 0;
    }
    if (state == 10) {
        func_L39_005F3548(18, 0, 0);
    }
}
/* localdecomp:end func_L39_00598780 */
