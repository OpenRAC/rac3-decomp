#include "common.h"

/* localdecomp:start func_L32_003A0228 */
extern void func_L32_003A05F0_003A0228(u8 *);
extern void func_L32_003A06B8_003A0228(u8 *);
extern void func_L32_003A09F0_003A0228(u8 *);
extern void func_L32_003A0AF8_003A0228(u8 *);
extern void func_L32_003A0BB8_003A0228(u8 *);
extern void func_L32_003A0E20_003A0228(u8 *);
extern void func_L32_003A11C8_003A0228(u8 *);
extern void func_L32_003A1670_003A0228(u8 *, s32);
extern void func_L32_003A20C8_003A0228(u8 *);
extern void func_L32_003A21E0_003A0228(u8 *);
extern void func_L32_003A22E0_003A0228(u8 *);
extern void func_L32_003A23C8_003A0228(u8 *);

/* Update of the boss with six orbiting mobys: runs the handler for its moby state, then the one
   for its ring state (pvars +0x21C), then the part common to all. */
void func_L32_003A0228(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 ring_state;

    switch (moby[0x20]) {
    case 0x42:
        func_L32_003A20C8_003A0228(moby);
        break;
    case 1:
        func_L32_003A21E0_003A0228(moby);
        break;
    case 0:
        func_L32_003A11C8_003A0228(moby);
        if (moby[0x20] < 0xFD) {
            func_L32_003A1670_003A0228(moby, 3);
        }
        break;
    case 2:
        func_L32_003A22E0_003A0228(moby);
        break;
    case 3:
        func_L32_003A23C8_003A0228(moby);
        break;
    }

    ring_state = *(s32 *)(pvars + 0x21C);
    switch (ring_state) {
    case 0:
        func_L32_003A05F0_003A0228(moby);
        break;
    case 2:
        func_L32_003A06B8_003A0228(moby);
        break;
    case 3:
        func_L32_003A09F0_003A0228(moby);
        break;
    case 1:
        func_L32_003A0AF8_003A0228(moby);
        break;
    case 4:
        func_L32_003A0BB8_003A0228(moby);
        break;
    }
    func_L32_003A0E20_003A0228(moby);
}
/* localdecomp:end func_L32_003A0228 */
