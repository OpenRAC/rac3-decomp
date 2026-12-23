#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"

typedef void (*FnVt_006C7F08)(void *, s32, s32);

/* localdecomp:start func_L39_006C8050 */
typedef struct {
    s32 type;
    char text[0x34];
    f32 x, y, width, height;
    s32 textMode;
    s32 imageIndex;
} CitySelectItem;
typedef struct {
    CitySelectItem base;
    s32 rowText;
    s32 visibleRows;
    s32 rowCount;
    s32 scroll;
    s32 selection;
    s32 rowOffset;
    s32 pad[2];
} CitySelectChoice;
typedef struct {
    CitySelectItem base;
    CitySelectItem *title;
    CitySelectChoice *list;
    CitySelectItem *back;
    u8 pad5C[0x1D0 - 0x5C];
} CitySelectPage;
extern char mp_city_select_list_label[];
extern u8 mp_city_select_methods[];
extern s32 text_get(s32);
void *mp_menu_init(void *);
void mp_menu_item_init(u8 *arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5);
void mp_menu_build_items(void *, CitySelectPage *);

/* lab_006C8050: (item, text, x, y, width, height) Prepare the base item description. */
static __inline__ void lab_006C8050(CitySelectItem *item, s32 text, f32 x, f32 y, f32 width, f32 height) {
    item->type = 0;
    mp_menu_item_init((u8 *)item, text, x, y, width, height);
}

/* A_init_006C8050: (item, text, x, y, width, height) Prepare the label description. */
static __inline__ void A_init_006C8050(CitySelectItem *item, s32 text, f32 x, f32 y, f32 width, f32 height) {
    lab_006C8050(item, text, x, y, width, height);
    item->type = 1;
}

/* B_init_006C8050: (item, text, limit) Prepare the scrolling list description. */
static __inline__ void B_init_006C8050(CitySelectChoice *item, s32 text, s32 limit) {
    lab_006C8050(&item->base, (s32)mp_city_select_list_label, 0.5f, 0.55f, 0.4f, 0.4f);
    item->rowText = text;
    item->base.type = 5;
    item->base.textMode = 0;
    item->base.imageIndex = 0;
    item->visibleRows = limit;
    item->rowCount = 0;
    item->scroll = 0;
    item->selection = -1;
    item->rowOffset = 0;
}

/* D_init_006C8050: (page) Prepare the page description. */
static __inline__ void D_init_006C8050(CitySelectPage *page) {
    lab_006C8050(&page->base, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    page->base.textMode = 0x2E;
    page->base.imageIndex = 0;
    page->base.x = 0;
    page->base.y = 0;
    page->base.width = 1.0f;
    page->base.height = 1.0f;
}

/* mp_city_select_init: (screen) Screen 36 (City Select). Create the title, scrolling city list
 * and back prompt. Mark the frame handles unused. Return the initialized screen. */
void *mp_city_select_init(u8 *screen) {
    CitySelectItem title;
    CitySelectChoice cities;
    CitySelectItem back;
    CitySelectPage page;

    mp_menu_init(screen);
    *(u8 **)(screen + 0x2A4) = screen + 0x3AC;
    *(u8 **)(screen + 0x60) = mp_city_select_methods;

    A_init_006C8050(&title, text_get(0xFB6), 0.5f, 0.32f, 1.0f, 1.0f);
    B_init_006C8050(&cities, text_get(0x1019), 7);
    A_init_006C8050(&back, text_get(0x124), 0.624f, 0.772f, 1.0f, 1.0f);
    D_init_006C8050(&page);
    page.list = &cities;
    page.back = &back;
    page.base.imageIndex = 3;
    page.title = &title;
    mp_menu_build_items(screen, &page);

    *(s32 *)(screen + 0x380) = -1;
    *(s32 *)(screen + 0x384) = -1;
    *(s32 *)(screen + 0x388) = -1;
    *(s32 *)(screen + 0x38C) = -1;
    *(s32 *)(screen + 0x398) = -1;
    *(s32 *)(screen + 0x390) = -1;
    *(s32 *)(screen + 0x39C) = -1;
    *(s32 *)(screen + 0x3A0) = -1;
    *(s32 *)(screen + 0x3A4) = -1;
    *(s32 *)(screen + 0x3A8) = 0;
    return screen;
}
/* localdecomp:end func_L39_006C8050 */

LINKER_REMNANT("asm/levels", func_L39_006C8248);
