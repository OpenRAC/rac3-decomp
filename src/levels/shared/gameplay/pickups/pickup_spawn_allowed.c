#include "common.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/pickups/pickup_spawn_allowed.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"
#include "structs/mp_match.h"

/* localdecomp:start func_L40_003D5710 */

typedef struct {
    u8 pad0[0xC];
    s32 mode;
} S_003D5710_V;

extern struct MpMatchSettings *mp_match_settings_l40;

/*
 * Whether a pickup moby may exist in this match: its pVar +0xC (struct S_003D5710_V) is a mode
 * code, 0 = always, 1..3 = only when the staging roster field `mp_staging_match_settings` +0x180
 * equals mode-1 (a game setting). Returns 1 to keep it.
 * @param moby the pickup moby (pVar)
 * @return 1 when allowed.
 */
s32 pickup_spawn_allowed(struct Moby *moby) {
    s32 mode = ((S_003D5710_V *)moby->pvar)->mode;

    return mode == 0 || (mode == 1 && mp_match_settings_l40->mode == 0) || (mode == 2 && mp_match_settings_l40->mode == 1) || (mode == 3 && mp_match_settings_l40->mode == 2);
}
/* localdecomp:end func_L40_003D5710 */

/* localdecomp:start func_L46_0041C860 */
typedef struct {
    u8 pad0[0x8C];
    s32 mode;
} S_0041C860_V;

/*
 * The level 46 copy of pickup_spawn_allowed (`pickup_spawn_allowed`), reading the mode code at
 * pVar +0x8C instead of +0xC.
 * @param moby the pickup moby
 * @return 1 when allowed.
 */
s32 pickup_spawn_allowed_l46(struct Moby *moby) {
    s32 mode = ((S_0041C860_V *)moby->pvar)->mode;

    return mode == 0 || (mode == 1 && mp_match_settings_l40->mode == 0) || (mode == 2 && mp_match_settings_l40->mode == 1) || (mode == 3 && mp_match_settings_l40->mode == 2);
}
/* localdecomp:end func_L46_0041C860 */
