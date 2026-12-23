#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* localdecomp:start func_L39_00699838 */
/* from `mp_local_create_init` (same file family: same a/b arrays, typed init helpers) */
typedef struct {
    s32 type;
    char text[0x34];
    f32 x, y, width, height;
} CreateItem;

typedef struct {
    CreateItem base;
    char initialText[0xC8];
    s32 maxLength;
    u8 entryMode, editFlag, inputFlag;
    u8 pad117;
} CreateEditField;

typedef struct {
    CreateItem base;
    s32 choiceCount;
    s32 *choices;
    s32 selection;
    u8 pad54[0x70 - 0x54];
} CreateChoice;

typedef struct {
    CreateItem base;
    s32 value, minimum, maximum, step, zeroLabel, singularLabel, pluralLabel;
    u8 pad64[0x70 - 0x64];
} CreateNumber;

typedef struct {
    CreateItem base;
    u8 textMode;
    u8 pad49[3];
    s32 imageIndex;
} CreatePanel;

typedef struct {
    CreateItem base;
    s32 pageId;
    s32 itemCount;
    void *items[0x60];
} CreatePage;

extern u8 mp_create_methods[];
extern char mp_create_empty_text[];
extern char D_001DCA30_sda[] __attribute__((section(".sdata")));
__asm__(".extern D_001DCA30_sda, 8");
extern void *mp_menu_init(void *);
extern void *mp_game_settings_create(void *);
extern s32 text_get(s32);
extern void net_reset_game_options(void);
extern void mp_strncpy(char *, char *, s32);
extern void mp_menu_item_init(u8 *, void *, f32, f32, f32, f32);
extern void mp_menu_build_items(void *, void *);

/* lab_00699838: (item, text, x, y, width, height) Prepare the base item description. */
static __inline__ void lab_00699838(CreateItem *item, void *text, f32 x, f32 y, f32 width, f32 height) {
    item->type = 0;
    mp_menu_item_init((u8 *)item, text, x, y, width, height);
}

/* T_init_00699838: (item, text, x, y, width, height, initialText, limit, entryMode, editFlag,
 * inputFlag) Prepare the edit field description. */
static __inline__ void T_init_00699838(CreateEditField *item, void *text, f32 x, f32 y, f32 width, f32 height, char *initialText, s32 limit, u8 entryMode, u8 editFlag, u8 inputFlag) {
    lab_00699838(&item->base, text, x, y, width, height);
    item->base.type = 8;
    if (initialText == 0) {
        item->initialText[0] = 0;
    } else {
        mp_strncpy(item->initialText, initialText, 0xC7);
        item->initialText[0xC7] = 0;
    }
    item->entryMode = entryMode;
    item->maxLength = limit;
    item->editFlag = editFlag;
    item->inputFlag = inputFlag;
}

/* S_init_00699838: (item, text, x, y, width, height, count, values) Prepare the choice list
 * description. */
static __inline__ void S_init_00699838(CreateChoice *item, void *text, f32 x, f32 y, f32 width, f32 height, s32 count, s32 *values) {
    lab_00699838(&item->base, text, x, y, width, height);
    item->base.type = 3;
    item->choiceCount = count;
    item->choices = values;
    item->selection = 0;
}

/* N_init_00699838: (item, text, x, y, width, height, value, minimum, maximum, step, zeroLabel,
 * singularLabel, pluralLabel) Prepare the number selector description. */
static __inline__ void N_init_00699838(CreateNumber *item, void *text, f32 x, f32 y, f32 width, f32 height, s32 value, s32 minimum, s32 maximum, s32 step, s32 zeroLabel, s32 singularLabel, s32 pluralLabel) {
    lab_00699838(&item->base, text, x, y, width, height);
    item->base.type = 6;
    item->value = value;
    item->minimum = minimum;
    item->maximum = maximum;
    item->step = step;
    item->zeroLabel = zeroLabel;
    item->pluralLabel = pluralLabel;
    item->singularLabel = singularLabel;
}

/* C_init_00699838: (item, text, x, y, width, height) Prepare the check box description. */
static __inline__ void C_init_00699838(CreatePanel *item, void *text, f32 x, f32 y, f32 width, f32 height) {
    lab_00699838(&item->base, text, x, y, width, height);
    item->base.type = 2;
}

/* A_init_00699838: (item, text, x, y, width, height) Prepare the label description. */
static __inline__ void A_init_00699838(CreatePanel *item, void *text, f32 x, f32 y, f32 width, f32 height) {
    lab_00699838(&item->base, text, x, y, width, height);
    item->base.type = 1;
}

/* B_init_00699838: (item, text, x, y, width, height) Prepare the image panel description. */
static __inline__ void B_init_00699838(CreatePanel *item, void *text, f32 x, f32 y, f32 width, f32 height) {
    lab_00699838(&item->base, text, x, y, width, height);
    item->base.type = 4;
    item->textMode = 0;
}

/* D_init_00699838: (page) Prepare the page description. */
static __inline__ void D_init_00699838(CreatePage *page) {
    lab_00699838(&page->base, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    page->pageId = 0x2E;
    page->itemCount = 0;
    page->base.x = 0;
    page->base.y = 0;
    page->base.width = 1.0f;
    page->base.height = 1.0f;
}

/* mp_create_init: (screen) Screen 12 (Create Game). Build the name, map and mode controls, slot
 * limits, password and two previews. Return the initialized screen. */
void *mp_create_init(u8 *screen) {
    ((void (*)(void *))mp_menu_init)(screen);
    *(void **)(screen + 0x60) = mp_create_methods;
    mp_game_settings_create(screen + 0x384);
    *(void **)(screen + 0x2A4) = screen + 0x62C;
    {
        s32 mapNames[10] = { text_get(0xBB1), text_get(0xBB2), text_get(0xDA), text_get(0xBB4), text_get(0xD8), text_get(0xD4), text_get(0x18C4), text_get(0x18C5), text_get(0x18C6), text_get(0x18C7) };
        s32 modeNames[3] = { text_get(0x1024), text_get(0x10E2), text_get(0x1026) };
        CreateEditField gameName;
        CreateChoice map, mode;
        CreateNumber maxPlayers, reservedA, reservedB, localPlayers, timeLimit;
        CreatePanel usePassword, password, weapons, options, mapPreview, mapDetail;
        CreatePage page;
        s32 i;
        s32 previewIndex = 8;
        s32 detailIndex = 0x12;
        u8 *weaponFlag;

        net_reset_game_options();
        *(s32 *)(screen + 0x2A8) = 0;
        *(s32 *)(screen + 0x2EC) = -1;
        *(s32 *)(screen + 0x2F0) = -1;
        *(s32 *)(screen + 0x2F4) = -1;
        *(u8 *)(screen + 0x2E8) = 1;
        *(s32 *)(screen + 0x2E0) = 20;
        *(s32 *)(screen + 0x2E4) = 3;
        *(s32 *)(screen + 0x2AC) = 0;
        *(s32 *)(screen + 0x2B0) = 0;
        *(s32 *)(screen + 0x2DC) = 0;
        *(s32 *)(screen + 0x2B4) = 0;
        *(s32 *)(screen + 0x2B8) = 1;
        *(s32 *)(screen + 0x2BC) = 1;
        *(s32 *)(screen + 0x2C0) = 0;
        *(s32 *)(screen + 0x2C4) = 1;
        *(s32 *)(screen + 0x2C8) = 0;
        *(s32 *)(screen + 0x2CC) = 0;
        *(s32 *)(screen + 0x2D0) = 0;
        i = 7;
        weaponFlag = screen + 0x2DB;
        for (; i >= 0; i--) {
            *weaponFlag-- = 1;
        }
        T_init_00699838(&gameName, (void *)text_get(0xFE6), 0.10800001f, 0.17267853f, 0.37f, 0.05f, mp_create_empty_text, 16, 0, 1, 0);
        S_init_00699838(&map, (void *)text_get(0xFE9), 0.10800001f, 0.2230357f, 0.37f, 0.05f, 10, mapNames);
        S_init_00699838(&mode, (void *)text_get(0xFBB), 0.10800001f, 0.27339286f, 0.37f, 0.05f, 3, modeNames);
        N_init_00699838(&maxPlayers, (void *)text_get(0x1005), 0.10800001f, 0.32375f, 0.37f, 0.05f, 8, 2, 8, 1, -1, -1, -1);
        N_init_00699838(&reservedA, (void *)text_get(0x1176), 0.10800001f, 0.37410712f, 0.37f, 0.05f, 0, 0, 7, 1, -1, -1, -1);
        N_init_00699838(&reservedB, (void *)text_get(0x1177), 0.10800001f, 0.4244643f, 0.37f, 0.05f, 0, 0, 7, 1, -1, -1, -1);
        N_init_00699838(&localPlayers, (void *)text_get(0xFE7), 0.10800001f, 0.47482142f, 0.37f, 0.05f, 1, 1, 2, 1, -1, -1, -1);
        N_init_00699838(&timeLimit, (void *)text_get(0x10E7), 0.10800001f, 0.52517855f, 0.37f, 0.05f, 0, 0, 0x23, 5, 0x102C, 0x116B, 0x116B);
        C_init_00699838(&usePassword, (void *)text_get(0x132A), 0.10800001f, 0.5755357f, 0.37f, 0.05f);
        A_init_00699838(&password, mp_create_empty_text, 0.293f, 0.6258929f, 0.37f, 0.05f);
        A_init_00699838(&weapons, (void *)text_get(0x116D), 0.293f, 0.67625f, 0.37f, 0.05f);
        A_init_00699838(&options, (void *)text_get(0x10E3), 0.293f, 0.72660714f, 0.37f, 0.05f);
        B_init_00699838(&mapPreview, D_001DCA30_sda, 0.708f, 0.266f, 0.385f, 0.235f);
        mapPreview.imageIndex = previewIndex;
        B_init_00699838(&mapDetail, D_001DCA30_sda, 0.708f, 0.631f, 0.385f, 0.44099998f);
        mapDetail.imageIndex = detailIndex;
        D_init_00699838(&page);
        page.itemCount = 0xE;
        page.items[0] = &gameName;
        page.items[1] = &map;
        page.items[2] = &mode;
        page.items[3] = &maxPlayers;
        page.items[4] = &reservedA;
        page.items[5] = &reservedB;
        page.items[6] = &localPlayers;
        page.items[7] = &timeLimit;
        page.items[8] = &usePassword;
        page.items[9] = &password;
        page.items[10] = &weapons;
        page.items[11] = &options;
        page.items[12] = &mapPreview;
        page.items[13] = &mapDetail;
        mp_menu_build_items(screen, &page);
    }
    return screen;
}
/* localdecomp:end func_L39_00699838 */
