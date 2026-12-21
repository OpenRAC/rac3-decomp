#include "common.h"

typedef void (*FnVt_006C7F08)(void *, s32, s32);

/* localdecomp:start func_L39_006C82C8 */
typedef struct CitySelectWidget CitySelectWidget;
typedef struct {
    u8 pad[0x1C];
    void (*setState)(CitySelectWidget *, s32, s32);
    u8 pad20[0x40 - 0x20];
    void (*setFont)(CitySelectWidget *, s32);
    u8 pad44[0x48 - 0x44];
    void (*setAlignment)(CitySelectWidget *, s32, s32);
    void (*setFlags)(CitySelectWidget *, s32, s32);
    u8 pad50[0x6C - 0x50];
    void (*setChoices)(CitySelectWidget *, s32, s32 *);
    u8 pad70[0x84 - 0x70];
    void (*setListMode)(CitySelectWidget *, s32);
    u8 pad88[0x90 - 0x88];
    void (*setRowHeight)(CitySelectWidget *, f32);
} CitySelectWidgetMethods;
struct CitySelectWidget { u8 pad[0x60]; CitySelectWidgetMethods *methods; };
typedef struct {
    u8 pad[0x110];
    CitySelectWidget *title;
    CitySelectWidget *list;
    CitySelectWidget *back;
    u8 pad11C[0x29C - 0x11C];
    u8 hasFrame;
    u8 pad29D[0x2A8 - 0x29D];
    s32 result;
    s32 pad2AC;
    s32 revision;
} CitySelectScreen;
s32 func_L39_0067F100(s32);
void func_L39_0068A9B8(s32);
void func_L39_00689BD8(void *, s32);
void func_L39_00689D28(void *, s32);
void func_L39_0068AAB8(void *);
extern s32 func_00381FF0();

/* mp_city_select_open: (screen) Screen 36 (City Select). Set up the list with a waiting message
 * and clear the result and revision. */
void func_L39_006C82C8(CitySelectScreen *screen) {
    s32 names[1];

    func_L39_0067F100(0x440000);
    if (screen->hasFrame == 0) {
        func_L39_0068A9B8(0);
        func_L39_00689BD8(screen, func_00381FF0(0xFB6));
        func_L39_00689D28(screen, func_00381FF0(0x124));
        screen->title->methods->setState(screen->title, 0, 0);
        screen->back->methods->setState(screen->back, 0, 0);
    } else {
        screen->title->methods->setState(screen->title, 1, 0);
        screen->back->methods->setState(screen->back, 0, 0);
    }
    func_L39_0068AAB8(screen);
    names[0] = func_00381FF0(0x100B);
    screen->list->methods->setChoices(screen->list, 1, names);
    screen->list->methods->setState(screen->list, 2, 0);
    screen->list->methods->setListMode(screen->list, 1);
    screen->list->methods->setFlags(screen->list, 0x40, 1);
    screen->list->methods->setFont(screen->list, 1);
    screen->title->methods->setFlags(screen->title, 0x40, 1);
    screen->back->methods->setFlags(screen->back, 0x40, 1);
    if (screen->hasFrame != 0) {
        screen->list->methods->setAlignment(screen->list, 1, 0);
    }
    screen->list->methods->setRowHeight(screen->list, 0.05f);
    screen->revision = -1;
    screen->result = -1;
}
/* localdecomp:end func_L39_006C82C8 */
