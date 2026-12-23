#include "common.h"

typedef struct { u8 pad0[0x68]; struct { u8 pad[4]; s32 idx; } *p68; } O_B;

/* declared by functions of L07_003C0710.c, which this file was cut from */
extern u8 D_001426E0[];
extern u8 D_00142CBE[];

/* localdecomp:start func_L07_003C1430 */
extern u8 D_001D5551[];

/* Returns 1 for every challenge except the first, for which it returns the byte D_001D5551[0];
   the result screen uses it to decide whether it may move on. */
u8 func_L07_003C1430(s32 challenge) {
    u8 allowed;

    allowed = 1;
    if (challenge == 0) {
        allowed = D_001D5551[0];
    }
    return allowed;
}
/* localdecomp:end func_L07_003C1430 */

/* localdecomp:start func_L07_003C1448 */
extern u8 D_001426E0[];
extern u8 D_00142CBE[];
extern u16 D_001A8070[];
extern u8 D_001A4C60[];
extern s32 func_00382380(void *, s32, s32);
extern s32 func_L01_0041A5B0(s32, s32);
extern s32 func_L07_003A2380(s32, s32, s32, s32);

/* While the terminal is idle, shows a help message and queues a voice line once each, when the
   hero enters the terminal's cuboid and the progress conditions hold. */
void func_L07_003C1448(u8 *moby) {
    u8 *vars;
    u8 *progress;
    u8 in_cuboid;

    in_cuboid = 0xFF;
    vars = *(u8 **)(moby + 0x68);
    if (D_00142CBE[0] == 0) {
        if (D_001A8070[0] == 0) {
            in_cuboid = func_00382380(D_001A4C60, *(s32 *)(vars + 0x14), 0);
            if (in_cuboid != 0) {
                func_L01_0041A5B0(0xB8F, 0x32);
            }
        }
    }
    progress = D_001426E0;
    if (progress[0x8F] != 0) {
        if ((progress[0xD9] ^ 1) & 1) {
            if (in_cuboid == 0xFF) {
                in_cuboid = func_00382380(D_001A4C60, *(s32 *)(vars + 0x14), 0);
            }
            if (in_cuboid != 0) {
                func_L07_003A2380(0x73, 0, 0, 0x64);
                progress[0xD9] |= 1;
            }
        }
    }
}
/* localdecomp:end func_L07_003C1448 */
