#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "pvars/shared_hero.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"

/* localdecomp:start func_L39_0061C460 */
/* Returns the word of the moby's pvars, or 0 when there is no moby or it has no pvars. */
s32 moby_owner_word_get_mp(struct Moby *moby) {
    struct ClassL39_0061c460Vars *pvars;

    if ((moby == 0) || (pvars = (moby->pvar), (pvars == 0))) {
        return 0;
    }
    return (pvars->unk_70);
}
/* localdecomp:end func_L39_0061C460 */

/* localdecomp:start func_L39_0061C488 */
typedef s32 (*Fn_00619D10)(void *);
extern Fn_00619D10 *moby_class_interface(void);
/* Calls the first entry of the moby's class interface on it and returns the result; 0 when there
   is no moby. */
s32 mp_player_from_moby(struct Moby *moby) {
    s32 result;
    if (moby) {
        result = moby_class_interface()[0](moby);
    } else {
        result = 0;
    }
    return result;
}
/* localdecomp:end func_L39_0061C488 */

/* localdecomp:start func_L39_0061C4D0 */
extern struct MpHero *mp_player_objects[];
/* Finds the multiplayer player whose moby field is this moby, stores it in `player_out` and its
   UID in the moby's +0x90. Stores 0 in `player_out` when no player has it. */
void mp_player_find_by_moby(struct Moby *moby, struct MpHero **player_out) {
    s32 i;
    for (i = 0; i < 8; i++) {
        struct MpHero *player = mp_player_objects[i];
        if (player != 0 && player->item_moby == moby) {
            *player_out = player;
            moby->guber = player->collector_uid;
            return;
        }
    }
    *player_out = 0;
}
/* localdecomp:end func_L39_0061C4D0 */
