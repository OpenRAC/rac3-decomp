#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0068B828 (src/levels/39_multiplayer_menu/L39_0068B768.c) */
/* localdecomp:start func_L39_00688C28 */
typedef void (*Fn_00688C28)(void *);
typedef struct {
    u8 pad0[0x60];
    Fn_00688C28 *vt;
} MpProfilesStepScreenUs;

extern void game_mode_push_mp(s32, s32, s32, s32, s32);
extern void mp_menu_elements_free(void);
extern s32 mp_first_card_type_us __attribute__((section(".data")));
extern s32 mp_profiles_start_state_us;
__asm__(".extern D_L39_002415C0, 16");
extern s32 D_001DC3D4_sda;

/* When the global mode `mp_first_card_type_us` is 2, calls `game_mode_push_mp` with 0x12, stores the mode, calls
 * the object's virtual method 60 and `mp_menu_elements_free`; always sets D_001DC3D4_sda to 2. */
void mp_profiles_check_card_state2_us(MpProfilesStepScreenUs *a) {
    s32 mode = mp_first_card_type_us;

    if (mode == 2) {
        game_mode_push_mp(0x12, 1, 3, 0, 0);
        mp_profiles_start_state_us = mode;
        a->vt[60](a);
        mp_menu_elements_free();
    }
    D_001DC3D4_sda = 2;
}
/* localdecomp:end func_L39_00688C28 */
