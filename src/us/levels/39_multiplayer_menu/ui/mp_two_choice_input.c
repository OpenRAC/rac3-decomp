#include "common.h"
#include "version.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/ui_types.h"
#include "structs/mp_widgets.h"

/* localdecomp:start func_L39_0069C140 */
__asm__(".extern D_L39_00247A74_0069C140, 16");
extern u8 *D_L39_00247A74_0069C140;
extern s32 mp_first_card_type_us[];
extern f32 D_001DCCAC_sda_0069C140;
extern f32 D_001DCC88_sda;
void mp_profile_editor_set_preview_clip(s32 a, s32 b, s32 c, s32 d, s32 e);
s32 level_sound_play_now(s32, s32, s32);
s32 mp_menu_input(void *, s32);
void mp_menu_highlight_move(void *, s32, s32, s32, f32, f32);


typedef struct MpTwoChoiceScreen {
    u8 pad0[0x110];
    struct MpWidget *objs[0x60];
    s32 focus;
    u8 pad294[0x14];
    s32 result;
    u8 monitor_card;
} MpTwoChoiceScreen;


/* Menu item handler: calls `mp_profile_editor_set_preview_clip`, sets a selection and menu state 0x2C for arg1 == 7,
 * handles other results through `mp_menu_input`, and otherwise updates the selected object's
 * display with `mp_menu_highlight_move`. */
s32 mp_two_choice_input_us(MpTwoChoiceScreen *p, s32 event) {
    s32 a;
    f32 b;
    s32 idx;
    s32 sel;

    mp_profile_editor_set_preview_clip(1, 0, 0x190, 0, 0x82);
    if (event == 7 KOREA_ONLY(|| event == 6)) {
        p->result = p->focus;
        ((DataView2View2View2View2 *)D_L39_00247A74_0069C140)->unk_284 = 0x2C;
        return 1;
    }
    if ((u32)(event - 3) < 2) {
        level_sound_play_now(3, 0, 0);
    }
    if (mp_menu_input(p, event)) {
        return 1;
    }
    if (p->monitor_card && mp_first_card_type_us[0] != 2) {
        p->result = 3;
        ((DataView2View2View2View2 *)D_L39_00247A74_0069C140)->unk_284 = 0x2C;
        return 1;
    }
    idx = p->focus;
    if (idx >= 0) {
        struct MpWidget *o = p->objs[idx];
        o->vtable->get_position(o, &a, &b);
        sel = p->focus == 0 ? 2 : 0;
        if (p->focus == 1) {
            sel |= 1;
        }
        mp_menu_highlight_move(p, sel, 3, 3, D_001DCC88_sda, b + D_001DCCAC_sda_0069C140);
    }
    return 0;
}
/* localdecomp:end func_L39_0069C140 */
