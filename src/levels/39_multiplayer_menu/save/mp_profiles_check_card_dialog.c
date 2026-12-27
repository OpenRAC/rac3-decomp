#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/save/mp_profiles_check_card_dialog.h"
#include "structs/ui_types.h"


/* declared by functions of L39_0068B768.c, which this file was cut from */
extern s32 D_001DC3F4_sda;

/* localdecomp:start func_L39_0068B8B0 */
extern s32 card_dialog_state_mp;
extern s32 D_00241440;
__asm__(".extern D_00241440, 16");
__asm__(".extern D_001DC3F4_sda, 4");
extern void gui_slot_release(s32);
extern void game_mode_push_mp(s32, s32, s32, s32, s32);
extern void mp_menu_elements_free(void);

/*
 * Checks how the card dialog ended. Returns 1 if the screen has to go on. Returns 1 if it handled
 * the result, otherwise 0.
 */
s32 mp_profiles_check_card_dialog(MpProfilesLeaveWithConfirmView *menu)
{
    MpProfilesScreenInputView *vtable;
    if (card_dialog_state_mp == 0xB) {
        gui_slot_release(0xA);
        game_mode_push_mp(0x12, 1, 4, 0, 0);
        vtable = menu->vt;
        D_00241440 = 1;
        vtable->fn(menu);
        mp_menu_elements_free();
        return 1;
    }
    if (card_dialog_state_mp == 0x12) {
        gui_slot_release(0xA);
        D_001DC3F4_sda = 1;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_0068B8B0 */
