#include "common.h"

typedef struct { u8 b[16]; } V16_48DCD8;

/* declared by functions of L39_005E94F8.c, which this file was cut from */
extern void func_L39_005E9B28(void *);

/* localdecomp:start func_L39_005E9B28 */
typedef struct {
    u8 pad0[0x1C4];
    s32 pressed;
    u8 pad1[0x1CC - 0x1C8];
    s32 f1CC;
    u8 pad2[0x5C0 - 0x1D0];
} Q_005E9B28;

typedef struct {
    u8 pad0[0x2534];
    Q_005E9B28 *pad;
} P_005E9B28;

extern Q_005E9B28 D_L39_00225780[];
extern s32 D_001D8584_sda;
__asm__(".extern D_L39_002429AC, 16");
extern u8 D_L39_002429AC;

extern s32 func_L01_00517688(void);
extern P_005E9B28 *func_L39_0061BF38(s32);
extern void func_L39_005D6A78(s32, s32);
extern s32 func_003B9BD0(s32);
extern void func_L39_005E8598(s32, s32);
extern void func_L39_005EAF10(void *);
extern void func_L39_005EAFF0(void);
extern void func_L39_005EB198(void);
extern void func_L01_004A0A80(void);
extern void func_L39_005EBCB8(void);
extern s32 func_L01_00432F50(void);
extern void func_L01_0041A508(void);
extern void func_L01_00353C80(void *);
extern s32 func_00381CC0(void);
extern void func_L01_00517748(s32);

/* Update callback of the camera options screen: reads the player's pressed buttons, updates the
   list, handles input, refreshes the value texts, labels and slider, and closes the screen if a
   close was flagged. */
void func_L39_005E9B28(void *screen) {
    s32 context = 0;
    P_005E9B28 *hero;
    s32 pressed;

    switch (func_L01_00517688()) {
    case 0:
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
    hero = func_L39_0061BF38(func_L01_00517688());
    hero->pad->f1CC = 2;
    D_001D8584_sda = hero->pad - D_L39_00225780;
    pressed = hero->pad->pressed;
    func_L39_005D6A78(func_L01_00517688(), 10);
    func_L39_005E8598(func_003B9BD0(context), pressed);
    func_L39_005EAF10(screen);
    func_L39_005EAFF0();
    func_L39_005EB198();
    func_L01_004A0A80();
    func_L39_005EBCB8();
    if (func_L01_00432F50() != 0) {
        func_L01_0041A508();
        func_L01_00353C80(screen);
        if (D_L39_002429AC == 0) {
            func_L01_00517748(func_00381CC0());
        }
    }
}
/* localdecomp:end func_L39_005E9B28 */
