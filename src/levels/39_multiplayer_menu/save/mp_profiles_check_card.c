#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/save/mp_profiles_check_card.h"


/* localdecomp:start func_L39_0068B768 */
extern s32 mp_memcard_block[];
extern s32 card_dialog_state_mp;
extern s32 D_001DC3F4_sda;
__asm__(".extern D_L39_00241440, 16");
extern s32 mp_menu_entry_mode;
extern s32 gui_slot_release(s32);
extern void game_mode_push_mp(s32, s32, s32, s32, s32);
extern void mp_menu_elements_free(void);

typedef void (*Fn_0068B768)(void *);
typedef struct {
    u8 pad0[0x60];
    Fn_0068B768 *vt;
} MpProfilesScreenWidget;

/*
 * First state of the profile screen: waits for the memory card and opens the card dialog if
 * needed. Otherwise it moves to state 3.
 */
void mp_profiles_check_card(MpProfilesScreenWidget *menu) {
    s32 card_state = mp_memcard_block[2];
    s32 result;

    if (card_state == 2) {
        if (mp_memcard_block[4] != 0 || (result = card_dialog_state_mp) == 0x12) {
            /* Releases GUI slot 10. */
            gui_slot_release(10);
            D_001DC3F4_sda = 1;
            return;
        }
        if (result == 1) {
            game_mode_push_mp(0x12, 1, 3, 0, 0);
            mp_menu_entry_mode = result;
            menu->vt[60](menu);
            mp_menu_elements_free();
            D_001DC3F4_sda = card_state;
            return;
        }
    }
    D_001DC3F4_sda = 3;
}
/* localdecomp:end func_L39_0068B768 */

/* localdecomp:start func_L39_0068B828 */
__asm__(".extern D_L39_00241440, 16");
/*
 * Second state of the profile screen: opens the card dialog when the card asks for it. It always
 * moves the state machine to 2.
 */
void mp_profiles_check_card_state2(MpProfilesScreenWidget *menu) {
    if (mp_memcard_block[2] == 2) {
        game_mode_push_mp(0x12, 1, 3, 0, 0);
        mp_menu_entry_mode = 2;
        menu->vt[60](menu);
        mp_menu_elements_free();
    }
    D_001DC3F4_sda = 2;
}
/* localdecomp:end func_L39_0068B828 */

/* localdecomp:start func_L39_0068B8A0 */

/* Puts the profile screen into the state that waits for input. */
void mp_profiles_begin_input(void) {
    D_001DC3F4_sda = 3;
}
/* localdecomp:end func_L39_0068B8A0 */
