#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* declared by functions of L39_005DED10.c, which this file was cut from */
extern s32 gui_slot_release_mp();
extern s32 gui_screen_init(void *, void *, void *, void *, s32, s32);
extern u8 mp_scoreboard_open;
extern s32 mp_scoreboard_screen_get(s32 idx);

/* localdecomp:start func_L39_005E02F0 */
extern u8 mp_scoreboard_open;
extern s32 gui_slot_release_mp();
/* Stop callback of the multiplayer scoreboard: clears its open flag and releases GUI slot 24. */
void mp_scoreboard_stop(void) {
    mp_scoreboard_open = 0;
    gui_slot_release_mp(24);
}
/* localdecomp:end func_L39_005E02F0 */

/* localdecomp:start func_L39_005E0310 */
extern s32 gui_screen_init(void *, void *, void *, void *, s32, s32);
extern s32 mp_scoreboard_screen_get(s32);
extern void mp_scoreboard_update();

typedef struct { u8 b[16]; } HudWeaponScreens;
extern void mp_scoreboard_start(s32);
extern void mp_scoreboard_stop(void);
extern void mp_scoreboard_update(void);
extern s32 mp_scoreboard_screen_ready_0;
extern s32 mp_scoreboard_screen_ready_1;
extern s32 mp_scoreboard_screen_ready_2;
extern s32 mp_scoreboard_screen_ready_3;
extern s32 mp_scoreboard_screen_record_0[2];
extern s32 mp_scoreboard_screen_record_1[2];
extern s32 mp_scoreboard_screen_record_2[2];
extern s32 mp_scoreboard_screen_record_3[2];
extern HudWeaponScreens mp_scoreboard_screen_table[];
/* Returns the scoreboard screen record of a player, constructing all four on first use. */
s32 mp_scoreboard_screen_get(s32 player) {
    HudWeaponScreens screens;
    if (mp_scoreboard_screen_ready_0 == 0) {
        ((s32 (*)(s32 *, s32, s32, s32, s32, s32))gui_screen_init)(mp_scoreboard_screen_record_0, (s32)mp_scoreboard_start, (s32)mp_scoreboard_stop, (s32)mp_scoreboard_update, 0, 0);
        mp_scoreboard_screen_ready_0 = 1;
    }
    if (mp_scoreboard_screen_ready_1 == 0) {
        ((s32 (*)(s32 *, s32, s32, s32, s32, s32))gui_screen_init)(mp_scoreboard_screen_record_1, (s32)mp_scoreboard_start, (s32)mp_scoreboard_stop, (s32)mp_scoreboard_update, 0, 0);
        mp_scoreboard_screen_ready_1 = 1;
    }
    if (mp_scoreboard_screen_ready_2 == 0) {
        ((s32 (*)(s32 *, s32, s32, s32, s32, s32))gui_screen_init)(mp_scoreboard_screen_record_2, (s32)mp_scoreboard_start, (s32)mp_scoreboard_stop, (s32)mp_scoreboard_update, 0, 0);
        mp_scoreboard_screen_ready_2 = 1;
    }
    if (mp_scoreboard_screen_ready_3 == 0) {
        ((s32 (*)(s32 *, s32, s32, s32, s32, s32))gui_screen_init)(mp_scoreboard_screen_record_3, (s32)mp_scoreboard_start, (s32)mp_scoreboard_stop, (s32)mp_scoreboard_update, 0, 0);
        mp_scoreboard_screen_ready_3 = 1;
    }
    screens = mp_scoreboard_screen_table[0];
    return *(s32 *)(screens.b + (player << 2));
}
/* localdecomp:end func_L39_005E0310 */
