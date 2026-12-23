#include "common.h"

/* localdecomp:start func_L22_00318A60 */
extern u8 D_001A4C60[];
extern u8 D_001A7E18[];
extern s32 D_L22_001DC64C;
__asm__(".extern D_L22_001DC64C, 4");
extern s32 D_L22_001DF8C0;
extern s32 D_001D4CF0;
__asm__(".extern D_001D4CF0, 4");
extern s32 D_001D545C_00318A60;
__asm__(".extern D_001D545C_00318A60, 16");
extern s32 func_00382380(void *, s32, s32);
extern void func_L01_0041A5B0(s32, s32);
extern s32 func_L01_00456250(void *);
extern void func_L01_0043B510(s32);
extern void func_L01_00456230(void *, s32);
extern void func_L01_004B0EE0(void);
/* Update of a trigger moby: the first time the hero is inside its cuboid it shows help message
   0xD04 (once per level). It also turns a pending trigger into its progress flag. */
void func_L22_00318A60(u8 *moby) {
    s32 *pvars = *(s32 **)(moby + 0x68);
    u8 *help;
    s32 frame, level_bit;
    if (moby[0x20] == 0) {
        moby[0x30] = 0xFF;
        moby[0x20] = 1;
    }
    if (func_00382380(D_001A4C60, *pvars, 0) != 0 && D_L22_001DC64C == 0) {
        help = D_001A7E18;
        D_L22_001DC64C = 1;
        level_bit = 1 << D_001D545C_00318A60;
        if ((*(s32 *)(help + 0x80C) & level_bit) == 0) {
            func_L01_0041A5B0(0xD04, 0xAB);
        }
        if (*(u16 *)(help + 0x9C30) == 0) {
            *(u16 *)(help + 0x9C30) = 1;
        }
    }
    if (func_L01_00456250(moby) != 0) {
        func_L01_0043B510(moby[0xB0]);
        func_L01_00456230(moby, 0);
    }
    frame = D_L22_001DF8C0;
    if (frame < 0x1E) {
        if (D_001D4CF0 == 0x14) {
            func_L01_004B0EE0();
        }
    }
}
/* localdecomp:end func_L22_00318A60 */
