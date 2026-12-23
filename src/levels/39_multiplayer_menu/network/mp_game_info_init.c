#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* declared by functions of L39_006A29D0.c, which this file was cut from */
extern void *text_get(s32);

/* localdecomp:start func_L39_006A2F50 */
typedef struct GameInfoItem {
    s32 type;
    char name[0x34];
    f32 x;
    f32 y;
    f32 width;
    f32 height;
} GameInfoItem;
typedef struct GameInfoLabel {
    GameInfoItem base;
    u8 textMode;
    s32 imageIndex;
} GameInfoLabel;
typedef struct GameInfoLabel3 {
    GameInfoItem base;
    char text[0x50];
    u8 pad98[0x8];
} GameInfoLabel3;
typedef struct GameInfoChoice {
    GameInfoItem base;
    f32 u0;
    f32 u1;
    f32 v0;
    f32 v1;
    s32 imageId;
    s32 color;
} GameInfoChoice;
typedef struct GameInfoLabel5 {
    GameInfoItem base;
    u8 initialText;
    u8 pad49[0xC7];
    s32 maxLength;
    u8 entryMode;
    u8 editFlag;
    u8 inputFlag;
    u8 pad117[9];
} GameInfoLabel5;
typedef struct GameInfoChoice6 {
    GameInfoItem base;
    s32 listMode;
    s32 firstRow;
    s32 rowText;
    s32 visibleRows;
    s32 rowCount;
    s32 scroll;
    s32 selection;
    f32 rowOffset;
    u8 pad68[8];
} GameInfoChoice6;
typedef struct GameInfoChoice7 {
    GameInfoItem base;
    s32 value;
    s32 minimum;
    s32 maximum;
    s32 step;
    s32 zeroLabel;
    s32 singularLabel;
    s32 pluralLabel;
    u8 pad64[0xC];
} GameInfoChoice7;
typedef struct GameInfoPage {
    GameInfoItem base;
    s32 pageId;
    s32 itemCount;
    void *items[0x60];
} GameInfoPage;

extern u8 mp_game_info_methods[];
extern char mp_game_info_empty_text[];
extern const f32 mp_game_info_field_layout[];
extern s32 mp_game_info_weapon_image_ids[8] __attribute__((section(".sdata")));

/* item_006A2F50: (item, text, x, y, width, height) Prepare the base item description. */
static __inline__ void item_006A2F50(void *item, s32 text, f32 x, f32 y, f32 width, f32 height) {
    extern void mp_menu_item_init(u8 *, s32, f32, f32, f32, f32);
    ((GameInfoItem *)item)->type = 0;
    mp_menu_item_init(item, text, x, y, width, height);
}

/* cell_006A2F50: (item) Prepare the image cell description. */
static __inline__ void cell_006A2F50(GameInfoChoice *item) {
    item_006A2F50(item, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    item->base.type = 12;
    item->imageId = -1;
    item->v0 = 0.0f;
    item->u0 = 0.0f;
    item->v1 = 1.0f;
    item->u1 = 1.0f;
    item->color = 0x706EC8FF;
}

/* f8_006A2F50: (item, text, x, y, width, height, max, entryMode, editFlag, inputFlag) Prepare
 * the edit field description. */
static __inline__ void f8_006A2F50(GameInfoLabel5 *item, s32 text, f32 x, f32 y, f32 width, f32 height, s32 max, u8 entryMode, u8 editFlag, u8 inputFlag) {
    item_006A2F50(item, text, x, y, width, height);
    item->base.type = 8;
    item->initialText = 0;
    item->entryMode = entryMode;
    item->maxLength = max;
    item->editFlag = editFlag;
    item->inputFlag = inputFlag;
}

/* l1_006A2F50: (item, text, x, y, width, height) Prepare the label description. */
static __inline__ void l1_006A2F50(GameInfoLabel *item, s32 text, f32 x, f32 y, f32 width, f32 height) {
    item_006A2F50(item, text, x, y, width, height);
    item->base.type = 1;
}

extern void mp_strncpy(void *, void *, s32);
/* t7_006A2F50: (item, text, x, y, width, height, label) Prepare the text display description. */
static __inline__ void t7_006A2F50(GameInfoLabel3 *item, s32 text, f32 x, f32 y, f32 width, f32 height, char *label) {
    item_006A2F50(item, text, x, y, width, height);
    item->base.type = 7;
    if (label != 0) {
        mp_strncpy(item->text, label, 0x4F);
        item->text[0x4F] = 0;
    } else {
        item->text[0] = 0;
    }
}

/* n5_006A2F50: (item, text, x, y, width, height, data) Prepare the scrolling list description. */
static __inline__ void n5_006A2F50(GameInfoChoice6 *item, s32 text, f32 x, f32 y, f32 width, f32 height, void *data) {
    item_006A2F50(item, text, x, y, width, height);
    item->rowText = (s32)data;
    item->base.type = 5;
    item->listMode = 0;
    item->firstRow = 0;
    item->visibleRows = 8;
    item->rowCount = 0;
    item->scroll = 0;
    item->selection = -1;
    item->rowOffset = 0.0f;
}

/* k6_006A2F50: (item, text, x, y, width, height, value, minimum, maximum, step, zeroLabel,
 * singularLabel, pluralLabel) Prepare the number selector description. */
static __inline__ void k6_006A2F50(GameInfoChoice7 *item, s32 text, f32 x, f32 y, f32 width, f32 height, s32 value, s32 minimum, s32 maximum, s32 step, s32 zeroLabel, s32 singularLabel, s32 pluralLabel) {
    item_006A2F50(item, text, x, y, width, height);
    item->base.type = 6;
    item->value = value;
    item->minimum = minimum;
    item->maximum = maximum;
    item->step = step;
    item->zeroLabel = zeroLabel;
    item->pluralLabel = pluralLabel;
    item->singularLabel = singularLabel;
}

/* m_006A2F50: (page) Prepare the page description. */
static __inline__ void m_006A2F50(GameInfoPage *page) {
    item_006A2F50(page, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    page->pageId = 0x2E;
    page->itemCount = 0;
    page->base.x = 0.0f;
    page->base.y = 0.0f;
    page->base.width = 1.0f;
    page->base.height = 1.0f;
}

/* p4_006A2F50: (item, text, x, y, width, height, selection) Prepare the image panel
 * description. */
static __inline__ void p4_006A2F50(GameInfoLabel *item, s32 text, f32 x, f32 y, f32 width, f32 height, s32 selection) {
    item_006A2F50(item, text, x, y, width, height);
    item->imageIndex = selection;
    item->base.type = 4;
    item->textMode = 0;
}

/* mp_game_info_init: (screen) Screen 16 (Game Info). Build the selected game's details, roster
 * and join controls. Return the initialized screen. */
void *mp_game_info_init(u8 *screen) {
    extern void *mp_menu_init(void *);
    extern void mp_menu_build_items(void *, void *);
    GameInfoLabel box;
    GameInfoChoice skillIcons[4];
    GameInfoChoice weaponIcons[8];
    GameInfoLabel5 gameName;
    GameInfoLabel5 map;
    GameInfoLabel5 type;
    GameInfoLabel5 city;
    GameInfoLabel3 mode;
    GameInfoLabel5 weapons;
    GameInfoLabel rules;
    GameInfoLabel players;
    GameInfoChoice6 roster;
    GameInfoChoice7 localPlayers;
    GameInfoLabel join;
    GameInfoPage menu;
    s32 i;
    void *data;

    mp_menu_init(screen);
    *(u8 **)(screen + 0x2A4) = screen + 0x340;
    *(void **)(screen + 0x60) = mp_game_info_methods;

    p4_006A2F50(&box, mp_game_info_empty_text, 0.50025f, 0.2175f, 0.815f, 0.15f, -1);

    {
        GameInfoChoice *itemPtr = skillIcons;
        s32 itemIndex = 3;
        do {
            cell_006A2F50(itemPtr);
            itemPtr++;
        } while (--itemIndex != -1);
    }
    {
        GameInfoChoice *itemPtr = weaponIcons;
        s32 itemIndex = 7;
        do {
            cell_006A2F50(itemPtr);
            itemPtr++;
        } while (--itemIndex != -1);
    }

    f8_006A2F50(&gameName, text_get(0xFE6), mp_game_info_field_layout[0], mp_game_info_field_layout[5] * 0.0f + mp_game_info_field_layout[1], mp_game_info_field_layout[2], mp_game_info_field_layout[3], 0x20, 0, 0, 0);
    f8_006A2F50(&map, text_get(0xFE9), mp_game_info_field_layout[0], mp_game_info_field_layout[5] + mp_game_info_field_layout[1], mp_game_info_field_layout[2], mp_game_info_field_layout[3], 0x20, 0, 0, 0);
    f8_006A2F50(&type, text_get(0xFEA), mp_game_info_field_layout[0], mp_game_info_field_layout[5] * 2.0f + mp_game_info_field_layout[1], mp_game_info_field_layout[2], mp_game_info_field_layout[3], 0x20, 0, 0, 0);
    f8_006A2F50(&city, text_get(0x116C), mp_game_info_field_layout[0], mp_game_info_field_layout[5] * 3.0f + mp_game_info_field_layout[1], mp_game_info_field_layout[2], mp_game_info_field_layout[3], 0x20, 0, 0, 0);
    t7_006A2F50(&mode, text_get(0x1607), mp_game_info_field_layout[0], mp_game_info_field_layout[5] * 4.0f + mp_game_info_field_layout[1], mp_game_info_field_layout[2], mp_game_info_field_layout[3], mp_game_info_empty_text);
    f8_006A2F50(&weapons, text_get(0x116D), mp_game_info_field_layout[0], mp_game_info_field_layout[5] * 5.0f + mp_game_info_field_layout[1], mp_game_info_field_layout[2], mp_game_info_field_layout[3], 0x20, 0, 0, 0);
    l1_006A2F50(&rules, text_get(0x169D), mp_game_info_field_layout[0], mp_game_info_field_layout[5] * 10.0f + mp_game_info_field_layout[1], mp_game_info_field_layout[2], mp_game_info_field_layout[3]);
    l1_006A2F50(&players, mp_game_info_empty_text, 0.0f, 0.0f, 0.0f, 0.0f);

    data = text_get(0x1015);
    n5_006A2F50(&roster, mp_game_info_empty_text, 0.69f, 0.86f, 0.335f, 1.0f, data);

    k6_006A2F50(&localPlayers, text_get(0xFE7), mp_game_info_field_layout[12], mp_game_info_field_layout[17] * 0.0f + mp_game_info_field_layout[13], mp_game_info_field_layout[14], mp_game_info_field_layout[15], 1, 1, 2, 1, -1, -1, -1);

    l1_006A2F50(&join, text_get(0xF8C), 0.695f, 0.834f, 1.0f, 1.0f);

    m_006A2F50(&menu);
    menu.itemCount = 24;
    menu.items[0] = &box;
    for (i = 0; i < 4; i++) {
        skillIcons[i].imageId = 0xED26;
        menu.items[1 + i] = &skillIcons[i];
    }
    for (i = 0; i < 8; i++) {
        weaponIcons[i].imageId = mp_game_info_weapon_image_ids[i];
        menu.items[5 + i] = &weaponIcons[i];
    }
    menu.items[13] = &gameName;
    menu.items[14] = &map;
    menu.items[15] = &type;
    menu.items[16] = &city;
    menu.items[17] = &mode;
    menu.items[18] = &weapons;
    menu.items[19] = &rules;
    menu.items[20] = &players;
    menu.items[21] = &roster;
    menu.items[22] = &localPlayers;
    menu.items[23] = &join;
    mp_menu_build_items(screen, &menu);
    *(s32 *)(screen + 0x310) = 1;
    *(s32 *)(screen + 0x2C0) = 0;
    return screen;
}
/* localdecomp:end func_L39_006A2F50 */

LINKER_REMNANT("asm/levels", func_L39_006A3660);

/* localdecomp:start func_L39_006A3668 */
extern u8 mp_game_info_methods[];
extern void mp_menu_destroy(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
/* mp_game_info_destroy: (screen, flags) Restore the Game Info method table and call the base
 * destructor with the supplied flags. */
void mp_game_info_destroy(void *screen, s32 flags)
{
    *(void **)((u8 *)screen + 96) = mp_game_info_methods;
    mp_menu_destroy(screen, flags);
}
/* localdecomp:end func_L39_006A3668 */
