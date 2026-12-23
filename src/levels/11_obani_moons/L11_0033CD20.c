#include "common.h"

/* localdecomp:start func_L11_0033CD20 */
extern s32 D_L11_001DCFA0;
extern s32 D_L11_001DCFA4;
extern u8 *func_L01_00447490(u8 *, s32, s32);
extern void func_L01_00445BE0(s32, s32);
extern void func_L03_004330B8(s32, s32);
extern void func_003C3A10(u8 *, s32, s32, s32);
extern void func_003C3938(u8 *, s32, s32);
extern s32 func_0038CAD0(void *);

/* Update of a triggerable moby. A hit from class 0xD0 or 0x825 alerts its group. Once the byte
   at +0xBC is set it plays its opening animation, optionally blinks between two colors for a
   while, and returns to the idle state when that byte is cleared. */
void func_L11_0033CD20(u8 *moby)
{
    u8 *pvars;
    u8 *damage;

    pvars = *(u8 **)(moby + 0x68);
    damage = func_L01_00447490(moby, 0x10000, 0);
    if (damage != 0 && *(u8 **)(damage + 0x20) != 0) {
        s32 attacker_class = *(s16 *)(*(u8 **)(damage + 0x20) + 0xAA);
        if (attacker_class == 0xD0 || attacker_class == 0x825) {
            if (moby[0x21] != 0xFF) {
                if (*(s32 *)(pvars + 0x88) == 0) {
                    func_L01_00445BE0(moby[0x21], 2);
                } else {
                    func_L01_00445BE0(moby[0x21], 2);
                    func_L03_004330B8(moby[0x21], 1);
                }
            }
        }
    }
    moby[0xA8] = 0xFF;

    switch (moby[0x20]) {
    case 0:
        *(f32 *)(pvars + 0x78) = *(f32 *)(moby + 0xF0);
        moby[0x20] = 1;
        if (moby[0x43] != 0)
            func_003C3A10(moby, 0, 0, 0xA);
        *(s32 *)(pvars + 0x40) = 0;
        *(u16 *)(moby + 0x34) |= 0x1000;
        break;
    case 1:
        if ((moby[0x60] & 2) != 0) {
            if (moby[0x43] != 0)
                func_003C3938(moby, 0, 0);
        }
        if (moby[0xBC] == 0)
            break;
        *(u16 *)(moby + 0x34) &= 0xEFFF;
        func_003C3938(moby, 1, 0);
        if (*(s32 *)(pvars + 0x70) != 0) {
            *(s32 *)(pvars + 0x74) = 8;
            moby[0x20] = 2;
            *(s32 *)(pvars + 0x84) = (*(s32 *)(pvars + 0x80) * 5 + 2) / 6;
        } else {
            *(s32 *)(moby + 0x78) = D_L11_001DCFA4;
            moby[0x20] = 2;
        }
        break;
    case 2:
        if (*(s32 *)(pvars + 0x70) != 0) {
            if (func_0038CAD0(pvars + 0x74) != 0) {
                if (*(s32 *)(moby + 0x78) == D_L11_001DCFA0)
                    *(s32 *)(moby + 0x78) = D_L11_001DCFA4;
                else
                    *(s32 *)(moby + 0x78) = D_L11_001DCFA0;
                *(s32 *)(pvars + 0x74) = 8;
            }
            if (func_0038CAD0(pvars + 0x84) != 0)
                moby[0xBC] = 0;
        }
        if ((moby[0x60] & 2) != 0) {
            if (moby[0x43] == 1)
                func_003C3938(moby, 2, 0);
        }
        if (moby[0xBC] != 0)
            break;
        if ((moby[0x60] & 2) != 0) {
            *(u16 *)(moby + 0x34) |= 0x1000;
            func_003C3938(moby, 3, 0);
            *(s32 *)(moby + 0x78) = D_L11_001DCFA0;
            moby[0x20] = 1;
            if (*(s32 *)(pvars + 0x88) != 0) {
                if (moby[0x21] != 0xFF)
                    func_L03_004330B8(moby[0x21], 0);
            }
        }
        break;
    }
}
/* localdecomp:end func_L11_0033CD20 */
