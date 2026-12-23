#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005D9710 */
extern u8 mp_match_hud_open_flag;
extern s32 gui_slot_release_mp();
/* Closes the match HUD: clears its open flag and releases GUI slot 25. */
void mp_match_hud_close(void) {
    mp_match_hud_open_flag = 0;
    gui_slot_release_mp(25);
}
/* localdecomp:end func_L39_005D9710 */

/* localdecomp:start func_L39_005D9730 */
extern s32 gui_screen_init(s32 *, s32, s32, s32, s32, s32);
extern void mp_match_hud_open();
extern void mp_match_hud_close(void);
extern void mp_match_hud_update();
extern s32 mp_match_hud_screen_record[2];
extern s32 mp_match_hud_screen_ready;

/* Returns the match HUD's screen record, setting up its open, close and update callbacks on
   first use. */
s32 mp_match_hud_screen(s32 idx)
{
    s32 *list[1];

    if (mp_match_hud_screen_ready == 0) {
        gui_screen_init(mp_match_hud_screen_record, (s32)mp_match_hud_open, (s32)mp_match_hud_close, (s32)mp_match_hud_update, 0, 0);
        mp_match_hud_screen_ready = 1;
    }
    list[0] = mp_match_hud_screen_record;
    return (s32)list[idx];
}
/* localdecomp:end func_L39_005D9730 */
