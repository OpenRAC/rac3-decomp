#include "common.h"

/* localdecomp:start func_L21_003A3A20 */
void func_L01_004450F0(s32, s32, s32);
void func_L21_003A3AA8(void *arg0);
extern s32 D_L21_001E0FC0[];

/* While the moby is visible, advances the shared light colors and, in state 1, gives the moby
   the color that matches its class (0x1B44 upward). */
void func_L21_003A3A20(void *moby) {
    s32 *colours;
    u32 colour_index;
    s32 colour;
    if (*(u8 *)((u8 *)moby + 0x31) != 0) {
        func_L21_003A3AA8(moby);
        switch (*(u8 *)((u8 *)moby + 0x20)) {
        case 0:
            func_L01_004450F0((s32) moby, 1, -1);
            break;
        case 1:
            colours = D_L21_001E0FC0;
            colour_index = *(s16 *)((u8 *)moby + 0xAA) - 0x1B44;
            do {
                colour = colours[colour_index];
            } while (0);
            *(s32 *)((u8 *)moby + 0x78) = colour;
            break;
        }
    }
}
/* localdecomp:end func_L21_003A3A20 */
