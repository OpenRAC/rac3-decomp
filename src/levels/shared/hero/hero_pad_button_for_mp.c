#include "common.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/globals_movie.h"


/* localdecomp:start func_L39_005C42E8 */
extern struct MpPlayerSettings mp_player_settings;

/* Remaps a button mask for a player whose setting byte is set: X becomes X or L1, L1 becomes L2
   and R1 becomes R2. Other masks are returned unchanged. */
s32 hero_pad_button_for_mp(s32 button_mask, u32 player) {
    if (mp_player_settings.time[player] != 0) {
        switch (button_mask) {
        case 0x40:
            return 0x44;
        case 4:
            return 1;
        case 8:
            return 2;
        }
    }
    return button_mask;
}
/* localdecomp:end func_L39_005C42E8 */
