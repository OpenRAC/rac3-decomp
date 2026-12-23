#include "common.h"

/* localdecomp:start func_L39_005E6B08 */
__asm__(".extern D_001D8448_sda, 4");
__asm__(".extern D_001D8478_sda, 4");
typedef struct { s32 text_id; u8 enabled; u8 pad5[3]; void (*action)(void); s32 fC; } S_005E6B08;
extern s32 D_001D8448_sda[] __attribute__((section(".sdata")));
extern S_005E6B08 D_001D8478_sda[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_00243B90, 16");
extern s32 D_L39_00243B90[][4] __attribute__((section(".sdata")));
extern s32 func_L01_00517688(void);
extern s32 func_L01_004910C0(s32);
extern s32 func_L01_00517748(s32);
extern s32 func_L01_004914D0(s32);
extern void func_L01_00353C80(s32);
extern s32 func_L39_005F3548(s32, s32, s32);
extern void func_L39_0061C0E0(s32, s32);
extern void func_L39_005D6468(s32, s32);

/* Handles the menu's buttons: Cross runs the selected option's action (or plays sound 5 if it
   has none or is disabled), Start or Select closes the menu, and Triangle goes to the options
   screen. */
void func_L39_005E6B08(s32 screen, s32 pressed) {
    s32 context;
    s32 i;
    if (pressed & 0x40) {
        if (D_001D8478_sda[D_001D8448_sda[func_L01_00517688()]].enabled != 0
            && (i = D_001D8448_sda[func_L01_00517688()], D_L39_00243B90[i][0] != 0)) {
            S_005E6B08 *option = &D_001D8478_sda[D_001D8448_sda[func_L01_00517688()]];
            option->action();
        } else {
            func_L39_005F3548(5, 0, 0);
        }
    }
    if (pressed & 0x900) {
        func_L39_0061C0E0(func_L01_00517688(), 0);
        func_L39_005D6468(func_L01_00517688(), 0);
        func_L01_00353C80(screen);
    } else if (pressed & 0x10) {
        context = func_L01_00517688();
        func_L39_005F3548(4, 0, 0);
        func_L01_00517748(func_L01_004910C0(func_L01_00517688()));
        func_L01_00353C80(func_L01_004914D0(context));
    }
}
/* localdecomp:end func_L39_005E6B08 */

/* localdecomp:start func_L39_005E6C78 */
extern s32 func_L01_00517688(void);
extern s32 func_003B9BD0(s32);
extern s32 func_003B9C58(s32);
extern s32 D_001D8448_sda[] __attribute__((section(".sdata")));
__asm__(".extern D_001D8448_sda, 8");
extern s32 D_001D8458_sda[] __attribute__((section(".sdata")));
__asm__(".extern D_001D8458_sda, 8");
extern s32 D_001D84B8_sda;

/* Records the selected row of the current context's option list, and starts a 30 frame countdown
   when it changes. */
void func_L39_005E6C78(void) {
    s32 context = 0;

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
    D_001D8448_sda[func_L01_00517688()] = func_003B9C58(func_003B9BD0(context));
    if (D_001D8458_sda[func_L01_00517688()] != D_001D8448_sda[func_L01_00517688()]) {
        D_001D84B8_sda = 30;
    }
    if (D_001D84B8_sda != 0) {
        D_001D84B8_sda--;
    }
    D_001D8458_sda[func_L01_00517688()] = D_001D8448_sda[func_L01_00517688()];
}
/* localdecomp:end func_L39_005E6C78 */
