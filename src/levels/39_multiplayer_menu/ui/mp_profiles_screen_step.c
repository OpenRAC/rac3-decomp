#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_profiles_screen_step.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"


/* declared by functions of L39_0068B768.c, which this file was cut from */
extern s32 D_001DC3F4_sda;

/* declared by functions of L39_0068B950.c, which this file was cut from */
extern int D_001DC3F4_sda;

/* localdecomp:start func_L39_0068C0E0 */

extern u8 mp_profiles_error_pending;
__asm__(".extern D_00247A34, 16");
extern f32 mp_profiles_error_exit_timer;
__asm__(".extern D_00247A30, 16");
extern struct MpMenuManager *mp_menu_manager;

extern void mp_profiles_check_card(MpProfilesLeaveWithConfirmView *);
extern void mp_profiles_check_card_state2(MpProfilesLeaveWithConfirmView *);
extern s32 mp_profiles_screen_input(MpProfilesLeaveWithConfirmView *, s32 *);
extern void mp_profiles_begin_input(void);
extern void func_L39_0068BA10(void);
extern s32 mp_profiles_resume_menu_frame(void);

/*
 * Runs the state of the profile screen, then its input. Returns 1 if the event was used. Per-frame
 * step of %s.
 */
s32 mp_profiles_screen_step(MpProfilesLeaveWithConfirmView *menu, s32 event) {
    s32 used;

    if (mp_profiles_error_pending) {
        if (mp_profiles_error_exit_timer <= 0.0f) {
            mp_menu_manager->goto_id = 0x18;
        }
        return 1;
    }
    used = 0;
    switch (D_001DC3F4_sda) {
    case 0:
        mp_profiles_check_card(menu);
        break;
    case 1:
        mp_profiles_check_card_state2(menu);
        break;
    case 2:
        ((void (*)(MpProfilesLeaveWithConfirmView *))mp_profiles_begin_input)(menu);
        break;
    case 3:
        used = mp_profiles_screen_input(menu, &event);
        break;
    case 4:
        mp_profiles_leave_with_confirm(menu);
        break;
    case 5:
        ((void (*)(MpProfilesLeaveWithConfirmView *))func_L39_0068BA10)(menu);
        break;
    case 6:
        mp_profiles_leave_for_game_mode(menu);
        break;
    case 7:
        used = ((s32 (*)(MpProfilesLeaveWithConfirmView *))mp_profiles_resume_menu_frame)(menu);
        break;
    }
    return used;
}
/* localdecomp:end func_L39_0068C0E0 */
