#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

extern u8 mp_network_state_us[];
extern void *D_001E1FD0_sda;
extern s32 mp_ladder_read_stats_us(s32, s32, s32, s32 *);
extern void mp_ladder_write_stats_us(s32, s32, s32 *);

/* localdecomp:start func_L39_006DDFD8 */
typedef struct {
    char _p0[0xC];
    s32 local_players;
    char _p10[0x88 - 0x10];
    f32 values[3];
    f32 mean_rating;
    f32 values2[3];
    f32 mean_deviation;
    char _pA8[0x170 - 0xA8];
    s32 offline;
} FinishMatchRecord;
typedef struct {
    char _p0[0x30];
    s32 *account;
    char _p34[0x44 - 0x34];
    s32 stats;
} FinishMatchLobby;

s32 net_rating_index_us(s32);
void net_upload_career_stats_us(f32 *, s32);
f32 mp_skill_mean(s32, f32 *);
void mp_skill_update_player_us(s32 *, s32, f32);
void mp_skill_send_summary_us(void);
void mp_skill_summarize_teams(void);
extern s32 mp_results_game_mode_us __attribute__((section(".data")));
extern f32 mp_match_summary_enabled_us __attribute__((section(".data")));
typedef void (*F_006E0B38)(f32 *, f32 *, s32, s32, s32, s32, s32);
extern F_006E0B38 D_001DE958_sda[2];

/* Collects and processes entries into a 100-word buffer: skips when a record flag is set, gathers
 * totals with `mp_skill_count_players`, checks them and runs follow-up steps per entry. */
void mp_skill_finish_match_us(void) {
    s32 buf[100];
    s32 total;
    s32 num;
    s32 key;
    s32 out;
    f32 a;
    f32 b;
    FinishMatchRecord *p;
    FinishMatchLobby *g;
    s32 n;
    s32 idx;
    s32 e;

    p = (FinishMatchRecord *)mp_network_state_us;
    n = p->local_players;
    total = 0;
    num = 0;
    key = -1;
    out = -1;

    idx = net_rating_index_us(mp_results_game_mode_us);
    if (p->offline != 0) {
        return;
    }
    mp_skill_count_players(&total, &num, &key, &out);
    if (mp_skill_eligible_us(total, num, n) == 0) {
        return;
    }
    g = D_001E1FD0_sda;
    e = g->stats;
    if (mp_ladder_read_stats_us(e, *g->account, 0, buf) == 0) {
        return;
    }
    mp_skill_summarize_teams();
    D_001DE958_sda[idx](&a, &b, total, num, key, out, idx);
    p->values[idx] = a;
    p->values2[idx] = b;
    p->mean_rating = mp_skill_mean(3, p->values);
    p->mean_deviation = mp_skill_mean(3, p->values2);
    mp_skill_update_player_us(buf, key, a);
    net_upload_career_stats_us(p->values, 1);
    ((s32 (*)(s32, s32, s32 *))mp_ladder_write_stats_us)(e, 0, buf);
    if (mp_match_summary_enabled_us > 0.0f) {
        mp_skill_send_summary_us();
    }
}
/* localdecomp:end func_L39_006DDFD8 */
