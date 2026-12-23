#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L03_003CF3E8 */
typedef struct { u8 pad[0x20]; u8 f20; u8 pad21[0xF]; u8 f30; } O_003CF3E8;
typedef struct { u8 pad[0x1A4]; s32 f1A4; } G_003CF3E8;
extern u8 D_00142700[];
extern u8 D_001A4C60[];
extern G_003CF3E8 *D_001D52FC;
extern void func_003C2880(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_L02_003E71A8(f32, void *, void *);
extern f32 func_0038CE68(void *, void *);
extern void func_L01_00452560(s32, s32, s32, s32, s32, s32, s32);
extern s32 func_00381FF0(s32);
extern void func_L01_00415D40(s32, s32, s32, s32);
extern void func_L01_00415C98(s32, s32);
extern void func_003A0EC0(s32, s32, s32, s32, s32);
/* Update of a usable spot: removes itself unless the flag at D_00142700 is set. It shows prompt
   0x18CE when the hero is within 2.5 units, on the side the moby's +0xC0 axis points to, not
   facing the same way as it, with hero+0x360 set; pressing triangle then opens a confirmation
   and pushes game mode 4. */
void func_L03_003CF3E8(O_003CF3E8 *moby) {
    f32 offset[4];
    u8 *hero;
    s32 message, option_text;
    switch (moby->f20) {
    case 0:
        if (D_00142700[0] == 0) {
            func_003C2880(moby);
        } else {
            moby->f30 = 0x10;
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    case 1:
        if (func_L02_003E71A8(2.5f, (u8 *)moby + 0x10, D_001A4C60) != 0) {
            hero = D_001A4C60 - 0x80;
            if (*(s32 *)(hero + 0x360) != 0) {
                vec_sub_ab(offset, (u8 *)moby + 0x10, D_001A4C60);
                if (func_0038CE68(offset, (u8 *)moby + 0xC0) < 0.1f) {
                    if (func_0038CE68((u8 *)moby + 0xC0, *(u8 **)(hero + 0x25C0) + 0xC0) < 0.1f) {
                        func_L01_00452560(0, 4, 0x18CE, 1, 0, 0, 0);
                        if (D_001D52FC->f1A4 & 0x10) {
                            message = func_00381FF0(0x8DE);
                            option_text = func_00381FF0(0x18CB);
                            func_L01_00415D40(message, 0, option_text, 1);
                            func_L01_00415C98(0x40, 0);
                            func_003A0EC0(4, 1, 10, 0, 0);
                        }
                    }
                }
            }
        }
        break;
    }
}
/* localdecomp:end func_L03_003CF3E8 */
