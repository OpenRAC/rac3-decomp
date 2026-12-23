#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/system/mp_skill_team_callback.h"

/* declared by functions of L39_006DC228.c, which this file was cut from */
extern u8 mp_network_state[];
extern void *mp_lobby_context;
extern s32 mp_ladder_read_stats(s32, s32, s32, s32 *);
extern void mp_ladder_write_stats(s32, s32, s32 *);
typedef struct {
    s32 ids[8];
    f32 a[8];
    f32 b[8];
    char pad[0x8C - 0x60];
    s32 count;
    char pad2[0xA4 - 0x90];
} S_006E0150_Ent;
typedef struct {
    char pad[0x100];
    s32 active[8];
    char pad2[0x2E8 - 0x120];
    S_006E0150_Ent ent[8];
} MpSkillMatchResult;
extern MpSkillMatchResult mp_results_block;

/* localdecomp:start func_L39_006E0B18 */
extern void mp_skill_update_teams();
 
/* mp_skill_team_callback: Forward the rating callback to the two-team calculation. The matched
 * wrapper leaves its arguments implicit. */
void mp_skill_team_callback(void) {
    mp_skill_update_teams();
}
/* localdecomp:end func_L39_006E0B18 */

/* localdecomp:start func_L39_006E0B38 */
typedef struct {
    char _p0[0xC];
    s32 localPlayers;
    char _p10[0x88 - 0x10];
    f32 ratings[3];
    f32 meanRating;
    f32 deviations[3];
    f32 meanDeviation;
    char _pA8[0x170 - 0xA8];
    s32 offline;
} FinishMatchRecord;
typedef struct {
    char _p0[0x30];
    s32 *account;
    char _p34[0x44 - 0x34];
    s32 stats;
} FinishMatchLobby;

s32 net_rating_index(s32);
void net_upload_career_stats(f32 *, s32);
f32 mp_skill_mean(s32, f32 *);
void mp_skill_update_player(s32 *, s32, f32);
void mp_skill_send_summary(void);
void mp_skill_summarize_teams(void);
extern s32 mp_results_game_mode __attribute__((section(".data")));
extern f32 mp_match_summary_enabled __attribute__((section(".data")));
typedef void (*F_006E0B38)(f32 *, f32 *, s32, s32, s32, s32, s32);
extern F_006E0B38 mp_skill_update_methods[2];

/* mp_skill_finish_match: Skip offline or ineligible matches. Update this mode and the
 * three-mode averages, publish player stats and optionally send the match summary. */
void mp_skill_finish_match(void) {
    s32 stats[100];
    s32 playerCount;
    s32 teamCount;
    s32 localSlot;
    s32 memberIndex;
    f32 rating;
    f32 deviation;
    FinishMatchRecord *network;
    FinishMatchLobby *lobby;
    s32 localPlayers;
    s32 mode;
    s32 ladder;

    network = (FinishMatchRecord *)mp_network_state;
    localPlayers = network->localPlayers;
    playerCount = 0;
    teamCount = 0;
    localSlot = -1;
    memberIndex = -1;

    mode = net_rating_index(mp_results_game_mode);
    if (network->offline != 0) {
        return;
    }
    mp_skill_count_players(&playerCount, &teamCount, &localSlot, &memberIndex);
    if (mp_skill_eligible(playerCount, teamCount, localPlayers) == 0) {
        return;
    }
    lobby = mp_lobby_context;
    ladder = lobby->stats;
    if (mp_ladder_read_stats(ladder, *lobby->account, 0, stats) == 0) {
        return;
    }
    /* The per-mode calculation uses team averages and score spread. */
    mp_skill_summarize_teams();
    mp_skill_update_methods[mode](&rating, &deviation, playerCount, teamCount, localSlot, memberIndex, mode);
    network->ratings[mode] = rating;
    network->deviations[mode] = deviation;
    /* Index three stores the mean of the three mode ratings. */
    network->meanRating = mp_skill_mean(3, network->ratings);
    network->meanDeviation = mp_skill_mean(3, network->deviations);
    mp_skill_update_player(stats, localSlot, rating);
    net_upload_career_stats(network->ratings, 1);
    ((s32 (*)(s32, s32, s32 *))mp_ladder_write_stats)(ladder, 0, stats);
    if (mp_match_summary_enabled > 0.0f) {
        mp_skill_send_summary();
    }
}
/* localdecomp:end func_L39_006E0B38 */
