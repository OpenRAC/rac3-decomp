#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/network/mp_rating_penalty_apply.h"
#include "structs/globals_network.h"
#include "structs/mp_hero.h"
#include "structs/mp_match.h"

/* declared by functions of L39_0066F948.c, which this file was cut from */

/* localdecomp:start func_L39_00672248 */
extern struct MpNetworkState mp_network_state;
extern struct MpHero *mp_player_objects[] __attribute__((section(".sdata")));
extern f32 D_001A6A5C[];
extern f32 mp_rating_penalty[];
extern struct MpMatchSettings *mp_match_settings_ptr[] __attribute__((section(".sdata")));
extern void *mp_memset(void *, s32, s32);
extern s32 net_rating_index(s32);
extern void net_request_player_report(void);


/* Decides once per match whether it counts for ratings (at least two players and two teams, with
   other conditions) and, if it does, subtracts a penalty from the rating in advance and requests
   a report, so leaving early keeps the loss. */
void mp_rating_penalty_apply(void) {
    u8 team_seen[8];
    s32 i;
    s32 j;
    s32 players = 0;
    s32 teams = 0;
    s32 locals = 0;

    mp_memset(team_seen, 0, 8);
    mp_network_state.unk_BD = 1;
    for (i = 0; i < 8; i++) {
        if (mp_player_objects[i] != 0) {
            s32 account;
            s32 team;
            if (team_seen[mp_player_objects[i]->team] == 0) {
                team_seen[mp_player_objects[i]->team] = 1;
                teams++;
            }
            players++;
            account = *(s32 *)mp_player_objects[i]->net_data;
            team = mp_player_objects[i]->team;
            if (mp_player_objects[i]->is_local != 0) locals++;
            j = i + 1;
            while (j < 8) {
                if (mp_player_objects[j] != 0 && *(s32 *)mp_player_objects[j]->net_data == account) {
                    if (mp_player_objects[j]->team != team) {
                        mp_network_state.unk_BD = 0;
                        break;
                    }
                }
                j++;
            }
        }
    }
    if (locals >= 2 && D_001A6A5C[0] <= 0.0f) mp_network_state.unk_BD = 0;
    if (mp_network_state.unk_BD == 0 || players < 2 || teams < 2) mp_network_state.unk_BD = 0;
    mp_network_state.unk_BC = 1;
    if (mp_network_state.unk_BD != 0) {
        s32 rating_index = net_rating_index(mp_match_settings_ptr[0]->mode);
        mp_network_state.rating_a[rating_index] -= mp_rating_penalty[0];
        net_request_player_report();
    }
}
/* localdecomp:end func_L39_00672248 */
