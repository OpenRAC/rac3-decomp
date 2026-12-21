#include "common.h"

LINKER_REMNANT("asm/levels", func_L39_006B0720);

/* localdecomp:start func_L39_006B0728 */
typedef struct {
    s32 type;
    char text[0x34];
    f32 x, y, width, height;
} MainMenuItem;

typedef struct {
    MainMenuItem base;
    u8 pad48[8];
} MainMenuData;

typedef struct {
    MainMenuItem base;
    u8 textMode;
    u8 pad49[0x407];
} MainMenuLabel;

typedef struct {
    MainMenuItem base;
    s32 pageId;
    s32 itemCount;
    void *items[5];
    u8 pad64[0x1D0 - 0x64];
} MainMenuPage;

extern u8 D_L39_0047E0A0[];
extern char D_L39_00248E18[];
extern void *func_L39_00688388(void *);
extern void *func_00381FF0(s32);
extern void func_L39_0068CD28(u8 *arg0, void *arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5);
extern void func_L39_00689670(void *, void *);

/* lab_006B0728: (item, text, x, y, width, height) Prepare the base item description. */
static __inline__ void lab_006B0728(MainMenuItem *item, void *text, f32 x, f32 y, f32 width, f32 height) {
    item->type = 0;
    func_L39_0068CD28((u8 *)item, text, x, y, width, height);
}

/* A_init_006B0728: (item, text, x, y, width, height) Prepare the label description. */
static __inline__ void A_init_006B0728(MainMenuData *item, void *text, f32 x, f32 y, f32 width, f32 height) {
    lab_006B0728(&item->base, text, x, y, width, height);
    item->base.type = 1;
}

/* L_init_006B0728: (item, text, x, y, width, height) Prepare the text panel description. */
static __inline__ void L_init_006B0728(MainMenuLabel *item, void *text, f32 x, f32 y, f32 width, f32 height) {
    lab_006B0728(&item->base, text, x, y, width, height);
    item->textMode = 0;
    item->base.type = 9;
}

/* D_init_006B0728: (page) Prepare the page description. */
static __inline__ void D_init_006B0728(MainMenuPage *page) {
    lab_006B0728(&page->base, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    page->pageId = 0x2E;
    page->itemCount = 0;
    page->base.x = 0;
    page->base.y = 0;
    page->base.width = 1.0f;
    page->base.height = 1.0f;
}

/* mp_main_menu_init: (storage) Screen 24 (multiplayer main menu). Build Online Play, Local
 * Play, Edit Profiles and Exit with the description panel. Return the initialized screen. */
void *func_L39_006B0728(s32 storage) {
    u8 *screen = (u8 *)storage;
    MainMenuData online, local, profiles, exit;
    MainMenuLabel list;
    MainMenuPage page;

    func_L39_00688388(screen);
    *(u8 **)(screen + 0x2A4) = screen + 0x2B0;
    *(u8 **)(screen + 0x60) = D_L39_0047E0A0;

    A_init_006B0728(&online, func_00381FF0(0xF56), 0.501f, 0.386625f, 0.432f, 0.05f);
    A_init_006B0728(&local, func_00381FF0(0xF58), 0.501f, 0.464875f, 0.432f, 0.05f);
    A_init_006B0728(&profiles, func_00381FF0(0x18CC), 0.501f, 0.54312503f, 0.432f, 0.05f);
    A_init_006B0728(&exit, func_00381FF0(0x15CE), 0.501f, 0.621375f, 0.432f, 0.05f);
    L_init_006B0728(&list, D_L39_00248E18, 0.5f, 0.85f, 0.82f, 0.15f);
    D_init_006B0728(&page);
    page.items[0] = &online;
    page.items[1] = &local;
    page.items[2] = &profiles;
    page.items[3] = &exit;
    page.items[4] = &list;
    page.itemCount = 5;
    func_L39_00689670(screen, &page);
    *(u8 *)(screen + 0x2A8) = 0;
    return screen;
}
/* localdecomp:end func_L39_006B0728 */
