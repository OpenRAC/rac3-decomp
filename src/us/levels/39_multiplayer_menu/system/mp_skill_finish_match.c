#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006E0B38 (src/levels/39_multiplayer_menu/L39_006E0730.c) */
extern u8 mp_network_state_us[];
extern void *D_001E1FD0_sda;
extern s32 mp_ladder_read_stats_us(s32, s32, s32, s32 *);
extern void mp_ladder_write_stats_us(s32, s32, s32 *);

/* localdecomp:start func_L39_006DDFD8 */
typedef struct {
    char _p0[0xC];
    s32 fC;
    char _p10[0x88 - 0x10];
    f32 f88[3];
    f32 f94;
    f32 f98[3];
    f32 fA4;
    char _pA8[0x170 - 0xA8];
    s32 f170;
} FinishMatchRecord;
typedef struct {
    char _p0[0x30];
    s32 *f30;
    char _p34[0x44 - 0x34];
    s32 f44;
} FinishMatchLobby;

s32 func_00197640(s32);
void func_001967F0(f32 *, s32);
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
    n = p->fC;
    total = 0;
    num = 0;
    key = -1;
    out = -1;

    idx = func_00197640(mp_results_game_mode_us);
    if (p->f170 != 0) {
        return;
    }
    mp_skill_count_players(&total, &num, &key, &out);
    if (mp_skill_eligible_us(total, num, n) == 0) {
        return;
    }
    g = D_001E1FD0_sda;
    e = g->f44;
    if (mp_ladder_read_stats_us(e, *g->f30, 0, buf) == 0) {
        return;
    }
    mp_skill_summarize_teams();
    D_001DE958_sda[idx](&a, &b, total, num, key, out, idx);
    p->f88[idx] = a;
    p->f98[idx] = b;
    p->f94 = mp_skill_mean(3, p->f88);
    p->fA4 = mp_skill_mean(3, p->f98);
    mp_skill_update_player_us(buf, key, a);
    func_001967F0(p->f88, 1);
    ((s32 (*)(s32, s32, s32 *))mp_ladder_write_stats_us)(e, 0, buf);
    if (mp_match_summary_enabled_us > 0.0f) {
        mp_skill_send_summary_us();
    }
}
/* localdecomp:end func_L39_006DDFD8 */
