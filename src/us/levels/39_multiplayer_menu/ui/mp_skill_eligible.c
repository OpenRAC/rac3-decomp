#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L39_006DD6C0 */
extern u8 mp_rating_eligible_flag_us[];
extern u8 net_rating_settings_us[];

/* Returns 1 when multiplayer mode is on, arg0 and arg1 are both at least 2, a global stat at 0x110
 * is above 0 and, if arg2 is at least 2, the stat at 0x10C is too; else 0. */
s32 mp_skill_eligible_us(s32 player_count, s32 team_count, s32 local_players) {
    s32 temp_a3 = 0;
    struct NetRatingSettings *p;

    if (mp_rating_eligible_flag_us[0] != 0) {
        if (player_count >= 2) {
            temp_a3 = team_count >= 2;
        }
    }
    team_count = temp_a3;
    if (team_count != 0) {
        p = (struct NetRatingSettings *)net_rating_settings_us;
        if (p->unk_110 <= 0.0f) {
            team_count = 0;
        } else if (local_players >= 2) {
            if (p->unk_10C <= 0.0f) {
                team_count = 0;
            }
        }
    }
    return team_count;
}
/* localdecomp:end func_L39_006DD6C0 */
