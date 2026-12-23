#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_006DC1D8 */
extern s32 mp_channel_set_filter(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);

/* from rac4-decomp's func_L00_00778C00, renamed */
/* mp_channel_filter_game_chat: (channels) Restrict the list to type 6 game chat channels before
 * automatic selection. */
void mp_channel_filter_game_chat(s32 channels) {
    mp_channel_set_filter(channels, 1, 6, 0, 0, 0);
}
/* localdecomp:end func_L39_006DC1D8 */
