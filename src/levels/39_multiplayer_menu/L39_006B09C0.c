#include "common.h"

/* localdecomp:start func_L39_006B09C0 */
typedef struct MainMenuWidget MainMenuWidget;
typedef struct MainMenuWidgetMethods {
    u8 pad0[0x1C];
    void (*setState)(MainMenuWidget *, s32, s32);
    u8 pad20[0x44 - 0x20];
    void (*setTextOffset)(MainMenuWidget *, s32, f32, f32);
    void (*setAlignment)(MainMenuWidget *, s32, s32);
    void (*setFlags)(MainMenuWidget *, s32, s32);
    u8 pad50[0xB8 - 0x50];
    void (*setEditText)(MainMenuWidget *, s32);
} MainMenuWidgetMethods;
struct MainMenuWidget {
    u8 pad[0x60];
    MainMenuWidgetMethods *methods;
};

typedef struct MainMenuScreen {
    u8 pad0[0x110];
    MainMenuWidget *items[4];
    MainMenuWidget *description;
    u8 pad124[0x2A8 - 0x124];
    u8 savedFlag;
    u8 pad2A9[3];
    s32 displayState;
} MainMenuScreen;

typedef struct { u8 pad0[0x280]; u8 displayFlag; } MainMenuDisplayFlagData;
__asm__(".extern D_L39_00247914, 16");
extern MainMenuDisplayFlagData *D_L39_00247914;
typedef struct {
    u8 pad0[0x120];
    s32 mode;
    s32 pad124;
    s32 clock;
    u8 pad12C[0x2C9 - 0x12C];
    u8 networkFlag;
    u8 pad2CA[0x63C - 0x2CA];
    s32 flags;
} MainMenuModeData;
extern MainMenuModeData D_001A5CD0;
extern s32 D_L39_003D2880[];
s32 func_L39_0067F100(s32);
void func_L39_0068A9B8(s32);
void func_L39_0068A4A8(void *, s32, s32, f32, f32, f32, f32, s32);
void func_L39_00689F00(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32);
void func_L39_00689B80(void *);
void func_L39_0068AAB8(void *);
s32 func_L01_005169C8(s32, f32);
s32 func_00381FF0(s32);
s32 func_L39_0068B2F8(void *, s32, s32);

/* mp_main_menu_open: (screen) Screen 24 (multiplayer main menu). Restore the menu appearance
 * and reset network state before choosing a play mode. */
void func_L39_006B09C0(MainMenuScreen *screen)
{
    s32 i;
    MainMenuDisplayFlagData *manager = D_L39_00247914;
    u8 previous = manager->displayFlag;

    manager->displayFlag = 1;
    screen->displayState = 0;
    screen->savedFlag = previous;
    func_L39_0067F100(0x380000);
    func_L39_0068A9B8(1);
    func_L39_0068A4A8(screen, 0, 3, 0.501f, 0.4257500171661377f, 0.07825002074241638f, 0.432f, 0x332299DE);
    func_L39_00689F00(screen, 0, 3, 3, 1.5f, 1.5f, 0.432f, 0.057f, 0.057f, 0.1f);
    func_L39_00689B80(screen);
    func_L39_0068AAB8(screen);
    func_L01_005169C8(D_L39_003D2880[0], 0.5f);
    func_L01_005169C8(D_L39_003D2880[1], 0.5f);
    func_L01_005169C8(D_L39_003D2880[2], 0.5f);
    func_L01_005169C8(D_L39_003D2880[3], 0.5f);
    for (i = 0; i < 4; i++) {
        screen->items[i]->methods->setFlags(screen->items[i], 0x40, 1);
        screen->items[i]->methods->setTextOffset(screen->items[i], 1, 0.432f, 0.0f);
    }
    if (D_001A5CD0.networkFlag != 0) {
        screen->description->methods->setState(screen->description, 0, 0);
    } else {
        screen->description->methods->setState(screen->description, 1, 0);
        screen->description->methods->setEditText(screen->description, func_00381FF0(0x1A5F));
        screen->description->methods->setAlignment(screen->description, 3, 3);
    }
    if (D_001A5CD0.networkFlag == 0) {
        screen->items[0]->methods->setState(screen->items[0], 2, 0);
        func_L39_0068B2F8(screen, 1, 0);
    } else {
        func_L39_0068B2F8(screen, 0, 0);
    }
    D_001A5CD0.mode = 2;
    D_001A5CD0.clock = 0;
    D_001A5CD0.flags = 0;
}
/* localdecomp:end func_L39_006B09C0 */
