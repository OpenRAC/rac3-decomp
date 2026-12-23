#include "common.h"

/* declared by functions of L39_006B0720.c, which this file was cut from */
void func_L39_00688400(void *, s32);

/* localdecomp:start func_L39_006B15F8 */
typedef struct OnlineWidget OnlineWidget;

typedef struct {
    char pad0[0x1C];
    void (*setState)(OnlineWidget *, s32, s32);
    char pad20[0x20];
    void (*setFont)(OnlineWidget *, s32);
    char pad44[0x0];
    void (*setTextOffset)(OnlineWidget *, s32, f32, f32);
    char pad48[0x4];
    void (*setFlags)(OnlineWidget *, s32, s32);
    char pad50[0x1C];
    s32 (*setChoices)(OnlineWidget *, s32, char **);
    char pad70[0x14];
    void (*setListMode)(OnlineWidget *, s32);
    char pad88[0x8];
    void (*setRowHeight)(OnlineWidget *, f32);
} OnlineWidgetMethods;

struct OnlineWidget {
    char pad[0x60];
    OnlineWidgetMethods *methods;
};

typedef struct {
    char pad0[0x110];
    OnlineWidget *items[8];
    char pad130[0x4];
    OnlineWidget *item9;
    OnlineWidget *buddyList;
    OnlineWidget *help;
    char pad140[0x16C];
    s32 searchState;
    s32 lastAction;
    char pad2B4[0x1D8];
    u8 requestBuddies;
} OnlineScreen;

extern char D_L39_00248EA0[];
char *func_00381FF0(s32);
s32 func_L39_0067F100(s32);
void func_L39_0068A9B8(s32);
void func_L39_00689BD8(void *, void *);
void func_L39_00689D28(void *, char *);
void func_L39_00689DB8(void *, char *);
void func_L39_0068A6D0(void *, s32, f32, f32, f32, f32, u32);
void func_L39_0068A4A8(void *, s32, s32, s32, f32, f32, f32, f32);
void func_L39_0068AAB8(void *);
s32 func_L39_0068B2F8(void *, s32, s32);

/* mp_online_open: (screen) Screen 25 (Online Play). Set up the action list and buddy panel,
 * focus Quick Play and request a buddy refresh. */
void func_L39_006B15F8(OnlineScreen *screen)
{
    OnlineWidget **items;
    s32 i;

    items = screen->items;
    func_L39_0067F100(0x390000);
    func_L39_0068A9B8(0);
    func_L39_00689BD8(screen, func_00381FF0(0xF5B));
    func_L39_00689D28(screen, func_00381FF0(0x124));
    func_L39_00689DB8(screen, func_00381FF0(0x18D5));
    func_L39_0068A6D0(screen, 0, 0.272f, 0.34f, 0.372f, 0.405f, 0x332299DE);
    func_L39_0068A6D0(screen, 1, 0.688f, 0.34f, 0.445f, 0.405f, 0x332299DE);
    func_L39_0068A6D0(screen, 2, 0.312f, 0.706f, 0.45f, 0.31f, 0x332299DE);
    func_L39_0068A6D0(screen, 3, 0.728f, 0.706f, 0.367f, 0.31f, 0x332299DE);
    func_L39_0068A4A8(screen, 0, 6, 0x332299DE, 0.272f, 0.2025f, 0.054999992f, 0.33200002f);
    func_L39_0068AAB8(screen);
    {
        char *second[2] = { D_L39_00248EA0, func_00381FF0(0x100C) };
        screen->buddyList->methods->setChoices(screen->buddyList, 2, second);
    }
    screen->buddyList->methods->setState(screen->buddyList, 2, 0);
    screen->buddyList->methods->setListMode(screen->buddyList, 1);
    screen->buddyList->methods->setFont(screen->buddyList, 1);
    screen->buddyList->methods->setRowHeight(screen->buddyList, 0.048333347f);
    screen->item9->methods->setState(screen->item9, 1, 0);
    screen->item9->methods->setFlags(screen->item9, 0x40, 1);
    screen->item9->methods->setTextOffset(screen->item9, 1, 0.32700002f, 0.0f);
    for (i = 7; i >= 0; i--) {
        (*items)->methods->setState(*items, 3, 0);
        (*items)->methods->setFlags(*items, 0x40, 1);
        (*items)->methods->setTextOffset(*items, 1, 0.33200002f, 0.0f);
        items++;
    }
    screen->help->methods->setState(screen->help, 0, 0);
    screen->help->methods->setFont(screen->help, 1);
    screen->items[7]->methods->setState(screen->items[7], 0, 0);
    func_L39_0068B2F8(screen, 0, 0);
    screen->lastAction = 0;
    screen->requestBuddies = 1;
    screen->searchState = 0;
}
/* localdecomp:end func_L39_006B15F8 */
