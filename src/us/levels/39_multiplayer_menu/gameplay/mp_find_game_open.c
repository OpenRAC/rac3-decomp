#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_network.h"
#include "structs/globals_movie.h"


/* localdecomp:start func_L39_0069EF88 */
typedef struct FindGameWidget FindGameWidget;
typedef struct {
    u8 pad0[0x1C];
    s32 (*unk_1C)(FindGameWidget *, s32, s32);
    u8 pad20[0x40 - 0x20];
    s32 (*unk_40)(FindGameWidget *, s32);
    s32 (*unk_44)(FindGameWidget *, s32, f32, f32);
    u8 pad48[0x4C - 0x48];
    s32 (*unk_4C)(FindGameWidget *, s32, s32);
    u8 pad50[0x54 - 0x50];
    s32 (*unk_54)(FindGameWidget *, s32);
    u8 pad58[0x5C - 0x58];
    s32 (*unk_5C)(FindGameWidget *, f32);
    u8 pad60[0x6C - 0x60];
    s32 (*unk_6C)(FindGameWidget *, s32, void *);
    u8 pad70[0x84 - 0x70];
    s32 (*unk_84)(FindGameWidget *, s32);
    s32 (*unk_88)(FindGameWidget *, s32);
    u8 pad8C[0x90 - 0x8C];
    s32 (*unk_90)(FindGameWidget *, f32);
    s32 (*unk_94)(FindGameWidget *, f32);
    u8 pad98[0xE4 - 0x98];
    s32 (*unk_E4)(FindGameWidget *, f32);
} FindGameWidgetMethods;
struct FindGameWidget {
    u8 pad[0x60];
    FindGameWidgetMethods *vt;
    u8 pad64[0xB4 - 0x64];
    s32 element_id;
};
typedef struct {
    u8 pad0[0x80];
    u8 has_capacity;
    u8 pad81[0x88 - 0x81];
    s32 capacity;
    u8 pad8C[0x104 - 0x8C];
    u8 has_rules;
    u8 pad105[0x10C - 0x105];
    s32 rule_set;
    u8 pad110[0x134 - 0x110];
    u8 has_map;
    u8 pad135[0x13C - 0x135];
    s32 map;
    u8 has_mode;
    u8 pad141[0x148 - 0x141];
    s32 mode;
} FindGameHasCapacityData;
typedef struct {
    u8 pad0[0x110];
    FindGameWidget *w[13];
    u8 pad144[0x2A8 - 0x144];
    u8 unk_2A8;
    u8 pad2A9[3];
    s32 location;
    s32 city_id;
    u8 pad2B4[4];
    u8 refresh;
    u8 first_pass;
    u8 second_pass;
    u8 pad2BB[0x10C4 - 0x2BB];
    u8 default_filters[0x1298 - 0x10C4];
    u8 city_filters[0x146C - 0x1298];
    u8 clan_filters[0x1640 - 0x146C];
    FindGameHasCapacityData *filters;
} FindGameScreen;

extern void mp_menu_slot_push(s32);
extern void mp_menu_frame_reset(s32);
extern s32 text_get_us(s32);
extern void mp_menu_set_title(void *, s32);
extern void mp_menu_set_footer_left(void *, s32);
extern void mp_menu_set_footer_right(void *, s32);
extern void mp_menu_status_line_hide(void *);
extern void mp_menu_scroll_arrow_set(void *, s32, f32, f32, f32, f32, u32);
extern void mp_menu_row_bars_set(void *, s32, s32, u32, f32, f32, f32, f32);
extern void mp_menu_row_text_set(void *, s32, u32, f32, f32, f32, f32);
extern void mp_find_game_show_skill(void *);
extern void mp_menu_enter(void *);
extern void mp_menu_select_item_us(void *, s32, s32);
extern void mp_game_settings_set_filter(void *, s32, s32, s32);
extern void text_to_utf8_n(void *, void *, s32);
extern s32 mp_strlen_us(char *);
extern s32 gui_text_set_shrink_to_fit(s32, s32);
extern s32 gui_text_set_fit_us(s32, f32, f32);
extern void *mp_find_game_city_name(s32, s32);
extern s32 mp_game_settings_apply_filters(void *);
extern void mp_game_settings_clear_filter(void *, s32);
__asm__(".extern D_001E19E8_sda, 8");
extern u8 D_001E19E8_sda[] __attribute__((section(".sdata")));
extern struct MpPlayerSettings mp_player_settings_us;
__asm__(".extern D_L39_0024D860, 16");
extern struct MpLobbyContext *mp_lobby_context_us;

/* Builds a multiplayer menu screen: loads text with text_get for its titles, lays out and fills the
 * widgets with positions and colours, initialises its three lists, sets widget properties through
 * their virtual methods, and selects the current entries. */
void mp_find_game_open_us(FindGameScreen *self) {
    void *buf[2];
    void *t;
    FindGameWidget *w;
    FindGameHasCapacityData *q;
    s32 v;
    s32 vb;
    s32 v2;
    s32 v3;
    s32 i;

    mp_menu_slot_push(0x300000);
    mp_menu_frame_reset(0);
    mp_menu_set_title(self, text_get_us(0xF65));
    mp_menu_set_footer_left(self, text_get_us(MP_FOOTER_TEXT));
    mp_menu_set_footer_right(self, text_get_us(0xCD5));
    mp_menu_status_line_hide(self);
    mp_menu_scroll_arrow_set(self, 0, 0.3f, 0.458f, 0.42f, 0.63f, 0x332299DE);
    mp_menu_row_bars_set(self, 0, 5, 0x332299DE, 0.3f, 0.2546667f, 0.10166669f, 0.39f);
    mp_menu_scroll_arrow_set(self, 1, 0.3f, 0.82f, 0.42f, 0.075f, 0x332299DE);
    mp_menu_scroll_arrow_set(self, 2, 0.715f, 0.5f, 0.39f, 0.712f, 0x332299DE);
    mp_menu_row_bars_set(self, 3, 0xB, 0x332299DE, 0.715f, 0.26f, 0.05f, 0.36f);
    mp_menu_row_text_set(self, 0, 0x331465B7, 0.715f, 0.21f, 0.63f, 0.36f);
    self->w[7]->vt->unk_1C(self->w[7], 1, 0);
    self->w[9]->vt->unk_1C(self->w[9], 1, 0);
    self->w[10]->vt->unk_1C(self->w[10], 1, 0);
    self->w[11]->vt->unk_1C(self->w[11], 1, 0);
    self->w[12]->vt->unk_1C(self->w[12], 1, 0);
    mp_find_game_show_skill(self);
    mp_menu_enter(self);
    mp_menu_select_item_us(self, 6, 0);
    self->unk_2A8 = 0;
    mp_game_settings_set_filter(self->default_filters, 0xC, 2, 0);
    mp_game_settings_set_filter(self->default_filters, 0xD, 2, self->location);
    mp_game_settings_set_filter(self->default_filters, 3, 0, 8);
    mp_game_settings_set_filter(self->city_filters, 0xC, 2, 0);
    mp_game_settings_set_filter(self->city_filters, 0xD, 2, self->location);
    mp_game_settings_set_filter(self->city_filters, 3, 0, 8);
    mp_game_settings_set_filter(self->clan_filters, 0xC, 2, 1);
    mp_game_settings_set_filter(self->clan_filters, 0xD, 2, self->location);
    mp_game_settings_set_filter(self->clan_filters, 3, 0, 8);
    self->unk_2A8 = 1;
    buf[0] = (void *)text_get_us(0x1008);
    t = (void *)text_get_us(0x1008);
    text_to_utf8_n(D_001E19E8_sda, t, mp_strlen_us((char *)text_get_us(0x1008)));
    buf[0] = D_001E19E8_sda;
    self->w[8]->vt->unk_6C(self->w[8], 1, buf);
    self->w[8]->vt->unk_E4(self->w[8], 0.35f);
    self->w[8]->vt->unk_94(self->w[8], 0.8f);
    self->w[8]->vt->unk_90(self->w[8], 0.05f);
    self->w[8]->vt->unk_1C(self->w[8], 2, 0);
    self->w[3]->vt->unk_54(self->w[3], 1);
    self->w[3]->vt->unk_5C(self->w[3], 0.39f);
    w = self->w[3];
    gui_text_set_shrink_to_fit(w->element_id, 1);
    gui_text_set_fit_us(w->element_id, 0.24f, 0.0f);
    for (i = 0; i < 9; i++) {
        self->w[i]->vt->unk_4C(self->w[i], 0x40, 1);
    }
    ((s8 *)mp_lobby_context_us->browser)[0x10] = 0;
    q = self->filters;
    v = 0;
    if (q == (FindGameHasCapacityData *)self->default_filters || q == (FindGameHasCapacityData *)self->city_filters) {
        mp_game_settings_set_filter(q, 0xC, 2, 0);
        q = self->filters;
    }
    if (q->has_rules) {
        v = q->rule_set;
    }
    self->w[0]->vt->unk_88(self->w[0], v);
    self->city_id = 0;
    buf[1] = mp_find_game_city_name((s32)self, 0);
    self->w[5]->vt->unk_6C(self->w[5], 1, &buf[1]);
    q = self->filters;
    v2 = 0;
    if (q->has_capacity) {
        v2 = q->capacity - 1;
    }
    self->w[4]->vt->unk_88(self->w[4], v2);
    q = self->filters;
    v3 = 0;
    if (q->has_mode) {
        v3 = q->mode + 1;
    }
    self->w[2]->vt->unk_88(self->w[2], v3);
    vb = 0;
    q = self->filters;
    if (q->has_map) {
        vb = q->map;
    }
    self->w[0]->vt->unk_40(self->w[0], 1);
    self->w[5]->vt->unk_40(self->w[5], 1);
    self->w[4]->vt->unk_40(self->w[4], 1);
    self->w[1]->vt->unk_40(self->w[1], 1);
    self->w[2]->vt->unk_40(self->w[2], 1);
    self->w[3]->vt->unk_40(self->w[3], 1);
    switch (mp_player_settings_us.language) {
    case 2:
        self->w[0]->vt->unk_44(self->w[0], 1, 0.24f, 0.0f);
        self->w[1]->vt->unk_44(self->w[1], 1, 0.26f, 0.0f);
        break;
    case 4:
        self->w[0]->vt->unk_44(self->w[0], 1, 0.24f, 0.0f);
        self->w[1]->vt->unk_44(self->w[1], 1, 0.31f, 0.0f);
        break;
    case 3:
    case 5:
        self->w[0]->vt->unk_44(self->w[0], 1, 0.23f, 0.0f);
        self->w[1]->vt->unk_44(self->w[1], 1, 0.29f, 0.0f);
        break;
    default:
        self->w[0]->vt->unk_44(self->w[0], 1, 0.25f, 0.0f);
        self->w[1]->vt->unk_44(self->w[1], 1, 0.34f, 0.0f);
        break;
    }
    self->w[1]->vt->unk_88(self->w[1], vb);
    mp_game_settings_apply_filters(self->filters);
    self->w[8]->vt->unk_84(self->w[8], 1);
    self->w[8]->vt->unk_6C(self->w[8], 1, buf);
    self->w[8]->vt->unk_1C(self->w[8], 2, 0);
    mp_game_settings_clear_filter(self->filters, 0xD);
    mp_game_settings_clear_filter(self->filters, 0xE);
    mp_game_settings_apply_filters(self->filters);
    self->first_pass = 0;
    self->refresh = 1;
    self->second_pass = 0;
}
/* localdecomp:end func_L39_0069EF88 */
