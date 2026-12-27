#include "common.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/globals_gameplay.h"
#include "structs/mp_match.h"

/* localdecomp:start func_L40_00422608 */
extern struct MpMatchSettings *mp_match_settings_l40;

typedef struct {
    /* 0x00 */ u8 pad_00[0x8C];
    /* 0x8C */ s32 filter;
} MobyEnabledInGameModeVarsView;


/*
 * Tells whether a map object is used in the current game mode. pVar +0x8C is its mode filter: 0
 * always, 1 to 3 only when the game mode word (`mp_match_settings_l40` +0x180) is 0 to 2.
 * @param a0 the moby.
 * @return 1 when enabled.
 */
s32 moby_enabled_in_game_mode(struct Moby *moby) {
    s32 filter = ((MobyEnabledInGameModeVarsView *)moby->pvar)->filter;
    s32 enabled = 0;

    if (filter == 0 || (filter == 1 && mp_match_settings_l40->mode == 0)
        || (filter == 2 && mp_match_settings_l40->mode == 1)
        || (filter == 3 && mp_match_settings_l40->mode == 2)) {
        enabled = 1;
    }
    return enabled;
}
/* localdecomp:end func_L40_00422608 */
