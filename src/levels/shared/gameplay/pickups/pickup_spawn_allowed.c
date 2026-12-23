#include "common.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/pickups/pickup_spawn_allowed.h"

/* localdecomp:start func_L40_003D5710 */
typedef struct {
    u8 pad0[0x180];
    s32 x180;
} S_003D5710_G;

typedef struct {
    u8 pad0[0xC];
    s32 xC;
} S_003D5710_V;

extern S_003D5710_G *mp_match_settings_l40;

/* pickup_spawn_allowed: whether a pickup moby may exist in this match: its pVar +0xC (struct S_003D5710_V) is a mode code, 0 = always, 1..3 = only when the
 * staging roster field `mp_staging_match_roster` +0x180 equals mode-1 (a game setting). Returns 1 to keep it.
 * @param moby the pickup moby (pVar at +0x68)
 * @return 1 when allowed */
s32 pickup_spawn_allowed(u8 *moby) {
    s32 mode = (*(S_003D5710_V **)(moby + 0x68))->xC;

    return mode == 0 || (mode == 1 && mp_match_settings_l40->x180 == 0) || (mode == 2 && mp_match_settings_l40->x180 == 1) || (mode == 3 && mp_match_settings_l40->x180 == 2);
}
/* localdecomp:end func_L40_003D5710 */

/* localdecomp:start func_L46_0041C860 */
typedef struct {
    u8 pad0[0x8C];
    s32 x8C;
} S_0041C860_V;

/* `mp_match_settings_l40`: the file's declaration (S_003D5710_G *, field at 0x180) */
/* pickup_spawn_allowed_l46: the level 46 copy of pickup_spawn_allowed (`pickup_spawn_allowed`), reading the mode code at pVar +0x8C instead of +0xC.
 * @param moby the pickup moby
 * @return 1 when allowed */
s32 pickup_spawn_allowed_l46(u8 *moby) {
    s32 mode = (*(S_0041C860_V **)(moby + 0x68))->x8C;

    return mode == 0 || (mode == 1 && mp_match_settings_l40->x180 == 0) || (mode == 2 && mp_match_settings_l40->x180 == 1) || (mode == 3 && mp_match_settings_l40->x180 == 2);
}
/* localdecomp:end func_L46_0041C860 */
