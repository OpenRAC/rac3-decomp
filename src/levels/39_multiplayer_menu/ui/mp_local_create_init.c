#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* localdecomp:start func_L39_006ABC38 */
extern u8 mp_local_create_methods[];
extern u8 D_L39_00248AA0[];
extern void *mp_menu_init(void *);
extern s32 text_get(s32);
extern void net_reset_game_options(void);
extern void mp_menu_item_init(u8 *, void *, f32, f32, f32, f32);
extern void mp_menu_build_items(void *, void *);

typedef struct {
    s32 type;
    char text[0x34];
    f32 x, y, width, height;
} LocalCreateItem;

typedef struct {
    LocalCreateItem base;
    s32 value;
    s32 *minimum;
    s32 maximum, step, zeroLabel, singularLabel, pluralLabel;
    u8 pad64[0x70 - 0x64];
} LocalCreateNumber;

typedef struct {
    LocalCreateItem base;
    u8 textMode;
    u8 pad49[3];
    s32 imageIndex;
} LocalCreateLabel;

typedef struct {
    LocalCreateItem base;
    s32 pageId;
    s32 itemCount;
    void *items[0x60];
} LocalCreatePage;

typedef struct {
    u8 pad0[0x60];
    void *methods;
    u8 pad64[0x2A4 - 0x64];
    char *storage;
    s32 mode;
    s32 savedMode;
    s32 noVehicles, teams, toggle, style, nodeRule, option27, option28, names;
    u8 weapons[8];
    s32 timeLimit;
    s32 killLimit;
    s32 captureLimit;
    u8 nodes;
    u8 pad2E5[3];
    char text[1];
} LocalCreateScreen;

/* lab_006ABC38: (item, text, x, y, width, height) Prepare the base item description. */
static __inline__ void lab_006ABC38(LocalCreateItem *item, void *text, f32 x, f32 y, f32 width, f32 height) {
    item->type = 0;
    mp_menu_item_init((u8 *)item, text, x, y, width, height);
}

/* S_init_006ABC38: (item, text, x, y, width, height, count, values) Prepare the choice list
 * description. */
static __inline__ void S_init_006ABC38(LocalCreateNumber *item, void *text, f32 x, f32 y, f32 width, f32 height, s32 count, s32 *values) {
    lab_006ABC38(&item->base, text, x, y, width, height);
    item->base.type = 3;
    item->value = count;
    item->minimum = values;
    item->maximum = 0;
}

/* N_init_006ABC38: (item, text, x, y, width, height, value, maximum, step, zeroLabel,
 * singularLabel, pluralLabel) Prepare the number selector description. */
static __inline__ void N_init_006ABC38(LocalCreateNumber *item, void *text, f32 x, f32 y, f32 width, f32 height, s32 value, s32 maximum, s32 step, s32 zeroLabel, s32 singularLabel, s32 pluralLabel) {
    lab_006ABC38(&item->base, text, x, y, width, height);
    item->base.type = 6;
    item->value = value;
    item->minimum = 0;
    item->maximum = maximum;
    item->step = step;
    item->zeroLabel = zeroLabel;
    item->pluralLabel = pluralLabel;
    item->singularLabel = singularLabel;
}

/* A_init_006ABC38: (item, text, x, y, width, height) Prepare the label description. */
static __inline__ void A_init_006ABC38(LocalCreateLabel *item, void *text, f32 x, f32 y, f32 width, f32 height) {
    lab_006ABC38(&item->base, text, x, y, width, height);
    item->base.type = 1;
}

/* B_init_006ABC38: (item, text, x, y, width, height, limit) Prepare the image panel
 * description. */
static __inline__ void B_init_006ABC38(LocalCreateLabel *item, void *text, f32 x, f32 y, f32 width, f32 height, s32 limit) {
    lab_006ABC38(&item->base, text, x, y, width, height);
    item->base.type = 4;
    item->imageIndex = limit;
    item->textMode = 0;
}

/* D_init_006ABC38: (page) Prepare the page description. */
static __inline__ void D_init_006ABC38(LocalCreatePage *page) {
    lab_006ABC38(&page->base, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    page->pageId = 0x2E;
    page->itemCount = 0;
    page->base.x = 0;
    page->base.y = 0;
    page->base.width = 1.0f;
    page->base.height = 1.0f;
}

/* mp_local_create_init: (screen) Screen 21 (local Create Game). Build the map, game mode and
 * time selectors with two previews and links to the option overlays. Return the initialized
 * screen. */
void *mp_local_create_init(LocalCreateScreen *screen) {
    mp_menu_init(screen);
    screen->methods = mp_local_create_methods;
    screen->storage = screen->text;
    {
        s32 maps[10] = { text_get(0xBB1), text_get(0xBB2), text_get(0xDA), text_get(0xBB4), text_get(0xD8), text_get(0xD4), text_get(0x18C4), text_get(0x18C5), text_get(0x18C6), text_get(0x18C7) };
        s32 modes[3] = { text_get(0x1024), text_get(0x10E2), text_get(0x1026) };
        LocalCreateNumber map, mode, timeLimit;
        LocalCreateLabel weapons, rules, preview, detail;
        LocalCreatePage page;
        s32 i;
        u8 *weaponFlag;

        net_reset_game_options();
        screen->nodes = 1;
        screen->killLimit = 0x14;
        screen->captureLimit = 3;
        screen->mode = 0;
        screen->timeLimit = 0;
        screen->noVehicles = 0;
        screen->teams = 1;
        screen->toggle = 1;
        screen->style = 0;
        screen->nodeRule = 1;
        screen->option27 = 0;
        screen->option28 = 0;
        screen->names = 0;
        i = 7;
        weaponFlag = &screen->weapons[7];
        for (; i >= 0; i--) {
            *weaponFlag-- = 1;
        }
        S_init_006ABC38(&map, (void *)text_get(0xFE9), 0.10800001f, 0.17267853f, 0.37f, 0.05f, 10, maps);
        S_init_006ABC38(&mode, (void *)text_get(0xFBB), 0.10800001f, 0.273392856f, 0.37f, 0.05f, 3, modes);
        N_init_006ABC38(&timeLimit, (void *)text_get(0x10E7), 0.10800001f, 0.374107122f, 0.37f, 0.05f, screen->timeLimit, 0x23, 5, 0x102C, 0x116B, 0x116B);
        A_init_006ABC38(&weapons, (void *)text_get(0x116D), 0.293f, 0.474821419f, 0.37f, 0.05f);
        A_init_006ABC38(&rules, (void *)text_get(0x10E3), 0.293f, 0.575535715f, 0.37f, 0.05f);
        B_init_006ABC38(&preview, D_L39_00248AA0, 0.708f, 0.266f, 0.385f, 0.235f, 7);
        B_init_006ABC38(&detail, D_L39_00248AA0, 0.708f, 0.631f, 0.385f, 0.440999985f, 0x11);
        D_init_006ABC38(&page);
        page.itemCount = 7;
        page.items[0] = &map;
        page.items[1] = &mode;
        page.items[2] = &timeLimit;
        page.items[3] = &weapons;
        page.items[4] = &rules;
        page.items[5] = &preview;
        page.items[6] = &detail;
        mp_menu_build_items(screen, &page);
    }
    return screen;
}
/* localdecomp:end func_L39_006ABC38 */

LINKER_REMNANT("asm/levels", func_L39_006AC170);
