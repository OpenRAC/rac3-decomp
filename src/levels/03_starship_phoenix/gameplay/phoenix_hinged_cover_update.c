#include "common.h"

typedef struct { s32 cuboid; f32 open_amount; } S_003A20E0;
typedef struct { u8 pad0[0x20]; u8 state; u8 pad1[0x47]; S_003A20E0 *s; u8 pad2[0x3C]; u8 fA8; u8 padA9; s16 hAA; u8 padAC[0x48]; f32 fF4; } O_003A20E0;
typedef struct { u8 pad[0x20]; O_003A20E0 *q; } T_003A20E0;

/* localdecomp:start func_L03_003A20E0 */
extern f32 D_001DE3E0; __asm__(".extern D_001DE3E0, 4");
extern f32 D_001DE3DC; __asm__(".extern D_001DE3DC, 4");
extern u8 D_001A4C60[];
extern void func_L03_003A2328(void *);
extern int func_L03_003A2360();
extern void func_L01_004450F0(void *, s32, s32);
extern T_003A20E0 *func_L01_00447490(void *, s32, s32);
extern void func_L01_0041A5B0(s32, s32);
extern s32 func_00382380(void *, s32, s32);
extern f32 func_003C3BE8(f32, f32, f32);

/* Update for a hinged cover. Unlocks for good once progress flags 0xB0-0xBE are all set;
   otherwise a hit from class 0x47 shows message 0xA18. While the hero is in its cuboid it swings
   open, and closes again when he leaves. */
void func_L03_003A20E0(O_003A20E0 *moby) {
    S_003A20E0 *pvars;
    T_003A20E0 *hit;
    func_L03_003A2328(moby);
    pvars = moby->s;
    switch (moby->state) {
    case 1:
        if (func_L03_003A2360(moby)) {
            func_L01_004450F0(moby, 5, -1);
        } else {
            hit = func_L01_00447490(moby, 0x30000, 0);
            if (hit != 0) {
                moby->fA8 = 0xFF;
                if (hit->q != 0) {
                    if (hit->q->hAA == 0x47) {
                        func_L01_0041A5B0(0xA18, 5);
                    }
                }
            }
        }
        break;
    case 2:
        pvars->open_amount = pvars->open_amount + D_001DE3E0 * 1.2f;
        if (pvars->open_amount >= 1.0f) {
            pvars->open_amount = 1.0f;
            func_L01_004450F0(moby, 3, -1);
        }
        moby->fF4 = func_003C3BE8(0.0f, D_001DE3DC * 0.017453292f, pvars->open_amount);
        if (func_00382380(D_001A4C60, pvars->cuboid, 0) == 0) {
            func_L01_004450F0(moby, 4, -1);
        }
        break;
    case 3:
        if (func_00382380(D_001A4C60, pvars->cuboid, 0) == 0) {
            func_L01_004450F0(moby, 4, -1);
        }
        break;
    case 4:
        pvars->open_amount = pvars->open_amount - D_001DE3E0 * 1.2f;
        if (pvars->open_amount <= 0.0f) {
            pvars->open_amount = 0.0f;
            func_L01_004450F0(moby, 5, -1);
        }
        moby->fF4 = func_003C3BE8(0.0f, D_001DE3DC * 0.017453292f, pvars->open_amount);
        if (func_00382380(D_001A4C60, pvars->cuboid, 0) != 0) {
            func_L01_004450F0(moby, 2, -1);
        }
        break;
    case 5:
        if (func_00382380(D_001A4C60, pvars->cuboid, 0) != 0) {
            func_L01_004450F0(moby, 2, -1);
        }
        break;
    }
}
/* localdecomp:end func_L03_003A20E0 */
