#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0061C460 */
/* Returns the word at +0x70 of the moby's pvars, or 0 when there is no moby or it has no pvars. */
s32 func_L39_0061C460(void *moby) {
    void *pvars;

    if ((moby == 0) || (pvars = (*(void **)((u8 *)moby + 0x68)), (pvars == 0))) {
        return 0;
    }
    return (*(s32 *)((u8 *)pvars + 0x70));
}
/* localdecomp:end func_L39_0061C460 */

/* localdecomp:start func_L39_0061C488 */
typedef s32 (*Fn_00619D10)(void *);
extern Fn_00619D10 *moby_class_interface(void);
/* Calls the first entry of the moby's class interface on it and returns the result; 0 when there
   is no moby. */
s32 mp_player_from_moby(void *moby) {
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
typedef struct { s32 w0; u8 pad[0x44C]; void *owner; } MpPlayerObject;
typedef struct { u8 pad[0x90]; s32 w90; } MpPlayerOwnedMoby;
extern MpPlayerObject *mp_player_objects[];
/* Finds the multiplayer player whose moby field is this moby, stores it in `player_out` and its
   UID in the moby's +0x90. Stores 0 in `player_out` when no player has it. */
void mp_player_find_by_moby(MpPlayerOwnedMoby *moby, MpPlayerObject **player_out) {
    s32 i;
    for (i = 0; i < 8; i++) {
        MpPlayerObject *player = mp_player_objects[i];
        if (player != 0 && player->owner == moby) {
            *player_out = player;
            moby->w90 = player->w0;
            return;
        }
    }
    *player_out = 0;
}
/* localdecomp:end func_L39_0061C4D0 */
