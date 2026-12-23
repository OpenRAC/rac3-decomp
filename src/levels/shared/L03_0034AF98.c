#include "common.h"

/* localdecomp:start func_L03_0034AF98 */
extern s32 D_001D4CF0;
extern s32 D_001D545C;
extern void func_0039EC28(s32, s32);
extern void func_L01_004450F0(u8 *, s32, s32);
extern void func_003C2880(u8 *);
/* Set-up state: goes on to state 1 when the current level is 24 or 1337, and removes the moby
   otherwise. */
void func_L03_0034AF98(u8 *moby) {
    moby[48] = 255;
    func_0039EC28(0, D_001D4CF0);
    if (D_001D545C == 1337 || D_001D545C == 24) {
        func_L01_004450F0(moby, 1, -1);
    } else {
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L03_0034AF98 */

/* localdecomp:start func_L03_0034B008 */
extern s32 func_L01_004561B8(void *);
extern void func_L01_005003D0(s32, s32);
extern void func_L01_003EB438(s32, void *, void *, s32, s32, s32);
extern void func_L01_003EB3C0(s32, void *);
extern void func_L01_003EB350(s32, void *);
extern void func_L01_00452560(s32, s32, s32, s32, s32, s32, s32);
extern void func_00392DF0(s32, s32);
extern u8 D_L03_001E24C0[];
extern u8 *D_L03_001DFA80;
extern u8 D_001427BB[];
extern u8 *D_001D52FC;

/* State 2 of the moby: on entry switches to a scripted camera built from the cuboid at pvars +0,
   then shows message 0x1A5C; Start requests a change to level 3. */
void func_L03_0034B008(u8 *moby) {
    s32 *pvars = *(s32 **)(moby + 0x68);
    u16 frames;
    if (func_L01_004561B8(moby) != 0) {
        *(u16 *)(moby + 0x96) = 0;
        func_L01_005003D0(0x74, 1);
        func_L01_003EB438(0, D_L03_001E24C0, D_L03_001E24C0 + 0x10, 1, 0x64, 0);
        func_L01_003EB3C0(0, D_L03_001DFA80 + (*pvars << 7) + 0x70);
        func_L01_003EB350(0, D_L03_001DFA80 + (*pvars << 7) + 0x30);
        D_001427BB[0] = 0;
        func_0039EC28(0, 3);
    }
    frames = *(u16 *)(moby + 0x96);
    if (frames < 0x64) {
        *(u16 *)(moby + 0x96) = frames + 1;
    }
    func_L01_00452560(0, 5, 0x1A5C, 1, 0, 0, 0);
    if (*(s32 *)(D_001D52FC + 0x1A4) & 0x800) {
        D_001427BB[0] = 0;
        func_00392DF0(3, 1);
    }
}
/* localdecomp:end func_L03_0034B008 */
