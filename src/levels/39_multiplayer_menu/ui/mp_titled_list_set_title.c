#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_006CAA70 */
typedef struct TitledListWidget TitledListWidget;
typedef struct {
    char _p0[0x24];
    void (*setText)(TitledListWidget *arg0);
} TitledListWidgetMethods;
struct TitledListWidget {
    char _p0[0x60];
    TitledListWidgetMethods *methods;
};
typedef struct {
    char _p0[0x110];
    TitledListWidget *title;
} TitledListTitleData;

/* from rac4-decomp's func_L00_0071AB38 */
/* mp_titled_list_set_title: (screen) Invoke the title widget's text setter. The caller supplies
 * the text in an extra argument. */
void mp_titled_list_set_title(TitledListTitleData *screen) {
    TitledListWidget *title = screen->title;
    title->methods->setText(title);
}
/* localdecomp:end func_L39_006CAA70 */

/* localdecomp:start func_L39_006CAA98 */
typedef struct {
    char _p0[0x2a8];
    u32 labels[256];
    s32 count;
    s32 top;
    s32 selection;
} TitledListScreen;

/* from rac4-decomp's func_L00_00749408 */
/* mp_titled_list_set_items: (screen, labels, count) Retain up to 256 label pointers and reset
 * the selection and scroll position. */
void mp_titled_list_set_items(TitledListScreen *screen, const u32 *labels, s32 count)
{
    s32 index;
    if (count > 256)
        count = 256;
    screen->selection = 0;
    screen->count = count;
    screen->top = 0;
    for (index = 0; index < screen->count; index++) {
        screen->labels[index] = *labels++;
    }
}
/* localdecomp:end func_L39_006CAA98 */

/* localdecomp:start func_L39_006CAAE8 */
typedef struct TitledListWidget6 TitledListWidget6;
typedef struct {
    char _p0[0x20];
    void (*changeState)(TitledListWidget6 *, s32, s32);
    void (*setText)(TitledListWidget6 *, u32);
} TitledListWidgetMethods5;
struct TitledListWidget6 {
    char _p0[0x60];
    TitledListWidgetMethods5 *methods;
};
typedef struct {
    char _p0[0x110];
    TitledListWidget6 *items[7];
    char _p1[0x2a8 - 0x12c];
    u32 labels[256];
    s32 count;
    s32 top;
    s32 selection;
} TitledListScreen7;
extern void mp_menu_select_item(void *, s32, s32);

/* mp_titled_list_select: (screen, selection) Clamp selection, fill the six visible rows and
 * place focus relative to the first visible row. */
void mp_titled_list_select(TitledListScreen7 *screen, s32 selection)
{
    s32 i;
    s32 top;

    screen->selection = selection;
    if (screen->count - 1 < selection) {
        screen->selection = screen->count - 1;
    } else if (selection < 0) {
        screen->selection = 0;
    }
    screen->top = screen->selection;
    if (screen->selection + 5 >= screen->count) {
        top = screen->count - 6;
        screen->top = top;
        if (screen->count - 1 < top) {
            screen->top = screen->count - 1;
        } else if (top < 0) {
            screen->top = 0;
        }
    }
    for (i = 0; i < 6; i++) {
        if (i + screen->top < screen->count) {
            screen->items[i + 1]->methods->setText(screen->items[i + 1], screen->labels[i + screen->top]);
            screen->items[i + 1]->methods->changeState(screen->items[i + 1], 3, 0);
        } else {
            screen->items[i + 1]->methods->changeState(screen->items[i + 1], 0, 0);
        }
    }
    ((s32 (*)(void *, s32, s32))mp_menu_select_item)(screen, screen->selection - screen->top + 1, 0);
}
/* localdecomp:end func_L39_006CAAE8 */

/* localdecomp:start func_L39_006CAC48 */
typedef struct TitledListWidget9 TitledListWidget9;
typedef struct {
    char _p0[0x20];
    void (*changeState)(TitledListWidget9 *, s32, s32);
    void (*setText)(TitledListWidget9 *, u32);
} TitledListWidgetMethods8;
struct TitledListWidget9 {
    char _p0[0x60];
    TitledListWidgetMethods8 *methods;
};
typedef struct {
    char _p0[0x110];
    TitledListWidget9 *items[7];
    char _p1[0x2a8 - 0x12c];
    u32 labels[256];
    s32 count;
    s32 top;
    s32 selection;
} TitledListScreen10;
extern void mp_menu_select_item(void *, s32, s32);

/* mp_titled_list_down: (screen) Advance one choice and scroll when it would fall below the
 * sixth row. */
void mp_titled_list_down(TitledListScreen10 *screen)
{
    s32 i;
    s32 last;
    s32 nextRow;

    nextRow = screen->selection + 1;
    last = screen->count - 1;
    screen->selection = nextRow;
    if (last < nextRow) {
        screen->selection = last;
    } else if (nextRow < 0) {
        screen->selection = 0;
    }
    if (screen->selection >= screen->top + 6) {
        screen->top = screen->selection - 5;
        for (i = 0; i < 6; i++) {
            if (i + screen->top < screen->count) {
                screen->items[i + 1]->methods->setText(screen->items[i + 1], screen->labels[i + screen->top]);
                screen->items[i + 1]->methods->changeState(screen->items[i + 1], 3, 0);
            } else {
                screen->items[i + 1]->methods->changeState(screen->items[i + 1], 0, 0);
            }
        }
    }
    mp_menu_select_item(screen, screen->selection - screen->top + 1, 0);
}
/* localdecomp:end func_L39_006CAC48 */

/* localdecomp:start func_L39_006CAD88 */
typedef struct TitledListWidget12 TitledListWidget12;
typedef struct {
    char _p0[0x20];
    void (*changeState)(TitledListWidget12 *, s32, s32);
    void (*setText)(TitledListWidget12 *, u32);
} TitledListWidgetMethods11;
struct TitledListWidget12 {
    char _p0[0x60];
    TitledListWidgetMethods11 *methods;
};
typedef struct {
    char _p0[0x110];
    TitledListWidget12 *items[7];
    char _p1[0x2a8 - 0x12c];
    u32 labels[256];
    s32 count;
    s32 top;
    s32 selection;
} TitledListScreen13;
extern void mp_menu_select_item(void *, s32, s32);

/* mp_titled_list_up: (screen) Move back one choice and refill the window when it crosses the
 * top row. */
void mp_titled_list_up(TitledListScreen13 *screen)
{
    s32 i;
    s32 last;
    s32 previousRow;

    previousRow = screen->selection - 1;
    last = screen->count - 1;
    screen->selection = previousRow;
    if (last < previousRow) {
        screen->selection = last;
    } else if (previousRow < 0) {
        screen->selection = 0;
    }
    if (screen->selection < screen->top) {
        screen->top = screen->selection;
        for (i = 0; i < 6; i++) {
            if (i + screen->top < screen->count) {
                screen->items[i + 1]->methods->setText(screen->items[i + 1], screen->labels[i + screen->top]);
                screen->items[i + 1]->methods->changeState(screen->items[i + 1], 3, 0);
            } else {
                screen->items[i + 1]->methods->changeState(screen->items[i + 1], 0, 0);
            }
        }
    }
    mp_menu_select_item(screen, screen->selection - screen->top + 1, 0);
}
/* localdecomp:end func_L39_006CAD88 */

LINKER_REMNANT("asm/levels", func_L39_006CAEC0);

/* localdecomp:start func_L39_006CAEC8 */
typedef struct {
    s32 type;
    u8 pad4[0x44];
    u8 textMode;
    u8 pad49[3];
    s32 imageIndex;
} TipsLabel;
typedef struct {
    s32 type;
    u8 pad4[0x44];
    s32 listMode;
    s32 firstRow;
    u8 *rowText;
    s32 visibleRows;
    s32 rowCount;
    s32 scroll;
    s32 selection;
    s32 rowOffset;
    u8 pad68[8];
} TipsChoice;
typedef struct {
    s32 type;
    u8 pad4[0x34];
    s32 x;
    s32 y;
    f32 width;
    f32 height;
    s32 pageId;
    s32 itemCount;
    void *items[0x60];
} TipsPage;
extern void *mp_menu_init(void *);
extern void mp_menu_item_init(void *, u8 *, f32, f32, f32, f32);
extern s32 text_get(s32);
extern s32 rand_int_mp(s32, s32);
extern void mp_menu_build_items(u8 *, TipsPage *);
extern u8 mp_tips_methods[];
extern u8 mp_tips_panel_text[];
extern u8 mp_tips_list_text[];
__asm__(".extern D_001DE2B4_sda, 4");
extern f32 D_001DE2B4_sda;
__asm__(".extern D_001DE2B8_sda, 4");
extern f32 D_001DE2B8_sda;
__asm__(".extern D_001DE2BC_sda, 4");
extern f32 D_001DE2BC_sda;
__asm__(".extern D_001DE2C0_sda, 4");
extern f32 D_001DE2C0_sda;
__asm__(".extern D_001DE2C4_sda, 4");
extern f32 D_001DE2C4_sda;
__asm__(".extern D_001DE2C8_sda, 4");
extern f32 D_001DE2C8_sda;
__asm__(".extern D_001DE2CC_sda, 4");
extern f32 D_001DE2CC_sda;
__asm__(".extern D_001DE2D0_sda, 4");
extern f32 D_001DE2D0_sda;
__asm__(".extern D_001DE2D4_sda, 4");
extern f32 D_001DE2D4_sda;

/* base_006CAEC8: (item, text, x, y, width, height) Prepare the item description. */
static __inline__ void base_006CAEC8(void *item, u8 *text, f32 x, f32 y, f32 width, f32 height) {
    *(s32 *)item = 0;
    mp_menu_item_init(item, text, x, y, width, height);
}

/* box_006CAEC8: (item, text, x, y, width, height, selection) Prepare the image panel
 * description. */
static __inline__ void box_006CAEC8(TipsLabel *item, u8 *text, f32 x, f32 y, f32 width, f32 height, s32 selection) {
    base_006CAEC8(item, text, x, y, width, height);
    item->type = 4;
    item->imageIndex = selection;
    item->textMode = 0;
}

/* list_006CAEC8: (item, text, x, y, width, height, content, rows, selection) Prepare the
 * scrolling list description. */
static __inline__ void list_006CAEC8(TipsChoice *item, u8 *text, f32 x, f32 y, f32 width, f32 height, u8 *content, s32 rows, s32 selection) {
    base_006CAEC8(item, text, x, y, width, height);
    item->type = 5;
    item->listMode = 0;
    item->firstRow = 0;
    item->rowText = content;
    item->visibleRows = rows;
    item->rowCount = 0;
    item->scroll = 0;
    item->selection = selection;
    item->rowOffset = 0;
}

/* page_006CAEC8: (page) Prepare the page description. */
static __inline__ void page_006CAEC8(TipsPage *page) {
    base_006CAEC8(page, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    page->pageId = 0x2E;
    page->itemCount = 0;
    page->x = 0;
    page->y = 0;
    page->width = 1.0f;
    page->height = 1.0f;
}

/* from `mp_stats_init` (L39_006C46F0.c) */
/* mp_tips_init: (storage) Screen 38 (Tips). Build the tips panel and scrolling text area.
 * Return the initialized screen. */
u8 *mp_tips_init(s32 storage) {
    u8 *screen = (u8 *)storage;
    TipsLabel box;
    TipsChoice list;
    TipsPage page;
    s32 selection;


    mp_menu_init(screen);
    *(u8 **)(screen + 0x2A4) = screen + 0x2B8;
    *(u8 **)(screen + 0x60) = mp_tips_methods;
    selection = rand_int_mp(0x1B, 0x20);
    box_006CAEC8(&box, mp_tips_panel_text, D_001DE2B4_sda, D_001DE2B8_sda, D_001DE2BC_sda - D_001DE2D4_sda, D_001DE2C0_sda - D_001DE2D4_sda, selection);
    list_006CAEC8(&list, mp_tips_list_text, D_001DE2C4_sda, D_001DE2C8_sda, D_001DE2CC_sda - (D_001DE2D4_sda + D_001DE2D4_sda),
                  D_001DE2D0_sda - D_001DE2D4_sda * 4.0f, (u8 *)text_get(0x1664), 8, -1);
    page_006CAEC8(&page);
    page.items[0] = &box;
    page.items[1] = &list;
    page.itemCount = 2;
    mp_menu_build_items(screen, &page);
    return screen;
}
/* localdecomp:end func_L39_006CAEC8 */

LINKER_REMNANT("asm/levels", func_L39_006CB078);

/* localdecomp:start func_L39_006CB080 */
extern u8 mp_tips_methods[];
extern void mp_menu_destroy(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
/* mp_tips_destroy: (screen, flags) Restore the Tips method table and call the base destructor
 * with the supplied flags. */
void mp_tips_destroy(void *screen, s32 flags)
{
    *(void **)((u8 *)screen + 96) = mp_tips_methods;
    mp_menu_destroy(screen, flags);
}
/* localdecomp:end func_L39_006CB080 */

/* localdecomp:start func_L39_006CB0A8 */
typedef struct TipsWidget TipsWidget;

typedef struct {
    char _p0[0x1C];
    void (*setState)(TipsWidget *, s32, s32);
    void (*changeState)(TipsWidget *, s32, s32);
    char _p1[0x40 - 0x24];
    void (*setFont)(TipsWidget *, s32);
    char _p2[0x6C - 0x44];
    s32 (*setChoices)(TipsWidget *, s32, char **);
    char _p3[0x84 - 0x70];
    void (*setListMode)(TipsWidget *, s32);
} TipsWidgetMethods;
struct TipsWidget {
    char _p0[0x60];
    TipsWidgetMethods *methods;
};
typedef struct {
    char _p0[0x114];
    TipsWidget *list;
    char _p1[0x2A8 - 0x118];
    u8 requestNews;
    char _p2[0x2B4 - 0x2A9];
    f32 scrollOffset;
} TipsListData;
extern f32 D_001DE2B4_sda;
extern f32 D_001DE2B8_sda;
extern f32 D_001DE2BC_sda;
extern f32 D_001DE2C0_sda;
extern f32 D_001DE2C4_sda;
extern f32 D_001DE2C8_sda;
extern f32 D_001DE2CC_sda;
extern f32 D_001DE2D0_sda;
extern f32 D_001DE2D4_sda;
extern u8 mp_tips_initial_choice_text[];
extern s32 mp_menu_slot_push(s32);
extern void mp_menu_frame_reset(s32);
extern s32 text_get(s32);
extern void mp_menu_set_title(void *, s32);
extern void mp_menu_set_footer_right(void *, s32);
extern void mp_menu_scroll_arrow_set(void *, s32, u32, f32, f32, f32, f32);
extern void mp_menu_row_text_set(void *, s32, u32, f32, f32, f32, f32);
extern void mp_menu_enter(void *);

/* mp_tips_open: (screen) Screen 38 (Tips). Set up the text list and request a fresh set of tips
 * at the top scroll position. */
void mp_tips_open(TipsListData *screen)
{
    char *names[64];
    u8 refresh = 1;

    mp_menu_slot_push(0x220000);
    mp_menu_frame_reset(0);
    mp_menu_set_title(screen, text_get(0x1655));
    mp_menu_set_footer_right(screen, text_get(0xCD5));
    mp_menu_scroll_arrow_set(screen, 0, 0x332299DE, D_001DE2B4_sda, D_001DE2B8_sda, D_001DE2BC_sda, D_001DE2C0_sda);
    mp_menu_scroll_arrow_set(screen, 1, 0x332299DE, D_001DE2C4_sda, D_001DE2C8_sda, D_001DE2CC_sda, D_001DE2D0_sda);
    mp_menu_row_text_set(screen, 0, 0x331465B7, D_001DE2C4_sda,
                      D_001DE2C8_sda - D_001DE2D0_sda * 0.5f + D_001DE2D4_sda,
                      D_001DE2D0_sda - D_001DE2D4_sda * 2.0f,
                      D_001DE2CC_sda - D_001DE2D4_sda * 2.0f);
    mp_menu_enter(screen);
    names[0] = (char *)mp_tips_initial_choice_text;
    screen->list->methods->setChoices(screen->list, 1, names);
    screen->list->methods->changeState(screen->list, 2, 0);
    screen->list->methods->setState(screen->list, 1, 0);
    screen->list->methods->setListMode(screen->list, 1);
    screen->list->methods->setFont(screen->list, 1);
    screen->requestNews = refresh;
    screen->scrollOffset = 0.0f;
}
/* localdecomp:end func_L39_006CB0A8 */

/* localdecomp:start func_L39_006CB230 */
extern void mp_menu_close(void *);
extern void mp_tips_close(void *);

extern void mp_menu_slot_pop();
/* mp_tips_close: (screen) Pop the GUI slot and close the Tips widgets. */
void mp_tips_close(void *screen) {
    mp_menu_slot_pop(screen);
    mp_menu_close(screen);
}
/* localdecomp:end func_L39_006CB230 */
