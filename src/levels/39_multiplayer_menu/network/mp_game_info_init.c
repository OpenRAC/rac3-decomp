#include "common.h"

/* declared by functions of L39_006A29D0.c, which this file was cut from */
extern void *func_00381FF0(s32);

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

extern u8 D_L39_0047D858[];
extern char D_L39_00248698[];
extern const f32 D_L39_004B0430[];
extern s32 D_L39_002487C0[8] __attribute__((section(".sdata")));

/* item_006A2F50: (item, text, x, y, width, height) Prepare the base item description. */
static __inline__ void item_006A2F50(void *item, s32 text, f32 x, f32 y, f32 width, f32 height) {
    extern void func_L39_0068CD28(u8 *, s32, f32, f32, f32, f32);
    ((GameInfoItem *)item)->type = 0;
    func_L39_0068CD28(item, text, x, y, width, height);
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

extern void func_00120D28(void *, void *, s32);
/* t7_006A2F50: (item, text, x, y, width, height, label) Prepare the text display description. */
static __inline__ void t7_006A2F50(GameInfoLabel3 *item, s32 text, f32 x, f32 y, f32 width, f32 height, char *label) {
    item_006A2F50(item, text, x, y, width, height);
    item->base.type = 7;
    if (label != 0) {
        func_00120D28(item->text, label, 0x4F);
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
void *func_L39_006A2F50(u8 *screen) {
    extern void *func_L39_00688388(void *);
    extern void func_L39_00689670(void *, void *);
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

    func_L39_00688388(screen);
    *(u8 **)(screen + 0x2A4) = screen + 0x340;
    *(void **)(screen + 0x60) = D_L39_0047D858;

    p4_006A2F50(&box, D_L39_00248698, 0.50025f, 0.2175f, 0.815f, 0.15f, -1);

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

    f8_006A2F50(&gameName, func_00381FF0(0xFE6), D_L39_004B0430[0], D_L39_004B0430[5] * 0.0f + D_L39_004B0430[1], D_L39_004B0430[2], D_L39_004B0430[3], 0x20, 0, 0, 0);
    f8_006A2F50(&map, func_00381FF0(0xFE9), D_L39_004B0430[0], D_L39_004B0430[5] + D_L39_004B0430[1], D_L39_004B0430[2], D_L39_004B0430[3], 0x20, 0, 0, 0);
    f8_006A2F50(&type, func_00381FF0(0xFEA), D_L39_004B0430[0], D_L39_004B0430[5] * 2.0f + D_L39_004B0430[1], D_L39_004B0430[2], D_L39_004B0430[3], 0x20, 0, 0, 0);
    f8_006A2F50(&city, func_00381FF0(0x116C), D_L39_004B0430[0], D_L39_004B0430[5] * 3.0f + D_L39_004B0430[1], D_L39_004B0430[2], D_L39_004B0430[3], 0x20, 0, 0, 0);
    t7_006A2F50(&mode, func_00381FF0(0x1607), D_L39_004B0430[0], D_L39_004B0430[5] * 4.0f + D_L39_004B0430[1], D_L39_004B0430[2], D_L39_004B0430[3], D_L39_00248698);
    f8_006A2F50(&weapons, func_00381FF0(0x116D), D_L39_004B0430[0], D_L39_004B0430[5] * 5.0f + D_L39_004B0430[1], D_L39_004B0430[2], D_L39_004B0430[3], 0x20, 0, 0, 0);
    l1_006A2F50(&rules, func_00381FF0(0x169D), D_L39_004B0430[0], D_L39_004B0430[5] * 10.0f + D_L39_004B0430[1], D_L39_004B0430[2], D_L39_004B0430[3]);
    l1_006A2F50(&players, D_L39_00248698, 0.0f, 0.0f, 0.0f, 0.0f);

    data = func_00381FF0(0x1015);
    n5_006A2F50(&roster, D_L39_00248698, 0.69f, 0.86f, 0.335f, 1.0f, data);

    k6_006A2F50(&localPlayers, func_00381FF0(0xFE7), D_L39_004B0430[12], D_L39_004B0430[17] * 0.0f + D_L39_004B0430[13], D_L39_004B0430[14], D_L39_004B0430[15], 1, 1, 2, 1, -1, -1, -1);

    l1_006A2F50(&join, func_00381FF0(0xF8C), 0.695f, 0.834f, 1.0f, 1.0f);

    m_006A2F50(&menu);
    menu.itemCount = 24;
    menu.items[0] = &box;
    for (i = 0; i < 4; i++) {
        skillIcons[i].imageId = 0xED26;
        menu.items[1 + i] = &skillIcons[i];
    }
    for (i = 0; i < 8; i++) {
        weaponIcons[i].imageId = D_L39_002487C0[i];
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
    func_L39_00689670(screen, &menu);
    *(s32 *)(screen + 0x310) = 1;
    *(s32 *)(screen + 0x2C0) = 0;
    return screen;
}
/* localdecomp:end func_L39_006A2F50 */

LINKER_REMNANT("asm/levels", func_L39_006A3660);

/* localdecomp:start func_L39_006A3668 */
extern u8 D_L39_0047D858[];
extern void func_L39_00688400(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
/* mp_game_info_destroy: (screen, flags) Restore the Game Info method table and call the base
 * destructor with the supplied flags. */
void func_L39_006A3668(void *screen, s32 flags)
{
    *(void **)((u8 *)screen + 96) = D_L39_0047D858;
    func_L39_00688400(screen, flags);
}
/* localdecomp:end func_L39_006A3668 */
