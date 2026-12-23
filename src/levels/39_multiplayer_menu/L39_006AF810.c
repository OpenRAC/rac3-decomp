#include "common.h"

/* localdecomp:start func_L39_006AF810 */
typedef struct SplitSetupItem {
    s32 type;
    char name[0x34];
    f32 x;
    f32 y;
    f32 width;
    f32 height;
} SplitSetupItem;
typedef struct SplitSetupLabel {
    SplitSetupItem base;
    s32 textMode;
    s32 imageIndex;
} SplitSetupLabel;
typedef struct SplitSetupChoice {
    SplitSetupItem base;
    s32 choiceCount;
    s32 *choices;
    s32 selection;
    char _p0[0x1C];
} SplitSetupChoice;
typedef struct SplitSetupPage {
    SplitSetupItem base;
    s32 pageId;
    s32 itemCount;
    void *items[0x60];
} SplitSetupPage;
typedef struct SplitSetupLabelsRef {
    s32 labels[7];
} SplitSetupLabelsRef;
typedef struct SplitSetupLabelsRef6 {
    s32 labels[8];
} SplitSetupLabelsRef6;
typedef struct SplitSetupWidget {
    u8 pad[0x60];
    void *methods;
    u8 pad64[0x2A4 - 0x64];
    void *list;
    u8 items[4];
} SplitSetupWidget;
typedef struct SplitSetupWidget8 {
    u8 pad[0x60];
    void **methods;
} SplitSetupWidget8; /* the type-1 widget built by func_L39_00689670 (vtable D_L39_0047B6C0); slot 0x1C is func_L39_0067EF00, which returns s32 */

__asm__(".extern D_001DD58C_sda, 4");
__asm__(".extern D_001DD5EC_sda, 4");
__asm__(".extern D_001DD59C_sda, 4");
__asm__(".extern D_001DD5A0_sda, 4");
extern u8 D_L39_0047DFA0[];
extern char D_L39_00248D38[];
extern f32 D_001DD58C_sda;
extern f32 D_001DD5EC_sda;
extern f32 D_001DD59C_sda;
extern f32 D_001DD5A0_sda;
void *func_L39_00688388(void *);
extern s32 func_00381FF0(s32);
void func_L39_00689670(void *, void *);
void func_L39_0068CD28(u8 *arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5);

/* item_006AF810: (item, text, x, y, width, height) Prepare the base item description and return
 * its address. */
static __inline__ void *item_006AF810(void *item, s32 text, f32 x, f32 y, f32 width, f32 height) {
    ((SplitSetupItem *)item)->type = 0;
    func_L39_0068CD28((u8 *)item, text, x, y, width, height);
    return item;
}

/* list_006AF810: (page) Prepare the page description. */
static __inline__ void list_006AF810(SplitSetupPage *page) {
    page->base.type = 0;
    func_L39_0068CD28((u8 *)page, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    page->pageId = 0x2E;
    page->itemCount = 0;
    page->base.x = 0.0f;
    page->base.y = 0.0f;
    page->base.width = 1.0f;
    page->base.height = 1.0f;
}

/* mp_split_setup_init: (screen) Screen 22 (split screen staging). Build the team and skin
 * selectors for four local slots. Hide the unused controls initially. Return the initialized
 * screen. */
void *func_L39_006AF810(void *const screen) {
    func_L39_00688388(screen);
    *(void **)((u8 *)screen + 0x60) = D_L39_0047DFA0;
    {
    SplitSetupLabelsRef teamNames = { { func_00381FF0(0xF22), func_00381FF0(0xF23), func_00381FF0(0xF24), func_00381FF0(0xF25),
                          func_00381FF0(0xF26), func_00381FF0(0xF27), func_00381FF0(0xF28) } };
    SplitSetupLabelsRef6 skinNames = { { func_00381FF0(0xF1A), func_00381FF0(0xF1B), func_00381FF0(0xF1C), func_00381FF0(0xF1D),
                          func_00381FF0(0xF1E), func_00381FF0(0xF1F), func_00381FF0(0xF20), func_00381FF0(0xF21) } };
    SplitSetupLabel title, heading, start;
    SplitSetupChoice teamOne, teamTwo, teamThree, teamFour, skinOne, skinTwo, skinThree, skinFour;
    SplitSetupLabel labelOne, labelTwo, labelThree, labelFour;
    SplitSetupPage menu;
    SplitSetupLabel *titlePtr, *headingPtr, *startPtr;
    SplitSetupChoice *teamOnePtr, *teamTwoPtr, *teamThreePtr, *teamFourPtr, *skinOnePtr, *skinTwoPtr, *skinThreePtr, *skinFourPtr;
    SplitSetupLabel *labelOnePtr, *labelTwoPtr, *labelThreePtr, *labelFourPtr;
    SplitSetupPage *page;
    SplitSetupWidget8 *widget;
    f32 column_x, column_spacing;
    s32 label_text;
    f32 y0, y1, y2;

    y0 = 0.6f;
    column_x = 0.1f;
    y1 = 0.65f;
    y2 = 0.7f;
    titlePtr = &title;
    ((SplitSetupWidget *)screen)->list = ((SplitSetupWidget *)screen)->items;
    item_006AF810(titlePtr, (s32)D_L39_00248D38, D_001DD58C_sda, 0.25f, 1.0f, 1.0f);
    title.base.type = 1;
    column_spacing = D_001DD5EC_sda;
    label_text = func_00381FF0(0x1330);
    headingPtr = &heading;
    item_006AF810(headingPtr, label_text, 0.5f, 0.5f, 3.0f, 3.0f);
    heading.base.type = 1;
    label_text = func_00381FF0(0xFF9);
    startPtr = &start;
    item_006AF810(startPtr, label_text, D_001DD59C_sda, D_001DD5A0_sda, 1.0f, 1.0f);
    start.base.type = 1;

    label_text = func_00381FF0(0xF12);
    teamOnePtr = &teamOne;
    item_006AF810(teamOnePtr, label_text, column_x, y0, 0.5f, 0.05f);
    column_x += column_spacing;
    teamOne.base.type = 3;
    teamOnePtr->choiceCount = 8;
    teamOnePtr->choices = skinNames.labels;
    teamOne.selection = 0;
    label_text = func_00381FF0(0xF12);
    teamTwoPtr = &teamTwo;
    item_006AF810(teamTwoPtr, label_text, column_x, y0, 0.5f, 0.05f);
    column_x += column_spacing;
    teamTwo.base.type = 3;
    teamTwoPtr->choiceCount = 8;
    teamTwoPtr->choices = skinNames.labels;
    teamTwo.selection = 0;
    label_text = func_00381FF0(0xF12);
    teamThreePtr = &teamThree;
    item_006AF810(teamThreePtr, label_text, column_x, y0, 0.5f, 0.05f);
    column_x += column_spacing;
    teamThree.base.type = 3;
    teamThreePtr->choiceCount = 8;
    teamThreePtr->choices = skinNames.labels;
    teamThree.selection = 0;
    label_text = func_00381FF0(0xF12);
    teamFourPtr = &teamFour;
    item_006AF810(teamFourPtr, label_text, column_x, y0, 0.5f, 0.05f);
    column_x = 0.1f;
    teamFour.base.type = 3;
    teamFourPtr->choiceCount = 8;
    teamFourPtr->choices = skinNames.labels;
    teamFour.selection = 0;

    label_text = func_00381FF0(0xF13);
    skinOnePtr = &skinOne;
    item_006AF810(skinOnePtr, label_text, column_x, y1, 0.5f, 0.05f);
    column_x += column_spacing;
    skinOne.base.type = 3;
    skinOnePtr->choiceCount = 7;
    skinOne.choices = teamNames.labels;
    skinOne.selection = 0;
    label_text = func_00381FF0(0xF13);
    skinTwoPtr = &skinTwo;
    item_006AF810(skinTwoPtr, label_text, column_x, y1, 0.5f, 0.05f);
    column_x += column_spacing;
    skinTwo.base.type = 3;
    skinTwoPtr->choiceCount = 7;
    skinTwo.choices = teamNames.labels;
    skinTwo.selection = 0;
    label_text = func_00381FF0(0xF13);
    skinThreePtr = &skinThree;
    item_006AF810(skinThreePtr, label_text, column_x, y1, 0.5f, 0.05f);
    column_x += column_spacing;
    skinThree.base.type = 3;
    skinThreePtr->choiceCount = 7;
    skinThree.choices = teamNames.labels;
    skinThree.selection = 0;
    label_text = func_00381FF0(0xF13);
    skinFourPtr = &skinFour;
    item_006AF810(skinFourPtr, label_text, column_x, y1, 0.5f, 0.05f);
    column_x = 0.1f;
    skinFour.base.type = 3;
    skinFourPtr->choiceCount = 7;
    skinFour.choices = teamNames.labels;
    skinFour.selection = 0;

    label_text = func_00381FF0(0x1102);
    labelOnePtr = &labelOne;
    item_006AF810(labelOnePtr, label_text, column_x, y2, 1.0f, 1.0f);
    column_x += column_spacing;
    labelOne.base.type = 1;
    label_text = func_00381FF0(0x1102);
    labelTwoPtr = &labelTwo;
    item_006AF810(labelTwoPtr, label_text, column_x, y2, 1.0f, 1.0f);
    column_x += column_spacing;
    labelTwo.base.type = 1;
    label_text = func_00381FF0(0x1102);
    labelThreePtr = &labelThree;
    item_006AF810(labelThreePtr, label_text, column_x, y2, 1.0f, 1.0f);
    column_x += column_spacing;
    labelThree.base.type = 1;
    label_text = func_00381FF0(0x1102);
    labelFourPtr = &labelFour;
    item_006AF810(labelFourPtr, label_text, column_x, y2, 1.0f, 1.0f);
    labelFour.base.type = 1;

    page = &menu;
    list_006AF810(&menu);
    menu.itemCount = 0xF;
    menu.items[0] = titlePtr;
    menu.items[1] = headingPtr;
    menu.items[2] = startPtr;
    menu.items[3] = teamOnePtr;
    menu.items[4] = teamTwoPtr;
    menu.items[5] = teamThreePtr;
    menu.items[6] = teamFourPtr;
    menu.items[7] = skinOnePtr;
    menu.items[8] = skinTwoPtr;
    menu.items[9] = skinThreePtr;
    menu.items[10] = skinFourPtr;
    menu.items[11] = labelOnePtr;
    menu.items[12] = labelTwoPtr;
    menu.items[13] = labelThreePtr;
    menu.items[14] = labelFourPtr;
    func_L39_00689670(screen, page);
    widget = *(SplitSetupWidget8 **)((u8 *)screen + 0x114);
    ((s32 (*)(void *, s32, s32))widget->methods[0x1C / 4])(widget, 0, 0);
    }
    return screen;
}
/* localdecomp:end func_L39_006AF810 */

LINKER_REMNANT("asm/levels", func_L39_006AFF40);
