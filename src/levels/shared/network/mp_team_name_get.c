#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0066C7D8 */
extern s32 mp_team_name_text_ids[2];
extern void text_get(s32);

/* Looks up, with text_get, the i-th entry of the text number table at `mp_team_name_text_ids`, probably
   the team color names. */
void mp_team_name_get(s32 team) {
    text_get(mp_team_name_text_ids[team]);
}
/* localdecomp:end func_L39_0066C7D8 */
