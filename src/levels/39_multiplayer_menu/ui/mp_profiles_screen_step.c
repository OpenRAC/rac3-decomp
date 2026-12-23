#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_profiles_screen_step.h"

typedef struct { char pad[0xF0]; void (*fn)(void *); } VT;
typedef struct { char pad[0x60]; VT *vt; } Obj;

/* declared by functions of L39_0068B768.c, which this file was cut from */
extern s32 D_001DC3F4_sda;

/* declared by functions of L39_0068B950.c, which this file was cut from */
extern s32 D_001DC3F4_sda;
extern int D_001DC3F4_sda;

/* localdecomp:start func_L39_0068C0E0 */
/*
 * mp_profiles_screen_step: Per-frame step of %s. While a pending-error flag (`mp_profiles_error_pending`) is set
 * it counts down (`mp_profiles_error_exit_timer`) and then asks for screen 24, returning 1. Otherwise it runs the
 * step of the state machine in D_001DC3F4_sda: 0 `mp_profiles_check_card`, 1 `mp_profiles_check_card_state2`, 2
 * `mp_profiles_begin_input`, 3 mp_profiles_screen_input (with the event), 4 `mp_profiles_leave_with_confirm`, 5
 * func_L39_0068BA10, 6 `mp_profiles_leave_for_game_mode`, 7 `mp_profiles_resume_menu_frame`. Returns 1 when the step used the
 * event. The port hooks this function (rac3MpProfilesScreen).
 */
typedef struct { char pad[0x284]; s32 request; } MpScreenRequest;

extern u8 mp_profiles_error_pending;
__asm__(".extern D_00247A34, 16");
extern f32 mp_profiles_error_exit_timer;
__asm__(".extern D_00247A30, 16");
extern MpScreenRequest *mp_menu_manager;

extern void mp_profiles_check_card(Obj *);
extern void mp_profiles_check_card_state2(Obj *);
extern s32 mp_profiles_screen_input(Obj *, s32 *);
extern void mp_profiles_begin_input(void);
extern void func_L39_0068BA10(void);
extern s32 mp_profiles_resume_menu_frame(void);

s32 mp_profiles_screen_step(Obj *menu, s32 event) {
    s32 used;

    if (mp_profiles_error_pending) {
        if (mp_profiles_error_exit_timer <= 0.0f) {
            mp_menu_manager->request = 0x18;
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
        ((void (*)(Obj *))mp_profiles_begin_input)(menu);
        break;
    case 3:
        used = mp_profiles_screen_input(menu, &event);
        break;
    case 4:
        mp_profiles_leave_with_confirm(menu);
        break;
    case 5:
        ((void (*)(Obj *))func_L39_0068BA10)(menu);
        break;
    case 6:
        mp_profiles_leave_for_game_mode(menu);
        break;
    case 7:
        used = ((s32 (*)(Obj *))mp_profiles_resume_menu_frame)(menu);
        break;
    }
    return used;
}
/* localdecomp:end func_L39_0068C0E0 */
