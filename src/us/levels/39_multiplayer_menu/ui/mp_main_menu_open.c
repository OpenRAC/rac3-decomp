#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_ui.h"
#include "structs/hero.h"
#include "structs/globals_network.h"

/* localdecomp:start func_L39_006AE070 */
typedef struct S_006B09C0_Obj S_006B09C0_Obj;
typedef struct S_006B09C0_VT {
    u8 pad0[0x1C];
    void (*unk_1C)(S_006B09C0_Obj *, s32, s32);
    u8 pad20[0x44 - 0x20];
    void (*unk_44)(S_006B09C0_Obj *, s32, f32, f32);
    void (*unk_48)(S_006B09C0_Obj *, s32, s32);
    void (*unk_4C)(S_006B09C0_Obj *, s32, s32);
    u8 pad50[0xB8 - 0x50];
    void (*unk_B8)(S_006B09C0_Obj *, s32);
} S_006B09C0_VT;
struct S_006B09C0_Obj {
    u8 pad[0x60];
    S_006B09C0_VT *vt;
};

typedef struct S_006B09C0_This {
    u8 pad0[0x110];
    S_006B09C0_Obj *items[4];
    S_006B09C0_Obj *description;
    u8 pad124[0x2A8 - 0x124];
    u8 old;
    u8 pad2A9[3];
    s32 display_state;
} S_006B09C0_This;

__asm__(".extern D_L39_00247A74_006AE070, 16");
extern struct MpMenuManager *D_L39_00247A74_006AE070;
extern struct MpNetworkState mp_network_state_us;
extern s32 mp_menu_frame_elements_us[];
s32 mp_menu_slot_push(s32);
void mp_menu_frame_reset(s32);
void mp_menu_row_bars_set(void *, s32, s32, f32, f32, f32, f32, s32);
void mp_menu_highlight_set(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32);
void mp_menu_status_line_hide(void *);
void mp_menu_enter(void *);
s32 gui_model_set_frame(s32, f32);
s32 text_get_us(s32);
void mp_menu_select_item_us(void *, s32, s32);

/* Updates a menu page through its objects' virtual calls: handles pad input and selection among up
 * to four child objects, plays sounds and sets texts. */
void mp_main_menu_open_us(S_006B09C0_This *this)
{
    s32 i;
    struct MpMenuManager *g = D_L39_00247A74_006AE070;
    u8 old = g->idle_disabled;

    g->idle_disabled = 1;
    this->display_state = 0;
    this->old = old;
    mp_menu_slot_push(0x380000);
    mp_menu_frame_reset(1);
    mp_menu_row_bars_set(this, 0, 3, 0.501f, 0.4257500171661377f, 0.07825002074241638f, 0.432f, 0x332299DE);
    mp_menu_highlight_set(this, 0, 3, 3, 1.5f, 1.5f, 0.432f, 0.057f, 0.057f, 0.1f);
    mp_menu_status_line_hide(this);
    mp_menu_enter(this);
    gui_model_set_frame(mp_menu_frame_elements_us[0], 0.5f);
    gui_model_set_frame(mp_menu_frame_elements_us[1], 0.5f);
    gui_model_set_frame(mp_menu_frame_elements_us[2], 0.5f);
    gui_model_set_frame(mp_menu_frame_elements_us[3], 0.5f);
    for (i = 0; i < 4; i++) {
        this->items[i]->vt->unk_4C(this->items[i], 0x40, 1);
        this->items[i]->vt->unk_44(this->items[i], 1, 0.432f, 0.0f);
    }
    if (mp_network_state_us.network_flag != 0) {
        this->description->vt->unk_1C(this->description, 0, 0);
    } else {
        this->description->vt->unk_1C(this->description, 1, 0);
        this->description->vt->unk_B8(this->description, text_get_us(0x1A5F));
        this->description->vt->unk_48(this->description, 3, 3);
    }
    if (mp_network_state_us.network_flag == 0) {
        this->items[0]->vt->unk_1C(this->items[0], 2, 0);
        mp_menu_select_item_us(this, 1, 0);
    } else {
        mp_menu_select_item_us(this, 0, 0);
    }
#ifdef VERSION_KR
    mp_network_state_us.state = 2;
    mp_network_state_us.flags = mp_network_state_us.time = 0;
#endif
}
/* localdecomp:end func_L39_006AE070 */
