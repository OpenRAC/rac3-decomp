#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_network.h"
#include "structs/mp_hero.h"
#include "structs/ui_types.h"

/* localdecomp:start func_L39_0066F8F8 */
extern struct MpNetworkState mp_network_state_us;
extern struct MpHero *mp_player_objects_us[] __attribute__((section(".sdata")));
extern f32 D_001A6BDC[];
extern f32 mp_rating_penalty_us[];
extern u8 *D_L39_002417C0_0066F8F8[] __attribute__((section(".sdata")));
extern void *mp_memset_us(void *, s32, s32);
extern s32 net_rating_index_us(s32);
extern void net_request_player_report_us(void);


/* Decides once per match whether it counts for ratings (at least two players and two teams, with
   other conditions) and, if it does, subtracts a penalty from the rating in advance and requests
   a report, so leaving early keeps the loss. */
void mp_rating_penalty_apply_us(void) {
    u8 seen[8];
    s32 i;
    s32 j;
    s32 n = 0;
    s32 teams = 0;
    s32 k = 0;

    mp_memset_us(seen, 0, 8);
    mp_network_state_us.unk_BD = 1;
    for (i = 0; i < 8; i++) {
        if (mp_player_objects_us[i] != 0) {
            s32 first;
            s32 second;
            if (seen[mp_player_objects_us[i]->team] == 0) {
                seen[mp_player_objects_us[i]->team] = 1;
                teams++;
            }
            n++;
            first = *(s32 *)mp_player_objects_us[i]->net_data;
            second = mp_player_objects_us[i]->team;
            if (mp_player_objects_us[i]->is_local != 0) k++;
            j = i + 1;
            while (j < 8) {
                if (mp_player_objects_us[j] != 0 && *(s32 *)mp_player_objects_us[j]->net_data == first) {
                    if (mp_player_objects_us[j]->team != second) {
                        mp_network_state_us.unk_BD = 0;
                        break;
                    }
                }
                j++;
            }
        }
    }
    if (k >= 2 && D_001A6BDC[0] <= 0.0f) mp_network_state_us.unk_BD = 0;
    if (mp_network_state_us.unk_BD == 0 || n < 2 || teams < 2) mp_network_state_us.unk_BD = 0;
    mp_network_state_us.unk_BC = 1;
    if (mp_network_state_us.unk_BD != 0) {
        s32 r = net_rating_index_us(((DataView2View2View2View2 *)D_L39_002417C0_0066F8F8[0])->unk_180);
        mp_network_state_us.rating_a[r] -= mp_rating_penalty_us[0];
        net_request_player_report_us();
    }
}
/* localdecomp:end func_L39_0066F8F8 */
