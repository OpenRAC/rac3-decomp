#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "structs/multiplayer_menu_records.h"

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

/* Prepare the base item description. */
static __inline__ void lab_006C8050(CitySelectItem *item, s32 text, f32 x, f32 y, f32 width, f32 height) {
    item->type = 0;
    mp_menu_item_init((u8 *)item, text, x, y, width, height);
}

/* Prepare the label description. */
static __inline__ void A_init_006C8050(CitySelectItem *item, s32 text, f32 x, f32 y, f32 width, f32 height) {
    lab_006C8050(item, text, x, y, width, height);
    item->type = 1;
}

/* Prepare the scrolling list description. */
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

/* Prepare the page description. */
static __inline__ void D_init_006C8050(CitySelectPage *page) {
    lab_006C8050(&page->base, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    page->base.textMode = 0x2E;
    page->base.imageIndex = 0;
    page->base.x = 0;
    page->base.y = 0;
    page->base.width = 1.0f;
    page->base.height = 1.0f;
}

/*
 * Screen 36 (City Select). Create the title, scrolling city list and back prompt. Mark the frame
 * handles unused. Return the initialized screen.
 */
struct MpCitySelectScreen *mp_city_select_init(struct MpCitySelectScreen *screen) {
    CitySelectItem title;
    CitySelectChoice cities;
    CitySelectItem back;
    CitySelectPage page;

    mp_menu_init(screen);
    screen->unk_2A4 = (u8 *)screen + 0x3AC;
    screen->unk_60 = mp_city_select_methods;

    A_init_006C8050(&title, text_get(0xFB6), 0.5f, 0.32f, 1.0f, 1.0f);
    B_init_006C8050(&cities, text_get(0x1019), 7);
    A_init_006C8050(&back, text_get(0x124), 0.624f, 0.772f, 1.0f, 1.0f);
    D_init_006C8050(&page);
    page.list = &cities;
    page.back = &back;
    page.base.imageIndex = 3;
    page.title = &title;
    mp_menu_build_items(screen, &page);

    screen->unk_380 = -1;
    screen->unk_384 = -1;
    screen->unk_388 = -1;
    screen->unk_38C = -1;
    screen->unk_398 = -1;
    screen->unk_390 = -1;
    screen->unk_39C = -1;
    screen->unk_3A0 = -1;
    screen->unk_3A4 = -1;
    screen->unk_3A8 = 0;
    return screen;
}
/* localdecomp:end func_L39_006C8050 */

LINKER_REMNANT("asm/levels", func_L39_006C8248);
