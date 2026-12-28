#include "common.h"
#include "version.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "structs/multiplayer_menu_records.h"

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

extern u8 mp_main_menu_methods[];
extern char D_L39_00248E18[];
extern void *mp_menu_init(void *);
extern void *text_get(s32);
extern void mp_menu_item_init(u8 *arg0, void *arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5);
extern void mp_menu_build_items(void *, void *);

/* Prepare the base item description. */
static __inline__ void lab_006B0728(MainMenuItem *item, void *text, f32 x, f32 y, f32 width, f32 height) {
    item->type = 0;
    mp_menu_item_init((u8 *)item, text, x, y, width, height);
}

/* Prepare the label description. */
static __inline__ void A_init_006B0728(MainMenuData *item, void *text, f32 x, f32 y, f32 width, f32 height) {
    lab_006B0728(&item->base, text, x, y, width, height);
    item->base.type = 1;
}

/* Prepare the text panel description. */
static __inline__ void L_init_006B0728(MainMenuLabel *item, void *text, f32 x, f32 y, f32 width, f32 height) {
    lab_006B0728(&item->base, text, x, y, width, height);
    item->textMode = 0;
    item->base.type = 9;
}

/* Prepare the page description. */
static __inline__ void D_init_006B0728(MainMenuPage *page) {
    lab_006B0728(&page->base, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    page->pageId = 0x2E;
    page->itemCount = 0;
    page->base.x = 0;
    page->base.y = 0;
    page->base.width = 1.0f;
    page->base.height = 1.0f;
}

/*
 * Screen 24 (multiplayer main menu). Build Online Play, Local Play, Edit Profiles and Exit with
 * the description panel. Return the initialized screen.
 */
struct MpMainMenuScreen *mp_main_menu_init(s32 storage) {
    struct MpMainMenuScreen *screen = (struct MpMainMenuScreen *)storage;
#ifdef VERSION_ASIA
    /* only local play: no online item, no profiles and no text field */
    MainMenuData local, exit;
#else
    MainMenuData online, local, profiles, exit;
    MainMenuLabel list;
#endif
    MainMenuPage page;

    mp_menu_init(screen);
    screen->unk_2A4 = screen->unk_2B0;
    screen->unk_60 = mp_main_menu_methods;

#ifdef VERSION_ASIA
    A_init_006B0728(&local, text_get(0xF58), 0.501f, 0.439f, 0.432f, 0.05f);
    A_init_006B0728(&exit, text_get(0x15CE), 0.501f, 0.569f, 0.432f, 0.05f);
    D_init_006B0728(&page);
    page.items[0] = &local;
    page.items[1] = &exit;
    page.itemCount = 2;
#else
    A_init_006B0728(&online, text_get(0xF56), 0.501f, 0.386625f, 0.432f, 0.05f);
    A_init_006B0728(&local, text_get(0xF58), 0.501f, 0.464875f, 0.432f, 0.05f);
    A_init_006B0728(&profiles, text_get(0x18CC), 0.501f, 0.54312503f, 0.432f, 0.05f);
    A_init_006B0728(&exit, text_get(0x15CE), 0.501f, 0.621375f, 0.432f, 0.05f);
    L_init_006B0728(&list, D_L39_00248E18, 0.5f, 0.85f, 0.82f, 0.15f);
    D_init_006B0728(&page);
    page.items[0] = &online;
    page.items[1] = &local;
    page.items[2] = &profiles;
    page.items[3] = &exit;
    page.items[4] = &list;
    page.itemCount = 5;
#endif
    mp_menu_build_items(screen, &page);
    screen->unk_2A8 = 0;
    return screen;
}
/* localdecomp:end func_L39_006B0728 */
