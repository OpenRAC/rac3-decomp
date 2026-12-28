#include "common.h"
#include "version.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/ui_types.h"
#include "structs/mp_widgets.h"

/* localdecomp:start func_L39_006BB1A0 */


typedef struct CityScreen {
    u8 pad0[0x110];
    struct MpWidget *items[28];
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
    struct MpWidget **items = screen->items;
    struct MpWidget **item;
    s32 i;

    mp_menu_slot_push(0x3F0000);
    mp_menu_frame_reset(0);
    mp_menu_set_footer_left(page, text_get(MP_FOOTER_TEXT));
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

    screen->items[10]->vtable->set_list_font_mode(screen->items[10], 1);
    screen->items[10]->vtable->set_row_pitch(screen->items[10], 0.045f);
    screen->items[10]->vtable->set_text_scale(screen->items[10], 0.85f);
    screen->items[10]->vtable->set_clip_width(screen->items[10], 0.31f);
    screen->items[8]->vtable->set_list_font_mode(screen->items[8], 1);
    screen->items[8]->vtable->set_row_pitch(screen->items[8], 0.045f);
    screen->items[8]->vtable->set_text_scale(screen->items[8], 1.0f);
    screen->items[3]->vtable->set_list_font_mode(screen->items[3], 1);
    screen->items[3]->vtable->set_size(screen->items[3], 0.4f, 0.44f);
    screen->items[3]->vtable->set_text_scale(screen->items[3], 1.0f);
    screen->items[11]->vtable->set_font_mode(screen->items[11], 1);
    screen->items[11]->vtable->set_anchor(screen->items[11], 2, 3);
    screen->items[11]->vtable->set_flags(screen->items[11], 0x40, 1);
    screen->items[11]->vtable->set_position(screen->items[11], 0.885f, 0.173f);
    screen->items[11]->vtable->set_scale(screen->items[11], 0.3f, 0.05f);
    screen->items[11]->vtable->set_shrink_to_fit(screen->items[11], 1, 0.12000000476837158f, 0.0f);
    screen->items[11]->vtable->on_state_change(screen->items[11], 1, 0);
    screen->items[7]->vtable->set_anchor(screen->items[7], 1, 3);
    screen->items[7]->vtable->set_flags(screen->items[7], 0x40, 1);
    screen->items[7]->vtable->set_position(screen->items[7], 0.5595f, 0.173f);
    screen->items[7]->vtable->set_font_mode(screen->items[7], 1);
    screen->items[9]->vtable->set_anchor(screen->items[9], 1, 3);
    screen->items[9]->vtable->set_flags(screen->items[9], 0x40, 1);
    screen->items[9]->vtable->set_position(screen->items[9], 0.5595f, 0.48f);
    screen->items[9]->vtable->set_font_mode(screen->items[9], 1);
    screen->items[5]->vtable->notify_state(screen->items[5], 0, 0);
    screen->items[5]->vtable->set_flags(screen->items[5], 0x40, 1);
    screen->items[5]->vtable->set_position(screen->items[5], 0.31f, 0.772f);
    screen->items[4]->vtable->set_flags(screen->items[4], 0x40, 1);
    screen->items[4]->vtable->set_position(screen->items[4], 0.31f, 0.71f);
    screen->items[6]->vtable->set_flags(screen->items[6], 0x40, 1);
    screen->items[6]->vtable->set_position(screen->items[6], 0.31f, 0.83f);
    screen->items[1]->vtable->set_anchor(screen->items[1], 1, 3);
    screen->items[2]->vtable->set_anchor(screen->items[2], 2, 3);
    screen->items[0]->vtable->set_flags(screen->items[0], 0x40, 1);
    screen->items[0]->vtable->set_shrink_to_fit(screen->items[0], 1, 0.4f, 0.0f);
    screen->items[1]->vtable->notify_state(screen->items[1], 0, 0);
    screen->items[2]->vtable->notify_state(screen->items[2], 0, 0);
    screen->items[0]->vtable->set_size(screen->items[0], mp_city_title_width, mp_city_title_height);
    screen->items[1]->vtable->set_size(screen->items[1], mp_city_channel_arrow_width, mp_city_channel_arrow_height);
    screen->items[2]->vtable->set_size(screen->items[2], mp_city_channel_arrow_width, mp_city_channel_arrow_height);
    screen->items[1]->vtable->set_position(screen->items[1], mp_city_prev_arrow_x, mp_city_channel_arrow_y);
    screen->items[2]->vtable->set_position(screen->items[2], mp_city_next_arrow_x, mp_city_channel_arrow_y);

    item = &screen->items[4];
    for (i = 2; i >= 0; i--) {
        (*item)->vtable->set_shrink_to_fit(*item, 1, 0.4229999780654907f, 0.0f);
        item++;
    }

    item = &items[12];
    for (i = 0; i < 16; i++) {
        f32 x = i % 4;
        f32 y = i / 4;
        (*item)->vtable->set_scale(*item, 0.0275f, 0.035f);
        (*item)->vtable->set_position(*item, 0.875f - x * 0.032f, y * 0.0575f + 0.223f);
        (*item)->vtable->set_image(*item, 0xED26);
        item++;
    }

    page->unk_2FC = 0;
    page->unk_300 = 0;
    mp_menu_element_set_flags(page, 0x40, 1);
    mp_city_reset_lists(page);
    if (page->unk_2F0 == 2) {
        screen->items[0]->vtable->on_state_change(screen->items[0], 3, 0);
        mp_menu_select_item(page, 4, 0);
    } else if (page->unk_2F0 == 3) {
        screen->items[0]->vtable->on_state_change(screen->items[0], 1, 0);
        mp_menu_select_item(page, 4, 0);
    } else {
        screen->items[0]->vtable->on_state_change(screen->items[0], 3, 0);
        mp_menu_select_item(page, 0, 0);
    }
    page->unk_310 = 250;
    ((MpCityOpenPage *)page)->unk_8764 = 6;
}
/* localdecomp:end func_L39_006BB1A0 */
