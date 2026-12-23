#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005DEBD0 */
extern u8 mp_splitscreen_filler_open;
extern s32 mp_splitscreen_filler_frames;
extern s32 *mp_local_player_count[];
extern void gui_context_select(s32);
extern s32 gui_element_set_flags(s32, s32, s32);

/* Shows the split-screen filler pictures used with two players (the first two of the three) and
   records the frame count passed in. */
void mp_splitscreen_filler_show_2p(s32 frames) {
    if (mp_splitscreen_filler_open) {
        gui_context_select((*mp_local_player_count[0] < 2) ? 0 : 4);
        mp_splitscreen_filler_frames = frames;
        gui_element_set_flags(0x80000, 1, 1);
        gui_element_set_flags(0x80001, 1, 1);
        gui_element_set_flags(0x80002, 1, 1);
        gui_element_set_flags(0x80003, 1, 0);
    }
}
/* localdecomp:end func_L39_005DEBD0 */

/* localdecomp:start func_L39_005DEC68 */
extern u8 mp_splitscreen_filler_open;
extern s32 mp_splitscreen_filler_frames;
extern s32 *mp_local_player_count[];
extern void gui_context_select(s32);
extern s32 gui_element_set_flags(s32, s32, s32);

/* Shows the split-screen filler pictures used with three players (the first and third) and
   records the frame count passed in. */
void mp_splitscreen_filler_show_3p(s32 frames) {
    if (mp_splitscreen_filler_open) {
        gui_context_select((*mp_local_player_count[0] < 2) ? 0 : 4);
        mp_splitscreen_filler_frames = frames;
        gui_element_set_flags(0x80000, 1, 1);
        gui_element_set_flags(0x80001, 1, 0);
        gui_element_set_flags(0x80002, 1, 0);
        gui_element_set_flags(0x80003, 1, 1);
    }
}
/* localdecomp:end func_L39_005DEC68 */
