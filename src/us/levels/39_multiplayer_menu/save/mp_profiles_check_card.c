#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0068B768 (src/levels/39_multiplayer_menu/L39_0068B768.c) */
/* localdecomp:start func_L39_00688B68 */
extern s32 mp_memcard_block_us[];
extern s32 D_001D4CE8_sda_00688B68;
extern s32 D_001DC3D4_sda;
__asm__(".extern D_L39_002415C0, 16");
extern s32 mp_profiles_start_state_us;
extern s32 gui_slot_release(s32);
extern void game_mode_push_mp(s32, s32, s32, s32, s32);
extern void mp_menu_elements_free(void);

typedef void (*Fn_0068B768)(void *);
typedef struct {
    u8 pad0[0x60];
    Fn_0068B768 *vt;
} MpProfilesCardScreenUs;

/* Menu step: reads the mode in `mp_memcard_block_us` and a menu choice, then calls `gui_slot_release` or opens
 * a screen (`game_mode_push_mp`, a virtual call and `mp_menu_elements_free`), and sets the result in
 * D_001DC3D4_sda. */
void mp_profiles_check_card_us(MpProfilesCardScreenUs *a) {
    s32 mode = mp_memcard_block_us[2];
    s32 x;

    if (mode == 2) {
        if (mp_memcard_block_us[4] != 0 || (x = D_001D4CE8_sda_00688B68) == 0x12) {
            gui_slot_release(10);
            D_001DC3D4_sda = 1;
            return;
        }
        if (x == 1) {
            game_mode_push_mp(0x12, 1, 3, 0, 0);
            mp_profiles_start_state_us = x;
            a->vt[60](a);
            mp_menu_elements_free();
            D_001DC3D4_sda = mode;
            return;
        }
    }
    D_001DC3D4_sda = 3;
}
/* localdecomp:end func_L39_00688B68 */
