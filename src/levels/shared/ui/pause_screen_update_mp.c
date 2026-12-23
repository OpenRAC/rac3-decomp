#include "common.h"

/* localdecomp:start func_L39_005E6610 */
__asm__(".extern D_001D8470_sda, 4");
extern s32 D_001D8470_sda;
__asm__(".extern D_L39_002429AC, 16");
extern u8 D_L39_002429AC;
extern s32 func_L01_00517688(void);
extern u8 *func_L39_0061BF38(s32);
extern void func_L39_005D6A78(s32, s32);
extern s32 func_003B9BD0(s32);
extern void func_L39_005E8598(s32, s32);
extern void func_L39_005E6C78(void);
extern void func_L39_005E6B08(s32, s32);
extern void func_L39_005E7248(void);
extern s32 func_003B97B0(void);
extern s32 func_L01_003BEAA0(void);
extern void func_L39_0059A578(s32, s32);
extern void func_00195008(s32);
extern s32 func_L01_00432F50(void);
extern void func_L01_0041A508(void);
extern void func_L01_00353C80(s32);
extern s32 func_00381CC0(void);
extern void func_L01_00517748(s32);

/* Update callback of the same menu: in state 0 it moves the option list with the player's
   buttons and handles the choice; in state 1 it waits for the open popup to close and may then
   request level -1 (leaving the game, probably). Finally it closes the screen if a close was
   flagged. */
void func_L39_005E6610(s32 screen) {
    s32 context = 0;
    s32 pressed;
    u8 *hero;
    hero = func_L39_0061BF38(func_L01_00517688());
    pressed = D_001D8470_sda;
    switch (pressed) {
    case 0:
        *(s32 *)(*(u8 **)(hero + 0x2534) + 0x1CC) = 2;
        pressed = *(s32 *)(*(u8 **)(hero + 0x2534) + 0x1C4);
        func_L39_005D6A78(func_L01_00517688(), 10);
        switch (func_L01_00517688()) {
        case 0:
            context = 0;
            break;
        case 1:
            context = 1;
            break;
        case 2:
            context = 2;
            break;
        case 3:
            context = 3;
            break;
        }
        func_L39_005E8598(func_003B9BD0(context), pressed);
        func_L39_005E6C78();
        func_L39_005E6B08(screen, pressed);
        func_L39_005E7248();
        break;
    case 1:
        if (func_003B97B0() == 0) {
            D_001D8470_sda = 0;
            if (func_L01_003BEAA0() == 1) {
                func_L39_0059A578(-1, 1);
                func_00195008(8);
            }
        }
        break;
    }
    if (func_L01_00432F50() != 0) {
        func_L01_0041A508();
        func_L01_00353C80(screen);
        if (D_L39_002429AC == 0) {
            func_L01_00517748(func_00381CC0());
        }
    }
}
/* localdecomp:end func_L39_005E6610 */
