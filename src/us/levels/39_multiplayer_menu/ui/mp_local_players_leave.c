#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006AEF70 (src/levels/39_multiplayer_menu/L39_006AEF70.c) */
extern s32 *mp_local_player_count_us;
extern u8 *func_00381FF0(s32);

/* localdecomp:start func_L39_006AC620 */
__asm__(".extern D_L39_00247A74_006AC620, 16");
extern s32 *D_L39_00247A74_006AC620;
extern s32 *D_001DC1E4_sda;
extern s32 *mp_local_player_count_us;
extern u8 D_L39_00248CD8[];
extern s32 mp_menu_message_box(s32 *, u8 *, u8 *, s32, s32, f32);
extern void func_00196128(void);
extern void func_00199190(void);
extern s32 music_play_random_mp(s32, s32, s32);

/* Closes a menu dialog: optionally asks a yes/no prompt first (returns 0 if declined), runs two
 * cleanup calls, sets a global flag, optionally shows a second message by id arg3, sets a state
 * 0x15 and returns 1. */
s32 mp_local_players_leave_us(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg2 != 0) {
        s32 *m = D_L39_00247A74_006AC620;
        u8 *b = D_L39_00248CD8;
        u8 *t = func_00381FF0(0x1643);

        if (mp_menu_message_box(m, b, t, 3, 0, 0.6f) != 1) {
            return 0;
        }
    }
    func_00196128();
    func_00199190();
    *mp_local_player_count_us = 1;
    if (arg3 >= 0) {
        s32 *m = D_001DC1E4_sda;
        u8 *b = D_L39_00248CD8;
        u8 *t = func_00381FF0(arg3);

        mp_menu_message_box(m, b, t, 4, 0, 0.6f);
    }
    D_L39_00247A74_006AC620[0x284 / 4] = 0x15;
    music_play_random_mp(0, 0, 0x400);
    return 1;
}
/* localdecomp:end func_L39_006AC620 */
