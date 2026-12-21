#include "common.h"

/* localdecomp:start func_L39_006CB4D8 */
typedef struct TeamSkinSkinsRef { s32 skins[8]; } TeamSkinSkinsRef;
typedef struct TeamSkinColorsRef { s32 colors[22]; } TeamSkinColorsRef;
typedef struct TeamSkinItem {
    s32 type;
    u8 pad4[0x34];
    f32 x;
    f32 y;
    f32 width;
    f32 height;
    s32 choiceCount;
    void *choices;
    s32 selection;
    u8 pad54[0x70 - 0x54];
} TeamSkinItem;

typedef struct TeamSkinPage {
    s32 type;
    u8 pad4[0x34];
    f32 x;
    f32 y;
    f32 width;
    f32 height;
    s32 pageId;
    s32 itemCount;
    void *items[2];
    u8 pad58[0x1D0 - 0x58];
} TeamSkinPage;

extern u8 D_L39_0047EFC0[];
extern void *func_L39_00688388(void *);
extern s32 func_00381FF0(s32);
extern s32 func_L39_0066C7D8(s32);
extern void func_L39_0068CD28(u8 *, s32, f32, f32, f32, f32);
extern void func_L39_00689670(u8 *, void *);

/* item_006CB4D8: (item, text, x, y, width, height, count, labels) Prepare the choice list
 * description. */
static __inline__ void item_006CB4D8(TeamSkinItem *item, s32 text, f32 x, f32 y, f32 width, f32 height, s32 count, void *labels)
{
    item->type = 0;
    func_L39_0068CD28((u8 *)item, text, x, y, width, height);
    item->type = 3;
    item->choiceCount = count;
    item->choices = labels;
    item->selection = 0;
}

/* list_006CB4D8: (page) Prepare the page description. */
static __inline__ void list_006CB4D8(TeamSkinPage *page)
{
    page->type = 0;
    func_L39_0068CD28((u8 *)page, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    page->pageId = 0x2E;
    page->itemCount = 0;
    page->x = 0;
    page->y = 0;
    page->width = 1.0f;
    page->height = 1.0f;
}

/* mp_team_skin_init: (storage) Screen 34 (team and skin picker). Build the two selectors from
 * eight colors and 22 skin names. Default to two teams and controller zero. Return the
 * initialized screen. */
void *func_L39_006CB4D8(s32 storage)
{
    u8 *screen = (u8 *)storage;

    func_L39_00688388(screen);
    *(void **)(screen + 0x60) = D_L39_0047EFC0;
    *(u8 **)(screen + 0x2A4) = screen + 0x2C4;
    {
        TeamSkinColorsRef skins = { {
            func_00381FF0(0xF22), func_00381FF0(0xF23), func_00381FF0(0xF24), func_00381FF0(0xF25),
            func_00381FF0(0xF26), func_00381FF0(0xF27), func_00381FF0(0xF28), func_00381FF0(0x1634),
            func_00381FF0(0x1635), func_00381FF0(0x1636), func_00381FF0(0x1637), func_00381FF0(0x1638),
            func_00381FF0(0x1639), func_00381FF0(0x163A), func_00381FF0(0x163B), func_00381FF0(0x163C),
            func_00381FF0(0x163D), func_00381FF0(0x163E), func_00381FF0(0x163F), func_00381FF0(0x1640),
            func_00381FF0(0x1641), func_00381FF0(0x1767) } };
        TeamSkinSkinsRef colors = { {
            func_L39_0066C7D8(0), func_L39_0066C7D8(1), func_L39_0066C7D8(2), func_L39_0066C7D8(3),
            func_L39_0066C7D8(4), func_L39_0066C7D8(5), func_L39_0066C7D8(6), func_L39_0066C7D8(7) } };
        TeamSkinItem teamChoice;
        TeamSkinItem skinChoice;
        TeamSkinPage page;

        item_006CB4D8(&teamChoice, func_00381FF0(0x1631), 0.3945f, 0.63449997f, 0.41500002f, 0.05f, 8, &colors);
        item_006CB4D8(&skinChoice, func_00381FF0(0x1632), 0.3945f, 0.6995f, 0.41500002f, 0.05f, 0x16, &skins);
        list_006CB4D8(&page);
        page.items[0] = &teamChoice;
        page.items[1] = &skinChoice;
        page.itemCount = 2;
        func_L39_00689670(screen, &page);
    }
    *(s32 *)(screen + 0x2B4) = 2;
    *(f32 *)(screen + 0x2BC) = 0.5f;
    *(f32 *)(screen + 0x2C0) = 0.5f;
    *(s32 *)(screen + 0x2B0) = 0;
    return screen;
}
/* localdecomp:end func_L39_006CB4D8 */
