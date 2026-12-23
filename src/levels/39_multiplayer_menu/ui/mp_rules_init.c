#include "common.h"

/* localdecomp:start func_L39_0069C138 */
typedef struct {
    char *normal;
    char *alternate;
} RulesNormalData;

typedef struct {
    s32 type;
    u8 text[0x34];
    f32 x;
    f32 y;
    f32 width;
    f32 height;
    s32 choiceCount;
    void *choices;
} RulesItem;

typedef struct {
    RulesItem base;
    s32 maximum;
    s32 step;
    s32 zeroLabel;
    s32 singularLabel;
    s32 pluralLabel;
    u8 pad64[0xC];
} RulesNumber;

typedef struct {
    RulesItem base;
    s32 selection;
    u8 pad54[0x1C];
} RulesChoice;

typedef struct {
    s32 type;
    u8 text[0x34];
    f32 x;
    f32 y;
    f32 width;
    f32 height;
    s32 pageId;
    s32 itemCount;
    void *items[0x60];
} RulesPage;

extern u8 D_L39_0047D110[];
extern void *func_L39_00688388(void *);
extern char *func_00381FF0(s32);
extern void func_L39_0068CD28(u8 *arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5);
extern void func_L39_00689670(void *, void *);

/* item_0069C138: (item, text, x, y, width, height) Prepare the check box description. */
static __inline__ void item_0069C138(RulesItem *item, char *text, f32 x, f32 y, f32 width, f32 height)
{
    item->type = 0;
    func_L39_0068CD28((u8 *)item, (s32)text, x, y, width, height);
    item->type = 2;
}

/* big_0069C138: (item, text, x, y, width, height, maximum, step, zeroLabel) Prepare the number
 * selector description. */
static __inline__ void big_0069C138(RulesNumber *item, char *text, f32 x, f32 y, f32 width, f32 height, s32 maximum, s32 step, s32 zeroLabel)
{
    item_0069C138(&item->base, text, x, y, width, height);
    item->base.type = 6;
    item->base.choiceCount = 0;
    item->base.choices = 0;
    item->maximum = maximum;
    item->step = step;
    item->zeroLabel = zeroLabel;
    item->pluralLabel = -1;
    item->singularLabel = -1;
}

/* opt_0069C138: (item, text, x, y, width, height, pairs) Prepare the choice list description. */
static __inline__ void opt_0069C138(RulesChoice *item, char *text, f32 x, f32 y, f32 width, f32 height, RulesNormalData *pairs)
{
    item_0069C138(&item->base, text, x, y, width, height);
    item->base.type = 3;
    item->base.choiceCount = 2;
    item->base.choices = pairs;
    item->selection = 0;
}

/* menu_0069C138: (page) Prepare the page description. */
static __inline__ void menu_0069C138(RulesPage *page)
{
    page->type = 0;
    func_L39_0068CD28((u8 *)page, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    page->pageId = 0x2E;
    page->itemCount = 0;
    page->x = 0.0f;
    page->y = 0.0f;
    page->width = 1.0f;
    page->height = 1.0f;
}

/* mp_rules_init: (screen) Screen 13 (extra game options). Build the common toggles and the
 * Siege, CTF and Deathmatch choices. Return the initialized screen. */
void *func_L39_0069C138(void *screen)
{
    func_L39_00688388(screen);
    *(u8 **)((u8 *)screen + 0x2A4) = (u8 *)screen + 0x2E0;
    *(u8 **)((u8 *)screen + 0x60) = D_L39_0047D110;
    {
        RulesNormalData ctfChoices = { func_00381FF0(0x1658), func_00381FF0(0x1659) };
        RulesNormalData siegeChoices = { func_00381FF0(0x1658), func_00381FF0(0x18B6) };
        RulesItem vehicles;
        RulesItem nodes;
        RulesItem toggle;
        RulesItem nodeRule;
        RulesItem optionFour;
        RulesItem optionFive;
        RulesItem names;
        RulesNumber killLimit;
        RulesItem teams;
        RulesChoice ctfStyle;
        RulesNumber captureLimit;
        RulesChoice siegeStyle;
        RulesPage menu;

        item_0069C138(&vehicles, func_00381FF0(0xF41), 0.3845f, 0.39388889f, 0.435f, 0.05f);
        item_0069C138(&nodes, func_00381FF0(0x1628), 0.3845f, 0.44666669f, 0.435f, 0.05f);
        item_0069C138(&toggle, func_00381FF0(0x1642), 0.3845f, 0.49944445f, 0.435f, 0.05f);
        item_0069C138(&nodeRule, func_00381FF0(0x17F0), 0.3845f, 0.55222225f, 0.435f, 0.05f);
        item_0069C138(&optionFour, func_00381FF0(0x17F1), 0.3845f, 0.605f, 0.435f, 0.05f);
        item_0069C138(&optionFive, func_00381FF0(0x17F2), 0.3845f, 0.65777779f, 0.435f, 0.05f);
        item_0069C138(&names, func_00381FF0(0x17F3), 0.3845f, 0.71055555f, 0.435f, 0.05f);
        big_0069C138(&killLimit, func_00381FF0(0xF52), 0.3845f, 0.76333332f, 0.435f, 0.05f, 0x23, 5, 0x1328);
        item_0069C138(&teams, func_00381FF0(0x162B), 0.3845f, 0.81611115f, 0.435f, 0.05f);
        opt_0069C138(&ctfStyle, func_00381FF0(0x1629), 0.3845f, 0.76333332f, 0.435f, 0.05f, &ctfChoices);
        big_0069C138(&captureLimit, func_00381FF0(0x1656), 0.3845f, 0.81611115f, 0.435f, 0.05f, 0xF, 1, 0x1657);
        opt_0069C138(&siegeStyle, func_00381FF0(0x18B5), 0.3845f, 0.76333332f, 0.435f, 0.05f, &siegeChoices);
        menu_0069C138(&menu);
        menu.itemCount = 12;
        menu.items[0] = &vehicles;
        menu.items[1] = &nodes;
        menu.items[2] = &toggle;
        menu.items[3] = &nodeRule;
        menu.items[4] = &optionFour;
        menu.items[5] = &optionFive;
        menu.items[6] = &names;
        menu.items[7] = &killLimit;
        menu.items[8] = &teams;
        menu.items[9] = &ctfStyle;
        menu.items[10] = &captureLimit;
        menu.items[11] = &siegeStyle;
        func_L39_00689670(screen, &menu);
    }
    return screen;
}
/* localdecomp:end func_L39_0069C138 */

LINKER_REMNANT("asm/levels", func_L39_0069C708);
