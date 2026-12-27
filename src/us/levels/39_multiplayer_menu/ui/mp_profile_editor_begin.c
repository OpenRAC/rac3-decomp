#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

extern u8 mp_profile_working_copy_us[];
extern s32 mp_profiles_start_state_us;

/* localdecomp:start func_L39_006B4928 */
typedef struct ProfileEditorWidgetMethods {
    char _p0[0xF0];
    void (*unk_F0)(void *);
} ProfileEditorWidgetMethods;
typedef struct ProfileEditorWidget {
    char _p0[0x60];
    ProfileEditorWidgetMethods *unk_60;
    char _p1[0x259];
    u8 unk_2BD;
} ProfileEditorWidget;

extern void gui_slot_release(s32);
extern void game_mode_push_mp(s32, s32, s32, s32, s32);
extern void mp_menu_elements_free(void);
extern void mp_profile_editor_defaults(void *);
extern void mp_profile_editor_transfer_us(void *, s32);
extern s32 mp_first_card_type_us __attribute__((section(".data")));
extern s32 D_L39_00240578;
__asm__(".extern D_L39_00240578, 16");
__asm__(".extern D_L39_002415C0, 16");
extern s32 D_001DDA04_sda;
extern s32 D_001DDA34_sda;

/*
 * Clears a menu object's byte; when the network state `mp_first_card_type_us` is 2 and
 * D_L39_00240578 is 1 it runs the confirm sequence (sound, state 7, callback), otherwise it
 * refreshes the current entry and sets state 3.
 */
void mp_profile_editor_begin_us(ProfileEditorWidget *screen) {
    s32 v;
    screen->unk_2BD = 0;
    v = mp_first_card_type_us;
    if (v == 2) {
        if (D_L39_00240578 == 1) {
            gui_slot_release(0xA);
            game_mode_push_mp(0x12, 1, 3, 0, 0);
            mp_profiles_start_state_us = 7;
            screen->unk_60->unk_F0(screen);
            mp_menu_elements_free();
        }
        D_001DDA34_sda = v;
    } else {
        mp_profile_editor_defaults(mp_profile_working_copy_us + D_001DDA04_sda * 0x1F0);
        mp_profile_editor_transfer_us(screen, 0);
        D_001DDA34_sda = 3;
    }
}
/* localdecomp:end func_L39_006B4928 */
