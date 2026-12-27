#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/globals_ui.h"
#include "structs/mp_match.h"

/* localdecomp:start func_L39_006772B8 */
extern struct MpMatchSettings *mp_match_settings_ptr __attribute__((section(".data")));
extern s32 current_level_mp __attribute__((section(".data")));
/* Returns 1 when the match mode is 2 (probably deathmatch) or the level number is 0x2E to 0x31.
   The wrappers after it then use the scoreboard in place of the map screen. Both arguments are
   unused. */
s32 uses_scoreboard_screen_mp(s32 a, s32 b) {
    s32 result = 0;
    if ((mp_match_settings_ptr != 0 && mp_match_settings_ptr->mode == 2) || (u32)(current_level_mp - 0x2E) < 4) {
        result = 1;
    }
    return result;
}
/* localdecomp:end func_L39_006772B8 */
