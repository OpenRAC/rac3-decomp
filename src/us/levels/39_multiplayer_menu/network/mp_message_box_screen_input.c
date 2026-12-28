#include "common.h"
#include "version.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_ui.h"
#include "structs/globals_network.h"
#include "structs/hero.h"

/* localdecomp:start func_L39_00696B10 */
typedef struct S_006992D8_obj S_006992D8_obj;

typedef struct {
    char pad0[0x28];
    void (*unk_28)(S_006992D8_obj *, f32, f32);
    char pad2C[0x4];
    void (*unk_30)(S_006992D8_obj *, f32 *, f32 *);
    char pad34[0x4];
    void (*unk_38)(S_006992D8_obj *, f32, f32);
    char pad3C[0x58];
    void (*set_text_scale)(S_006992D8_obj *, f32);
    char pad98[0x40];
    void (*unk_D8)(S_006992D8_obj *, f32, f32);
} S_006992D8_vt;

struct S_006992D8_obj {
    char pad[0x60];
    S_006992D8_vt *vt;
};

typedef struct {
    char pad0[0x110];
    S_006992D8_obj *unk_110[3];
    S_006992D8_obj *widget;
    char pad120[0x170];
    s32 sel;
    char pad294[0x14];
    s32 result;
    s32 button_count;
    f32 box_size;
    u8 is_tall;
    u8 close_on_disconnect;
} S_006992D8_self;


extern struct MpMenuManager *D_L39_00247A74_00696B10;
extern struct MpMenuManager *D_001DC1E4_sda;
extern f32 D_001DC984_sda;
extern f32 D_001DC988_sda;
#ifdef VERSION_KR
/* Only the Korean version has this flag. mp_profile_editor_open sets it, mp_profile_editor_close clears it. */
extern u8 mp_profile_editor_is_open;
#endif
__asm__(".extern D_001DC1E4_sda, 4");
__asm__(".extern D_001DC984_sda, 4");
__asm__(".extern D_001DC988_sda, 4");

extern struct MpMessageBoxLeftButtonX mp_message_box_left_button_x_us;
extern s32 mp_first_card_type_us[];
extern void mp_menu_highlight_set(void *, f32, f32, f32, f32, f32, f32, s32, s32, s32);
extern s32 mp_menu_next_selectable(void *, s32);
extern void level_sound_play_now(s32, s32, s32);
extern void mp_menu_select_item_us(void *, s32, s32);
extern s32 mp_menu_input(void *, s32);

/* Input of the message box: moves between its buttons and ends with the chosen one. */
s32 mp_message_box_screen_input_us(u8 *arg0, s32 event)
{
    S_006992D8_self *self = (S_006992D8_self *)arg0;
    S_006992D8_obj *o;
    f32 x;
    f32 y;
    s32 r;
    s32 ok;
    s32 sel;

    if (self->box_size != 0.6f) {
#ifdef VERSION_KR
        if (mp_profile_editor_is_open != 0) {
            o = self->unk_110[0];
            o->vt->set_text_scale(o, 0.7f);
        }
#endif
        o = self->unk_110[0];
        o->vt->unk_38(o, D_001DC984_sda, BY_VERSION(0.288f, 0.288f, 0.65f));
        o = self->unk_110[0];
        o->vt->unk_D8(o, 0.0f, BY_VERSION(-0.064f, -0.064f, -0.04f));
        o = self->widget;
        o->vt->unk_28(o, 0.5f, BY_VERSION(0.645f, 0.645f, 0.65f));
    } else {
        o = self->unk_110[0];
        o->vt->unk_38(o, D_001DC984_sda, D_001DC988_sda);
        o = self->unk_110[0];
        o->vt->unk_D8(o, 0.0f, 0.0f);
        o = self->widget;
        o->vt->unk_28(o, mp_message_box_left_button_x_us.unk_04, 0.6125f);
    }
    if (self->is_tall != 0) {
        o = self->unk_110[0];
        o->vt->unk_38(o, 0.8f, 0.8f);
        o = self->unk_110[0];
        o->vt->unk_D8(o, 0.0f, BY_VERSION(-0.064f, -0.064f, -0.04f));
        o = self->widget;
        o->vt->unk_28(o, 0.5f, 0.7f);
    }
    if (self->sel >= 0) {
        o = self->unk_110[self->sel];
        o->vt->unk_30(o, &x, &y);
        mp_menu_highlight_set(self, x, y, 0.2f, 0.05f, 0.0f, 0.0f, 0, 3, 3);
    }

    if (event == 1 || event == 2) {
        return 1;
    }
    if (event == 3 || event == 4) {
        r = mp_menu_next_selectable(self, -1);
        if (r != -1) {
            level_sound_play_now(3, 0, 0);
        }
        mp_menu_select_item_us(self, r, event);
        return 1;
    }
    if (mp_menu_input(self, event) != 0) {
        return 1;
    }
    if (self->close_on_disconnect != 0 && mp_first_card_type_us[0] != 2) {
        self->result = 0x40;
        D_L39_00247A74_00696B10->goto_id = 0x2C;
        return 1;
    }
    if (ASIA_ONLY(event == 6 ||) event == 7) {
        level_sound_play_now(4, 0, 0);
        ok = 0;
        sel = self->sel;
        if (sel == 1) {
            self->result = 1;
            ok = 1;
        } else if (sel == 2) {
            self->result = 2;
            ok = 1;
        } else if (sel == 3) {
            self->result = 4;
            ok = 1;
        } else if (sel == 4) {
            self->result = 8;
            ok = 1;
        } else if (sel == 5) {
            self->result = 0x10;
            ok = 1;
        } else if (sel == 6) {
            self->result = 0x20;
            ok = 1;
        } else if (mp_first_card_type_us[0] != 2) {
            self->result = 0x40;
            ok = 1;
        }
        if (ok) {
            D_001DC1E4_sda->goto_id = 0x2C;
            return 1;
        }
        return 0;
    }
    if (event == 5 && self->button_count >= 2) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_00696B10 */
