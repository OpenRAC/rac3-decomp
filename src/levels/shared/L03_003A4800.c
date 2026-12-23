#include "common.h"

/* localdecomp:start func_L03_003A4800 */
typedef struct {
    u8 pad0[0x234];
    s32 inferno_timer;
    u8 pad238[0x25F2 - 0x238];
    u8 death_reported;
    u8 pad25F3[0x28C9 - 0x25F3];
    u8 f28C9;
    u8 pad28CA[2];
    void *f28CC;
} H_003A4800;
typedef struct {
    u8 pad0[0x40];
    u16 armor_worn;
    u8 pad42[0x78 - 0x42];
    u16 armor_kept;
} G_003A4800;
extern H_003A4800 D_001A4BE0;
extern G_003A4800 D_00142660;
extern u8 *D_L03_001DE520;
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_0041A7D0(void);
extern void func_0038A238(s32);
extern void func_L01_00425978(s32);
extern void func_003C2880(void *);

/* Registers itself for func_L03_003A48D0; when that sets state 2, fades to black, ends Inferno
   Mode if it is running, marks the hero's death as reported and returns to state 1. */
void func_L03_003A4800(u8 *moby) {
    if (moby[0x20] == 0) {
        D_L03_001DE520 = moby;
        func_L01_004450F0(moby, 1, -1);
    }
    if (moby[0x20] == 2) {
        func_L01_0041A7D0();
        func_0038A238(0xD);
        if (D_001A4BE0.inferno_timer != 0) {
            D_00142660.armor_worn = D_00142660.armor_kept;
            func_L01_00425978((s16)D_00142660.armor_kept);
            D_001A4BE0.f28C9 = 0;
            if (D_001A4BE0.f28CC != 0) {
                func_003C2880(D_001A4BE0.f28CC);
                D_001A4BE0.f28CC = 0;
            }
        }
        D_001A4BE0.death_reported = 1;
        func_L01_004450F0(moby, 1, -1);
    }
}
/* localdecomp:end func_L03_003A4800 */

/* localdecomp:start func_L03_003A48D0 */
extern u8 *D_L03_001DE520;

/* Sets the moby registered by func_L03_003A4800 to state 2. */
void func_L03_003A48D0(void) {
    D_L03_001DE520[32] = 2;
}
/* localdecomp:end func_L03_003A48D0 */
