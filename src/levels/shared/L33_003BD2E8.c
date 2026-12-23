#include "common.h"

/* localdecomp:start func_L33_003BD2E8 */
extern void func_L33_003BD798();
extern void func_L33_003BD828(u8 *);
extern void func_L33_003BD7C8(u8 *);
extern void func_L33_003BD5F8(u8 *);
extern void func_L33_003BD978(u8 *);
extern void func_L33_003BDA58(u8 *);
extern void func_L01_004450F0(u8 *, s32, s32);

/* Update of the vidcomic moby that fades the hero out and in (probably a teleporter or level
   exit): runs the handler for its state, and in state 0 initializes it and moves to state 5. */
void func_L33_003BD2E8(u8 *moby) {
    switch (moby[0x20]) {
    case 1:
        func_L33_003BD798(moby);
        break;
    case 2:
        func_L33_003BD828(moby);
        break;
    case 3:
        func_L33_003BD7C8(moby);
        break;
    case 0:
        func_L33_003BD5F8(moby);
        func_L01_004450F0(moby, 5, -1);
        break;
    case 4:
        func_L33_003BD978(moby);
        break;
    case 5:
        func_L33_003BDA58(moby);
        break;
    }
}
/* localdecomp:end func_L33_003BD2E8 */
