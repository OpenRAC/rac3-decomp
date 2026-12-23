#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_skill_update_teams.h"

/* localdecomp:start func_L39_006E0298 */
#include "vu0.h"
typedef struct {
    f32 performance[8];
    f32 ratingSpread;
    f32 meanRating;
    f32 meanDeviation;
    f32 playerCount;
    f32 meanScore;
    f32 scoreSpread;
    char pad38[0x6C];
} UpdateTeamsTeam;

typedef struct {
    char pad0[0x120];
    s32 teams[34];
    s32 winner;
    char pad1AC[0x19C];
    UpdateTeamsTeam teamResults[2];
} UpdateTeamsResults;

typedef struct {
    char pad0[0xC];
    s32 localPlayers;
    char pad10[0x78];
    f32 ratings[4];
    f32 deviations[4];
} UpdateTeamsNetwork;

typedef struct {
    char pad0[0x88];
    f32 resultScale[3];
    f32 performanceScale[3];
    f32 bonusScale[3];
    f32 penaltyScale[3];
    f32 winScale[3];
    f32 lossScale[3];
    char padD0[0xC];
    f32 maxDeviation;
    char padE0[4];
    f32 minDeviation;
    f32 deviationStep;
} UpdateTeamsSettings;

extern UpdateTeamsResults mp_results_block;
extern UpdateTeamsNetwork mp_network_state;
extern UpdateTeamsSettings net_rating_settings_006E0298;
__asm__(".extern D_L39_0024A0D4, 16");
extern f32 (*mp_skill_delta_callback)(f32, f32, f32, f32, f32);

/* mp_skill_update_teams: (ratingOut, deviationOut, playerCount, teamCount, slot, memberIndex,
 * mode) Update a two-team rating from the outcome and relative performance. A draw scores one
 * half. Bound the new deviation by the configured limits. */
void mp_skill_update_teams(f32 *ratingOut, f32 *deviationOut, s32 playerCount, s32 teamCount, s32 slot, s32 memberIndex, s32 mode)
{
    s32 team;
    s32 opponent;
    f32 rating, deviation, opponentRating, opponentDeviation, outcome, delta, adjustment, meanScore, scoreSpread, performance, weight, factor, upperBound, lowerBound;

    team = mp_results_block.teams[slot];
    opponent = team == 0;
    rating = mp_network_state.ratings[mode];
    deviation = mp_network_state.deviations[mode];
    opponentRating = mp_results_block.teamResults[opponent].meanRating;
    opponentDeviation = mp_results_block.teamResults[opponent].meanDeviation;
    *ratingOut = rating;
    *deviationOut = deviation;
    outcome = 0.0f;
    if (mp_results_block.winner == mp_results_block.teams[slot]) {
        outcome = 1.0f;
    } else if (mp_results_block.winner == -1) {
        outcome = 0.5f;
    }
    if (opponentDeviation < mp_results_block.teamResults[opponent].ratingSpread) {
        opponentDeviation = mp_results_block.teamResults[opponent].ratingSpread;
    }
    if (net_rating_settings_006E0298.maxDeviation < opponentDeviation) {
        opponentDeviation = net_rating_settings_006E0298.maxDeviation;
    }
    if (opponentDeviation < net_rating_settings_006E0298.minDeviation) {
        opponentDeviation = net_rating_settings_006E0298.minDeviation;
    }
    delta = mp_skill_delta_callback(rating, opponentRating, deviation, opponentDeviation, outcome);

    adjustment = delta * net_rating_settings_006E0298.resultScale[mode];
    if (0.0f < adjustment) {
        adjustment = adjustment * net_rating_settings_006E0298.winScale[mode];
    } else {
        adjustment = adjustment * net_rating_settings_006E0298.lossScale[mode];
    }
    *ratingOut = *ratingOut + adjustment;

    weight = fabs_asm(delta) * net_rating_settings_006E0298.performanceScale[mode];
    meanScore = mp_results_block.teamResults[team].meanScore;
    scoreSpread = mp_results_block.teamResults[team].scoreSpread;
    performance = mp_results_block.teamResults[team].performance[memberIndex];
    lowerBound = meanScore - scoreSpread;
    upperBound = meanScore + scoreSpread;
    factor = 0.5f;
    /* Split-screen players keep the neutral performance factor. */
    if (mp_network_state.localPlayers < 2) {
        if (performance < upperBound) {
            factor = 0.0f;
        } else if (upperBound <= performance && performance <= lowerBound) {
            if (0.0f < lowerBound - upperBound) {
                factor = (performance - upperBound) / (lowerBound - upperBound);
            }
        } else {
            factor = 1.0f;
        }
    }
    factor = factor - 0.5f;
    adjustment = weight * factor;
    if (0.0f < adjustment) {
        adjustment = adjustment * net_rating_settings_006E0298.bonusScale[mode];
    } else {
        adjustment = adjustment * net_rating_settings_006E0298.penaltyScale[mode];
    }
    *ratingOut = *ratingOut + adjustment;

    if (net_rating_settings_006E0298.minDeviation < deviation) {
        *deviationOut = deviation - net_rating_settings_006E0298.deviationStep;
    }
    if (*deviationOut > net_rating_settings_006E0298.maxDeviation) {
        *deviationOut = net_rating_settings_006E0298.maxDeviation;
    }
    if (*deviationOut < net_rating_settings_006E0298.minDeviation) {
        *deviationOut = net_rating_settings_006E0298.minDeviation;
    }
}
/* localdecomp:end func_L39_006E0298 */

/* localdecomp:start func_L39_006E05C0 */
typedef struct {
    s32 ids[8];
    f32 ratings[8];
    f32 deviations[8];
    char pad60[0x8C - 0x60];
    s32 count;
    char pad90[0xA4 - 0x90];
} OpponentRatingRecord;
typedef struct {
    s32 teams[0x1C8 / 4];
    OpponentRatingRecord teamResults[8];
} OpponentRatingRecord6;
extern OpponentRatingRecord6 mp_results_team_view;
extern f32 net_rating_settings[];

/* mp_skill_opponent_rating: (slot) Return the mean opposing rating, giving more weight to
 * opponents with lower deviation. */
f32 mp_skill_opponent_rating(s32 slot) {
    s32 ownTeam = mp_results_team_view.teams[slot];
    f32 weightedSum = 0.0f;
    f32 totalWeight = weightedSum;
    s32 i;

    for (i = 0; i < 8; i++) {
        s32 j;
        if (ownTeam != i) {
            for (j = 0; j < *(&mp_results_team_view.teamResults[i].count); j++) {
                f32 weight = net_rating_settings[0xDC / 4] - (mp_results_team_view.teamResults + i)->deviations[j] + net_rating_settings[0xE4 / 4];
                weightedSum += mp_results_team_view.teamResults[i].ratings[j] * weight;
                totalWeight += weight;
            }
        }
    }
    return weightedSum / totalWeight;
}
/* localdecomp:end func_L39_006E05C0 */

/* localdecomp:start func_L39_006E0688 */
/* mp_skill_opponent_deviation: (slot) Return the mean rating deviation over players outside the
 * selected slot's team. */
f32 mp_skill_opponent_deviation(s32 slot) {
    s32 ownTeam = mp_results_team_view.teams[slot];
    f32 sum = 0.0f;
    s32 total = 0;
    s32 i;
    s32 j;
    OpponentRatingRecord *teams = mp_results_team_view.teamResults;
    for (i = 0; i < 8; i++) {
        if (ownTeam != i) {
            for (j = 0; j < mp_results_team_view.teamResults[i].count; j++) {
                total++;
                sum += teams[i].deviations[j];
            }
        }
    }
    return sum / total;
}
/* localdecomp:end func_L39_006E0688 */
