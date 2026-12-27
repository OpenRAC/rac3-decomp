#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/ui_types.h"

/* localdecomp:start func_L39_006BB1A0 */
typedef struct CityWidgetMethods {
    u8 pad0[0x1C];
    void (*setState)(void *, s32, s32);
    void (*changeState)(void *, s32, s32);
    u8 pad24[0x4];
    void (*setPosition)(void *, f32, f32);
    void (*setSize)(void *, f32, f32);
    u8 pad30[0x8];
    void (*setBounds)(void *, f32, f32);
    u8 pad3C[0x4];
    void (*setFont)(void *, s32);
    void (*setTextOffset)(void *, s32, f32, f32);
    void (*setAlignment)(void *, s32, s32);
    void (*setFlags)(void *, s32, s32);
    u8 pad50[0x40];
    void (*setPitch)(void *, f32);
    void (*setScale)(void *, f32);
    u8 pad98[0x44];
    void (*setImage)(void *, s32);
    u8 padE0[0x4];
    void (*setListWidth)(void *, f32);
    void (*setExtent)(void *, s32);
} CityWidgetMethods;

typedef struct CityWidget {
    u8 pad0[0x60];
    CityWidgetMethods *methods;
} CityWidget;

typedef struct CityScreen {
    u8 pad0[0x110];
    CityWidget *items[28];
} CityScreen;


__asm__(".extern D_L39_0024947C, 4");
__asm__(".extern D_L39_00249480, 4");
__asm__(".extern D_L39_00249484, 4");
__asm__(".extern D_L39_00249488, 4");
__asm__(".extern D_L39_0024948C, 4");
__asm__(".extern D_L39_00249490, 4");
__asm__(".extern D_L39_00249494, 4");
__asm__(".extern D_L39_00249498, 4");
__asm__(".extern D_L39_002494A8, 4");
__asm__(".extern D_L39_002494B8, 4");
extern f32 mp_city_title_width;
extern f32 mp_city_title_height;
extern f32 mp_city_prev_arrow_x;
extern f32 mp_city_channel_arrow_y;
extern f32 mp_city_next_arrow_x;
extern f32 mp_city_channel_arrow_width;
extern f32 mp_city_channel_arrow_height;
extern f32 mp_city_row_bars1_x;
extern f32 mp_city_row_bars2_x;
extern f32 mp_city_row_bars3_x;
extern f32 mp_city_row_bars1_y;
extern f32 mp_city_row_bars1_step;
extern f32 mp_city_row_bars1_width;
extern f32 mp_city_row_bars2_y;
extern f32 mp_city_row_bars2_step;
extern f32 mp_city_row_bars2_width;
extern f32 mp_city_row_bars3_y;
extern f32 mp_city_row_bars3_step;
extern f32 mp_city_row_bars3_width;


s32 mp_menu_slot_push(s32);
void mp_menu_frame_reset(s32);
s32 text_get(s32);
void mp_menu_set_footer_left(void *, s32);
void mp_menu_footer_centre_set(void *, s32, f32, f32, u32);
void mp_menu_set_footer_right(void *, s32);
void mp_menu_scroll_arrow_set(void *, s32, f32, f32, f32, f32, u32);
void mp_menu_row_text_set(void *, s32, f32, f32, f32, f32, u32);
void mp_menu_row_bars_set(void *, s32, s32, f32, f32, f32, f32, u32);
void mp_menu_enter(void *);
void mp_menu_element_set_flags(void *, s32, s32);
void mp_city_reset_lists(void *);
s32 mp_menu_select_item(void *, s32, s32);

/* matches with the file flags plus @ps2as (inline lui/ori float immediates, mixed $gp/lui floats) */
/*
 * Screen 31 (city lobby). Set up list panels and headings, initialize the channel and reset the
 * refresh timers.
 */
void mp_city_open(struct MpMenu *page) {
    CityScreen *screen = (CityScreen *)page;
    CityWidget **items = screen->items;
    CityWidget **item;
    s32 i;

    mp_menu_slot_push(0x3F0000);
    mp_menu_frame_reset(0);
    mp_menu_set_footer_left(page, text_get(0x124));
    mp_menu_footer_centre_set(page, text_get(0x1924), 0.7f, 1.0f, 0x706EC8FF);
    mp_menu_set_footer_right(page, text_get(0xCD5));
    mp_menu_scroll_arrow_set(page, 0, 0.311f, 0.404f, 0.443f, 0.53f, 0x332299DE);
    mp_menu_row_text_set(page, 0, 0.311f, 0.22f, 0.435f, 0.4f, 0x331465B7);
    mp_menu_scroll_arrow_set(page, 1, 0.725f, 0.287f, 0.37f, 0.29924f, 0x332299DE);
    mp_menu_row_text_set(page, 1, 0.725f, 0.195f, 0.227f, 0.33f, 0x331465B7);
    mp_menu_row_bars_set(page, 1, 3, mp_city_row_bars1_x, mp_city_row_bars1_y, mp_city_row_bars1_step, mp_city_row_bars1_width, 0x192299DE);
    mp_menu_scroll_arrow_set(page, 2, 0.311f, 0.769f, 0.443f, 0.185f, 0x332299DE);
    mp_menu_row_bars_set(page, 2, 2, mp_city_row_bars2_x, mp_city_row_bars2_y, mp_city_row_bars2_step, mp_city_row_bars2_width, 0x192299DE);
    mp_menu_scroll_arrow_set(page, 3, 0.725f, 0.6525f, 0.37f, 0.42f, 0x332299DE);
    mp_menu_row_text_set(page, 3, 0.723f, 0.509f, 0.338f, 0.332f, 0x331465B7);
    mp_menu_row_bars_set(page, 3, 6, mp_city_row_bars3_x, mp_city_row_bars3_y, mp_city_row_bars3_step, mp_city_row_bars3_width, 0x192299DE);
    mp_menu_enter(page);

    screen->items[10]->methods->setExtent(screen->items[10], 1);
    screen->items[10]->methods->setPitch(screen->items[10], 0.045f);
    screen->items[10]->methods->setScale(screen->items[10], 0.85f);
    screen->items[10]->methods->setListWidth(screen->items[10], 0.31f);
    screen->items[8]->methods->setExtent(screen->items[8], 1);
    screen->items[8]->methods->setPitch(screen->items[8], 0.045f);
    screen->items[8]->methods->setScale(screen->items[8], 1.0f);
    screen->items[3]->methods->setExtent(screen->items[3], 1);
    screen->items[3]->methods->setBounds(screen->items[3], 0.4f, 0.44f);
    screen->items[3]->methods->setScale(screen->items[3], 1.0f);
    screen->items[11]->methods->setFont(screen->items[11], 1);
    screen->items[11]->methods->setAlignment(screen->items[11], 2, 3);
    screen->items[11]->methods->setFlags(screen->items[11], 0x40, 1);
    screen->items[11]->methods->setPosition(screen->items[11], 0.885f, 0.173f);
    screen->items[11]->methods->setSize(screen->items[11], 0.3f, 0.05f);
    screen->items[11]->methods->setTextOffset(screen->items[11], 1, 0.12000000476837158f, 0.0f);
    screen->items[11]->methods->setState(screen->items[11], 1, 0);
    screen->items[7]->methods->setAlignment(screen->items[7], 1, 3);
    screen->items[7]->methods->setFlags(screen->items[7], 0x40, 1);
    screen->items[7]->methods->setPosition(screen->items[7], 0.5595f, 0.173f);
    screen->items[7]->methods->setFont(screen->items[7], 1);
    screen->items[9]->methods->setAlignment(screen->items[9], 1, 3);
    screen->items[9]->methods->setFlags(screen->items[9], 0x40, 1);
    screen->items[9]->methods->setPosition(screen->items[9], 0.5595f, 0.48f);
    screen->items[9]->methods->setFont(screen->items[9], 1);
    screen->items[5]->methods->changeState(screen->items[5], 0, 0);
    screen->items[5]->methods->setFlags(screen->items[5], 0x40, 1);
    screen->items[5]->methods->setPosition(screen->items[5], 0.31f, 0.772f);
    screen->items[4]->methods->setFlags(screen->items[4], 0x40, 1);
    screen->items[4]->methods->setPosition(screen->items[4], 0.31f, 0.71f);
    screen->items[6]->methods->setFlags(screen->items[6], 0x40, 1);
    screen->items[6]->methods->setPosition(screen->items[6], 0.31f, 0.83f);
    screen->items[1]->methods->setAlignment(screen->items[1], 1, 3);
    screen->items[2]->methods->setAlignment(screen->items[2], 2, 3);
    screen->items[0]->methods->setFlags(screen->items[0], 0x40, 1);
    screen->items[0]->methods->setTextOffset(screen->items[0], 1, 0.4f, 0.0f);
    screen->items[1]->methods->changeState(screen->items[1], 0, 0);
    screen->items[2]->methods->changeState(screen->items[2], 0, 0);
    screen->items[0]->methods->setBounds(screen->items[0], mp_city_title_width, mp_city_title_height);
    screen->items[1]->methods->setBounds(screen->items[1], mp_city_channel_arrow_width, mp_city_channel_arrow_height);
    screen->items[2]->methods->setBounds(screen->items[2], mp_city_channel_arrow_width, mp_city_channel_arrow_height);
    screen->items[1]->methods->setPosition(screen->items[1], mp_city_prev_arrow_x, mp_city_channel_arrow_y);
    screen->items[2]->methods->setPosition(screen->items[2], mp_city_next_arrow_x, mp_city_channel_arrow_y);

    item = &screen->items[4];
    for (i = 2; i >= 0; i--) {
        (*item)->methods->setTextOffset(*item, 1, 0.4229999780654907f, 0.0f);
        item++;
    }

    item = &items[12];
    for (i = 0; i < 16; i++) {
        f32 x = i % 4;
        f32 y = i / 4;
        (*item)->methods->setSize(*item, 0.0275f, 0.035f);
        (*item)->methods->setPosition(*item, 0.875f - x * 0.032f, y * 0.0575f + 0.223f);
        (*item)->methods->setImage(*item, 0xED26);
        item++;
    }

    page->unk_2FC = 0;
    page->unk_300 = 0;
    mp_menu_element_set_flags(page, 0x40, 1);
    mp_city_reset_lists(page);
    if (page->unk_2F0 == 2) {
        screen->items[0]->methods->setState(screen->items[0], 3, 0);
        mp_menu_select_item(page, 4, 0);
    } else if (page->unk_2F0 == 3) {
        screen->items[0]->methods->setState(screen->items[0], 1, 0);
        mp_menu_select_item(page, 4, 0);
    } else {
        screen->items[0]->methods->setState(screen->items[0], 3, 0);
        mp_menu_select_item(page, 0, 0);
    }
    page->unk_310 = 250;
    ((MpCityOpenPage *)page)->unk_8764 = 6;
}
/* localdecomp:end func_L39_006BB1A0 */
