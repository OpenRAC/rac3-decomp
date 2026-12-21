#include "common.h"

/* localdecomp:start func_L39_006ABC38 */
extern u8 D_L39_0047DCA0[];
extern u8 D_L39_00248AA0[];
extern void *func_L39_00688388(void *);
extern s32 func_00381FF0(s32);
extern void func_0019AE60(void);
extern void func_L39_0068CD28(u8 *, void *, f32, f32, f32, f32);
extern void func_L39_00689670(void *, void *);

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
    func_L39_0068CD28((u8 *)item, text, x, y, width, height);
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
void *func_L39_006ABC38(LocalCreateScreen *screen) {
    func_L39_00688388(screen);
    screen->methods = D_L39_0047DCA0;
    screen->storage = screen->text;
    {
        s32 maps[10] = { func_00381FF0(0xBB1), func_00381FF0(0xBB2), func_00381FF0(0xDA), func_00381FF0(0xBB4), func_00381FF0(0xD8), func_00381FF0(0xD4), func_00381FF0(0x18C4), func_00381FF0(0x18C5), func_00381FF0(0x18C6), func_00381FF0(0x18C7) };
        s32 modes[3] = { func_00381FF0(0x1024), func_00381FF0(0x10E2), func_00381FF0(0x1026) };
        LocalCreateNumber map, mode, timeLimit;
        LocalCreateLabel weapons, rules, preview, detail;
        LocalCreatePage page;
        s32 i;
        u8 *weaponFlag;

        func_0019AE60();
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
        S_init_006ABC38(&map, (void *)func_00381FF0(0xFE9), 0.10800001f, 0.17267853f, 0.37f, 0.05f, 10, maps);
        S_init_006ABC38(&mode, (void *)func_00381FF0(0xFBB), 0.10800001f, 0.273392856f, 0.37f, 0.05f, 3, modes);
        N_init_006ABC38(&timeLimit, (void *)func_00381FF0(0x10E7), 0.10800001f, 0.374107122f, 0.37f, 0.05f, screen->timeLimit, 0x23, 5, 0x102C, 0x116B, 0x116B);
        A_init_006ABC38(&weapons, (void *)func_00381FF0(0x116D), 0.293f, 0.474821419f, 0.37f, 0.05f);
        A_init_006ABC38(&rules, (void *)func_00381FF0(0x10E3), 0.293f, 0.575535715f, 0.37f, 0.05f);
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
        func_L39_00689670(screen, &page);
    }
    return screen;
}
/* localdecomp:end func_L39_006ABC38 */

LINKER_REMNANT("asm/levels", func_L39_006AC170);
