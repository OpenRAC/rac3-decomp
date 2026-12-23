#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006B7340 (src/levels/39_multiplayer_menu/L39_006B6A80.c) */
extern u8 mp_profile_working_copy_us[];
extern u8 mp_profile_working_copy_us[];
extern s32 mp_profiles_start_state_us;

/* localdecomp:start func_L39_006B4928 */
typedef struct ProfileEditorWidgetMethods {
    char _p0[0xF0];
    void (*fF0)(void *);
} ProfileEditorWidgetMethods;
typedef struct ProfileEditorWidget {
    char _p0[0x60];
    ProfileEditorWidgetMethods *f60;
    char _p1[0x259];
    u8 f2BD;
} ProfileEditorWidget;

extern void gui_slot_release(s32);
extern void game_mode_push_mp(s32, s32, s32, s32, s32);
extern void mp_menu_elements_free(void);
extern void mp_profile_editor_defaults(void *);
extern void mp_profile_editor_transfer_us(void *, s32);
extern s32 mp_first_card_type_us __attribute__((section(".data")));
extern s32 D_L39_00240578;
__asm__(".extern D_L39_00240578, 16");
extern s32 mp_profiles_start_state_us;
__asm__(".extern D_L39_002415C0, 16");
extern s32 D_001DDA04_sda;
extern s32 D_001DDA34_sda;
extern u8 mp_profile_working_copy_us[];

/* Clears a menu object's byte at +0x2BD; when the network state `mp_first_card_type_us` is 2 and D_L39_00240578
 * is 1 it runs the confirm sequence (sound, state 7, callback), otherwise it refreshes the current
 * entry and sets state 3. */
void mp_profile_editor_begin_us(ProfileEditorWidget *arg0) {
    s32 v;
    arg0->f2BD = 0;
    v = mp_first_card_type_us;
    if (v == 2) {
        if (D_L39_00240578 == 1) {
            gui_slot_release(0xA);
            game_mode_push_mp(0x12, 1, 3, 0, 0);
            mp_profiles_start_state_us = 7;
            arg0->f60->fF0(arg0);
            mp_menu_elements_free();
        }
        D_001DDA34_sda = v;
    } else {
        mp_profile_editor_defaults(mp_profile_working_copy_us + D_001DDA04_sda * 0x1F0);
        mp_profile_editor_transfer_us(arg0, 0);
        D_001DDA34_sda = 3;
    }
}
/* localdecomp:end func_L39_006B4928 */
