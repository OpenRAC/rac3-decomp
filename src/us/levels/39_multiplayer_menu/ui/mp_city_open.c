#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/ui_types.h"

/* localdecomp:start func_L39_006B86C0 */
typedef struct CityWidgetMethods {
    u8 pad0[0x1C];
    void (*unk_1C)(void *, s32, s32);
    void (*unk_20)(void *, s32, s32);
    u8 pad24[0x4];
    void (*unk_28)(void *, f32, f32);
    void (*unk_2C)(void *, f32, f32);
    u8 pad30[0x8];
    void (*unk_38)(void *, f32, f32);
    u8 pad3C[0x4];
    void (*unk_40)(void *, s32);
    void (*unk_44)(void *, s32, f32, f32);
    void (*unk_48)(void *, s32, s32);
    void (*unk_4C)(void *, s32, s32);
    u8 pad50[0x40];
    void (*unk_90)(void *, f32);
    void (*unk_94)(void *, f32);
    u8 pad98[0x44];
    void (*unk_DC)(void *, s32);
    u8 padE0[0x4];
    void (*unk_E4)(void *, f32);
    void (*unk_E8)(void *, s32);
} CityWidgetMethods;

typedef struct CityWidget {
    u8 pad0[0x60];
    CityWidgetMethods *vt;
} CityWidget;

typedef struct CityScreen {
    u8 pad0[0x110];
    CityWidget *objs[28];
} CityScreen;


__asm__(".extern D_L39_002495CC, 4");
__asm__(".extern D_L39_002495D0, 4");
__asm__(".extern D_L39_002495D4, 4");
__asm__(".extern D_L39_002495D8, 4");
__asm__(".extern D_L39_002495DC, 4");
__asm__(".extern D_L39_002495E0, 4");
__asm__(".extern D_L39_002495E4, 4");
__asm__(".extern D_L39_002495E8, 4");
__asm__(".extern D_L39_002495F8, 4");
__asm__(".extern D_L39_00249608, 4");
extern f32 mp_city_title_width_us;
extern f32 mp_city_title_height_us;
extern f32 mp_city_prev_arrow_x_us;
extern f32 mp_city_channel_arrow_y_us;
extern f32 mp_city_next_arrow_x_us;
extern f32 mp_city_channel_arrow_width_us;
extern f32 mp_city_channel_arrow_height_us;
extern f32 mp_city_row_bars1_x_us;
extern f32 mp_city_row_bars2_x_us;
extern f32 mp_city_row_bars3_x_us;
extern f32 mp_city_row_bars1_y_us;
extern f32 mp_city_row_bars1_step_us;
extern f32 mp_city_row_bars1_width_us;
extern f32 mp_city_row_bars2_y_us;
extern f32 mp_city_row_bars2_step_us;
extern f32 mp_city_row_bars2_width_us;
extern f32 mp_city_row_bars3_y_us;
extern f32 mp_city_row_bars3_step_us;
extern f32 mp_city_row_bars3_width_us;


void mp_menu_slot_push(s32);
void mp_menu_frame_reset(s32);
s32 text_get_us(s32);
void mp_menu_set_footer_left(void *, s32);
void mp_menu_footer_centre_set(void *, s32, f32, f32, u32);
void mp_menu_set_footer_right(void *, s32);
void mp_menu_scroll_arrow_set(void *, s32, f32, f32, f32, f32, u32);
void mp_menu_row_text_set(void *, s32, f32, f32, f32, f32, u32);
void mp_menu_row_bars_set(void *, s32, s32, f32, f32, f32, f32, u32);
void mp_menu_enter(void *);
void mp_menu_element_set_flags(void *, s32, s32);
void mp_city_reset_lists(void *);
void mp_menu_select_item_us(void *, s32, s32);

/* matches with the file flags plus @ps2as (inline lui/ori float immediates, mixed $gp/lui floats) */
/* Updates a menu screen through its objects' virtual calls: sets texts, positions, colours and
 * animations for a list of child objects according to the current page and state. */
void mp_city_open_us(struct MpMenu *menu) {
    CityScreen *self = (CityScreen *)menu;
    CityWidget **objs = self->objs;
    CityWidget **p;
    s32 i;

    mp_menu_slot_push(0x3F0000);
    mp_menu_frame_reset(0);
    mp_menu_set_footer_left(menu, text_get_us(0x124));
    mp_menu_footer_centre_set(menu, text_get_us(0x1924), 0.7f, 1.0f, 0x706EC8FF);
    mp_menu_set_footer_right(menu, text_get_us(0xCD5));
    mp_menu_scroll_arrow_set(menu, 0, 0.311f, 0.404f, 0.443f, 0.53f, 0x332299DE);
    mp_menu_row_text_set(menu, 0, 0.311f, 0.22f, 0.435f, 0.4f, 0x331465B7);
    mp_menu_scroll_arrow_set(menu, 1, 0.725f, 0.287f, 0.37f, 0.29924f, 0x332299DE);
    mp_menu_row_text_set(menu, 1, 0.725f, 0.195f, 0.227f, 0.33f, 0x331465B7);
    mp_menu_row_bars_set(menu, 1, 3, mp_city_row_bars1_x_us, mp_city_row_bars1_y_us, mp_city_row_bars1_step_us, mp_city_row_bars1_width_us, 0x192299DE);
    mp_menu_scroll_arrow_set(menu, 2, 0.311f, 0.769f, 0.443f, 0.185f, 0x332299DE);
    mp_menu_row_bars_set(menu, 2, 2, mp_city_row_bars2_x_us, mp_city_row_bars2_y_us, mp_city_row_bars2_step_us, mp_city_row_bars2_width_us, 0x192299DE);
    mp_menu_scroll_arrow_set(menu, 3, 0.725f, 0.6525f, 0.37f, 0.42f, 0x332299DE);
    mp_menu_row_text_set(menu, 3, 0.723f, 0.509f, 0.338f, 0.332f, 0x331465B7);
    mp_menu_row_bars_set(menu, 3, 6, mp_city_row_bars3_x_us, mp_city_row_bars3_y_us, mp_city_row_bars3_step_us, mp_city_row_bars3_width_us, 0x192299DE);
    mp_menu_enter(menu);

    self->objs[10]->vt->unk_E8(self->objs[10], 1);
    self->objs[10]->vt->unk_90(self->objs[10], 0.045f);
    self->objs[10]->vt->unk_94(self->objs[10], 0.85f);
    self->objs[10]->vt->unk_E4(self->objs[10], 0.31f);
    self->objs[8]->vt->unk_E8(self->objs[8], 1);
    self->objs[8]->vt->unk_90(self->objs[8], 0.045f);
    self->objs[8]->vt->unk_94(self->objs[8], 1.0f);
    self->objs[3]->vt->unk_E8(self->objs[3], 1);
    self->objs[3]->vt->unk_38(self->objs[3], 0.4f, 0.44f);
    self->objs[3]->vt->unk_94(self->objs[3], 1.0f);
    self->objs[11]->vt->unk_40(self->objs[11], 1);
    self->objs[11]->vt->unk_48(self->objs[11], 2, 3);
    self->objs[11]->vt->unk_4C(self->objs[11], 0x40, 1);
    self->objs[11]->vt->unk_28(self->objs[11], 0.885f, 0.173f);
    self->objs[11]->vt->unk_2C(self->objs[11], 0.3f, 0.05f);
    self->objs[11]->vt->unk_1C(self->objs[11], 1, 0);
    self->objs[7]->vt->unk_48(self->objs[7], 1, 3);
    self->objs[7]->vt->unk_4C(self->objs[7], 0x40, 1);
    self->objs[7]->vt->unk_28(self->objs[7], 0.5595f, 0.173f);
    self->objs[7]->vt->unk_40(self->objs[7], 1);
    self->objs[9]->vt->unk_48(self->objs[9], 1, 3);
    self->objs[9]->vt->unk_4C(self->objs[9], 0x40, 1);
    self->objs[9]->vt->unk_28(self->objs[9], 0.5595f, 0.48f);
    self->objs[9]->vt->unk_40(self->objs[9], 1);
    self->objs[5]->vt->unk_20(self->objs[5], 0, 0);
    self->objs[5]->vt->unk_4C(self->objs[5], 0x40, 1);
    self->objs[5]->vt->unk_28(self->objs[5], 0.31f, 0.772f);
    self->objs[4]->vt->unk_4C(self->objs[4], 0x40, 1);
    self->objs[4]->vt->unk_28(self->objs[4], 0.31f, 0.71f);
    self->objs[6]->vt->unk_4C(self->objs[6], 0x40, 1);
    self->objs[6]->vt->unk_28(self->objs[6], 0.31f, 0.83f);
    self->objs[1]->vt->unk_48(self->objs[1], 1, 3);
    self->objs[2]->vt->unk_48(self->objs[2], 2, 3);
    self->objs[0]->vt->unk_4C(self->objs[0], 0x40, 1);
    self->objs[0]->vt->unk_44(self->objs[0], 1, 0.4f, 0.0f);
    self->objs[1]->vt->unk_20(self->objs[1], 0, 0);
    self->objs[2]->vt->unk_20(self->objs[2], 0, 0);
    self->objs[0]->vt->unk_38(self->objs[0], mp_city_title_width_us, mp_city_title_height_us);
    self->objs[1]->vt->unk_38(self->objs[1], mp_city_channel_arrow_width_us, mp_city_channel_arrow_height_us);
    self->objs[2]->vt->unk_38(self->objs[2], mp_city_channel_arrow_width_us, mp_city_channel_arrow_height_us);
    self->objs[1]->vt->unk_28(self->objs[1], mp_city_prev_arrow_x_us, mp_city_channel_arrow_y_us);
    self->objs[2]->vt->unk_28(self->objs[2], mp_city_next_arrow_x_us, mp_city_channel_arrow_y_us);

    p = &self->objs[4];
    for (i = 2; i >= 0; i--) {
        (*p)->vt->unk_44(*p, 1, 0.4229999780654907f, 0.0f);
        p++;
    }

    p = &objs[12];
    for (i = 0; i < 16; i++) {
        f32 x = i % 4;
        f32 y = i / 4;
        (*p)->vt->unk_2C(*p, 0.0275f, 0.035f);
        (*p)->vt->unk_28(*p, 0.875f - x * 0.032f, y * 0.0575f + 0.223f);
        (*p)->vt->unk_DC(*p, 0xED26);
        p++;
    }

    menu->unk_2FC = 0;
    menu->unk_300 = 0;
    mp_menu_element_set_flags(menu, 0x40, 1);
    mp_city_reset_lists(menu);
    if (menu->unk_2F0 == 2) {
        self->objs[0]->vt->unk_1C(self->objs[0], 3, 0);
        mp_menu_select_item_us(menu, 4, 0);
    } else if (menu->unk_2F0 == 3) {
        self->objs[0]->vt->unk_1C(self->objs[0], 1, 0);
        mp_menu_select_item_us(menu, 4, 0);
    } else {
        self->objs[0]->vt->unk_1C(self->objs[0], 3, 0);
        mp_menu_select_item_us(menu, 0, 0);
    }
    menu->unk_310 = 300;
    ((MpCityOpenPage *)menu)->unk_8764 = 6;
}
/* localdecomp:end func_L39_006B86C0 */
