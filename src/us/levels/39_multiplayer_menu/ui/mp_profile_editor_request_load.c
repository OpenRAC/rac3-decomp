#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006B7410 (src/levels/39_multiplayer_menu/L39_006B6A80.c) */
extern s32 mp_profiles_start_state_us;
extern void gui_slot_release(s32);
extern void game_mode_push_mp(s32, s32, s32, s32, s32);
extern void mp_menu_elements_free(void);
extern s32 mp_profiles_start_state_us;
extern s32 D_001DDA34_sda;

/* localdecomp:start func_L39_006B49F8 */
typedef struct ProfileEditorWidgetMethods3 {
    char _p0[0xF0];
    void (*fF0)(void *);
} ProfileEditorWidgetMethods3;
typedef struct ProfileEditorWidget4 {
    char _p0[0x60];
    ProfileEditorWidgetMethods3 *f60;
} ProfileEditorWidget4;

extern void gui_slot_release(s32);
extern void game_mode_push_mp(s32, s32, s32, s32, s32);
extern void mp_menu_elements_free(void);
extern s32 mp_first_card_type_us __attribute__((section(".data")));
extern s32 mp_profiles_start_state_us;
__asm__(".extern D_L39_002415C0, 16");
extern s32 D_001DDA34_sda;

/* When `mp_first_card_type_us` equals 2 it calls `gui_slot_release`(0xA), `game_mode_push_mp`(0x12, 1, 3, 0, 0),
 * sets `mp_profiles_start_state_us` to 7, calls the object's callback at +0xF0 and `mp_menu_elements_free`; always sets
 * D_001DDA34_sda to 2. */
void mp_profile_editor_request_load_us(ProfileEditorWidget4 *arg0) {
    if (mp_first_card_type_us == 2) {
        gui_slot_release(0xA);
        game_mode_push_mp(0x12, 1, 3, 0, 0);
        mp_profiles_start_state_us = 7;
        arg0->f60->fF0(arg0);
        mp_menu_elements_free();
    }
    D_001DDA34_sda = 2;
}
/* localdecomp:end func_L39_006B49F8 */
