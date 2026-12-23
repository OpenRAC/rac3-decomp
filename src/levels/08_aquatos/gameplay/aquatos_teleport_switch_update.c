#include "common.h"

/* localdecomp:start func_L08_003C39B0 */
typedef struct {
    u8 pad0[0x35C];
    void *ground_moby;
    s32 ground_frames;
} G_003C39B0;
extern G_003C39B0 D_001A4BE0;
__asm__(".extern D_001A4BE0, 16");
extern s32 D_001DEDC0;
extern u8 *D_001DF300;
extern void func_003C3938(void *, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_L01_004561B8(void *);
extern s32 func_0038CAD0(void *);
extern void func_L01_00456230(void *, s32);
extern void func_L02_003C5DC0(s32);
extern void func_L01_003EC9E0(s32);
extern s32 func_L08_003D0D08(s32);
extern s32 func_L01_004561E0(void *);
extern void func_L01_004F50C8(void *, void *, s32, s32);
extern s32 func_L03_0043F5D0(s32, s32, f32);

/* Updates a switch with a pulsing color, brighter while the hero stands on it. State 2 waits
   pvars +0xC0 seconds; state 3 starts a camera fly-through and later teleports the hero to a
   cuboid. */
void func_L08_003C39B0(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 color_a, color_b;
    u8 *cuboid;
    f32 phase;

    switch (moby[0x20]) {
    case 0:
        func_003C3938(moby, 1, 4);
        *(s32 *)(moby + 0x48) = 0;
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        break;
    case 2:
        if (func_L01_004561B8(moby)) {
            *(s32 *)(pvars + 0xC4) = (s32)((f32)*(s32 *)(pvars + 0xC0) * 50.0f);
        }
        if (func_0038CAD0(pvars + 0xC4)) {
            func_L01_004450F0(moby, 3, -1);
        }
        break;
    case 3:
        if (func_L01_004561B8(moby)) {
            func_L01_00456230(moby, 1);
            if (*(s32 *)(pvars + 0xC8) != -1) {
                func_L02_003C5DC0(*(s32 *)(pvars + 0xC8));
                func_L01_003EC9E0(*(s32 *)(pvars + 0xC8));
            }
        } else if (*(s32 *)(pvars + 0xC8) != -1 && func_L08_003D0D08(*(s32 *)(pvars + 0xC8)) && func_L01_004561E0(moby)) {
            cuboid = D_001DF300 + (*(s32 *)(pvars + 0xCC) << 7);
            func_L01_004F50C8(cuboid + 0x30, cuboid + 0x70, 0x74, 0);
        }
        break;
    }
    if (moby[0x31]) {
        s32 period = 100;
        phase = (f32)(D_001DEDC0 % period) * 6.2831855f / (f32)period - 3.1415927f;
        if (D_001A4BE0.ground_moby == moby && D_001A4BE0.ground_frames) {
            color_a = 0x40;
            color_b = 0x20;
        } else {
            color_a = 0x404040;
            color_b = 0x202020;
        }
        *(s32 *)(moby + 0x78) = func_L03_0043F5D0(color_a, color_b, phase);
    }
}
/* localdecomp:end func_L08_003C39B0 */
